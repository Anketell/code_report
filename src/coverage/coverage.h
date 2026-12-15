//-----------------------------------------------------------------------------

#pragma once

//-----------------------------------------------------------------------------

#include <string>
#include <vector>
#include <iosfwd>
#include <cstdint>

//-----------------------------------------------------------------------------

namespace coverage
{

//-----------------------------------------------------------------------------

struct line_t
{
   uint32_t number;
   bool     has_been_executed;
};

//-----------------------------------------------------------------------------

typedef std::vector< line_t > line_vec_t;

//-----------------------------------------------------------------------------

struct file_t
{
   std::string path;
   uint32_t    lines_executed;
   line_vec_t  lines;
};

//-----------------------------------------------------------------------------

typedef std::vector< file_t > file_vec_t;

//-----------------------------------------------------------------------------

struct module_t
{
   std::string path;
   uint32_t    total_lines;
   uint32_t    lines_executed;
   file_vec_t  files;
};

//-----------------------------------------------------------------------------

typedef std::vector< module_t > module_vec_t;

//-----------------------------------------------------------------------------

struct data_t
{
   std::string  name;
   int32_t      exit_code;
   uint32_t     total_lines;
   uint32_t     lines_executed;
   module_vec_t modules;
};

//-----------------------------------------------------------------------------

std::istream & operator >> ( std::istream & in, data_t & data );

//-----------------------------------------------------------------------------

}
