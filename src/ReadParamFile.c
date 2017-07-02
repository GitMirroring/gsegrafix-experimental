/*******************************************************************************
*
* ReadParamFile.c
*
* Reads plot-parameter file.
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

#include "ReadParamFile.h"
#include "InitializePlot.h"
#include "Misc.h"

#include <ctype.h>
#include <locale.h>
#include <math.h>
#include "gsegraf.h"
#include "gse-ui.h"

#include <string.h>
#include <stdlib.h>
#include <math.h> // for abs

void ReadParamFile (struct gse_ctx *context, struct data_parser *parser)
   {
   /* Declare variables */
   int i, j, ch, iplot, nplots, iformat, nformat, nfilenames_total, nformats_total,
       index, index_filenames, index_formats, index_plot_types, index_bin_values,
       index_bin_refs, ibinwidth, index_stemflags, ibinvalue, ibinref, ininterp,
       istemflag, imeshcolor, icontourcolor, stylesize;
   unsigned int i1_str, i2_str, size;
   const char *string;
   char *pchar, character;
   extern char color_string[];   /* color-specification characters "kaswrylqbfmogtnpx" */
   const char *error_str[] =
      { "Missing file_name data.",
        "Missing file_format data.",
        "Invalid or missing axis_type parameter.",
        "Invalid or missing plot_type parameter.",
        "Invalid axis_limits parameter.",
        "Invalid or incomplete view direction angles.",
        "Invalid grid parameter.",
        "Invalid histogram bin width.",
        "Invalid ninterp value.",
        "Invalid contours value.",
        "Invalid or missing contour color.",
        "Invalid or missing mesh color.",
        "Invalid window-size data;\ntwo integers required.",
        "Invalid or missing date-time font size.",
        "Invalid or missing legend font size.",
        "Invalid or missing text font size.",
        "Invalid or missing tick-label font size.",
        "Invalid or missing axis-label font size.",
        "Invalid or missing title font size.",
        "Invalid x-axis limit.",
        "Invalid y-axis limit.",
        "Invalid axis limit." };
   FILE *fptr;


   /* Open plot-parameter file */
   if ( (fptr = fopen(context->p_param_file, "r")) == NULL )
      {
      size = strlen("Cannot open plot-parameter file:\n") + strlen(context->p_param_file);
      {
      char *string = xmalloc(size + 1);
      sprintf(string, "%s%s", "Cannot open plot-parameter file:\n", context->p_param_file);
      g_set_error_literal (&context->err, context->domain, 0, string);
      free(string);
      }      
      longjmp (context->finish, 1);
      }


   /* Get maximum line length */
   context->maxline = 0;
   i = 0;
   while ( (ch = fgetc(fptr)) != EOF )
      {
      if ( ch != '\n' )
         i++;
      else
         {
         if ( context->maxline < i )
            context->maxline = i;
         i = 0;
         }
      }
   context->maxline++;


   /****************************************************************************
   * Increase context->maxline for use with char *fgets(char *s, int n, FILE *stream).
   * fgets reads at most the next n-1 characters into the array s. It is desired
   * that fgets read the terminating character so that following uses of fgets
   * start with the next line in the file.
   ****************************************************************************/
   context->maxline++;
   context->line = xmalloc(context->maxline*sizeof(char));


   /* Get locale information */
   context->ilocale = 0;
   rewind(fptr);
   while ( fgets(context->line, context->maxline, fptr) != NULL )
      {
      if ( strncmp(context->line, "locale", 6) == 0 )
         {
         if ( sscanf(&context->line[6], "%d", &context->ilocale) != 1 )
            {
            g_set_error_literal (&context->err, context->domain, 0, "Unable to read locale integer.");
            longjmp (context->finish, 1);
            }
         }
      }

   /* decimal point is a period */
   if ( context->ilocale == 1 )
      {
      if ( setlocale(LC_NUMERIC, "C" ) == NULL )
         g_set_error_literal (&context->err, context->domain, 0, "Error setting \"C\" locale.");
      }

   /* native locale */
   else if ( context->ilocale == 2 )
      {
      if ( setlocale(LC_NUMERIC, "" ) == NULL )
         g_set_error_literal (&context->err, context->domain, 0, "Error setting \"\" locale.");
      }

   /* french locale */
   else if ( context->ilocale == 3 )
      {
      if ( setlocale(LC_NUMERIC, "french" ) == NULL )
         g_set_error_literal (&context->err, context->domain, 0, "Error setting \"french\" locale.");
      }

   /* german locale */
   else if ( context->ilocale == 4 )
      {
      if ( setlocale(LC_NUMERIC, "german" ) == NULL )
         g_set_error_literal (&context->err, context->domain, 0, "Error setting \"german\" locale.");
      }


   /* Get number of file_name entries */
   iplot = 0;
   rewind(fptr);
   while ( fgets(context->line, context->maxline, fptr) != NULL )
      {
      if ( strncmp(context->line, "file_name", 9) == 0 )
         iplot++;
      else if ( strncmp(context->line, "#####", 5) == 0 )
         break;
      }
   nplots = iplot;
   context->plot_param.nplots = nplots;
   if ( nplots > 0 )
      parser->nfilenames = xmalloc(nplots*sizeof(int));


   /* Get number of file_format entries */
   nformat = 0;
   if ( nplots > 0 )
      {
      iformat = 0;
      rewind(fptr);
      while ( fgets(context->line, context->maxline, fptr) != NULL )
         {
         if ( strncmp(context->line, "file_format", 11) == 0 )
            iformat++;
         else if ( strncmp(context->line, "#####", 5) == 0 )
            break;
         }
      nformat = iformat;
      if ( nformat > 0 )
         parser->nformats = xmalloc(nformat*sizeof(int));
      }


   /* Get filename sizes */
   nfilenames_total = 0;
   iplot = 0;
   rewind(fptr);
   if ( nplots > 0 )
      {
      while ( fgets(context->line, context->maxline, fptr) != NULL )
         {
         if ( strncmp(context->line, "file_name", 9) == 0 )
            {
            iplot++;
            size = strlen(&context->line[9]);
            if ( (string = get_string (context, &context->line[9], &i1_str, &i2_str, &size, 0)) != NULL )
               parser->nfilenames[iplot-1] = size + 1;
            else
               {
               g_set_error_literal (&context->err, context->domain, 0, error_str[0]);
               longjmp (context->finish, 1);
               }

            nfilenames_total = nfilenames_total + parser->nfilenames[iplot-1];
            }

         else if ( strncmp(context->line, "#####", 5) == 0 )
            break;
         }
      }


   /* Get format sizes */
   nformats_total = 0;
   iformat = 0;
   rewind(fptr);
   if ( nformat > 0 )
      {
      while ( fgets(context->line, context->maxline, fptr) != NULL )
         {
         if ( strncmp(context->line, "file_format", 11) == 0 )
            {
            iformat++;
            size = strlen(&context->line[11]);
            if ( (string = get_string (context, &context->line[11], &i1_str, &i2_str, &size, 0)) != NULL )
               parser->nformats[iformat-1] = size + 1;
            else
               {
               g_set_error_literal (&context->err, context->domain, 0, error_str[1]);
               longjmp (context->finish, 1);
               }

            nformats_total = nformats_total + parser->nformats[iformat-1];
            }

         else if ( strncmp(context->line, "#####", 5) == 0 )
            break;
         }
      }


   /* Get background color */
   rewind(fptr);
   while ( fgets(context->line, context->maxline, fptr) != NULL )
      {
      if ( strncmp(context->line, "background_color", 16) == 0 )
         {
         size = strlen(&context->line[16]);
         if ( (string = get_string (context, &context->line[16], &i1_str, &i2_str, &size, 0)) != NULL )
            if ( strcmp(string, "black") == 0 )
               {
               context->canvas_bg_color = 0x000000FF;   /* black */
               context->canvas_fg_color = 0xFFFFFFFF;   /* white */
               }
         }

      else if ( strncmp(context->line, "background_image", 16) == 0 )
         {
         size = strlen(&context->line[16]);
         if ( (string = get_string (context, &context->line[16], &i1_str, &i2_str, &size, 0)) != NULL )
            {
            context->background_image_file = xmalloc(size + 1);
            strcpy(context->background_image_file, string);
            }
         index = 16 + i2_str + 2;
         size = strlen(&context->line[index]);
         if ( (string = get_string (context, &context->line[index], &i1_str, &i2_str, &size, 0)) != NULL )
            {
            if ( strcmp(string, "center") == 0 )
               context->background_image_style = 1;
            else if ( strcmp(string, "fill") == 0 )
               context->background_image_style = 2;
            else if ( strcmp(string, "scale") == 0 )
               context->background_image_style = 3;
            else if ( strcmp(string, "zoom") == 0 )
               context->background_image_style = 4;
            }
         }

      else if ( strncmp(context->line, "#####", 5) == 0 )
         break;
      }


   /* Allocate memory for plot parameters */
   parser->filenames           = xmalloc(nfilenames_total*sizeof(char));
   parser->formats             = xmalloc(nformats_total*sizeof(char));
   parser->formats_mod         = xmalloc(nformats_total*sizeof(char));
   context->plot_types          = xmalloc(10*nplots*sizeof(char));
   context->styleflags          = xmalloc(nplots*sizeof(int));
   context->stylechar1          = xmalloc(nplots*sizeof(char));
   context->stylechar2          = xmalloc(nplots*sizeof(char));
   context->stylecolor1         = xmalloc(nplots*sizeof(guint32));
   context->stylecolor2         = xmalloc(nplots*sizeof(guint32));
   context->alphacolor          = xmalloc(nplots*sizeof(guint32));
   context->stylesizes          = xmalloc(nplots*sizeof(unsigned int));
   context->zblack              = xmalloc(nplots*sizeof(double));
   context->zwhite              = xmalloc(nplots*sizeof(double));
   context->fill_colors_rgba    = xmalloc(nplots*sizeof(guint32));
   context->outline_colors_rgba = xmalloc(nplots*sizeof(guint32));
   context->bin_widths          = xmalloc(nplots*sizeof(double));
   context->bin_values          = xmalloc(9*nplots*sizeof(char));
   context->bin_refs            = xmalloc(9*nplots*sizeof(char));
   context->ninterp             = xmalloc(nplots*sizeof(int));
   context->stemflags           = xmalloc(4*nplots*sizeof(char));
   context->stemvalues          = xmalloc(nplots*sizeof(double));
   context->meshcolors          = xmalloc(nplots*sizeof(guint32));
   context->contourcolors       = xmalloc(nplots*sizeof(guint32));
   context->ndata               = xmalloc(nplots*sizeof(int));
   memset(parser->filenames,   0, nfilenames_total*sizeof(char));
   memset(parser->formats,     0, nformats_total*sizeof(char));
   memset(parser->formats_mod, 0, nformats_total*sizeof(char));
   memset(context->plot_types,  0, 10*nplots*sizeof(char));
   memset(context->stylechar1,  0, nplots*sizeof(char));
   memset(context->stylechar2,  0, nplots*sizeof(char));
   memset(context->bin_values,  0, 9*nplots*sizeof(char));
   memset(context->bin_refs,    0, 9*nplots*sizeof(char));
   memset(context->stemflags,   0, 4*nplots*sizeof(char));


   /* Set default style parameters */
   for ( i=1; i<=nplots; i++ )
      {
      context->styleflags[i-1] = -1;
      context->stylechar1[i-1] = '*';
      context->stylechar2[i-1] = '*';
      context->stylesizes[i-1] = 1;
      context->alphacolor[i-1] = 0xFF;
      context->zblack[i-1] = -DBL_MAX;
      context->zwhite[i-1] =  DBL_MAX;
      }


   /* Set default histogram context->bin_widths and bin_values */
   for ( i=1; i<=nplots; i++ )
      {
      context->bin_widths[i-1] = -1.0;
      strcpy(&context->bin_values[(i-1)*9], "percent");
      strcpy(&context->bin_refs[(i-1)*9], "mean");
      }


   /* Set default stem flags and stem values */
   for ( i=1; i<=nplots; i++ )
      {
      strcpy(&context->stemflags[(i-1)*4], "off");
      context->stemvalues[i-1] = 0.0;   /* not used */
      }


   /* Set default number of contours */
   /* (2d and 3d contour plots) */
   context->ncontours = 0;


   /* Set default number of interpolation intervals */
   /* (3d color plots) */
   for ( i=1; i<=nplots; i++ )
      context->ninterp[i-1] = 20;


   /* Set default 3d-mesh colors and 3d-contour colors */
   for ( i=1; i<=nplots; i++ )
      {
      context->meshcolors[i-1] = context->canvas_fg_color;
      context->contourcolors[i-1] = context->canvas_fg_color;
      }


   /* Read filenames */
   iplot = 0;
   index_filenames = 0;
   rewind(fptr);
   if ( nplots > 0 )
      {
      while ( fgets(context->line, context->maxline, fptr) != NULL )
         {
         if ( strncmp(context->line, "file_name", 9) == 0 )
            {
            iplot++;
            size = strlen(&context->line[9]);
            if ( (string = get_string (context, &context->line[9], &i1_str, &i2_str, &size, 0)) != NULL )
               {
               strcpy(&parser->filenames[index_filenames], string);
               index_filenames = index_filenames + parser->nfilenames[iplot-1];
               }
            }

         else if ( strncmp(context->line, "#####", 5) == 0 )
            break;
         }
      }


   /* Read file formats */
   iformat = 0;
   index_formats = 0;
   index_plot_types = 0;
   rewind(fptr);
   if ( nformat > 0 )
      {
      while ( fgets(context->line, context->maxline, fptr) != NULL )
         {
         if ( strncmp(context->line, "file_format", 11) == 0 )
            {
            iformat++;
            size = strlen(&context->line[11]);
            if ( (string = get_string (context, &context->line[11], &i1_str, &i2_str, &size, 0)) != NULL )
               {
               strcpy(&parser->formats[index_formats], string);
               index_formats = index_formats + parser->nformats[iformat-1];
               }
            }

         else if ( strncmp(context->line, "#####", 5) == 0 )
            break;
         }
      }


   /* Read axis type */
   rewind(fptr);
   while ( fgets(context->line, context->maxline, fptr) != NULL )
      {
      if ( strncmp(context->line, "axis_type", 9) == 0 )
         {
         size = strlen(&context->line[9]);
         if ( (string = get_string (context, &context->line[9], &i1_str, &i2_str, &size, 0)) != NULL )
            strncpy(&context->plot_param.axis_type[0], string, 8);
         }

      else if ( strncmp(context->line, "#####", 5) == 0 )
         break;
      }

   if ( strcmp(context->plot_param.axis_type, "linear")   != 0 &&
        strcmp(context->plot_param.axis_type, "semilogx") != 0 &&
        strcmp(context->plot_param.axis_type, "semilogy") != 0 &&
        strcmp(context->plot_param.axis_type, "loglog")   != 0 &&
        strcmp(context->plot_param.axis_type, "polar")    != 0 &&
        strcmp(context->plot_param.axis_type, "3d")       != 0 )
      {
      g_set_error_literal (&context->err, context->domain, 0, error_str[2]);
      longjmp (context->finish, 1);
      }


   /* Read plot types */
   iplot = 0;
   index_plot_types = 0;
   rewind(fptr);
   if ( nplots > 0 )
      {
      while ( fgets(context->line, context->maxline, fptr) != NULL )
         {
         if ( strncmp(context->line, "plot_type", 9) == 0 )
            {
            iplot++;
            size = strlen(&context->line[9]);
            if ( (string = get_string (context, &context->line[9], &i1_str, &i2_str, &size, 0)) != NULL )
               {
               strncpy(&context->plot_types[index_plot_types], string, 9);
               index_plot_types = index_plot_types + 10;
               }
            }

         else if ( strncmp(context->line, "#####", 5) == 0 )
            break;
         }
      }

   index_plot_types = 0;
   for ( iplot=1; iplot<=nplots; iplot++ )
      {
      if ( strcmp(&context->plot_types[index_plot_types], "points")    != 0 &&
           strcmp(&context->plot_types[index_plot_types], "histogram") != 0 &&
           strcmp(&context->plot_types[index_plot_types], "color")     != 0 &&
           strcmp(&context->plot_types[index_plot_types], "contour")   != 0 &&
           strcmp(&context->plot_types[index_plot_types], "mesh")      != 0 )
         {
         g_set_error_literal (&context->err, context->domain, 0, error_str[3]);
         longjmp (context->finish, 1);
         }

      /* Increment index */
      index_plot_types = index_plot_types + 10;
      }


   /* Read plot styles */
   iplot = 0;
   index_plot_types = 0;
   rewind(fptr);
   if ( nplots > 0 )
      {
      while ( fgets(context->line, context->maxline, fptr) != NULL )
         {
         if ( strncmp(context->line, "plot_style", 10) == 0 )
            {
            iplot++;

            if ( strcmp(&context->plot_types[index_plot_types], "points")    == 0 ||
                 strcmp(&context->plot_types[index_plot_types], "histogram") == 0 )
               {
               if ( (sscanf(&context->line[10], " %c 0x%x", &context->stylechar1[iplot-1], (unsigned int *) &context->stylecolor2[iplot-1]) == 2 ||
                     sscanf(&context->line[10], " %c 0X%x", &context->stylechar1[iplot-1], (unsigned int *) &context->stylecolor2[iplot-1]) == 2) &&
                    isdigit(context->stylechar1[iplot-1]) == 0 )
                  {
                  /************************************************************
                  *
                  * 2d points and 3d points plot types
                  * Read symbol character, hexadecimal color, and symbol size
                  *
                  * 2d histogram
                  * Read symbol character and hexadecimal color
                  *
                  ************************************************************/
                  context->styleflags[iplot-1] = 4;
                  context->fill_colors_rgba[iplot-1]    = context->stylecolor2[iplot-1];         /* set specified fill color */
                  context->outline_colors_rgba[iplot-1] = context->stylecolor2[iplot-1];         /* set specified outline color */
                  if ( (pchar = strchr("ctsiphb", context->stylechar1[iplot-1])) != NULL )
                     context->fill_colors_rgba[iplot-1] = context->canvas_bg_color;             /* set fill color to background color */
                  if ( (pchar = strchr("cCtTsSiIpPhH+xra", context->stylechar1[iplot-1])) != NULL )
                     context->stylesizes[iplot-1] = 6;                                  /* set default symbol size */
                  if ( sscanf(&context->line[10], " %*c %*s %d", &stylesize) == 1 )
                     context->stylesizes[iplot-1] = abs(stylesize);                     /* get symbol size */
                  }

               else if ( sscanf(&context->line[10], " %c %c", &context->stylechar1[iplot-1], &context->stylechar2[iplot-1]) == 2 &&
                         (pchar = strchr(color_string, context->stylechar2[iplot-1])) != NULL )
                  {
                  /************************************************************
                  *
                  * 2d points and 3d points plot types
                  * Read symbol character, color character, and symbol size
                  *
                  * 2d histogram
                  * Read symbol character and color character
                  *
                  ************************************************************/
                  context->styleflags[iplot-1] = 2;
                  index = pchar - &color_string[0];                            /* get index to color character */
                  context->stylecolor2[iplot-1] = context->color_rgba[index];                    /* set specified color */
                  context->fill_colors_rgba[iplot-1]    = context->stylecolor2[iplot-1];         /* set specified fill color */
                  context->outline_colors_rgba[iplot-1] = context->stylecolor2[iplot-1];         /* set specified outline color */
                  if ( (pchar = strchr("ctsiphb", context->stylechar1[iplot-1])) != NULL )
                     context->fill_colors_rgba[iplot-1] = context->canvas_bg_color;              /* set fill color to background color */
                  if ( (pchar = strchr("cCtTsSiIpPhH+xra", context->stylechar1[iplot-1])) != NULL )
                     context->stylesizes[iplot-1] = 6;                                  /* set default symbol size */
                  if ( sscanf(&context->line[10], " %*c %*c %d", &stylesize) == 1 )
                     context->stylesizes[iplot-1] = abs(stylesize);                     /* get symbol size */
                  }
               }

            else if ( strcmp(&context->plot_types[index_plot_types], "color") == 0 &&
                      strcmp(context->plot_param.axis_type, "linear") == 0 )
               {
               size = strlen(&context->line[10]);
               if ( (string = get_string (context, &context->line[10], &i1_str, &i2_str, &size, 0)) != NULL )
                  {
                  /************************************************************
                  *
                  * 2d color plot type
                  * Read "nearest" or "bilinear" string and two decimal numbers
                  *
                  ************************************************************/
                  if ( strcmp(string, "nearest") == 0 )
                     {
                     context->styleflags[iplot-1] = 9;
                     sscanf(&string[size+1], " %lf %lf", &context->zblack[iplot-1], &context->zwhite[iplot-1]);
                     }
                  else if ( strcmp(string, "bilinear") == 0 )
                     {
                     context->styleflags[iplot-1] = 8;
                     sscanf(&string[size+1], " %lf %lf", &context->zblack[iplot-1], &context->zwhite[iplot-1]);
                     }
                  }
               }

            else if ( strcmp(&context->plot_types[index_plot_types], "contour") == 0 &&
                      strcmp(context->plot_param.axis_type, "linear") == 0 )
               {
               size = strlen(&context->line[10]);
               if ( (string = get_string (context, &context->line[10], &i1_str, &i2_str, &size, 0)) != NULL )
                  {
                  /************************************************************
                  *
                  * 2d contour plot type
                  * Read "auto" string and line width
                  *
                  ************************************************************/
                  if ( strcmp(string, "auto") == 0 )
                     {
                     context->styleflags[iplot-1] = 7;
                     if ( sscanf(&string[size+1], " %d", &stylesize) == 1 )
                        context->stylesizes[iplot-1] = abs(stylesize);                  /* get line width */
                     }
                  }

               else if ( sscanf(&context->line[10], " 0x%x", (unsigned int *) &context->stylecolor1[iplot-1]) == 1 ||
                         sscanf(&context->line[10], " 0X%x", (unsigned int *) &context->stylecolor1[iplot-1]) == 1 )
                  {
                  /************************************************************
                  *
                  * 2d contour plot type
                  * Read hexadecimal color and line width
                  *
                  ************************************************************/
                  context->styleflags[iplot-1] = 3;
                  if ( sscanf(&context->line[10], " %*s %d", &stylesize) == 1 )
                     context->stylesizes[iplot-1] = abs(stylesize);                     /* get line width */
                  }

               else if ( sscanf(&context->line[10], " %c", &context->stylechar1[iplot-1]) == 1 &&
                         (pchar = strchr(color_string, context->stylechar1[iplot-1])) != NULL )
                  {
                  /************************************************************
                  *
                  * 2d contour plot type
                  * Read color character and line width
                  *
                  ************************************************************/
                  context->styleflags[iplot-1] = 1;
                  index = pchar - &color_string[0];                            /* get index to color character */
                  context->stylecolor1[iplot-1] = context->color_rgba[index];                    /* set specified color */
                  if ( sscanf(&context->line[10], " %*c %d", &stylesize) == 1 )
                     context->stylesizes[iplot-1] = abs(stylesize);                     /* get line width */
                  }
               }

            else if ( (strcmp(&context->plot_types[index_plot_types], "contour") == 0 ||
                       strcmp(&context->plot_types[index_plot_types], "color")   == 0 ||
                       strcmp(&context->plot_types[index_plot_types], "mesh")    == 0) &&
                      strcmp(context->plot_param.axis_type, "3d") == 0 )
               {
               size = strlen(&context->line[10]);
               if ( (strcmp(&context->plot_types[index_plot_types], "color") == 0 ||
                     strcmp(&context->plot_types[index_plot_types], "mesh")  == 0) &&
                    (string = get_string (context, &context->line[10], &i1_str, &i2_str, &size, 0)) != NULL )
                  {
                  /************************************************************
                  *
                  * 3d color and 3d mesh plot types
                  * Read "auto" string and color alpha value
                  *
                  ************************************************************/
                  if ( strcmp(string, "auto") == 0 )
                     {
                     context->styleflags[iplot-1] = 7;
                     if ( sscanf(&string[size+1], " 0x%x", (unsigned int *) &context->alphacolor[iplot-1]) == 1 ||
                          sscanf(&string[size+1], " 0X%x", (unsigned int *) &context->alphacolor[iplot-1]) == 1 )
                        {
                        if ( context->alphacolor[iplot-1] > 0xFF )                      /* check alpha value */
                           context->alphacolor[iplot-1] = 0xFF;
                        }
                     }
                  }

               else if ( sscanf(&context->line[10], " 0x%x 0x%x", (unsigned int *) &context->stylecolor1[iplot-1], (unsigned int *) &context->stylecolor2[iplot-1]) == 2 ||
                         sscanf(&context->line[10], " 0X%x 0X%x", (unsigned int *) &context->stylecolor1[iplot-1], (unsigned int *) &context->stylecolor2[iplot-1]) == 2 ||
                         sscanf(&context->line[10], " 0x%x 0X%x", (unsigned int *) &context->stylecolor1[iplot-1], (unsigned int *) &context->stylecolor2[iplot-1]) == 2 ||
                         sscanf(&context->line[10], " 0X%x 0x%x", (unsigned int *) &context->stylecolor1[iplot-1], (unsigned int *) &context->stylecolor2[iplot-1]) == 2 )
                  {
                  /************************************************************
                  *
                  * 3d contour and 3d mesh plot types
                  * Read two hexadecimal colors
                  *
                  ************************************************************/
                  context->styleflags[iplot-1] = 6;
                  }

               else if ( sscanf(&context->line[10], " 0x%x %c", (unsigned int *) &context->stylecolor1[iplot-1], &context->stylechar2[iplot-1]) == 2 ||
                         sscanf(&context->line[10], " 0X%x %c", (unsigned int *) &context->stylecolor1[iplot-1], &context->stylechar2[iplot-1]) == 2 )
                  {
                  /************************************************************
                  *
                  * 3d contour and 3d mesh plot types
                  * Read hexadecimal color and color character
                  *
                  ************************************************************/
                  context->styleflags[iplot-1] = 5;
                  }

               else if ( sscanf(&context->line[10], " %c 0x%x", &context->stylechar1[iplot-1], (unsigned int *) &context->stylecolor2[iplot-1]) == 2 ||
                         sscanf(&context->line[10], " %c 0X%x", &context->stylechar1[iplot-1], (unsigned int *) &context->stylecolor2[iplot-1]) == 2 )
                  {
                  /************************************************************
                  *
                  * 3d contour and 3d mesh plot types
                  * Read color character and hexadecimal color
                  *
                  ************************************************************/
                  context->styleflags[iplot-1] = 4;
                  }

               else if ( sscanf(&context->line[10], " %c %c", &context->stylechar1[iplot-1], &context->stylechar2[iplot-1]) == 2 )
                  {
                  /************************************************************
                  *
                  * 3d contour and 3d mesh plot types
                  * Read two color characters
                  *
                  ************************************************************/
                  context->styleflags[iplot-1] = 2;
                  }
               }

            /* Increment index */
            index_plot_types = index_plot_types + 10;
            }

         else if ( strncmp(context->line, "#####", 5) == 0 )
            break;
         }
      }


   /* Read remainder of plot-parameter file */
   ibinwidth = 0;
   ibinvalue = 0;
   ibinref = 0;
   ininterp = 0;
   istemflag = 0;
   imeshcolor = 0;
   icontourcolor = 0;
   index_bin_values = 0;
   index_bin_refs = 0;
   index_stemflags = 0;
   rewind(fptr);
   while ( fgets(context->line, context->maxline, fptr) != NULL )
      {
      if ( strncmp(context->line, "axis_scale", 10) == 0 )
         {
         size = strlen(&context->line[10]);
         if ( (string = get_string (context, &context->line[10], &i1_str, &i2_str, &size, 0)) != NULL )
            strncpy(&context->plot_param.axis_scale[0], string, 5);
         }

      else if ( strncmp(context->line, "axis_limits", 11) == 0 )
         {
         size = strlen(context->line);
         i = 11;
         for ( j=1; j<=6; j++ )
            {
            while ( context->line[i] == ' ' || context->line[i] == '\t' )
               i++;

            if ( sscanf(&context->line[i], "%lf", &context->plot_param.axis_limits[j-1]) == 1 )
               context->axis_limits[j-1] = 1;
            else if ( sscanf(&context->line[i], " %c", &character ) == 1 )
               {
               if ( character == '#' )
                  break;
               else if ( character != '*' )
                  {
                  g_set_error_literal (&context->err, context->domain, 0, error_str[4]);
                  longjmp (context->finish, 1);
                  }
               }

            if ( (pchar = strchr(&context->line[i], ' ')) == NULL )
               break;

            i = i + pchar - &context->line[i];
            }
         }

      else if ( strncmp(context->line, "view3d", 6) == 0 )
         {
         if ( sscanf(&context->line[6], "%lf %lf", &context->plot_param_3d.phi, &context->plot_param_3d.theta) != 2 )
            {
            g_set_error_literal (&context->err, context->domain, 0, error_str[5]);
            longjmp (context->finish, 1);
            }
         }

      else if ( strncmp(context->line, "minor_ticks", 11) == 0 )
         {
         size = strlen(&context->line[11]);
         if ( (string = get_string (context, &context->line[11], &i1_str, &i2_str, &size, 0)) != NULL )
            {
            strncpy(&context->plot_param.minor_ticks[0], string, 3);
            if ( strcmp(string, "on") == 0 )
               context->minor_ticks_flag = 1;
            }
         }

      else if ( strncmp(context->line, "grid", 4) == 0 )
         {
         size = strlen(&context->line[4]);
         if ( (string = get_string (context, &context->line[4], &i1_str, &i2_str, &size, 0)) != NULL &&
              strcmp(string, "off") == 0 )
            {
            strncpy(&context->plot_param.grid[0], string, 3);
            }
         else if ( sscanf(&context->line[4], " %c 0x%x", &context->gridchar1, &context->gridcolor) == 2 ||
                   sscanf(&context->line[4], " %c 0X%x", &context->gridchar1, &context->gridcolor) == 2 )
            {
            strcpy(&context->plot_param.grid[0], "on2");
            }
         else if ( sscanf(&context->line[4], " %c %c", &context->gridchar1, &context->gridchar2) == 2 &&
                   (pchar = strchr(color_string, context->gridchar2)) != NULL )
            {
            index = pchar - &color_string[0];   /* get index to color character */
            context->gridcolor = context->color_rgba[index];      /* set specified color */
            strcpy(&context->plot_param.grid[0], "on1");
            }
         else
            {
            g_set_error_literal (&context->err, context->domain, 0, error_str[6]);
            longjmp (context->finish, 1);
            }
         }

      else if ( strncmp(context->line, "xlabel", 6) == 0 )
         {
         size = strlen(&context->line[6]);
         if ( (string = get_string (context, &context->line[6], &i1_str, &i2_str, &size, 1)) != NULL )
            {
            context->xlabel = xmalloc(size + 1);
            strcpy(context->xlabel, string);
            }
         }

      else if ( strncmp(context->line, "ylabel", 6) == 0 )
         {
         size = strlen(&context->line[6]);
         if ( (string = get_string (context, &context->line[6], &i1_str, &i2_str, &size, 1)) != NULL )
            {
	      context->ylabel = xmalloc(size + 1);
            strcpy(context->ylabel, string);
            }
         }

      else if ( strncmp(context->line, "zlabel", 6) == 0 )
         {
         size = strlen(&context->line[6]);
         if ( (string = get_string (context, &context->line[6], &i1_str, &i2_str, &size, 1)) != NULL )
            {
	      context->zlabel = xmalloc(size + 1);
            strcpy(context->zlabel, string);
            }
         }

      else if ( strncmp(context->line, "title", 5) == 0 )
         {
         size = strlen(&context->line[5]);
         if ( (string = get_string (context, &context->line[5], &i1_str, &i2_str, &size, 1)) != NULL )
            {
            context->title = xmalloc(size + 1);
            strcpy(context->title, string);
            }
         }

      else if ( strncmp(context->line, "bin_width", 9) == 0 )
         {
         ibinwidth++;
         if ( ibinwidth <= nplots )
            if ( sscanf(&context->line[9], "%lf", &context->bin_widths[ibinwidth-1]) != 1 )
               {
               g_set_error_literal (&context->err, context->domain, 0, error_str[7]);
               longjmp (context->finish, 1);
               }
         }

      else if ( strncmp(context->line, "bin_value", 9) == 0 )
         {
         ibinvalue++;
         if ( ibinvalue <= nplots )
            {
            size = strlen(&context->line[9]);
            if ( (string = get_string (context, &context->line[9], &i1_str, &i2_str, &size, 0)) != NULL )
               {
               strncpy(&context->bin_values[index_bin_values], string, 8);
               index_bin_values = index_bin_values + 9;
               }
            }
         }

      else if ( strncmp(context->line, "bin_ref", 7) == 0 )
         {
         ibinref++;
         if ( ibinref <= nplots )
            {
            size = strlen(&context->line[7]);
            if ( (string = get_string (context, &context->line[7], &i1_str, &i2_str, &size, 0)) != NULL )
               {
               strncpy(&context->bin_refs[index_bin_refs], string, 8);
               index_bin_refs = index_bin_refs + 9;
               }
            }
         }

      else if ( strncmp(context->line, "ninterp", 7) == 0 )
         {
         ininterp++;
         if ( ininterp <= nplots )
            if ( sscanf(&context->line[7], "%d", &context->ninterp[ininterp-1]) != 1 )
               {
               g_set_error_literal (&context->err, context->domain, 0, error_str[8]);
               longjmp (context->finish, 1);
               }
         }

      else if ( strncmp(context->line, "contours", 8) == 0 )
         {
         if ( sscanf(&context->line[8], "%d", &context->ncontours) != 1 )
            {
            g_set_error_literal (&context->err, context->domain, 0, error_str[9]);
            longjmp (context->finish, 1);
            }
         }

      else if ( strncmp(context->line, "contour_color", 13) == 0 )
         {
         icontourcolor++;
         if ( icontourcolor <= nplots )
            {
            if ( sscanf(&context->line[13], " 0x%x", (unsigned int *) &context->contourcolors[icontourcolor-1]) != 1 &&
                 sscanf(&context->line[13], " 0X%x", (unsigned int *) &context->contourcolors[icontourcolor-1]) != 1 )
               {
               if ( sscanf(&context->line[13], " %c", &character) == 1 &&
                    (pchar = strchr(color_string, character)) != NULL )
                  {
                  index = pchar - &color_string[0];                     /* get index to color character */
                  context->contourcolors[icontourcolor-1] = context->color_rgba[index];   /* set specified color */
                  }
               else
                  {
                  g_set_error_literal (&context->err, context->domain, 0, error_str[10]);
                  longjmp (context->finish, 1);
                  }
               }
            }
         }

      else if ( strncmp(context->line, "mesh_color", 10) == 0 )
         {
         imeshcolor++;
         if ( imeshcolor <= nplots )
            {
            if ( sscanf(&context->line[10], " 0x%x", (unsigned int *) &context->meshcolors[imeshcolor-1]) != 1 &&
                 sscanf(&context->line[10], " 0X%x", (unsigned int *) &context->meshcolors[imeshcolor-1]) != 1 )
               {
               if ( sscanf(&context->line[10], " %c", &character) == 1 &&
                    (pchar = strchr(color_string, character)) != NULL )
                  {
                  index = pchar - &color_string[0];               /* get index to color character */
                  context->meshcolors[imeshcolor-1] = context->color_rgba[index];   /* set specified color */
                  }
               else
                  {
                  g_set_error_literal (&context->err, context->domain, 0, error_str[11]);
                  longjmp (context->finish, 1);
                  }
               }
            }
         }

      else if ( strncmp(context->line, "stems", 5) == 0 )
         {
         istemflag++;
         if ( istemflag <= nplots )
            {
            if ( sscanf(&context->line[5], "%lf", &context->stemvalues[istemflag-1]) == 1 )
               {
               strcpy(&context->stemflags[index_stemflags], "num");
               if ( strcmp(context->plot_param.axis_type, "semilogy") == 0 ||
                    strcmp(context->plot_param.axis_type, "loglog")   == 0 )
                  {
                  if ( context->stemvalues[istemflag-1] != 0.0 )
                     context->stemvalues[istemflag-1] = log10(fabs(context->stemvalues[istemflag-1]));
                  else
                     context->stemvalues[istemflag-1] = log10(DBL_MIN);
                  }
               index_stemflags = index_stemflags + 4;
               }
            else
               {
               size = strlen(&context->line[5]);
               if ( (string = get_string (context, &context->line[5], &i1_str, &i2_str, &size, 0)) != NULL )
                  {
                  strncpy(&context->stemflags[index_stemflags], string, 3);
                  index_stemflags = index_stemflags + 4;
                  }
               }
            }
         }

      else if ( strncmp(context->line, "date_time", 9) == 0 )
         {
         size = strlen(&context->line[9]);
         if ( (string = get_string (context, &context->line[9], &i1_str, &i2_str, &size, 0)) != NULL )
            strncpy(&context->plot_param.date_time_anchor[0], string, 9);
         }

      else if ( strncmp(context->line, "save_close", 10) == 0 )
         {
         size = strlen(&context->line[10]);
         if ( (string = get_string (context, &context->line[10], &i1_str, &i2_str, &size, 0)) != NULL )
            {
            gse_user_interface.save_filename = xmalloc(size + 1);
            strcpy(gse_user_interface.save_filename, string);
            gse_user_interface.close_flag = 1;
            }
         }

      else if ( strncmp(context->line, "save", 4) == 0 )
         {
         size = strlen(&context->line[4]);
         if ( (string = get_string (context, &context->line[4], &i1_str, &i2_str, &size, 0)) != NULL )
            {
            gse_user_interface.save_filename = xmalloc(size + 1);
            strcpy(gse_user_interface.save_filename, string);
            }
         }

      else if ( strncmp(context->line, "window_size", 11) == 0 )
         {
         if ( sscanf(&context->line[11], "%d %d", &context->window_data.width, &context->window_data.height ) != 2 )
            {
            g_set_error_literal (&context->err, context->domain, 0, error_str[12]);
            longjmp (context->finish, 1);
            }
         }

      else if ( strncmp(context->line, "plot_box", 8) == 0 )
         {
         size = strlen(&context->line[8]);
         if ( (string = get_string (context, &context->line[8], &i1_str, &i2_str, &size, 0)) != NULL )
            strncpy(&context->plot_param.plot_box[0], string, 3);
         }

      else if ( strncmp(context->line, "x_tick_marks", 12) == 0 )
         {
         size = strlen(&context->line[12]);
         if ( (string = get_string (context, &context->line[12], &i1_str, &i2_str, &size, 0)) != NULL )
            strncpy(&context->plot_param.x_tick_marks[0], string, 3);
         }

      else if ( strncmp(context->line, "y_tick_marks", 12) == 0 )
         {
         size = strlen(&context->line[12]);
         if ( (string = get_string (context, &context->line[12], &i1_str, &i2_str, &size, 0)) != NULL )
            strncpy(&context->plot_param.y_tick_marks[0], string, 3);
         }

      else if ( strncmp(context->line, "z_tick_marks", 12) == 0 )
         {
         size = strlen(&context->line[12]);
         if ( (string = get_string (context, &context->line[12], &i1_str, &i2_str, &size, 0)) != NULL )
            strncpy(&context->plot_param.z_tick_marks[0], string, 3);
         }

      else if ( strncmp(context->line, "x_tick_labels", 13) == 0 )
         {
         size = strlen(&context->line[13]);
         if ( (string = get_string (context, &context->line[13], &i1_str, &i2_str, &size, 0)) != NULL )
            strncpy(&context->plot_param.x_tick_labels[0], string, 3);
         }

      else if ( strncmp(context->line, "y_tick_labels", 13) == 0 )
         {
         size = strlen(&context->line[13]);
         if ( (string = get_string (context, &context->line[13], &i1_str, &i2_str, &size, 0)) != NULL )
            strncpy(&context->plot_param.y_tick_labels[0], string, 3);
         }

      else if ( strncmp(context->line, "z_tick_labels", 13) == 0 )
         {
         size = strlen(&context->line[13]);
         if ( (string = get_string (context, &context->line[13], &i1_str, &i2_str, &size, 0)) != NULL )
            strncpy(&context->plot_param.z_tick_labels[0], string, 3);
         }

      else if ( strncmp(context->line, "font_name", 9) == 0 )
         {
         size = strlen(&context->line[9]);
         if ( (string = get_string (context, &context->line[9], &i1_str, &i2_str, &size, 0)) != NULL )
            {
            free(context->font_name);
            context->font_name = xmalloc(size + 1);
            strcpy(context->font_name, string);
            }
         }

      else if ( strncmp(context->line, "font_size_date_time", 19) == 0 )
         {
         if ( sscanf(&context->line[19], "%lf", &context->font_size_date_time) != 1 )
            {
            g_set_error_literal (&context->err, context->domain, 0, error_str[13]);
            longjmp (context->finish, 1);
            }
         }

      else if ( strncmp(context->line, "font_size_legend", 16) == 0 )
         {
         if ( sscanf(&context->line[16], "%lf", &context->font_size_legend) != 1 )
            {
            g_set_error_literal (&context->err, context->domain, 0, error_str[14]);
            longjmp (context->finish, 1);
            }
         }

      else if ( strncmp(context->line, "font_size_text", 14) == 0 )
         {
         if ( sscanf(&context->line[14], "%lf", &context->font_size_text) != 1 )
            {
            g_set_error_literal (&context->err, context->domain, 0, error_str[15]);
            longjmp (context->finish, 1);
            }
         }

      else if ( strncmp(context->line, "font_size_tick_labels", 21) == 0 )
         {
         if ( sscanf(&context->line[21], "%lf", &context->font_size_tick_labels) != 1 )
            {
            g_set_error_literal (&context->err, context->domain, 0, error_str[16]);
            longjmp (context->finish, 1);
            }
         }

      else if ( strncmp(context->line, "font_size_axis_labels", 21) == 0 )
         {
         if ( sscanf(&context->line[21], "%lf", &context->font_size_axis_labels) != 1 )
            {
            g_set_error_literal (&context->err, context->domain, 0, error_str[17]);
            longjmp (context->finish, 1);
            }
         }

      else if ( strncmp(context->line, "font_size_title", 15) == 0 )
         {
         if ( sscanf(&context->line[15], "%lf", &context->font_size_title) != 1 )
            {
            g_set_error_literal (&context->err, context->domain, 0, error_str[18]);
            longjmp (context->finish, 1);
            }
         }

      else if ( strncmp(context->line, "#####", 5) == 0 )
         break;
      }

   fclose(fptr);


   /* Modify data for logarithmic axes */
   if ( strcmp(context->plot_param.axis_type, "semilogx") == 0 )
      {
      for ( i=1; i<=2; i++ )
         if ( context->axis_limits[i-1] == 1 )
            {
            if ( context->plot_param.axis_limits[i-1] <= 0.0 )
               {
               g_set_error_literal (&context->err, context->domain, 0, error_str[19]);
               longjmp (context->finish, 1);
               }
            context->plot_param.axis_limits[i-1] = log10(fabs(context->plot_param.axis_limits[i-1]));
            }
      }

   else if ( strcmp(context->plot_param.axis_type, "semilogy") == 0 )
      {
      for ( i=3; i<=4; i++ )
         if ( context->axis_limits[i-1] == 1 )
            {
            if ( context->plot_param.axis_limits[i-1] <= 0.0 )
               {
               g_set_error_literal (&context->err, context->domain, 0, error_str[20]);
               longjmp (context->finish, 1);
               }
            context->plot_param.axis_limits[i-1] = log10(fabs(context->plot_param.axis_limits[i-1]));
            }
      }

   else if ( strcmp(context->plot_param.axis_type, "loglog") == 0 )
      {
      for ( i=1; i<=4; i++ )
         if ( context->axis_limits[i-1] == 1 )
            {
            if ( context->plot_param.axis_limits[i-1] <= 0.0 )
               {
               g_set_error_literal (&context->err, context->domain, 0, error_str[21]);
               longjmp (context->finish, 1);
               }
            context->plot_param.axis_limits[i-1] = log10(fabs(context->plot_param.axis_limits[i-1]));
            }
      }


   /* Set font family */
   pango_font_description_set_family(context->font_date_time,   context->font_name);
   pango_font_description_set_family(context->font_legend,      context->font_name);
   pango_font_description_set_family(context->font_text,        context->font_name);
   pango_font_description_set_family(context->font_tick_labels, context->font_name);
   pango_font_description_set_family(context->font_axis_labels, context->font_name);
   pango_font_description_set_family(context->font_title,       context->font_name);


   /* Set font sizes */
   pango_font_description_set_absolute_size(context->font_date_time,   context->font_size_date_time*PANGO_SCALE);
   pango_font_description_set_absolute_size(context->font_legend,      context->font_size_legend*PANGO_SCALE);
   pango_font_description_set_absolute_size(context->font_text,        context->font_size_text*PANGO_SCALE);
   pango_font_description_set_absolute_size(context->font_tick_labels, context->font_size_tick_labels*PANGO_SCALE);
   pango_font_description_set_absolute_size(context->font_axis_labels, context->font_size_axis_labels*PANGO_SCALE);
   pango_font_description_set_absolute_size(context->font_title,       context->font_size_title*PANGO_SCALE);

   return;
   }

