# SPDX-FileCopyrightText: Copyright © DUNE Project contributors, see file AUTHORS.md
# SPDX-License-Identifier: LicenseRef-GPL-2.0-only-with-DUNE-exception OR LGPL-3.0-or-later

# link all tests against Dune::Vtk
link_libraries(Dune::Vtk)

dune_add_test(NAME dunevtk_test_map_datatypes
              SOURCES test-map-datatypes.cc)

dune_add_test(NAME dunevtk_test_function
              SOURCES test-function.cc)

dune_add_test(NAME dunevtk_test_hybridgrids
              SOURCES test-hybridgrids.cc
              CMAKE_GUARD "dune-functions_FOUND AND dune-uggrid_FOUND")

dune_add_test(NAME dunevtk_test_mixedgrid
              SOURCES test-mixedgrid.cc
              CMAKE_GUARD "dune-functions_FOUND AND dune-uggrid_FOUND")

dune_add_test(NAME dunevtk_test_subdivision
              SOURCES test-subdivision.cc
              CMAKE_GUARD dune-functions_FOUND)

dune_add_test(NAME dunevtk_test_typededuction
              SOURCES test-typededuction.cc)

dune_add_test(NAME dunevtk_test_vtkwriter
              SOURCES test-vtkwriter.cc)

dune_add_test(NAME dunevtk_test_writeelement
              SOURCES test-writeelement.cc
              CMAKE_GUARD dune-uggrid_FOUND)
