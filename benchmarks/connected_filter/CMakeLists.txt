############################################################################
# Copyright (c) Thomas Retornaz                                            #
#                                                                          #
# Distributed under the terms of the BSD 3-Clause License.                 #
#                                                                          #
# The full license is in the file LICENSE, distributed with this software. #
############################################################################
set(subdirsource ${PROJECT_SOURCE_DIR}/connected_filter)
include_directories(${PROJECT_SOURCE_DIR}/include/poutre)

include_directories(${GOOGLE_BENCHMARK_INCLUDE_DIRS})

set(PoutreCFBenchSRC
        ${subdirsource}/main.hpp
        ${subdirsource}/main.cpp
        ${subdirsource}/connected_filter.cpp
        ${subdirsource}/attribute.cpp
)

add_executable(poutre_connected_filter_bench ${PoutreCFBenchSRC})
add_definitions(-DDATA_DIR=\"${CMAKE_SOURCE_DIR}/utilities/images\")

set_target_properties(poutre_connected_filter_bench PROPERTIES
        FOLDER "Benchmarks/")

IF (WIN32)
    target_link_libraries(poutre_connected_filter_bench
            PUBLIC benchmark
            PUBLIC benchmark_main
            PUBLIC shlwapi.lib
            PRIVATE poutre2::poutre2_warnings
            poutre2::poutre2_options
            spdlog::spdlog
            PUBLIC poutre_base::poutre_base
            PUBLIC poutre_pixel_processing::poutre_pixel_processing
            PUBLIC poutre_structuring_element::poutre_structuring_element
            PUBLIC poutre_io::poutre_io
            PUBLIC poutre_connected_filter::poutre_connected_filter
    )
ELSE ()
    target_link_libraries(poutre_connected_filter_bench
            PUBLIC benchmark
            PUBLIC benchmark_main
            PRIVATE poutre2::poutre2_warnings
            poutre2::poutre2_options
            spdlog::spdlog
            PUBLIC poutre_base::poutre_base
            PUBLIC poutre_pixel_processing::poutre_pixel_processing
            PUBLIC poutre_structuring_element::poutre_structuring_element
            PUBLIC poutre_io::poutre_io
            PUBLIC poutre_connected_filter::poutre_connected_filter
    )
ENDIF ()
