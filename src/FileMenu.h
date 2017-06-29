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
struct gse_ctx;

/* FileMenu.c */
void     FileSaveAsHandler (struct gse_ctx *context);
void     FileOK ( GtkWidget *file_chooser, struct gse_ctx * );
void     FilePrintHandler (struct gse_ctx *context);
void     FileCloseHandler ( void );
void     FreeMemory ( void );
void     FilePrintPreviewHandler (struct gse_ctx *a_context);
