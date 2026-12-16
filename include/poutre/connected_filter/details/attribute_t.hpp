/****************************************************************************
* Copyright (c) Thomas Retornaz                                            *
 *                                                                          *
 * Distributed under the terms of the BSD 3-Clause License.                 *
 *                                                                          *
 * The full license is in the file LICENSE, distributed with this software. *
 ****************************************************************************/

#ifndef POUTRE2_ATTRIBUTE_T_HPP
#define POUTRE2_ATTRIBUTE_T_HPP

#include <poutre/base/config.hpp>
#include <poutre/pixel_processing/details/copy_convert_t.hpp>
#include <poutre/base/details/data_structures/array_view.hpp>
#include <poutre/base/details/data_structures/max_tree.hpp>
#include <poutre/low_level_morpho/details/ero_dil_static_se_t.hpp>
#include <poutre/structuring_element/details/neighbor_list_static_se_t.hpp>
#include <poutre/structuring_element/se_types_and_tags.hpp>

namespace poutre::cf::details {
/**
 * @addtogroup poutre_connected_filter_group
 *@{
 */
template < poutre::se::Common_NL_SE nl_static,
          typename Tinout,
          ptrdiff_t Rank,
          template< typename, ptrdiff_t > class ViewOut>
class AreaFilterVisitor : public poutre::details::MaxTreeVisitor<nl_static,Tinout,Rank> {
  size_t m_area_threshold;
  ViewOut< Tinout, Rank >  m_o_vout;

public:
  using parent_class = poutre::details::MaxTreeVisitor<nl_static,Tinout,Rank>;
  AreaFilterVisitor(size_t area_threshold, ViewOut< Tinout, Rank > &o_vout)
      : parent_class(), m_area_threshold(area_threshold), m_o_vout(o_vout) {}

