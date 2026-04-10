// menu_bookmark.h
#ifndef MENU_BOOKMARK_PIX_H
#define MENU_BOOKMARK_PIX_H

#include <gtk/gtk.h>
#include <webkit2/webkit2.h>
#include "project.h"
#include "load_page.h"

void on_menu_item_clicked(GtkMenuItem *menu_item, gpointer user_data);
GtkWidget* add_bookmark_menu_yt(GtkEntry *url_entry);

#endif