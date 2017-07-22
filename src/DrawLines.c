/* This is an experimental fork of GNU GSEGrafix.  It is NOT the original work
   which can be found at http://www.gnu.org/software/gsegrafix */

/*******************************************************************************
*
* DrawLines.c
*
* Contains functions:
*    DrawLines2d
*    DrawLinesPolar
*    DrawLines3d
*
* Functions draw solid lines connecting data points.
*
* Copyright 2017 John Darrington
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

#include "DrawLines.h"
#include "Clip.h"
#include "DrawSymbols.h"
#include "Misc.h"

#include <math.h>
#include "gsegraf.h"

#include <string.h>

#include "data-iterator.h"

void
DrawLines2d (const struct gse_ctx *context, int npts,
	     struct sample_iterator *it,
	     const double *lower, const double *upper,
	     double xscale, double yscale,
	     guint32 color, unsigned int line_width, enum line_texture texture)
{
  /* Check for at least two points */
  if ( npts < 2 )
    return;

  const struct datum *data = it_get (it);

  /* Specify plot box minimum and maximum values */
  double x1_box = context->plot_box_data.xmin;
  double y2_box = context->plot_box_data.ymax;

  cairo_matrix_t tx;
  cairo_matrix_init_translate (&tx, x1_box, y2_box);
  cairo_matrix_scale (&tx, xscale, -yscale);
  cairo_matrix_translate (&tx, -lower[0], -lower[1]);

  /* Draw continuous lines */
  int i1 = -1; struct sample_iterator *it_1 = NULL;
  int i2 = -1; struct sample_iterator *it_2 = NULL;
  for (int i = 0; !it_last (it); ++i, it_next (it))
    {
      const struct datum *sample = it_get (it);
      g_assert (sample);

      /* Check if current point is in plotting area */
      if ( lower[0] <= sample->x && sample->x <= upper[0] &&
           lower[1] <= sample->y && sample->y <= upper[1] )
	{
	  //	  if (i < npts - 1)
	  if (!it_2 || it_last (it_2))
	    goto next;
	}

      /* Draw lines between points within plotting area */
      if (it_leads (it_2, it_1))
	{
	  double line_coords[4];

	  if (it_1)
	    {
	      const struct datum *sample0 = it_get (it_1);
	      line_coords[0] = sample0->x;
	      line_coords[1] = sample0->y;
	      it_next (it_1);
	      line_coords[2] = it_get (it_1)->x;
	      line_coords[3] = it_get (it_1)->y;
	      Clip2d (lower, upper, line_coords);
	      double x1 = line_coords[0];
	      double y1 = line_coords[1];
	      GseCairoPoints *leader = gse_cairo_points_new (2);
	      leader->coords[0] = x1_box + (x1 - lower[0])*xscale;
	      leader->coords[1] = y2_box - (y1 - lower[1])*yscale;
	      leader->coords[2] = x1_box + (it_get (it_1)->x - lower[0])*xscale;
	      leader->coords[3] = y2_box - (it_get (it_1)->y - lower[1])*yscale;
	      DrawLine (context, leader, color, line_width, texture);
	      gse_cairo_points_unref (leader);
	    }

	  struct sample_iterator *itz = it_create_from_data (data + i1 + 1, i2 - i1);
	  DrawLineWithTransformation (context, itz, &tx, color, line_width, texture);
	  it_destroy (itz);

	  //	  if (i2 < npts - 1)
	  if (! it_last (it_2))
            {
	      g_assert (it_2);
	      const struct datum sample0 = *it_get (it_2);
	      line_coords[0] = sample0.x;
	      line_coords[1] = sample0.y;
	      it_next (it_2);
	      line_coords[2] = it_get (it_2)->x;
	      line_coords[3] = it_get (it_2)->y;
	      Clip2d (lower, upper, line_coords);
	      double x2 = line_coords[2];
	      double y2 = line_coords[3];
	      GseCairoPoints *trailer = gse_cairo_points_new (2);
	      trailer->coords[0] = x1_box + (sample0.x - lower[0])*xscale;
	      trailer->coords[1] = y2_box - (sample0.y - lower[1])*yscale;
	      trailer->coords[2] = x1_box + (x2 - lower[0])*xscale;
	      trailer->coords[3] = y2_box - (y2 - lower[1])*yscale;
	      DrawLine (context, trailer, color, line_width, texture);
	      gse_cairo_points_unref (trailer);
	    }
	}

      /* Draw lines between points outside plotting area if lines intersect plotting area */
      else if (it_2)
	{
	  double line_coords[4];
	  line_coords[0] = it_get (it_2)->x;
	  line_coords[1] = it_get (it_2)->y;
	  it_next (it_2);
	  line_coords[2] = it_get (it_2)->x;
	  line_coords[3] = it_get (it_2)->y;
	  if ( Clip2d (lower, upper, line_coords))
            {
	      GseCairoPoints *points = gse_cairo_points_new(2);
	      points->coords[0] = x1_box + (line_coords[0] - lower[0])*xscale;
	      points->coords[1] = y2_box - (line_coords[1] - lower[1])*yscale;
	      points->coords[2] = x1_box + (line_coords[2] - lower[0])*xscale;
	      points->coords[3] = y2_box - (line_coords[3] - lower[1])*yscale;

      	      DrawLine (context, points, color, line_width, texture);
	      gse_cairo_points_unref(points);
            }
	}

      it_destroy (it_1);
      i1 = i; it_1 = it_clone (it);
    next:
      it_destroy (it_2);
      i2 = i; it_2 = it_clone (it);
    }
  it_destroy (it_1);
  it_destroy (it_2);
}


