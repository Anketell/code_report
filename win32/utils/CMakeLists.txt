set( TARGET utils )

set( SOURCE
   fs.cpp
)

set( HEADERS
)

add_library( ${TARGET} STATIC
   ${SOURCE}
   ${HEADERS}
)

target_link_Libraries( ${TARGET}
   common_utils
   shlwapi
)
