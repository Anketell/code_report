//-----------------------------------------------------------------------------

#include <params/params.h>
#include <utils/filesys.h>
#include <stdexcept>

//-----------------------------------------------------------------------------

params_t get_config( void )
{
   auto current_directory = cr::filesys::cwd();

   auto install_directory = cr::filesys::get_install_directory();

   params_t params =
   {
      "",
      "",
      cr::filesys::canonicalise_path( current_directory.c_str() ),
      cr::filesys::canonicalise_path( "code_report-{{DATETIME}}" ),
      install_directory + "/template/",
      install_directory + "/www/",
      "-coldark-dark"
   };

   return params;
}

//-----------------------------------------------------------------------------

enum state_t
{
   none,
   source,
   project,
   project_root,
   report_root,
   template_dir,
   www_dir,
   theme
};

//-----------------------------------------------------------------------------

state_t get_state( char option, params_t & params )
{
   state_t state = none;

   switch ( option )
   {
      case 's':
         state = source;
         params.source.erase();
         break;

      case 'p':
         state = project;
         params.project.erase();
         break;

      case 'j':
         state = project_root;
         params.project_root.erase();
         break;

      case 'r':
         state = report_root;
         params.report_root.erase();
         break;

      case 't':
         state = template_dir;
         params.template_dir.erase();
         break;

      case 'w':
         state = www_dir;
         params.www_dir.erase();
         break;

      case 'h':
         state = theme;
         params.theme.erase();
         break;

      default:
         throw std::runtime_error( "Unknown switch" );
   }

   return state;
}

//-----------------------------------------------------------------------------

void process_parameter( state_t state, const char * parameter, params_t  & params )
{
   switch ( state )
   {
      case source:
         params.source = parameter;
         break;

      case project:
         params.project = parameter;
         break;

      case project_root:
         params.project_root = cr::filesys::canonicalise_path( parameter );
         break;

      case report_root:
         params.report_root = cr::filesys::canonicalise_path( parameter );
         break;

      case template_dir:
         params.template_dir = cr::filesys::canonicalise_path( parameter );
         break;

      case www_dir:
         params.www_dir = cr::filesys::canonicalise_path( parameter );
         break;

      case theme:
         params.theme  = "-";
         params.theme += parameter;
         break;

      default:
         throw std::runtime_error( "Unexpected parameter" );
   }
}

//-----------------------------------------------------------------------------

params_t parse_command_line( int argc, const char * const * argv )
{
   params_t params = get_config();

   state_t state = none;

   for ( int i = 1; i < argc; i++ )
   {
      int j = 0;
      if ( argv[ i ][ j ] == '-' )
      {
         ++j;
         state = get_state( argv[ i ][ j++ ], params );
      }

      if ( argv[ i ][ j ] )
         process_parameter( state, argv[ i ] + j, params );
   }

   return params;
}

//-----------------------------------------------------------------------------
