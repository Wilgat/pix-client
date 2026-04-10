# Basic Steps to Build pix-client

This guide provides the simplest way to set up and build **pix-client** — a lightweight GNOME desktop application that embeds a WebKit2 web view for Pixlr.

---

## 1. Create the Project Directory

```bash
mkdir -p pix-client/src/main/c
cd pix-client
```

---

## 2. Create `project.ini`

Create a file named `project.ini` in the project root with the following content:

```ini
PRJ=pix-client
SRC=src
BUILD=target
VERSION=1.0
AUTHOR=july.wong@gmail.com
REQUIRED_PACKAGES=build-essential libgtk-3-dev libwebkit2gtk-4.1-dev
AVOIDED_PACKAGES=
LIB_VERSIONS=gtk+-3.0 webkit2gtk-4.1
```

---

## 3. Write the Application Code

All source files should be placed in `src/main/c/`.

### `project.h`

```c
// project.h
#ifndef PROJECT_H
#define PROJECT_H

#define PROJECT_ID "pix-client"
#define PROJECT_NAME "pix Viewer(client)"
#define VERSION_MAJOR 1
#define VERSION_MINOR 0
#define VERSION_PATCH 1
#define START_PAGE "https://pixlr.com/express/"
#define CANTA_PAGE "https://pixlr.com/editor/"

// Define the persistence storage path relative to the home directory
#define PERSISTENCE_STORAGE_PATH ".app/" PROJECT_ID "/cookies"

#endif // PROJECT_H
```

### `cookies.h`

```c
// cookies.h
#ifndef COOKIES_H
#define COOKIES_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include <errno.h>

void create_directories(const char *path);
void initialize_cookie_storage(char* full_storage_path);
void test_cookie_storage(char* full_storage_path);
void add_cookie(WebKitWebContext *web_context);

#endif // COOKIES_H
```

### `cookies.c`

```c
// cookies.c
#include "cookies.h"
#include "project.h"

void create_directories(const char *path) {
    char *temp_path = strdup(path);
    char *dir = strtok(temp_path, "/");
    char full_path[1024] = "/";

    while (dir != NULL) {
        strcat(full_path, dir);
        strcat(full_path, "/");

        if (mkdir(full_path, 0700) && errno != EEXIST) {
            perror("mkdir");
            free(temp_path);
            return;
        }
        dir = strtok(NULL, "/");
    }

    free(temp_path);
}

void initialize_cookie_storage(char *full_storage_path) {
    const char *home = getenv("HOME");
    if (home == NULL) {
        fprintf(stderr, "HOME environment variable not set.\n");
        return;
    }

    snprintf(full_storage_path, 1024, "%s/%s", home, PERSISTENCE_STORAGE_PATH);
    create_directories(full_storage_path);
}

void test_cookie_storage(char *full_storage_path) {
    initialize_cookie_storage(full_storage_path);
    printf("Cookie storage initialized at: %s\n", full_storage_path);
}

void add_cookie(WebKitWebContext *web_context) {
    char full_storage_path[1024];
    char cookie_path[1039];

    test_cookie_storage(full_storage_path);
    snprintf(cookie_path, 1039, "%s/cookies.sqlite", full_storage_path);

    WebKitCookieManager *cookie_manager = webkit_web_context_get_cookie_manager(web_context);
    webkit_cookie_manager_set_persistent_storage(
        cookie_manager,
        cookie_path,
        WEBKIT_COOKIE_PERSISTENT_STORAGE_SQLITE
    );
}
```

> **Note**: The full project actually contains more modular files (`main.c`, `url_bar_pix.c`, `menu_bookmark_pix.c`, `dialog_version.c`, etc.). The above is a minimal version. For the complete source, refer to the actual files in `src/main/c/`.

---

## 4. Create the `build.sh` Script

Create `build.sh` in the project root:

```bash
#!/bin/bash

# Simple build script for pix-client

echo "=== pix-client Build Script ==="

# Install dependencies if needed
if ! dpkg -l | grep -q libwebkit2gtk-4.1-dev; then
    echo "Installing dependencies..."
    sudo apt update
    sudo apt install -y build-essential libgtk-3-dev libwebkit2gtk-4.1-dev
fi

# Clean previous build
rm -rf target

# Create output directory
mkdir -p target/debug

echo "Compiling pix-client..."

# Compile with all source files
gcc -std=c11 \
    src/main/c/*.c \
    -o target/debug/pix-client \
    `pkg-config --cflags --libs gtk+-3.0 webkit2gtk-4.1` \
    -I src/main/c

if [ -f target/debug/pix-client ]; then
    echo "Build successful!"
    echo "Run the application with: target/debug/pix-client"
    echo "Or use: ant run"
else
    echo "Build failed."
fi
```

Make it executable:

```bash
chmod +x build.sh
```

---

## 5. Build and Run the Application

```bash
# Build using the simple script
./build.sh

# Run the application
target/debug/pix-client

# Alternative: Use Ant (recommended for full features)
ant build
ant run
```

---

## 6. Available Commands

- `./build.sh`          → Simple direct build
- `ant build`           → Full Ant build (recommended)
- `ant run`             → Build (if needed) and run
- `ant clean`           → Clean all generated files
- `ant install`         → Install system dependencies

---

## Conclusion

You have now set up a basic GNOME application using GTK3 and WebKit2GTK that opens Pixlr with persistent cookie support.

For the full-featured version (with URL bar, bookmarks, menus, and version dialog), use the complete source files already present in `src/main/c/` and build with:

```bash
ant build
ant run
```

See also:
- `docs/ant-steps.md` — Detailed Ant build guide
- `docs/gnu-make-steps.md` — Using autotools
- `docs/gradle-steps.md` — Gradle build method
- `docs/build-methods.md` — Comparison of all build approaches

Enjoy developing with **pix-client**! 🎨
