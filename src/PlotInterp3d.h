#include <glib.h>
struct gse_ctx;
void     PlotInterp3d (struct gse_ctx *, int iplot, int imesh,
                        double xmin, double ymin, double zmin, double zmax,
                        double xscale, double yscale, double zscale,
                        double *origin, double *Ryz, guint32 *fill_color,
                        double *xpoints, double *ypoints, double *zpoints );

