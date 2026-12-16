//-----------------------------------------------------------------------------

#include <coverage/gcov.h>
#include <utils/gzip.h>
#include <utils/meta_json.h>
#include <iostream>

//-----------------------------------------------------------------------------

using json = nlohmann::json;

//-----------------------------------------------------------------------------

namespace coverage::gcov
{

//-----------------------------------------------------------------------------

void from_json( const json & j, function_t & f )
{
   meta::json::from_json( j, f );
}

//-----------------------------------------------------------------------------

void from_json( const json & j, line_t & l )
{
   meta::json::from_json( j, l );
}

//-----------------------------------------------------------------------------

void from_json( const json & j, file_t & f )
{
   meta::json::from_json( j, f );
}

//-----------------------------------------------------------------------------

void from_json( const json & j, data_file_t & d )
{
   meta::json::from_json( j, d );
}

//-----------------------------------------------------------------------------

std::istream & operator >> ( std::istream & in, data_file_t & data_file )
{
   std::string line;
   
   std::getline( in, line );

   if ( line.empty() )
      return in;

   const auto j = json::parse( line );
   data_file = j;
   return in;
}

//-----------------------------------------------------------------------------

void append( data_t &data, const data_file_t & data_file )
{
   
}

//-----------------------------------------------------------------------------

std::istream & operator >> ( std::istream & in, data_t & data )
{
   in >> std::ws;
   while ( !in.eof() )
   {
      data_file_t data_file;

      in >> data_file >> std::ws;

      append( data, data_file );
   }

   return in;
}

//-----------------------------------------------------------------------------

}
