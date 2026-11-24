# SPDX-FileCopyrightText: Copyright © DUNE Project contributors, see file AUTHORS.md
# SPDX-License-Identifier: LicenseRef-GPL-2.0-only-with-DUNE-exception OR LGPL-3.0-or-later

target_sources(dunevtk PRIVATE
  filesystem.cc)

if(DUNE_MODULE_ENABLE_TESTING)
  add_subdirectory(test)
endif()
