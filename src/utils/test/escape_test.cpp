//-----------------------------------------------------------------------------
//
// Copyright (C) 2021 Lucid Systems Pty Ltd - All Rights Reserved
//
//-----------------------------------------------------------------------------

#include <gtest/gtest.h>
#include <test_utils/gtest.h>
#include <utils/escape.h>
#include <test_utils/gtest.h>

//-----------------------------------------------------------------------------

static std::string  test_html                =  "'\"&<>\xa0plain as";
static std::string  esc_html                 =  "&apos;&quot;&amp;&lt;&gt;&nbsp;plain as";
static std::wstring whtml                    = L"\u1c34\u221e\u03b9&plain as";
static std::string  esc_whtml                =  "&#x1c34;&infin;&iota;&amp;plain as";
static std::string  bad_entity               =  "&apoz;";
static std::string  entity_missing_semicolon =  "&apos&";
static std::string  value_missing_semicolon  =  "&#123z";

//-----------------------------------------------------------------------------

NAMESPACE_TEST( http, Escape, should_escape_HTML )
{
   std::string result;

   EXPECT_NO_THROW( result = html::escape( test_html ) );
   EXPECT_EQ( result, esc_html );
}

//-----------------------------------------------------------------------------

NAMESPACE_TEST( http, Escape, should_escape_wide_HTML )
{
   std::string result;

   EXPECT_NO_THROW( result = html::escape( whtml ) );
   EXPECT_EQ( result, esc_whtml );
}

//-----------------------------------------------------------------------------

NAMESPACE_TEST( http, Escape, should_unescape_wide_HTML )
{
   std::wstring result;

   EXPECT_NO_THROW( result = html::unescape( esc_whtml ) );
   EXPECT_EQ( result, whtml );
}

//-----------------------------------------------------------------------------

NAMESPACE_TEST( http, Escape, should_fail_to_parse_bad_HTML_entity )
{
   EXPECT_THROW( html::unescape( bad_entity ), std::runtime_error );
}

//-----------------------------------------------------------------------------

NAMESPACE_TEST( http, Escape, should_fail_to_parse_entity_missing_semicolon )
{
   EXPECT_THROW( html::unescape( entity_missing_semicolon ), std::runtime_error );
}

//-----------------------------------------------------------------------------

NAMESPACE_TEST( http, Escape, should_fail_to_parse_value_missing_semicolon )
{
   EXPECT_THROW( html::unescape( value_missing_semicolon ), std::runtime_error );
}

//-----------------------------------------------------------------------------
