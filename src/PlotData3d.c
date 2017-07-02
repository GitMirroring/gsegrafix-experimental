/*******************************************************************************
*
* PlotData3d.c
*
* Plots a two-dimensional projection of three-dimensional data.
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

#include "PlotData3d.h"
#include "PlotPoints3d.h"
#include "MeshPlot3d.h"
#include "ContourPlot3d.h"
#include "ColorPlot3d.h"

#include "gsegraf.h"

#include <string.h>

void PlotData3d (struct gse_ctx *context)
   {
   /* Declare variables */
   int iplot, nplots, ipoints, imesh, icontour, icolor, index_plot_types,
       npts, nx, ny, index, xindex_mesh, yindex_mesh, zindex_mesh,
       xindex_contour, yindex_contour, zindex_contour,
       xindex_color, yindex_color, zindex_color;


   /* Plot data */
   nplots = context->plot_param.nplots;
   index_plot_types = 0;
   ipoints = 0;
   imesh = 0;
   icontour = 0;
   icolor = 0;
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
   for ( iplot=1; iplot<=nplots; iplot++ )
      {
      if ( strncmp (context->plot_parameters[index_plot_types].plot_types,  "points", 10) == 0 )
         {
         /* Increment plot counter */
         ipoints++;

         /* Plot 3d line data */
         npts = context->plot_parameters[ipoints-1].ndata;
         PlotPoints3d(context, iplot, index, npts);

         /* Increment index */
         index = index + context->plot_parameters[ipoints-1].ndata;
         }

      else if ( strncmp (context->plot_parameters[index_plot_types].plot_types,  "mesh", 10) == 0 )
         {
         /* Increment plot counter */
         imesh++;

         /* Plot 3d mesh data */
         nx = context->nxmesh[imesh-1];
         ny = context->nymesh[imesh-1];
         MeshPlot3d(context, iplot, imesh, xindex_mesh, yindex_mesh, zindex_mesh, nx, ny);

         /* Increment indices */
         xindex_mesh = xindex_mesh + nx;
         yindex_mesh = yindex_mesh + ny;
         zindex_mesh = zindex_mesh + nx*ny;
         }

      else if ( strncmp (context->plot_parameters[index_plot_types].plot_types,  "contour", 10) == 0 )
         {
         /* Increment plot counter */
         icontour++;

         /* Plot 3d contour data */
         nx = context->nxcontour[icontour-1];
         ny = context->nycontour[icontour-1];
         ContourPlot3d(context, iplot, icontour, xindex_contour, yindex_contour, zindex_contour, nx, ny);

         /* Increment indices */
         xindex_contour = xindex_contour + nx;
         yindex_contour = yindex_contour + ny;
         zindex_contour = zindex_contour + nx*ny;
         }


      else if ( strncmp (context->plot_parameters[index_plot_types].plot_types,  "color", 10) == 0 )
         {
         /* Increment plot counter */
         icolor++;

         /* Plot 3d color data */
         nx = context->nxcolor[icolor-1];
         ny = context->nycolor[icolor-1];
         ColorPlot3d(context, iplot, xindex_color, yindex_color, zindex_color, nx, ny);

         /* Increment indices */
         xindex_color = xindex_color + nx;
         yindex_color = yindex_color + ny;
         zindex_color = zindex_color + nx*ny;
         }


      /* Increment indices */
      index_plot_types++;
      }

   return;
   }
