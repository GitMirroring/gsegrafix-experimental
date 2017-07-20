/* This is an experimental fork of GNU GSEGrafix.  It is NOT the original work
   which can be found at http://www.gnu.org/software/gsegrafix */

/*******************************************************************************
*
* DrawImage.c
*
* Draws image from image file.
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

#include "DrawImage.h"
#include "GetWindowCoords.h"

#include "gsegraf.h"

#include "gse-cairo.h"
#include "ReadParamFile.h"

void
DrawImage (struct gse_ctx *context)
{
  for (int i = 0; i < context->n_images; ++i)
    {
      const struct image_spec *is = context->images + i;
      /* Get plot box minimum and maximum values */
      double   x1_box = context->plot_box_data.xmin;
      double   x2_box = context->plot_box_data.xmax;
      double   y1_box = context->plot_box_data.ymin;
      double   y2_box = context->plot_box_data.ymax;
      double xanchor = -1;
      double yanchor = -1;
  
      switch (is->coords_ref)
	{
	case GSE_COORDS_ABS:
	  {
	    double plot_coords[3];
	    double window_coords[2];
	    plot_coords[0] = is->x;
	    plot_coords[1] = is->y;
	    plot_coords[2] = is->z;
	    GetWindowCoords(context, plot_coords, window_coords);
	    xanchor = window_coords[0];
	    yanchor = window_coords[1];
	  }
	  break;
	case GSE_COORDS_REL:
	  xanchor = (1.0 - is->x)*x1_box + is->x*x2_box;
	  yanchor = (1.0 - is->y)*y2_box + is->y*y1_box;
	  break;
	default:
	  g_assert_not_reached ();
	}

      /* Check image is within plot box for absolute coordinates */
      if ( is->coords_ref == GSE_COORDS_ABS &&
	   (xanchor < 0 || yanchor < 0) )
	return;

      GError *err = NULL;
      GdkPixbuf *image = gdk_pixbuf_new_from_file (is->filename, &err);
      if (!image)
	{
	  g_propagate_error (&context->err, err);
	  longjmp (context->finish, 1);
	}
      gse_cairo_render_pixbuf (context->cr, image, xanchor, yanchor, is->anchor);
	    
      g_object_unref(image);
    }
}
