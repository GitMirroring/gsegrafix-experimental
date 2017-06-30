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
#include <gtk/gtk.h>
#include <cairo.h>
#include "gse-context.h"


#include "gsegraf.h"

#include "InitializePlot.h"
#include "DrawGraph.h"

#include <gnome.h>
#include "gse-ui.h"

struct gse_ui gse_user_interface;

char *filename;


gboolean
on_configure (GtkWidget *w, GdkEventConfigure *e, gpointer ud)
{
  struct gse_ctx *context = ud;

  context->window_data.width = e->width;
  context->window_data.height = e->height;
  
  return TRUE;
}


gboolean
on_expose (GtkWidget *w, GdkEvent *e, gpointer ud)
{
  struct gse_ctx *context = ud;
  GdkWindow *win = gtk_widget_get_window (w);
  g_print ("%s:%d %s\n", __FILE__, __LINE__, __FUNCTION__);
  cairo_t *cr = gdk_cairo_create (win);

  context->cr = cr;

  context->p_param_file = filename;

  InitializePlot(context);

  DrawGraph(context);

  cairo_destroy (cr);

  return FALSE;
}



int
main (int argc, char **argv)
{
  if (argc < 2)
	{
	printf ("Usage: nsa <paramfile>\n");
        return 1;
	}
  gtk_init (&argc, &argv);

  filename = argv[1];

  GtkWidget *window = gtk_window_new (GTK_WINDOW_TOPLEVEL);

  GtkWidget *drawing_area = gtk_drawing_area_new ();

  gtk_container_add (GTK_CONTAINER (window), drawing_area);

  struct gse_ctx *context = gse_context_create ();

  g_signal_connect (drawing_area, "expose-event", G_CALLBACK (on_expose), context);
  g_signal_connect (drawing_area, "configure-event",
		    G_CALLBACK (on_configure), context);

  
  gtk_widget_show_all (window);
  
  gtk_main ();

  gse_context_destroy (context);
  
  return 0;
}
