# SPDX-FileCopyrightText: Copyright © DUNE Project contributors, see file AUTHORS.md
# SPDX-License-Identifier: LicenseRef-GPL-2.0-only-with-DUNE-exception OR LGPL-3.0-or-later

cmake_minimum_required(VERSION 3.16)
project(dune-vtk
  VERSION 2.12
  DESCRIPTION "File reader and writer for the VTK Format"
  HOMEPAGE_URL "https://gitlab.dune-project.org/extensions/dune-vtk"
  LANGUAGES CXX)

if(NOT (dune-common_DIR OR dune-common_ROOT OR
      "${CMAKE_PREFIX_PATH}" MATCHES ".*dune-common.*"))
    string(REPLACE  ${CMAKE_PROJECT_NAME} dune-common dune-common_DIR
      ${PROJECT_BINARY_DIR})
endif()

find_package(dune-common REQUIRED)
list(APPEND CMAKE_MODULE_PATH ${dune-common_MODULE_PATH})

include(DuneMacros)

if(dune-common_VERSION VERSION_GREATER_EQUAL 2.11)
  # deactivate global include-directories
  dune_policy(SET DP_DEFAULT_INCLUDE_DIRS NEW)
  # deactivate global calls to add_dune_all_flags in tests
  dune_policy(SET DP_TEST_ADD_ALL_FLAGS NEW)
  # do not making all suggested dependencies required automatically
  dune_policy(SET DP_SUGGESTED_MODULE_DEPENDENCIES_REQUIRED_DOWNSTREAM NEW)
endif()

# start a dune project with information from dune.module
dune_project()

# create a library for dune-vtk
dune_add_library(dunevtk
  EXPORT_NAME Vtk
  LINK_LIBRARIES Dune::Grid Dune::LocalFunctions)

if(dune-common_VERSION VERSION_GREATER_EQUAL 2.11)
  # set include directories for dunevtk library
  dune_default_include_directories(dunevtk PUBLIC)
endif()

find_package(ZLIB)
if(HAVE_VTK_ZLIB)
  target_link_libraries(dunevtk PUBLIC ZLIB::ZLIB)
  target_compile_definitions(dunevtk PUBLIC HAVE_VTK_ZLIB=1)
  set(DUNE_CUSTOM_PKG_CONFIG_SECTION "find_dependency(ZLIB)")
endif()

add_subdirectory(src)
add_subdirectory(dune)
add_subdirectory(doc)

# if Python bindings are enabled, include necessary sub directories.
if(DUNE_ENABLE_PYTHONBINDINGS)
  add_subdirectory(python)
endif()

# finalize the dune project, e.g. generating config.h etc.
finalize_dune_project()
