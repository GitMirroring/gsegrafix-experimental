/*******************************************************************************
*
* FileRead3d.c
*
* Reads 3d data files.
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

#include "FileRead3d.h"
#include "InitializePlot.h"
#include "Misc.h"
#include "gsegraf.h"

#include <string.h>
#include <stdlib.h>

void FileRead3d (struct gse_ctx *context, struct data_parser *parser)
   {
   /* Declare variables */
   int i, j, iplot, ipoints, imesh, icontour, icolor, nplots, npts, npts_total,
       npts_total_xmesh, npts_total_ymesh, npts_total_zmesh,
       npts_total_xcontour, npts_total_ycontour, npts_total_zcontour,
       npts_total_xcolor, npts_total_ycolor, npts_total_zcolor,
       index_filenames, index_formats,
       index, nx, ny, xindex_mesh, yindex_mesh, zindex_mesh,
       xindex_contour, yindex_contour, zindex_contour,
       xindex_color, yindex_color, zindex_color,
     ndouble, nchar;
   unsigned int size;
   double x, y, z;
   char *string = NULL, ast1, ast2, ast3;
   const char *error_str[] =
      { "Error reading mesh data file.",
        "Error reading contour data file.",
        "Not enough memory for data.",
        "Not enough memory for line-break data." };
   FILE *fptr;


   /* Get sizes of data files */
   nplots = context->plot_param.nplots;
   npts_total = 0;
   npts_total_xmesh = 0;
   npts_total_ymesh = 0;
   npts_total_zmesh = 0;
   npts_total_xcontour = 0;
   npts_total_ycontour = 0;
   npts_total_zcontour = 0;
   npts_total_xcolor = 0;
   npts_total_ycolor = 0;
   npts_total_zcolor = 0;
   index_filenames = 0;
   index_formats = 0;
   ipoints = 0;
   imesh = 0;
   icontour = 0;
   icolor = 0;
   for ( iplot=1; iplot<=nplots; iplot++ )
      {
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
      if ( strncmp (context->plot_parameters[iplot-1].plot_types, "points", 10) == 0 )
         {
         ipoints++;
         i = 0;
         ndouble = 0;
         nchar = 0;
         while ( (ndouble = fscanf(fptr, &parser->formats[index_formats], &x, &y, &z)) == 3 ||
                 ((nchar = fscanf(fptr, &parser->formats_mod[index_formats], &ast1, &ast2, &ast3)) == 3 &&
                   ast1 == '*' && ast2 == '*' && ast3 == '*') )
            {
            if ( ndouble == 3 )
               {
               i++;
               ndouble = 0;
               }
            else if ( nchar == 3 )
               {
	       context->plot_parameters[iplot-1].nlinebreaks++;
               nchar = 0;
               }
            }
         index_formats = index_formats + parser->nformats[ipoints-1];
         npts = i;
         context->plot_parameters[ipoints-1].ndata = npts;
         npts_total = npts_total + npts;
         }

      else if ( strncmp (context->plot_parameters[iplot-1].plot_types, "mesh", 10) == 0 )
         {
         imesh++;
         if ( fscanf(fptr, "%d %d", &nx, &ny) != 2 )
            {
            g_set_error_literal (&context->err, context->domain, 0, error_str[0]);
            longjmp (context->finish, 1);
            }
         npts_total_xmesh = npts_total_xmesh + nx;
         npts_total_ymesh = npts_total_ymesh + ny;
         npts_total_zmesh = npts_total_zmesh + nx*ny;
         }

      else if ( strncmp (context->plot_parameters[iplot-1].plot_types, "contour", 10) == 0 )
         {
         icontour++;
         if ( fscanf(fptr, "%d %d", &nx, &ny) != 2 )
            {
            g_set_error_literal (&context->err, context->domain, 0, error_str[1]);
            longjmp (context->finish, 1);
            }
         npts_total_xcontour = npts_total_xcontour + nx;
         npts_total_ycontour = npts_total_ycontour + ny;
         npts_total_zcontour = npts_total_zcontour + nx*ny;
         }

      else if ( strncmp (context->plot_parameters[iplot-1].plot_types, "color", 10) == 0 )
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


      /* Increment indices */
      fclose(fptr);
      index_filenames = index_filenames + parser->nfilenames[iplot-1];
      }


   /* Allocate memory for points-data arrays */
   if ( ipoints > 0 )
     if ((context->data = xmalloc (npts_total * sizeof (*context->data))) == NULL
	   )
         {
         g_set_error_literal (&context->err, context->domain, 0, error_str[2]);
         longjmp (context->finish, 1);
         }


   /* Allocate memory for mesh-data arrays */
   if ( imesh > 0 )
      if ( (context->mesh.nx = xmalloc(imesh*sizeof(int))) == NULL ||
           (context->mesh.ny = xmalloc(imesh*sizeof(int))) == NULL ||
           (context->mesh.x = xmalloc(npts_total_xmesh*sizeof(double))) == NULL ||
           (context->mesh.y = xmalloc(npts_total_ymesh*sizeof(double))) == NULL ||
           (context->mesh.z = xmalloc(npts_total_zmesh*sizeof(double))) == NULL )
         {
         g_set_error_literal (&context->err, context->domain, 0, error_str[2]);
         longjmp (context->finish, 1);
         }


   /* Allocate memory for contour-data arrays */
   if ( icontour > 0 )
      if ( (context->contour.nx = xmalloc(icontour*sizeof(int))) == NULL ||
           (context->contour.ny = xmalloc(icontour*sizeof(int))) == NULL ||
           (context->contour.x = xmalloc(npts_total_xcontour*sizeof(double))) == NULL ||
           (context->contour.y = xmalloc(npts_total_ycontour*sizeof(double))) == NULL ||
           (context->contour.z = xmalloc(npts_total_zcontour*sizeof(double))) == NULL )
         {
         g_set_error_literal (&context->err, context->domain, 0, error_str[2]);
         longjmp (context->finish, 1);
         }


   /* Allocate memory for color-data arrays */
   if ( icolor > 0 )
      if ( (context->color.nx = xmalloc(icolor*sizeof(int))) == NULL ||
           (context->color.ny = xmalloc(icolor*sizeof(int))) == NULL ||
           (context->color.x = xmalloc(npts_total_xcolor*sizeof(double))) == NULL ||
           (context->color.y = xmalloc(npts_total_ycolor*sizeof(double))) == NULL ||
           (context->color.z = xmalloc(npts_total_zcolor*sizeof(double))) == NULL )
         {
         g_set_error_literal (&context->err, context->domain, 0, error_str[2]);
         longjmp (context->finish, 1);
         }


   /* Read data files */
   index_filenames = 0;
   index_formats = 0;
   index = 0;
   xindex_mesh = 0;
   yindex_mesh = 0;
   zindex_mesh = 0;
   xindex_contour = 0;
   yindex_contour = 0;
   zindex_contour = 0;
   xindex_color = 0;
   yindex_color = 0;
   zindex_color = 0;
   ipoints = 0;
   imesh = 0;
   icontour = 0;
   icolor = 0;

   for ( iplot=1; iplot<=nplots; iplot++ )
      {
	int ichar = 0;

	context->plot_parameters[iplot-1].nlinebreak =
	  xmalloc (context->plot_parameters[iplot-1].nlinebreaks * sizeof (int));
	
      /* Open data file */
      fptr = fopen( &parser->filenames[index_filenames], "r");

      /* Read data file */
      if ( strncmp (context->plot_parameters[iplot-1].plot_types, "points", 10) == 0 )
         {
         ipoints++;
         npts = context->plot_parameters[ipoints-1].ndata;
         nchar = 0;
         for ( i=1; i<=npts; i++ )
	   {
	     if ( (ndouble = fscanf(fptr, &parser->formats[index_formats],
				    &context->data[index+i-1].x,
				    &context->data[index+i-1].y,
				    &context->data[index+i-1].z)) == 3 ||
		  (nchar = fscanf(fptr, &parser->formats_mod[index_formats], &ast1, &ast2, &ast3)) == 3 )
	       {
		 if ( ndouble != 3 && nchar == 3 )
		   {
		     ichar++;
		     context->plot_parameters[iplot-1].nlinebreak[ichar-1] = index + i - 1;
		     nchar = 0;
		     i--;
		   }
	       }
	   }
         index_formats = index_formats + parser->nformats[ipoints-1];
         index = index + context->plot_parameters[ipoints-1].ndata;
         }

      else if ( strncmp (context->plot_parameters[iplot-1].plot_types, "mesh", 10) == 0 )
         {
         imesh++;
         if ( fscanf(fptr, "%d %d", &context->mesh.nx[imesh-1], &context->mesh.ny[imesh-1]) != 2 )
            {
            g_set_error_literal (&context->err, context->domain, 0, error_str[0]);
            longjmp (context->finish, 1);
            }
         nx = context->mesh.nx[imesh-1];
         ny = context->mesh.ny[imesh-1];

         for ( i=1; i<=nx; i++ )
            if ( fscanf(fptr, "%lf", &context->mesh.x[xindex_mesh+i-1]) != 1 )
               {
               g_set_error_literal (&context->err, context->domain, 0, error_str[0]);
               longjmp (context->finish, 1);
               }

         for ( j=1; j<=ny; j++ )
            if ( fscanf(fptr, "%lf", &context->mesh.y[yindex_mesh+j-1]) != 1 )
               {
               g_set_error_literal (&context->err, context->domain, 0, error_str[0]);
               longjmp (context->finish, 1);
               }

         for ( i=1; i<=nx; i++ )
            for ( j=1; j<=ny; j++ )
               if ( fscanf(fptr, "%lf", &context->mesh.z[zindex_mesh+ny*(i-1)+j-1]) != 1 )
                  {
                  g_set_error_literal (&context->err, context->domain, 0, error_str[0]);
                  longjmp (context->finish, 1);
                  }

         xindex_mesh = xindex_mesh + nx;
         yindex_mesh = yindex_mesh + ny;
         zindex_mesh = zindex_mesh + nx*ny;
         }

      else if ( strncmp (context->plot_parameters[iplot-1].plot_types, "contour", 10) == 0 )
         {
         icontour++;
         if ( fscanf(fptr, "%d %d", &context->contour.nx[icontour-1], &context->contour.ny[icontour-1]) != 2 )
            {
            g_set_error_literal (&context->err, context->domain, 0, error_str[1]);
            longjmp (context->finish, 1);
            }
         nx = context->contour.nx[icontour-1];
         ny = context->contour.ny[icontour-1];

         for ( i=1; i<=nx; i++ )
            if ( fscanf(fptr, "%lf", &context->contour.x[xindex_contour+i-1]) != 1 )
               {
               g_set_error_literal (&context->err, context->domain, 0, error_str[1]);
               longjmp (context->finish, 1);
               }

         for ( j=1; j<=ny; j++ )
            if ( fscanf(fptr, "%lf", &context->contour.y[yindex_contour+j-1]) != 1 )
               {
               g_set_error_literal (&context->err, context->domain, 0, error_str[1]);
               longjmp (context->finish, 1);
               }

         for ( i=1; i<=nx; i++ )
            for ( j=1; j<=ny; j++ )
               if ( fscanf(fptr, "%lf", &context->contour.z[zindex_contour+ny*(i-1)+j-1]) != 1 )
                  {
                  g_set_error_literal (&context->err, context->domain, 0, error_str[1]);
                  longjmp (context->finish, 1);
                  }

         xindex_contour = xindex_contour + nx;
         yindex_contour = yindex_contour + ny;
         zindex_contour = zindex_contour + nx*ny;
         }


      else if ( strncmp (context->plot_parameters[iplot-1].plot_types, "color", 10) == 0 )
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


      /* Increment indices */
      fclose(fptr);
      index_filenames = index_filenames + parser->nfilenames[iplot-1];
      }

   return;
   }
