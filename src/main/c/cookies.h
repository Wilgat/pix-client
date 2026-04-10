// cookies.h
#ifndef COOKIES_H
#define COOKIES_H

#include <stdio.h>
#include <webkit2/webkit2.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include <errno.h> // Include errno for error handling
#include "project.h"

void create_directories(const char *path);
void initialize_cookie_storage(char* full_storage_path);
void test_cookie_storage(char* full_storage_path);
void add_cookie(WebKitWebContext *web_context);

//Fix compiler complain:
char* strdup(const char* path);

#endif // COOKIES_H