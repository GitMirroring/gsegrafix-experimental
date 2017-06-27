#include <glib.h>
/* PolarPlot.c */
void     PolarPlot ( void );
void     DrawLineSegmentsPolar ( int iplot, int index, int npts,
                                 double xorigin, double yorigin, double rmin, double rmax,
                                 double rscale, int linechar );


void     DrawDashedCircle ( double xorigin, double yorigin, double radius, guint32 fill_color_rgba );
void     DrawDottedCircle ( double xorigin, double yorigin, double radius, guint32 fill_color_rgba );
