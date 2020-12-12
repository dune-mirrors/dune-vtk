dune_add_test(SOURCES test-typededuction.cc
  LINK_LIBRARIES dunevtk)

dune_add_test(SOURCES test-vtkwriter.cc
  LINK_LIBRARIES dunevtk)

dune_add_test(SOURCES test-vtkreader.cc
  LINK_LIBRARIES dunevtk)
