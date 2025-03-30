dune_add_test(NAME dunevtk_test_function_gridfunction
              SOURCES test-function-gridfunction.cc
              LINK_LIBRARIES Dune::Vtk)

dune_add_test(NAME dunevtk_test_function
              SOURCES test-function.cc
              LINK_LIBRARIES Dune::Vtk)
