/*******************************************************************************
*
* DrawAxisLabels.c
*
* Draws plot box, axis labels, and title for two-dimensional plots.
*
* Copyright © 2008, 2009, 2010, 2011, 2012 Spencer A. Buckner
* http://savannah.gnu.org/projects/gsegrafix
*
* This file is part of GSEGrafix, a scientific and engineering plotting program.
*
* This program is free software: you can redistribute it and/or modify
* it under the terms of the GNU General Public License as published by
* the Free Software Foundation, either version 3 of the License, or
* (at your option) any later version.
*
* This program is distributed in the hope that it will be useful,
* but WITHOUT ANY WARRANTY; without even the implied warranty of
* MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
* GNU General Public License for more details.
*
* You should have received a copy of the GNU General Public License
* along with this program.  If not, see <http://www.gnu.org/licenses/>.
*
*******************************************************************************/


#include <math.h>
#include <string.h>
#include "gsegraf.h"


void DrawAxisLabels ( void )
   {
   /* Declare variables */
   double x1_box, x2_box, y1_box, y2_box, x, y;


   /* Get plot box minimum and maximum values */
   x1_box = p_plot_box_data->xmin;
   x2_box = p_plot_box_data->xmax;
   y1_box = p_plot_box_data->ymin;
   y2_box = p_plot_box_data->ymax;


   /* Draw plot box rectangle */
   if ( strcmp(p_plot_param->plot_box, "on") == 0 )
      gnome_canvas_item_new(group,
                            GNOME_TYPE_CANVAS_RECT,
                            "x1", x1_box,
                            "x2", x2_box,
                            "y1", y1_box,
                            "y2", y2_box,
                            "fill_color_rgba", 0xFFFFFF00,
                            "outline_color_rgba", canvas_fg_color,
                            "width_pixels", 2,
                            NULL);


   /* Draw x-axis label */
   if ( xlabel != NULL )
      {
      x = (x1_box + x2_box)/2.0;
      if ( strcmp(p_plot_param->plot_box, "on") == 0 &&
           strcmp(p_plot_param->x_tick_marks, "on") == 0 &&
           strcmp(p_plot_param->x_tick_labels, "on") == 0 )
         y = y2_box + 8.0 + font_size_tick_labels + 8.0;
      else
         y = y2_box + 8.0;
      gnome_canvas_item_new(group,
                            GNOME_TYPE_CANVAS_TEXT,
                            "text", xlabel,
                            "x", x,
                            "y", y,
                            "anchor", GTK_ANCHOR_NORTH,
                            "font-desc", font_axis_labels,
                            "fill_color_rgba", canvas_fg_color,
                            NULL);
      }


   /* Draw y-axis label */
   if ( ylabel != NULL && pixbuf_ylabel != NULL )
      {
      if ( strcmp(p_plot_param->plot_box, "on") == 0 &&
           strcmp(p_plot_param->y_tick_marks, "on") == 0 &&
           strcmp(p_plot_param->y_tick_labels, "on") == 0 )
         x = x1_box - 8.0 - width_ytick_labels - 8.0;
      else
         x = x1_box - 8.0;
      y = (y1_box + y2_box)/2.0;
      gnome_canvas_item_new(group,
                            GNOME_TYPE_CANVAS_PIXBUF,
                            "pixbuf", pixbuf_ylabel,
                            "x", x,
                            "y", y,
                            "anchor", GTK_ANCHOR_EAST,
                            NULL);
      }


   /* Draw plot title */
   if ( title != NULL )
      {
      x = (x1_box + x2_box)/2.0;
      y = y1_box - 8.0;
      gnome_canvas_item_new(group,
                            GNOME_TYPE_CANVAS_TEXT,
                            "text", title,
                            "x", x,
                            "y", y,
                            "anchor", GTK_ANCHOR_SOUTH,
                            "font-desc", font_title,
                            "fill_color_rgba", canvas_fg_color,
                            NULL);
      }

   return;
   }

