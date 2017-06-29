#include <glib.h>
#include <gnome.h>

struct gse_ctx;
/* DrawSymbols.c */
void     DrawLine (struct gse_ctx *, GnomeCanvasPoints *points, int n_points, guint32 fill_color_rgba, unsigned int line_width );
void     DrawDashedLine (struct gse_ctx *, GnomeCanvasPoints *points, guint32 fill_color_rgba, unsigned int line_width );
void     DrawDottedLine (struct gse_ctx *, GnomeCanvasPoints *points, guint32 fill_color_rgba, unsigned int size );
void     DrawCircle (struct gse_ctx *, double x, double y, guint32 fill_color_rgba, guint32 outline_color_rgba, unsigned int size );
void     DrawTriangle (struct gse_ctx *, double x, double y, guint32 fill_color_rgba, guint32 outline_color_rgba, unsigned int size );
void     DrawSquare (struct gse_ctx *, double x, double y, guint32 fill_color_rgba, guint32 outline_color_rgba, unsigned int size );
void     DrawDiamond (struct gse_ctx *, double x, double y, guint32 fill_color_rgba, guint32 outline_color_rgba, unsigned int size );
void     DrawPentagon (struct gse_ctx *, double x, double y, guint32 fill_color_rgba, guint32 outline_color_rgba, unsigned int size );
void     DrawHexagon (struct gse_ctx *, double x, double y, guint32 fill_color_rgba, guint32 outline_color_rgba, unsigned int size );
void     DrawPlus (struct gse_ctx *, double x, double y, guint32 fill_color_rgba, unsigned int size );
void     DrawX (struct gse_ctx *,  double x, double y, guint32 fill_color_rgba, unsigned int size );
void     DrawStar (struct gse_ctx *,  double x, double y, guint32 fill_color_rgba, unsigned int size );
void     DrawAsterisk (struct gse_ctx *,  double x, double y, guint32 fill_color_rgba, unsigned int size );
void     DrawBar (struct gse_ctx *,  double x1, double y1, double x2, double y2,
                   guint32 fill_color_rgba, guint32 outline_color_rgba );
void     DrawMesh (struct gse_ctx *,  double x1, double y1, double x2, double y2,
                    guint32 fill_color_rgba, guint32 outline_color_rgba, int flag );
void     DrawContour (struct gse_ctx *, double x1, double y1, double x2, double y2,
                       guint32 fill_color_rgba, guint32 outline_color_rgba, int flag );
void     DrawColorPlot (struct gse_ctx *, double x1, double y1, double x2, double y2 );