  void visit(poutre::details::MaxTree<nl_static,Tinout,Rank>& tree) override {
    const auto num_pixels = tree.m_sorted_indices.size();

    if (num_pixels == 0) {return;}

    std::vector<std::size_t> area(num_pixels, 1);

    // NOLINTBEGIN
    for (auto it = tree.m_sorted_indices.begin(); it != tree.m_sorted_indices.end(); ++it) {
      const auto idx = *it;
      const auto parent = tree.m_parent[static_cast<std::size_t>(idx)];
      area[static_cast<size_t>(parent)] += area[static_cast<std::size_t>(idx)];
    }

    const auto proot = tree.m_sorted_indices[0];
    if (area[static_cast<size_t>(proot)] < m_area_threshold) {
      m_o_vout.data()[static_cast<std::size_t>(proot)] = 0;
    }
    else {
      m_o_vout.data()[static_cast<std::size_t>(proot)] = tree.m_vimage.data()[static_cast<std::size_t>(proot)];
      }

    for (const auto p : tree.m_sorted_indices) {
      const auto q = tree.m_parent[static_cast<std::size_t>(p)];

      if (tree.m_vimage.data()[static_cast<std::size_t>(p)] == tree.m_vimage.data()[static_cast<std::size_t>(q)]) { // P not canonical
        m_o_vout.data()[static_cast<std::size_t>(p)] = m_o_vout.data()[static_cast<std::size_t>(q)];
      } else if (area[static_cast<size_t>(p)] < m_area_threshold) {
        m_o_vout.data()[static_cast<std::size_t>(p)] = m_o_vout.data()[static_cast<std::size_t>(q)]; // fail criterion
      } else {
        m_o_vout.data()[static_cast<std::size_t>(p)] = tree.m_vimage.data()[static_cast<std::size_t>(p)]; // sucess
      }
    }
    // NOLINTEND
  }
};

template< poutre::se::Common_NL_SE nl_static,
          typename Tref,
          typename Tout,
          ptrdiff_t Rank,
          template< typename, ptrdiff_t > class ViewRef,
          template< typename, ptrdiff_t > class ViewOut >
struct t_area_openingHelper
{
  static_assert(Rank == poutre::se::details::static_se_traits< nl_static >::rank, "SE and view have not the same Rank");
  void operator()(const ViewRef< const Tref, Rank > &i_vref, size_t lambda_threshold,
                  ViewOut< Tout, Rank > &o_vout) const
  {
    POUTRE_CHECK(i_vref.size() == o_vout.size(), "Incompatible views size");
    poutre::details::MaxTree<nl_static,Tref,Rank> max_tree(i_vref);
    AreaFilterVisitor<nl_static,Tout,Rank, ViewOut> visitor_area(lambda_threshold, o_vout);
    max_tree.accept(visitor_area);
  }
};

template< typename Tref,
          typename Tout,
          ptrdiff_t Rank,
          template< typename, ptrdiff_t > class ViewRef,
          template< typename, ptrdiff_t > class ViewOut >
void t_area_openingDispatch(const ViewRef< const Tref, Rank > &i_vref,
                             const poutre::se::Common_NL_SE nl_static,
                             size_t lambda_threshold,
                             ViewOut< Tout, Rank > &o_vout)
{
  POUTRE_CHECK(i_vref.size() == o_vout.size(), "t_area_openingDispatch Incompatible views size");

  if constexpr (Rank == 2) {
    switch (nl_static) {
    case poutre::se::Common_NL_SE::SESquare2D: {
      t_area_openingHelper< poutre::se::Common_NL_SE::SESquare2D,
                             Tref,
                             Tout,
                             Rank,
                             ViewRef,
                             ViewOut >  oper;
      oper(i_vref,lambda_threshold, o_vout);
    } break;
    case poutre::se::Common_NL_SE::SECross2D: {
      t_area_openingHelper< poutre::se::Common_NL_SE::SECross2D,
                             Tref,
                             Tout,
                             Rank,
                             ViewRef,
                             ViewOut >  oper;
      oper(i_vref,lambda_threshold, o_vout);
    } break;
    default: {
      POUTRE_RUNTIME_ERROR("t_area_openingDispatch unsupported nl_static");
    }
    }
  } else
  {

    POUTRE_RUNTIME_ERROR("t_area_openingDispatch unsupported number of dims");
  }
}

template< typename Tref, typename Tout, ptrdiff_t Rank >
void t_area_opening(const poutre::details::image_t< Tref, Rank > &i_ref,
                     poutre::se::Common_NL_SE nl_static,
                     size_t lambda_threshold,
                     poutre::details::image_t< Tout, Rank > &o_img)
{
  AssertSizesCompatible(i_ref, o_img, "t_area_opening incompatible size");
  AssertAsTypesCompatible(i_ref, o_img, "t_area_opening incompatible types");

  AssertImagesAreDifferent(i_ref, o_img, "t_area_opening output must be != than input images");

  auto viewRef = view(i_ref);
  auto viewOut = view(o_img);
  return t_area_openingDispatch(viewRef, nl_static, lambda_threshold, viewOut);
}

template < poutre::se::Common_NL_SE nl_static,
          typename Tinout,
          ptrdiff_t Rank,
          template< typename, ptrdiff_t > class ViewOut>
class VolumeFilterVisitor : public poutre::details::MaxTreeVisitor<nl_static,Tinout,Rank> {
  size_t m_volume_threshold;
  ViewOut< Tinout, Rank >  m_o_vout;

public:
  using parent_class = poutre::details::MaxTreeVisitor<nl_static,Tinout,Rank>;
  VolumeFilterVisitor(size_t volume_threshold, ViewOut< Tinout, Rank > &o_vout)
      : parent_class(), m_volume_threshold(volume_threshold), m_o_vout(o_vout) {}

