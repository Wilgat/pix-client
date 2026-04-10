// url_bar.h
#ifndef URL_BAR_PIX_H
#define URL_BAR_PIX_H

#include <gtk/gtk.h>
#include <webkit2/webkit2.h>
#include "load_page.h"
#include "project.h"

typedef struct {
    GtkWidget *url_box;
    GtkEntry *url_entry;
} UrlBar;

void on_load_changed(WebKitWebView *web_view, WebKitLoadEvent load_event, gpointer user_data);
void on_go_button_clicked(GtkButton *button, gpointer user_data);
void on_url_changed(GtkEntry *entry, gpointer user_data);
UrlBar add_url_bar(WebKitWebView *web_view);

#endif //URL_BAR_H