set(TARGET test_utils )

set( SOURCE
   time_test.cpp
   escape_test.cpp
   utils_test.cpp
   filesys_test.cpp
)

add_executable(${TARGET}
   ${SOURCE}
)

target_link_libraries (${TARGET}
   utils
   gtest
   gtest_main
)

target_compile_definitions( ${TARGET} PUBLIC 
   CURRENT_SRC_DIR=${CMAKE_CURRENT_SOURCE_DIR}
   SRC_DIR=${CMAKE_SOURCE_DIR}
)

if ( WIN32 )
   target_link_options( ${TARGET} PUBLIC "/WHOLEARCHIVE:utils" )
   add_dependencies(${TARGET} googletest)
endif()

add_test( ${TARGET} ${TARGET} )
