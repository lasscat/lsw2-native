#include <stdio.h>
#include <stdlib.h>

#include "ds_boot.h"
#include "ds_compat.h"
#include "ds_fn_table.h"
#include "ds_os.h"
#include "game_protos.h"
#include "platform.h"

enum {
    ALARM_CALLBACK = 0x02210000,
    TEST_SAMPLE = 0x02211000,
    TEST_TOUCH = 0x02212000,
    TEST_DMA = 0x02213000
};

#define CHECK(condition) do { \
    if (!(condition)) { \
        fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #condition); \
        exit(1); \
    } \
} while (0)

static u32 frames, samples, alarms;
static u32 top_pixel, bottom_pixel, scene_pixel, bottom_top_pixel, bottom_low_pixel;
static bool heard_left, heard_right;

bool platform_poll(u32 frame, PlatformInput *input) {
    *input = (PlatformInput){.buttons = BUTTON_A | BUTTON_X, .touch_x = 80,
                             .touch_y = 60, .touch_down = frame == 0};
    return true;
}

bool platform_wants_frame(void) {
    return true;
}

void platform_present(u32 frame, const u32 *top, const u32 *bottom) {
    CHECK(frame == frames++);
    top_pixel = top[0];
    bottom_pixel = bottom[0];
    scene_pixel = top[DS_SCREEN_WIDTH * 96 + 128];
    bottom_top_pixel = bottom[DS_SCREEN_WIDTH * 32 + 128];
    bottom_low_pixel = bottom[DS_SCREEN_WIDTH * 160 + 128];
}

void platform_audio_queue(const s16 *audio, u32 count) {
    samples += count;
    for (u32 i = 0; i < count; i++) {
        heard_left |= audio[2 * i] != 0;
        heard_right |= audio[2 * i + 1] != 0;
    }
}

_Noreturn void ds_platform_stop(int status) {
    fprintf(stderr, "unexpected platform exit %d\n", status);
    exit(1);
}

static void alarm_callback(ds_ptr arg) {
    CHECK(arg == TEST_SAMPLE);
    alarms++;
}

