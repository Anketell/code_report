//-----------------------------------------------------------------------------

#include <gtest/gtest.h>
#include <test_utils/gtest.h>
#include <coverage/gcov.h>
#include <utils/gzip.h>
#include <fcntl.h>

//-----------------------------------------------------------------------------

NAMESPACE_TEST( GCov, Read, should_read_coverage_data )
{
   cr::gzip::file gzbuf( GCOV_JSON_GZ );

   std::istream zin( &gzbuf );

   coverage::gcov::data_file_t data_file;
   zin >> data_file;

   EXPECT_EQ( data_file.format_version, "2" );
   EXPECT_EQ( data_file.files.size(),   26 );
}

//-----------------------------------------------------------------------------
