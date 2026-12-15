//-----------------------------------------------------------------------------

#include <gtest/gtest.h>
#include <test_utils/gtest.h>
#include <types/types.h>
#include <nlohmann/json.hpp>

//-----------------------------------------------------------------------------

NAMESPACE_TEST( Types, Modules, should_encode_module )
{
   static coverage::file_vec_t files;
   static module_t mod =
   {
      "module_name",
      "module_name.html",
      files,
      87,
      123
   };

   std::string expected = 
R"(
{
   "file":"module_name",
   "dest":"module_name.html",
   "lines":123,
   "executed":87
} )";
   
   nlohmann::json j = mod;

   EXPECT_EQ( j, nlohmann::json::parse( expected ) );
}

//-----------------------------------------------------------------------------

NAMESPACE_TEST( Types, Files, should_encode_file )
{
   static file_t file =
   {
      "file_name",
      "file_path",
      "file_path.html",
      "some_theme",
      "1-4,6-8",
      "5,9-23",
      7,
      23
   };

   std::string expected =
R"(
{
   "file":"file_name",
   "dest":"file_path.html",
   "lines":23,
   "executed":7
} )";

   nlohmann::json j = file;

   EXPECT_EQ( j, nlohmann::json::parse( expected ) );
}

//-----------------------------------------------------------------------------
