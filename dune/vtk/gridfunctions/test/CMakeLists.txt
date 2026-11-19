# SPDX-FileCopyrightText: Copyright © DUNE Project contributors, see file AUTHORS.md
# SPDX-License-Identifier: LicenseRef-GPL-2.0-only-with-DUNE-exception OR LGPL-3.0-or-later

dune_add_test(NAME dunevtk_test_reader_gridfunction
              SOURCES test-reader-gridfunction.cc
              LINK_LIBRARIES Dune::Vtk)

dune_add_test(NAME dunevtk_test_gridfunction
              SOURCES test-gridfunction.cc
              LINK_LIBRARIES Dune::Vtk)

dune_add_test(NAME dunevtk_test_componentmapping
              SOURCES test-componentmapping.cc
              LINK_LIBRARIES Dune::Vtk)
