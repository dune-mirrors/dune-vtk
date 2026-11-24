# SPDX-FileCopyrightText: Copyright © DUNE Project contributors, see file AUTHORS.md
# SPDX-License-Identifier: LicenseRef-GPL-2.0-only-with-DUNE-exception OR LGPL-3.0-or-later

dune_add_test(NAME dunevtk_test_lagrangedatacollector
              SOURCES test-lagrangedatacollector.cc
              LINK_LIBRARIES Dune::Vtk)
