/****************************************************************************
 * Copyright (c) Thomas Retornaz                                            *
 *                                                                          *
 * Distributed under the terms of the BSD 3-Clause License.                 *
 *                                                                          *
 * The full license is in the file LICENSE, distributed with this software. *
 ****************************************************************************/

#include <poutre/connected_filter/attribute.hpp>

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>

#include <poutre/base/types.hpp>
#include <poutre/base/image_interface.hpp>
#include <poutre/pixel_processing/copy_convert.hpp>
#include <poutre/structuring_element/se_types_and_tags.hpp>

#include <memory>
#include <string>

TEST_CASE("area opening 2D SESquare2D", "[connected_filter]")
{
  const auto img = poutre::ImageFromString(
  "Scalar GINT64 2 5 10 \
4 4 3 3 3 3 3 3 4 4  \
4 3 3 3 3 3 3 3 4 3 \
3 3 3 3 3 3 4 4 3 3 \
3 3 3 3 3 3 3 4 3 3 \
3 3 3 3 3 3 3 3 3 3");

  auto img_out = poutre::CloneGeometry(*img); // NOLINT
  REQUIRE(img_out.get() != nullptr);

  constexpr auto constant = static_cast<poutre::pINT64>(4);
  poutre::cf::area_opening(*img,poutre::se::Common_NL_SE::SESquare2D,constant, *img_out);

  const std::string expected =
    "Scalar GINT64 2 5 10 \
3 3 3 3 3 3 3 3 4 4 \
3 3 3 3 3 3 3 3 4 3 \
3 3 3 3 3 3 4 4 3 3 \
3 3 3 3 3 3 3 4 3 3 \
3 3 3 3 3 3 3 3 3 3";
  const auto img_str = poutre::ImageToString(*img_out);
  REQUIRE_THAT(img_str, Catch::Matchers::Equals(expected));
}


TEST_CASE("area opening 2D SECross2D", "[connected_filter]")
{
  const auto img = poutre::ImageFromString(
  "Scalar GINT64 2 5 10 \
4 4 3 3 3 3 3 3 4 4  \
4 3 3 3 3 3 3 3 4 3 \
3 3 3 3 3 3 4 4 3 3 \
3 3 3 3 3 3 3 4 3 3 \
3 3 3 3 3 3 3 3 3 3");

  auto img_out = poutre::CloneGeometry(*img); // NOLINT
  REQUIRE(img_out.get() != nullptr);

  constexpr auto constant = static_cast<poutre::pINT64>(4);
  poutre::cf::area_opening(*img,poutre::se::Common_NL_SE::SECross2D,constant, *img_out);

  const std::string expected =
    "Scalar GINT64 2 5 10 \
3 3 3 3 3 3 3 3 3 3 \
3 3 3 3 3 3 3 3 3 3 \
3 3 3 3 3 3 3 3 3 3 \
3 3 3 3 3 3 3 3 3 3 \
3 3 3 3 3 3 3 3 3 3";
  const auto img_str = poutre::ImageToString(*img_out);
  REQUIRE_THAT(img_str, Catch::Matchers::Equals(expected));
}


TEST_CASE("area opening 2D g8 SESquare2D", "[connected_filter]")
{
  const auto img = poutre::ImageFromString(
  "Scalar GUINT8 2 5 10 \
3 3 3 3 3 3 3 3 3 3 \
3 4 4 4 3 3 4 4 4 3 \
3 4 5 4 3 3 4 9 4 3 \
3 4 4 4 3 3 4 4 4 3 \
3 3 3 3 3 3 3 3 3 3");

  auto img_out = poutre::CloneGeometry(*img); // NOLINT
  REQUIRE(img_out.get() != nullptr);

  constexpr auto constant = static_cast<poutre::pINT64>(3);
  poutre::cf::area_opening(*img,poutre::se::Common_NL_SE::SESquare2D,constant, *img_out);

  const std::string expected =
    "Scalar GUINT8 2 5 10 \
3 3 3 3 3 3 3 3 3 3 \
3 4 4 4 3 3 4 4 4 3 \
3 4 4 4 3 3 4 4 4 3 \
3 4 4 4 3 3 4 4 4 3 \
3 3 3 3 3 3 3 3 3 3";

  const auto img_str = poutre::ImageToString(*img_out);
  REQUIRE_THAT(img_str, Catch::Matchers::Equals(expected));
}