void
DrawLinesPolar (struct gse_ctx *context, int npts,
		     const struct datum *data,
		     double xorigin, double yorigin,
		     double rmin, double rmax, double rscale,
		     guint32 color, unsigned int line_width, enum line_texture texture)
   {
   /* Declare variables */
   int i, i1, i2, j, ipoints;
   double line_coords[4], theta, r, theta1, r1, theta2, r2;

   /* Check for at least two points */
   if ( npts < 2 )
      return;

   /* Draw continuous lines */
   i1 = 0;
   i2 = 0;
   for ( i=1; i<=npts; i++ )
      {
      /* Check if current point is in plotting area */
      if ( data[i-1].y <= rmax )
         {
         if ( (i2 = i) < npts )
            continue;
         }

      /* Draw lines between points within plotting area */
      if ( i2 > i1 )
         {
         if ( i1 > 0 )
            i1--;
         line_coords[0] = data[i1].x;
         line_coords[1] = data[i1].y;
         line_coords[2] = data[i1+1].x;
         line_coords[3] = data[i1+1].y;
         ClipPolar(rmin, rmax, &line_coords[0]);
         theta1 = line_coords[0];
         r1     = line_coords[1];

         if ( i2 < npts )
            {
            line_coords[0] = data[i2-1].x;
            line_coords[1] = data[i2-1].y;
            line_coords[2] = data[i2].x;
            line_coords[3] = data[i2].y;
            ClipPolar(rmin, rmax, &line_coords[0]);
            theta2 = line_coords[2];
            r2     = line_coords[3];
            }

	 int n_points = i2 - i1;
         if ( i2 != npts )
	   n_points++;
	 GseCairoPoints *points = gse_cairo_points_new (n_points);

         ipoints = 0;
         points->coords[0] = xorigin + (r1 - rmin)*cos(theta1)*rscale;
         points->coords[1] = yorigin - (r1 - rmin)*sin(theta1)*rscale;
         for ( j=i1+1; j<=i2-1; j++ )
            {
            ipoints++;
            theta = data[j].x;
            if ( (r = data[j].y) < rmin )
               r = rmin;
            points->coords[2*ipoints]   = xorigin + (r - rmin)*cos(theta)*rscale;
            points->coords[2*ipoints+1] = yorigin - (r - rmin)*sin(theta)*rscale;
            }
         if ( i2 < npts )
            {
            ipoints++;
            points->coords[2*ipoints]   = xorigin + (r2 - rmin)*cos(theta2)*rscale;
            points->coords[2*ipoints+1] = yorigin - (r2 - rmin)*sin(theta2)*rscale;
            }

	 DrawLine (context, points, color, line_width, texture);
         gse_cairo_points_unref(points);
         }

      /* Draw lines between points outside plotting area if lines intersect plotting area */
      else if ( i2 == i1 && 0 < i1 && i1 < npts )
         {
         line_coords[0] = data[i1-1].x;
         line_coords[1] = data[i1-1].y;
         line_coords[2] = data[i1].x;
         line_coords[3] = data[i1].y;
         if ( ClipPolar(rmin, rmax, &line_coords[0]) == 1 )
            {
	      GseCairoPoints *points = gse_cairo_points_new (2);
            theta1 = line_coords[0];
            r1     = line_coords[1];
            theta2 = line_coords[2];
            r2     = line_coords[3];
            points->coords[0] = xorigin + (r1 - rmin)*cos(theta1)*rscale;
            points->coords[1] = yorigin - (r1 - rmin)*sin(theta1)*rscale;
            points->coords[2] = xorigin + (r2 - rmin)*cos(theta2)*rscale;
            points->coords[3] = yorigin - (r2 - rmin)*sin(theta2)*rscale;

	    DrawLine (context, points, color, line_width, texture);
            gse_cairo_points_unref(points);
            }
         }

      i1 = i;
      i2 = i;
      }
   }


