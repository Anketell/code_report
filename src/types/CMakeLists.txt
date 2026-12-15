set( TARGET types )

set( SOURCE
   types.cpp
)

set( HEADERS
   types.h
)

add_library( ${TARGET} STATIC
   ${SOURCE}
   ${HEADERS}
)

add_subdirectory( test )