#include "dialog_version.h"

void on_show_version_activate(GtkMenuItem *menu_item, gpointer user_data) {
    // Create a dialog to show the version
    GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(user_data),
                                               GTK_DIALOG_DESTROY_WITH_PARENT,
                                               GTK_MESSAGE_INFO,
                                               GTK_BUTTONS_OK,
                                               "Version: %d.%d.%d",
                                               VERSION_MAJOR,
                                               VERSION_MINOR,
                                               VERSION_PATCH);
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
}