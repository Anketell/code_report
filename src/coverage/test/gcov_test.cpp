//-----------------------------------------------------------------------------

#include <gtest/gtest.h>
#include <test_utils/gtest.h>
#include <coverage/gcov.h>
#include <fstream>

//-----------------------------------------------------------------------------

NAMESPACE_TEST( GCov, Read, should_read_coverage_data )
{
   std::ifstream in( GCOV_JSON );

   coverage::gcov::data_file_t data_file;
   in >> data_file;

   EXPECT_EQ( data_file.format_version, "2" );
   EXPECT_EQ( data_file.files.size(),   26 );
}

//-----------------------------------------------------------------------------
