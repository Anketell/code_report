//------------------------------------------------------------------------------

function make_click_fn( target )
{
   return function()
   {
      window.open( target, '_self' );
   };
}

//------------------------------------------------------------------------------

function populate_report( files )
{
   var tbody = d3.select( '#report tbody' );

   for ( var file of files)
   {
      var percent = Math.round( ( 100 * file.executed ) / file.lines ) + '%';

      var tr = tbody.append( 'tr' );

      var svg = tr.append( 'td' )
                  .attr( 'class', 'graph' )
                  .append( 'svg' )
                  .attr( 'height', '1em' )
                  .attr( 'width', '100%' );

      draw_bar( svg, percent );

      var t = stats_color( parseInt( percent ) );

      tr.append( 'td' ).text( file.lines ).attr( 'class', 'data');
      tr.append( 'td' ).text( file.executed ).attr( 'class', 'data');
      tr.append( 'td' ).text( file.lines - file.executed ).attr( 'class', 'data');
      tr.append( 'td' ).text( percent ).attr( 'class', 'data')
                       .style( 'background-color',  'hsla( ' + ( t * 120 ) + ' 75% 50% / 50% )' );
      tr.append( 'td' ).attr( 'class', 'file' )
                       .append( 'a' )
                       .text( file.file );

      tr.on( 'click', make_click_fn( file.dest ) );
   }
}

//------------------------------------------------------------------------------

function init_page( percent, files )
{
   draw_stats_bar( percent );

   var t = stats_color( parseInt( percent ) );
   $( '.coverage' ).css( 'background-color',
                         'hsla( ' +( t * 120 ) + ' 75% 50% / 50% )' );

   populate_report( files );

   $( '#report .file_stats' ).dataTable(
   {
      order : [[ 4, 'asc']],
      columnDefs : [
         {
            targets: 0,
            orderable: false
         },
         {
            targets: [ 1, 2, 3, 4 ],
            className: 'dt-body-right'
         },
         {
            targets: 5,
            className: 'dt-body-left'
         }
      ]
   } );

   $( '.footer:first' ).append( $( '.dataTables_info, .dataTables_paginate' ).detach() );

   var tm = $( '#report .treemap' )

   treemap( tm, files );

   var pre     = $( '#report' );
   var border  = calc_border();

   window.onresize = function( event )
   {
      resize_report( pre, border );
      resize_treemap( tm );
   };

   resize_report( pre, border );
   resize_treemap( tm );
}

//------------------------------------------------------------------------------
