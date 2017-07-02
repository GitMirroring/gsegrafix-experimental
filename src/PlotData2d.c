/*******************************************************************************
*
* PlotData2d.c
*
* Plots data points.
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

#include "PlotData2d.h"
#include "Misc.h"
#include "DrawSymbols.h"
#include "Histogram.h"
#include "ContourPlot2d.h"
#include "ColorPlot2d.h"
#include "DrawLines2d.h"

#include <math.h>
#include "gsegraf.h"

#include <string.h>

static void     DrawLineSegments (struct gse_ctx *, int iplot, int index, int npts,
                            double xmin, double xmax, double ymin, double ymax,
                            double xscale, double yscale, int linechar );


void PlotData2d (struct gse_ctx *context)
   {
   /* Declare variables */
   int i, ifunc, nx, ny, iplot, nplots, npts,
       index_plot_types, index_stemflags, index,
       ipoints, ihist, icontour, icolor,
       nxcontourplot, nycontourplot, xindex_contour, yindex_contour, zindex_contour,
       nxcolorplot, nycolorplot, xindex_color, yindex_color, zindex_color;
   double x1_box, x2_box, y1_box, y2_box, xmin, xmax, ymin, ymax,
          xscale, yscale, x, y;
   char *pchar;
   extern char symbol_string1[];   /* symbol-specification characters "cCtTsSiIpPhH" */
   extern char symbol_string2[];   /* symbol-specification characters "+xra" */

   /* Get plot box minimum and maximum values */
   x1_box = context->plot_box_data.xmin;
   x2_box = context->plot_box_data.xmax;
   y1_box = context->plot_box_data.ymin;
   y2_box = context->plot_box_data.ymax;


   /* Get minimum and maximum axis values */
   if ( strcmp(context->plot_param.axis_type, "linear") == 0 )
      {
      nx = context->ticklabels.nxvalues;
      xmin = context->ticklabels.xvalues[0];
      xmax = context->ticklabels.xvalues[nx-1];
      ny = context->ticklabels.nyvalues;
      ymin = context->ticklabels.yvalues[0];
      ymax = context->ticklabels.yvalues[ny-1];
      xmin = xmin - context->ticklabels.xoffset1;
      xmax = xmax + context->ticklabels.xoffset2;
      ymin = ymin - context->ticklabels.yoffset1;
      ymax = ymax + context->ticklabels.yoffset2;
      }

   else if ( strcmp(context->plot_param.axis_type, "semilogx") == 0 )
      {
      nx = context->ticklabels.nxvalues;
      xmin = floor(context->ticklabels.xvalues[0]);
      xmax = ceil(context->ticklabels.xvalues[nx-1]);
      nx = roundint(xmax - xmin + 1.0);
      ny = context->ticklabels.nyvalues;
      ymin = context->ticklabels.yvalues[0];
      ymax = context->ticklabels.yvalues[ny-1];
      ymin = ymin - context->ticklabels.yoffset1;
      ymax = ymax + context->ticklabels.yoffset2;
      }

   else if ( strcmp(context->plot_param.axis_type, "semilogy") == 0 )
      {
      nx = context->ticklabels.nxvalues;
      xmin = context->ticklabels.xvalues[0];
      xmax = context->ticklabels.xvalues[nx-1];
      ny = context->ticklabels.nyvalues;
      ymin = floor(context->ticklabels.yvalues[0]);
      ymax = ceil(context->ticklabels.yvalues[ny-1]);
      ny = roundint(ymax - ymin + 1.0);
      xmin = xmin - context->ticklabels.xoffset1;
      xmax = xmax + context->ticklabels.xoffset2;
      }

   else if ( strcmp(context->plot_param.axis_type, "loglog") == 0 )
      {
      nx = context->ticklabels.nxvalues;
      xmin = floor(context->ticklabels.xvalues[0]);
      xmax = ceil(context->ticklabels.xvalues[nx-1]);
      nx = roundint(xmax - xmin + 1.0);
      ny = context->ticklabels.nyvalues;
      ymin = floor(context->ticklabels.yvalues[0]);
      ymax = ceil(context->ticklabels.yvalues[ny-1]);
      ny = roundint(ymax - ymin + 1.0);
      }


   /* Calculate axis scale factors */
   xscale = (x2_box - x1_box)/(xmax - xmin);
   yscale = (y2_box - y1_box)/(ymax - ymin);


   /* Plot data */
   nplots = context->plot_param.nplots;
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
      if ( strncmp (context->plot_parameters[index_plot_types].plot_types,  "points", 10) == 0 )
         {
         ipoints++;
         npts = context->plot_parameters[ipoints+ihist-1].ndata;

         /* Draw stem lines */
         index_stemflags = (iplot - 1);
         if ( strncmp (context->plot_parameters[index_stemflags].stemflags,  "on", 9) == 0 ||
              strncmp (context->plot_parameters[index_stemflags].stemflags, "num", 9) == 0 )
            {
	      GnomeCanvasPoints *points;
            points = gnome_canvas_points_new(2);

            /* Calculate y coordinate of stem point 1 */
            if ( strncmp (context->plot_parameters[index_stemflags].stemflags, "on", 9) == 0 )
               y = y2_box;
            else if ( strncmp (context->plot_parameters[index_stemflags].stemflags, "num", 9) == 0 )
               {
               if ( ymin <= context->plot_parameters[iplot-1].stemvalues && context->plot_parameters[iplot-1].stemvalues <= ymax )
                  y = y2_box - (context->plot_parameters[iplot-1].stemvalues - ymin)*yscale;
               else if ( context->plot_parameters[iplot-1].stemvalues < ymin )
                  y = y2_box;
               else if ( context->plot_parameters[iplot-1].stemvalues > ymax )
                  y = y1_box;
               }
            points->coords[1] = y;

            for ( i=1; i<=npts; i++ )
               if ( xmin <= context->xdata[index+i-1] && context->xdata[index+i-1] <= xmax &&
                    ymin <= context->ydata[index+i-1] && context->ydata[index+i-1] <= ymax )
                  {
                  /* Calculate x coordinate of stem point 1 */
                  x = x1_box + (context->xdata[index+i-1] - xmin)*xscale;
                  points->coords[0] = x;

                  /* Calculate x and y coordinates of stem point 2 */
                  x = x1_box + (context->xdata[index+i-1] - xmin)*xscale;
                  y = y2_box - (context->ydata[index+i-1] - ymin)*yscale;
                  points->coords[2] = x;
                  points->coords[3] = y;

                  DrawLine(context, points, 2, context->plot_parameters[iplot-1].outline_colors_rgba, 1);
                  }

            gnome_canvas_points_unref(points);
            }


         /* Draw lines */
         if ( context->plot_parameters[iplot-1].stylechar1 == 'l' )
	   DrawLineSegments(context, iplot, index, npts, xmin, xmax, ymin, ymax,
                             xscale, yscale, 'l');


         /* Draw dashed lines */
         else if ( context->plot_parameters[iplot-1].stylechar1 == 'd' )
	   DrawLineSegments(context, iplot, index, npts, xmin, xmax, ymin, ymax,
                             xscale, yscale, 'd');


         /* Draw dotted lines */
         else if ( context->plot_parameters[iplot-1].stylechar1 == '.' )
	   DrawLineSegments(context, iplot, index, npts, xmin, xmax, ymin, ymax,
                             xscale, yscale, '.');


         /* Draw symbols in symbol_string1 ("cCtTsSiIpPhH") */
         else if ( (pchar = strchr(symbol_string1, context->plot_parameters[iplot-1].stylechar1)) != NULL )
            {
            ifunc = pchar - symbol_string1;
            for ( i=1; i<=npts; i++ )
               if ( xmin <= context->xdata[index+i-1] && context->xdata[index+i-1] <= xmax &&
                    ymin <= context->ydata[index+i-1] && context->ydata[index+i-1] <= ymax )
                  {
                  x = x1_box + (context->xdata[index+i-1] - xmin)*xscale;
                  y = y2_box - (context->ydata[index+i-1] - ymin)*yscale;
                  context->symbol_func1[ifunc](context, x, y, context->plot_parameters[iplot-1].fill_colors_rgba, context->plot_parameters[iplot-1].outline_colors_rgba,
                                      context->plot_parameters[iplot-1].stylesizes);
                  }
            }


         /* Draw symbols in symbol_string2 ("+xra") */
         else if ( (pchar = strchr(symbol_string2, context->plot_parameters[iplot-1].stylechar1)) != NULL )
            {
            ifunc = pchar - symbol_string2;
            for ( i=1; i<=npts; i++ )
               if ( xmin <= context->xdata[index+i-1] && context->xdata[index+i-1] <= xmax &&
                    ymin <= context->ydata[index+i-1] && context->ydata[index+i-1] <= ymax )
                  {
                  x = x1_box + (context->xdata[index+i-1] - xmin)*xscale;
                  y = y2_box - (context->ydata[index+i-1] - ymin)*yscale;
                  context->symbol_func2[ifunc](context, x, y, context->plot_parameters[iplot-1].fill_colors_rgba, context->plot_parameters[iplot-1].stylesizes);
                  }
            }

         index = index + context->plot_parameters[ipoints+ihist-1].ndata;
         }


      else if ( strncmp (context->plot_parameters[index_plot_types].plot_types,  "histogram", 10) == 0 )
         {
         ihist++;
         Histogram(context, iplot, ihist);
         index = index + context->plot_parameters[ipoints+ihist-1].ndata;
         }


      else if ( strncmp (context->plot_parameters[index_plot_types].plot_types,  "contour", 10) == 0 )
         {
         icontour++;
         nxcontourplot = context->nxcontour[icontour-1];
         nycontourplot = context->nycontour[icontour-1];
         ContourPlot2d(context, iplot, icontour, xindex_contour, yindex_contour, zindex_contour, nxcontourplot, nycontourplot);
         xindex_contour = xindex_contour + nxcontourplot;
         yindex_contour = yindex_contour + nycontourplot;
         zindex_contour = zindex_contour + nxcontourplot*nycontourplot;
         }


      else if ( strncmp (context->plot_parameters[index_plot_types].plot_types,  "color", 10)  == 0 )
         {
         icolor++;
         nxcolorplot = context->nxcolor[icolor-1];
         nycolorplot = context->nycolor[icolor-1];
         ColorPlot2d(context, iplot, icolor, xindex_color, yindex_color, zindex_color, nxcolorplot, nycolorplot);
         xindex_color = xindex_color + nxcolorplot;
         yindex_color = yindex_color + nycolorplot;
         zindex_color = zindex_color + nxcolorplot*nycolorplot;
         }


      /* Increment indices */
      index_plot_types++;
      }

   return;
   }


