#ifndef GSEGRAFIX_H
#define GSEGRAFIX_H 1

struct gse_ctx;

struct target
{
  cairo_t *cr;
  int window_height;
  int window_width;
};

typedef void (*message_handler) (const char *message, void *aux);

struct data_parser * InitializePlot (struct gse_ctx *context, const char *filename,
				     message_handler msg, gpointer msg_aux);

void destroy_parser (struct data_parser *p);


void gse_context_destroy (struct gse_ctx *context);
struct gse_ctx *gse_context_create ();

void     DrawGraph (struct target *, struct gse_ctx *);

void get_box_from_coords (const struct gse_ctx *context, double width, double height, cairo_rectangle_t *rect);


#endif
