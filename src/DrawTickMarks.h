struct gse_ctx;
void     DrawTickMarks (struct gse_ctx *context, char *axis_type, int minor_ticks_flag, int center_flag,
                         double x1_screen, double y1_screen, double x2_screen, double y2_screen,
                         int nticks, double *tick_values, double offset1, double offset2,
                         double tick_angle );

