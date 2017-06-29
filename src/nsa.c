#include <gtk/gtk.h>
#include <cairo.h>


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

#if 1 
  cairo_select_font_face (cr, "serif",
			  CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);

  cairo_set_font_size (cr, 32.0);
  cairo_set_source_rgb (cr, 0,0,1);
  cairo_move_to (cr, 10, 50);
  cairo_show_text (cr, "Hello world");
#endif  

  cairo_destroy (cr);
  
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
