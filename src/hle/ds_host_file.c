#define _XOPEN_SOURCE 700

#include "ds_host_file.h"

#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

char *ds_host_absolute_path(const char *path) {
    return realpath(path, NULL);
}

char *ds_host_join_path(const char *directory, const char *name) {
    size_t length = strlen(directory);
    bool separator = length && directory[length - 1] != '/';
    size_t capacity = length + strlen(name) + (separator ? 2 : 1);
    char *path = malloc(capacity);
    if (path) snprintf(path, capacity, "%s%s%s", directory, separator ? "/" : "", name);
    return path;
}

static bool ensure_dir_exact(const char *path) {
    struct stat info;
    if (mkdir(path, 0755) == 0) return true;
    return errno == EEXIST && stat(path, &info) == 0 && S_ISDIR(info.st_mode);
}

static bool create_parents(char *path) {
    for (char *p = path; *p; p++) {
        if (*p != '/' || p == path || p[-1] == '/') continue;
        *p = '\0';
        bool exists = ensure_dir_exact(path);
        *p = '/';
        if (!exists) return false;
    }
    return true;
}

bool ds_host_ensure_dir(const char *path) {
    if (!path || !*path) return false;
    size_t len = strlen(path);
    char *copy = malloc(len + 1u);
    if (!copy) return false;
    memcpy(copy, path, len + 1u);
    while (len > 1u && copy[len - 1u] == '/') {
        copy[--len] = '\0';
    }
    bool ok = create_parents(copy) && ensure_dir_exact(copy);
    free(copy);
    return ok;
}

static void sync_parent(char *path) {
    char *separator = strrchr(path, '/');
    if (separator) separator[separator == path ? 1 : 0] = '\0';
    int directory = open(separator ? path : ".", O_RDONLY);
    if (directory >= 0) {
        (void)fsync(directory);
        close(directory);
    }
}

bool ds_host_write_atomic(const char *path, const void *data, size_t size) {
    char *temporary = malloc(strlen(path) + sizeof ".tmp.XXXXXX");
    if (!temporary) return false;
    strcpy(temporary, path);
    bool ok = create_parents(temporary);
    strcat(temporary, ".tmp.XXXXXX");
    int fd = ok ? mkstemp(temporary) : -1;
    FILE *file = fd >= 0 ? fdopen(fd, "wb") : NULL;
    if (file) {
        ok = fwrite(data, 1, size, file) == size && fflush(file) == 0 && fsync(fd) == 0;
        if (fclose(file) != 0) ok = false;
        if (ok) ok = rename(temporary, path) == 0;
    } else {
        if (fd >= 0) close(fd);
        ok = false;
    }
    if (ok) sync_parent(temporary);
    else if (fd >= 0) unlink(temporary);
    free(temporary);
    return ok;
}
