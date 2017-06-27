#include <gtk/gtk.h>

struct gse_ctx;

void     ViewAxesHandler (struct gse_ctx *context);
void     ViewRotateHandler (struct gse_ctx *context);
void     ViewLabelHandler (struct gse_ctx *context);
void     ViewLabelCallback (struct gse_ctx *context, int inc);

void     ViewCoordsDisplayHandler (struct gse_ctx *context);
void     ViewCoordsDisplayCallback (struct gse_ctx *context, int inc);

