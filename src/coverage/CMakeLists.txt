set( TARGET coverage )

if ( WIN32 )
   set( protobuf_DIR "${NUGET_OUTPUT_DIR}/Google.Protobuf/native/cmake" )
   find_package( ProtoBuf CONFIG REQUIRED )

   include_directories( "${NUGET_OUTPUT_DIR}/Google.Protobuf/native/include" )
   link_directories( "${NUGET_OUTPUT_DIR}/Google.Protobuf/native/lib" )

endif()

if ( LINUX )
   include ( FindProtobuf )

   include_directories( "/usr/include/datenstrom" )
   link_directories( "/usr/lib64/datenstrom" )

endif()

include_directories(${CMAKE_CURRENT_BINARY_DIR})

set( SOURCE
   coverage.cpp
   opencpp.cpp
   gcov.cpp
   CoverageData.proto
)

set( HEADERS
   coverage.h
   opencpp.h
   gcov.h
)

add_library( ${TARGET} STATIC
   ${SOURCE}
   ${HEADERS}
)

protobuf_generate(
   LANGUAGE cpp
   TARGET ${TARGET}
   PROTOS CoverageData.proto
)

target_link_libraries ( ${TARGET}
   protobuf
   utils
)

add_subdirectory( test )
