struct gse_ctx;
double   DrawTickLabels (struct gse_ctx *context, char *axis_type,
                          double x1_screen, double y1_screen, double x2_screen, double y2_screen,
                          int nticks, double *tick_values, double offset1, double offset2,
                          double xoffset, double yoffset, int anchor );

