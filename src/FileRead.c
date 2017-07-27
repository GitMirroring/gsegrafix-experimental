/* This is an experimental fork of GNU GSEGrafix.  It is NOT the original work
   which can be found at http://www.gnu.org/software/gsegrafix */

/*******************************************************************************
*
* FileRead.c
*
* Contains functions:
*    FileRead
*    compare
*
* Reads 2d data files.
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

#include "FileRead.h"
#include "InitializePlot.h"
#include "Misc.h"
#include <math.h>
#include "gsegraf.h"
#include "errno.h"

#include <string.h> // for strlen
#include <stdlib.h>

#define _(X) X

void
FileRead (struct gse_ctx *context, struct data_parser *parser)
{
  int i, iplot;
  int index_formats = 0;
  int ipoints = 0;
  int ihist = 0;

  const int dimensions = (context->plot_param.axes_type == AXES_3d) ? 3 : 2;

  for (int iplot=1; iplot<= context->plot_param.nplots; iplot++ )
    {
      double x, y, z;
      int nx, ny;
	 
      struct plot_parameters *the_plot = &context->plot_parameters[iplot-1];
      /* Open the data file */
      FILE *fptr = fopen(the_plot->filename, "r");
      if ( fptr == NULL )
	{
	  char *reason = strerror (errno);
	  g_set_error (&context->err, context->domain, 0,
		       _("Cannot open data file \"%s\": %s"),
		       the_plot->filename, reason);
	  longjmp (context->finish, 1);
	}

	if ( (the_plot->plot_type == PLOT_contour)
		||
		(the_plot->plot_type == PLOT_color)
		||
		( the_plot->plot_type == PLOT_mesh )
		)
	{
	  if ( fscanf(fptr, "%d %d", &nx, &ny) != 2 )
	    {
	      g_set_error_literal (&context->err, context->domain, 0, _("Error reading data file"));
	      longjmp (context->finish, 1);
	    }
	  the_plot->samples3d.nx = nx;
	  the_plot->samples3d.ny = ny;
	  the_plot->samples3d.x = xmalloc (nx * sizeof (double));
	  the_plot->samples3d.y = xmalloc (ny * sizeof (double));
	  the_plot->samples3d.z = xmalloc (ny * nx * sizeof (double));
	}

      /* Increment indices */
      fclose(fptr);
    }

  /* Read data files */
  index_formats = 0;
  ipoints = 0;
  ihist = 0;
  for ( iplot=1; iplot <= context->plot_param.nplots; iplot++ )
    {
      struct plot_parameters *the_plot = &context->plot_parameters[iplot-1];

      int ichar = 0;
      /* Open data file */
      FILE *fptr = fopen(the_plot->filename, "r");

      the_plot->nlinebreak =
	xmalloc (the_plot->nlinebreaks * sizeof (int));

      the_plot->samples =
	xmalloc (the_plot->ndata * sizeof (*the_plot->samples));

	
      if (( the_plot->plot_type == PLOT_contour )
	       ||
	       ( the_plot->plot_type == PLOT_color )
	       ||
	       ( the_plot->plot_type == PLOT_mesh )
	       )
	{
	  int nx, ny;
	  int j;
	  if ( fscanf(fptr, "%d %d", &nx, &ny) != 2 )
	    {
	      g_set_error_literal (&context->err, context->domain, 0, _("Error reading data file"));
	      longjmp (context->finish, 1);
	    }
	  g_assert (nx == the_plot->samples3d.nx);
	  g_assert (ny == the_plot->samples3d.ny);
	    
	  for ( i=1; i<=nx; i++ )
	    {
	      double x;
	      if ( fscanf(fptr, "%lf", &x) != 1 )
		{
		  g_set_error_literal (&context->err, context->domain, 0, _("Error reading data file"));
		  longjmp (context->finish, 1);
		}
	      the_plot->samples3d.x[i-1] = x;
	    }

	  for ( j=1; j<=ny; j++ )
	    {
	      double y;
	      if ( fscanf(fptr, "%lf", &y) != 1 )
		{
		  g_set_error_literal (&context->err, context->domain, 0, _("Error reading data file"));
		  longjmp (context->finish, 1);
		}
	      the_plot->samples3d.y[j-1] = y;
	    }

	  for ( i=1; i<=nx; i++ )
	    for ( j=1; j<=ny; j++ )
	      {
		double z;
		if ( fscanf(fptr, "%lf", &z) != 1 )
		  {
		    g_set_error_literal (&context->err, context->domain, 0, _("Error reading data file"));
		    longjmp (context->finish, 1);
		  }
		the_plot->samples3d.z[ny*(i-1)+j-1] = z;
	      }
	}

      /* Increment indices */
      fclose(fptr);
    }
}
