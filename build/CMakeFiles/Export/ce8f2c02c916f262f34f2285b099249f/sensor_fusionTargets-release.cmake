#----------------------------------------------------------------
# Generated CMake target import file for configuration "Release".
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "sensor_fusion::sensor_fusion" for configuration "Release"
set_property(TARGET sensor_fusion::sensor_fusion APPEND PROPERTY IMPORTED_CONFIGURATIONS RELEASE)
set_target_properties(sensor_fusion::sensor_fusion PROPERTIES
  IMPORTED_LINK_INTERFACE_LANGUAGES_RELEASE "CXX"
  IMPORTED_LOCATION_RELEASE "${_IMPORT_PREFIX}/lib/libsensor_fusion.a"
  )

list(APPEND _cmake_import_check_targets sensor_fusion::sensor_fusion )
list(APPEND _cmake_import_check_files_for_sensor_fusion::sensor_fusion "${_IMPORT_PREFIX}/lib/libsensor_fusion.a" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
