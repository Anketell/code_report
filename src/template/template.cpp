//-----------------------------------------------------------------------------

#include <template/template.h>
#include <istream>
#include <ostream>
#include <regex>

//-----------------------------------------------------------------------------

namespace tmpl
{

//-----------------------------------------------------------------------------

void expand( std::istream & tmpl, std::ostream & out, symbol_table_t & symbol_table )
{
   static std::regex symbol_re( "\\{\\{([A-Za-z_][A-Za-z_0-9]*)\\}\\}" );

   if ( !tmpl.good() )
      throw std::runtime_error( "Bad template stream" );

   if ( !out.good() )
      throw std::runtime_error( "Bad output stream" );

   char  buffer[ 1000 ];

   for ( ;; )
   {
      tmpl.getline( buffer, sizeof( buffer ) );
      std::string line = buffer;

      for ( ;; )
      {
         std::smatch match;

         if ( std::regex_search( line, match, symbol_re ) )
         {
            std::string symbol = match[ 1 ];

            out << match.prefix()
                << symbol_table[ symbol ];

            line = match.suffix();
         }
         else
         {
            out << line;
            break;
         }
      }
      if ( tmpl.eof() )
         break;

      out << std::endl;
   }
}

//-----------------------------------------------------------------------------

}
