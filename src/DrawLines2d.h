#include <glib.h>

struct gse_ctx;
void DrawLines2d (struct gse_ctx *context, int npts, double *x, double *y, double xmin, double xmax,
                   double ymin, double ymax, double xscale, double yscale,
		  guint32 color, unsigned int line_width, char *line_type );
