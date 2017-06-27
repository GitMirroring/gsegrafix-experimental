#include <gtk/gtk.h>

struct gse_ctx;

void     ViewAxesHandler (struct gse_ctx *context);
void     ViewRotateHandler (struct gse_ctx *context);
void     ViewLabelHandler ( void );
void     ViewLabelCallback ( int inc );
void     ViewCoordsDisplayHandler ( void );
void     ViewCoordsDisplayCallback ( int inc );

