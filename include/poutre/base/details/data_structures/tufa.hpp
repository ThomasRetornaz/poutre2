/****************************************************************************
 * Copyright (c) Thomas Retornaz                                            *
 *                                                                          *
 * Distributed under the terms of the BSD 3-Clause License.                 *
 *                                                                          *
 * The full license is in the file LICENSE, distributed with this software. *
 ****************************************************************************/
 
#ifndef INCLUDE_POUTRE_BASE_DETAILS_DATA_STRUCTURES_TUFA
#define INCLUDE_POUTRE_BASE_DETAILS_DATA_STRUCTURES_TUFA

#include <cstddef>
#include <numeric>
#include <vector>
#include<ranges>

namespace poutre::details {

/**
 * @addtogroup union_find_group Union Find facilities
 * @ingroup poutre_base_group
 *@{
 */

// NOLINTBEGIN
class UnionFind
{
public:
  //! ctor
  explicit UnionFind(std::size_t size) : parent(size), rank(size, 0)
  {
    // Initialize each element as its own parent (iota fills with 0, 1, ..., size-1)
    std::iota(parent.begin(), parent.end(), 0); // NOLINT
  }

  // Iterative Find with Path Compression
  // Guaranteed O(1) stack space, avoiding stack overflow on big data
  std::ptrdiff_t find(std::ptrdiff_t i) noexcept
  {
    // if (parent[i] == i) return i;
    // return parent[i] = find(parent[i]);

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

  // Union by Rank
  // Attaches the shallower tree under the deeper tree to keep the structure flat
    std::ptrdiff_t union_sets(std::ptrdiff_t i, std::ptrdiff_t j) noexcept
    {
        std::ptrdiff_t root_i = find(i);
        std::ptrdiff_t root_j = find(j);

        if (root_i != root_j) {
            if (rank[static_cast<std::size_t>(root_i)] < rank[static_cast<std::size_t>(root_j)]) {
                parent[static_cast<std::size_t>(root_i)] = root_j;
                return root_j;
            } else if (rank[static_cast<std::size_t>(root_i)] > rank[static_cast<std::size_t>(root_j)]) {
                parent[static_cast<std::size_t>(root_j)] = root_i;
                return root_i;
            } else {
                parent[static_cast<std::size_t>(root_j)] = root_i;
                rank[static_cast<std::size_t>(root_i)]++;
                return root_i;
            }
        }
        return root_i;
    }

private:
  std::vector< std::ptrdiff_t > parent;
  std::vector< std::ptrdiff_t> rank;
};
// NOLINTEND
//! @} doxygroup: union_find_group
}// namespace poutre

#endif /* INCLUDE_POUTRE_BASE_DETAILS_DATA_STRUCTURES_TUFA */
