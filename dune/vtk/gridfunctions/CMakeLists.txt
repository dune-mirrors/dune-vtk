#install headers
install(FILES
  common.hh
  componentmapper.hh
  continuousgridfunction.hh
  gridfunction.hh
  lagrangegridfunction.hh
  localfunction.hh
  rangeproxy.hh
  rangetype.hh
  vtkfunctionwrapper.hh
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/dune/vtk/gridfunctions)

add_subdirectory(test)