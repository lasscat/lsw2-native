#include "texture_pack.h"
#include "ds_host_file.h"

#include <errno.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { ENTRY_COUNT = 8192, PACK_BUDGET = 128 * 1024 * 1024 };

typedef struct {
    u64 key;
    u32 *pixels;
    u32 scale;
    bool seen;
} Entry;

static Entry entries[ENTRY_COUNT];
static size_t bytes_used;
static char *pack_dir;
static bool trace;

void ds_texture_pack_close(void) {
    for (size_t i = 0; i < ENTRY_COUNT; i++) free(entries[i].pixels);
    memset(entries, 0, sizeof entries);
    free(pack_dir);
    pack_dir = NULL;
    bytes_used = 0;
    trace = false;
}

void ds_texture_pack_open(const char *directory, bool log_keys) {
    ds_texture_pack_close();
    if (directory && *directory) {
        size_t length = strlen(directory) + 1;
        pack_dir = malloc(length);
        if (pack_dir) memcpy(pack_dir, directory, length);
        else fprintf(stderr, "lsw2-native: could not open texture pack\n");
    }
    trace = log_keys;
}

bool ds_texture_pack_active(void) {
    return pack_dir || trace;
}

static u64 hash_word(u64 hash, u32 word) {
    for (int byte = 0; byte < 4; byte++) {
        hash ^= word & 255u;
        hash *= UINT64_C(1099511628211);
        word >>= 8;
    }
    return hash;
}

u64 ds_texture_key(const u32 *pixels, u32 width, u32 height) {
    u64 hash = hash_word(hash_word(UINT64_C(14695981039346656037), width), height);
    for (size_t i = 0; i < (size_t)width * height; i++) hash = hash_word(hash, pixels[i]);
    return hash;
}

static u32 le32(const u8 *bytes) {
    return (u32)bytes[0] | (u32)bytes[1] << 8 | (u32)bytes[2] << 16 | (u32)bytes[3] << 24;
}

static void read_replacement(Entry *entry, u32 width, u32 height) {
    char name[sizeof "0123456789abcdef.rgba"];
    snprintf(name, sizeof name, "%016" PRIx64 ".rgba", entry->key);
    char *path = ds_host_join_path(pack_dir, name);
    if (!path) return;
    FILE *file = fopen(path, "rb");
    if (!file) {
        if (errno != ENOENT) fprintf(stderr, "lsw2-native: could not read texture %s\n", path);
        free(path);
        return;
    }
    u8 header[16];
    if (fread(header, 1, sizeof header, file) == sizeof header &&
        memcmp(header, "LSW2RGBA", 8) == 0) {
        u32 w = le32(header + 8), h = le32(header + 12);
        if (w && h && w <= 2048 && h <= 2048 && w % width == 0 && h % height == 0) {
            u32 scale = w / width;
            size_t bytes = (size_t)w * h * 4;
            if (scale == h / height && (scale == 1 || scale == 2 || scale == 4) &&
                bytes <= PACK_BUDGET - bytes_used) {
                u32 *pixels = malloc(bytes);
                if (pixels && fread(pixels, 1, bytes, file) == bytes && fgetc(file) == EOF &&
                    !ferror(file)) {
                    /* Assemble RGBA words explicitly, independent of byte order. */
                    const u8 *rgba = (const u8 *)pixels;
                    for (size_t i = 0; i < bytes / 4; i++) pixels[i] = le32(rgba + i * 4);
                    entry->pixels = pixels;
                    entry->scale = scale;
                    bytes_used += bytes;
                } else {
                    free(pixels);
                }
            }
        }
    }
    fclose(file);
    if (!entry->pixels) fprintf(stderr, "lsw2-native: ignored texture %s (invalid or over budget)\n", path);
    free(path);
}

const u32 *ds_texture_replacement(const u32 *original, u32 width, u32 height, u32 *scale) {
    *scale = 1;
    if (!ds_texture_pack_active()) return NULL;
    u64 key = ds_texture_key(original, width, height);
    size_t at = key & (ENTRY_COUNT - 1);
    for (size_t i = 0; i < ENTRY_COUNT; i++, at = (at + 1) & (ENTRY_COUNT - 1)) {
        Entry *entry = &entries[at];
        if (!entry->seen) {
            entry->seen = true;
            entry->key = key;
            entry->scale = 1;
            if (trace) fprintf(stderr, "texture %016" PRIx64 " %ux%u\n", key, width, height);
            if (pack_dir) read_replacement(entry, width, height);
        }
        if (entry->key == key) {
            *scale = entry->scale;
            return entry->pixels;
        }
    }
    return NULL;
}
