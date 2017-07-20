/* This is an experimental fork of GNU GSEGrafix.  It is NOT the original work
   which can be found at http://www.gnu.org/software/gsegrafix */

/*******************************************************************************
*
* DrawTickLabels2d.c
*
* Draws tick-mark labels for linear axes of two-dimensional plots.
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

#include "DrawTickLabels2d.h"
#include "DrawTickLabels.h"

#include <math.h>
#include "gsegraf.h"

#include <string.h> 


void
DrawTickLabels2d (struct gse_ctx *context)
{
  /* Check plot_box parameter */
  if ( strcmp(context->plot_param.plot_box, "off") == 0 )
    return;

  /* Get plot box minimum and maximum values */
  double x1_box = context->plot_box_data.xmin;
  double x2_box = context->plot_box_data.xmax;
  double y1_box = context->plot_box_data.ymin;
  double y2_box = context->plot_box_data.ymax;

  /* Draw x-axis tick-mark labels */
  if ( strcmp(context->plot_param.x_tick_marks, "on")  == 0 &&
       strcmp(context->plot_param.x_tick_labels, "on") == 0)

    {
      if (context->plot_param.axis_type == AXIS_linear ||
	  context->plot_param.axis_type == AXIS_semilogy)
	{
	  DrawTickLabels(context, "linear",
			 x1_box, y2_box, x2_box, y2_box,
			 context->xtick_labels.nvalues, &context->xtick_labels.values[0],
			 context->xtick_labels.offset1, context->xtick_labels.offset2,
			 0.0, 8.0, GSE_ANCHOR_NORTH);
	}

      if (context->plot_param.axis_type == AXIS_semilogx ||
	  context->plot_param.axis_type == AXIS_loglog)
	{
	  DrawTickLabels(context, "log",
			 x1_box, y2_box, x2_box, y2_box,
			 context->xtick_labels.nvalues, &context->xtick_labels.values[0],
			 context->xtick_labels.offset1, context->xtick_labels.offset2,
			 0.0, 8.0, GSE_ANCHOR_NORTH);
	}
    }

  /* Draw y-axis tick-mark labels */
  if ( strcmp(context->plot_param.y_tick_marks, "on")  == 0 &&
       strcmp(context->plot_param.y_tick_labels, "on") == 0)
    {
      if (context->plot_param.axis_type == AXIS_linear ||
	  context->plot_param.axis_type == AXIS_semilogx)
	{
	  context->width_ytick_labels = DrawTickLabels (context, "linear",
							x1_box, y2_box, x1_box, y1_box,
							context->ytick_labels.nvalues, &context->ytick_labels.values[0],
							context->ytick_labels.offset1, context->ytick_labels.offset2,
							-8.0, 0.0,
							GSE_ANCHOR_EAST);
	}
       

      if (context->plot_param.axis_type == AXIS_semilogy ||
	  context->plot_param.axis_type == AXIS_loglog)
	{
	  context->width_ytick_labels = DrawTickLabels(context, "log",
						       x1_box, y2_box, x1_box, y1_box,
						       context->ytick_labels.nvalues, &context->ytick_labels.values[0],
						       context->ytick_labels.offset1, context->ytick_labels.offset2,
						       -8.0, 0.0, GSE_ANCHOR_EAST);
	}
    }
}
