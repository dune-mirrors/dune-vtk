target_sources(dunevtk PRIVATE
  types.cc)

add_subdirectory(datacollectors)
add_subdirectory(gridcreators)
add_subdirectory(gridfunctions)
add_subdirectory(utility)
add_subdirectory(writers)

if(DUNE_MODULE_ENABLE_TESTING)
  add_subdirectory(test)
endif()