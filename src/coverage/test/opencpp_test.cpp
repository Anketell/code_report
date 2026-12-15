//-----------------------------------------------------------------------------

#include <gtest/gtest.h>
#include <test_utils/gtest.h>
#include <coverage/opencpp.h>
#include <google/protobuf/io/zero_copy_stream_impl.h>
#include <google/protobuf/message_lite.h>
#include <CoverageData.pb.h>
#include <fstream>

//-----------------------------------------------------------------------------

void copy( const coverage::line_t & line, ProtoBuff::LineCoverage & lcov )
{
   lcov.set_linenumber( line.number );
   lcov.set_hasbeenexecuted( line.has_been_executed );
}

//-----------------------------------------------------------------------------

void copy( const coverage::file_t & file, ProtoBuff::FileCoverage & fcov )
{
   fcov.set_path( file.path );

   for ( auto & line : file.lines )
      copy( line, *fcov.add_lines() );
}

//-----------------------------------------------------------------------------

void copy( const coverage::module_t & mod, ProtoBuff::ModuleCoverage & mcov )
{
   mcov.set_path( mod.path );

   for ( auto & file : mod.files )
      copy( file, *mcov.add_files() );
}

//-----------------------------------------------------------------------------

google::protobuf::io::CodedOutputStream & operator << ( google::protobuf::io::CodedOutputStream & cos,
                                                        const google::protobuf::MessageLite     & m )
{
   cos.WriteVarint32( m.ByteSizeLong() );

   if ( !m.SerializeToCodedStream( &cos ) )
      throw std::runtime_error( "Cannot serialise mesag eto stream" );

   return cos;
}

//-----------------------------------------------------------------------------

std::ostream & operator << ( std::ostream & out, const coverage::data_t & data )
{
   google::protobuf::io::OstreamOutputStream oos( &out );
   google::protobuf::io::CodedOutputStream   cos( &oos );

   cos.WriteVarint32( coverage::opencpp::file_id );

   ProtoBuff::CoverageData cdata;

   cdata.set_name( data.name );
   cdata.set_exitcode( data.exit_code );
   cdata.set_modulecount( data.modules.size() );

   cos << cdata;

   for ( auto & mod : data.modules )
   {
      ProtoBuff::ModuleCoverage mcov;

      copy( mod, mcov );

      cos << mcov;
   }

   return out;
}

//-----------------------------------------------------------------------------

bool equal( const coverage::line_t & l1, const coverage::line_t & l2 )
{
   return l1.number == l2.number && l1.has_been_executed == l2.has_been_executed;
}

//-----------------------------------------------------------------------------

bool equal( const coverage::file_t & f1, const coverage::file_t & f2 )
{
   if ( f1.path != f2.path )
      return false;

   if ( f1.lines_executed != f2.lines_executed )
      return false;

   if ( f1.lines.size() != f2.lines.size() )
      return false;

   auto l1 = f1.lines.begin();
   auto l2 = f2.lines.begin();

   while( l1 != f1.lines.end() )
   {
      if ( !equal( *l1, *l2 ) )
         return false;

      ++l1;
      ++l2;
   }

   return true;
}

//-----------------------------------------------------------------------------

bool equal( const coverage::module_t & m1, const coverage::module_t & m2 )
{
   if ( m1.path != m2.path )
      return false;

   if ( m1.total_lines != m2.total_lines )
      return false;

   if ( m1.lines_executed != m2.lines_executed )
      return false;

   if ( m1.files.size() != m2.files.size() )
      return false;

   auto f1 = m1.files.begin();
   auto f2 = m2.files.begin();

   while ( f1 != m1.files.end() )
   {
      if ( !equal( *f1, *f2 ) )
         return false;

      ++f1;
      ++f2;
   }

   return true;
}

//-----------------------------------------------------------------------------

