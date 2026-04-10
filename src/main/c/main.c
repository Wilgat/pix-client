#include <gtk/gtk.h>
#include <webkit2/webkit2.h>
#include "cookies.h"            /* add_cookie() */
#include "dialog_version.h"     /* on_show_version_activate() */
#include "load_page.h"          /* define load_page() */
#include "menu_exit.h"          /* on_exit_menu_item_activate() */
#include "url_bar_pix.h"            /* on_go_button_clicked() */
                                /* on_url_changed() */
                                /* on_load_changed() */
                                /* add_url_bar() */
#include "menu_bookmark_pix.h"   /* on_menu_item_clicked() */
                                /* add_bookmark_menu_yt() */
#include "project.h"

int main(int argc, char *argv[]) {
    gtk_init(&argc, &argv);

    GtkWidget *window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), PROJECT_NAME);
    gtk_window_set_default_size(GTK_WINDOW(window), 800, 600);

    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    // Create a WebKitWebContext for persistent storage
    WebKitWebContext *web_context = webkit_web_context_new();

    // Add cookies
    add_cookie(web_context);

    // Create a WebKitWebView with the web context
    WebKitWebView *web_view = WEBKIT_WEB_VIEW(webkit_web_view_new_with_context(web_context));

    // Load the initial URI
    load_page(web_view, START_PAGE);

    // Use add_url_bar() to render and setup the URL bar
    UrlBar url_bar = add_url_bar(web_view); // Get both url_box and url_entry

    // Create a menu bar
    GtkWidget *menu_bar = gtk_menu_bar_new();

    // Create the "File" menu
    GtkWidget *file_menu = gtk_menu_new();
    GtkWidget *exit_menu_item = gtk_menu_item_new_with_label("Exit");
    g_signal_connect(exit_menu_item, "activate", G_CALLBACK(on_exit_menu_item_activate), NULL);
    
    // Use add_bookmark_menu_yt() to create the bookmark menu
    GtkWidget *bookmark_menu_item = add_bookmark_menu_yt(url_bar.url_entry);
    
    // Add the bookmark menu and exit item to the file menu
    gtk_menu_shell_append(GTK_MENU_SHELL(file_menu), bookmark_menu_item);
    gtk_menu_shell_append(GTK_MENU_SHELL(file_menu), exit_menu_item);

    // Create a menu item for the file menu
    GtkWidget *file_menu_item = gtk_menu_item_new_with_label("File");
    gtk_menu_item_set_submenu(GTK_MENU_ITEM(file_menu_item), file_menu);

    // Create the "About" menu
    GtkWidget *about_menu = gtk_menu_new();
    GtkWidget *show_version_menu_item = gtk_menu_item_new_with_label("Show Version");
    g_signal_connect(show_version_menu_item, "activate", G_CALLBACK(on_show_version_activate), window);

    // Add the "Show Version" item to the "About" menu
    gtk_menu_shell_append(GTK_MENU_SHELL(about_menu), show_version_menu_item);

    // Create a menu item for the about menu
    GtkWidget *about_menu_item = gtk_menu_item_new_with_label("About");
    gtk_menu_item_set_submenu(GTK_MENU_ITEM(about_menu_item), about_menu);

    // Add the file menu and about menu to the menu bar
    gtk_menu_shell_append(GTK_MENU_SHELL(menu_bar), file_menu_item);
    gtk_menu_shell_append(GTK_MENU_SHELL(menu_bar), about_menu_item);

    // Create a vertical box to hold the menu bar, URL box, and web view
    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_box_pack_start(GTK_BOX(vbox), menu_bar, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(vbox), url_bar.url_box, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(vbox), GTK_WIDGET(web_view), TRUE, TRUE, 0);

    // Add the vbox to the window
    gtk_container_add(GTK_CONTAINER(window), vbox);

    gtk_widget_show_all(window);
    gtk_main();

    return 0;
}