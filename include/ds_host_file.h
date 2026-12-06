#ifndef LSW2_NATIVE_DS_HOST_FILE_H
#define LSW2_NATIVE_DS_HOST_FILE_H

#include <stdbool.h>
#include <stddef.h>

/* Host paths are UTF-8. Returned strings are owned by the caller. */
char *ds_host_absolute_path(const char *path);
char *ds_host_join_path(const char *directory, const char *name);
bool ds_host_ensure_dir(const char *path);
bool ds_host_write_atomic(const char *path, const void *data, size_t size);

#endif