bool equal( const coverage::data_t & d1, const coverage::data_t & d2 )
{
   if ( d1.name != d2.name )
      return false;

   if ( d1.exit_code != d2.exit_code )
      return false;

   if ( d1.total_lines != d2.total_lines )
      return false;

   if ( d1.lines_executed != d2.lines_executed )
      return false;

   if ( d1.modules.size() != d2.modules.size() )
      return false;

   auto m1 = d1.modules.begin();
   auto m2 = d2.modules.begin();

   while ( m1 != d1.modules.end() )
   {
      if ( !equal( *m1, *m2 ) )
         return false;

      ++m1;
      ++m2;
   }

   return true;
}

//-----------------------------------------------------------------------------

NAMESPACE_TEST( OpenCPP, Read, should_read_coverage_data )
{
   static const coverage::data_t data =
   {
      "Test data",
      -37,
      8,
      4,
      {
         {
            "Module1",
            4,
            2,
            {
               {
                  "file1",
                  2,
                  {
                     { 1, true },
                     { 2, true },
                     { 3, false },
                     { 4, false }
                  }
               }
            }
         },
         {
            "Module2",
            4,
            2,
            {
               {
                  "file2",
                  2,
                  {
                     { 1, false },
                     { 2, true },
                     { 3, false },
                     { 4, true }
                  }
               }
            }
         }
      }
   };

   std::stringstream buffer;

   buffer << data;

   coverage::data_t read;

   buffer >> read;


   EXPECT_TRUE( equal( read, data  ) );
}

//-----------------------------------------------------------------------------

NAMESPACE_TEST( OpenCPP, Read, should_reject_bad_stream )
{
   std::ifstream in( "\\non-existant" );

   coverage::data_t read;

   EXPECT_THROW_VALUE( in >> read,
                       std::runtime_error,
                       strcmp( e.what(), "Bad coverage stream" ) == 0 );
}

//-----------------------------------------------------------------------------

NAMESPACE_TEST( OpenCPP, Read, should_reject_empty_stream )
{
   std::stringstream in;

   coverage::data_t read;

   EXPECT_THROW_ASSESS( in >> read,
                        std::runtime_error,
                        EXPECT_STREQ( e.what(), "Bad file format" ) );
}

//-----------------------------------------------------------------------------

NAMESPACE_TEST( OpenCPP, Read, should_reject_bad_file_id )
{
   std::stringstream in;
   
   {
      google::protobuf::io::OstreamOutputStream oos( &in );
      google::protobuf::io::CodedOutputStream   cos( &oos );

      cos.WriteVarint32( 0x12345678 );
   }

   coverage::data_t read;

   EXPECT_THROW_ASSESS( in >> read,
                        std::runtime_error,
                        EXPECT_STREQ( e.what(), "Unknown file signature" ) );
}

//-----------------------------------------------------------------------------

NAMESPACE_TEST( OpenCPP, Read, should_reject_wrong_mod_count )
{
   std::stringstream in;

   {
      google::protobuf::io::OstreamOutputStream oos( &in );
      google::protobuf::io::CodedOutputStream   cos( &oos );

      cos.WriteVarint32( coverage::opencpp::file_id );

      ProtoBuff::CoverageData cdata;

      cdata.set_name( "Name" );
      cdata.set_exitcode( 0 );
      cdata.set_modulecount( 1 );

      cos << cdata;
   }

   coverage::data_t read;

   EXPECT_THROW_ASSESS( in >> read,
                        std::runtime_error,
                        EXPECT_STREQ( e.what(), "Bad format" ) );
}

//-----------------------------------------------------------------------------

NAMESPACE_TEST( OpenCPP, Read, should_reject_no_data )
{
   std::stringstream in;

   {
      google::protobuf::io::OstreamOutputStream oos( &in );
      google::protobuf::io::CodedOutputStream   cos( &oos );

      cos.WriteVarint32( coverage::opencpp::file_id );

      ProtoBuff::CoverageData cdata;

      cdata.set_name( "Name" );
      cdata.set_exitcode( 0 );
      cdata.set_modulecount( 1 );

      cos << cdata;

      cos.WriteVarint32( 47 );
   }

   coverage::data_t read;

   EXPECT_THROW_ASSESS( in >> read,
                        std::runtime_error,
                        EXPECT_STREQ( e.what(), "Bad format" ) );
}

//-----------------------------------------------------------------------------
