#include "menu_bookmark_pix.h"

void on_menu_item_clicked(GtkMenuItem *menu_item, gpointer user_data) {
    const gchar *url = user_data; // Get the URL from user data
    GtkEntry *entry = GTK_ENTRY(g_object_get_data(G_OBJECT(menu_item), "url_entry"));
    
    // Retrieve the web view from the entry's user data
    WebKitWebView *web_view = g_object_get_data(G_OBJECT(entry), "web_view");
    if (WEBKIT_IS_WEB_VIEW(web_view)) {
        load_page(web_view, url);
        
        // Update the URL entry with the new URL
        gtk_entry_set_text(entry, url);
    } else {
        g_warning("Invalid WebKitWebView.");
    }
}

GtkWidget* add_bookmark_menu_yt(GtkEntry *url_entry) {
    GtkWidget *bookmark_menu = gtk_menu_new();
    GtkWidget *start_menu_item = gtk_menu_item_new_with_label("Start Page");
    GtkWidget *canta_menu_item = gtk_menu_item_new_with_label("Canta Page");

    // Set user data for menu items
    g_object_set_data(G_OBJECT(start_menu_item), "url_entry", url_entry);
    g_object_set_data(G_OBJECT(canta_menu_item), "url_entry", url_entry);
    g_signal_connect_data(start_menu_item, "activate", G_CALLBACK(on_menu_item_clicked), (gpointer)START_PAGE, NULL, 0);
    g_signal_connect_data(canta_menu_item, "activate", G_CALLBACK(on_menu_item_clicked), (gpointer)CANTA_PAGE, NULL, 0);

    // Add menu items to the bookmark menu
    gtk_menu_shell_append(GTK_MENU_SHELL(bookmark_menu), start_menu_item);
    gtk_menu_shell_append(GTK_MENU_SHELL(bookmark_menu), canta_menu_item);

    // Create a menu item for the bookmark menu
    GtkWidget *bookmark_menu_item = gtk_menu_item_new_with_label("Bookmark");
    gtk_menu_item_set_submenu(GTK_MENU_ITEM(bookmark_menu_item), bookmark_menu);

    return bookmark_menu_item; // Return the menu item
}