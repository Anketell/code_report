set(TARGET test_template )

set( SOURCE
   template_test.cpp
)

add_executable(${TARGET}
   ${SOURCE}
)

target_link_libraries (${TARGET}
   template
   gtest
   gtest_main
)

if ( WIN32 )
   target_link_options( ${TARGET} PUBLIC "/WHOLEARCHIVE:template" )
   add_dependencies(${TARGET} googletest)
endif()

add_test( ${TARGET} ${TARGET} )
