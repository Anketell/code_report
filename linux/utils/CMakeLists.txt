set( TARGET utils )

set( SOURCE
   filesys.cpp
)

set( HEADERS
   filesys.h
)

add_library( ${TARGET} STATIC
   ${SOURCE}
   ${HEADERS}
)

target_compile_definitions( ${TARGET} PUBLIC INSTALL_DIRECTORY="${INSTALL_DIRECTORY}" )

target_link_Libraries( ${TARGET}
   common_utils
)
