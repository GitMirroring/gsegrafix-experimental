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
#include "GetAxisLabelPixbufs.h"
#include "DrawGraph.h"

#include <gnome.h>
#include "gse-ui.h"

struct gse_ui gse_user_interface;


void
on_realize ()
{
  g_print ("%s:%d %s\n", __FILE__, __LINE__, __FUNCTION__);
}

gboolean
on_expose (GtkWidget *w, GdkEvent *e, gpointer ud)
{
  GdkWindow *win = gtk_widget_get_window (w);
  g_print ("%s:%d %s\n", __FILE__, __LINE__, __FUNCTION__);
  cairo_t *cr = gdk_cairo_create (win);

  struct gse_ctx *context = gse_context_create ();

  context->cr = cr;

  context->p_param_file = "./help_files/sinc3d_param.txt";

  InitializePlot(context);

  GetAxisLabelPixbufs(context);
  DrawGraph(context);

#if 0
  cairo_select_font_face (cr, "serif",
			  CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);

  cairo_set_font_size (cr, 32.0);
  cairo_set_source_rgb (cr, 0,0,1);
  cairo_move_to (cr, 10, 50);
  cairo_show_text (cr, "Hello world");
#endif  

  cairo_destroy (cr);

  gse_context_destroy (context);
  
  return FALSE;
}



int
main (int argc, char **argv)
{
  gtk_init (&argc, &argv);

  GtkWidget *window = gtk_window_new (GTK_WINDOW_TOPLEVEL);

  GtkWidget *drawing_area = gtk_drawing_area_new ();

  gtk_container_add (GTK_CONTAINER (window), drawing_area);

  g_signal_connect (drawing_area, "realize", G_CALLBACK (on_realize), NULL);
  g_signal_connect (drawing_area, "expose-event", G_CALLBACK (on_expose), NULL);

  
  gtk_widget_show_all (window);
  
  gtk_main ();
  
  return 0;
}
