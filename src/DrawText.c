/* This is an experimental fork of GNU GSEGrafix.  It is NOT the original work
   which can be found at http://www.gnu.org/software/gsegrafix */

/*******************************************************************************
*
* DrawText.c
*
* Contains functions:
*    DrawText
*    background_text
*
* Draws text.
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

#define _GNU_SOURCE
#include "DrawText.h"
#include "Misc.h"
#include "GetWindowCoords.h"

#include "gsegraf.h"

#include <string.h>
#include <stdlib.h>

#include "gse-cairo.h"
#include "ReadParamFile.h"

#define _(X) X

static void background_text (struct gse_ctx *context, const char *text_str,
			     double x1, double y1, GseAnchorType anthor);

void
DrawText (struct gse_ctx *context)
{
   int i, nlines, index, text_anchor;
   unsigned int size, nchar;
   long int file_position, file_position_1;
   double xtext, ytext, ztext, xanchor, yanchor,
     plot_coords[3], window_coords[2];
   const char *string;
   char *text_str = NULL, text_coords_flag[4];
   FILE *fptr;

   /* Get plot box minimum and maximum values */
   double x1_box = context->plot_box_data.xmin;
   double x2_box = context->plot_box_data.xmax;
   double y1_box = context->plot_box_data.ymin;
   double y2_box = context->plot_box_data.ymax;
   

   /* Draw text */
   fptr = fopen(context->p_param_file, "r");
   file_position = ftell(fptr);
   while ( fgets(context->line, context->maxline, fptr) != NULL )
      {
      /* Get number of text lines */
      nlines = 0;
      if ( strncmp(context->line, "text_string", 11) == 0 )
         {
         nlines++;
         file_position_1 = file_position;
         while ( fgets(context->line, context->maxline, fptr) != NULL )
            {
            if ( strncmp(context->line, "text_string", 11) == 0 )
               nlines++;
            else
               break;
            }

         /* Get text-line sizes */
         fseek(fptr, file_position_1, SEEK_SET);
         nchar = 0;
         for ( i=1; i<= nlines; i++ )
            {
            fgets(context->line, context->maxline, fptr);
            size = strlen(&context->line[11]);
            if ( (string = get_string(context, &context->line[11], NULL, NULL, &size, 1)) != NULL )
               nchar = nchar + size + 1;
            }

         /* Read text lines */
         fseek(fptr, file_position_1, SEEK_SET);
         text_str = NULL;
         text_str = xzalloc(nchar);
         index = 0;
         for ( i=1; i<= nlines; i++ )
            {
            fgets(context->line, context->maxline, fptr);
            size = strlen(&context->line[11]);
            if ( (string = get_string(context, &context->line[11], NULL, NULL, &size, 1)) != NULL )
               {
               strcpy(&text_str[index], string);
               index = index + size + 1;
               text_str[index-1] = '\n';
               }
            }
         text_str[index-1] = '\0';

         /* Get text coordinates and anchor */
         memset(text_coords_flag, 0, sizeof(text_coords_flag));
         for ( i=1; i<=2; i++ )
            if ( fgets(context->line, context->maxline, fptr) != NULL )
               {
               if ( strncmp(context->line, "text_coords_abs", 15) == 0 ||
                    strncmp(context->line, "text_coords_rel", 15) == 0 )
                  {
                  if ( (context->plot_param.axis_type != AXIS_3d &&
                        strncmp(context->line, "text_coords_abs", 15) == 0 &&
                        sscanf(&context->line[15], "%lf %lf", &xtext, &ytext) == 2) ||
                       (context->plot_param.axis_type == AXIS_3d &&
                        strncmp(context->line, "text_coords_abs", 15) == 0 &&
                        sscanf(&context->line[15], "%lf %lf %lf", &xtext, &ytext, &ztext) == 3) ||
                       (strncmp(context->line, "text_coords_rel", 15) == 0 &&
                        sscanf(&context->line[15], "%lf %lf", &xtext, &ytext) == 2) )
                     strncpy(text_coords_flag, &context->line[12], 3);

                  else
                     {
                     size = strlen("Invalid or incomplete text coordinates for text:\n") +
                            strlen(text_str);
                     char *string = xmalloc(size + 1);
                     sprintf(string, "%s%s",
                             "Invalid or incomplete text coordinates for text:\n",
                             text_str);
                     g_set_error_literal (&context->err, context->domain, 0, string);
                     free(string);
                     free(text_str);
                     longjmp (context->finish, 1);
                     }
                  }

               else if ( strncmp(context->line, "text_anchor", 11) == 0 )
                  {
                  size = strlen(&context->line[12]);
                  if ( (string = get_string(context, &context->line[11], NULL, NULL, &size, 0)) != NULL )
		    text_anchor = anchor_from_string (string);
		  else
                     {
		       g_set_error (&context->err, context->domain, 0, _("Invalid text anchor: %s"), string);
		       free(text_str);
		       longjmp (context->finish, 1);
                     }
                  }

               else
                  {
                  size = strlen("Text coordinates or text anchor not found for text:\n") +
                                strlen(text_str);
                  char *string = xmalloc(size + 1);
                  sprintf(string, "%s%s",
                          "Text coordinates or text anchor not found for text:\n", text_str);
                  g_set_error_literal (&context->err, context->domain, 0, string);
                  free(string);
                  free(text_str);
                  longjmp (context->finish, 1);
                  }
               }

         /* Draw text */
         if ( text_str != NULL )
            {
            if ( strcmp(text_coords_flag, "abs") == 0 )
               {
               if ( context->plot_param.axis_type == AXIS_3d )
                  {
                  plot_coords[0] = xtext;
                  plot_coords[1] = ytext;
                  plot_coords[2] = ztext;
                  }
               else
                  {
                  plot_coords[0] = xtext;
                  plot_coords[1] = ytext;
                  }
               GetWindowCoords(context, plot_coords, window_coords);
               xanchor = window_coords[0];
               yanchor = window_coords[1];
               }
            else if ( strcmp(text_coords_flag, "rel") == 0 )
               {
               xanchor = (1.0 - xtext)*x1_box + xtext*x2_box;
               yanchor = (1.0 - ytext)*y2_box + ytext*y1_box;
               }

            /* Check text is within plot box for absolute coordinates */
            if ( strcmp(text_coords_flag, "abs") == 0 &&
                 (xanchor < 0 || yanchor < 0) )
               continue;

	    /* Draw text on a background of translucent rectangles */
            background_text(context, text_str, xanchor, yanchor,
			    text_anchor);
            }
	 
         free(text_str);
         }
      
      else if ( strncmp(context->line, "#####", 5) == 0 )
	break;
      
      else
	file_position = ftell(fptr);
      }
   
   fclose(fptr);
   }

