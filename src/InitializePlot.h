/* This is an experimental fork of GNU GSEGrafix.  It is NOT the original work
   which can be found at http://www.gnu.org/software/gsegrafix */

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

#ifndef INITIALIZE_PLOT
#define INITIALIZE_PLOT

#include <stdbool.h>
#include <glib.h>
#include <setjmp.h>
#include <cairo.h>

struct gse_ctx;
struct target;

struct data_parser
{
  GError *err;
  GQuark domain;
  jmp_buf finish;

  int maxline;
  char *line;
  char *string_get;

  char *param_file;
  
  /* A scanf format string to parse numeric data */
  char  *formats;

  /* A scanf format string to parse modifiers (typicaly asterisks) */
  char  *formats_mod;

  int *nformats;

  char *save_filename;
  bool close_after_save;
};

typedef void (*message_handler) (const char *message, gpointer aux);

struct data_parser * InitializePlot (struct gse_ctx *context, const char *filename,
				     message_handler msg, gpointer msg_aux);

void destroy_parser (struct data_parser *p);

void get_box_from_coords (const struct gse_ctx *context, double width, double height, cairo_rectangle_t *rect);
void get_box (const struct target *, const struct gse_ctx *context, cairo_rectangle_t *rect);


#endif