static void DrawLineSegments (struct gse_ctx *context, int iplot, int index, int npts,
                        double xmin, double xmax, double ymin, double ymax,
                        double xscale, double yscale, int linechar )
   {
   /* Declare variables */
   int idraw, iseg, nseg, npts_seg, iseg1;
   char linetype[7];


   /* Create linetype string */
   memset(linetype, 0, sizeof(linetype));
   if ( linechar == 'l' )
      strcpy(linetype, "solid");
   else if ( linechar == 'd' )
      strcpy(linetype, "dashed");
   else if ( linechar == '.' )
      strcpy(linetype, "dotted");


   /* Draw all line segments except last */
   idraw = 0;
   nseg = context->nlinebreaks;
   iseg1 = index;
   for (iseg=1; iseg<=nseg; iseg++ )
      {
      if ( index < context->nlinebreak[iseg-1] && context->nlinebreak[iseg-1] < index + npts )
         {
         idraw++;
         npts_seg = context->nlinebreak[iseg-1] - iseg1;
         DrawLines2d(context, npts_seg, &context->xdata[iseg1], &context->ydata[iseg1], xmin, xmax, ymin, ymax,
                     xscale, yscale, context->plot_parameters[iplot-1].fill_colors_rgba, context->plot_parameters[iplot-1].stylesizes,
                     linetype);
         iseg1 = context->nlinebreak[iseg-1];
         }
      }


   /* Draw last line segment */
   if ( idraw > 0 )
      {
      npts_seg = index + npts - iseg1;
      DrawLines2d(context, npts_seg, &context->xdata[iseg1], &context->ydata[iseg1], xmin, xmax, ymin, ymax,
                  xscale, yscale, context->plot_parameters[iplot-1].fill_colors_rgba, context->plot_parameters[iplot-1].stylesizes,
                  linetype);
      }

   /* Draw continuous line */
   else
     DrawLines2d(context, npts, &context->xdata[index], &context->ydata[index], xmin, xmax, ymin, ymax,
                  xscale, yscale, context->plot_parameters[iplot-1].fill_colors_rgba, context->plot_parameters[iplot-1].stylesizes,
                  linetype);

   return;
   }
