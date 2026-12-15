//-----------------------------------------------------------------------------

#include <utils/fs.h>
#include <shlwapi.h>
#include <stdexcept>

//-----------------------------------------------------------------------------

bool path_is_directory( const std::string & path )
{
   return PathIsDirectoryA( path.c_str() );
}

//-----------------------------------------------------------------------------

void make_path( const std::string & path )
{
   if ( PathIsDirectoryA( path.c_str() ) )
      return;

   auto pos = path.find_last_of( "\\/" );
   if ( pos != std::string::npos )
      make_path( path.substr( 0, pos ) );

   if ( pos == path.length() - 1 )
      return;

   if ( !CreateDirectoryA( path.c_str(), nullptr ) )
   {
      int error = GetLastError();
      throw std::runtime_error( "Error (" + std::to_string( error ) +
                                ") CreateDirectory: " + path );
   }
}

//-----------------------------------------------------------------------------

void make_parent_path( const std::string & path )
{
   auto pos = path.find_last_of( "\\/" );
   if ( pos != std::string::npos )
      make_path( path.substr( 0, pos ) );
}

//-----------------------------------------------------------------------------

std::string canonicalise_path( const char * path )
{
   char buffer[ MAX_PATH ];
   if ( GetFullPathNameA( path, sizeof( buffer ), buffer, nullptr ) == 0 )
      throw std::runtime_error( "GetFullPathName failed" );

   PathAddBackslashA( buffer );

   return buffer;
}

//-----------------------------------------------------------------------------
