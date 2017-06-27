/* Dialogs.c */
#include <gtk/gtk.h>
void     RequestDialog ( const char *prompt_str, const char *text_str, void (*callback) (GtkEntry *entry_box, gpointer), gpointer);
void     ErrorDialog ( const char *message_str );
void     MessageDialog ( const char *message_str );
void     QuestionDialog ( const char *question_str, void (*callback) );

