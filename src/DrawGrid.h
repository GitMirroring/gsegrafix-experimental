struct gse_ctx;
void     DrawGrid (struct gse_ctx *context, char *axis_type,
                    double x11_screen, double y11_screen, double x12_screen, double y12_screen,
                    double x21_screen, double y21_screen, int nticks, double *tick_values,
                    double offset1, double offset2 );
