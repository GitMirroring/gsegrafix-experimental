/*
  This file is part of GSEGrafix, a scientific and engineering plotting 
  program.

  Copyright (C) 2017 John Darrington

  This program is free software: you can redistribute it and/or modify
  it under the terms of the GNU General Public License as published by
  the Free Software Foundation, either version 3 of the License, or
  (at your option) any later version.

  This program is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
  GNU General Public License for more details.

  You should have received a copy of the GNU General Public License
  along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/
#include <cairo.h>
#include "gse-cairo.h"
#include <pango/pango.h>
#include <pango/pangocairo.h>

#include <gtk/gtk.h>

/* 
   A simple wrapper around cairo_set_source_rgba.
   COLOR is a 32 bit value with the format 0xRRGGBBAA
 */
void
gse_cairo_set_source_rgba (cairo_t *cr, guint32 color)
{
  cairo_set_source_rgba (cr,
			 ((color >> 24) &0xFF) / (double) 0xFF,
			 ((color >> 16) &0xFF) / (double) 0xFF,
			 ((color >> 8) & 0xFF) / (double) 0xFF,
			 ((color >> 0) & 0xFF) / (double) 0xFF);
}


void
gse_cairo_render_text_with_extents (cairo_t *cr, const char *text, int x, int y,
				    GtkAnchorType anchor,
				    guint32 color,
				    const PangoFontDescription *font_desc,
				    double *x1, double *y1, double *x2, double *y2)
{
  PangoLayout *layout = pango_cairo_create_layout (cr);

  gse_cairo_set_source_rgba (cr, color);
	   
  pango_layout_set_text (layout, text, -1);
  pango_layout_set_font_description (layout, font_desc);
  cairo_move_to (cr, x, y);

  PangoRectangle rect;
  pango_layout_get_extents (layout, NULL, &rect);

  switch (anchor)
    {
    case GTK_ANCHOR_NORTH:
      cairo_rel_move_to (cr, -rect.width / 2.0 / PANGO_SCALE, 0);
      break;
    case GTK_ANCHOR_EAST:
      cairo_rel_move_to (cr, -rect.width / PANGO_SCALE,
			 -rect.height / 2.0 / PANGO_SCALE);
      break;
    case GTK_ANCHOR_SOUTH:
      cairo_rel_move_to (cr, -rect.width / 2.0 / PANGO_SCALE,
			 -rect.height / PANGO_SCALE);
      break;
    case GTK_ANCHOR_WEST:
      cairo_rel_move_to (cr, 0,
			 -rect.height / 2.0 / PANGO_SCALE);
      break;
    case GTK_ANCHOR_SOUTH_WEST:
      cairo_rel_move_to (cr, -rect.width / PANGO_SCALE,
			 -rect.height / 2.0 / PANGO_SCALE);
      break;
    case GTK_ANCHOR_NORTH_EAST:
      cairo_rel_move_to (cr, -rect.width / PANGO_SCALE, 0);
      break;
    case GTK_ANCHOR_SOUTH_EAST:
      cairo_rel_move_to (cr, -rect.width / PANGO_SCALE,
			 -rect.height / PANGO_SCALE);
      break;
    case GTK_ANCHOR_NORTH_WEST:
      /* Nothing to be done */
      break;
    case GTK_ANCHOR_CENTER:
      cairo_rel_move_to (cr, -rect.width / 2.0 / PANGO_SCALE,
			 -rect.height / 2.0 / PANGO_SCALE);
      break;
    default:
      g_critical ("Unknown anchor value %d\n", anchor);
      break;
    }
	   
  pango_cairo_show_layout (cr, layout);

  if (x1)
    *x1 = rect.x  / (double) PANGO_SCALE;
  if (y1)
    *y1 = rect.y  / (double) PANGO_SCALE;
  if (x2)
    *x2 = (rect.x + rect.width)  / (double) PANGO_SCALE;
  if (y2)
    *y2 = (rect.y + rect.height)  / (double) PANGO_SCALE;
  
  g_object_unref (layout);
}




void
gse_cairo_render_text (cairo_t *cr, const char *text, int x, int y,
		       GtkAnchorType anchor,
		       guint32 color,
		       const PangoFontDescription *font_desc)
{

  gse_cairo_render_text_with_extents (cr, text, x, y,
				      anchor, color,
				      font_desc,
				      0, 0, 0, 0);
}


#include <gnome.h>

/* 
   Render an open line defined by the array POINTS.  N_POINTS is the size
   of the array.  LINEWIDTH is the width of the line and COLOR is its color.
 */
void
gse_cairo_render_line (cairo_t *cr, GnomeCanvasPoints *points, int n_points,
		       gint linewidth,
		       guint32 color)
{
  cairo_new_path (cr);
  cairo_set_line_width (cr, linewidth);
	  
  gse_cairo_set_source_rgba (cr, color);
	     
  int x;
  for (x = 0; x < n_points; ++x)
    {
      cairo_line_to (cr,
		     points->coords[x * 2],
		     points->coords[x * 2 + 1]);
      
    }
  cairo_stroke (cr);
}


/* 
   Render a closed polygon defined by the array POINTS.  N_POINTS is the size
   of the array (ie: the number of corners).  LINEWIDTH is the width of the outline.
   OUTLINE_COLOR is the color of the outline and FILL_COLOR the color of the 
   interior.
 */
void
gse_cairo_render_polygon (cairo_t *cr, GnomeCanvasPoints *points, int n_points,
			  gint linewidth,
			  guint32 outline_color,
			  guint32 fill_color)
{
  cairo_new_path (cr);
  cairo_set_line_width (cr, linewidth);
	  
  int x;
  for (x = 0; x < n_points; ++x)
    {
      cairo_line_to (cr,
		     points->coords[x * 2],
		     points->coords[x * 2 + 1]);
      
    }
  cairo_close_path (cr);

  gse_cairo_set_source_rgba (cr, fill_color);
  cairo_fill_preserve (cr);

  gse_cairo_set_source_rgba (cr, outline_color);
  cairo_stroke (cr);
}

/* 
   Render a circle of radius R at the position X,Y.
   LINEWIDTH is the width of the outline.  OUTLINE_COLOR is its color.
   FILL_COLOR is the color of the interior.
*/
void
gse_cairo_render_circle (cairo_t *cr,
			 double x, double y, double r,
			 gint linewidth,
			 guint32 outline_color, guint32 fill_color)
{
  cairo_set_line_width (cr, linewidth);
  cairo_arc (cr,  x, y, r, 0, 2 * M_PI);
  gse_cairo_set_source_rgba (cr, fill_color);
  cairo_fill_preserve (cr);
  gse_cairo_set_source_rgba (cr, outline_color);
  cairo_stroke (cr);
}
