target_sources(dunevtk PRIVATE
  filesystem.cc)

if(DUNE_MODULE_ENABLE_TESTING)
  add_subdirectory(test)
endif()