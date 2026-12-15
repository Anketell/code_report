//-----------------------------------------------------------------------------

#pragma once

//-----------------------------------------------------------------------------

#include <string>

//-----------------------------------------------------------------------------

struct params_t
{
   std::string source;
   std::string project;
   std::string project_root;
   std::string report_root;
   std::string template_dir;
   std::string www_dir;
   std::string theme;
};

//-----------------------------------------------------------------------------

params_t parse_command_line( int argc, const char * const * argv );

//-----------------------------------------------------------------------------
