//-----------------------------------------------------------------------------

#include <coverage/opencpp.h>
#include <google/protobuf/io/zero_copy_stream_impl.h>
#include <google/protobuf/message_lite.h>
#include <CoverageData.pb.h>

//-----------------------------------------------------------------------------

void copy( const ProtoBuff::LineCoverage & lcov, coverage::line_t & line )
{
   line.number            = lcov.linenumber();
   line.has_been_executed = lcov.hasbeenexecuted();
}

//-----------------------------------------------------------------------------

void copy( const ProtoBuff::FileCoverage & fcov, coverage::file_t & file )
{
   file.path           = fcov.path();
   file.lines_executed = 0;

   for ( auto & lcov : fcov.lines() )
   {
      coverage::line_t line;

      copy( lcov, line );

      if ( line.has_been_executed )
         file.lines_executed++;

      file.lines.push_back( line );
   }
}

//-----------------------------------------------------------------------------

void copy( const ProtoBuff::ModuleCoverage & mcov, coverage::module_t & mod )
{
   mod.path           = mcov.path();
   mod.total_lines    = 0;
   mod.lines_executed = 0;

   for ( auto & fcov : mcov.files() )
   {
      coverage::file_t file;

      copy( fcov, file );

      mod.total_lines    += static_cast< uint32_t >( file.lines.size() );
      mod.lines_executed += file.lines_executed;

      mod.files.push_back( file );
   }
}

//-----------------------------------------------------------------------------

namespace google::protobuf
{

//-----------------------------------------------------------------------------

io::CodedInputStream & operator >> ( io::CodedInputStream & cis, MessageLite & m )
{
   uint32_t size = 0;

   if ( !cis.ReadVarint32( &size ) )
      throw std::runtime_error( "Bad format" );

   auto limit = cis.PushLimit( size );

   if ( !m.ParseFromCodedStream( &cis ) )
      throw std::runtime_error( "Bad format" );

   cis.PopLimit( limit );

   return cis;
}

//-----------------------------------------------------------------------------

}

//-----------------------------------------------------------------------------

namespace coverage::opencpp
{

//-----------------------------------------------------------------------------

std::istream & operator >> ( std::istream & in, data_t & data )
{
   in.seekg( 0 );

   google::protobuf::io::IstreamInputStream iis( &in );
   google::protobuf::io::CodedInputStream   cis( &iis );

   uint32_t fid;
   if ( !cis.ReadVarint32( &fid ) || fid != file_id )
      throw std::runtime_error( "Bad file format" );

   ProtoBuff::CoverageData cdata;

   cis >> cdata;

   data.name           = cdata.name();
   data.exit_code      = cdata.exitcode();
   data.total_lines    = 0;
   data.lines_executed = 0;

   size_t module_count = cdata.modulecount();

   for ( size_t i = 0; i < module_count; i++ )
   {
      ProtoBuff::ModuleCoverage mcov;

      cis >> mcov;

      coverage::module_t mod;

      copy( mcov, mod );

      data.total_lines    += mod.total_lines;
      data.lines_executed += mod.lines_executed;

      data.modules.push_back( mod );
   }

   return in;
}

//-----------------------------------------------------------------------------

}
