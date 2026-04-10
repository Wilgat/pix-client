#include "menu_exit.h"

void on_exit_menu_item_activate(GtkMenuItem *menu_item, gpointer user_data) {
    gtk_main_quit();
}
