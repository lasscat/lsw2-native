#ifndef LSW2_NATIVE_HARDWARE_H
#define LSW2_NATIVE_HARDWARE_H

#include "ds_types.h"

enum {
    DS_SCREEN_WIDTH = 256,
    DS_SCREEN_HEIGHT = 192,
    DS_WIDE_WIDTH = 342,
    DS_WIDE_MARGIN = (DS_WIDE_WIDTH - DS_SCREEN_WIDTH) / 2,
    DS_SCREEN_PIXELS = DS_SCREEN_WIDTH * DS_SCREEN_HEIGHT,
    DS_MAX_RENDER_SCALE = 4,
    DS_ARM_CLOCK = 33513982,
    DS_SCANLINE_CYCLES = 355 * 6,
    DS_FRAME_LINES = 263,
    DS_FRAME_CYCLES = DS_FRAME_LINES * DS_SCANLINE_CYCLES,
    DS_AUDIO_RATE = 32768,
    DS_AUDIO_BUFFER_FRAMES = 1024
};

static inline u16 read_le16(const u8 *p) {
    return (u16)((u16)p[0] | (u16)p[1] << 8);
}

void ds_ppu_remap_vram(void);
void ds_ppu_capture(void);
const u8 *ds_ppu_tex_slot(int slot);
const u8 *ds_ppu_texpal_slot(int slot);
void ds_ppu_render(u32 *top, u32 *bottom);
void ds_ppu_render_scaled(u32 *top, u32 *bottom, int scale, bool wide);

void ds_gx_init(void);
void ds_gx_write(u32 reg, u32 value);
void ds_gx_fifo_word(u32 value);
void ds_gx_update_status(void);
void ds_gx_begin_frame(void);
const u32 *ds_gx_render(void);
const u32 *ds_gx_render_view(bool wide);
bool ds_gx_wide_scene(void);
int ds_gx_scale(void);
bool ds_platform_set_render_mode(int scale, bool wide);
void ds_platform_release_render_buffers(void);

void ds_audio_advance(u32 cycles);
void ds_audio_flush(void);

void ds_platform_hardware_init(u32 frame_limit);
u32 ds_platform_frame(void);

#endif
