//-----------------------------------------------------------------------------

#include <gtest/gtest.h>
#include <test_utils/gtest.h>
#include <utils/filesys.h>
#include <fstream>
#include <string>
#include <regex>

//-----------------------------------------------------------------------------
#define __( STR ) #STR
#define _( STR ) __( STR )

//-----------------------------------------------------------------------------

void delete_tree( const std::string & directory )
{
   remove( ( directory + "/dir1/dir2" ).c_str() );
   remove( ( directory + "/dir1" ).c_str() );
   remove( directory.c_str() );
}

//-----------------------------------------------------------------------------

NAMESPACE_TEST( fs, make_path, should_make_path )
{
   std::string temp_dir = cr::filesys::temp_directory() + "code_report_test";

   delete_tree( temp_dir );

   EXPECT_NO_THROW( cr::filesys::make_path( temp_dir + "/dir1/dir2/" ) );
   EXPECT_NO_THROW( cr::filesys::make_path( temp_dir + "/dir1/dir2" ) );

   EXPECT_TRUE( cr::filesys::path_is_directory( temp_dir + "/dir1/dir2" ) );

   delete_tree( temp_dir );
}

//-----------------------------------------------------------------------------

NAMESPACE_TEST( fs, make_path, should_make_parent_path )
{
   std::string temp_dir = cr::filesys::temp_directory() + "code_report_test";

   delete_tree( temp_dir );

   EXPECT_NO_THROW( cr::filesys::make_parent_path( temp_dir + "/dir1/dir2/file" ) );

   EXPECT_TRUE( cr::filesys::path_is_directory( temp_dir + "/dir1/dir2" ) );

   EXPECT_NO_THROW( cr::filesys::make_parent_path( temp_dir + "/dir1/dir2/file" ) );

  cr::filesys::find ff( temp_dir + "/dir1/dir2", { "*" } );

   EXPECT_EQ( ff.begin(), ff.end() );

   delete_tree( temp_dir );
}

//-----------------------------------------------------------------------------

NAMESPACE_TEST( fs, make_path, should_fail_overwrite_file )
{
   std::string temp_dir  = cr::filesys::temp_directory() + "code_report_test";
   std::string temp_file = temp_dir + "/dir1/dir2/file";

   delete_tree( temp_dir );

   EXPECT_NO_THROW( cr::filesys::make_path( temp_dir + "/dir1/dir2" ) );

   EXPECT_TRUE( cr::filesys::path_is_directory( temp_dir + "/dir1/dir2" ) );

   {
      std::ofstream file( temp_file );
   }

   EXPECT_THROW_ASSESS( cr::filesys::make_path( temp_file ),
                        std::runtime_error,
                        EXPECT_EQ( e.what(), "Error (File exists) make_path: " + temp_file ) );

   cr::filesys::remove( temp_file.c_str() );

   delete_tree( temp_dir );
}

//-----------------------------------------------------------------------------

NAMESPACE_TEST( fs, canonicalise_path, should_canonicalise_path )
{
   std::string path = std::string( _( CURRENT_SRC_DIR ) ) + "/../../..";
   std::string src_dir = cr::filesys::canonicalise_path( path.c_str() );

   src_dir = std::regex_replace( src_dir, std::regex( "/\\/" ), "/" );

   EXPECT_EQ( src_dir, std::string( _( SRC_DIR ) ) + "/" );
}

//-----------------------------------------------------------------------------
