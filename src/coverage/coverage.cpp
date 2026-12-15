//-----------------------------------------------------------------------------

#include <coverage/coverage.h>
#include <coverage/opencpp.h>
#include <coverage/gcov.h>
#include <istream>

//-----------------------------------------------------------------------------

namespace coverage
{

//-----------------------------------------------------------------------------

std::istream & operator >> ( std::istream & in, data_t & data )
{
   if ( !in.good() )
      throw std::runtime_error( "Bad coverage stream" );

   uint32_t fid;
   
   in.read( reinterpret_cast< char * >( &fid ), sizeof( fid ) );

   if ( in.gcount() != sizeof( fid ) )
      throw std::runtime_error( "Bad file format" );

   switch ( fid )
   {
      case coverage::opencpp::cov_id:
         in >> static_cast< coverage::opencpp::data_t & >( data );
         break;

      case coverage::gcov::json_gz_id:
         in >> static_cast< coverage::gcov::data_t & >( data );
         break;

      default:
         throw std::runtime_error( "Unknown file signature" );
   }

   return in;
}

//-----------------------------------------------------------------------------
}