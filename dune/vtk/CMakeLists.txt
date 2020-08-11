dune_add_library("vtktypes" OBJECT
  types.cc)

#install headers
install(FILES
  datacollectorinterface.hh
  datacollectorinterface.impl.hh
  defaultvtkfunction.hh
  filereader.hh
  filewriter.hh
  forward.hh
  gridcreatorinterface.hh
  legacyvtkfunction.hh
  pvdwriter.hh
  pvdwriter.impl.hh
  function.hh
  localfunction.hh
  localfunctioninterface.hh
  reader.hh
  reader.impl.hh
  timeserieswriter.hh
  timeserieswriter.impl.hh
  types.hh
  writer.hh
  writerinterface.hh
  writerinterface.impl.hh
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/dune/vtkwriter)

add_subdirectory(datacollectors)
add_subdirectory(gridcreators)
add_subdirectory(test)
add_subdirectory(utility)
add_subdirectory(writers)
