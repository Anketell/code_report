//-----------------------------------------------------------------------------

function treemap( div, data )
{
   var svg  = d3.select( div[ 0 ] )
                .append( "svg" )
                .attr( "preserveAspectRatio", "xMinYMin meet" )
                .attr( "viewBox", "0 0 1000 1000" );

   var root = { name : 'root', children : data };

   for ( var d of root.children )
      d.name = d.file;

   var tree = d3.hierarchy( root )
                .sum( function( d ) { return d.lines; } )
                .sort( ( a, b ) => b.height - a.height || b.value - a.value );

   d3.treemap().tile( d3.treemapBinary )
               .size( [ 1000, 1000 ] )
               .padding( 5 )
               ( tree );

   svg.selectAll( 'rect' )
      .data( tree.leaves() )
      .enter()
      .append( 'rect' )
      .attr( 'x', function( d ) { return d.x0; } )
      .attr( 'y', function( d ) { return d.y0; } )
      .attr( 'width', function( d ) { return d.x1 - d.x0; } )
      .attr( 'height', function( d ) { return d.y1 - d.y0; } )
      .style( 'fill', function( d )
      {
         var t = stats_color( d.data.executed / d.data.lines * 100 );
         this.hue = t * 120;
         return 'hsla( ' + this.hue + ' 75% 50% / 50% )';
      } )
      .style( 'cursor', 'pointer' )
      .on( 'mouseenter', function( d )
      {
         d3.select( this ).style( 'fill', 'hsla( ' + this.hue + ' 75% 43% / 50% )' )
      } )
      .on( 'mouseleave', function( d )
      {
         d3.select( this ).style( 'fill', 'hsla( ' + this.hue + ' 75% 50% / 50% )' )
      } )
      .on( 'click', function( d )
      {
         window.open( d.currentTarget.__data__.data.dest, '_self' );
      } )
      .append( 'title' )
      .text( function( d )
      {
         var not_executed = d.data.lines - d.data.executed;
         var percent      = Math.round( 100 * d.data.executed / d.data.lines ) + '%';
         return d.data.file + '\nLines : ' + d.data.lines +
                              '\nHit : ' + d.data.executed +
                              '\nMissed : ' + not_executed +
                              '\nCoverage : ' + percent ;
      } );
}

//-----------------------------------------------------------------------------

function resize_treemap( div )
{
   var svg = d3.select( div.find( 'svg' )[ 0 ] );

   svg.attr( 'width', '100%' );
   svg.attr( 'height',  $( svg.node() ).width() );
}

//-----------------------------------------------------------------------------
