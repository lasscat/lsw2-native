#ifndef LSW2_NATIVE_TEXTURE_PACK_H
#define LSW2_NATIVE_TEXTURE_PACK_H

#include <stdbool.h>
#include "ds_types.h"

void ds_texture_pack_open(const char *directory, bool log_keys);
void ds_texture_pack_close(void);
bool ds_texture_pack_active(void);

u64 ds_texture_key(const u32 *pixels, u32 width, u32 height);
const u32 *ds_texture_replacement(const u32 *original, u32 width, u32 height, u32 *scale);

#endif
