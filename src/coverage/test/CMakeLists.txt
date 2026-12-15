set(TARGET test_coverage )

set( SOURCE
   opencpp_test.cpp
   gcov_test.cpp
)

add_executable( ${TARGET}
   ${SOURCE}
)

target_link_libraries( ${TARGET}
   coverage
   gtest
   gtest_main
)

target_compile_definitions( ${TARGET} PUBLIC 
   GCOV_JSON_GZ="${CMAKE_SOURCE_DIR}/data/escape.cpp.gcov.json.gz" 
)

if ( WIN32 )
   target_link_options( ${TARGET} PUBLIC "/WHOLEARCHIVE:coverage" )
   add_dependencies(${TARGET} googletest)
endif()

add_test( ${TARGET} ${TARGET} )
