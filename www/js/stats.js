//------------------------------------------------------------------------------

function stats_color( percent )
{
    if ( percent < 87.5 )
        return ( 0.25 / 0.4963 ) / ( 1 + Math.exp( -0.75 * ( percent - 80 ) ) );
    return 0.5 + ( 0.25 / 0.4963 ) / ( 1 + Math.exp( -0.75 * ( percent - 95 ) ) );
}

//------------------------------------------------------------------------------

function draw_bar( svg, percent )
{
   svg.attr( 'opacity', 0.5 )
      .append( 'rect' )
      .attr( 'x', 0 )
      .attr( 'y', 0 )
      .attr( 'height', 100 + '%' )
      .attr( 'width', percent );
}

//------------------------------------------------------------------------------

function draw_stats_bar( percent )
{
    draw_bar( d3.select( '.stats .graph svg' ), percent );
}

//------------------------------------------------------------------------------
