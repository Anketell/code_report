//-----------------------------------------------------------------------------
//
// Copyright (C) 2021 Lucid Systems Pty Ltd - All Rights Reserved
//
//-----------------------------------------------------------------------------

#include <utils/filesys.h>
#include <unistd.h>
#include <limits.h>
#include <stdexcept>
#include <sys/stat.h>
#include <sys/sendfile.h>
#include <fcntl.h>
#include <cstring>

//-----------------------------------------------------------------------------

namespace cr::filesys
{

//-----------------------------------------------------------------------------

bool exists( const char * path )
{
   return access( path, F_OK ) == 0;
}

//-----------------------------------------------------------------------------

void remove( const char * path )
{
   if ( unlink( path ) != 0 )
   {
      if ( errno != ENOENT )
      {
         throw std::runtime_error( "Error (" + std::string( strerror( errno ) ) +
                                 ") unlink: " + path );
      }
   }
}

//-----------------------------------------------------------------------------

void copy_file( const std::string & src, const std::string & dest )
{
   make_parent_path( dest );

   int in_fd = open( src.c_str(), O_RDONLY );
   if ( in_fd < 0 )
   {
      throw std::runtime_error( "Error (" + std::string( strerror( errno ) ) +
                              ") open: " + src );
   }

   struct stat st;
   if ( fstat( in_fd, &st ) < 0 )
   {
      close( in_fd );
      throw std::runtime_error( "Error (" + std::string( strerror( errno ) ) +
                                 ") stat: " + src );
   }

   int out_fd = open( dest.c_str(), O_WRONLY | O_CREAT | O_TRUNC );
   if ( out_fd < 0 )
   {
      close( in_fd );
      throw std::runtime_error( "Error (" + std::string( strerror( errno ) ) +
                              ") open: " + dest );
   }

   int rc = sendfile( out_fd, in_fd, nullptr, st.st_size );

   close( in_fd );
   close( out_fd );

   if ( rc < st.st_size )
   {
      throw std::runtime_error( "Error (" + std::string( strerror( errno ) ) +
                              ") sendfile: " + dest );
   }
}

//-----------------------------------------------------------------------------

void copy_tree( const std::string & src, const std::string & dest )
{
   find ff( src, { "*" } );
   for ( auto file : ff )
   {
      std::string dest_file = dest + "/" + file.substr( src.length(), std::string::npos );
      copy_file( file, dest_file );
   }
}

//-----------------------------------------------------------------------------

std::string temp_directory( void )
{
   return "/tmp/";
}

//-----------------------------------------------------------------------------

std::string cwd( void )
{
   char buffer[ PATH_MAX ];
   getcwd( buffer, sizeof( buffer ) );
   return buffer;
}

//-----------------------------------------------------------------------------

std::string get_install_directory( void )
{
   return INSTALL_DIRECTORY;
}


//-----------------------------------------------------------------------------

bool path_is_directory( const std::string & path )
{
   struct stat st;

   if ( stat( path.c_str(), &st ) != 0 )
      return false;

   return S_ISDIR( st.st_mode );
}

//-----------------------------------------------------------------------------

void make_path( const std::string & path )
{
   if ( path_is_directory( path ) )
      return;

   auto pos = path.find_last_of( "/" );
   if ( pos != std::string::npos )
      make_path( path.substr( 0, pos ) );

   if ( pos == path.length() - 1 )
      return;

   if ( mkdir( path.c_str(), 0777 ) == -1 )
   {
      throw std::runtime_error( "Error (" + std::string( strerror( errno ) ) +
                                ") make_path: " + path );
   }
}

//-----------------------------------------------------------------------------

void make_parent_path( const std::string & path )
{
   auto pos = path.find_last_of( "/" );
   if ( pos != std::string::npos )
      make_path( path.substr( 0, pos ) );
}

//-----------------------------------------------------------------------------

std::string canonicalise_path( const char * path )
{
   char buffer[ PATH_MAX ];
   if ( realpath( path, buffer ) == 0 )
   {
      int err = errno;
      if ( err != ENOENT )
      {
         throw std::runtime_error( "Error (" + std::string( strerror( err ) ) +
                                 ") realpath: " + path );
      }
   }

   std::string canon( buffer );
   
   if ( canon[ canon.length() - 1 ] )
      canon += "/";

   return canon;
}

//-----------------------------------------------------------------------------

find::find( const std::string & path, const pattern_list_t & pattern_list ) :
m_path( path ),
m_pattern_list( pattern_list )
{
}

//-----------------------------------------------------------------------------

const std::string    find::iterator::null_path;
const pattern_list_t find::iterator::null_pattern;

//-----------------------------------------------------------------------------

find::iterator::iterator( const std::string & path, const pattern_list_t & pattern_list ) :
m_pattern_list( pattern_list ),
m_path( path )
{
   init_dir();
   next_file();
}

//-----------------------------------------------------------------------------

find::iterator::~iterator(void)
{
   for ( auto & dir : m_dir_stack )
   {
      if ( dir.index == INVALID )
         break;

      globfree( &dir.glob );
      dir.index = INVALID;
   }

   globfree( &m_glob );
   m_index = INVALID;
}

//-----------------------------------------------------------------------------

std::string find::iterator::full_path( void ) const
{
   const char * path = m_path.c_str();

   for ( auto & dir : m_dir_stack )
   {
      if ( dir.index == INVALID )
         break;

      path = dir.glob.gl_pathv[ dir.index ];
   }

   return path;
}

//-----------------------------------------------------------------------------

std::string find::iterator::operator*( void ) const
{
   if ( m_index == INVALID )
      return "";

   return m_glob.gl_pathv[ m_index ];
}

//-----------------------------------------------------------------------------

bool find::iterator::next_child_dir( dir_t & dir )
{
   struct stat st;

   do
   {
      if (!lstat( dir.glob.gl_pathv[ dir.index ], &st) && !S_ISLNK( st.st_mode ) )
         return true;
   } while ( ++dir.index < dir.glob.gl_pathc );

   globfree( &dir.glob );
   dir.index = INVALID;

   return false;
}

//-----------------------------------------------------------------------------

void find::iterator::init_dir( void )
{
   m_dir_stack.push_back( { {}, INVALID, full_path() } );
   m_pattern_it = m_pattern_list.begin();
}

//-----------------------------------------------------------------------------

void find::iterator::next_dir( void )
{
   while ( !m_dir_stack.empty() )
   {
      dir_t & dir = m_dir_stack.back();

      if ( dir.index == INVALID )
      {
         if ( !glob((dir.path + "/*" ).c_str(), GLOB_ONLYDIR, nullptr, &dir.glob ) )
         {
            dir.index = 0;
            if ( next_child_dir( dir ) )
            {
               init_dir();
               break;
            }
         }
      }
      else
      {
         if ( ++dir.index < dir.glob.gl_pathc )
         {
            if ( next_child_dir( dir ) )
            {
               init_dir();
               break;
            }
         }
         else
         {
            globfree( &dir.glob );
            dir.index = INVALID;
         }
      }
      if ( dir.index == INVALID )
         m_dir_stack.pop_back();
   }
}

//-----------------------------------------------------------------------------

void find::iterator::next_file( void )
{
   for ( ;; )
   {
      if ( m_index == INVALID )
      {
         if ( m_pattern_it == m_pattern_list.end() )
            break;

         if ( !glob( ( full_path() + "/" + *m_pattern_it ).c_str(), 0, nullptr, &m_glob ) )
         {
            m_index = 0;
            break;
         }
      }
      else
      {
         if ( ++m_index < m_glob.gl_pathc )
            break;

         globfree( &m_glob );
         m_index = INVALID;
      }
      if ( ++m_pattern_it == m_pattern_list.end() )
         next_dir();
   }
}

//-----------------------------------------------------------------------------

find::iterator & find::iterator::operator++( void )
{
   next_file();
   return *this;
}

//-----------------------------------------------------------------------------

bool find::iterator::operator == ( const iterator & it ) const
{
   if (m_index == INVALID)
      return it.m_index == INVALID;

   return **this == *it;
}

//-----------------------------------------------------------------------------

bool find::iterator::operator != ( const iterator & it ) const
{
   return !( *this == it );
}

//-----------------------------------------------------------------------------

}
