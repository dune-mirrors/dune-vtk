target_sources(dunevtk PRIVATE
  types.cc)

#install headers
install(FILES
  datacollectorinterface.hh
  datacollectorinterface.impl.hh
  defaultvtkfunction.hh
  filereader.hh
  filewriter.hh
  function.hh
  gridcreatorinterface.hh
  legacyvtkfunction.hh
  localfunction.hh
  localfunctioninterface.hh
  pvdwriter.hh
  pvdwriter.impl.hh
  timeserieswriter.hh
  timeserieswriter.impl.hh
  types.hh
  vtkreader.hh
  vtkreader.impl.hh
  vtktimeserieswriter.hh
  vtkwriter.hh
  vtkwriterbase.hh
  vtkwriterbase.impl.hh
  vtkwriterinterface.hh
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/dune/vtk)

add_subdirectory(datacollectors)
add_subdirectory(gridcreators)
add_subdirectory(gridfunctions)
add_subdirectory(test)
add_subdirectory(utility)
add_subdirectory(writers)
