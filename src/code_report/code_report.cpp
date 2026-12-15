//-----------------------------------------------------------------------------

#include <template/template.h>
#include <utils/utils.h>
#include <utils/filesys.h>
#include <params/params.h>
#include <types/types.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <set>

//-----------------------------------------------------------------------------

void generate_file_report( const params_t & params,
                           const file_t   & file )
{
   uint32_t coverage = cr::calc_coverage( file.executed_line_count,
                                      file.total_line_count );

   uint32_t not_executed_count = file.total_line_count -
                                 file.executed_line_count;
   
   std::ifstream source_file( file.source );
   tmpl::symbol_table_t symbol_table =
   {
      { "TITLE",              params.project + " : " + file.file },
      { "PROJECT",            params.project },
      { "FILE",               file.file },
      { "CODE",               cr::encode( source_file ) },
      { "EXECUTED",           file.executed_lines },
      { "NOT_EXECUTED",       file.not_executed_lines },
      { "THEME",              file.theme },
      { "EXECUTED_COUNT",     std::to_string( file.executed_line_count ) },
      { "NOT_EXECUTED_COUNT", std::to_string( not_executed_count ) },
      { "TOTAL_LINES",        std::to_string( file.total_line_count ) },
      { "COVERAGE",           std::to_string( coverage ) + "%" },
      { "VERSION",            VERSION }
   };

   auto report_page = params.report_root + file.dest;
   cr::filesys::make_parent_path( report_page );

   std::ifstream tmpl( params.template_dir + "file_report.template" );
   std::ofstream out( report_page );

   tmpl::expand( tmpl, out, symbol_table );
}

//-----------------------------------------------------------------------------

void generate_module_report( const params_t & params,
                             const module_t & module )
{
   static std::set< std::string > file_set;

   std::vector< file_t > files;

   for ( auto & cfile : module.files )
   {
      if ( cfile.path.compare( 0, params.project_root.length(), params.project_root ) )
      {
         std::cout << "Skipping: " << cfile.path << std::endl;
         continue;
      }

      std::string file_name = cfile.path.substr( params.project_root.length() );
      std::string dest_file = cr::get_report_page( file_name );

      if ( file_set.find( file_name ) != file_set.end() )
         continue;

      file_set.insert( file_name );

      std::string executed_lines;
      std::string not_executed_lines;

      cr::generate_file_coverage( cfile.lines, executed_lines, not_executed_lines );

      file_t file = {
         file_name,
         cfile.path,
         dest_file,
         params.theme,
         executed_lines,
         not_executed_lines,
         static_cast< uint32_t >( cfile.lines_executed ),
         static_cast< uint32_t >( cfile.lines.size() )
      };

      generate_file_report( params, file );

      files.push_back( file );
   }

   uint32_t coverage = cr::calc_coverage( module.executed_line_count,
                                          module.total_line_count );

   uint32_t not_executed_count = module.total_line_count -
                                 module.executed_line_count;

   tmpl::symbol_table_t symbol_table =
   {
      { "TITLE",              params.project + " : " + module.module },
      { "PROJECT",            params.project },
      { "MODULE",             module.module },
      { "FILES",              static_cast< nlohmann::json >( files ).dump( 2 ) },
      { "EXECUTED_COUNT",     std::to_string( module.executed_line_count ) },
      { "NOT_EXECUTED_COUNT", std::to_string( not_executed_count ) },
      { "TOTAL_LINES",        std::to_string( module.total_line_count ) },
      { "COVERAGE",           std::to_string( coverage ) + "%" },
      { "VERSION",            VERSION }
   };

   auto report_page = params.report_root + module.dest;
   cr::filesys::make_parent_path( report_page );

   std::ifstream tmpl( params.template_dir + "module_report.template" );
   std::ofstream out( report_page );

   tmpl::expand( tmpl, out, symbol_table );
}

//-----------------------------------------------------------------------------

