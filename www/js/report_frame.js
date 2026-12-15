//------------------------------------------------------------------------------

function resize_report( pre, border )
{
   var height = window.innerHeight -
                border;

   pre[ 0 ].style.height = height + 'px';
}

//------------------------------------------------------------------------------

function body_top_from_window_top()
{
   var body_style  = window.getComputedStyle( document.body );
   var first_style = window.getComputedStyle( document.body.children[ 0 ] );

   var body_top_margin  = parseInt( body_style.marginTop );
   var body_top_padding = parseInt( body_style.paddingTop );
   var first_top_margin = parseInt( first_style.marginTop );

   var first_top_protrusion = first_top_margin - body_top_padding;

   return Math.max( body_top_margin, first_top_protrusion );
}

//------------------------------------------------------------------------------

function calc_border()
{
   var footer       = document.getElementsByClassName( 'footer' )[ 0 ];
   var footer_style = window.getComputedStyle( footer );
   var marginTop    = body_top_from_window_top();
   var marginBottom = parseInt( footer_style.height ) +
                      parseInt( footer_style.paddingTop ) +
                      parseInt( footer_style.paddingBottom );

   var pre = document.getElementById( 'report' );

   var border = document.body.offsetHeight +
                marginTop +
                marginBottom -
                pre.scrollHeight

   return border;
}

//------------------------------------------------------------------------------
