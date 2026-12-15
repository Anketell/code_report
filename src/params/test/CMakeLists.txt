set(TARGET test_params )

set( SOURCE
   params_test.cpp
)

add_executable(${TARGET}
   ${SOURCE}
)

target_link_libraries (${TARGET}
   params
   gtest
   gtest_main
)

if ( WIN32 )
   target_link_options( ${TARGET} PUBLIC "/WHOLEARCHIVE:params" )
   add_dependencies(${TARGET} googletest)
endif()

add_test( ${TARGET} ${TARGET} )
