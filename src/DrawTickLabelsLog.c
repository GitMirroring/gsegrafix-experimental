/*******************************************************************************
*
* DrawTickLabelsLog.c
*
* Draws tick-mark labels for logarithmic axes of two-dimensional plots.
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

#include "DrawTickLabelsLog.h"
#include "DrawTickLabels.h"

#include <math.h>
#include "gsegraf.h"


void DrawTickLabelsLog ( void )
   {
   /* Declare variables */
   double x1_box, x2_box, y1_box, y2_box;


   /* Check plot_box parameter */
   if ( strcmp(gse_context.p_plot_param->plot_box, "off") == 0 )
      return;


   /* Check axis_type parameter */
   if ( strcmp(gse_context.p_plot_param->axis_type, "linear") == 0 )
      return;


   /* Specify plot box minimum and maximum values */
   x1_box = gse_context.p_plot_box_data->xmin;
   x2_box = gse_context.p_plot_box_data->xmax;
   y1_box = gse_context.p_plot_box_data->ymin;
   y2_box = gse_context.p_plot_box_data->ymax;


   /* Draw x-axis tick-mark labels */
   if ( strcmp(gse_context.p_plot_param->x_tick_marks, "on")  == 0 &&
        strcmp(gse_context.p_plot_param->x_tick_labels, "on") == 0 &&
        (strcmp(gse_context.p_plot_param->axis_type, "semilogx") == 0 ||
         strcmp(gse_context.p_plot_param->axis_type, "loglog") == 0) )
      {
	DrawTickLabels(&gse_context, "log",
                     x1_box, y2_box, x2_box, y2_box,
                     gse_context.p_ticklabels->nxvalues, &gse_context.p_ticklabels->xvalues[0],
                     gse_context.p_ticklabels->xoffset1, gse_context.p_ticklabels->xoffset2,
                     0.0, 8.0, GTK_ANCHOR_NORTH);
      }


   /* Draw y-axis tick-mark labels */
   if ( strcmp(gse_context.p_plot_param->y_tick_marks, "on")  == 0 &&
        strcmp(gse_context.p_plot_param->y_tick_labels, "on") == 0 &&
        (strcmp(gse_context.p_plot_param->axis_type, "semilogy") == 0 ||
         strcmp(gse_context.p_plot_param->axis_type, "loglog") == 0) )
      {
	gse_context.width_ytick_labels = DrawTickLabels(&gse_context, "log",
                                          x1_box, y2_box, x1_box, y1_box,
                                          gse_context.p_ticklabels->nyvalues, &gse_context.p_ticklabels->yvalues[0],
                                          gse_context.p_ticklabels->yoffset1, gse_context.p_ticklabels->yoffset2,
                                          -8.0, 0.0, GTK_ANCHOR_EAST);
      }

   return;
   }
