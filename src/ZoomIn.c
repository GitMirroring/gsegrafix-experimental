/*******************************************************************************
*
* ZoomIn.c
*
* Causes plot to zoom to indicated rectangle.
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

#include "ZoomIn.h"
#include "AxisLimits.h"
#include "AxesEqual.h"
#include "DrawBackgroundImage.h"
#include "DrawGrid2d.h"
#include "DrawGridLog.h"
#include "PlotRectangles.h"
#include "PlotEllipses.h"
#include "DrawLegend.h"
#include "DrawImage.h"
#include "DrawDateTime.h"
#include "DrawText.h"
#include "PlotLines.h"
#include "PlotSymbols.h"
#include "PlotData2d.h"
#include "DrawTickLabels2d.h"
#include "DrawTickLabelsLog.h"
#include "DrawAxisLabels.h"


#include <math.h>
#include "gsegraf.h"


void ZoomIn ( double x1_window, double y1_window, double x2_window, double y2_window )
   {
   /* Declare variables */
   int i, nxvalues, nyvalues, nzvalues;
   double x1_box, y1_box, x2_box, y2_box,
          xmin, xmax, ymin, ymax, zmin, zmax,
          xscale, yscale,
          x1, y1, x2, y2;


   /* Get plot box minimum and maximum values */
   x1_box = gse_context.p_plot_box_data->xmin;
   x2_box = gse_context.p_plot_box_data->xmax;
   y1_box = gse_context.p_plot_box_data->ymin;
   y2_box = gse_context.p_plot_box_data->ymax;


   /* Get axis minimum and maximum values */
   nxvalues = gse_context.p_ticklabels->nxvalues;
   nyvalues = gse_context.p_ticklabels->nyvalues;
   nzvalues = gse_context.p_ticklabels->nzvalues;
   xmin = gse_context.p_ticklabels->xvalues[0];
   xmax = gse_context.p_ticklabels->xvalues[nxvalues-1];
   ymin = gse_context.p_ticklabels->yvalues[0];
   ymax = gse_context.p_ticklabels->yvalues[nyvalues-1];
   zmin = gse_context.p_ticklabels->zvalues[0];
   zmax = gse_context.p_ticklabels->zvalues[nzvalues-1];
   xmin = xmin - gse_context.p_ticklabels->xoffset1;
   xmax = xmax + gse_context.p_ticklabels->xoffset2;
   ymin = ymin - gse_context.p_ticklabels->yoffset1;
   ymax = ymax + gse_context.p_ticklabels->yoffset2;
   zmin = zmin - gse_context.p_ticklabels->zoffset1;
   zmax = zmax + gse_context.p_ticklabels->zoffset2;

   if ( strcmp(gse_context.p_plot_param->axis_type, "semilogx") == 0 ||
        strcmp(gse_context.p_plot_param->axis_type, "loglog")   == 0 )
      {
      xmin = floor(xmin);
      xmax = ceil(xmax);
      }

   if ( strcmp(gse_context.p_plot_param->axis_type, "semilogy") == 0 ||
        strcmp(gse_context.p_plot_param->axis_type, "loglog")   == 0 )
      {
      ymin = floor(ymin);
      ymax = ceil(ymax);
      }


   /* Calculate new data minimum and maximum values */
   xscale = (x2_box - x1_box)/(xmax - xmin);
   yscale = (y2_box - y1_box)/(ymax - ymin);
   x1 = xmin + (x1_window - x1_box)/xscale;
   x2 = xmin + (x2_window - x1_box)/xscale;
   y1 = ymin - (y1_window - y2_box)/yscale;
   y2 = ymin - (y2_window - y2_box)/yscale;


   /* Save new data minimum and maximum values */
   if ( x1 < x2 )
      {
      gse_context.p_data_min_max->xmin = x1;
      gse_context.p_data_min_max->xmax = x2;
      }
   else
      {
      gse_context.p_data_min_max->xmin = x2;
      gse_context.p_data_min_max->xmax = x1;
      }

   if ( y1 < y2 )
      {
      gse_context.p_data_min_max->ymin = y1;
      gse_context.p_data_min_max->ymax = y2;
      }
   else
      {
      gse_context.p_data_min_max->ymin = y2;
      gse_context.p_data_min_max->ymax = y1;
      }

   gse_context.p_data_min_max->zmin = zmin;
   gse_context.p_data_min_max->zmax = zmax;


   /* Set tick-label offsets to zero */
   gse_context.p_ticklabels->xoffset1 = 0.0;
   gse_context.p_ticklabels->xoffset2 = 0.0;
   gse_context.p_ticklabels->yoffset1 = 0.0;
   gse_context.p_ticklabels->yoffset2 = 0.0;


   /* Turn axis limits off */
   for ( i=1; i<=4; i++ )
      gse_context.axis_limits[i-1] = 0;
   for ( i=5; i<=6; i++ )
      gse_context.axis_limits[i-1] = 1;
   gse_context.p_plot_param->axis_limits[4] = zmin;
   gse_context.p_plot_param->axis_limits[5] = zmax;


   /* Draw plot */
   if ( strcmp(gse_context.p_plot_param->axis_type, "linear")   == 0 ||
        strcmp(gse_context.p_plot_param->axis_type, "semilogx") == 0 ||
        strcmp(gse_context.p_plot_param->axis_type, "semilogy") == 0 ||
        strcmp(gse_context.p_plot_param->axis_type, "loglog")   == 0 )
      {
      AxisLimits(0);
      if ( strcmp(gse_context.p_plot_param->axis_type, "linear") == 0 &&
           strcmp(gse_context.p_plot_param->axis_scale, "equal") == 0 )
         AxesEqual(0);
      DrawBackgroundImage();
      DrawGrid2d();
      DrawGridLog();
      PlotData2d();
      if ( strcmp(gse_context.p_plot_param->axis_type, "linear") == 0 )
         {
         PlotRectangles();
         PlotEllipses();
         }
      PlotLines();
      PlotSymbols();
      DrawTickLabels2d();
      DrawTickLabelsLog();
      DrawAxisLabels();
      DrawLegend();
      DrawText();
      DrawImage();
      DrawDateTime();
      }

   return;
   }
