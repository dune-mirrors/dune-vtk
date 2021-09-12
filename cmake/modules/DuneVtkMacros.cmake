find_package(ZLIB)

set(HAVE_VTK_ZLIB ${ZLIB_FOUND})
if(ZLIB_FOUND)
  dune_register_package_flags(LIBRARIES "ZLIB::ZLIB")
endif()
