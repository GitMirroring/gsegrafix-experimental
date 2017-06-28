/* PlotPoints3d.c */
struct gse_ctx;
void     PlotPoints3d (struct gse_ctx *, int iplot, int index, int npts );
void     DrawLineSegments3d ( int iplot, int index, int npts, double *origin, double *Ryz,
                              double xmin, double xmax, double ymin, double ymax, double zmin, double zmax,
                              double xscale, double yscale, double zscale, int linechar );

