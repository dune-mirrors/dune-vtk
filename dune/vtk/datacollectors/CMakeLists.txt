#install headers
install(FILES
  celltypedatacollector.hh
  codimdatacollector.hh
  continuousdatacollector.hh
  discontinuousdatacollector.hh
  discontinuouslagrangedatacollector.hh
  lagrangedatacollector.hh
  quadraticdatacollector.hh
  spdatacollector.hh
  structureddatacollector.hh
  subdivisiondatacollector.hh
  unstructureddatacollector.hh
  yaspdatacollector.hh
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/dune/vtk/datacollectors)

add_subdirectory(test)
