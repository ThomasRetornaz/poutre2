/****************************************************************************
 * Copyright (c) Thomas Retornaz                                            *
 *                                                                          *
 * Distributed under the terms of the BSD 3-Clause License.                 *
 *                                                                          *
 * The full license is in the file LICENSE, distributed with this software. *
 ****************************************************************************/

#include "poutre/base/details/data_structures/max_tree.hpp"
#include "poutre/structuring_element/se_types_and_tags.hpp"
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers.hpp>
#include <catch2/matchers/catch_matchers_range_equals.hpp>
#include <catch2/matchers/catch_matchers_vector.hpp>
#include <cstddef>
#include <poutre/base/details/data_structures/array_view.hpp>
#include <poutre/base/details/data_structures/image_t.hpp>
#include <poutre/base/image_interface.hpp>
#include <poutre/base/types.hpp>
#include <string>

TEST_CASE("ctor", "[maxtree]")
{
  const std::string img_str =
    "Scalar GUINT8 2 3 4\
   1 2 3 4\
   10 12 13 14\
   20 22 23 24\
  ";
  const auto img = poutre::ImageFromString(img_str);
  auto *img_t = dynamic_cast<poutre::details::image_t<poutre::pUINT8, 2> *>(&(*img));
  const auto view1 = poutre::details::view(*img_t);

  poutre::details::MaxTree<poutre::se::Common_NL_SE::SESquare2D,poutre::u8,2> tree(view1);

}

// TEST_CASE("article", "[maxtree]")
// {
//   const std::string img_str =
//     "Scalar GUINT8 2 3 3 \
// 15 13 16 \
// 12 12 10 \
// 16 12 14";
// /*
//  A B C
//  D E F
//  G H I*/
//   const auto img = poutre::ImageFromString(img_str);
//   auto *img_t = dynamic_cast<poutre::details::image_t<poutre::pUINT8, 2> *>(&(*img));
//   const auto view1 = poutre::details::view(*img_t);
//
//   poutre::details::MaxTree<poutre::se::Common_NL_SE::SECross2D,poutre::u8,2> tree(view1);
//   // const auto& compute_sorted_indices = tree.m_sorted_indices;
//   const auto& compute_parent = tree.m_parent;
//
//   const auto expected_parent = std::vector<std::ptrdiff_t>{
//     1, 4, 4,
//     4, 5, 5,
//     4, 4, 4,
//   };
//   /*
//       B E B
//       E F F
//       E E E*/
//   REQUIRE(expected_parent.size()==compute_parent.size());
//   REQUIRE(expected_parent==compute_parent);
// }
//
// TEST_CASE("maxtree bin", "[maxtree]")
// {
//   const std::string img_str =
//     "Scalar GUINT8 2 3 6 \
// 1 1 0 0 1 1 \
// 1 0 0 0 1 1 \
// 0 0 1 1 0 0";
//
//   const auto img = poutre::ImageFromString(img_str);
//   auto *img_t = dynamic_cast<poutre::details::image_t<poutre::pUINT8, 2> *>(&(*img));
//   const auto view1 = poutre::details::view(*img_t);
//
//   poutre::details::MaxTree<poutre::se::Common_NL_SE::SESquare2D,poutre::u8,2> tree(view1);
//   REQUIRE(tree.m_sorted_indices.size()==tree.m_parent.size());
//
//   const auto& compute_sorted_indices = tree.m_sorted_indices;
//   const auto& compute_parent = tree.m_parent;
//   REQUIRE(compute_sorted_indices.size()==compute_parent.size());
//
//   // const auto expected_indices = std::vector<std::ptrdiff_t>{
//   //   16, 27, 26, 17, 45, 35, 12, 21, 34, 11,
//   //   33, 36, 38, 32, 31, 30, 29, 37, 25, 39,
//   //   40, 41, 42, 43, 44, 46, 47, 48, 49, 13,
//   //   1, 2, 3, 4, 5, 6, 7, 8, 9, 10,
//   //   28, 14, 15, 18, 19, 20, 22, 23, 24, 0,};
//   // REQUIRE(expected_indices.size()==compute_sorted_indices.size());
//   // REQUIRE(expected_indices==compute_sorted_indices);
//
//   const auto expected_parent = std::vector<std::ptrdiff_t>({
//     6, 6, 9, 9, 5, 5,
//     6, 9, 9, 9, 5, 5,
//     9, 9, 5, 5, 9, 9,
//   });
//
//   // const auto expected_parent = std::vector<std::ptrdiff_t>({
//   //   6, 6, 9, 9, 5, 9,
//   //   9, 9, 9, 9, 5, 5,
//   //   9, 9, 5, 5, 9, 9
//   // });
//
//
//   REQUIRE(expected_parent.size()==compute_parent.size());
//   REQUIRE(expected_parent==compute_parent);
// }
//
// TEST_CASE("maxtree SECross2D g8", "[maxtree]")
// {
//   const std::string img_str =
//     "Scalar GUINT8 2 5 7\
//  0 11 11 15 16 11 2\
//  2 10 10 10 10 10 10\
//  18 2 18 19 18 14 6\
//  16 2 16 10 10 10 10\
//  18 16 18 2 2 2 2\
// ";
//   const auto img = poutre::ImageFromString(img_str);
//   auto *img_t = dynamic_cast<poutre::details::image_t<poutre::pUINT8, 2> *>(&(*img));
//   const auto view1 = poutre::details::view(*img_t);
//
//   poutre::details::MaxTree<poutre::se::Common_NL_SE::SECross2D,poutre::u8,2> tree(view1);
//   REQUIRE(tree.m_sorted_indices.size()==tree.m_parent.size());
//
//   const auto& compute_sorted_indices = tree.m_sorted_indices;
//   const auto& compute_parent = tree.m_parent;
//   REQUIRE(compute_sorted_indices.size()==compute_parent.size());
//
//   // const auto expected_indices = std::vector<std::ptrdiff_t>{
//   //   17, 30, 28, 18, 16, 14, 29,
//   //   4, 23, 21, 3, 19, 1, 2,
//   //   5, 12, 27, 26, 25, 24, 8,
//   //   9, 10, 11, 13, 20, 7, 22,
//   //   6, 15, 31, 32, 33, 34, 0,};
//   // REQUIRE(expected_indices.size()==compute_sorted_indices.size());
//   // REQUIRE(expected_indices==compute_sorted_indices);
//
//   const auto expected_parent = std::vector<std::ptrdiff_t>(static_cast<std::size_t>(5*7),0);
//   REQUIRE(expected_parent.size()==compute_parent.size());
//   REQUIRE(expected_parent==compute_parent);
// }