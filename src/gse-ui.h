
struct gse_ui
{
  GdkPixbuf *pixbuf_logo;
  GdkPixbuf *pixbuf_window;

  /* The filename to which the a copy is to be saved */
  char *save_filename;

  int close_flag;
  
  GnomeApp *window;

  GtkWidget *canvas;
  int flag;

  GnomeCanvasGroup *group_root;

  GnomeCanvasItem *text_contour_data;
  GnomeCanvasItem *text_plot_data, *text_xy_coords_data, *text_z_coords_data;
  
  /* Declare menu bar variables */
  int height_menu_bar;
  GtkMenuBar *menu_bar;
};


extern struct gse_ui gse_user_interface;
