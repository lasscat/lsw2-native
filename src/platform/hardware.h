#ifndef LSW2_NATIVE_HARDWARE_H
#define LSW2_NATIVE_HARDWARE_H

#include "ds_types.h"

enum {
    DS_SCREEN_WIDTH = 256,
    DS_SCREEN_HEIGHT = 192,
    DS_SCREEN_PIXELS = DS_SCREEN_WIDTH * DS_SCREEN_HEIGHT,
    DS_ARM_CLOCK = 33513982,
    DS_AUDIO_RATE = 32768
};

static inline u16 read_le16(const u8 *p) {
    return (u16)((u16)p[0] | (u16)p[1] << 8);
}

void ds_ppu_remap_vram(void);
const u8 *ds_ppu_tex_slot(int slot);
const u8 *ds_ppu_texpal_slot(int slot);
void ds_ppu_render(u32 *top, u32 *bottom);

void ds_gx_init(void);
void ds_gx_write(u32 reg, u32 value);
void ds_gx_fifo_word(u32 value);
void ds_gx_update_status(void);
void ds_gx_begin_frame(void);
const u32 *ds_gx_render(void);

void ds_audio_advance(u32 cycles);
void ds_audio_flush(void);

void ds_platform_hardware_init(u32 frame_limit);
u32 ds_platform_frame(void);

#endif
