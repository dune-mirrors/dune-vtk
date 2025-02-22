# link all tests against Dune::Vtk
link_libraries(Dune::Vtk)

dune_add_test(NAME dunevtk_test_arguments
              SOURCES test-arguments.cc)

dune_add_test(NAME dunevtk_test_lagrange1
              SOURCES test-lagrange.cc
              COMPILE_DEFINITIONS "CHECKDIM=1")

dune_add_test(NAME dunevtk_test_lagrange2
              SOURCES test-lagrange.cc
              COMPILE_DEFINITIONS "CHECKDIM=2")

dune_add_test(NAME dunevtk_test_lagrange3
              SOURCES test-lagrange.cc
              COMPILE_DEFINITIONS "CHECKDIM=3")
