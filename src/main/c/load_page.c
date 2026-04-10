#include "load_page.h"

void load_page(WebKitWebView *web_view, const gchar *uri) {
    webkit_web_view_load_uri(web_view, uri);
}