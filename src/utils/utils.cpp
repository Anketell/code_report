//-----------------------------------------------------------------------------

#include <utils/utils.h>
#include <utils/escape.h>
#include <utils/time.h>
#include <sstream>
#include <regex>

//-----------------------------------------------------------------------------

namespace cr
{

//-----------------------------------------------------------------------------

std::string encode( std::istream & in )
{
   std::stringstream out;

   char buffer[ 1000 ];

   for ( ;; )
   {
      in.getline( buffer, sizeof( buffer ) );
      out << html::escape( buffer );
      if ( in.eof() )
         break;
      out << std::endl;
   }

   return out.str();
}

//-----------------------------------------------------------------------------

uint32_t calc_coverage( uint32_t executed_lines, uint32_t total_lines )
{
   return ( executed_lines * 100 + total_lines / 2 ) / total_lines;
}

//-----------------------------------------------------------------------------

std::string get_report_page( const std::string & source )
{
   std::string report_page = source + ".html";

   auto pos = report_page.find_first_of( "\\/" );
   while ( pos != std::string::npos )
   {
      report_page.replace( pos, 1, "_" );
      pos = report_page.find_first_of( "\\/", pos );
   }

   return report_page;
}

//-----------------------------------------------------------------------------

void generate_file_coverage( const coverage::line_vec_t & lines,
                             std::string                & executed,
                             std::string                & not_executed )
{
   executed.clear();
   not_executed.clear();

   auto it = lines.begin();
   if ( it == lines.end() )
      return;

   auto from = *it;
   auto to   = *it;

   std::string * list = from.has_been_executed ? &executed : &not_executed;

   *list += std::to_string( from.number );

   for ( ++it; it != lines.end(); ++it )
   {
      if ( it->has_been_executed != to.has_been_executed || it->number != to.number + 1 )
      {
         if ( from.number != to.number )
            *list += "-" + std::to_string( to.number );

         from = *it;

         list = from.has_been_executed ? &executed : &not_executed;

         if ( !list->empty() )
            *list += ",";

         *list += std::to_string( from.number );
      }
      to = *it;
   }

   if ( from.number != to.number )
      *list += "-" + std::to_string( to.number );
}

//-----------------------------------------------------------------------------

std::string date_time( void )
{
   time_t    t;
   struct tm tm;

   ::time( &t );

   char buffer[ time::datetime_len ];

   time::gmtime( &t, &tm );
   time::format_iso_8601( &tm, buffer );

   return std::regex_replace( buffer, std::regex( " |-|:" ), "" );
}

//-----------------------------------------------------------------------------

}
