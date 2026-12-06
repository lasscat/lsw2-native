#include <stdlib.h>

#include "platform.h"
#include "gx_raster.h"
#include "ds_debug.h"
#include "ds_input.h"
#include "ds_mem.h"
#include "ds_mmio.h"
#include "ds_os.h"
#include "ds_snd.h"
#include "ds_tp.h"
#include "ds_vcall.h"
#include "game_protos.h"

enum {
    FRAME_LINES = DS_FRAME_LINES,
    LINE_CYCLES = DS_SCANLINE_CYCLES,
    HBLANK_START = 268 * 6,
    IRQ_VBLANK = 1,
    IRQ_HBLANK = 2,
    IRQ_VCOUNT = 4,
    IRQ_MASK = (1u << 22) - 1,
    DMA_BASE = DS_REG_DISPCNT + 0xb0,
    DMA_IRQ = 1u << 30,
    DMA_REPEAT = 1u << 25,
    DMA_WORD = 1u << 26,
    DMA_IMMEDIATE = 0, DMA_VBLANK = 1, DMA_HBLANK = 2, DMA_GX = 7,
    SYS_VBLANK_COUNT = 0x027ffc3c,
    SYS_EXT_KEYS = 0x027fffa8
};
static const u32 DMA_ENABLE = UINT32_C(0x80000000);

static u32 frame, max_frames, last_swap_frame;
static u16 line;
static u32 cycles_to_event, tick_remainder;
static bool in_hblank, dma_running, irq_running, capture_armed;
static u32 top[DS_SCREEN_PIXELS], bottom[DS_SCREEN_PIXELS];
static u32 *scaled_screens;
static int render_scale = 1;
static bool wide_render;

bool ds_platform_set_render_mode(int scale, bool wide) {
    if (scale < 1 || scale > DS_MAX_RENDER_SCALE) return false;
    u32 *screens = NULL;
    if (scale > 1 || wide) {
        int width = (wide ? DS_WIDE_WIDTH : DS_SCREEN_WIDTH) + DS_SCREEN_WIDTH;
        screens = malloc((size_t)width * DS_SCREEN_HEIGHT * scale * scale * sizeof *screens);
        if (!screens) return false;
    }
    if (!ds_gx_set_render_mode(scale, wide)) {
        free(screens);
        return false;
    }
    free(scaled_screens);
    scaled_screens = screens;
    render_scale = scale;
    wide_render = wide;
    return true;
}

void ds_platform_release_render_buffers(void) {
    ds_platform_set_render_mode(1, false);
}

static void raise_irq(u32 mask) {
    DS_MMIO_W32(DS_REG_IF, DS_MMIO_R32(DS_REG_IF) | mask);
}

static void dispatch_irqs(void) {
    if (irq_running || !DS_MMIO_R32(DS_REG_IME)) return;
    u32 irq_state = OS_DisableInterrupts();
    if (!irq_state) {
        irq_running = true;
        u32 pending = DS_MMIO_R32(DS_REG_IF);
        u32 ready = pending & DS_MMIO_R32(DS_REG_IE) & IRQ_MASK;
        while (ready && DS_MMIO_R32(DS_REG_IME)) {
            u32 bit = ready & (0u - ready);
            DS_ICALL0(*DS_PTR(ds_ptr, 0x027e3ffcu), void (*)(void));
            /* The native handler stores its acknowledgement directly in IF.
             * Retire that bit and carry the other pending bits across dispatch. */
            pending = (pending | DS_MMIO_R32(DS_REG_IF)) & ~bit;
            DS_MMIO_W32(DS_REG_IF, pending);
            ready = pending & DS_MMIO_R32(DS_REG_IE) & IRQ_MASK;
        }
        irq_running = false;
    }
    OS_RestoreInterrupts(irq_state);
}

static int dma_step(u32 mode, int width) {
    return mode == 1 ? -width : mode == 2 ? 0 : width;
}

static bool in_io(ds_ptr addr) {
    return addr >= DS_REG_DISPCNT && addr < DS_REG_DISPCNT + 0x2000u;
}

static u32 dma_read(ds_ptr addr, int width) {
    if (in_io(addr)) return width == 4 ? DS_MMIO_R32(addr) : DS_MMIO_R16(addr);
    const u8 *p = DS_PTR(const u8, addr);
    u32 value = read_le16(p);
    if (width == 4) value |= (u32)read_le16(p + 2) << 16;
    return value;
}

