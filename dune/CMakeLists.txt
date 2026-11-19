# SPDX-FileCopyrightText: Copyright © DUNE Project contributors, see file AUTHORS.md
# SPDX-License-Identifier: LicenseRef-GPL-2.0-only-with-DUNE-exception OR LGPL-3.0-or-later

# install headers from all subdirectories, except for the tests
install(DIRECTORY vtk/
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/dune/vtk
  FILES_MATCHING PATTERN "*.hh"
  PATTERN "test" EXCLUDE
)
add_subdirectory(vtk)

# if Python bindings are enabled, include necessary sub directories.
if(DUNE_ENABLE_PYTHONBINDINGS)
  add_subdirectory(python)
endif()
