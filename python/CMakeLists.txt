add_subdirectory(dune)

dune_python_install_package(
  PATH "."                                           # relative path containing the package
  DEPENDS _vtk
  CMAKE_METADATA_FILE dune/vtk/metadata.cmake        # metadata file to generate
  CMAKE_METADATA_FLAGS DUNE_OPTS_FILE
)
if(POLICY CMP0087)
  cmake_policy(SET CMP0087 NEW)
endif()
