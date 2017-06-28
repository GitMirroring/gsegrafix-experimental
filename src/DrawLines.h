#include <glib.h>

struct gse_ctx;
/* DrawLines.c */
void     DrawLinesPolar (struct gse_ctx *context, int npts, double *x, double *y, double xorigin, double yorigin,
                          double rmin, double rmax, double rscale,
                          guint32 color, unsigned int line_width, char *line_type );
void     DrawLines3d (struct gse_ctx *context, int npts, double *x, double *y, double *z, double *origin, double *Ryz,
                       double xmin, double xmax, double ymin, double ymax, double zmin, double zmax,
                       double xscale, double yscale, double zscale, guint32 color,
                       unsigned int line_width, char *line_type );
