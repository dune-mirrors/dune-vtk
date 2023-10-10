#install headers
install(FILES
  imagedatawriter.hh
  imagedatawriter.impl.hh
  rectilineargridwriter.hh
  rectilineargridwriter.impl.hh
  structuredgridwriter.hh
  structuredgridwriter.impl.hh
  unstructuredgridwriter.hh
  unstructuredgridwriter.impl.hh
  vtkimagedatawriter.hh
  vtkrectilineargridwriter.hh
  vtkstructuredgridwriter.hh
  vtkunstructuredgridwriter.hh
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/dune/vtk/writers)
