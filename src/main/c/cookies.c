// cookies.c

#include "cookies.h"

// Function to create directories recursively
void create_directories(const char *path) {
    char *temp_path = strdup(path);
    char *dir = strtok(temp_path, "/");
    char full_path[1024] = "/";

    while (dir != NULL) {
        strcat(full_path, dir);
        strcat(full_path, "/");

        // Create the directory
        if (mkdir(full_path, 0700) && errno != EEXIST) {
            perror("mkdir");
            free(temp_path);
            return;
        }
        dir = strtok(NULL, "/");
    }

    free(temp_path);
}

// Function to initialize cookie storage
void initialize_cookie_storage(char *full_storage_path) {
    const char *home = getenv("HOME");
    if (home == NULL) {
        fprintf(stderr, "HOME environment variable not set.\n");
        return;
    }

    // Ensure the full_storage_path is large enough
    snprintf(full_storage_path, 1024, "%s/%s", home, PERSISTENCE_STORAGE_PATH);
    create_directories(full_storage_path);
}

// Test function
void test_cookie_storage(char *full_storage_path) {
    initialize_cookie_storage(full_storage_path);
    printf("Cookie storage initialized at: %s\n", full_storage_path);
}


void add_cookie(WebKitWebContext *web_context) {
    char full_storage_path[1024];
    char cookie_path[1039];

    test_cookie_storage(full_storage_path);
    snprintf(cookie_path, 1039, "%s/cookies.sqlite", full_storage_path);

    // Get the cookie manager
    WebKitCookieManager *cookie_manager = webkit_web_context_get_cookie_manager(web_context);

    // Set persistent storage for cookies
    webkit_cookie_manager_set_persistent_storage(
        cookie_manager,
        cookie_path,
        WEBKIT_COOKIE_PERSISTENT_STORAGE_SQLITE
    );
}
