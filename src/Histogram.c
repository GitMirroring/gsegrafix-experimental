/*******************************************************************************
*
* Histogram.c
*
* Calculates histogram of input data.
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

#include "Histogram.h"
#include "Misc.h"
#include "DrawSymbols.h"

#include <math.h>
#include "gsegraf.h"

#include <string.h>
#include <stdlib.h>

void Histogram (struct gse_ctx *context, int iplot, int ihist )
   {
   /* Declare variables */
   int i, j, index, npts, nx, ny, n1, n2, nbins, index_bin_refs;
   double data_min, data_max,
          sum, sumsq, mean, q[5],
          binwidth, bin1, bin2,
          x1_box, y1_box, x2_box, y2_box,
          xmin, xmax, ymin, ymax, xscale, yscale,
          *yhist, x1_bar, y1_bar, x2_bar, y2_bar,
          x1, y1, x2, y2, xline;
   GnomeCanvasPoints *points;


   /* Calculate data index */
   index = 0;
   if ( iplot > 1 )
      for ( i=1; i<iplot; i++ )
         index = index + context->plot_parameters[i-1].ndata;


   /* Calculate data mean and standard deviation */
   sum = 0.0;
   npts = context->plot_parameters[iplot-1].ndata;
   for ( i=1; i<=npts; i++ )
      sum = sum + context->data[index+i-1].x;
   mean = sum/npts;

   sumsq = 0.0;
   for ( i=1; i<=npts; i++ )
      sumsq = sumsq + (context->data[index+i-1].x - mean)*(context->data[index+i-1].x - mean);

   /* Calculate data quartile values */
   data_min = context->data[index].x;
   data_max = context->data[index+npts-1].x;
   q[0] = data_min;
   q[4] = data_max;
   for ( i=1; i<=3; i++ )
      {
      j = roundint(i*0.25*npts);
      q[i] = context->data[index+j-1].x;
      }


   /* Estimate optimal histogram bin width */
   if ( context->plot_parameters[ihist-1].bin_widths <= 0.0 )
      {
      /* binwidth = 3.49*std/pow((double) npts, 1.0/3.0); */   /* Scott */
      binwidth = 2.0*(q[3] - q[1])/pow((double) npts, 1.0/3.0);   /* Freedman, Diaconis */
      context->plot_parameters[ihist-1].bin_widths = binwidth;
      }
   else
      binwidth = context->plot_parameters[ihist-1].bin_widths;


   /* Calculate number of bins, context->binmin, and context->binmax */
   index_bin_refs = (ihist - 1)*9;
   if ( strncmp (context->plot_parameters[index_bin_refs].bin_refs, "mean", 9) == 0 )
      {
      n1 = ceil(((mean - binwidth/2.0) - data_min)/binwidth);
      n2 = ceil((data_max - (mean + binwidth/2.0))/binwidth);
      nbins = n1 + n2 + 1;
      context->plot_parameters[index_bin_refs].binmin = (mean - binwidth/2.0) - n1*binwidth;
      context->plot_parameters[index_bin_refs].binmax = (mean + binwidth/2.0) + n2*binwidth;
      }
   else if ( strncmp (context->plot_parameters[index_bin_refs].bin_refs, "zero", 9) == 0 )
      {
      if ( data_max > 0 )
         {
         nbins = ceil(data_max/binwidth);
         context->plot_parameters[index_bin_refs].binmin = 0.0;
         context->plot_parameters[index_bin_refs].binmax = nbins*binwidth;
         }
      else
         return;
      }
   else if ( strncmp (context->plot_parameters[index_bin_refs].bin_refs, "integers", 9) == 0 )
      {
      binwidth = 1.0;
      nbins = roundint(data_max) - roundint(data_min) + 1.0;
      context->plot_parameters[index_bin_refs].binmin = (double) roundint(data_min) - 0.5;
      context->plot_parameters[index_bin_refs].binmax = (double) roundint(data_max) + 0.5;
      }


   /* Calculate number of samples in each bin */
   yhist = xmalloc(nbins*sizeof(double));
   for ( i=1; i<=nbins; i++ )
      yhist[i-1] = 0.0;
   j = 1;
   for ( i=1; i<=nbins; i++ )
      {
      bin1 = context->plot_parameters[index_bin_refs].binmin + (i - 1.0)/(nbins - 1.0)*(context->plot_parameters[index_bin_refs].binmax - context->plot_parameters[index_bin_refs].binmin - binwidth);
      bin2 = bin1 + binwidth;
      while ( (j <= npts) && (bin1 <= context->data[index+j-1].x) && (context->data[index+j-1].x < bin2) )
         {
         yhist[i-1] = yhist[i-1] + 1.0;
         j++;
         }
      }
   if ( context->data[index+npts-1].x == bin2 )
      yhist[nbins-1] = yhist[nbins-1] + 1.0;

   context->plot_parameters[index_bin_refs].histmin = 0.0;

   if ( strncmp(context->plot_parameters[ihist-1].bin_values, "number", 9) == 0 )
      context->plot_parameters[index_bin_refs].histmax = max(nbins, yhist);
   else if ( strncmp(context->plot_parameters[ihist-1].bin_values, "fraction", 9) == 0 )
     context->plot_parameters[index_bin_refs].histmax = max(nbins, yhist)/npts;
   else if ( strncmp(context->plot_parameters[ihist-1].bin_values, "percent", 9) == 0 )
      context->plot_parameters[index_bin_refs].histmax = 100.0*max(nbins, yhist)/npts;

   if ( context->flag_hist == 1 )
      {
      free(yhist);
      return;
      }


   /* Specify axis minimum and maximum values */
   nx = context->ticklabels.nxvalues;
   ny = context->ticklabels.nyvalues;
   xmin = context->ticklabels.xvalues[0];
   xmax = context->ticklabels.xvalues[nx-1];
   ymin = context->ticklabels.yvalues[0];
   ymax = context->ticklabels.yvalues[ny-1];
   xmin = xmin - context->ticklabels.xoffset1;
   xmax = xmax + context->ticklabels.xoffset2;
   ymin = ymin - context->ticklabels.yoffset1;
   ymax = ymax + context->ticklabels.yoffset2;


   /* Get plot box minimum and maximum values */
   x1_box = context->plot_box_data.xmin;
   x2_box = context->plot_box_data.xmax;
   y1_box = context->plot_box_data.ymin;
   y2_box = context->plot_box_data.ymax;


   /* Calculate axis scale factors */
   xscale = (x2_box - x1_box)/(xmax - xmin);
   yscale = (y2_box - y1_box)/(ymax - ymin);


   /* Plot histogram */
   points = gnome_canvas_points_new(2);
   for ( i=1; i<=nbins; i++ )
      {
      y1_bar = 0.0;
      if ( strncmp(context->plot_parameters[ihist-1].bin_values, "number", 9) == 0 )
         y2_bar = yhist[i-1];
      else if ( strncmp(context->plot_parameters[ihist-1].bin_values, "fraction", 9) == 0 )
         y2_bar = yhist[i-1]/npts;
      else if ( strncmp(context->plot_parameters[ihist-1].bin_values, "percent", 9) == 0 )
         y2_bar = 100.0*yhist[i-1]/npts;

      if ( y1_bar >= ymax || y2_bar <= ymin )
         continue;
      if ( y1_bar < ymin )
          y1_bar = ymin;
      if ( y2_bar > ymax )
          y2_bar = ymax;

      y1 = y2_box - (y1_bar - ymin)*yscale;
      y2 = y2_box - (y2_bar - ymin)*yscale;

      if ( context->plot_parameters[iplot-1].stylechar1 == 'b' || context->plot_parameters[iplot-1].stylechar1 == 'B' )
         {
         /* Draw bars */
         x1_bar = context->plot_parameters[index_bin_refs].binmin + (i - 1.0)/(nbins - 1.0)*(context->plot_parameters[index_bin_refs].binmax - binwidth - context->plot_parameters[index_bin_refs].binmin);
         x2_bar = x1_bar + binwidth;

         if ( x1_bar >= xmax || x2_bar <= xmin )
            continue;
         if ( x1_bar < xmin )
             x1_bar = xmin;
         if ( x2_bar > xmax )
             x2_bar = xmax;

         x1 = x1_box + (x1_bar - xmin)*xscale;
         x2 = x1_box + (x2_bar - xmin)*xscale;

         DrawBar(context, x1+1.0, y1, x2-1.0, y2, context->plot_parameters[iplot-1].fill_colors_rgba, context->plot_parameters[iplot-1].outline_colors_rgba);
         DrawBar(context, x1, y1+1.0, x2, y2-1.0, 0xFFFFFF00, context->canvas_bg_color);
         }
      else if ( context->plot_parameters[iplot-1].stylechar1 == 'l' )
         {
         /* Draw lines */
         xline = context->plot_parameters[index_bin_refs].binmin + (i - 1.0)/(nbins - 1.0)*(context->plot_parameters[index_bin_refs].binmax - binwidth - context->plot_parameters[index_bin_refs].binmin) + binwidth/2.0;
         if ( xmin < xline && xline < xmax )
            {
            points->coords[0] = x1_box + (xline - xmin)*xscale;
            points->coords[1] = y1;
            points->coords[2] = points->coords[0];
            points->coords[3] = y2;
            DrawLine(context, points, 2,
		     context->plot_parameters[iplot-1].fill_colors_rgba, context->plot_parameters[iplot-1].stylesizes);
            }
         }
      }

   gnome_canvas_points_unref(points);
   free(yhist);

   return;
   }