static void dma_write(ds_ptr addr, int width, u32 value) {
    if (in_io(addr)) {
        if (width == 4) DS_MMIO_W32(addr, value);
        else DS_MMIO_W16(addr, value);
    } else {
        u8 *dst = DS_PTR(u8, addr);
        for (int i = 0; i < width; i++) dst[i] = (u8)(value >> (i * 8));
    }
}

static void run_dma(u32 channel, u32 mode) {
    u32 base = DMA_BASE + channel * 12;
    u32 control = DS_MMIO_R32(base + 8);
    if (!(control & DMA_ENABLE) || ((control >> 27) & 7) != mode) return;
    int width = control & DMA_WORD ? 4 : 2;
    ds_ptr src = DS_MMIO_R32(base) & ~(u32)(width - 1);
    ds_ptr dst = DS_MMIO_R32(base + 4) & ~(u32)(width - 1);
    u32 count = control & 0x1fffffu;
    if (!count) count = 0x200000u;
    u32 src_mode = (control >> 23) & 3, dst_mode = (control >> 21) & 3;
    int src_step = src_mode == 3 ? 0 : dma_step(src_mode, width);
    int dst_step = dma_step(dst_mode, width);

    dma_running = true;
    /* The SDK also starts empty DMA transfers with zero source/destination. */
    if (src >= DS_ITCM_BASE && dst >= DS_ITCM_BASE) {
        for (u32 i = 0; i < count; i++) {
            u32 value = dma_read(src, width);
            if (mode == DMA_GX) ds_gx_fifo_word(value);
            else dma_write(dst, width, value);
            src += (u32)src_step;
            dst += (u32)dst_step;
        }
        DS_MMIO_W32(base, src);
        if (dst_mode != 3) DS_MMIO_W32(base + 4, dst);
    }
    if (!(control & DMA_REPEAT) || mode == DMA_IMMEDIATE || mode == DMA_GX) {
        DS_MMIO_W32(base + 8, control & ~DMA_ENABLE);
    }
    dma_running = false;
    if (control & DMA_IRQ) raise_irq(1u << (8 + channel));
}

static void advance_clock(u32 cycles);

static void observe_write(u32 addr, u32 width, u32 value) {
    if (addr < DS_REG_VRAMCNT_A + 10 && addr + width > DS_REG_VRAMCNT_A) {
        ds_ppu_remap_vram();
    } else if (width == 4 && addr >= DS_REG_GXFIFO && addr < DS_REG_GXSTAT) {
        if (addr < DS_REG_MTX_MODE) ds_gx_fifo_word(value);
        else ds_gx_write(addr, value);
        ds_gx_update_status();
        if (addr == 0x04000540u && *DS_PTR(u32, SYS_VBLANK_COUNT) != 0u) {
            u32 swap_cycles = (frame - last_swap_frame <= 4u) ? 300000u : 375000u;
            advance_clock(swap_cycles);
            last_swap_frame = frame;
        }
    } else if (addr < DS_REG_GXSTAT + 4 && addr + width > DS_REG_GXSTAT) {
        ds_gx_update_status();
    } else if (!dma_running && addr >= DMA_BASE && addr < DMA_BASE + 48) {
        u32 channel = (addr - DMA_BASE) / 12;
        u32 offset = (addr - DMA_BASE) % 12;
        if (offset + width > 11) {
            run_dma(channel, DMA_IMMEDIATE);
            run_dma(channel, DMA_GX);
            ds_gx_update_status();
        }
    }
}

static u16 touch_adc(int pixel, bool y) {
    ds_ptr info = 0x027ffc80u;
    u32 axis = y ? 1 : 0;
    int adc0 = *DS_PTR(u16, info + 0x58 + 2 * axis);
    int adc1 = *DS_PTR(u16, info + 0x5e + 2 * axis);
    int px0 = *DS_PTR(u8, info + 0x5c + axis);
    int px1 = *DS_PTR(u8, info + 0x62 + axis);
    int adc = px1 != px0 ? adc0 + (pixel - px0) * (adc1 - adc0) / (px1 - px0)
                         : pixel * 16;
    return (u16)(adc < 0 ? 0 : adc > 4095 ? 4095 : adc);
}

