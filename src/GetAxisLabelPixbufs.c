/*******************************************************************************
*
* GetAxisLabelPixbufs.c
*
* Gets pixbufs for axis labels that need to be rotated by using ImageMagick
* convert function.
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


#include "gsegraf.h"


void GetAxisLabelPixbufs ( void )
   {
   /* Declare variables */
   int size;
   char *tempfilename, *command;
   FILE *fp;
   GError *gerror = 0;

   if ( flag_2d_rect == 1 )
      {
      /* Get pixbuf for ylabel */
      if ( ylabel != NULL )
         {
         /* Get temporary filename and open file */
         tempfilename = tmpnam(NULL);
         fp = fopen(tempfilename, "wb");

         /* Store rotated image of ylabel in png file */
         /* References:
               http://www.imagemagick.org/Usage/text/
               http://www.imagemagick.org/script/command-line-processing.php */
         size = 84 + strlen(font_name) + strlen(ylabel) + strlen(tempfilename);
         command = xmalloc((size + 1)*sizeof(char));
         if ( canvas_bg_color == 0xFFFFFFFF )
            sprintf(command, "%s %s %s %1.0f %s\"%s\" %s%s",
                    "convert -background white -fill black -font", font_name,
                    "-pointsize", font_size_axis_labels, "-rotate -90 label:", ylabel,
                    "png:", tempfilename);
         else if (canvas_bg_color == 0x000000FF )
            sprintf(command, "%s %s %s %1.0f %s\"%s\" %s%s",
                    "convert -background black -fill white -font", font_name,
                    "-pointsize", font_size_axis_labels, "-rotate -90 label:", ylabel,
                    "png:", tempfilename);
         system(command);

         /* Get ylabel image from file and convert it to a pixbuf */
         pixbuf_ylabel = gdk_pixbuf_new_from_file(tempfilename, &gerror);

         /* Remove image file */
         fclose(fp);
         remove(tempfilename);
         free(command);
         }
      }


   /* Get pixbuf for zlabel */
   if ( zlabel != NULL )
      {
      /* Get temporary filename and open file */
      tempfilename = tmpnam(NULL);
      fp = fopen(tempfilename, "wb");

      /* Store rotated image of zlabel in png file */
      size = 84 + strlen(font_name) + strlen(zlabel) + strlen(tempfilename);
      command = xmalloc((size + 1)*sizeof(char));
      if ( canvas_bg_color == 0xFFFFFFFF )
         sprintf(command, "%s %s %s %1.0f %s\"%s\" %s%s",
                 "convert -background white -fill black -font", font_name,
                 "-pointsize", font_size_axis_labels, "-rotate -90 label:", zlabel,
                 "png:", tempfilename);

      else if (canvas_bg_color == 0x000000FF )
         sprintf(command, "%s %s %s %1.0f %s\"%s\" %s%s",
                 "convert -background black -fill white -font", font_name,
                 "-pointsize", font_size_axis_labels, "-rotate -90 label:", zlabel,
                 "png:", tempfilename);
      system(command);

      /* Get zlabel image from file and convert it to a pixbuf */
      pixbuf_zlabel = gdk_pixbuf_new_from_file(tempfilename, &gerror);

      /* Remove image file */
      fclose(fp);
      remove(tempfilename);
      free(command);
      }

   return;
   }



/*
command:
   convert \
      -background white \
      -fill black \
      -font FreeSans \
      -pointsize 16 \
      -rotate -90 \
      label:"y axis" \
      png:/tmp/filefNE6LC

Get font list for ImageMagick:
   convert -list font
*/

