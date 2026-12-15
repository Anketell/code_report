//-----------------------------------------------------------------------------
//
// Copyright (C) 2026 Lucid Systems Pty Ltd - All Rights Reserved
//
//-----------------------------------------------------------------------------

#pragma once

//-----------------------------------------------------------------------------

#include <ds/ds.h>
#include <meta>
#include <vector>

//-----------------------------------------------------------------------------

namespace meta::ds
{

//-----------------------------------------------------------------------------

consteval std::vector< std::meta::info > get_data_members( std::meta::info type )
{
    auto ctx = std::meta::access_context::current();
    return std::meta::nonstatic_data_members_of( type, ctx );
}

//-----------------------------------------------------------------------------

template< typename T > ::ds::istream & operator >> ( ::ds::istream & in, T & t )
{
   template for ( constexpr auto member : std::define_static_array( get_data_members( ^^T ) ) )
      in >> t.[: member :];

   return in;
}

//-----------------------------------------------------------------------------

template< typename T > ::ds::ostream & operator << ( ::ds::ostream & out, const T & t )
{
   template for ( constexpr auto member : std::define_static_array( get_data_members( ^^T ) ) )
      out << t.[: member :];

   return out;
}

//-----------------------------------------------------------------------------

}

//-----------------------------------------------------------------------------
