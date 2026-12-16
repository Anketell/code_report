//-----------------------------------------------------------------------------

#include <gtest/gtest.h>
#include <test_utils/gtest.h>
#include <coverage/gcov.h>
#include <fstream>

//-----------------------------------------------------------------------------

NAMESPACE_TEST( GCov, Read, should_read_json_coverage )
{
   static std::map< std::string, uint32_t > data_files =
   {
      { "code_report/coverage/src/template/CMakeFiles/template.dir/template.cpp.gcno",          60 },
      { "code_report/coverage/src/coverage/CMakeFiles/coverage.dir/coverage.cpp.gcno",           2 },
      { "code_report/coverage/src/coverage/CMakeFiles/coverage.dir/gcov.cpp.gcno",              47 },
      { "code_report/coverage/src/coverage/CMakeFiles/coverage.dir/opencpp.cpp.gcno",           30 },
      { "code_report/coverage/src/coverage/CMakeFiles/coverage.dir/CoverageData.pb.cc.gcno",    35 },
      { "code_report/coverage/src/types/CMakeFiles/types.dir/types.cpp.gcno",                   34 },
      { "code_report/coverage/src/code_report/CMakeFiles/code_report.dir/code_report.cpp.gcno", 50 },
      { "code_report/coverage/src/utils/CMakeFiles/common_utils.dir/gzip.cpp.gcno",              2 },
      { "code_report/coverage/src/utils/CMakeFiles/common_utils.dir/utils.cpp.gcno",            61 },
      { "code_report/coverage/src/utils/CMakeFiles/common_utils.dir/time.cpp.gcno",              1 },
      { "code_report/coverage/src/utils/CMakeFiles/common_utils.dir/escape.cpp.gcno",           26 },
      { "code_report/coverage/src/utils/CMakeFiles/common_utils.dir/timestamp.cpp.gcno",        15 },
      { "code_report/coverage/src/params/CMakeFiles/params.dir/params.cpp.gcno",                19 },
      { "code_report/coverage/linux/utils/CMakeFiles/utils.dir/filesys.cpp.gcno",               27 }
   };

   std::ifstream in( GCOV_JSON );

   in >> std::ws;
   while ( !in.eof() )
   {
      coverage::gcov::data_file_t data_file;
      EXPECT_NO_THROW( in >> data_file >> std::ws );

      std::string gcno = data_file.data_file;

      auto it = data_files.find( gcno );

      EXPECT_NE( it,  data_files.end() ) << "Data file " << gcno;

      if ( it == data_files.end() )
         continue;

      EXPECT_EQ( data_file.files.size(), it->second ) << "Data file " << gcno;
   }
}

//-----------------------------------------------------------------------------

NAMESPACE_TEST( GCov, Read, should_convert_json_coverage )
{
   static const coverage::data_t coverage_data =
   {
      "", 0, 292, 237,
      {
         { 
            "linux/utils",  164,  89, 
            {
               { "filesys.cpp", 87, {} }, 
               { "filesys.h",    2, {} }
            }
         },
         { 
            "src/coverage", 103,  75, 
            {
               { "coverage.cpp", 14, {} },
               { "gcov.cpp",      2, {} },
               { "opencpp.cpp",  59, {} }
            }
         },
         { 
            "src/params",   82,  79,  
            {
               { "params.cpp", 79, {} }
            }  
         },
         { 
            "src/template", 24,  24,  
            {
               { "template.cpp", 24, {} }
            }  
         },
         { 
            "src/types",     12,  12, 
            {
               { "types.cpp", 12, {} }
            }  
         },
         { 
            "src/utils",    292, 237, 
            {
               { "escape.cpp",    73, {} },
               { "meta_json.h",    0, {} },
               { "time.cpp",      53, {} },
               { "timestamp.cpp", 62, {} },
               { "utils.cpp",     49, {} },
            }  
         }
      }
   };

   std::ifstream in( GCOV_JSON );

   coverage::gcov::data_t data = {};

   EXPECT_NO_THROW( in >> data );

   EXPECT_EQ( data.modules.size(), coverage_data.modules.size() );

   for ( auto module : data.modules )
   {
      auto it = std::find_if( coverage_data.modules.begin(),
                              coverage_data.modules.end(), 
                              [&]( const auto & mod ) { return mod.path == module.path; } );

      EXPECT_NE( it, coverage_data.modules.end() ) << "Directory " << module.path;

      if ( it == coverage_data.modules.end() )
         continue;

      const auto & mod( *it );

      EXPECT_EQ( module.total_lines,    mod.total_lines    ) << "Directory " << module.path;
      EXPECT_EQ( module.lines_executed, mod.lines_executed ) << "Directory " << module.path;
      EXPECT_EQ( module.files.size(),   mod.files.size()   ) << "Directory " << module.path;
      
      uint32_t total_lines    = 0;
      uint32_t lines_executed = 0;
      for ( auto file : mod.files )
      {
         total_lines    += file.lines.size();
         lines_executed += file.lines_executed;
      }

      EXPECT_EQ( mod.total_lines, total_lines )       << "Diectory " << module.path ;
      EXPECT_EQ( mod.lines_executed, lines_executed ) << "Diectory " << module.path ;
   }
}

//-----------------------------------------------------------------------------
