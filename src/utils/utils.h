//-----------------------------------------------------------------------------

#pragma once

//-----------------------------------------------------------------------------

#include <coverage/coverage.h>

//-----------------------------------------------------------------------------

namespace cr
{

//-----------------------------------------------------------------------------

std::string encode( const char * ch );
std::string encode( std::istream & in );

uint32_t calc_coverage( uint32_t executed_lines, uint32_t total_lines );

std::string get_report_page( const std::string & source );

void generate_file_coverage( const coverage::line_vec_t & lines,
                             std::string                & executed,
                             std::string                & not_executed );

std::string date_time( void );

//-----------------------------------------------------------------------------

}