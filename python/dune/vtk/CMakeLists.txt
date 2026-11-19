# SPDX-FileCopyrightText: Copyright © DUNE Project contributors, see file AUTHORS.md
# SPDX-License-Identifier: LicenseRef-GPL-2.0-only-with-DUNE-exception OR LGPL-3.0-or-later

add_python_targets(vtk
  __init__
)
dune_add_pybind11_module(NAME _vtk)
target_link_libraries(_vtk PUBLIC Dune::Vtk)
if(SKBUILD)
  install(TARGETS _vtk LIBRARY DESTINATION python/dune/vtk)
endif()
