/****************************************************************************
 * Copyright (c) Thomas Retornaz                                            *
 *                                                                          *
 * Distributed under the terms of the BSD 3-Clause License.                 *
 *                                                                          *
 * The full license is in the file LICENSE, distributed with this software. *
 ****************************************************************************/
// NOLINTBEGIN
#include <nanobind/nanobind.h>
#include <poutre/connected_filter/extrema.hpp>
#include <poutre/connected_filter/leveling.hpp>
#include <poutre/connected_filter/mreconstruct.hpp>
#include <poutre/connected_filter/attribute.hpp>

namespace nb = nanobind;

void init_connected_filter(nb::module_ &mod)
{
  nb::enum_<poutre::cf::reconstruction_type>(mod, "RecType")
    .value("dilate", poutre::cf::reconstruction_type::dilate)
    .value("erode", poutre::cf::reconstruction_type::erode)
    .export_values();

  mod.def("h_minima", &poutre::cf::h_maxima);
  mod.def("h_minima", &poutre::cf::h_minima);
  mod.def("h_concave", &poutre::cf::h_concave);
  mod.def("h_convex", &poutre::cf::h_convex);
  mod.def("dynamic_pseudo_closing", &poutre::cf::dynamic_pseudo_closing);
  mod.def("dynamic_pseudo_opening", &poutre::cf::dynamic_pseudo_opening);

  mod.def("high_leveling", &poutre::cf::high_leveling);
  mod.def("low_leveling", &poutre::cf::low_leveling);
  mod.def("leveling", &poutre::cf::leveling);

  mod.def("area_opening", &poutre::cf::area_opening);
  mod.def("volume_opening", &poutre::cf::volume_opening);
}

// NOLINTEND