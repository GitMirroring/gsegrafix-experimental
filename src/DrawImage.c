/* This is an experimental fork of GNU GSEGrafix.  It is NOT the original work
   which can be found at http://www.gnu.org/software/gsegrafix */

/*******************************************************************************
*
* DrawImage.c
*
* Draws image from image file.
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

#include "DrawImage.h"
#include "Misc.h"
#include "GetWindowCoords.h"

#include "gsegraf.h"

#include <string.h> // for strcmp
#include <stdlib.h> // for free
#include <errno.h>

#define _(X) X

#include "gse-cairo.h"
#include "ReadParamFile.h"

void
DrawImage (struct gse_ctx *context)
{
  /* Get image data */
  FILE *fptr = fopen(context->p_param_file, "r");
  while ( fgets(context->line, context->maxline, fptr) != NULL )
    {
      /* Get image filename */
      if ( strncmp(context->line, "image_filename", 14) == 0 )
	{
	  double plot_coords[3];
	  char *image_file = NULL;
	  const char *string;
	  unsigned int size = strlen(&context->line[14]);
	  if ( (string = get_string(context, &context->line[14], NULL, NULL, &size, 0)) != NULL )
	    {
	      image_file = strdup (string);
	      fgets(context->line, context->maxline, fptr);
	    }

	  int image_anchor;
	  double xanchor, yanchor;
	  double ximage, yimage, zimage;
	  enum gse_coords_ref coords_ref = GSE_COORDS_INVALID;
	  /* Get image coordinates and anchor */
	  for (int i=1; i<=2; i++ )
	    {
	      if (coords_ref == GSE_COORDS_INVALID)
		{
		  FILE *fptr_image;
		  if (strncmp(context->line, "image_coords_abs", 16) == 0)
		    coords_ref = GSE_COORDS_ABS;
		  else if (strncmp(context->line, "image_coords_rel", 16) == 0)
		    coords_ref = GSE_COORDS_REL;
		  if (coords_ref == GSE_COORDS_ABS || coords_ref == GSE_COORDS_REL)
		    {
		      if (
			  !(
			   context->plot_param.axis_type != AXIS_3d &&
			   (coords_ref == GSE_COORDS_ABS) &&
			   sscanf(&context->line[16], "%lf %lf", &ximage, &yimage) == 2
			   )
			  &&
			  !(
			   context->plot_param.axis_type == AXIS_3d &&
			   (coords_ref == GSE_COORDS_ABS) &&
			   sscanf(&context->line[16], "%lf %lf %lf", &ximage, &yimage, &zimage) == 3
			   )
			  &&
			  !(
			   (coords_ref == GSE_COORDS_REL) &&
			   sscanf(&context->line[16], "%lf %lf", &ximage, &yimage) == 2)
			  )
			{
			  g_set_error (&context->err, context->domain, 0,
				       _("Invalid or incomplete image coordinates for image \"%s\""), image_file);
			  free(image_file);
			  longjmp (context->finish, 1);
			}
		    }
		}
		else if ( strncmp(context->line, "image_anchor", 12) == 0 )
                  {
		    unsigned int size = strlen(&context->line[12]);
		    if ( (string = get_string(context, &context->line[12], NULL, NULL, &size, 0)) != NULL )
		      image_anchor = anchor_from_string (string);
		    else
		      {
			g_set_error (&context->err, context->domain, 0, _("Invalid image anchor: %s"), string);
			free(image_file);
			longjmp (context->finish, 1);
		      }
                  }

		else
                  {
		    g_set_error (&context->err, context->domain, 0,
				 _("Image coordinates or image anchor not found for image file \"%s\""), image_file);
		    free(image_file);
		    longjmp (context->finish, 1);
                  }
	      fgets(context->line, context->maxline, fptr);
	    }

	  /* Draw image */
	  if ( image_file != NULL )
	    {
	      /* Get plot box minimum and maximum values */
	      double   x1_box = context->plot_box_data.xmin;
	      double   x2_box = context->plot_box_data.xmax;
	      double   y1_box = context->plot_box_data.ymin;
	      double   y2_box = context->plot_box_data.ymax;

	      if (coords_ref == GSE_COORDS_ABS)
		{
		  double window_coords[2];
		  if ( context->plot_param.axis_type == AXIS_3d )
		    {
		      plot_coords[0] = ximage;
		      plot_coords[1] = yimage;
		      plot_coords[2] = zimage;
		    }
		  else
		    {
		      plot_coords[0] = ximage;
		      plot_coords[1] = yimage;
		    }
		  GetWindowCoords(context, plot_coords, window_coords);
		  xanchor = window_coords[0];
		  yanchor = window_coords[1];
		}
	      else if (coords_ref == GSE_COORDS_REL)
		{
		  xanchor = (1.0 - ximage)*x1_box + ximage*x2_box;
		  yanchor = (1.0 - yimage)*y2_box + yimage*y1_box;
		}

	      /* Check image is within plot box for absolute coordinates */
	      if ( coords_ref == GSE_COORDS_ABS &&
		   (xanchor < 0 || yanchor < 0) )
		continue;

	      GError *err = NULL;
	      GdkPixbuf *image = gdk_pixbuf_new_from_file (image_file, &err);
	      if (!image)
		{
		  g_propagate_error (&context->err, err);
		  longjmp (context->finish, 1);
		}
	      gse_cairo_render_pixbuf (context->cr, image, xanchor, yanchor, image_anchor);
	    
	      g_object_unref(image);
            }

	  free(image_file);
	}

      else if ( strncmp(context->line, "#####", 5) == 0 )
	break;
    }

  fclose(fptr);
}
