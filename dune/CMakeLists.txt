# install headers from all subdirectories
install(DIRECTORY
    vtk/
    vtk/datacollectors
    vtk/gridcreators
    vtk/gridfunctions
    vtk/utility
    vtk/writers
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/dune/vtk
  FILES_MATCHING PATTERN "*.hh"
)
add_subdirectory(vtk)

# if Python bindings are enabled, include necessary sub directories.
if(DUNE_ENABLE_PYTHONBINDINGS)
  add_subdirectory(python)
endif()
