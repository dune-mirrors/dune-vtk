add_subdirectory(dune)

dune_python_configure_bindings(
  PATH "."
  PACKAGENAME vtk
  CMAKE_METADATA_FLAGS DUNE_OPTS_FILE
  INSTALL_TARGET install_python_package_vtk
)
if(POLICY CMP0087)
  cmake_policy(SET CMP0087 NEW)
endif()
