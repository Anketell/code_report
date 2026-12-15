//-----------------------------------------------------------------------------

#include <types/types.h>

//-----------------------------------------------------------------------------

void to_json( nlohmann::json & j, const file_t & file )
{
   j[ "file" ]     = file.file;
   j[ "dest" ]     = file.dest;
   j[ "lines" ]    = file.total_line_count;
   j[ "executed" ] = file.executed_line_count;
}

//-----------------------------------------------------------------------------

void to_json( nlohmann::json & j, const module_t & module )
{
   j[ "file" ]     = module.module;
   j[ "dest" ]     = module.dest;
   j[ "lines" ]    = module.total_line_count;
   j[ "executed" ] = module.executed_line_count;
}

//-----------------------------------------------------------------------------
