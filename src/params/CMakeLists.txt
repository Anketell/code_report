set( TARGET params )

set( SOURCE
   params.cpp
)

set( HEADERS
   params.h
)

add_library( ${TARGET} STATIC
   ${SOURCE}
   ${HEADERS}
)

target_link_libraries (${TARGET}
   utils
)

add_subdirectory( test )