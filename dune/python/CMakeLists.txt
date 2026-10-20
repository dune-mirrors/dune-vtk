add_subdirectory(vtk)

if(DUNE_MODULE_ENABLE_TESTING)
  add_subdirectory(test)
endif()