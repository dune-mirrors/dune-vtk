dune_add_test(NAME dunevtk_test_map_datatypes
              SOURCES test-map-datatypes.cc
              LINK_LIBRARIES dunevtk)

dune_add_test(NAME dunevtk_test_function
              SOURCES test-function.cc
              LINK_LIBRARIES dunevtk)

dune_add_test(NAME dunevtk_test_mixedgrid
              SOURCES test-mixedgrid.cc
              LINK_LIBRARIES dunevtk
              CMAKE_GUARD "dune-functions_FOUND AND dune-uggrid_FOUND")

dune_add_test(NAME dunevtk_test_typededuction
              SOURCES test-typededuction.cc
              LINK_LIBRARIES dunevtk)

dune_add_test(NAME dunevtk_test_vtkwriter
              SOURCES test-vtkwriter.cc
              LINK_LIBRARIES dunevtk)