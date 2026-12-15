set( TARGET code_report )

if ( WIN32 )

   include_directories( "${NUGET_OUTPUT_DIR}/Google.Protobuf/native/include" )
   link_directories( "${NUGET_OUTPUT_DIR}/Google.Protobuf/native/lib" )

endif()

if ( LINUX )

   include_directories( "/usr/include/datenstrom" )
   link_directories( "/usr/lib64/datenstrom" )

endif()

set( SOURCE
   code_report.cpp
)

set( HEADERS
)

add_executable( ${TARGET}
   ${SOURCE}
   ${HEADERS}
)

target_link_Libraries( ${TARGET}
   params
   coverage
   template
   types
   utils
)

if ( WIN32 )

   set( DLL_LIST
      "${NUGET_OUTPUT_DIR}/Lucid.Retkadro/native/bin/rk_util.dll"
      "${NUGET_OUTPUT_DIR}/Lucid.Retkadro/native/bin/rk_http.dll"
      "${NUGET_OUTPUT_DIR}/Lucid.Datenstrom/native/bin/x64/ds_util.dll"
   )

   foreach( dll ${DLL_LIST} )
      add_custom_command(TARGET ${TARGET} POST_BUILD
         COMMAND ${CMAKE_COMMAND} -E copy
            "${dll}"
            "${CMAKE_CURRENT_BINARY_DIR}/RelWithDebInfo/"
      )
   endforeach( dll )

endif()
