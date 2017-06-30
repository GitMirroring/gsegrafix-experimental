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


struct gse_ui
{
  GdkPixbuf *pixbuf_logo;
  GdkPixbuf *pixbuf_window;

  /* The filename to which the a copy is to be saved */
  char *save_filename;

  int close_flag;
  
  //  GnomeApp *window;

  //  GtkWidget *canvas;
  int flag;

  GnomeCanvasGroup *group_root;

  GnomeCanvasItem *text_contour_data;
  GnomeCanvasItem *text_plot_data, *text_xy_coords_data, *text_z_coords_data;
  
  /* Declare menu bar variables */
  int height_menu_bar;
  //  GtkMenuBar *menu_bar;
};


extern struct gse_ui gse_user_interface;
