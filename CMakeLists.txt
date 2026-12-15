cmake_minimum_required( VERSION 3.10 FATAL_ERROR )

cmake_policy( SET CMP0091 NEW )
set( CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreadedDLL" )

project( code_report )

file( READ "scripts/VERSION" VERSION )
add_compile_definitions( VERSION="${VERSION}" )

enable_testing()

set( CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake" )

set( NUGET_REPO $ENV{_SERVICE_NUGET_REPO})
set( NUGET_OUTPUT_DIR "${CMAKE_BINARY_DIR}/third-party" )

set( PROTOBUF_VER 3.19.6 )

set( CMAKE_CXX_STANDARD 26 )

include_directories( "${CMAKE_SOURCE_DIR}/src" )
include_directories( "${CMAKE_SOURCE_DIR}/third-party" )

if ( MSVC )

#   include_directories( "${NUGET_OUTPUT_DIR}/Lucid.Datenstrom/native/include" )
#   link_directories( "${NUGET_OUTPUT_DIR}/Lucid.Datenstrom/native/lib/x64" )

   set( CMAKE_CXX_FLAGS_RELWITHDEBINFO "${CMAKE_CXX_FLAGS_RELWITHDEBINFO} /Od /Ob0" )

   include( googletest )
   include( nuget )

   add_compile_options( /Zc:__cplusplus )
   add_link_options( /Brepro )
   add_subdirectory( win32 )

   include_directories( "${CMAKE_SOURCE_DIR}/win32" )

endif()

if ( LINUX )

   add_compile_options( -freflection )

#   include_directories( "/usr/include/datenstrom" )
#   link_directories( "/usr/lib64/datenstrom" )

   if(CMAKE_BUILD_TYPE STREQUAL "Coverage")
      include("coverage")
   endif(CMAKE_BUILD_TYPE STREQUAL "Coverage")

   add_subdirectory( linux )

   include_directories( "${CMAKE_SOURCE_DIR}/linux" )

endif()

add_subdirectory( src )
