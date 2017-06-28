/*******************************************************************************
*
* GSEGraf.c
*
* Build window, specify plot-box position and size, create anti-aliased canvas,
* connect event handler, create child canvas gse_context.groups, create window menu bar,
* get plot-parameter filename, and draw graph.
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


#include "FileMenu.h"
#include "EventHandler.h"
#include "Dialogs.h"
#include "HelpMenu.h"
#include "InitializePlot.h"
#include "Misc.h"
#include "CreateMenuBar.h"
#include "gsegraf.h"
#include "gse-ui.h"

struct gse_ctx gse_context;
struct gse_ui gse_user_interface;

/* Declare external variables */
const char app_id[] = "gsegraf";
const char app_version[] = "1.0.7";
char *window_title;


int main ( int argc, char *argv[] )
   {
   /* Declare variables */
   int i;
   unsigned int size, rr, gg, bb;
   char *filename_logo = NULL;
   const char *error_str[] =
      { "Must specify plot-parameter filename.",
        "Too many arguments." };
   GnomeProgram *program;
   GnomeApp *window;
   GtkWidget *canvas;
   GtkStyle *style;
   GdkColor color;


   /* Free memory at program termination */
   atexit(FreeMemory);


   /* Initialize GNOME */
   program = gnome_program_init(app_id, app_version,
                                LIBGNOMEUI_MODULE,
                                argc, argv,
                                GNOME_PROGRAM_STANDARD_PROPERTIES,
                                GNOME_PARAM_HUMAN_READABLE_NAME, "gsegraf",
                                NULL);


   /* Get logo pixbuf */
   filename_logo = gnome_program_locate_file(program,
                                             GNOME_FILE_DOMAIN_APP_PIXMAP,
                                             "gsegrafix-logo.png",
                                             TRUE,
                                             NULL);
   if ( filename_logo != NULL )
      {
      gse_user_interface.pixbuf_logo = gdk_pixbuf_new_from_file(filename_logo, NULL);
      gtk_window_set_default_icon(gse_user_interface.pixbuf_logo);
      free(filename_logo);
      }


   /* Read argument vector */
   if ( argc < 2 )
      {
      ErrorDialog(error_str[0]);
      exit(1);
      }

   else if ( argc <= 3 )
      {
      if ( strcmp(argv[1], "-h") == 0 )
         {
         HelpHandler();
         exit(0);
         }
      else
         gse_context.p_param_file = argv[1];
      }

   else if ( argc > 3 )
      {
      ErrorDialog(error_str[1]);
      exit(1);
      }

   gse_context.p_tempfile = NULL;
   if ( argc == 3 )
      gse_context.p_tempfile = argv[2];


   /* Initialize plot */
   InitializePlot(&gse_context);
   gse_user_interface.flag = 1;   /* flag used by EventHandler and GetAxisLabelPixbufs */


   /* Create main window */
   size = strlen("GSEGrafix: ") + strlen(gse_context.p_param_file);
   window_title = xmalloc(size + 1);
   sprintf(window_title, "%s%s", "GSEGrafix: ", gse_context.p_param_file);
   window = g_object_new(GNOME_TYPE_APP,
                         "title", window_title,
                         "app-id", app_id,
                         "default-width", gse_context.p_window_data->width,
                         "default-height", gse_context.p_window_data->height,
                         NULL);


   /* gtk_widget_set_uposition(GTK_WIDGET(window), 0, 0); */
   gse_user_interface.window = window;


   /* Create menu bar */
   CreateMenuBar(&gse_context);


   /* Create antialiased canvas */
   canvas = gnome_canvas_new_aa();
   gse_user_interface.canvas = canvas;


   /* Set canvas background color */
   rr = (gse_context.canvas_bg_color/0x1000000);
   gg = (gse_context.canvas_bg_color - rr*0x1000000)/0x10000;
   bb = (gse_context.canvas_bg_color - rr*0x1000000 - gg*0x10000)/0x100;
   color.pixel = gse_context.canvas_bg_color;
   color.red   = rr*0x100 + 0xFF;
   color.green = gg*0x100 + 0xFF;
   color.blue  = bb*0x100 + 0xFF;
   style = gtk_widget_get_style(canvas);
   for ( i=1; i<=5; i++ )
      style->bg[i-1] = color;
   gtk_widget_set_style(canvas, style);


   /* Set canvas scroll region */
   gnome_canvas_set_scroll_region(GNOME_CANVAS(canvas),
                                  0.0,
                                  0.0,
                                  (double) gse_context.width_screen,
                                  (double) gse_context.height_screen);
   gnome_canvas_set_center_scroll_region(GNOME_CANVAS(canvas), 1);


   /* Connect EventHandler function */
   g_signal_connect (window, "event", G_CALLBACK(EventHandler), &gse_context);


   /* Retrieve canvas root gse_context.group and create child canvas gse_context.group */
   gse_user_interface.group_root = gnome_canvas_root(GNOME_CANVAS(canvas));
   gse_context.group = GNOME_CANVAS_GROUP(gnome_canvas_item_new(gse_user_interface.group_root,
                                                    GNOME_TYPE_CANVAS_GROUP,
                                                    "x", 0.0,
                                                    "y", 0.0,
                                                    NULL));


   /* Add canvas to window */
   gnome_app_set_contents(window, canvas);


   /* Show window */
   gtk_widget_show_all(GTK_WIDGET(window));


   /* Get menu-bar height */
   /* height_menu_bar = 25 (Fedora 8) */
   gse_user_interface.height_menu_bar
     = GTK_WIDGET(gse_user_interface.menu_bar)->allocation.height;


   /* Start application */
   gtk_main();

   return 0;
   }
