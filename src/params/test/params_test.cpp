//-----------------------------------------------------------------------------

#include <gtest/gtest.h>
#include <test_utils/gtest.h>
#include <params/params.h>
#include <utils/filesys.h>

//-----------------------------------------------------------------------------

NAMESPACE_TEST( Params, Parse, should_parse_null_command_line )
{
   const char * argv[] =
   {
      "prog_name"
   };

   params_t params = parse_command_line( 1, argv );

   std::string current_dir       = cr::filesys::cwd();
   std::string install_directory = cr::filesys::get_install_directory();

   EXPECT_STREQ( params.source.c_str(), "" );
   EXPECT_STREQ( params.project.c_str(), "" );
   EXPECT_EQ( params.project_root, current_dir + "/" );
   EXPECT_EQ( params.report_root, current_dir + "/code_report-{{DATETIME}}/" );
   EXPECT_EQ( params.template_dir, install_directory + "/template/" );
   EXPECT_EQ( params.www_dir, install_directory + "/www/" );
   EXPECT_STREQ( params.theme.c_str(), "-coldark-dark" );
}

//-----------------------------------------------------------------------------

NAMESPACE_TEST( Params, Parse, should_parse_command_line )
{
   const char * argv[] =
   {
      "prog_name",
      "-ssource",
      "-p",
      "Project_Name",
      "-jproject_root",
      "-r",
      "report_root",
      "-ttemplate_dir",
      "-w",
      "www_dir",
      "-htheme"
   };

   params_t params = parse_command_line( sizeof( argv ) / sizeof( argv[ 0 ] ), argv );

   std::string current_dir = cr::filesys::cwd();;

   EXPECT_STREQ( params.source.c_str(), "source" );
   EXPECT_STREQ( params.project.c_str(), "Project_Name" );
   EXPECT_EQ( params.project_root, current_dir + "/project_root/");
   EXPECT_EQ( params.report_root, current_dir + "/report_root/" );
   EXPECT_EQ( params.template_dir, current_dir + "/template_dir/" );
   EXPECT_EQ( params.www_dir, current_dir + "/www_dir/" );
   EXPECT_STREQ( params.theme.c_str(), "-theme" );
}

//-----------------------------------------------------------------------------

NAMESPACE_TEST( Params, Parse, should_reject_unknown_switch )
{
   const char * argv[] =
   {
      "prog_name",
      "-q"
   };

   EXPECT_THROW_ASSESS( parse_command_line( sizeof( argv ) / sizeof( argv[ 0 ] ), argv ),
                        std::runtime_error,
                        EXPECT_STREQ( e.what(), "Unknown switch" ) );
}
//-----------------------------------------------------------------------------

NAMESPACE_TEST( Params, Parse, should_reject_unexpected_parameter )
{
   const char * argv[] =
   {
      "prog_name",
      "parameter"
   };

   EXPECT_THROW_VALUE( parse_command_line( sizeof( argv ) / sizeof( argv[ 0 ] ), argv ),
      std::runtime_error,
      strcmp( e.what(), "Unexpected parameter" ) == 0 );
}
//-----------------------------------------------------------------------------