int main(void) {
    ds_arena_init();
    ds_os_reset();
    ds_fn_table_init();
    *DS_PTR(ds_ptr, DS_BOOT_IRQ_VECTOR_ADDR) = DS_ADDR(func_01ffd2c8);
    OS_SetIrqFunction(1, DS_ADDR(VBlankIntr));
    DS_MMIO_W32(DS_REG_IE, 1);
    DS_MMIO_W16(DS_REG_IME, 1);
    DS_MMIO_W16(DS_REG_DISPSTAT, 8);
    ds_platform_hardware_init(0);

    CHECK(DS_MMIO_R16(DS_REG_KEYINPUT) == 0x3fe);
    CHECK(*DS_PTR(u16, 0x027fffa8) == 0x2800);
    TP_Init();
    TP_RequestAutoSamplingStartAsync(32, 1, TEST_TOUCH, 2);

    ds_register_fn(ALARM_CALLBACK, (void *)alarm_callback);
    SND_Init();
    *DS_PTR(u32, TEST_SAMPLE) = 0x20202020;
    SND_SetupChannelPcm(0, 0, TEST_SAMPLE, 2, 0, 1, 127, 0, 512, 0);
    SND_SetupAlarm(0, 10, 0, ALARM_CALLBACK, TEST_SAMPLE);
    SND_StartTimer(1, 0, 1, 0);
    CHECK(SND_FlushCommand(2) == 1);

    /* Immediate DMA and a VBlank DMA must move bytes at different times. */
    *DS_PTR(u32, TEST_DMA) = 0x87654321;
    MIi_DmaSetParams(1, TEST_DMA, TEST_DMA + 4, 0x84000001);
    CHECK(*DS_PTR(u32, TEST_DMA + 4) == 0x87654321);
    CHECK((DS_MMIO_R32(0x040000c4) >> 31) == 0);
    MIi_DmaSetParams(2, TEST_DMA, TEST_DMA + 8, 0x8c000001);
    CHECK(*DS_PTR(u32, TEST_DMA + 8) == 0);

    /* Move a bank from LCDC to texture space and read it there. */
    DS_MMIO_W8(DS_REG_VRAMCNT_A, 0x80);
    *DS_PTR(u16, 0x06800000) = 0x2468;
    DS_MMIO_W8(DS_REG_VRAMCNT_A, 0x83);
    CHECK(read_le16(ds_ppu_tex_slot(0)) == 0x2468);

    /* Matrix writes via packed FIFO and command ports share the same GX state. */
    DS_MMIO_W32(DS_REG_GXFIFO, 0x1510);
    DS_MMIO_W32(DS_REG_GXFIFO, 2);
    DS_MMIO_W32(0x04000470, 0x200);
    DS_MMIO_W32(0x04000470, 0x400);
    DS_MMIO_W32(0x04000470, 0x800);
    CHECK(DS_MMIO_R32(0x04000670) == 0x200);
    CHECK(DS_MMIO_R32(0x04000674) == 0x400);
    CHECK(DS_MMIO_R32(0x04000678) == 0x800);
    DS_MMIO_W32(DS_REG_MTX_IDENTITY, 0);

    /* A triangle on engine A's 3D BG0 over its palette backdrop. */
    DS_MMIO_W32(DS_REG_DISPCNT, 0x10108);
    DS_MMIO_W32(DS_REG_DISPCNT_SUB, 0x10000);
    DS_MMIO_W16(DS_REG_POWCNT1, 0x820f);
    *DS_PTR(u16, DS_PAL_BASE) = 0x7c00;
    *DS_PTR(u16, DS_PAL_BASE + 0x400) = 0x03e0;
    DS_MMIO_W16(0x04000354, 0x7fff);
    DS_MMIO_W32(0x040004a4, 0x001f00c0);
    DS_MMIO_W32(0x04000480, 31);
    DS_MMIO_W32(0x04000500, 0);
    DS_MMIO_W32(0x0400048c, 0xf800f800);
    DS_MMIO_W32(0x0400048c, 0);
    DS_MMIO_W32(0x0400048c, 0x08000000);
    DS_MMIO_W32(0x0400048c, 0);
    DS_MMIO_W32(0x0400048c, 0xf8000800);
    DS_MMIO_W32(0x0400048c, 0);
    DS_MMIO_W32(0x04000504, 0);
    DS_MMIO_W32(0x04000540, 0);
    DS_MMIO_W32(DS_REG_IF, 0x80);
    func_020ce878();

    CHECK(frames == 1 && samples == (u32)(192ull * 2130 * DS_AUDIO_RATE / DS_ARM_CLOCK));
    CHECK(DS_MMIO_R16(DS_REG_VCOUNT) == 192 && (DS_MMIO_R16(DS_REG_DISPSTAT) & 1));
    CHECK(*DS_PTR(u32, 0x027ffc3c) == 1);
    CHECK(*DS_PTR(u32, 0x027e3ff8) == 1);
    CHECK(DS_MMIO_R32(DS_REG_IF) == 0x80);
    CHECK(*DS_PTR(u32, TEST_DMA + 8) == 0x87654321);
    CHECK(heard_left && !heard_right && SND_GetChannelStatus() == 0 && alarms == 1);
    CHECK(func_020d36c0() == 1);
    CHECK(*DS_PTR(u16, TEST_TOUCH + 8) == 80 * 16);
    CHECK(*DS_PTR(u16, TEST_TOUCH + 10) == 60 * 16);
    CHECK(top_pixel == 0xffff0000 && bottom_pixel == 0xff00ff00);
    CHECK(DS_MMIO_R16(0x04000604) == 1);
    CHECK(scene_pixel == 0xffff0000);

    OS_Halt();
    CHECK(frames == 2 && *DS_PTR(u32, 0x027ffc3c) == 2);
    CHECK(OS_GetTick() == (192u * 2130u + 560190u) / 64);
    CHECK(func_020d36c0() == 0);
    CHECK((scene_pixel & 0xffffff00u) == 0xff000000u && (scene_pixel & 0xffu) >= 254);

    /* Dual-screen 3D ping-pong (as in func_0205f1f0): alternating POWCNT1, display
     * capture to Banks C/D, Sub BG3 on top and 4x3 64x64 2D bitmap OBJs on bottom
     * must keep each screen's 3D scene on its own screen without flickering. */
    *DS_PTR(u16, DS_PAL_BASE) = 0x0000;
    *DS_PTR(u16, DS_PAL_BASE + 0x400) = 0x0000;
    DS_MMIO_W32(DS_REG_DISPCNT + 0x350, 31u << 16);
    DS_MMIO_W32(DS_REG_DISPCNT, 0x10108);
    DS_MMIO_W8(DS_REG_VRAMCNT_A + 2, 0x80); /* Bank C -> LCDC */
    DS_MMIO_W8(DS_REG_VRAMCNT_A + 3, 0x80); /* Bank D -> LCDC */
    for (int iter = 0; iter < 3; iter++) {
        /* Pass 0: submit full-screen RED 3D quad for TOP screen. */
        DS_MMIO_W32(0x040004a4, 0x001f00c0);
        DS_MMIO_W32(0x04000480, 0x001fu);
        DS_MMIO_W32(0x04000500, 1); /* quad */
        DS_MMIO_W32(0x0400048c, 0xf000f000u); DS_MMIO_W32(0x0400048c, 0);
        DS_MMIO_W32(0x0400048c, 0xf0001000u); DS_MMIO_W32(0x0400048c, 0);
        DS_MMIO_W32(0x0400048c, 0x10001000u); DS_MMIO_W32(0x0400048c, 0);
        DS_MMIO_W32(0x0400048c, 0x1000f000u); DS_MMIO_W32(0x0400048c, 0);
        DS_MMIO_W32(0x04000504, 0);
        DS_MMIO_W32(0x04000540, 1);
        func_020ce878();
        if (iter >= 1) {
            /* Odd pass just presented: Main A = BOTTOM (blue in lower band), Sub B = TOP (Bank C red). */
            CHECK((scene_pixel & 0xffffff00u) == 0xff000000u && (scene_pixel & 0xffu) >= 248);
            CHECK(bottom_top_pixel == 0xff000000u);
            CHECK((bottom_low_pixel & 0x0000ffffu) == 0u && ((bottom_low_pixel >> 16) & 0xffu) >= 248);
        }
        DS_MMIO_W16(DS_REG_POWCNT1, 0x820fu);
        DS_MMIO_W8(DS_REG_VRAMCNT_A + 2, 0x80u); /* Bank C -> LCDC */
        DS_MMIO_W8(DS_REG_VRAMCNT_A + 3, 0x84u); /* Bank D -> Sub OBJ */
        DS_MMIO_W32(DS_REG_DISPCAPCNT, 0x80320010u);
        DS_MMIO_W32(DS_REG_DISPCNT_SUB, 0x11025u);
        for (u32 i = 0; i < 3u; i++) {
            for (u32 j = 0; j < 4u; j++) {
                ds_ptr e = DS_OAM_BASE + 0x400u + (i * 4u + j) * 8u;
                *DS_PTR(u32, e) = (i * 64u) | ((j * 64u) << 16) | 0xc0000c00u;
                *DS_PTR(u16, e + 4u) = (u16)((i * 0x100u + j * 8u) | 0xf000u);
            }
        }

        /* Pass 1: submit BLUE 3D quad in lower third (y = 128..191) for BOTTOM screen. */
        DS_MMIO_W32(0x040004a4, 0x001f00c0);
        DS_MMIO_W32(0x04000480, 0x7c00u);
        DS_MMIO_W32(0x04000500, 1); /* quad */
        DS_MMIO_W32(0x0400048c, 0xf000f000u); DS_MMIO_W32(0x0400048c, 0);
        DS_MMIO_W32(0x0400048c, 0xf0001000u); DS_MMIO_W32(0x0400048c, 0);
        DS_MMIO_W32(0x0400048c, 0xfab01000u); DS_MMIO_W32(0x0400048c, 0);
        DS_MMIO_W32(0x0400048c, 0xfab0f000u); DS_MMIO_W32(0x0400048c, 0);
        DS_MMIO_W32(0x04000504, 0);
        DS_MMIO_W32(0x04000540, 1);
        func_020ce878();
        if (iter >= 1) {
            /* Even pass just presented: Main A = TOP (red), Sub B = BOTTOM (Bank D bitmap OBJs). */
            CHECK((scene_pixel & 0xffffff00u) == 0xff000000u && (scene_pixel & 0xffu) >= 248);
            CHECK(bottom_top_pixel == 0xff000000u);
            CHECK((bottom_low_pixel & 0x0000ffffu) == 0u && ((bottom_low_pixel >> 16) & 0xffu) >= 248);
        }
        DS_MMIO_W16(DS_REG_POWCNT1, 0x020fu);
        DS_MMIO_W8(DS_REG_VRAMCNT_A + 3, 0x80u); /* Bank D -> LCDC */
        DS_MMIO_W8(DS_REG_VRAMCNT_A + 2, 0x84u); /* Bank C -> Sub BG */
        DS_MMIO_W32(DS_REG_DISPCAPCNT, 0x80330010u);
        DS_MMIO_W32(DS_REG_DISPCNT_SUB, 0x10805u);
        DS_MMIO_W16(DS_REG_DISPCNT_SUB + 0x30u, 0x100u);
        DS_MMIO_W16(DS_REG_DISPCNT_SUB + 0x32u, 0u);
        DS_MMIO_W16(DS_REG_DISPCNT_SUB + 0x34u, 0u);
        DS_MMIO_W16(DS_REG_DISPCNT_SUB + 0x36u, 0x100u);
        DS_MMIO_W32(DS_REG_DISPCNT_SUB + 0x38u, 0u);
        DS_MMIO_W32(DS_REG_DISPCNT_SUB + 0x3cu, 0u);
        DS_MMIO_W16(DS_REG_DISPCNT_SUB + 0x0eu, 0x4084u);
    }

    ds_arena_shutdown();
    puts("M4.4 platform bridge smoke passed");
    return 0;
}
