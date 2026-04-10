#include "url_bar_pix.h"


void on_load_changed(WebKitWebView *web_view, WebKitLoadEvent load_event, gpointer user_data) {
    if (load_event == WEBKIT_LOAD_FINISHED) {
        // Get the URL from the web view and update the entry
        const gchar *url = webkit_web_view_get_uri(web_view);
        GtkEntry *entry = GTK_ENTRY(user_data);
        gtk_entry_set_text(entry, url);
    }
}

void on_go_button_clicked(GtkButton *button, gpointer user_data) {
    GtkEntry *entry = GTK_ENTRY(user_data);
    const gchar *url = gtk_entry_get_text(entry);
    
    // Retrieve the web view from the entry's user data
    WebKitWebView *web_view = g_object_get_data(G_OBJECT(entry), "web_view");
    if (WEBKIT_IS_WEB_VIEW(web_view)) {
        load_page(web_view, url);
    } else {
        g_warning("Invalid WebKitWebView.");
    }
}

void on_url_changed(GtkEntry *entry, gpointer user_data) {
    const gchar *url = gtk_entry_get_text(entry);
    g_object_set_data(G_OBJECT(entry), "current_url", (gpointer)url); // Cast to gpointer
}

UrlBar add_url_bar(WebKitWebView *web_view) {
    UrlBar url_bar;

    // Create URL entry and Go button
    url_bar.url_entry = GTK_ENTRY(gtk_entry_new());
    gtk_entry_set_text(url_bar.url_entry, START_PAGE);
    g_object_set_data(G_OBJECT(url_bar.url_entry), "web_view", web_view);

    // Create Go button
    GtkWidget *go_button = gtk_button_new_with_label("Go");
    g_signal_connect(go_button, "clicked", G_CALLBACK(on_go_button_clicked), url_bar.url_entry);

    // Connect the load changed signal to update the URL entry
    g_signal_connect(web_view, "load-changed", G_CALLBACK(on_load_changed), url_bar.url_entry);

    // Create a horizontal box for the URL entry and button
    url_bar.url_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    gtk_box_pack_start(GTK_BOX(url_bar.url_box), GTK_WIDGET(url_bar.url_entry), TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(url_bar.url_box), go_button, FALSE, FALSE, 0);

    return url_bar; // Return the UrlBar struct
}