  void visit(poutre::details::MaxTree<nl_static,Tinout,Rank>& tree) override {
    const auto num_pixels = tree.m_sorted_indices.size();

    if (num_pixels == 0) {return;}

    std::vector<std::size_t> area(num_pixels, 1);
    std::vector<std::size_t> volume(num_pixels, 0);

    // NOLINTBEGIN

    //Compute base area
    for (auto it = tree.m_sorted_indices.begin(); it != tree.m_sorted_indices.end(); ++it) {
      const auto idx = *it;
      const auto parent = tree.m_parent[static_cast<std::size_t>(idx)];
      area[static_cast<size_t>(parent)] += area[static_cast<std::size_t>(idx)];
    }

    // Compute Volume
    for (auto it = tree.m_sorted_indices.begin(); it != tree.m_sorted_indices.end(); ++it) {
      const auto idx = *it;
      const auto parent = tree.m_parent[static_cast<std::size_t>(idx)];
      Tinout current_val = tree.img[idx];
      Tinout parent_val = tree.img[parent];
      std::size_t self_delta = area[idx] * (current_val - parent_val);
      volume[static_cast<std::size_t>(idx)] += self_delta;
    }

    const auto proot = tree.m_sorted_indices[0];
    if (volume[static_cast<size_t>(proot)] < m_volume_threshold) {
      m_o_vout.data()[static_cast<std::size_t>(proot)] = 0;
    }
    else {
      m_o_vout.data()[static_cast<std::size_t>(proot)] = tree.m_vimage.data()[static_cast<std::size_t>(proot)];
      }

    for (const auto p : tree.m_sorted_indices) {
      const auto q = tree.m_parent[static_cast<std::size_t>(p)];

      if (tree.m_vimage.data()[static_cast<std::size_t>(p)] == tree.m_vimage.data()[static_cast<std::size_t>(q)]) { // P not canonical
        m_o_vout.data()[static_cast<std::size_t>(p)] = m_o_vout.data()[static_cast<std::size_t>(q)];
      } else if (area[static_cast<size_t>(p)] < m_volume_threshold) {
        m_o_vout.data()[static_cast<std::size_t>(p)] = m_o_vout.data()[static_cast<std::size_t>(q)]; // fail criterion
      } else {
        m_o_vout.data()[static_cast<std::size_t>(p)] = tree.m_vimage.data()[static_cast<std::size_t>(p)]; // sucess
      }
    }
    // NOLINTEND
  }
};

template< poutre::se::Common_NL_SE nl_static,
          typename Tref,
          typename Tout,
          ptrdiff_t Rank,
          template< typename, ptrdiff_t > class ViewRef,
          template< typename, ptrdiff_t > class ViewOut >
struct t_volume_openingHelper
{
  static_assert(Rank == poutre::se::details::static_se_traits< nl_static >::rank, "SE and view have not the same Rank");
  void operator()(const ViewRef< const Tref, Rank > &i_vref, size_t lambda_threshold,
                  ViewOut< Tout, Rank > &o_vout) const
  {
    POUTRE_CHECK(i_vref.size() == o_vout.size(), "Incompatible views size");
    poutre::details::MaxTree<nl_static,Tref,Rank> max_tree(i_vref);
    VolumeFilterVisitor<nl_static,Tout,Rank, ViewOut> visitor(lambda_threshold, o_vout);
    max_tree.accept(visitor);
  }
};

template< typename Tref,
          typename Tout,
          ptrdiff_t Rank,
          template< typename, ptrdiff_t > class ViewRef,
          template< typename, ptrdiff_t > class ViewOut >
void t_volume_openingDispatch(const ViewRef< const Tref, Rank > &i_vref,
                             const poutre::se::Common_NL_SE nl_static,
                             size_t lambda_threshold,
                             ViewOut< Tout, Rank > &o_vout)
{
  POUTRE_CHECK(i_vref.size() == o_vout.size(), "t_volume_openingDispatch Incompatible views size");

  if constexpr (Rank == 2) {
    switch (nl_static) {
    case poutre::se::Common_NL_SE::SESquare2D: {
      t_volume_openingHelper< poutre::se::Common_NL_SE::SESquare2D,
                             Tref,
                             Tout,
                             Rank,
                             ViewRef,
                             ViewOut >  oper;
      oper(i_vref,lambda_threshold, o_vout);
    } break;
    case poutre::se::Common_NL_SE::SECross2D: {
      t_volume_openingHelper< poutre::se::Common_NL_SE::SECross2D,
                             Tref,
                             Tout,
                             Rank,
                             ViewRef,
                             ViewOut >  oper;
      oper(i_vref,lambda_threshold, o_vout);
    } break;
    default: {
      POUTRE_RUNTIME_ERROR("t_volume_openingDispatch unsupported nl_static");
    }
    }
  } else
  {

    POUTRE_RUNTIME_ERROR("t_volume_openingDispatch unsupported number of dims");
  }
}

template< typename Tref, typename Tout, ptrdiff_t Rank >
void t_volume_opening(const poutre::details::image_t< Tref, Rank > &i_ref,
                     poutre::se::Common_NL_SE nl_static,
                     size_t lambda_threshold,
                     poutre::details::image_t< Tout, Rank > &o_img)
{
  AssertSizesCompatible(i_ref, o_img, "t_volume_opening incompatible size");
  AssertAsTypesCompatible(i_ref, o_img, "t_volume_opening incompatible types");

  AssertImagesAreDifferent(i_ref, o_img, "t_volume_opening output must be != than input images");

  auto viewRef = view(i_ref);
  auto viewOut = view(o_img);
  return t_volume_openingDispatch(viewRef, nl_static, lambda_threshold, viewOut);
}
}
//! @} doxygroup: poutre_connected_filter_group

#endif// POUTRE2_ATTRIBUTE_T_HPP
