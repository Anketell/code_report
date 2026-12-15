//-----------------------------------------------------------------------------

#include <gtest/gtest.h>
#include <test_utils/gtest.h>
#include <utils/utils.h>
#include <sstream>

//-----------------------------------------------------------------------------

NAMESPACE_TEST( Utils, Encode, should_encode_html )
{
   static const char cpp[] =
R"(//------

#include <stdint>

//------
)";

   static const std::string expected =
R"(//------

#include &lt;stdint&gt;

//------
)";

   std::stringstream in( cpp );
   std::stringstream out;

   EXPECT_EQ( cr::encode( in ), expected );
}

//-----------------------------------------------------------------------------

NAMESPACE_TEST( Utils, Coverage, should_calculate_coverage )
{
   EXPECT_EQ( cr::calc_coverage( 102, 200 ), 51 );
   EXPECT_EQ( cr::calc_coverage( 103, 200 ), 52 );
}

//-----------------------------------------------------------------------------

NAMESPACE_TEST( Utils, ReportPage, should_resolve_report_page )
{
   static const std::string source   = "dir1\\dir2\\dir3\\file.cpp";
   static const std::string expected = "dir1_dir2_dir3_file.cpp.html";

   EXPECT_EQ( cr::get_report_page( source ), expected );
}

//-----------------------------------------------------------------------------

NAMESPACE_TEST( Utils, Coverage, should_encode_null_hit_missed )
{
   static coverage::line_vec_t lines =
   {
   };

   static const std::string expected_executed;
   static const std::string expected_not_executed;

   std::string executed;
   std::string not_executed;

   cr::generate_file_coverage( lines, executed, not_executed );

   EXPECT_EQ( executed,     expected_executed );
   EXPECT_EQ( not_executed, expected_not_executed );
}

//-----------------------------------------------------------------------------

NAMESPACE_TEST( Utils, Coverage, should_encode_hit_missed )
{
   static coverage::line_vec_t lines =
   {
      {  1, true },
      {  2, true },
      {  3, true },
      {  4, false },
      {  5, false },
      {  6, false },
      {  7, false },
      {  8, false },
      {  9, true },
      { 10, true },
      { 11, false },
      { 12, false }
   };

   static const std::string expected_executed     = "1-3,9-10";
   static const std::string expected_not_executed = "4-8,11-12";

   std::string executed;
   std::string not_executed;

   cr::generate_file_coverage( lines, executed, not_executed );

   EXPECT_EQ( executed, expected_executed );
   EXPECT_EQ( not_executed, expected_not_executed );
}

//-----------------------------------------------------------------------------

NAMESPACE_TEST( Utils, DateTime, should_create_datetime_string )
{
   std::string dt = cr::date_time();

   EXPECT_EQ( dt.find_first_of( " :-" ), std::string::npos );
}

//-----------------------------------------------------------------------------
