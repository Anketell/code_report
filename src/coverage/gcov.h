//-----------------------------------------------------------------------------

#pragma once

//-----------------------------------------------------------------------------

#include <coverage/coverage.h>

//-----------------------------------------------------------------------------

namespace coverage::gcov
{

//-----------------------------------------------------------------------------

constexpr uint32_t json_gz_id = 0x00088b1f;

//-----------------------------------------------------------------------------

struct function_t
{
   std::string        name;
   std::string        demangled_name;
   int                start_line;
   int                start_column;
   int                end_line;
   int                end_column;
   int                blocks;
   int                blocks_executed;
   int                execution_count;
   int                total_prime_paths;
   int                covered_prime_paths;
};

//-----------------------------------------------------------------------------

typedef std::vector< function_t > function_list_t;

//-----------------------------------------------------------------------------

struct line_t
{
   int                line_number;
   std::string        function_name;
   int                count;
   bool               unexecuted_block;
};

//-----------------------------------------------------------------------------

typedef std::vector< line_t > line_list_t;

//-----------------------------------------------------------------------------

struct file_t
{
   std::string     file;
   function_list_t functions;
   line_list_t     lines;
};

//-----------------------------------------------------------------------------

typedef std::vector< file_t > file_list_t;

//-----------------------------------------------------------------------------

struct data_file_t
{
   std::string format_version;
   std::string gcc_version;
   std::string current_working_directory;
   std::string data_file;
   file_list_t files;
};

//-----------------------------------------------------------------------------

struct data_t : coverage::data_t
{
};

//-----------------------------------------------------------------------------

std::istream & operator >> ( std::istream & in, data_file_t & data_file );
std::istream & operator >> ( std::istream & in, data_t & data );

//-----------------------------------------------------------------------------

}