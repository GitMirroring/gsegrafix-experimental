/*******************************************************************************
*
* DataMinMax.c
*
* Finds minimum and maximum values of 2d-plot data.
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

#include "DataMinMax.h"
#include "Histogram.h"
#include "Dialogs.h"
#include <float.h>
#include <math.h>
#include "gsegraf.h"


void DataMinMax ( void )
   {
   /* Declare variables */
   int i, j, iplot, nplots, npts, index, index_plot_types,
       ipoints, ihist, icontour, icolor,
       nx, ny, xindex_contour, yindex_contour, zindex_contour,
       xindex_color, yindex_color, zindex_color,
       nlines, nsymbols;
   double xmin, xmax, ymin, ymax, zmin, zmax,
          line_coords[4], symbol_coords[2];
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
   nplots = gse_context.p_plot_param->nplots;
   index_plot_types = 0;
   index = 0;
   ipoints = 0;
   ihist = 0;
   icontour = 0;
   icolor = 0;
   xindex_contour = 0;
   yindex_contour = 0;
   zindex_contour = 0;
   xindex_color = 0;
   yindex_color = 0;
   zindex_color = 0;
   for ( iplot=1; iplot<=nplots; iplot++ )
      {
      if ( strcmp(&gse_context.plot_types[index_plot_types], "points") == 0 )
         {
         ipoints++;

         npts = gse_context.ndata[ipoints + ihist -1];
         for ( i=1; i<=npts; i++ )
            {
            if ( gse_context.xdata[index+i-1] < xmin )
               xmin = gse_context.xdata[index+i-1];

            if ( gse_context.xdata[index+i-1] > xmax )
               xmax = gse_context.xdata[index+i-1];

            if ( gse_context.ydata[index+i-1] < ymin )
               ymin = gse_context.ydata[index+i-1];

            if ( gse_context.ydata[index+i-1] > ymax )
               ymax = gse_context.ydata[index+i-1];
            }

         index = index + gse_context.ndata[ipoints+ihist-1];
         }

      else if ( strcmp(&gse_context.plot_types[index_plot_types], "histogram") == 0 )
         {
         ihist++;
         gse_context.flag_hist = 1;
         Histogram(iplot, ihist);
         gse_context.flag_hist = 0;

         if ( gse_context.binmin < xmin )
            xmin = gse_context.binmin;

         if ( gse_context.binmax > xmax )
            xmax = gse_context.binmax;

         if ( gse_context.histmin < ymin )
            ymin = gse_context.histmin;

         if ( gse_context.histmax > ymax )
            ymax = gse_context.histmax;

         index = index + gse_context.ndata[ipoints + ihist -1];
         }

      else if ( strcmp(&gse_context.plot_types[index_plot_types], "contour") == 0 )
         {
         icontour++;

         nx = gse_context.nxcontour[icontour-1];
         ny = gse_context.nycontour[icontour-1];

         if ( gse_context.xcontour[xindex_contour] < xmin )
            xmin = gse_context.xcontour[xindex_contour];

         if ( gse_context.xcontour[xindex_contour+nx-1] > xmax )
            xmax = gse_context.xcontour[xindex_contour+nx-1];

         if ( gse_context.ycontour[yindex_contour] < ymin )
            ymin = gse_context.ycontour[yindex_contour];

         if ( gse_context.ycontour[yindex_contour+ny-1] > ymax )
            ymax = gse_context.ycontour[yindex_contour+ny-1];

         for ( i=1; i<=nx; i++ )
            for ( j=1; j<=ny; j++ )
               {
               if ( gse_context.zcontour[zindex_contour+ny*(i-1)+j-1] < zmin )
                  zmin = gse_context.zcontour[zindex_contour+ny*(i-1)+j-1];
               if ( gse_context.zcontour[zindex_contour+ny*(i-1)+j-1] > zmax )
                  zmax = gse_context.zcontour[zindex_contour+ny*(i-1)+j-1];
               }

         xindex_contour = xindex_contour + nx;
         yindex_contour = yindex_contour + ny;
         zindex_contour = zindex_contour + nx*ny;
         }

      else if ( strcmp(&gse_context.plot_types[index_plot_types], "color")  == 0 )
         {
         icolor++;

         nx = gse_context.nxcolor[icolor-1];
         ny = gse_context.nycolor[icolor-1];

         if ( gse_context.xcolor[xindex_color] < xmin )
            xmin = gse_context.xcolor[xindex_color];

         if ( gse_context.xcolor[xindex_color+nx-1] > xmax )
            xmax = gse_context.xcolor[xindex_color+nx-1];

         if ( gse_context.ycolor[yindex_color] < ymin )
            ymin = gse_context.ycolor[yindex_color];

         if ( gse_context.ycolor[yindex_color+ny-1] > ymax )
            ymax = gse_context.ycolor[yindex_color+ny-1];

         for ( i=1; i<=nx; i++ )
            for ( j=1; j<=ny; j++ )
               {
               if ( gse_context.zcolor[zindex_color+ny*(i-1)+j-1] < zmin )
                  zmin = gse_context.zcolor[zindex_color+ny*(i-1)+j-1];
               if ( gse_context.zcolor[zindex_color+ny*(i-1)+j-1] > zmax )
                  zmax = gse_context.zcolor[zindex_color+ny*(i-1)+j-1];
               }

         xindex_color = xindex_color + nx;
         yindex_color = yindex_color + ny;
         zindex_color = zindex_color + nx*ny;
         }

      /* Increment indices */
      index_plot_types = index_plot_types + 10;
      }


   /* Find minimum and maximum values of line data */
   fptr = fopen(gse_context.p_param_file, "r");
   nlines = 0;
   while ( fgets(gse_context.line, gse_context.maxline, fptr) != NULL )
      {
      /* Get line coordinates */
      if ( strncmp(gse_context.line, "line_coords", 11) == 0 )
         {
         nlines++;

         if ( sscanf(gse_context.line, "%*s %lf %lf %lf %lf",
                     &line_coords[0], &line_coords[2],
                     &line_coords[1], &line_coords[3]) != 4 )
            {
            ErrorDialog(error_str[0]);
            exit(1);
            }

         /* Modify line coordinates for logarithmic and polar axes */
         if ( strcmp(gse_context.p_plot_param->axis_type, "semilogx") == 0 )
            for ( i=1; i<=3; i=i+2 )
               line_coords[i-1] = log10(fabs(line_coords[i-1]));

         else if ( strcmp(gse_context.p_plot_param->axis_type, "semilogy") == 0 )
            for ( i=2; i<=4; i=i+2 )
               line_coords[i-1] = log10(fabs(line_coords[i-1]));

         else if ( strcmp(gse_context.p_plot_param->axis_type, "loglog") == 0 )
            for ( i=1; i<=4; i++ )
               line_coords[i-1] = log10(fabs(line_coords[i-1]));

         else if ( strcmp(gse_context.p_plot_param->axis_type, "polar") == 0 )
            for ( i=1; i<=3; i=i+2 )
               line_coords[i-1] = line_coords[i-1]*deg2rad;

         /* Modify axis minimum and maximum values */
         if ( line_coords[0] < xmin )
            xmin = line_coords[0];

         if ( line_coords[0] > xmax )
            xmax = line_coords[0];

         if ( line_coords[2] < xmin )
            xmin = line_coords[2];

         if ( line_coords[2] > xmax )
            xmax = line_coords[2];

         if ( line_coords[1] < ymin )
            ymin = line_coords[1];

         if ( line_coords[1] > ymax )
            ymax = line_coords[1];

         if ( line_coords[3] < ymin )
            ymin = line_coords[3];

         if ( line_coords[3] > ymax )
            ymax = line_coords[3];
         }

      else if ( strncmp(gse_context.line, "#####", 5) == 0 )
         break;
      }
   fclose(fptr);


   /* Find minimum and maximum values of symbol data */
   fptr = fopen(gse_context.p_param_file, "r");
   nsymbols = 0;
   while ( fgets(gse_context.line, gse_context.maxline, fptr) != NULL )
      {
      /* Get symbol coordinates */
      if ( strncmp(gse_context.line, "symbol_coords", 13) == 0 )
         {
         nsymbols++;

         if ( sscanf(gse_context.line, "%*s %lf %lf",
                     &symbol_coords[0], &symbol_coords[1]) != 2 )
            {
            ErrorDialog(error_str[1]);
            exit(1);
            }

         /* Modify symbol coordinates for logarithmic and polar axes */
         if ( strcmp(gse_context.p_plot_param->axis_type, "semilogx") == 0 )
            symbol_coords[0] = log10(fabs(symbol_coords[0]));

         else if ( strcmp(gse_context.p_plot_param->axis_type, "semilogy") == 0 )
            symbol_coords[1] = log10(fabs(symbol_coords[1]));

         else if ( strcmp(gse_context.p_plot_param->axis_type, "loglog") == 0 )
            {
            symbol_coords[0] = log10(fabs(symbol_coords[0]));
            symbol_coords[1] = log10(fabs(symbol_coords[1]));
            }

         else if ( strcmp(gse_context.p_plot_param->axis_type, "polar") == 0 )
            symbol_coords[0] = symbol_coords[0]*deg2rad;

         /* Modify axis minimum and maximum values */
         if ( symbol_coords[0] < xmin )
            xmin = symbol_coords[0];

         if ( symbol_coords[0] > xmax )
            xmax = symbol_coords[0];

         if ( symbol_coords[1] < ymin )
            ymin = symbol_coords[1];

         if ( symbol_coords[1] > ymax )
            ymax = symbol_coords[1];
         }

      else if ( strncmp(gse_context.line, "#####", 5) == 0 )
         break;
      }
   fclose(fptr);


   /* Save data */
   if ( nplots > 0 || nlines > 0 || nsymbols > 0 )
      {
      gse_context.p_data_min_max->xmin = xmin;
      gse_context.p_data_min_max->xmax = xmax;
      gse_context.p_data_min_max->ymin = ymin;
      gse_context.p_data_min_max->ymax = ymax;
      }

   if ( icontour > 0 || icolor > 0 )
      {
      gse_context.p_data_min_max->zmin = zmin;
      gse_context.p_data_min_max->zmax = zmax;
      }

   return;
   }
