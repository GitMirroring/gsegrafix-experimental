/*******************************************************************************
*
* EventHandler.c
*
* Handles events.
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

#include "EventHandler.h"
#include "ViewMenu.h"
#include "FileMenu.h"
#include "ZoomOut.h"
#include "ZoomIn.h"
#include "GetAxisLabelPixbufs.h"
#include "DrawGraph.h"

#include "gsegraf.h"


/* Event handler */
gboolean EventHandler ( GtkWidget *window, GdkEvent *event )
   {
   /* Declare variables */
   int state, keyval,
       window_width_old, window_height_old,
       window_width_new, window_height_new;
   static int flag, flag_button1;
   static double x1_window, y1_window, x2_window, y2_window;
   double x1_box, x2_box, y1_box, y2_box,
          x1, x2, y1, y2, max_dimension,
          xtext1, xtext2, ytext1, ytext2;
   char label[21], string[51];
   FILE *fptr;
   static GnomeCanvasItem *zoom_rectangle;
   GnomeCanvasItem *text, *rectangle;


   /* Get plot box minimum and maximum values */
   x1_box = gse_context.p_plot_box_data->xmin;
   x2_box = gse_context.p_plot_box_data->xmax;
   y1_box = gse_context.p_plot_box_data->ymin;
   y2_box = gse_context.p_plot_box_data->ymax;


   /* Detect events */
   switch (event->type)
      {
      case GDK_DELETE:
         gtk_main_quit();
         break;

      case GDK_DESTROY:
         gtk_main_quit();
         break;

      case GDK_KEY_PRESS:
         state  = ((GdkEventKey*) event)->state;
         keyval = ((GdkEventKey*) event)->keyval;
         if ( state == 4 && keyval == 99 )
            {
            /* Ctrl-C */
            gtk_main_quit();
            }

         else if ( state == 0 && keyval == 65362 )
            {
            /* Up arrow */
            if ( strcmp(gse_context.p_plot_param->axis_type, "linear") == 0 )
               {
               if ( gse_context.contour_labels_flag == 1 )
                  ViewLabelCallback(1);
               else if ( gse_context.coords_display_flag == 1 )
                  ViewCoordsDisplayCallback(1);
               }
            }

         else if ( state == 0 && keyval == 65364 )
            {
            /* Down arrow */
            if ( strcmp(gse_context.p_plot_param->axis_type, "linear") == 0 )
               {
               if ( gse_context.contour_labels_flag == 1 )
                  ViewLabelCallback(-1);
               else if ( gse_context.coords_display_flag == 1 )
                  ViewCoordsDisplayCallback(-1);
               }
            }

         break;


      case GDK_BUTTON_PRESS:
         if ( gse_context.flag_2d_rect == 1 )
            {
            /* Get window coordinates of mouse position 1 for zoom rectangle */
            if ( ((GdkEventButton*) event)->button == 1 &&
                 gse_context.contour_labels_flag == 0 )
               {
               flag_button1 = 0;

               x1_window = ((GdkEventButton*) event)->x;
               y1_window = ((GdkEventButton*) event)->y;

               if ( x1_window < x1_box )
                  x1_window = x1_box;
               else if ( x1_window > x2_box )
                  x1_window = x2_box;

               if ( y1_window < y1_box )
                  y1_window = y1_box;
               else if ( y1_window > y2_box )
                  y1_window = y2_box;

               x2_window = x1_window;
               y2_window = y1_window;

               zoom_rectangle = gnome_canvas_item_new(gse_context.group,
                                                      GNOME_TYPE_CANVAS_RECT,
                                                      "x1", x1_window,
                                                      "x2", x2_window,
                                                      "y1", y1_window,
                                                      "y2", y2_window,
                                                      "fill_color_rgba", gse_context.zoom_fill_color,
                                                      "outline_color_rgba", gse_context.canvas_fg_color,
                                                      "width_pixels", 1,
                                                      NULL);

               flag_button1 = 1;
               }

            /* Write 2d contour-plot labels */
            else if ( ((GdkEventButton*) event)->button == 1 &&
                      gse_context.contour_labels_flag == 1 )
               {
               /* Get mouse coordinates */
               gse_context.xmouse = ((GdkEventButton*) event)->x;
               gse_context.ymouse = ((GdkEventButton*) event)->y;
               ViewLabelCallback(0);

               /* Write label */
               if ( gse_context.contour_label != NULL )
                  {
                  memset(label, 0, sizeof(label));
                  snprintf(label, sizeof(label), "%g", *gse_context.contour_label);
                  text = gnome_canvas_item_new(gse_context.group,
                                               GNOME_TYPE_CANVAS_TEXT,
                                               "text", label,
                                               "x", gse_context.xmouse,
                                               "y", gse_context.ymouse,
                                               "anchor", GTK_ANCHOR_CENTER,
                                               "justification", GTK_JUSTIFY_CENTER,
                                               "font-desc", gse_context.font_text,
                                               "fill_color_rgba", gse_context.canvas_fg_color,
                                               NULL);

                  gnome_canvas_item_get_bounds(text, &xtext1, &ytext1, &xtext2, &ytext2);

                  rectangle = gnome_canvas_item_new(gse_context.group,
                                                    GNOME_TYPE_CANVAS_RECT,
                                                    "x1", xtext1,
                                                    "x2", xtext2,
                                                    "y1", ytext1,
                                                    "y2", ytext2,
                                                    "fill_color_rgba", gse_context.canvas_bg_color,
                                                    "outline_color_rgba", gse_context.canvas_bg_color,
                                                    "width_pixels", 1,
                                                    NULL);

                  gnome_canvas_item_raise_to_top(text);
                  }
               }
            }

         /* Zoom out */
         if ( ((GdkEventButton*) event)->button == 3 &&
              gse_context.contour_labels_flag == 0 )
            {
            /* Stop coordinates display */
            flag = 0;
            if ( gse_context.coords_display_flag == 1 )
               {
               ViewCoordsDisplayHandler();
               flag = 1;
               }

            /* Destroy old canvas gse_context.group and zoom out */
            if ( gdk_pointer_is_grabbed() == TRUE )
               gdk_pointer_ungrab(GDK_CURRENT_TIME);
            gtk_object_destroy(GTK_OBJECT(gse_context.group));
            gdk_window_set_cursor((GdkWindow *) window->window, NULL);
            gse_context.group = GNOME_CANVAS_GROUP(gnome_canvas_item_new(gse_context.group_root,
                                                             GNOME_TYPE_CANVAS_GROUP,
                                                             "x", 0.0,
                                                             "y", 0.0,
                                                             NULL));
            ZoomOut();

            /* Restart coordinates display */
            if ( flag == 1 )
               ViewCoordsDisplayHandler();
            }

         break;

      case GDK_MOTION_NOTIFY:
         /* Get window coordinates of mouse position and draw zoom rectangle */
         if ( gse_context.flag_2d_rect == 1 && flag_button1 == 1 && gse_context.contour_labels_flag == 0 )
            {
            /* Grab mouse pointer */
            if ( gdk_pointer_is_grabbed() != TRUE )
               gdk_pointer_grab(window->window,
                                TRUE,
                                GDK_POINTER_MOTION_MASK,
                                window->window,
                                NULL,
                                GDK_CURRENT_TIME);

            /* Get mouse window coordinates */
            x2_window = ((GdkEventMotion*) event)->x;
            y2_window = ((GdkEventMotion*) event)->y;

            if ( x2_window < x1_box )
               x2_window = x1_box;
            else if ( x2_window > x2_box )
               x2_window = x2_box;

            if ( y2_window < y1_box )
               y2_window = y1_box;
            else if ( y2_window > y2_box )
               y2_window = y2_box;

            if ( x2_window >= x1_window )
               {
               x2 = x2_window;
               x1 = x1_window;
               }
            else
               {
               x2 = x1_window;
               x1 = x2_window;
               }

            if ( y2_window >= y1_window )
               {
               y2 = y2_window;
               y1 = y1_window;
               }
            else
               {
               y2 = y1_window;
               y1 = y2_window;
               }

            /* Draw rectangle */
            g_object_set(zoom_rectangle, "x1", x1, "x2", x2, "y1", y1, "y2", y2, NULL);
            }

         /* Write z values of 2d-contour data in upper left corner of plot window */
         if ( gse_context.flag_2d_rect == 1 && gse_context.contour_labels_flag == 1 )
            {
            /* Grab mouse pointer */
            gdk_pointer_grab(window->window,
                             TRUE,
                             GDK_POINTER_MOTION_MASK,
                             window->window,
                             NULL,
                             GDK_CURRENT_TIME);

            /* Get mouse window coordinates */
            gse_context.xmouse = ((GdkEventMotion*) event)->x;
            gse_context.ymouse = ((GdkEventMotion*) event)->y;

            /* Write values to plot window */
            ViewLabelCallback(0);
            memset(string, 0, sizeof(string));
            if ( gse_context.zcontour_data != NULL )
               snprintf(string, sizeof(string), "contour plot %d\nz = %g",
                        gse_context.icontour_plots, *gse_context.zcontour_data);
            else
               snprintf(string, sizeof(string), "contour plot %d",
                        gse_context.icontour_plots);
            g_object_set(gse_context.text_contour_data, "text", string, NULL);
            }

         /* Write plot type in upper left corner of plot window;                    */
         /* write x and y coordinates of mouse in lower left corner of plot window; */
         /* write corresponding z values below cursor position                      */
         if ( gse_context.flag_2d == 1 && gse_context.coords_display_flag == 1 )
            {
            /* Grab mouse pointer */
            if ( gdk_pointer_is_grabbed() != TRUE )
               gdk_pointer_grab(window->window,
                                TRUE,
                                GDK_POINTER_MOTION_MASK,
                                window->window,
                                NULL,
                                GDK_CURRENT_TIME);

            /* Get mouse window coordinates */
            gse_context.xmouse = ((GdkEventMotion*) event)->x;
            gse_context.ymouse = ((GdkEventMotion*) event)->y;

            /* Write plot type to plot window */
            ViewCoordsDisplayCallback(0);
            memset(string, 0, sizeof(string));
            if ( gse_context.plot_type_data[gse_context.itotal_plots-1] > 0 )
               snprintf(string, sizeof(string), "color plot %d",
                        gse_context.icolor_plots);
            else if ( gse_context.plot_type_data[gse_context.itotal_plots-1] < 0 )
               snprintf(string, sizeof(string), "contour plot %d",
                        gse_context.icontour_plots);
            g_object_set(gse_context.text_plot_data, "text", string, NULL);

            /* Write x and y values to plot window */
            memset(string, 0, sizeof(string));
            if ( gse_context.xy_coords_data[0] != NULL && gse_context.xy_coords_data[1] != NULL )
               {
               if ( gse_context.flag_2d_rect == 1 )
                  snprintf(string, sizeof(string), "x = %g\ny = %g",
                           *gse_context.xy_coords_data[0], *gse_context.xy_coords_data[1]);
               else if ( gse_context.flag_polar == 1 )
                  snprintf(string, sizeof(string), "\xCE\xB8 = %g\nr = %g",
                           *gse_context.xy_coords_data[0], *gse_context.xy_coords_data[1]);
               }
            g_object_set(gse_context.text_xy_coords_data, "text", string, NULL);

            /* Write z value below cursor position */
            memset(string, 0, sizeof(string));
            if ( gse_context.z_coords_data != NULL )
               {
               if ( gse_context.flag_2d_rect == 1 )
                  snprintf(string, sizeof(string), "z = %g", *gse_context.z_coords_data);
               }
            g_object_set(gse_context.text_z_coords_data,
                         "x", gse_context.xmouse, "y", gse_context.ymouse+10.0, "text", string, NULL);
            }

         break;

      case GDK_BUTTON_RELEASE:
         /* Zoom in */
         if ( gse_context.flag_2d_rect == 1 &&
              flag_button1 == 1 &&
              ((GdkEventButton*) event)->button == 1 &&
              gse_context.contour_labels_flag == 0 )
            {
            flag_button1 = 0;

            /* Stop coordinates display */
            flag = 0;
            if ( gse_context.coords_display_flag == 1 )
               {
               ViewCoordsDisplayHandler();
               flag = 1;
               }

            /* Ungrab mouse pointer and destroy last rectangle  */
            if ( gdk_pointer_is_grabbed() == TRUE )
               gdk_pointer_ungrab(GDK_CURRENT_TIME);
            gtk_object_destroy(GTK_OBJECT(zoom_rectangle));

            /* Check rectangle coordinates */
            if ( x2_window != x1_window && y2_window != y1_window )
               {
               /* Destroy old canvas gse_context.group */
               gtk_object_destroy(GTK_OBJECT(gse_context.group));

               /* Create new canvas gse_context.group */
               gse_context.group = GNOME_CANVAS_GROUP(gnome_canvas_item_new(gse_context.group_root,
                                                                GNOME_TYPE_CANVAS_GROUP,
                                                                "x", 0.0,
                                                                "y", 0.0,
                                                                NULL));

               /* Redraw plot */
               ZoomIn(x1_window, y1_window, x2_window, y2_window);
               }

            /* Restart coordinates display */
            if ( flag == 1 )
               ViewCoordsDisplayHandler();
            }

         break;

      case GDK_CONFIGURE:
         /* Draw graph first time */
         if ( gse_context.p_window_data->flag == 1 )
            {
            /* Draw graph */
            GetAxisLabelPixbufs();
            DrawGraph();
            gse_context.p_window_data->flag = 2;
            flag_button1 = 0;

            /* Save plot */
            if ( gse_context.save_filename != NULL )
               FileOK(NULL);

            /* Signal plot complete */
            if ( gse_context.p_tempfile != NULL )
               {
               if ( (fptr = fopen(gse_context.p_tempfile, "w")) != NULL )
                  {
                  fprintf(fptr, "%s", "complete");
                  fclose(fptr);
                  }
               }
            /* printf("complete\n"); */

            /* Close plot window */
            if ( gse_context.close_flag == 1 )
               {
               gtk_main_quit();
               }

            break;
            }

         /* Get old window size data */
         window_width_old  = gse_context.p_window_data->width;
         window_height_old = gse_context.p_window_data->height;

         /* Save new window size data */
         gse_context.p_window_data->width  = ((GdkEventConfigure*) event)->width;
         gse_context.p_window_data->height = ((GdkEventConfigure*) event)->height;

         /* Get new window size data */
         window_width_new  = gse_context.p_window_data->width;
         window_height_new = gse_context.p_window_data->height;

         /* Check window size change */
         if ( window_width_new  == window_width_old &&
              window_height_new == window_height_old )
            break;

         /* Calculate new tick-mark and dashed-line variables */
         if ( window_width_new >= window_height_new )
            max_dimension = window_width_new;
         else
            max_dimension = window_height_new;
         gse_context.tick_major = (8.0/768.0)*max_dimension;
         gse_context.tick_minor = 0.5*gse_context.tick_major;
         gse_context.dash = gse_context.tick_major;
         gse_context.space_dash = 0.5*gse_context.dash;
         gse_context.space_dot = gse_context.space_dash - 1.0;

         /* Stop coordinates display */
         flag = 0;
         if ( gse_context.coords_display_flag == 1 )
            {
            ViewCoordsDisplayHandler();
            flag = 1;
            }

         /* Destroy old canvas gse_context.group */
         gtk_object_destroy(GTK_OBJECT(gse_context.group));

         /* Create new canvas gse_context.group */
         gse_context.group = GNOME_CANVAS_GROUP(gnome_canvas_item_new(gse_context.group_root,
                                                          GNOME_TYPE_CANVAS_GROUP,
                                                          "x", 0.0,
                                                          "y", 0.0,
                                                          NULL));

         /* Draw graph */
         DrawGraph();

         /* Restart coordinates display */
         if ( flag == 1 )
            ViewCoordsDisplayHandler();

         break;

      default:
         break;
      }

   return FALSE;
   }