static void poll_input(void) {
    PlatformInput input = {0};
    if (!platform_poll(frame, &input) || ds_os_poweroff_requested()) ds_platform_stop(0);
    ds_input_set_analog(input.analog_move, input.analog_angle);
    ds_debug_set_buttons(input.buttons);
    DS_MMIO_W16(DS_REG_KEYINPUT, (u16)(~input.buttons & 0x3ffu));
    *DS_PTR(u16, SYS_EXT_KEYS) = (u16)(0x2c00u & ~input.buttons);
    if (input.touch_down) {
        ds_tp_set_raw(touch_adc(input.touch_x, false), touch_adc(input.touch_y, true), 1, 0);
    } else {
        ds_tp_set_raw(0, 0, 0, 3);
    }
}

static void start_line(void) {
    u16 stat = DS_MMIO_R16(DS_REG_DISPSTAT) & (u16)~7u;
    u16 compare = (u16)((stat >> 8) | ((stat & 0x80) << 1));
    u32 irq = 0;
    if (line >= DS_SCREEN_HEIGHT && line < FRAME_LINES - 1) stat |= 1;
    if (line == compare) {
        stat |= 4;
        if (stat & 0x20) irq |= IRQ_VCOUNT;
    }
    DS_MMIO_W16(DS_REG_VCOUNT, line);
    DS_MMIO_W16(DS_REG_DISPSTAT, stat);
    if (line == 0) {
        capture_armed = (DS_MMIO_R32(DS_REG_DISPCAPCNT) & 0x80000000u) != 0u;
    }
    if (line == DS_SCREEN_HEIGHT) {
        poll_input();
        if (capture_armed) {
            ds_ppu_capture();
            capture_armed = false;
        }
        ds_gx_begin_frame();
        if (platform_wants_frame()) {
            if (scaled_screens) {
                int top_width = wide_render ? DS_WIDE_WIDTH : DS_SCREEN_WIDTH;
                u32 *scaled_bottom = scaled_screens + top_width * DS_SCREEN_HEIGHT * render_scale * render_scale;
                ds_ppu_render_scaled(scaled_screens, scaled_bottom, render_scale, wide_render);
                platform_present(frame, scaled_screens, scaled_bottom);
            } else {
                ds_ppu_render(top, bottom);
                platform_present(frame, top, bottom);
            }
        }
        ds_audio_flush();
        for (u32 ch = 0; ch < 4; ch++) run_dma(ch, DMA_VBLANK);
        ++*DS_PTR(u32, SYS_VBLANK_COUNT);
        frame++;
        if (stat & 8) irq |= IRQ_VBLANK;
    }
    ds_tp_scanline(line);
    if (irq) raise_irq(irq);
}

static void start_hblank(void) {
    u16 stat = DS_MMIO_R16(DS_REG_DISPSTAT);
    DS_MMIO_W16(DS_REG_DISPSTAT, stat | 2);
    if (line < DS_SCREEN_HEIGHT) {
        for (u32 ch = 0; ch < 4; ch++) run_dma(ch, DMA_HBLANK);
    }
    if (stat & 0x10) raise_irq(IRQ_HBLANK);
}

static void advance_clock(u32 cycles) {
    if (cycles != 0u && irq_running) return;
    u32 start_frame = frame;
    bool wait_vblank = cycles == 0;
    dispatch_irqs();
    while (wait_vblank ? frame == start_frame : cycles != 0) {
        u32 elapsed = wait_vblank || cycles >= cycles_to_event ? cycles_to_event : cycles;
        if (!wait_vblank) cycles -= elapsed;
        cycles_to_event -= elapsed;
        tick_remainder += elapsed;
        u32 ticks = tick_remainder / 64;
        tick_remainder %= 64;
        ds_os_advance_tick(ticks);
        ds_audio_advance(elapsed);
        if (cycles_to_event == 0) {
            if (in_hblank) {
                in_hblank = false;
                line = (u16)((line + 1u) % FRAME_LINES);
                cycles_to_event = HBLANK_START;
                start_line();
            } else {
                in_hblank = true;
                cycles_to_event = LINE_CYCLES - HBLANK_START;
                start_hblank();
            }
        }
        ds_snd_advance(ticks);
        dispatch_irqs();
        if (max_frames && frame >= max_frames) ds_platform_stop(0);
    }
}

void ds_platform_hardware_init(u32 frame_limit) {
    max_frames = frame_limit;
    capture_armed = false;
    cycles_to_event = HBLANK_START;
    ds_os_set_fixed_tick(1, 0);
    ds_os_set_clock_hook(advance_clock);
    ds_mmio_set_write_observer(observe_write);
    ds_gx_init();
    poll_input();
}

u32 ds_platform_frame(void) {
    return frame;
}
