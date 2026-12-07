/****************************************************************************
 * Copyright (c) Thomas Retornaz                                            *
 *                                                                          *
 * Distributed under the terms of the BSD 3-Clause License.                 *
 *                                                                          *
 * The full license is in the file LICENSE, distributed with this software. *
 ****************************************************************************/

#include "benchmark/benchmark.h"
#include <filesystem>
#include <poutre/base/config.hpp>
#include <poutre/base/image_interface.hpp>
#include <poutre/connected_filter/attribute.hpp>
#include <poutre/io/loader.hpp>
#include <poutre/pixel_processing/arith.hpp>
#include <poutre/pixel_processing/copy_convert.hpp>

// NOLINTBEGIN

namespace fs = std::filesystem;

class FixtureAreaOpen : public ::benchmark::Fixture
{
public:
  void SetUp(const ::benchmark::State & /*unused*/) override
  {
    const fs::path root_data_path(DATA_DIR);
    if (!fs::exists(root_data_path)) {
      POUTRE_RUNTIME_ERROR(std::format("folder not found {}", root_data_path.string()));
    }
    const fs::path file("gray/cameraman.png");
    const fs::path full_path = root_data_path / file;
    if (!fs::exists(full_path)) { POUTRE_RUNTIME_ERROR(std::format("file not found {}", full_path.string())); }
    m_img = poutre::io::ImageLoader().SetPath(full_path.string()).Load();
    m_out = poutre::CloneGeometry(*m_img);
  }
  void TearDown(const ::benchmark::State & /*unused*/) override
  {
    m_img.reset();
    m_out.reset();
  }

  std::unique_ptr<poutre::IInterface> m_img;
  std::unique_ptr<poutre::IInterface> m_out;
};

// cppcheck-suppress unknownMacro
BENCHMARK_DEFINE_F(FixtureAreaOpen, area_open)(benchmark::State &state)
{
  for (auto _ : state) {
    constexpr auto constant = static_cast<poutre::pUINT8>(10);
    poutre::cf::area_opening(*m_img, poutre::se::Common_NL_SE::SESquare2D, constant, *m_out);
  }
}
BENCHMARK_REGISTER_F(FixtureAreaOpen, area_open)->Unit(benchmark::kMicrosecond);

// NOLINTEND