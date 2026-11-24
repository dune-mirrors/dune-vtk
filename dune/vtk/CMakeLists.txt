# SPDX-FileCopyrightText: Copyright © DUNE Project contributors, see file AUTHORS.md
# SPDX-License-Identifier: LicenseRef-GPL-2.0-only-with-DUNE-exception OR LGPL-3.0-or-later

target_sources(dunevtk PRIVATE
  types.cc)

add_subdirectory(datacollectors)
add_subdirectory(gridcreators)
add_subdirectory(gridfunctions)
add_subdirectory(utility)
add_subdirectory(writers)

if(DUNE_MODULE_ENABLE_TESTING)
  add_subdirectory(test)
endif()