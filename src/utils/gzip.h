//-----------------------------------------------------------------------------

#include <zlib.h>
#include <streambuf>

//-----------------------------------------------------------------------------

namespace cr::gzip
{

//-----------------------------------------------------------------------------

class file : public std::streambuf
{
   gzFile m_zip_file;
   char   m_buffer[ 8192 ];

protected:

   virtual int underflow( void ) override;

public:

   file( const char * file_name );
   virtual ~file( void ) override;
};

//-----------------------------------------------------------------------------

}