static void
background_text (struct gse_ctx *context, const char *text_str,
		 double x1, double y1, GseAnchorType anchor)
{
  const char *start = text_str;
  double voffset = 0;
  for (;;)
    {
      char str[1024];
      const char *end = strchrnul (start, '\n');
      strncpy (str, start, MAX (1024, end - start));
      str[end-start] = '\0';
      start = end + 1;

      PangoRectangle rect;
      PangoLayout *layout =
	gse_cairo_create_layout (context->cr,
				 str, context->font_text,
				 &rect);
      
      double x1rec = rect.x / PANGO_SCALE;
      double x2rec = (rect.x + rect.width) / PANGO_SCALE;
      double y1rec = rect.y / PANGO_SCALE;
      double y2rec = (rect.y + rect.height) / PANGO_SCALE;
      
      double x11 = x1rec - 1.0;
      double x22 = x2rec + 1.0;
      double y11 = y1rec + voffset;
      double y22 = y11 +  + y2rec + 1.0;
      
      gse_cairo_render_rectangle (context->cr,
				  x1 + x11, y1 + y11,
				  x22 - x11,
				  y22 - y11,
				  1,
				  context->canvas_bg_color & 0xFFFFFFC0,
				  context->canvas_bg_color & 0xFFFFFFC0);

      gse_cairo_render_layout (context->cr, layout,
			       &rect, x1 + x11, y1 + y11,
			       anchor, context->canvas_fg_color);
      g_object_unref (layout);

      voffset += y22 - y11;
      if (*end == '\0')
	break;
    }
}
