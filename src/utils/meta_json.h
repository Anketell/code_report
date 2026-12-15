//-----------------------------------------------------------------------------
//
// Copyright (C) 2026 Lucid Systems Pty Ltd - All Rights Reserved
//
//-----------------------------------------------------------------------------

#pragma once

//-----------------------------------------------------------------------------

#include <nlohmann/json.hpp>
#include <meta>
#include <vector>

//-----------------------------------------------------------------------------

namespace meta::json
{

//-----------------------------------------------------------------------------

using json = nlohmann::json;

//-----------------------------------------------------------------------------

consteval std::vector< std::meta::info > get_data_members( std::meta::info type )
{
    auto ctx = std::meta::access_context::current();
    return std::meta::nonstatic_data_members_of( type, ctx );
}

//-----------------------------------------------------------------------------

template< typename T > void to_json( json & j, const T & t )
{
   template for ( constexpr auto member : std::define_static_array( get_data_members( ^^T ) ) )
   {
      const auto & name = std::meta::identifier_of( member );
      j[ name ] = t.[: member :];
   }
}

//-----------------------------------------------------------------------------

template< typename T > void from_json( const json & j, T & t )
{
   template for ( constexpr auto member : std::define_static_array( get_data_members( ^^T ) ) )
   {
      const auto & name = std::meta::identifier_of( member );
      if ( j.contains( name ) )
         j[ name ].get_to( t.[: member :] );
   }
}

//-----------------------------------------------------------------------------

}

//-----------------------------------------------------------------------------
