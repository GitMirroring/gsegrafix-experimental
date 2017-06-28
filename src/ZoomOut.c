/*******************************************************************************
*
* ZoomOut.c
*
* Causes plot to zoom out to original plot.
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

#include "ZoomOut.h"
#include "PlotData2d.h"
#include "DrawBackgroundImage.h"
#include "DrawGrid2d.h"
#include "DrawGridLog.h"
#include "PlotRectangles.h"
#include "PlotEllipses.h"
#include "DrawDateTime.h"
#include "DrawText.h"
#include "PlotLines.h"
#include "PlotSymbols.h"
#include "DrawLegend.h"
#include "DrawImage.h"
#include "PlotData3d.h"
#include "DrawLabels3d.h"
#include "DrawTickLabels2d.h"
#include "DrawTickLabelsLog.h"
#include "DrawAxisLabels.h"
#include "PolarPlot.h"
#include "Initialize3d.h"
#include "DrawGrid3d.h"
#include "DrawTickMarks3d.h"

#include "gsegraf.h"


void ZoomOut (struct gse_ctx *context)
   {
   /* Declare variables */
   int i, nx, ny, nz;


   /* Draw original plot */
   if ( strcmp(context->p_plot_param->axis_type, "linear")   == 0 ||
        strcmp(context->p_plot_param->axis_type, "semilogx") == 0 ||
        strcmp(context->p_plot_param->axis_type, "semilogy") == 0 ||
        strcmp(context->p_plot_param->axis_type, "loglog")   == 0 )
      {
      /* Get tick-mark reference values */
      nx = context->p_ticklabels->nxvalues_ref;
      ny = context->p_ticklabels->nyvalues_ref;
      nz = context->p_ticklabels->nzvalues_ref;
      context->p_ticklabels->nxvalues = nx;
      context->p_ticklabels->nyvalues = ny;
      context->p_ticklabels->nzvalues = nz;
      for ( i=1; i<=nx; i++ )
         context->p_ticklabels->xvalues[i-1] = context->p_ticklabels->xvalues_ref[i-1];
      for ( i=1; i<=ny; i++ )
         context->p_ticklabels->yvalues[i-1] = context->p_ticklabels->yvalues_ref[i-1];
      for ( i=1; i<=nz; i++ )
         context->p_ticklabels->zvalues[i-1] = context->p_ticklabels->zvalues_ref[i-1];
      context->p_ticklabels->xoffset1 = context->p_ticklabels->xoffset1_ref;
      context->p_ticklabels->xoffset2 = context->p_ticklabels->xoffset2_ref;
      context->p_ticklabels->yoffset1 = context->p_ticklabels->yoffset1_ref;
      context->p_ticklabels->yoffset2 = context->p_ticklabels->yoffset2_ref;
      context->p_ticklabels->zoffset1 = context->p_ticklabels->zoffset1_ref;
      context->p_ticklabels->zoffset2 = context->p_ticklabels->zoffset2_ref;

      /* Draw plot */
      DrawBackgroundImage(context);
      DrawGrid2d(context);
      DrawGridLog(context);
      PlotData2d(context);
      if ( strcmp(context->p_plot_param->axis_type, "linear") == 0 )
         {
         PlotRectangles(context);
         PlotEllipses(context);
         }
      PlotLines();
      PlotSymbols(context);
      DrawTickLabels2d(context);
      DrawTickLabelsLog();
      DrawAxisLabels();
      DrawLegend();
      DrawText();
      DrawImage();
      DrawDateTime();
      }

   else if ( strcmp(context->p_plot_param->axis_type, "polar") == 0 )
      {
      /* Get tick-mark reference values */
      ny = context->p_ticklabels->nyvalues_ref;
      context->p_ticklabels->nyvalues = ny;
      for ( i=1; i<=ny; i++ )
         context->p_ticklabels->yvalues[i-1] = context->p_ticklabels->yvalues_ref[i-1];
      context->p_ticklabels->yoffset1 = context->p_ticklabels->yoffset1_ref;
      context->p_ticklabels->yoffset2 = context->p_ticklabels->yoffset2_ref;

      /* Draw plot */
      DrawBackgroundImage(context);
      PolarPlot(context);
      DrawLegend();
      DrawText();
      DrawImage();
      DrawDateTime();
      }

   else if ( strcmp(context->p_plot_param->axis_type, "3d") == 0 )
      {
      /* Get tick-mark reference values */
      nx = context->p_ticklabels->nxvalues_ref;
      ny = context->p_ticklabels->nyvalues_ref;
      nz = context->p_ticklabels->nzvalues_ref;
      context->p_ticklabels->nxvalues = nx;
      context->p_ticklabels->nyvalues = ny;
      context->p_ticklabels->nzvalues = nz;
      for ( i=1; i<=nx; i++ )
         context->p_ticklabels->xvalues[i-1] = context->p_ticklabels->xvalues_ref[i-1];
      for ( i=1; i<=ny; i++ )
         context->p_ticklabels->yvalues[i-1] = context->p_ticklabels->yvalues_ref[i-1];
      for ( i=1; i<=nz; i++ )
         context->p_ticklabels->zvalues[i-1] = context->p_ticklabels->zvalues_ref[i-1];
      context->p_ticklabels->xoffset1 = context->p_ticklabels->xoffset1_ref;
      context->p_ticklabels->xoffset2 = context->p_ticklabels->xoffset2_ref;
      context->p_ticklabels->yoffset1 = context->p_ticklabels->yoffset1_ref;
      context->p_ticklabels->yoffset2 = context->p_ticklabels->yoffset2_ref;
      context->p_ticklabels->zoffset1 = context->p_ticklabels->zoffset1_ref;
      context->p_ticklabels->zoffset2 = context->p_ticklabels->zoffset2_ref;

      /* Get view-angle reference values */
      context->p_plot_param_3d->phi   = context->p_plot_param_3d->phi_ref;
      context->p_plot_param_3d->theta = context->p_plot_param_3d->theta_ref;

      /* Draw plot */
      Initialize3d(context);
      DrawGrid3d(context);
      DrawTickMarks3d(context);
      DrawLabels3d();
      PlotData3d();
      PlotLines();
      PlotSymbols(context);
      DrawLegend();
      DrawText();
      DrawImage();
      DrawDateTime();
      }

   return;
   }
