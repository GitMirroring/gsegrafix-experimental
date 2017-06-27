#include "gsegraf.h"

#include "gse-context.h"

void
gse_context_destroy (struct gse_ctx *context)
{
   free(context->line);
   free(context->string_get);
   free(context->nfilenames);
   free(context->nformats);
   free(context->filenames);
   free(context->formats);
   free(context->formats_mod);
   free(context->nlinebreak);
   free(context->plot_types);
   free(context->styleflags);
   free(context->stylechar1);
   free(context->stylechar2);
   free(context->stylecolor1);
   free(context->stylecolor2);
   free(context->alphacolor);
   free(context->stylesizes);
   free(context->zblack);
   free(context->zwhite);
   free(context->fill_colors_rgba);
   free(context->outline_colors_rgba);
   free(context->xlabel);
   free(context->ylabel);
   free(context->zlabel);
   free(context->title);
   free(context->bin_widths);
   free(context->bin_values);
   free(context->bin_refs);
   free(context->stemflags);
   free(context->stemvalues);
   free(context->meshcolors);
   free(context->contourcolors);
   free(context->background_image_file);
   free(context->ndata);
   free(context->xdata);
   free(context->ydata);
   free(context->zdata);
   free(context->nxmesh);
   free(context->nymesh);
   free(context->xmesh);
   free(context->ymesh);
   free(context->zmesh);
   free(context->nxcontour);
   free(context->nycontour);
   free(context->xcontour);
   free(context->ycontour);
   free(context->zcontour);
   free(context->nxcolor);
   free(context->nycolor);
   free(context->xcolor);
   free(context->ycolor);
   free(context->zcolor);
   free(context->font_name);

   pango_font_description_free(context->font_date_time);
   pango_font_description_free(context->font_legend);
   pango_font_description_free(context->font_text);
   pango_font_description_free(context->font_tick_labels);
   pango_font_description_free(context->font_axis_labels);
   pango_font_description_free(context->font_title);

   if ( G_IS_OBJECT(context->pixbuf_xlabel) )
     g_object_unref(context->pixbuf_xlabel);
   if ( G_IS_OBJECT(context->pixbuf_ylabel) )
     g_object_unref(context->pixbuf_ylabel);
   if ( G_IS_OBJECT(context->pixbuf_zlabel) )
     g_object_unref(context->pixbuf_zlabel);
   if ( G_IS_OBJECT(context->pixbuf_title) )
     g_object_unref(context->pixbuf_title);
}
