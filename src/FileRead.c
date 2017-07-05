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

#include <string.h> // for strlen
#include <stdlib.h>

static int      compare_datum_by_x ( const void *p1, const void *p2 );


void FileRead (struct gse_ctx *context, struct data_parser *parser)
   {
   /* Declare variables */
   int i, j, iplot, ipoints, ihist, icontour, icolor, nplots, npts, npts_total,
       npts_total_xcontour, npts_total_ycontour, npts_total_zcontour,
       npts_total_xcolor, npts_total_ycolor, npts_total_zcolor,
       index_filenames, index_formats, index,
       nx, ny, xindex_contour, yindex_contour, zindex_contour,
       xindex_color, yindex_color, zindex_color,
     ndouble, nchar;
   unsigned int size;
   double x, y;
   char *string = NULL, ast1, ast2;
   const char *error_str[] =
      { "Error reading contour-plot data file.",
        "Error reading color-plot data file.",
        "Not enough memory for data.",
        "Not enough memory for line-break data." };
   /* Get sizes of data files */
   nplots = context->plot_param.nplots;
   npts_total = 0;
   npts_total_xcontour = 0;
   npts_total_ycontour = 0;
   npts_total_zcontour = 0;
   npts_total_xcolor = 0;
   npts_total_ycolor = 0;
   npts_total_zcolor = 0;
   index_filenames = 0;
   index_formats = 0;
   ipoints = 0;
   ihist = 0;
   icontour = 0;
   icolor = 0;
   for ( iplot=1; iplot<=nplots; iplot++ )
      {
	FILE *fptr;
   
	/* Open data file */
      if ( (fptr = fopen( &parser->filenames[index_filenames], "r")) == NULL )
         {
         size = strlen("Cannot open data file:\n") + strlen(&parser->filenames[index_filenames]);
         string = xmalloc(size + 1);
         sprintf(string, "%s%s", "Cannot open data file:\n", &parser->filenames[index_filenames]);
         g_set_error_literal (&context->err, context->domain, 0, string);
         free(string);
         longjmp (context->finish, 1);
         }

      /* Get size of data file */
      i = 0;
      if ( strcmp(context->plot_param.axis_type, "linear")   == 0 ||
           strcmp(context->plot_param.axis_type, "semilogx") == 0 ||
           strcmp(context->plot_param.axis_type, "semilogy") == 0 ||
           strcmp(context->plot_param.axis_type, "loglog")   == 0 ||
           strcmp(context->plot_param.axis_type, "polar")    == 0 )
         {
         if ( strncmp (context->plot_parameters[iplot-1].plot_types, "points", 10) == 0 )
            {
            ipoints++;
            ndouble = 0;
            nchar = 0;
            while ( (ndouble = fscanf(fptr, &parser->formats[index_formats], &x, &y)) == 2 ||
                    ((nchar = fscanf(fptr, &parser->formats_mod[index_formats], &ast1, &ast2)) == 2 &&
                      ast1 == '*' && ast2 == '*') )
               {
               if ( ndouble == 2 )
                  {
                  i++;
                  ndouble = 0;
                  }
               else if ( nchar == 2 )
                  {
		  context->plot_parameters[iplot-1].nlinebreaks++;
                  nchar = 0;
                  }
               }
            index_formats = index_formats + parser->nformats[ipoints+ihist-1];
            npts = i;
            context->plot_parameters[ipoints+ihist-1].ndata = npts;
            npts_total = npts_total + npts;
            }

         else if ( strncmp (context->plot_parameters[iplot-1].plot_types, "histogram", 10) == 0 )
            {
            ihist++;
            while ( fscanf(fptr, &parser->formats[index_formats], &x) == 1 )
               i++;
            index_formats = index_formats + parser->nformats[ipoints+ihist-1];
            npts = i;
            context->plot_parameters[ipoints+ihist-1].ndata = npts;
            npts_total = npts_total + npts;
            }

         else if ( strncmp (context->plot_parameters[iplot-1].plot_types, "contour", 10) == 0 )
            {
            icontour++;
            if ( fscanf(fptr, "%d %d", &nx, &ny) != 2 )
               {
               g_set_error_literal (&context->err, context->domain, 0, error_str[0]);
               longjmp (context->finish, 1);
               }
            npts_total_xcontour = npts_total_xcontour + nx;
            npts_total_ycontour = npts_total_ycontour + ny;
            npts_total_zcontour = npts_total_zcontour + nx*ny;
            }

         else if ( strncmp (context->plot_parameters[iplot-1].plot_types, "color", 10)  == 0 )
            {
            icolor++;
            if ( fscanf(fptr, "%d %d", &nx, &ny) != 2 )
               {
               g_set_error_literal (&context->err, context->domain, 0, error_str[1]);
               longjmp (context->finish, 1);
               }
            npts_total_xcolor = npts_total_xcolor + nx;
            npts_total_ycolor = npts_total_ycolor + ny;
            npts_total_zcolor = npts_total_zcolor + nx*ny;
            }
         }

      /* Increment indices */
      fclose(fptr);
      index_filenames = index_filenames + parser->nfilenames[iplot-1];
      }


   /* Allocate memory for points- and histogram-data arrays */
   if (
	(context->data = xmalloc(npts_total * sizeof(*context->data))) == NULL
	)
      {
      g_set_error_literal (&context->err, context->domain, 0, error_str[2]);
      longjmp (context->finish, 1);
      }


   /* Allocate memory for contour-plot data arrays */
   if ( icontour > 0 )
      if ( (context->contour.nx = xmalloc(icontour*sizeof(int))) == NULL ||
           (context->contour.ny = xmalloc(icontour*sizeof(int))) == NULL ||
           (context->contour.x = xmalloc(npts_total_xcontour*sizeof(double))) == NULL ||
           (context->contour.y = xmalloc(npts_total_ycontour*sizeof(double))) == NULL ||
           (context->contour.z = xmalloc(npts_total_zcontour*sizeof(double))) == NULL )
         {
         g_set_error_literal (&context->err, context->domain, 0, error_str[3]);
         longjmp (context->finish, 1);
         }


   /* Allocate memory for color-plot data arrays */
   if ( icolor > 0 )
      if ( (context->color.nx = xmalloc(icolor*sizeof(int))) == NULL ||
           (context->color.ny = xmalloc(icolor*sizeof(int))) == NULL ||
           (context->color.x = xmalloc(npts_total_xcolor*sizeof(double))) == NULL ||
           (context->color.y = xmalloc(npts_total_ycolor*sizeof(double))) == NULL ||
           (context->color.z = xmalloc(npts_total_zcolor*sizeof(double))) == NULL )
         {
         g_set_error_literal (&context->err, context->domain, 0, error_str[3]);
         longjmp (context->finish, 1);
         }


   /* Read data files */
   index_filenames = 0;
   index_formats = 0;
   index = 0;
   xindex_contour = 0;
   yindex_contour = 0;
   zindex_contour = 0;
   xindex_color = 0;
   yindex_color = 0;
   zindex_color = 0;
   ipoints = 0;
   ihist = 0;
   icontour = 0;
   icolor = 0;

   for ( iplot=1; iplot<=nplots; iplot++ )
      {
	int ichar = 0;
	/* Open data file */
	FILE *fptr = fopen( &parser->filenames[index_filenames], "r");

	context->plot_parameters[iplot-1].nlinebreak =
	  xmalloc (context->plot_parameters[iplot-1].nlinebreaks * sizeof (int));
	
      /* Read data file */
      if ( strcmp(context->plot_param.axis_type, "linear")   == 0 ||
           strcmp(context->plot_param.axis_type, "semilogx") == 0 ||
           strcmp(context->plot_param.axis_type, "semilogy") == 0 ||
           strcmp(context->plot_param.axis_type, "loglog")   == 0 ||
           strcmp(context->plot_param.axis_type, "polar")    == 0 )
         {
	   if ( strncmp (context->plot_parameters[iplot-1].plot_types, "points", 10) == 0 )
	     {
	       ipoints++;
	       g_assert (ipoints+ihist == iplot);

	       //	       npts = context->plot_parameters[ipoints+ihist-1].ndata;
	       npts = context->plot_parameters[iplot-1].ndata;
	       nchar = 0;
	       for ( i=1; i<=npts; i++ )
		 {
		   if ( (ndouble = fscanf(fptr, &parser->formats[index_formats],
					  &context->data[index+i-1].x,
					  &context->data[index+i-1].y)) == 2 ||
			(nchar = fscanf(fptr, &parser->formats_mod[index_formats], &ast1, &ast2)) == 2 )
		     if ( ndouble != 2 && nchar == 2 )
		       {
			 ichar++;
			 context->plot_parameters[iplot-1].nlinebreak[ichar-1] = index + i - 1;
			 nchar = 0;
			 i--;
		       }
		 }

	       {
		 /* Modify data for logarithmic axes */
		 if ( strcmp(context->plot_param.axis_type, "semilogx") == 0 ||
		      strcmp(context->plot_param.axis_type, "loglog")   == 0 )
		   for ( i=1; i<=npts; i++ )
		     {
		       if ( context->data[index+i-1].x != 0.0 )
			 context->data[index+i-1].x = log10(fabs(context->data[index+i-1].x));
		       else
			 context->data[index+i-1].x = log10(DBL_MIN);
		     }

		 if ( strcmp(context->plot_param.axis_type, "semilogy") == 0 ||
		      strcmp(context->plot_param.axis_type, "loglog")   == 0 )
		   for ( i=1; i<=npts; i++ )
		     {
		       if ( context->data[index+i-1].y != 0.0 )
			 context->data[index+i-1].y = log10(fabs(context->data[index+i-1].y));
		       else
			 context->data[index+i-1].y = log10(DBL_MIN);
		     }
	       }

	       index_formats = index_formats + parser->nformats[ipoints+ihist-1];
	       index = index + context->plot_parameters[ipoints+ihist-1].ndata;
	     }

         else if ( strncmp (context->plot_parameters[iplot-1].plot_types, "histogram", 10) == 0 )
            {
            ihist++;
            npts = context->plot_parameters[ipoints+ihist-1].ndata;
            for ( i=1; i<=npts; i++ )
               {
		 fscanf(fptr, &parser->formats[index_formats], &context->data[index+i-1].x);
		 context->data[index+i-1].y = 0.0;
               }

	    qsort(&context->data[index], npts, sizeof(*context->data), compare_datum_by_x);
            index_formats = index_formats + parser->nformats[ipoints+ihist-1];
            index = index + context->plot_parameters[ipoints+ihist-1].ndata;
            }

         else if ( strncmp (context->plot_parameters[iplot-1].plot_types, "contour", 10) == 0 )
            {
            icontour++;
            if ( fscanf(fptr, "%d %d", &context->contour.nx[icontour-1], &context->contour.ny[icontour-1]) != 2 )
               {
               g_set_error_literal (&context->err, context->domain, 0, error_str[0]);
               longjmp (context->finish, 1);
               }
            nx = context->contour.nx[icontour-1];
            ny = context->contour.ny[icontour-1];

            for ( i=1; i<=nx; i++ )
               if ( fscanf(fptr, "%lf", &context->contour.x[xindex_contour+i-1]) != 1 )
                  {
                  g_set_error_literal (&context->err, context->domain, 0, error_str[0]);
                  longjmp (context->finish, 1);
                  }

            for ( j=1; j<=ny; j++ )
               if ( fscanf(fptr, "%lf", &context->contour.y[yindex_contour+j-1]) != 1 )
                  {
                  g_set_error_literal (&context->err, context->domain, 0, error_str[0]);
                  longjmp (context->finish, 1);
                  }

            for ( i=1; i<=nx; i++ )
               for ( j=1; j<=ny; j++ )
                  if ( fscanf(fptr, "%lf", &context->contour.z[zindex_contour+ny*(i-1)+j-1]) != 1 )
                     {
                     g_set_error_literal (&context->err, context->domain, 0, error_str[0]);
                     longjmp (context->finish, 1);
                     }

            xindex_contour = xindex_contour + nx;
            yindex_contour = yindex_contour + ny;
            zindex_contour = zindex_contour + nx*ny;
            }

         else if ( strncmp (context->plot_parameters[iplot-1].plot_types, "color", 10)  == 0 )
            {
            icolor++;
            if ( fscanf(fptr, "%d %d", &context->color.nx[icolor-1], &context->color.ny[icolor-1]) != 2 )
               {
               g_set_error_literal (&context->err, context->domain, 0, error_str[1]);
               longjmp (context->finish, 1);
               }
            nx = context->color.nx[icolor-1];
            ny = context->color.ny[icolor-1];

            for ( i=1; i<=nx; i++ )
               if ( fscanf(fptr, "%lf", &context->color.x[xindex_color+i-1]) != 1 )
                  {
                  g_set_error_literal (&context->err, context->domain, 0, error_str[1]);
                  longjmp (context->finish, 1);
                  }

            for ( j=1; j<=ny; j++ )
               if ( fscanf(fptr, "%lf", &context->color.y[yindex_color+j-1]) != 1 )
                  {
                  g_set_error_literal (&context->err, context->domain, 0, error_str[1]);
                  longjmp (context->finish, 1);
                  }

            for ( i=1; i<=nx; i++ )
               for ( j=1; j<=ny; j++ )
                  if ( fscanf(fptr, "%lf", &context->color.z[zindex_color+ny*(i-1)+j-1]) != 1 )
                     {
                     g_set_error_literal (&context->err, context->domain, 0, error_str[1]);
                     longjmp (context->finish, 1);
                     }

            xindex_color = xindex_color + nx;
            yindex_color = yindex_color + ny;
            zindex_color = zindex_color + nx*ny;
            }
         }


      /* Increment indices */
      fclose(fptr);
      index_filenames = index_filenames + parser->nfilenames[iplot-1];
      }

   return;
   }

static int
compare_datum_by_x (const void *p1_, const void *p2_)
{
  const struct datum *p1 = p1_;
  const struct datum *p2 = p2_;

  if (p1->x < p2->x)
    return -1;

  return (p1->x > p2->x);
}
