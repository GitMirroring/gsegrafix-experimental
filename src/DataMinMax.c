/* This is an experimental fork of GNU GSEGrafix.  It is NOT the original work
   which can be found at http://www.gnu.org/software/gsegrafix */

/*******************************************************************************
*
* DataMinMax.c
*
* Finds minimum and maximum values of 2d-plot data.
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

#include "DataMinMax.h"
#include "Histogram.h"
#include <float.h>
#include <math.h>
#include "gsegraf.h"

#include <string.h> // for strncmp

#include "Misc.h"

#include "data-iterator.h"

#define _(X) X

void
DataMinMax (struct gse_ctx *context)
{
  const int DIM = (context->plot_param.axis_type == AXIS_3d) ? 3 : 2;
  {
    /* Find minimum and maximum values of line data */
    FILE *fptr = fopen(context->p_param_file, "r");
    int nlines = 0;
    while ( fgets(context->line, context->maxline, fptr) != NULL )
      {
	/* Get line coordinates */
	if ( strncmp(context->line, "line_coords", 11) == 0 )
	  {
	    int i;
	    double line_coords[6];

	    nlines++;

	    if ( sscanf(context->line, "%*s %lf %lf %lf %lf %lf %lf",
			&line_coords[0], &line_coords[1],
			&line_coords[2], &line_coords[3],
			&line_coords[4], &line_coords[5]) != DIM * 2)
	      {
		g_set_error_literal (&context->err, context->domain, 0,
				     _("Invalid line coordinates"));
		longjmp (context->finish, 1);
	      }

	    /* Modify line coordinates for logarithmic and polar axes */
	    if ( context->plot_param.axis_type == AXIS_semilogx )
	      for (i = 0; i < 2; ++i)
		line_coords[i] = log10(fabs(line_coords[i]));

	    else if ( context->plot_param.axis_type == AXIS_semilogy )
	      for (i = 2; i < 4; ++i)
		line_coords[i] = log10(fabs(line_coords[i]));

	    else if ( context->plot_param.axis_type == AXIS_loglog )
	      for (i = 0; i < 4; ++i)
		line_coords[i] = log10(fabs(line_coords[i]));

	    else if ( context->plot_param.axis_type == AXIS_polar )
	      for (i = 0; i < 2; ++i)
		line_coords[i] = line_coords[i]*deg2rad;

	    /* Modify axis minimum and maximum values */
	    minimize (&context->data_min_max.xmin, line_coords[0]);
	    maximize (&context->data_min_max.xmax, line_coords[0]);
	    minimize (&context->data_min_max.xmin, line_coords[1]);
	    maximize (&context->data_min_max.xmax, line_coords[1]);

	    minimize (&context->data_min_max.ymin, line_coords[2]);
	    maximize (&context->data_min_max.ymax, line_coords[2]);
	    minimize (&context->data_min_max.ymin, line_coords[3]);
	    maximize (&context->data_min_max.ymax, line_coords[3]);

	    minimize (&context->data_min_max.zmin, line_coords[4]);
	    maximize (&context->data_min_max.zmax, line_coords[4]);
	    minimize (&context->data_min_max.zmin, line_coords[5]);
	    maximize (&context->data_min_max.zmax, line_coords[5]);
	  }

	else if ( strncmp(context->line, "#####", 5) == 0 )
	  break;
      }
    fclose(fptr);
  }

  {
    /* Find minimum and maximum values of symbol data */
    FILE *fptr = fopen(context->p_param_file, "r");
    int nsymbols = 0;
    while ( fgets(context->line, context->maxline, fptr) != NULL )
      {
	/* Get symbol coordinates */
	if ( strncmp(context->line, "symbol_coords", 13) == 0 )
	  {
	    double symbol_coords[3];

	    nsymbols++;

	    if ( sscanf(context->line, "%*s %lf %lf %lf",
			&symbol_coords[0], &symbol_coords[1], &symbol_coords[2]) != DIM)
	      {
		g_set_error_literal (&context->err, context->domain, 0,
				     _("Invalid symbol coordinates"));
		longjmp (context->finish, 1);
	      }

	    /* Modify symbol coordinates for logarithmic and polar axes */
	    if ( context->plot_param.axis_type == AXIS_semilogx )
	      symbol_coords[0] = log10(fabs(symbol_coords[0]));

	    else if ( context->plot_param.axis_type == AXIS_semilogy )
	      symbol_coords[1] = log10(fabs(symbol_coords[1]));

	    else if ( context->plot_param.axis_type == AXIS_loglog )
	      {
		symbol_coords[0] = log10(fabs(symbol_coords[0]));
		symbol_coords[1] = log10(fabs(symbol_coords[1]));
	      }

	    else if ( context->plot_param.axis_type == AXIS_polar )
	      symbol_coords[0] = symbol_coords[0]*deg2rad;

	    /* Modify axis minimum and maximum values */
	    minimize (&context->data_min_max.xmin, symbol_coords[0]);
	    maximize (&context->data_min_max.xmax, symbol_coords[0]);
	    minimize (&context->data_min_max.ymin, symbol_coords[1]);
	    maximize (&context->data_min_max.ymax, symbol_coords[1]);
	    minimize (&context->data_min_max.zmin, symbol_coords[2]);
	    maximize (&context->data_min_max.zmax, symbol_coords[2]);
	  }

	else if ( strncmp(context->line, "#####", 5) == 0 )
	  break;
      }
    fclose(fptr);
  }

  /* Find minimum and maximum values of data files */
  for (int iplot=1; iplot <= context->plot_param.nplots; iplot++ )
    {
      const struct plot_parameters *the_plot = &context->plot_parameters[iplot-1];

      if ( the_plot->plot_type == PLOT_points )
	{
	  struct sample_iterator *it = it_create (the_plot);
	  for (; ! it_last(it); it_next (it))
	    {
	      const struct datum *sample = it_get(it);
	      minimize (&context->data_min_max.xmin, sample->x);
	      maximize (&context->data_min_max.xmax, sample->x);
	      minimize (&context->data_min_max.ymin, sample->y);
	      maximize (&context->data_min_max.ymax, sample->y);
	      minimize (&context->data_min_max.zmin, sample->z);
	      maximize (&context->data_min_max.zmax, sample->z);
	    }
	  it_destroy (it);
	}

      else if ( the_plot->plot_type == PLOT_histogram )
	{
	  HistogramCalculate(context, iplot);
	   
	  minimize (&context->data_min_max.xmin, the_plot->binmin);
	  maximize (&context->data_min_max.xmax, the_plot->binmax);
	  minimize (&context->data_min_max.ymin, the_plot->histmin);
	  maximize (&context->data_min_max.ymax, the_plot->histmax);
	}

      else if (
	       (the_plot->plot_type == PLOT_contour)
	       ||
	       (the_plot->plot_type == PLOT_color)
	       ||
	       ( the_plot->plot_type == PLOT_mesh )
	       )
	{
	  int i, j;
	  int nx = the_plot->samples3d.nx;
	  minimize (&context->data_min_max.xmin, the_plot->samples3d.x[0]);
	  maximize (&context->data_min_max.xmax, the_plot->samples3d.x[nx-1]);

	  int ny = the_plot->samples3d.ny;
	  minimize (&context->data_min_max.ymin, the_plot->samples3d.y[0]);
	  maximize (&context->data_min_max.ymax, the_plot->samples3d.y[ny-1]);

	  for ( i=1; i<=nx; i++ )
            for ( j=1; j<=ny; j++ )
	      {
		minimize (&context->data_min_max.zmin, the_plot->samples3d.z[ny*(i-1)+j-1]);
		maximize (&context->data_min_max.zmax, the_plot->samples3d.z[ny*(i-1)+j-1]);
	      }
	}
    }
}
