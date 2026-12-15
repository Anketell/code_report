set(TARGET test_types )

set( SOURCE
   types_test.cpp
)

add_executable(${TARGET}
   ${SOURCE}
)

target_link_libraries (${TARGET}
   types
   gtest
   gtest_main
)

if ( WIN32 )
   target_link_options( ${TARGET} PUBLIC "/WHOLEARCHIVE:types" )
   add_dependencies(${TARGET} googletest)
endif()

add_test( ${TARGET} ${TARGET} )
