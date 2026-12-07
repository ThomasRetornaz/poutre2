/****************************************************************************
 * Copyright (c) Thomas Retornaz                                            *
 *                                                                          *
 * Distributed under the terms of the BSD 3-Clause License.                 *
 *                                                                          *
 * The full license is in the file LICENSE, distributed with this software. *
 ****************************************************************************/

#ifndef INCLUDE_POUTRE_BASE_DETAILS_DATA_STRUCTURES_MAX_TREE
#define INCLUDE_POUTRE_BASE_DETAILS_DATA_STRUCTURES_MAX_TREE

#include "image_t.hpp"
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <utility>
#include <vector>

#include <poutre/base/config.hpp>
#include <poutre/base/details/data_structures/array_view.hpp>
#include <poutre/base/details/data_structures/image_t.hpp>
#include <poutre/base/details/data_structures/tufa.hpp>
#include <poutre/structuring_element/details/neighbor_list_static_se_t.hpp>
#include <poutre/structuring_element/se_types_and_tags.hpp>

namespace poutre::details {
/**
 * @addtogroup max_tree_group Max Tree facilities
 * @ingroup poutre_base_group
 *@{
 */

// --- Visitor Interface ---
template< poutre::se::Common_NL_SE nl_static, typename Tinout, ptrdiff_t Rank, typename ordering = std::less< Tinout > >
class MaxTree;


template< poutre::se::Common_NL_SE nl_static, typename Tinout, ptrdiff_t Rank > class MaxTreeVisitor
{
public:
  virtual void visit(MaxTree< nl_static, Tinout, Rank > &tree) = 0;
  virtual ~MaxTreeVisitor() = default;

  MaxTreeVisitor() = default;
  // see this later
  MaxTreeVisitor(const MaxTreeVisitor &rhs) = delete;
  MaxTreeVisitor &operator=(const MaxTreeVisitor &rhs) = delete;
  // see this later
  MaxTreeVisitor(MaxTreeVisitor &&other) noexcept = default;
  MaxTreeVisitor &operator=(MaxTreeVisitor &&other) noexcept = default;
};

// NOLINTBEGIN
inline std::ptrdiff_t FindRoot(std::vector< std::ptrdiff_t > &parent, std::ptrdiff_t i)
{
  std::ptrdiff_t root = i;

  // Step 1: Find the actual root of the set
  while (root != parent[static_cast<std::size_t>(root)]) {
    root = parent[static_cast<std::size_t>(root)];
  }

  // Step 2: Iterative Path Compression
  // Update all nodes along the path to point directly to the root
  std::ptrdiff_t curr = i;
  while (curr != root) {
    std::ptrdiff_t next = parent[static_cast<std::size_t>(curr)];
    parent[static_cast<std::size_t>(curr)] = root;
    curr = next;
  }

  return root;
}
// NOLINTEND

template< poutre::se::Common_NL_SE nl_static, typename Tinout, ptrdiff_t Rank, typename ordering > class MaxTree
{
  static_assert(Rank == poutre::se::details::static_se_traits< nl_static >::rank, "SE and view have not the same Rank");
  static_assert(std::is_arithmetic_v< Tinout >, "MaxTree requires a numeric pixel type.");
  using index = poutre::details::av::index< Rank >;

public:
  std::vector< std::ptrdiff_t > m_parent;
  std::vector< std::ptrdiff_t > m_sorted_indices;
  const poutre::details::av::array_view< const Tinout, Rank > &m_vimage;// NOLINT

  explicit MaxTree(const poutre::details::av::array_view< const Tinout, Rank > &i_vin) : m_vimage(i_vin)
  {
    build(m_vimage);
  }
  MaxTree(const MaxTree &) = delete;
  MaxTree &operator=(const MaxTree &) = delete;
  MaxTree(MaxTree &&other) = default;
  MaxTree &operator=(MaxTree &&other) = default;

  virtual ~MaxTree() = default;

  void accept(MaxTreeVisitor< nl_static, Tinout, Rank > &visitor) { visitor.visit(*this); }

private:
  void build(const poutre::details::av::array_view< const Tinout, Rank > i_vin)
  {
    constexpr auto nl_coord = poutre::se::details::static_se_traits< nl_static >::coordinates_no_center;
    constexpr auto coord_from_offset = poutre::details::av::get_coord_from_offset< Rank >();
    constexpr auto offset_from_coord = poutre::details::av::get_offset_from_coord< Rank >();
    auto order = ordering();
    const auto numpixels = i_vin.size();
    auto vInbound = i_vin.bound();
    auto vIStride = i_vin.stride();
    index idx1{};

    m_parent.resize(numpixels);
    std::ranges::fill(m_parent, -1);

    m_sorted_indices.resize(numpixels);
    std::iota(m_sorted_indices.begin(),m_sorted_indices.end(), 0); // NOLINT

    // Sort indices based on pixel values in descending order
    // FIXME provide counting sort for integer types for better performance
    std::sort(m_sorted_indices.begin(), m_sorted_indices.end(), [&](std::ptrdiff_t offset1, std::ptrdiff_t offset2) {
      // NOLINTNEXTLINE
      return order(i_vin.data()[offset1], i_vin.data()[offset2]);// Sort by pixel value
    });

    // NOLINTBEGIN
    {
      std::vector< std::ptrdiff_t > zpar(numpixels);
      std::vector< std::ptrdiff_t > rank(numpixels);
      std::vector< std::ptrdiff_t > repr(numpixels);

      for (auto p  : m_sorted_indices | std::views::reverse)
      {
        // make set
        m_parent[static_cast< std::size_t >(p)] = p;
        zpar[static_cast< std::size_t >(p)] = p;
        rank[static_cast< std::size_t >(p)] = 0;
        repr[static_cast< std::size_t >(p)] = p;

        coord_from_offset.op(vIStride, p, idx1);
        auto zp = p;
        for (const auto &idx_nl : nl_coord) {
          const auto delta_nl_idx = idx1 + idx_nl;
          if (!vInbound.contains(delta_nl_idx)) {
            continue;
          }
          const std::ptrdiff_t n = offset_from_coord.op(delta_nl_idx, vIStride);
          if (m_parent[static_cast< std::size_t >(n)] == -1)// NOLINT
          {
            continue;
          }
          auto zn = FindRoot(zpar, n);
          if (zn != zp) {// make union
            m_parent[static_cast< std::size_t >(repr[static_cast< std::size_t >(zn)])] = p;
            if (rank[static_cast< std::size_t >(zp)] < rank[static_cast< std::size_t >(zn)]) {
              std::swap(zp, zn);
            }
            zpar[static_cast< std::size_t >(zn)] = zp;
            repr[static_cast< std::size_t >(zp)] = p;
            if (rank[static_cast< std::size_t >(zp)] == rank[static_cast< std::size_t >(zn)]) {
              rank[static_cast< std::size_t >(zp)] += 1;
            }
          }
        }
      }
    }
    {
      // CANONIZE
      for (auto off  : m_sorted_indices)
      {
        std::ptrdiff_t q = m_parent[static_cast< std::size_t >(off)];// NOLINT
        if (i_vin.data()[static_cast< std::size_t >(q)] == i_vin.data()[m_parent[static_cast< std::size_t >(q)]])// NOLINT
        {
          m_parent[static_cast< std::size_t >(off)] = m_parent[static_cast< std::size_t >(q)];// NOLINT
        }
      }
    }
    // NOLINTEND
  }
};

//! @} doxygroup: max_tree_group
}// namespace poutre::details


#endif /* INCLUDE_POUTRE_BASE_DETAILS_DATA_STRUCTURES_MAX_TREE */