void
DrawLines3d (struct gse_ctx *context, int npts,
	     const struct datum *data,
	     double *origin, double *Ryz,
	     const double *lower, const double *upper,
	     double xscale, double yscale, double zscale, guint32 color,
	     unsigned int line_width, enum line_texture texture)
{
   /* Declare variables */
   int i, i1, i2, j, ipoints;
   double line_coords[6], x1, y1, z1, x2, y2, z2, r[3];
   
   /* Check for at least two points */
   if ( npts < 2 )
      return;


   /* Draw continuous lines */
   i1 = 0;
   i2 = 0;
   for ( i=1; i<=npts; i++ )
      {
      /* Check if current point is in plotting area */
      if ( lower[0] <= data[i-1].x && data[i-1].x <= upper[0] &&
           lower[1] <= data[i-1].y && data[i-1].y <= upper[1] &&
           lower[2] <= data[i-1].z && data[i-1].z <= upper[2] )
         {
         if ( (i2 = i) < npts )
	   continue;
         }

      /* Draw lines between points within plotting area */
      if ( i2 > i1 )
         {
         if ( i1 > 0 )
            i1--;
         line_coords[0] = data[i1].x;
         line_coords[1] = data[i1].y;
         line_coords[2] = data[i1].z;
         line_coords[3] = data[i1+1].x;
         line_coords[4] = data[i1+1].y;
         line_coords[5] = data[i1+1].z;
         Clip3d(lower, upper, line_coords);
         x1 = line_coords[0];
         y1 = line_coords[1];
         z1 = line_coords[2];

         if ( i2 < npts )
            {
            line_coords[0] = data[i2-1].x;
            line_coords[1] = data[i2-1].y;
            line_coords[2] = data[i2-1].z;
            line_coords[3] = data[i2].x;
            line_coords[4] = data[i2].y;
            line_coords[5] = data[i2].z;
	    Clip3d(lower, upper, line_coords);
            x2 = line_coords[3];
            y2 = line_coords[4];
            z2 = line_coords[5];
            }

	 int n_points = i2 - i1;
         if ( i2 != npts )
	   n_points++;
	 GseCairoPoints *points = gse_cairo_points_new (n_points);

         r[0] = (x1 - lower[0])*xscale;
         r[1] = (y1 - lower[1])*yscale;
         r[2] = (z1 - lower[2])*zscale;
         multiply_mv (Ryz, r);
         ipoints = 0;
         points->coords[0] = origin[1] + r[1];
         points->coords[1] = origin[2] - r[2];
         for ( j=i1+1; j<=i2-1; j++ )
            {
            r[0] = (data[j].x - lower[0])*xscale;
            r[1] = (data[j].y - lower[1])*yscale;
            r[2] = (data[j].z - lower[2])*zscale;
            multiply_mv (Ryz, r);
            ipoints++;
            points->coords[2*ipoints]   = origin[1] + r[1];
            points->coords[2*ipoints+1] = origin[2] - r[2];
            }
         if ( i2 < npts )
            {
            r[0] = (x2 - lower[0])*xscale;
            r[1] = (y2 - lower[1])*yscale;
            r[2] = (z2 - lower[2])*zscale;
            multiply_mv (Ryz, r);
            ipoints++;
            points->coords[2*ipoints]   = origin[1] + r[1];
            points->coords[2*ipoints+1] = origin[2] - r[2];
            }

	 DrawLine (context, points, color, line_width, texture);
         gse_cairo_points_unref(points);
         }

      /* Draw lines between points outside plotting area if lines intersect plotting area */
      else if ( i2 == i1 && 0 < i1 && i1 < npts )
         {
         line_coords[0] = data[i1-1].x;
         line_coords[1] = data[i1-1].y;
         line_coords[2] = data[i1-1].z;
         line_coords[3] = data[i1].x;
         line_coords[4] = data[i1].y;
         line_coords[5] = data[i1].z;
         if (Clip3d (lower, upper, line_coords) == 1)
            {
            GseCairoPoints *points = gse_cairo_points_new(2);
            r[0] = (line_coords[0] - lower[0])*xscale;
            r[1] = (line_coords[1] - lower[1])*yscale;
            r[2] = (line_coords[2] - lower[2])*zscale;
            multiply_mv (Ryz, r);
            points->coords[0] = origin[1] + r[1];
            points->coords[1] = origin[2] - r[2];

            r[0] = (line_coords[3] - lower[0])*xscale;
            r[1] = (line_coords[4] - lower[1])*yscale;
            r[2] = (line_coords[5] - lower[2])*zscale;
            multiply_mv (Ryz, r);
            points->coords[2] = origin[1] + r[1];
            points->coords[3] = origin[2] - r[2];

	    DrawLine (context, points, color, line_width, texture);
            gse_cairo_points_unref(points);
            }
         }

      i1 = i;
      i2 = i;
      }
   }
