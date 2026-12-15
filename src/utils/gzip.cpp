//-----------------------------------------------------------------------------

#include <utils/gzip.h>

//-----------------------------------------------------------------------------

namespace cr::gzip
{

//-----------------------------------------------------------------------------

file::file( const char * file_name )
{
   m_zip_file = gzopen( file_name, "rb" );
}

//-----------------------------------------------------------------------------

file::~file( void )
{
   gzclose( m_zip_file );
}

//-----------------------------------------------------------------------------

int file::underflow( void )
{
   int len = gzread( m_zip_file, m_buffer, sizeof( m_buffer ) );

    if ( len > 0 )
    {
        setg( m_buffer, m_buffer, m_buffer + len );
        return traits_type::to_int_type( m_buffer[ 0 ] );
    }

    return traits_type::eof();
}

//-----------------------------------------------------------------------------

}
