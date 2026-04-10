// load_page.h
#ifndef LOAD_PAGE_H
#define LOAD_PAGE_H

#include <gtk/gtk.h>
#include <webkit2/webkit2.h>

void load_page(WebKitWebView *web_view, const gchar *uri);

#endif // LOAD_PAGE_H