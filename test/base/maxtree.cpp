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