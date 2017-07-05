/*******************************************************************************
*
* DataMinMax3d.c
*
* Finds minimum and maximum values of 3d-plot data.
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

#include "DataMinMax3d.h"

#include "gsegraf.h"

#include <string.h> // for strncmp

void DataMinMax3d (struct gse_ctx *context)
   {
   /* Declare variables */
   int i, j, iplot, nplots,
       npts, nx, ny, index, ipoints,
       imesh, xindex_mesh, yindex_mesh, zindex_mesh,
       icontour, xindex_contour, yindex_contour, zindex_contour,
       icolor, xindex_color, yindex_color, zindex_color,
       nlines, nsymbols;
   double xmin, xmax, ymin, ymax, zmin, zmax, line_coords[6], symbol_coords[3];
   const char *error_str[] =
      { "Invalid line coordinates.",
        "Invalid symbol coordinates." };
   FILE *fptr;

   /* Initialize min-max data */
   xmin =  DBL_MAX;
   xmax = -DBL_MAX;
   ymin =  DBL_MAX;
   ymax = -DBL_MAX;
   zmin =  DBL_MAX;
   zmax = -DBL_MAX;

   /* Find minimum and maximum values of data files */
   nplots = context->plot_param.nplots;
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
      if ( strncmp (context->plot_parameters[iplot-1].plot_types, "points", 10) == 0 )
         {
         ipoints++;
	 g_assert (ipoints == iplot);
         npts = context->plot_parameters[ipoints-1].ndata;
         for ( i=1; i<=npts; i++ )
            {
            if ( context->data[index+i-1].x < xmin )
               xmin = context->data[index+i-1].x;

            if ( context->data[index+i-1].x > xmax )
               xmax = context->data[index+i-1].x;

            if ( context->data[index+i-1].y < ymin )
               ymin = context->data[index+i-1].y;

            if ( context->data[index+i-1].y > ymax )
               ymax = context->data[index+i-1].y;

            if ( context->data[index+i-1].z < zmin )
               zmin = context->data[index+i-1].z;

            if ( context->data[index+i-1].z > zmax )
               zmax = context->data[index+i-1].z;
            }

         index = index + context->plot_parameters[ipoints-1].ndata;
         }

      else if ( strncmp (context->plot_parameters[iplot-1].plot_types, "mesh", 10) == 0 )
         {
         imesh++;

         nx = context->mesh.nx[imesh-1];
         if ( context->mesh.x[xindex_mesh] < xmin )
            xmin = context->mesh.x[xindex_mesh];
         if ( context->mesh.x[xindex_mesh+nx-1] > xmax )
            xmax = context->mesh.x[xindex_mesh+nx-1];

         ny = context->mesh.ny[imesh-1];
         if ( context->mesh.y[yindex_mesh] < ymin )
            ymin = context->mesh.y[yindex_mesh];
         if ( context->mesh.y[yindex_mesh+ny-1] > ymax )
            ymax = context->mesh.y[yindex_mesh+ny-1];

         for ( i=1; i<=nx; i++ )
            for ( j=1; j<=ny; j++ )
               {
               if ( context->mesh.z[zindex_mesh+ny*(i-1)+j-1] < zmin )
                  zmin = context->mesh.z[zindex_mesh+ny*(i-1)+j-1];
               if ( context->mesh.z[zindex_mesh+ny*(i-1)+j-1] > zmax )
                  zmax = context->mesh.z[zindex_mesh+ny*(i-1)+j-1];
               }

         xindex_mesh = xindex_mesh + nx;
         yindex_mesh = yindex_mesh + ny;
         zindex_mesh = zindex_mesh + nx*ny;
         }

      else if ( strncmp (context->plot_parameters[iplot-1].plot_types, "contour", 10) == 0 )
         {
         icontour++;

         nx = context->contour.nx[icontour-1];
         if ( context->contour.x[xindex_contour] < xmin )
            xmin = context->contour.x[xindex_contour];
         if ( context->contour.x[xindex_contour+nx-1] > xmax )
            xmax = context->contour.x[xindex_contour+nx-1];

         ny = context->contour.ny[icontour-1];
         if ( context->contour.y[yindex_contour] < ymin )
            ymin = context->contour.y[yindex_contour];
         if ( context->contour.y[yindex_contour+ny-1] > ymax )
            ymax = context->contour.y[yindex_contour+ny-1];

         for ( i=1; i<=nx; i++ )
            for ( j=1; j<=ny; j++ )
               {
               if ( context->contour.z[zindex_contour+ny*(i-1)+j-1] < zmin )
                  zmin = context->contour.z[zindex_contour+ny*(i-1)+j-1];
               if ( context->contour.z[zindex_contour+ny*(i-1)+j-1] > zmax )
                  zmax = context->contour.z[zindex_contour+ny*(i-1)+j-1];
               }

         xindex_contour = xindex_contour + nx;
         yindex_contour = yindex_contour + ny;
         zindex_contour = zindex_contour + nx*ny;
         }

      else if ( strncmp (context->plot_parameters[iplot-1].plot_types, "color", 10) == 0 )
         {
         icolor++;

         nx = context->color.nx[icolor-1];
         if ( context->color.x[xindex_color] < xmin )
            xmin = context->color.x[xindex_color];
         if ( context->color.x[xindex_color+nx-1] > xmax )
            xmax = context->color.x[xindex_color+nx-1];

         ny = context->color.ny[icolor-1];
         if ( context->color.y[yindex_color] < ymin )
            ymin = context->color.y[yindex_color];
         if ( context->color.y[yindex_color+ny-1] > ymax )
            ymax = context->color.y[yindex_color+ny-1];

         for ( i=1; i<=nx; i++ )
            for ( j=1; j<=ny; j++ )
               {
               if ( context->color.z[zindex_color+ny*(i-1)+j-1] < zmin )
                  zmin = context->color.z[zindex_color+ny*(i-1)+j-1];
               if ( context->color.z[zindex_color+ny*(i-1)+j-1] > zmax )
                  zmax = context->color.z[zindex_color+ny*(i-1)+j-1];
               }

         xindex_color = xindex_color + nx;
         yindex_color = yindex_color + ny;
         zindex_color = zindex_color + nx*ny;
         }
      }


   /* Find minimum and maximum values of line data */
   fptr = fopen(context->p_param_file, "r");
   nlines = 0;
   while ( fgets(context->line, context->maxline, fptr) != NULL )
      {
      /* Get line coordinates */
      if ( strncmp(context->line, "line_coords", 11) == 0 )
         {
         nlines++;

         if ( sscanf(context->line, "%*s %lf %lf %lf %lf %lf %lf",
                     &line_coords[0], &line_coords[3],
                     &line_coords[1], &line_coords[4],
                     &line_coords[2], &line_coords[5]) != 6 )
            {
            g_set_error_literal (&context->err, context->domain, 0, error_str[0]);
            longjmp (context->finish, 1);
            }

         /* Modify axis minimum and maximum values */
         if ( line_coords[0] < xmin )
            xmin = line_coords[0];

         if ( line_coords[0] > xmax )
            xmax = line_coords[0];

         if ( line_coords[3] < xmin )
            xmin = line_coords[3];

         if ( line_coords[3] > xmax )
            xmax = line_coords[3];

         if ( line_coords[1] < ymin )
            ymin = line_coords[1];

         if ( line_coords[1] > ymax )
            ymax = line_coords[1];

         if ( line_coords[4] < ymin )
            ymin = line_coords[4];

         if ( line_coords[4] > ymax )
            ymax = line_coords[4];

         if ( line_coords[2] < zmin )
            zmin = line_coords[2];

         if ( line_coords[2] > zmax )
            zmax = line_coords[2];

         if ( line_coords[5] < zmin )
            zmin = line_coords[5];

         if ( line_coords[5] > zmax )
            zmax = line_coords[5];
         }

      else if ( strncmp(context->line, "#####", 5) == 0 )
         break;
      }
   fclose(fptr);


   /* Find minimum and maximum values of symbol data */
   fptr = fopen(context->p_param_file, "r");
   nsymbols = 0;
   while ( fgets(context->line, context->maxline, fptr) != NULL )
      {
      /* Get symbol coordinates */
      if ( strncmp(context->line, "symbol_coords", 13) == 0 )
         {
         nsymbols++;

         if ( sscanf(context->line, "%*s %lf %lf %lf",
                     &symbol_coords[0], &symbol_coords[1], &symbol_coords[2]) != 3 )
            {
            g_set_error_literal (&context->err, context->domain, 0, error_str[1]);
            longjmp (context->finish, 1);
            }

         /* Modify axis minimum and maximum values */
         if ( symbol_coords[0] < xmin )
            xmin = symbol_coords[0];

         if ( symbol_coords[0] > xmax )
            xmax = symbol_coords[0];

         if ( symbol_coords[1] < ymin )
            ymin = symbol_coords[1];

         if ( symbol_coords[1] > ymax )
            ymax = symbol_coords[1];

         if ( symbol_coords[2] < zmin )
            ymin = symbol_coords[2];

         if ( symbol_coords[2] > zmax )
            ymax = symbol_coords[2];
         }

      else if ( strncmp(context->line, "#####", 5) == 0 )
         break;
      }
   fclose(fptr);


   /* Save data */
   if ( nplots > 0 || nlines > 0 || nsymbols > 0 )
      {
      context->data_min_max.xmin = xmin;
      context->data_min_max.xmax = xmax;
      context->data_min_max.ymin = ymin;
      context->data_min_max.ymax = ymax;
      context->data_min_max.zmin = zmin;
      context->data_min_max.zmax = zmax;
      }

   return;
   }
