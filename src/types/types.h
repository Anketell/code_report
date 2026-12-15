//-----------------------------------------------------------------------------

#pragma once

//-----------------------------------------------------------------------------

#include <coverage/coverage.h>
#include <nlohmann/json.hpp>

//-----------------------------------------------------------------------------

struct file_t
{
   std::string file;
   std::string source;
   std::string dest;
   std::string theme;
   std::string executed_lines;
   std::string not_executed_lines;
   uint32_t    executed_line_count;
   uint32_t    total_line_count;
};

//-----------------------------------------------------------------------------

struct module_t
{
   std::string            module;
   std::string            dest;
   coverage::file_vec_t & files;
   uint32_t               executed_line_count;
   uint32_t               total_line_count;
};

//-----------------------------------------------------------------------------

struct project_t
{
   std::string              dest;
   coverage::module_vec_t & modules;
   uint32_t                 executed_line_count;
   uint32_t                 total_line_count;
};

//-----------------------------------------------------------------------------

void to_json( nlohmann::json & j, const file_t & file );
void to_json( nlohmann::json & j, const module_t & module );

//-----------------------------------------------------------------------------
