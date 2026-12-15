set( TARGET template )

set( SOURCE
   template.cpp
)

set( HEADERS
   template.h
)

add_library( ${TARGET} STATIC
   ${SOURCE}
   ${HEADERS}
)

add_subdirectory( test )