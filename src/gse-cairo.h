#ifndef GSE_CAIRO_H
#define GSE_CAIRO_H

#include <cairo.h>
#include <glib.h>

#include <gtk/gtk.h>

void gse_cairo_set_source_rgba (cairo_t *cr, guint32 color);

void gse_cairo_render_text_with_extents (cairo_t *cr, const char *text, int x, int y,
					 GtkAnchorType anchor,
					 guint32 color,
					 const PangoFontDescription *font_desc,
					 double *x1, double *y1, double *x2, double *y2);

void gse_cairo_render_text (cairo_t *cr, const char *text, int x, int y,
			    GtkAnchorType anchor,
			    guint32 color,
			    const PangoFontDescription *font_desc);


#endif
