############################################################################
# Copyright (c) Thomas Retornaz                                            #
#                                                                          #
# Distributed under the terms of the BSD 3-Clause License.                 #
#                                                                          #
# The full license is in the file LICENSE, distributed with this software. #
############################################################################
set(subdirsource ${PROJECT_SOURCE_DIR}/connected_filter)

# Test project
set(PoutreCFTestSRC
        ${subdirsource}/mreconstruct.cpp
        ${subdirsource}/extrema.cpp
        ${subdirsource}/leveling.cpp
        ${subdirsource}/attribute.cpp
)

add_executable(poutre_connected_filter_tests ${PoutreCFTestSRC})

target_link_libraries(
        poutre_connected_filter_tests
        PRIVATE poutre2::poutre2_warnings
        poutre2::poutre2_options
        spdlog::spdlog
        Catch2::Catch2WithMain
        PUBLIC poutre_base::poutre_base
        PUBLIC poutre_pixel_processing::poutre_pixel_processing
        PUBLIC poutre_low_level_morpho::poutre_low_level_morpho
        PUBLIC poutre_connected_filter::poutre_connected_filter
)

if (NOT EMSCRIPTEN)
    find_package(Threads)
    target_link_libraries(poutre_connected_filter_tests
            PUBLIC Threads::Threads)
endif()

add_definitions(-D_GLIBCXX_USE_CXX11_ABI)

IF(POUTRE_CI)
    set_target_properties(poutre_connected_filter_tests PROPERTIES COMPILE_FLAGS -DPOUTRE_CI)
ENDIF()

set_target_properties(poutre_connected_filter_tests PROPERTIES VERSION "0.0.1"
CXX_VISIBILITY_PRESET hidden
VISIBILITY_INLINES_HIDDEN YES)

if(WIN32 AND BUILD_SHARED_LIBS)
    add_custom_command(
            TARGET poutre_connected_filter_tests
            PRE_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_RUNTIME_DLLS:poutre_connected_filter_tests> $<TARGET_FILE_DIR:poutre_connected_filter_tests>
            COMMAND_EXPAND_LISTS)
endif()

# automatically discover tests that are defined in catch based test files you can modify the unittests. Set TEST_PREFIX
# to whatever you want, or use different for different binaries
catch_discover_tests(
        poutre_connected_filter_tests
        TEST_PREFIX
        "unittests."
        REPORTER
        XML
        OUTPUT_DIR
        .
        OUTPUT_PREFIX
        "unittests."
        OUTPUT_SUFFIX
        .xml)