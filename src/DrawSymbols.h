#include <glib.h>
#include <gnome.h>

struct gse_ctx;
/* DrawSymbols.c */
void     DrawLine (struct gse_ctx *, GnomeCanvasPoints *points, guint32 fill_color_rgba, unsigned int line_width );
void     DrawDashedLine ( GnomeCanvasPoints *points, guint32 fill_color_rgba, unsigned int line_width );
void     DrawDottedLine ( GnomeCanvasPoints *points, guint32 fill_color_rgba, unsigned int size );
void     DrawCircle (struct gse_ctx *, double x, double y, guint32 fill_color_rgba, guint32 outline_color_rgba, unsigned int size );
void     DrawTriangle (struct gse_ctx *, double x, double y, guint32 fill_color_rgba, guint32 outline_color_rgba, unsigned int size );
void     DrawSquare (struct gse_ctx *, double x, double y, guint32 fill_color_rgba, guint32 outline_color_rgba, unsigned int size );
void     DrawDiamond (struct gse_ctx *, double x, double y, guint32 fill_color_rgba, guint32 outline_color_rgba, unsigned int size );
void     DrawPentagon (struct gse_ctx *, double x, double y, guint32 fill_color_rgba, guint32 outline_color_rgba, unsigned int size );
void     DrawHexagon ( double x, double y, guint32 fill_color_rgba, guint32 outline_color_rgba, unsigned int size );
void     DrawPlus ( double x, double y, guint32 fill_color_rgba, unsigned int size );
void     DrawX ( double x, double y, guint32 fill_color_rgba, unsigned int size );
void     DrawStar ( double x, double y, guint32 fill_color_rgba, unsigned int size );
void     DrawAsterisk ( double x, double y, guint32 fill_color_rgba, unsigned int size );
void     DrawBar ( double x1, double y1, double x2, double y2,
                   guint32 fill_color_rgba, guint32 outline_color_rgba );
void     DrawMesh ( double x1, double y1, double x2, double y2,
                    guint32 fill_color_rgba, guint32 outline_color_rgba, int flag );
void     DrawContour ( double x1, double y1, double x2, double y2,
                       guint32 fill_color_rgba, guint32 outline_color_rgba, int flag );
void     DrawColorPlot ( double x1, double y1, double x2, double y2 );

