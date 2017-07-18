/* This is an experimental fork of GNU GSEGrafix.  It is NOT the original work
   which can be found at http://www.gnu.org/software/gsegrafix */

/*******************************************************************************
*
* PlotRectangles.c
*
* Plots rectangles.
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

#include "PlotRectangles.h"

#include "DrawLines.h"

#include "data-iterator.h"

#include <math.h>
#include "gsegraf.h"

#include <string.h>


void PlotRectangles (struct gse_ctx *context)
   {
   /* Declare variables */
   int nx, ny;
   unsigned int index, line_width;
   guint32 line_color;
   double x1_box, x2_box, y1_box, y2_box;
   double lower[3], upper[3];
     double xscale, yscale,
          x0, y0, width, height, angle, a, b,
     R[4];


   struct datum data[5];
   char *pchar, line_char, color_char;

   const char *error_str[] =
      { "Invalid or missing rectangle coordinates.",
        "Invalid rectangle color character.",
        "Invalid or missing rectangle line or color specification.",
        "Invalid rectangle line character." };
   FILE *fptr;


   {
   /* Return if no rectangles to plot */
   fptr = fopen(context->p_param_file, "r");
   int i = 0;
   while ( fgets(context->line, context->maxline, fptr) != NULL )
      if ( strncmp(context->line, "rect_coords", 11) == 0 )
         i++;
   fclose(fptr);
   if ( i == 0 )
      return;
   }

   /* Get plot box minimum and maximum values */
   if ( context->plot_param.axis_type == AXIS_linear )
      {
	x1_box = context->plot_box_data.xmin;
	x2_box = context->plot_box_data.xmax;
	y1_box = context->plot_box_data.ymin;
	y2_box = context->plot_box_data.ymax;
      }


   /* Get minimum and maximum axis values */
   if ( context->plot_param.axis_type == AXIS_linear )
      {
      nx = context->xtick_labels.nvalues;
      lower[0] = context->xtick_labels.values[0];
      upper[0] = context->xtick_labels.values[nx-1];
      ny = context->ytick_labels.nvalues;
      lower[1] = context->ytick_labels.values[0];
      upper[1] = context->ytick_labels.values[ny-1];
      lower[0] = lower[0] - context->xtick_labels.offset1;
      upper[0] = upper[0] + context->xtick_labels.offset2;
      lower[1] = lower[1] - context->ytick_labels.offset1;
      upper[1] = upper[1] + context->ytick_labels.offset2;
      }


   /* Calculate axis scale factors */
   if ( context->plot_param.axis_type == AXIS_linear )
      {
      xscale = (x2_box - x1_box)/(upper[0] - lower[0]);
      yscale = (y2_box - y1_box)/(upper[1] - lower[1]);
      }


   /* Draw rectangles */
   fptr = fopen(context->p_param_file, "r");
   while ( fgets(context->line, context->maxline, fptr) != NULL )
      {
      /* Get rectangle shape parameters */
      if ( strncmp(context->line, "rect_coords", 11) == 0 )
         {
         if ( sscanf(&context->line[11], "%lf %lf %lf %lf %lf",
                     &x0, &y0, &width, &height, &angle) != 5 )
            {
            g_set_error_literal (&context->err, context->domain, 0, error_str[0]);
            longjmp (context->finish, 1);
            }

         line_width = 1;
         if ( fgets(context->line, context->maxline, fptr) != NULL )
            if ( strncmp(context->line, "rect_style", 10) == 0 )
               {
               if ( sscanf(&context->line[10], " %c 0x%x", &line_char, (unsigned int *) &line_color) == 2 ||
                    sscanf(&context->line[10], " %c 0X%x", &line_char, (unsigned int *) &line_color) == 2 )
                  sscanf(&context->line[10], " %*c %*s %u", &line_width);

               else if ( sscanf(&context->line[10], " %c %c", &line_char, &color_char) == 2 )
                  {
                  if ( (pchar = strchr(color_string, color_char)) == NULL )
                     {
                     g_set_error_literal (&context->err, context->domain, 0, error_str[1]);
                     longjmp (context->finish, 1);
                     }

                  else
                     {
                     index = pchar - &color_string[0];   /* get index to color character */
                     line_color = context->color_rgba[index];
                     sscanf(&context->line[13], " %*c %*c %u", &line_width);
                     }
                  }

               else
                  {
                  g_set_error_literal (&context->err, context->domain, 0, error_str[2]);
                  longjmp (context->finish, 1);
                  }

               /* Check line character */
               if ( line_char != 'l' && line_char != 'd' && line_char != '.' )
                  {
                  g_set_error_literal (&context->err, context->domain, 0, error_str[3]);
                  longjmp (context->finish, 1);
                  }
               }

         /* Calculate rectangle centered at offset point */
         a = width/2.0;    /* half long dimension */
         b = height/2.0;   /* half short dimension */

         if ( angle == 0.0 )
            {
            /* Calculate unrotated rectangle */
            data[0].x = x0 - a;
            data[0].y = y0 - b;
            data[1].x = x0 + a;
            data[1].y = y0 - b;
            data[2].x = x0 + a;
            data[2].y = y0 + b;
            data[3].x = x0 - a;
            data[3].y = y0 + b;
            data[4].x = data[0].x;
            data[4].y = data[0].y;
            }
         else
            {
            /* Calculate rotation matrix elements; */
            /* R elements labeled: [ 0 1; 2 3 ]    */
            angle = angle*deg2rad;
            R[0] =  cos(angle);
            R[1] =  sin(angle);
            R[2] = -sin(angle);
            R[3] =  cos(angle);

            /* Calculate rotated rectangle */
            data[0].x = x0 + (- R[0]*a - R[1]*b);
            data[0].y = y0 - (- R[2]*a - R[3]*b);
            data[1].x = x0 + (+ R[0]*a - R[1]*b);
            data[1].y = y0 - (+ R[2]*a - R[3]*b);
            data[2].x = x0 + (+ R[0]*a + R[1]*b);
            data[2].y = y0 - (+ R[2]*a + R[3]*b);
            data[3].x = x0 + (- R[0]*a + R[1]*b);
            data[3].y = y0 - (- R[2]*a + R[3]*b);
            data[4].x = data[0].x;
            data[4].y = data[0].y;
            }

	 struct sample_iterator *it = it_create_from_data (data, 5);
         /* Draw rectangle */
         if ( line_char == 'l' )
	   DrawLines2d(context, 5,
		       it,
		       lower, upper,
		       xscale, yscale,
                        line_color, line_width, SOLID);
         else if ( line_char == 'd' )
            DrawLines2d(context, 5,
			it,
			lower, upper,
			xscale, yscale,
                        line_color, line_width, DASHED);
         else if ( line_char == '.' )
            DrawLines2d(context, 5,
			it,
			lower, upper,
			xscale, yscale,
                        line_color, line_width, DOTTED);
	 it_destroy (it);
         }


      else if ( strncmp(context->line, "#####", 5) == 0 )
         break;
      }

   fclose(fptr);

   return;
   }

