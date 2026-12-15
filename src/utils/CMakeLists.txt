set( TARGET common_utils )

set( SOURCE
   time.cpp
   escape.cpp
   utils.cpp
   timestamp.cpp
   gzip.cpp
)

set( HEADERS
   time.h
   escape.h
   utils.h
   timestamp.h
   gzip.h
   meta_serial.h
)

add_library( ${TARGET} STATIC
   ${SOURCE}
   ${HEADERS}
)

target_link_Libraries( ${TARGET}
   z
)

add_subdirectory( test )