void generate_project_report( const params_t  & params,
                              const project_t & project )
{
   std::vector< module_t > modules;

   std::set< std::string > module_set;

   for ( auto & cmodule : project.modules )
   {
      if ( cmodule.path.compare( 0, params.project_root.length(), params.project_root ) )
      {
         std::cout << "Skipping: " << cmodule.path << std::endl;
         continue;
      }

      if ( !cmodule.total_lines )
         continue;

      auto pos = cmodule.path.find_last_of( "\\/" );
      std::string module_name = cmodule.path.substr( pos + 1 );

      if ( module_set.find( module_name ) != module_set.end() )
         continue;

      module_set.insert( module_name );

      std::cout << module_name << std::endl;

      std::string dest_file = cr::get_report_page( module_name );

      module_t module =
      {
         module_name,
         dest_file,
         cmodule.files,
         cmodule.lines_executed,
         cmodule.total_lines
      };

      generate_module_report( params, module );

      modules.push_back( module );
   }

   uint32_t coverage = cr::calc_coverage( project.executed_line_count,
                                          project.total_line_count );

   uint32_t not_executed_count = project.total_line_count -
                                 project.executed_line_count;

   tmpl::symbol_table_t symbol_table =
   {
      { "TITLE",              params.project},
      { "PROJECT",            params.project },
      { "MODULES",            static_cast< nlohmann::json >( modules ).dump( 2 ) },
      { "EXECUTED_COUNT",     std::to_string( project.executed_line_count ) },
      { "NOT_EXECUTED_COUNT", std::to_string( not_executed_count ) },
      { "TOTAL_LINES",        std::to_string( project.total_line_count ) },
      { "COVERAGE",           std::to_string( coverage ) + "%" },
      { "VERSION",            VERSION }
   };

   auto report_page = params.report_root + project.dest;
   cr::filesys::make_parent_path( report_page );

   std::ifstream tmpl( params.template_dir + "project_report.template" );
   std::ofstream out( report_page );

   tmpl::expand( tmpl, out, symbol_table );

}

//-----------------------------------------------------------------------------

void copy_www_assets( const params_t & params )
{
   cr::filesys::copy_tree( params.www_dir + "js", params.report_root + "js" );
   cr::filesys::copy_tree( params.www_dir + "css", params.report_root + "css" );

   cr::filesys::copy_tree( params.www_dir + "third-party\\js",
                       params.report_root + "third-party\\js" );

   cr::filesys::copy_tree( params.www_dir + "third-party\\css",
                       params.report_root + "third-party\\css" );

   cr::filesys::copy_file( params.www_dir + "third-party\\themes\\prism" + params.theme + ".css",
                       params.report_root + "third-party\\themes\\prism" + params.theme + ".css" );
}

//-----------------------------------------------------------------------------

void execute_command( const params_t & params )
{
   if ( cr::filesys::path_is_directory( params.report_root ) )
      throw std::runtime_error( "Output path exists" );

   coverage::data_t data;

   {
      std::ifstream in( params.source, std::ios::binary );
      in >> data;
   }

   std::string dest_file = cr::get_report_page( "index" );

   project_t project =
   {
      dest_file,
      data.modules,
      data.lines_executed,
      data.total_lines
   };

   generate_project_report( params, project );
   copy_www_assets( params );
}

//-----------------------------------------------------------------------------

void expand_params( params_t & params )
{
   tmpl::symbol_table_t symbol_table =
   {
      { "DATETIME", cr::date_time() }
   };

   std::stringstream tmpl( params.report_root );
   std::stringstream out;

   tmpl::expand( tmpl, out, symbol_table );

   params.report_root = out.str();
}

//-----------------------------------------------------------------------------

int main( int argc, char * argv[] )
{
   try
   {
      params_t params = parse_command_line( argc, argv );
      expand_params( params );
      execute_command( params );
   }
   catch(const std::exception& e)
   {
      std::cerr << e.what() << std::endl;
   }

   return 0;
}

//-----------------------------------------------------------------------------
