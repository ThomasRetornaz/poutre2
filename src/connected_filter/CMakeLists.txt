############################################################################
# Copyright (c) Thomas Retornaz                                            #
#                                                                          #
# Distributed under the terms of the BSD 3-Clause License.                 #
#                                                                          #
# The full license is in the file LICENSE, distributed with this software. #
############################################################################

set(subdirheader ${PROJECT_SOURCE_DIR}/include/poutre/connected_filter)
set(subdirsource ${PROJECT_SOURCE_DIR}/src/connected_filter)

set(PoutreCFSRC_DETAILS
        ${subdirheader}/details/mreconstruct_t.hpp
        ${subdirheader}/details/leveling_t.hpp
        ${subdirheader}/details/attribute_t.hpp
)

set(PoutreCFSRC_PUBLICHEADERS
        ${subdirheader}/extrema.hpp
        ${subdirheader}/leveling.hpp
        ${subdirheader}/connected_filter.hpp
        ${subdirheader}/attribute.hpp
)

set(PoutreCFSRC_CPP
        ${subdirsource}/extrema.cpp
        ${subdirsource}/leveling.cpp
        ${subdirsource}/mreconstruct.cpp
        ${subdirsource}/attribute.cpp
)

source_group(details FILES ${PoutreCFSRC_DETAILS})
source_group(src FILES ${PoutreCFSRC_CPP})
source_group(header FILES ${PoutreCFSRC_PUBLICHEADERS})

set(PoutreCFSRC ${PoutreCFSRC_DETAILS}
        ${PoutreCFSRC_CPP}
        ${PoutreCFSRC_PUBLICHEADERS}
        attribute.cpp)


add_library(poutre_connected_filter ${PoutreCFSRC})
add_library(poutre_connected_filter::poutre_connected_filter ALIAS poutre_connected_filter)


target_link_libraries(poutre_connected_filter PRIVATE poutre2_options
        PRIVATE poutre2_warnings
        PRIVATE spdlog::spdlog
        PUBLIC poutre_base::poutre_base
        PUBLIC poutre_pixel_processing::poutre_pixel_processing
)


# force custom target before start
target_include_directories(poutre_connected_filter ${WARNING_GUARD} PUBLIC $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${PROJECT_BINARY_DIR}/include>)

target_compile_features(poutre_connected_filter PUBLIC cxx_std_23)

set_target_properties(
        poutre_connected_filter
        PROPERTIES VERSION ${PROJECT_VERSION}
        CXX_VISIBILITY_PRESET hidden
        VISIBILITY_INLINES_HIDDEN YES)
