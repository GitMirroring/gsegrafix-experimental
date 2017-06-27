/*******************************************************************************
*
* AxisLimits.c
*
* Sets axis limits to specified values.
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

#include "AxisLimits.h"
#include "AutoScale.h"
#include "Dialogs.h"
#include <math.h>
#include "gsegraf.h"


void AxisLimits ( int flag_ref )
   {
   /* Declare variables */
   int i, iplot, nplots, flag1, flag2, nx, ny, nz;
   double x1, x2, y1, y2, z1, z2, deltax, deltay, deltaz, epsx, epsy, epsz;
   const char *error_str[] = 
      { "Axis minimum must be less than axis maximum." };


   /* Get axis limits */
   if ( gse_context.axis_limits[0] == 1 )
      gse_context.p_data_min_max->xmin = gse_context.p_plot_param->axis_limits[0];
   if ( gse_context.axis_limits[1] == 1 )
      gse_context.p_data_min_max->xmax = gse_context.p_plot_param->axis_limits[1];
   if ( gse_context.axis_limits[2] == 1 )
      gse_context.p_data_min_max->ymin = gse_context.p_plot_param->axis_limits[2];
   if ( gse_context.axis_limits[3] == 1 )
      gse_context.p_data_min_max->ymax = gse_context.p_plot_param->axis_limits[3];
   if ( gse_context.axis_limits[4] == 1 )
      gse_context.p_data_min_max->zmin = gse_context.p_plot_param->axis_limits[4];
   if ( gse_context.axis_limits[5] == 1 )
      gse_context.p_data_min_max->zmax = gse_context.p_plot_param->axis_limits[5];


   /* Check axis limits */
   if ( (strcmp(gse_context.p_plot_param->axis_type, "linear")    == 0 ||
         strcmp(gse_context.p_plot_param->axis_type, "semilogx")  == 0 ||
         strcmp(gse_context.p_plot_param->axis_type, "semilogy")  == 0 ||
         strcmp(gse_context.p_plot_param->axis_type, "loglog")    == 0 ||
         strcmp(gse_context.p_plot_param->axis_type, "polar")     == 0) &&
        (gse_context.p_data_min_max->xmin >= gse_context.p_data_min_max->xmax ||
         gse_context.p_data_min_max->ymin >= gse_context.p_data_min_max->ymax) )
      {
      ErrorDialog(error_str[0]);
      exit(1);
      }

   nplots = gse_context.p_plot_param->nplots;
   if ( strcmp(gse_context.p_plot_param->axis_type, "linear") == 0 )
      {
      for ( iplot=1; iplot<=nplots; iplot++ )
         if ( (strcmp(&gse_context.plot_types[(iplot-1)*10], "contour") == 0 ||
               strcmp(&gse_context.plot_types[(iplot-1)*10], "color")   == 0) &&
              gse_context.p_data_min_max->zmin >= gse_context.p_data_min_max->zmax )
            {
            ErrorDialog(error_str[0]);
            exit(1);
            }
      }

   if ( strcmp(gse_context.p_plot_param->axis_type, "3d") == 0 &&
        (gse_context.p_data_min_max->xmin >= gse_context.p_data_min_max->xmax ||
         gse_context.p_data_min_max->ymin >= gse_context.p_data_min_max->ymax ||
         gse_context.p_data_min_max->zmin >= gse_context.p_data_min_max->zmax) )
      {
      ErrorDialog(error_str[0]);
      exit(1);
      }


   /* Get autoscale data */
   flag1 = 0;
   flag2 = 0;
   if ( strcmp(gse_context.p_plot_param->axis_type, "linear")    == 0 ||
        strcmp(gse_context.p_plot_param->axis_type, "semilogx")  == 0 ||
        strcmp(gse_context.p_plot_param->axis_type, "semilogy")  == 0 ||
        strcmp(gse_context.p_plot_param->axis_type, "loglog")    == 0 )
      {
      for ( iplot=1; iplot<=nplots; iplot++ )
         {
         if ( strcmp(&gse_context.plot_types[(iplot-1)*10], "color") == 0 )
            flag1 = 1;
         else if ( strcmp(&gse_context.plot_types[(iplot-1)*10], "contour") == 0 &&
                   gse_context.styleflags[iplot-1] == 7 )
            flag1 = 1;
         else if ( strcmp(&gse_context.plot_types[(iplot-1)*10], "contour") == 0 &&
                   (gse_context.styleflags[iplot-1] == 1 || gse_context.styleflags[iplot-1] == 3) )
            flag2 = 1;
         }

      if ( flag1 == 1 )
         AutoScale(3, 7);
      else if ( flag2 == 1 )
         AutoScale(3, 10);
      else
         AutoScale(2, 10);
      }

   else if ( strcmp(gse_context.p_plot_param->axis_type, "polar") == 0 )
      AutoScale(2, 5);

   else if ( strcmp(gse_context.p_plot_param->axis_type, "3d") == 0 )
      AutoScale(3, 7);


   /* Get old tick-mark label values */
   nx = gse_context.p_ticklabels->nxvalues;
   ny = gse_context.p_ticklabels->nyvalues;
   nz = gse_context.p_ticklabels->nzvalues;
   x1 = gse_context.p_ticklabels->xvalues[0];
   x2 = gse_context.p_ticklabels->xvalues[nx-1];
   y1 = gse_context.p_ticklabels->yvalues[0];
   y2 = gse_context.p_ticklabels->yvalues[ny-1];
   z1 = gse_context.p_ticklabels->zvalues[0];
   z2 = gse_context.p_ticklabels->zvalues[nz-1];
   deltax = (x2 - x1)/(nx - 1.0);
   deltay = (y2 - y1)/(ny - 1.0);
   deltaz = (z2 - z1)/(nz - 1.0);
   epsx = (x2 - x1)*1.0e-03;
   epsy = (y2 - y1)*1.0e-03;
   epsz = (z2 - z1)*1.0e-03;


   /* Get new tick-mark label values*/
   if ( gse_context.axis_limits[0] == 1 &&
        strcmp(gse_context.p_plot_param->axis_type, "semilogx") != 0 &&
        strcmp(gse_context.p_plot_param->axis_type, "loglog")   != 0 )
      {
      if ( gse_context.p_plot_param->axis_limits[0] - x1 > epsx )
         {
         nx--;
         x1 = x1 + deltax;
         gse_context.p_ticklabels->xoffset1 = x1 - gse_context.p_plot_param->axis_limits[0];
         }
      else
         gse_context.p_ticklabels->xoffset1 = 0.0;
      }

   if ( gse_context.axis_limits[1] == 1 && 
        strcmp(gse_context.p_plot_param->axis_type, "semilogx") != 0 &&
        strcmp(gse_context.p_plot_param->axis_type, "loglog")   != 0 )
      {
      if ( x2 - gse_context.p_plot_param->axis_limits[1] > epsx )
         {
         nx--;
         x2 = x2 - deltax;
         gse_context.p_ticklabels->xoffset2 = gse_context.p_plot_param->axis_limits[1] - x2;
         }
      else
         gse_context.p_ticklabels->xoffset2 = 0.0;
      }

   if ( gse_context.axis_limits[2] == 1 &&
        strcmp(gse_context.p_plot_param->axis_type, "semilogy") != 0 &&
        strcmp(gse_context.p_plot_param->axis_type, "loglog")   != 0 )
      {
      if ( gse_context.p_plot_param->axis_limits[2] - y1 > epsy )
         {
         ny--;
         y1 = y1 + deltay;
         gse_context.p_ticklabels->yoffset1 = y1 - gse_context.p_plot_param->axis_limits[2];
         }
      else
         gse_context.p_ticklabels->yoffset1 = 0.0;
      }

   if ( gse_context.axis_limits[3] == 1 &&
        strcmp(gse_context.p_plot_param->axis_type, "semilogy") != 0 &&
        strcmp(gse_context.p_plot_param->axis_type, "loglog")   != 0 )
      {
      if ( y2 - gse_context.p_plot_param->axis_limits[3] > epsy )
         {
         ny--;
         y2 = y2 - deltay;
         gse_context.p_ticklabels->yoffset2 = gse_context.p_plot_param->axis_limits[3] - y2;
         }
      else
         gse_context.p_ticklabels->yoffset2 = 0.0;
      }

   if ( gse_context.axis_limits[4] == 1 )
      {
      if ( gse_context.p_plot_param->axis_limits[4] - z1 > epsz )
         {
         nz--;
         z1 = z1 + deltaz;
         gse_context.p_ticklabels->zoffset1 = z1 - gse_context.p_plot_param->axis_limits[4];
         }
      else
         gse_context.p_ticklabels->zoffset1 = 0.0;
      }

   if ( gse_context.axis_limits[5] == 1 )
      {
      if ( z2 - gse_context.p_plot_param->axis_limits[5] > epsz )
         {
         nz--;
         z2 = z2 - deltaz;
         gse_context.p_ticklabels->zoffset2 = gse_context.p_plot_param->axis_limits[5] - z2;
         }
      else
         gse_context.p_ticklabels->zoffset2 = 0.0;
      }


   /* Save new tick-mark label values */
   gse_context.p_ticklabels->nxvalues = nx;
   gse_context.p_ticklabels->nyvalues = ny;
   gse_context.p_ticklabels->nzvalues = nz;
   for ( i=1; i<=nx; i++ )
      gse_context.p_ticklabels->xvalues[i-1] = x1 + (i - 1)*((x2 - x1)/(nx - 1.0));
   for ( i=1; i<=ny; i++ )
      gse_context.p_ticklabels->yvalues[i-1] = y1 + (i - 1)*((y2 - y1)/(ny - 1.0));
   for ( i=1; i<=nz; i++ )
      gse_context.p_ticklabels->zvalues[i-1] = z1 + (i - 1)*((z2 - z1)/(nz - 1.0));


   /* Save tick-mark reference data */
   if ( flag_ref == 1 )
      {
      nx = gse_context.p_ticklabels->nxvalues;
      ny = gse_context.p_ticklabels->nyvalues;
      nz = gse_context.p_ticklabels->nzvalues;
      gse_context.p_ticklabels->nxvalues_ref = nx;
      gse_context.p_ticklabels->nyvalues_ref = ny;
      gse_context.p_ticklabels->nzvalues_ref = nz;
      for ( i=1; i<=nx; i++ )
         gse_context.p_ticklabels->xvalues_ref[i-1] = gse_context.p_ticklabels->xvalues[i-1];
      for ( i=1; i<=ny; i++ )
         gse_context.p_ticklabels->yvalues_ref[i-1] = gse_context.p_ticklabels->yvalues[i-1];
      for ( i=1; i<=nz; i++ )
         gse_context.p_ticklabels->zvalues_ref[i-1] = gse_context.p_ticklabels->zvalues[i-1];
      gse_context.p_ticklabels->xoffset1_ref = gse_context.p_ticklabels->xoffset1;
      gse_context.p_ticklabels->xoffset2_ref = gse_context.p_ticklabels->xoffset2;
      gse_context.p_ticklabels->yoffset1_ref = gse_context.p_ticklabels->yoffset1;
      gse_context.p_ticklabels->yoffset2_ref = gse_context.p_ticklabels->yoffset2;
      gse_context.p_ticklabels->zoffset1_ref = gse_context.p_ticklabels->zoffset1;
      gse_context.p_ticklabels->zoffset2_ref = gse_context.p_ticklabels->zoffset2;

      gse_context.p_plot_param_3d->phi_ref   = gse_context.p_plot_param_3d->phi;
      gse_context.p_plot_param_3d->theta_ref = gse_context.p_plot_param_3d->theta;
      }

   return;
   }
