//-----------------------------------------------------------------------------

#include <gtest/gtest.h>
#include <test_utils/gtest.h>
#include <template/template.h>
#include <sstream>
#include <fstream>

//-----------------------------------------------------------------------------

NAMESPACE_TEST( Template, Expand, should_expand_null_template )
{
   static const char tmpl[] = "";
   static const std::string expected;

   tmpl::symbol_table_t symbol_table =
   {
      { "ONE",   "1" },
      { "TWO",   "2" },
      { "THREE", "3" }
   };

   std::stringstream in( tmpl );
   std::stringstream out;

   tmpl::expand( in, out, symbol_table );

   EXPECT_EQ( out.str(), expected );
}

//-----------------------------------------------------------------------------

NAMESPACE_TEST( Template, Expand, should_expand_template )
{
   static const char tmpl[] =
R"(
{{ONE}}{{TWO}}{{THREE}}
{{THREE}}{{TWO}}{{THREE}}
{{TWO}}{{ONE}}{{ONE}}
)";

   static const std::string expected =
R"(
123
323
211
)";

   tmpl::symbol_table_t symbol_table =
   {
      { "ONE",   "1" },
      { "TWO",   "2" },
      { "THREE", "3" }
   };

   std::stringstream in( tmpl );
   std::stringstream out;

   tmpl::expand( in, out, symbol_table );

   EXPECT_EQ( out.str(), expected );
}

//-----------------------------------------------------------------------------

NAMESPACE_TEST( Template, Expand, should_reject_bad_template_stream )
{
   tmpl::symbol_table_t symbol_table =
   {
      { "ONE",   "1" },
      { "TWO",   "2" },
      { "THREE", "3" }
   };

   std::ifstream     in( "\\non_existent" );
   std::stringstream out;

   EXPECT_THROW_VALUE( tmpl::expand( in, out, symbol_table ),
                       std::runtime_error,
                       strcmp( e.what(), "Bad template stream" ) == 0
                      );

}

//-----------------------------------------------------------------------------

NAMESPACE_TEST( Template, Expand, should_reject_bad_output_stream )
{
   static const char tmpl[] = "";

   tmpl::symbol_table_t symbol_table =
   {
      { "ONE",   "1" },
      { "TWO",   "2" },
      { "THREE", "3" }
   };

   std::stringstream in( tmpl );
   std::ofstream     out( "/non-existent/non-existent" );

   EXPECT_THROW_ASSESS( tmpl::expand( in, out, symbol_table ),
                        std::runtime_error,
                        EXPECT_STREQ( e.what(), "Bad output stream" )
                      );

}

//-----------------------------------------------------------------------------
