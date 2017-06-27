#include <gtk/gtk.h>
struct gse_ctx;

/* FileMenu.c */
void     FileSaveAsHandler (struct gse_ctx *context);
void     FileOK ( GtkWidget *file_chooser, struct gse_ctx * );
void     FilePrintHandler (struct gse_ctx *context);
void     FileCloseHandler ( void );
void     FreeMemory ( void );
void     FilePrintPreviewHandler (struct gse_ctx *a_context);
