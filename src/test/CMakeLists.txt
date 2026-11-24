# SPDX-FileCopyrightText: Copyright © DUNE Project contributors, see file AUTHORS.md
# SPDX-License-Identifier: LicenseRef-GPL-2.0-only-with-DUNE-exception OR LGPL-3.0-or-later

# link all tests against Dune::Vtk
link_libraries(Dune::Vtk)

dune_add_test(NAME dunevtk_reader_writer_test
              SOURCES reader_writer_test.cc)

dune_add_test(NAME dunevtk_parallel_reader_writer_test
              SOURCES parallel_reader_writer_test.cc)

dune_add_test(NAME dunevtk_mixed_element_test
              SOURCES mixed_element_test.cc)
