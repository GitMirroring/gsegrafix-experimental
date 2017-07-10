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
#include <config.h>
#include <gtk/gtk.h>
#include <cairo.h>
#include "gse-context.h"

#include "gsegraf.h"

#include "InitializePlot.h"
#include "DrawGraph.h"
#include "ZoomIn.h"
#include "ZoomOut.h"

#include <string.h>

#define _(X) X

GMenu *
create_menu ()
{
  GMenu *menu = g_menu_new ();
  GMenu *view = g_menu_new ();
  g_menu_append (view, _("Display Coordinates"), "win.coords");

  GMenu *help = g_menu_new ();
  g_menu_append (help, _("About"), "win.about");

  GMenu *file = g_menu_new ();
  g_menu_append (file, _("Quit"), "win.quit");

  g_menu_append_submenu (menu, _("File"), G_MENU_MODEL (file));
  g_menu_append_submenu (menu, _("View"), G_MENU_MODEL (view));
  g_menu_append_submenu (menu, _("Help"), G_MENU_MODEL (help));
  
  return menu;
}

gboolean
on_configure (GtkWidget *w, GdkEventConfigure *e, gpointer ud)
{
  struct gse_ctx *context = ud;

  context->window_width = e->width;
  context->window_height = e->height;
  
  return TRUE;
}

static gboolean version = FALSE;

gboolean
draw (GtkWidget *w, cairo_t *cr, gpointer ud)
{
  struct gse_ctx *context = ud;

  GdkRGBA *color;
  GtkStyleContext *sc = gtk_widget_get_style_context (w);
  gtk_style_context_get (sc,
			 GTK_STATE_FLAG_SELECTED,
			 "background-color",
			 &color, NULL);

  GtkCssProvider *cp = gtk_css_provider_new ();
  gchar *css = g_strdup_printf ("* {background-color: rgba(%d, %d, %d, 0.25);}",
				(int) (100.0 * color->red),
				(int) (100.0 * color->green),
				(int) (100.0 * color->blue));

  gtk_css_provider_load_from_data (cp, css, strlen (css), 0);

  gtk_style_context_add_provider (sc, GTK_STYLE_PROVIDER (cp),
				  GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);

  context->cr = cr;

  DrawGraph (context);

  cairo_rectangle_t *zoom = g_object_get_data (G_OBJECT (w), "zoom-area");

  if (zoom)
  {
    gtk_render_background (sc, cr,
		     zoom->x, zoom->y, zoom->width, zoom->height);
  }
  
  gtk_style_context_remove_provider (sc, GTK_STYLE_PROVIDER (cp));
  g_free (css);
  g_object_unref (cp);
  gdk_rgba_free (color);
  
  return FALSE;
}

static GOptionEntry entries[] =
{
  { "version", 'v', 0, G_OPTION_ARG_NONE, &version, "Show version and exit", NULL },
  { NULL }
};


void
du (GtkGestureDrag *gest, gdouble offsetx, gdouble offsety, gpointer ud)
{
  GtkWidget *drawing_area = GTK_WIDGET (ud);

  gdouble startx, starty;
  gtk_gesture_drag_get_start_point (gest, &startx, &starty);

  cairo_rectangle_t *zoom = g_malloc (sizeof (*zoom));
  zoom->x = startx;
  zoom->y = starty;
  zoom->width = offsetx;
  zoom->height = offsety;

  if (offsetx < 0)
    {
      zoom->width = -offsetx;
      zoom->x += offsetx;
    }

  if (offsety < 0)
    {
      zoom->height = -offsety;
      zoom->y += offsety;
    }

  g_object_set_data (G_OBJECT (drawing_area), "zoom-area", zoom);
  gtk_widget_queue_draw (drawing_area);
}

void
de (GtkGestureDrag *gest, gdouble offsetx, gdouble offsety, gpointer ud)
{
  GtkWidget *drawing_area = GTK_WIDGET (ud);
  struct gse_ctx *context = g_object_get_data (G_OBJECT (drawing_area), "context");
  gdouble startx, starty;
  gtk_gesture_drag_get_start_point (gest, &startx, &starty);

  g_free (g_object_get_data (G_OBJECT (drawing_area), "zoom-area"));
  g_object_set_data (G_OBJECT (drawing_area), "zoom-area", NULL);

  ZoomIn (context, startx, starty, startx + offsetx, starty + offsety);
  gtk_widget_queue_draw (drawing_area);
}

