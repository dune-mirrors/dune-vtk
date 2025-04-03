dune_add_test(NAME dunevtk_test_reader_gridfunction
              SOURCES test-reader-gridfunction.cc
              LINK_LIBRARIES Dune::Vtk)

dune_add_test(NAME dunevtk_test_gridfunction
              SOURCES test-gridfunction.cc
              LINK_LIBRARIES Dune::Vtk)