TEST_CASE("area opening 2D bin SESquare2D", "[connected_filter]")
{
  const auto img = poutre::ImageFromString(
  "Scalar GUINT8 2 5 10 \
0 0 0 0 0 0 0 0 0 0 \
0 1 1 0 0 0 1 1 0 0 \
0 1 0 0 0 0 1 1 0 0 \
0 0 0 0 1 1 0 0 0 0 \
0 0 0 0 0 1 0 0 0 0");

  auto img_out = poutre::CloneGeometry(*img); // NOLINT
  REQUIRE(img_out.get() != nullptr);

  constexpr auto constant = static_cast<poutre::pINT64>(4);
  poutre::cf::area_opening(*img,poutre::se::Common_NL_SE::SESquare2D,constant, *img_out);

  const std::string expected =
    "Scalar GUINT8 2 5 10 \
0 0 0 0 0 0 0 0 0 0 \
0 0 0 0 0 0 1 1 0 0 \
0 0 0 0 0 0 1 1 0 0 \
0 0 0 0 1 1 0 0 0 0 \
0 0 0 0 0 1 0 0 0 0";
  const auto img_str = poutre::ImageToString(*img_out);
  REQUIRE_THAT(img_str, Catch::Matchers::Equals(expected));
}

TEST_CASE("area opening 2D bin SECross2D", "[connected_filter]")
{
  const auto img = poutre::ImageFromString(
  "Scalar GUINT8 2 5 10 \
0 0 0 0 0 0 0 0 0 0 \
0 1 1 0 0 0 1 1 0 0 \
0 1 0 0 0 0 1 1 0 0 \
0 0 0 0 1 1 0 0 0 0 \
0 0 0 0 0 1 0 0 0 0");

  auto img_out = poutre::CloneGeometry(*img); // NOLINT
  REQUIRE(img_out.get() != nullptr);

  constexpr auto constant = static_cast<poutre::pINT64>(4);
  poutre::cf::area_opening(*img,poutre::se::Common_NL_SE::SECross2D,constant, *img_out);

  const std::string expected =
    "Scalar GUINT8 2 5 10 \
0 0 0 0 0 0 0 0 0 0 \
0 0 0 0 0 0 1 1 0 0 \
0 0 0 0 0 0 1 1 0 0 \
0 0 0 0 0 0 0 0 0 0 \
0 0 0 0 0 0 0 0 0 0";
  const auto img_str = poutre::ImageToString(*img_out);
  REQUIRE_THAT(img_str, Catch::Matchers::Equals(expected));
}

// Volume
TEST_CASE("volume opening 2D SESquare2D", "[connected_filter]")
{
  const auto img = poutre::ImageFromString(
  "Scalar GINT64 2 5 10 \
4 4 3 3 3 3 3 3 4 4  \
4 3 3 3 3 3 3 3 4 3 \
3 3 3 3 3 3 4 4 3 3 \
3 3 3 3 3 3 3 4 3 3 \
3 3 3 3 3 3 3 3 3 3");

  auto img_out = poutre::CloneGeometry(*img); // NOLINT
  REQUIRE(img_out.get() != nullptr);

  constexpr auto constant = static_cast<poutre::pINT64>(5);
  poutre::cf::volume_opening(*img,poutre::se::Common_NL_SE::SESquare2D,constant, *img_out);

  const std::string expected =
    "Scalar GINT64 2 5 10 \
3 3 3 3 3 3 3 3 4 4 \
3 3 3 3 3 3 3 3 4 3 \
3 3 3 3 3 3 4 4 3 3 \
3 3 3 3 3 3 3 4 3 3 \
3 3 3 3 3 3 3 3 3 3";
  const auto img_str = poutre::ImageToString(*img_out);
  REQUIRE_THAT(img_str, Catch::Matchers::Equals(expected));
}