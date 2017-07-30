/* This is an experimental fork of GNU GSEGrafix.  It is NOT the original work
   which can be found at http://www.gnu.org/software/gsegrafix */

/*******************************************************************************
*
* InitializePlot.c
*
* Contains functions:
*    InitializePlot
*    PlotBox
*
* Initializes plot variables, reads plot-parameter file, checks plot-parameter
* values, calculates various plot variables, and analyzes various plot
* variables.
*
* Copyright 2017 John Darrington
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

#include "InitializePlot.h"

#include "ReadParamFile.h"
#include "CheckParamData.h"
#include "FileRead.h"
#include "DataMinMax.h"
#include "AxisLimits.h"
#include "AxesEqual.h"
#include "Misc.h"


#include <math.h>
#include "gsegraf.h"

#include <string.h>
#include <stdlib.h>


void
destroy_parser (struct data_parser *p)
{
  if (!p)
    return;
  free (p->formats);
  free (p->formats_mod);
  free (p->nformats);
  free (p->save_filename);
  free (p);
}

#include <glib/gprintf.h>

static void
emit_warning (message_handler hdlr, gpointer aux, const char *fmt, ...)
{
  va_list args;
  va_start (args, fmt);
  
  gchar *string = NULL;
  g_vasprintf (&string, fmt, args);
  
  if (hdlr)
    hdlr (string, aux);
  
  g_free (string);
  
  va_end (args);
}

struct data_parser *
InitializePlot (struct gse_ctx *context, const char *filename,
		message_handler msg, gpointer msg_aux)
{
   /* Declare variables */
   double window_width, window_height, max_dimension;
  /* Declare axis_type flags */
  int flag_linear, flag_logx, flag_logy, flag_loglog, flag_polar, flag_3d,
    flag_2d_rect;

  struct data_parser *parser = xzalloc (sizeof *parser);

  parser->param_file = g_strdup (filename);
  parser->domain = g_quark_from_string ("GSE");

  /* Read plot-parameter file */
  GError *err = NULL;
  if (! ReadParamFile(context, parser, &err))
    {
      emit_warning (msg, msg_aux, "%s", err->message);
      g_clear_error (&err);
    }

   /* Check plot-parameter values */
  if (! CheckParamData(context, parser, &err))
    {
      emit_warning (msg, msg_aux, "%s", err->message);
      g_clear_error (&err);
    }

   /* Set axis_type flags */
   flag_linear = 0;
   flag_logx = 0;
   flag_logy = 0;
   flag_loglog = 0;
   flag_polar = 0;
   flag_3d = 0;
   flag_2d_rect = 0;
   if ( context->plot_param.axes_type == AXES_linear )
      flag_linear = 1;
   else if ( context->plot_param.axes_type == AXES_semilogx )
      flag_logx = 1;
   else if ( context->plot_param.axes_type == AXES_semilogy )
      flag_logy = 1;
   else if ( context->plot_param.axes_type == AXES_loglog )
      flag_loglog = 1;
   else if ( context->plot_param.axes_type == AXES_polar )
      flag_polar = 1;
   else if ( context->plot_param.axes_type == AXES_3d )
      flag_3d = 1;

   if ( flag_linear == 1 ||
        flag_logx   == 1 ||
        flag_logy   == 1 ||
        flag_loglog == 1 )
      flag_2d_rect = 1;


   /* Calculate tick-mark and dashed-line variables */
   window_width  = context->target.window_width;
   window_height = context->target.window_height;
   if ( window_width >= window_height )
      max_dimension = window_width;
   else
      max_dimension = window_height;
   context->tick_major = (8.0/768.0)*max_dimension;
   context->tick_minor = 0.5*context->tick_major;
   context->dash = context->tick_major;
   context->space_dash = 0.5*context->dash;
   context->space_dot = context->space_dash - 1.0;


   /* Analyze plot data */
   if ( flag_2d_rect == 1 )
      {
      /* Read plot data files */
	FileRead(context, parser);

      /* Find minimum and maximum values of plot data */
      DataMinMax(context);

      /* Calculate axes */
      AxisLimits(context);
      }

   else if ( flag_polar == 1 )
      {
      /* Read plot data files */
	FileRead(context, parser);

      /* Find minimum and maximum values of plot data */
      DataMinMax(context);

      /* Adjust axes */
      AxisLimits(context);
      }

   else if ( flag_3d == 1 )
      {
      /* Read plot data file */
	FileRead(context, parser);

      /* Find minimum and maximum values of plot data */
      DataMinMax(context);

      /* Adjust axes */
      AxisLimits(context);
      }

   /* Specify plot-box coordinates */
   PlotBox(context);
   
   /* Adjust axes */
   if ( context->plot_param.axes_type == AXES_linear &&
	strcmp(context->plot_param.axis_scale, "equal") == 0 )
     AxesEqual(context);

   return parser;
}


void
PlotBox (struct gse_ctx *context)
{
   int iplot;

   /* Specify plot box screen coordinates */
   int nplots = context->plot_param.nplots;
   gboolean flag = 0;
   if ( context->plot_param.axes_type == AXES_linear )
      for ( iplot=1; iplot<=nplots; iplot++ )
	{
	   const struct plot_parameters *the_plot = &context->plot_parameters[iplot-1];

         if ( the_plot->plot_type == PLOT_color ||
              (the_plot->plot_type == PLOT_contour &&
               the_plot->styleflags == STYLE_AUTO) )
            flag = 1;
	}

   context->target.ymin = 0.09375*context->target.window_height;
   context->target.ymax = 0.84375*context->target.window_height;
   
   /* Plot types: points, contour, and histogram */
   if ( flag == 0 )
      {
      context->target.xmin = 0.15625*context->target.window_width;
      context->target.xmax = 0.90625*context->target.window_width;
      }

   /* Plot types: points, contour, histogram, and color */
   else if ( flag == 1 )
      {
      context->target.xmin = 0.18750*context->target.window_width;
      context->target.xmax = 0.75000*context->target.window_width;
      }
   }
