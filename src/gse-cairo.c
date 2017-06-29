#include <cairo.h>
#include "gse-cairo.h"

void
gse_cairo_set_source_rgba (cairo_t *cr, guint32 color)
{
  cairo_set_source_rgba (cr,
			 ((color >> 24) &0xFF) / (double) 0xFF,
			 ((color >> 16) &0xFF) / (double) 0xFF,
			 ((color >> 8) & 0xFF) / (double) 0xFF,
			 ((color >> 0) & 0xFF) / (double) 0xFF);
}
