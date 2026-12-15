//------------------------------------------------------------------------------

function resize_file_report( pre, border, min_width )
{
   resize_report( pre, border );

   var newWidth = Math.max( pre.width(), min_width ) + 'px';

   pre.find( '.line-highlight' ).each( function()
   {
      $( this ).width( newWidth );
   } );
}

//------------------------------------------------------------------------------

function hilite_code( executed, not_executed )
{
   var pre = document.getElementById( 'report' );

   Prism.plugins.lineHighlight.highlightLines( pre, executed, 'executed' )();
   Prism.plugins.lineHighlight.highlightLines( pre, not_executed, 'not-executed' )();
}

//------------------------------------------------------------------------------

function init_page( executed, not_executed, percent )
{
   draw_stats_bar( percent );

   var t = stats_color( parseInt( percent ) );
   $( '.coverage' ).css( 'background-color', 'hsla( ' +( t * 120 ) + ' 75% 50% / 50% )' );

   hilite_code( executed, not_executed );

   var pre       = $( '#report' );
   var code      = pre.find( 'code' );
   var min_width = code.offset().left + code.outerWidth();
   var border    = calc_border();

   window.onresize = function( event )
   {
      resize_file_report( pre, border, min_width );
   };

   resize_file_report( pre, border );
}

//------------------------------------------------------------------------------
