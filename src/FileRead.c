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
#include "Misc.h"
#include <math.h>
#include "gsegraf.h"

#include <string.h> // for strlen
#include <stdlib.h>

static int      sort_compare_double ( const void *p1, const void *p2 );


void FileRead (struct gse_ctx *context)
   {
   /* Declare variables */
   int i, j, iplot, ipoints, ihist, icontour, icolor, nplots, npts, npts_total,
       npts_total_xcontour, npts_total_ycontour, npts_total_zcontour,
       npts_total_xcolor, npts_total_ycolor, npts_total_zcolor,
       index_filenames, index_formats, index_plot_types, index,
       nx, ny, xindex_contour, yindex_contour, zindex_contour,
       xindex_color, yindex_color, zindex_color,
       ndouble, nchar, ichar;
   unsigned int size;
   double x, y;
   char *string = NULL, ast1, ast2;
   const char *error_str[] =
      { "Error reading contour-plot data file.",
        "Error reading color-plot data file.",
        "Not enough memory for data.",
        "Not enough memory for line-break data." };
   FILE *fptr;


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
   index_plot_types = 0;
   ipoints = 0;
   ihist = 0;
   icontour = 0;
   icolor = 0;
   context->nlinebreaks = 0;
   for ( iplot=1; iplot<=nplots; iplot++ )
      {
      /* Open data file */
      if ( (fptr = fopen( &context->filenames[index_filenames], "r")) == NULL )
         {
         size = strlen("Cannot open data file:\n") + strlen(&context->filenames[index_filenames]);
         string = xmalloc(size + 1);
         sprintf(string, "%s%s", "Cannot open data file:\n", &context->filenames[index_filenames]);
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
         if ( strcmp(&context->plot_types[index_plot_types], "points") == 0 )
            {
            ipoints++;
            ndouble = 0;
            nchar = 0;
            while ( (ndouble = fscanf(fptr, &context->formats[index_formats], &x, &y)) == 2 ||
                    ((nchar = fscanf(fptr, &context->formats_mod[index_formats], &ast1, &ast2)) == 2 &&
                      ast1 == '*' && ast2 == '*') )
               {
               if ( ndouble == 2 )
                  {
                  i++;
                  ndouble = 0;
                  }
               else if ( nchar == 2 )
                  {
                  context->nlinebreaks++;
                  nchar = 0;
                  }
               }
            index_formats = index_formats + context->nformats[ipoints+ihist-1];
            npts = i;
            context->ndata[ipoints+ihist-1] = npts;
            npts_total = npts_total + npts;
            }

         else if ( strcmp(&context->plot_types[index_plot_types], "histogram") == 0 )
            {
            ihist++;
            while ( fscanf(fptr, &context->formats[index_formats], &x) == 1 )
               i++;
            index_formats = index_formats + context->nformats[ipoints+ihist-1];
            npts = i;
            context->ndata[ipoints+ihist-1] = npts;
            npts_total = npts_total + npts;
            }

         else if ( strcmp(&context->plot_types[index_plot_types], "contour") == 0 )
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

         else if ( strcmp(&context->plot_types[index_plot_types], "color")  == 0 )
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
      index_filenames = index_filenames + context->nfilenames[iplot-1];
      index_plot_types = index_plot_types + 10;
      }


   /* Allocate memory for points- and histogram-data arrays */
   if ( (context->xdata = xmalloc(npts_total*sizeof(double))) == NULL ||
        (context->ydata = xmalloc(npts_total*sizeof(double))) == NULL )
      {
      g_set_error_literal (&context->err, context->domain, 0, error_str[2]);
      longjmp (context->finish, 1);
      }


   /* Allocate memory for contour-plot data arrays */
   if ( icontour > 0 )
      if ( (context->nxcontour = xmalloc(icontour*sizeof(int))) == NULL ||
           (context->nycontour = xmalloc(icontour*sizeof(int))) == NULL ||
           (context->xcontour = xmalloc(npts_total_xcontour*sizeof(double))) == NULL ||
           (context->ycontour = xmalloc(npts_total_ycontour*sizeof(double))) == NULL ||
           (context->zcontour = xmalloc(npts_total_zcontour*sizeof(double))) == NULL )
         {
         g_set_error_literal (&context->err, context->domain, 0, error_str[3]);
         longjmp (context->finish, 1);
         }


   /* Allocate memory for color-plot data arrays */
   if ( icolor > 0 )
      if ( (context->nxcolor = xmalloc(icolor*sizeof(int))) == NULL ||
           (context->nycolor = xmalloc(icolor*sizeof(int))) == NULL ||
           (context->xcolor = xmalloc(npts_total_xcolor*sizeof(double))) == NULL ||
           (context->ycolor = xmalloc(npts_total_ycolor*sizeof(double))) == NULL ||
           (context->zcolor = xmalloc(npts_total_zcolor*sizeof(double))) == NULL )
         {
         g_set_error_literal (&context->err, context->domain, 0, error_str[3]);
         longjmp (context->finish, 1);
         }


   /* Allocate memory for line-break index array */
   if ( context->nlinebreaks > 0 )
      if ( (context->nlinebreak = xmalloc(context->nlinebreaks*sizeof(int))) == NULL )
         {
         g_set_error_literal (&context->err, context->domain, 0, error_str[3]);
         longjmp (context->finish, 1);
         }


   /* Read data files */
   index_filenames = 0;
   index_formats = 0;
   index_plot_types = 0;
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
   ichar = 0;
   for ( iplot=1; iplot<=nplots; iplot++ )
      {
      /* Open data file */
      fptr = fopen( &context->filenames[index_filenames], "r");

      /* Read data file */
      if ( strcmp(context->plot_param.axis_type, "linear")   == 0 ||
           strcmp(context->plot_param.axis_type, "semilogx") == 0 ||
           strcmp(context->plot_param.axis_type, "semilogy") == 0 ||
           strcmp(context->plot_param.axis_type, "loglog")   == 0 ||
           strcmp(context->plot_param.axis_type, "polar")    == 0 )
         {
         if ( strcmp(&context->plot_types[index_plot_types], "points") == 0 )
            {
            ipoints++;
            npts = context->ndata[ipoints+ihist-1];
            nchar = 0;
            for ( i=1; i<=npts; i++ )
               if ( (ndouble = fscanf(fptr, &context->formats[index_formats], &context->xdata[index+i-1], &context->ydata[index+i-1])) == 2 ||
                    (nchar = fscanf(fptr, &context->formats_mod[index_formats], &ast1, &ast2)) == 2 )
                  if ( ndouble != 2 && nchar == 2 )
                     {
                     ichar++;
                     context->nlinebreak[ichar-1] = index + i - 1;
                     nchar = 0;
                     i--;
                     }

            /* Modify data for logarithmic axes */
            if ( strcmp(context->plot_param.axis_type, "semilogx") == 0 ||
                 strcmp(context->plot_param.axis_type, "loglog")   == 0 )
               for ( i=1; i<=npts; i++ )
                  {
                  if ( context->xdata[index+i-1] != 0.0 )
                     context->xdata[index+i-1] = log10(fabs(context->xdata[index+i-1]));
                  else
                     context->xdata[index+i-1] = log10(DBL_MIN);
                  }

            if ( strcmp(context->plot_param.axis_type, "semilogy") == 0 ||
                 strcmp(context->plot_param.axis_type, "loglog")   == 0 )
               for ( i=1; i<=npts; i++ )
                  {
                  if ( context->ydata[index+i-1] != 0.0 )
                     context->ydata[index+i-1] = log10(fabs(context->ydata[index+i-1]));
                  else
                     context->ydata[index+i-1] = log10(DBL_MIN);
                  }

            index_formats = index_formats + context->nformats[ipoints+ihist-1];
            index = index + context->ndata[ipoints+ihist-1];
            }

         else if ( strcmp(&context->plot_types[index_plot_types], "histogram") == 0 )
            {
            ihist++;
            npts = context->ndata[ipoints+ihist-1];
            for ( i=1; i<=npts; i++ )
               {
               fscanf(fptr, &context->formats[index_formats], &context->xdata[index+i-1]);
               context->ydata[index+i-1] = 0.0;
               }

            qsort(&context->xdata[index], npts, sizeof(double), sort_compare_double);
            index_formats = index_formats + context->nformats[ipoints+ihist-1];
            index = index + context->ndata[ipoints+ihist-1];
            }

         else if ( strcmp(&context->plot_types[index_plot_types], "contour") == 0 )
            {
            icontour++;
            if ( fscanf(fptr, "%d %d", &context->nxcontour[icontour-1], &context->nycontour[icontour-1]) != 2 )
               {
               g_set_error_literal (&context->err, context->domain, 0, error_str[0]);
               longjmp (context->finish, 1);
               }
            nx = context->nxcontour[icontour-1];
            ny = context->nycontour[icontour-1];

            for ( i=1; i<=nx; i++ )
               if ( fscanf(fptr, "%lf", &context->xcontour[xindex_contour+i-1]) != 1 )
                  {
                  g_set_error_literal (&context->err, context->domain, 0, error_str[0]);
                  longjmp (context->finish, 1);
                  }

            for ( j=1; j<=ny; j++ )
               if ( fscanf(fptr, "%lf", &context->ycontour[yindex_contour+j-1]) != 1 )
                  {
                  g_set_error_literal (&context->err, context->domain, 0, error_str[0]);
                  longjmp (context->finish, 1);
                  }

            for ( i=1; i<=nx; i++ )
               for ( j=1; j<=ny; j++ )
                  if ( fscanf(fptr, "%lf", &context->zcontour[zindex_contour+ny*(i-1)+j-1]) != 1 )
                     {
                     g_set_error_literal (&context->err, context->domain, 0, error_str[0]);
                     longjmp (context->finish, 1);
                     }

            xindex_contour = xindex_contour + nx;
            yindex_contour = yindex_contour + ny;
            zindex_contour = zindex_contour + nx*ny;
            }

         else if ( strcmp(&context->plot_types[index_plot_types], "color")  == 0 )
            {
            icolor++;
            if ( fscanf(fptr, "%d %d", &context->nxcolor[icolor-1], &context->nycolor[icolor-1]) != 2 )
               {
               g_set_error_literal (&context->err, context->domain, 0, error_str[1]);
               longjmp (context->finish, 1);
               }
            nx = context->nxcolor[icolor-1];
            ny = context->nycolor[icolor-1];

            for ( i=1; i<=nx; i++ )
               if ( fscanf(fptr, "%lf", &context->xcolor[xindex_color+i-1]) != 1 )
                  {
                  g_set_error_literal (&context->err, context->domain, 0, error_str[1]);
                  longjmp (context->finish, 1);
                  }

            for ( j=1; j<=ny; j++ )
               if ( fscanf(fptr, "%lf", &context->ycolor[yindex_color+j-1]) != 1 )
                  {
                  g_set_error_literal (&context->err, context->domain, 0, error_str[1]);
                  longjmp (context->finish, 1);
                  }

            for ( i=1; i<=nx; i++ )
               for ( j=1; j<=ny; j++ )
                  if ( fscanf(fptr, "%lf", &context->zcolor[zindex_color+ny*(i-1)+j-1]) != 1 )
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
      index_filenames = index_filenames + context->nfilenames[iplot-1];
      index_plot_types = index_plot_types + 10;
      }

   return;
   }


static int
sort_compare_double ( const void *p1, const void *p2 )
   {
   double key = *(const double *) p1,
          x   = *(const double *) p2;

   if ( key < x )
      return -1;
   else if ( key == x )
      return 0;
   else
      return 1;
   }