gboolean
released (GtkWidget *drawing_area, GdkEventButton *event, gpointer ud)
{
  struct gse_ctx *context = g_object_get_data (G_OBJECT (drawing_area), "context");
  if (event->button != 3)
    return FALSE;
  ZoomOut (context);
  gtk_widget_queue_draw (drawing_area);

  return FALSE;
}

static void
on_open (GApplication *app,
	 GFile **      files,
	 gint          n_files,
	 gchar        *hint,
	 char **filename)
{
  *filename = g_file_get_path (files[0]);
  g_application_activate (app);
}


static void
on_about (GSimpleAction *sa, GVariant *parameter, gpointer user_data)
{
  GtkWidget *dialog = gtk_about_dialog_new ();
  gtk_show_about_dialog (GTK_WINDOW (dialog),
			 "comments", _("This is not the official GseGrafix package"),
			 "version", PACKAGE_VERSION,
			 "license-type", GTK_LICENSE_GPL_3_0,
			 NULL);
}


static void
on_activate (GApplication *app, char **filename)
{
  GSimpleAction *about_action = g_simple_action_new ("about", NULL);
  g_signal_connect (about_action, "activate", G_CALLBACK (on_about), NULL);
  
  GSimpleAction *quit_action = g_simple_action_new ("quit", NULL);
  g_signal_connect_swapped (quit_action, "activate", G_CALLBACK (g_application_quit), app);

  GSimpleAction *coords_action =
    g_simple_action_new_stateful ("coords", NULL, g_variant_new_boolean (FALSE));
  
  GtkWidget *window = gtk_application_window_new (GTK_APPLICATION (app));

  g_action_map_add_action (G_ACTION_MAP (window), G_ACTION (about_action));
  g_action_map_add_action (G_ACTION_MAP (window), G_ACTION (quit_action));
  g_action_map_add_action (G_ACTION_MAP (window), G_ACTION (coords_action));
  
  g_signal_connect_swapped (window, "destroy", G_CALLBACK (g_application_quit), app);

  GtkWidget *vbox = gtk_box_new (GTK_ORIENTATION_VERTICAL, 5);
  GtkWidget *menu_bar = gtk_menu_bar_new_from_model (G_MENU_MODEL (create_menu ()));
  GtkWidget *drawing_area = gtk_drawing_area_new ();

  gtk_box_pack_start (GTK_BOX (vbox), menu_bar, FALSE, FALSE, 5);
  gtk_box_pack_start (GTK_BOX (vbox), drawing_area, TRUE, TRUE, 5);

  gtk_container_add (GTK_CONTAINER (window), vbox);

  if (*filename == NULL)
    {
      g_print ("No parameter file given\n");
      g_application_quit (app);
      return;
    }
  
  struct gse_ctx *context = gse_context_create ();
  context->p_param_file = *filename;
  InitializePlot(context);

  g_object_set_data (G_OBJECT (drawing_area), "context", context);

  GtkGesture *drag = gtk_gesture_drag_new (drawing_area);
  g_signal_connect (drag, "drag-update", G_CALLBACK (du), drawing_area);
  g_signal_connect (drag, "drag-end", G_CALLBACK (de), drawing_area);

  g_signal_connect (drawing_area, "button-release-event",
		    G_CALLBACK (released), NULL);
  
  g_signal_connect (drawing_area, "draw", G_CALLBACK (draw), context);
  g_signal_connect (drawing_area, "configure-event",
		    G_CALLBACK (on_configure), context);

  gtk_widget_show_all (window);
}


int
main (int argc, char **argv)
{
  GError *error = NULL;
  GOptionContext *optctx = g_option_context_new ("- test gsegrafix library");
  g_option_context_add_main_entries (optctx, entries, NULL);
  if (!g_option_context_parse (optctx, &argc, &argv, &error))
    {
      g_print ("option parsing failed: %s\n", error->message);
      return 1;
    }
  g_option_context_free (optctx);

  if (version)
    {
      g_print ("Version: %s\n", PACKAGE_VERSION);
      return 0;
    }

  GtkApplication *app = gtk_application_new ("gnu.gsegrafix",
					     G_APPLICATION_HANDLES_OPEN);
  char *filename = NULL;
  g_signal_connect (app, "open", G_CALLBACK (on_open), &filename);
  g_signal_connect (app, "activate", G_CALLBACK (on_activate), &filename);

  int status = g_application_run (G_APPLICATION (app), argc, argv);
  g_free (filename);
  g_object_unref (app);
  return status;
}

