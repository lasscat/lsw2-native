/* Converted from lsw2-cpp (func_0205d1a0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Per-screen state: an 8-byte-per-entry OAM shadow at offset 0, plus the
 * number of entries used this frame and in the previous frame. */
typedef struct {
    u8 pad[0x721];
    u8 cur;
    u8 prev;
    u8 rest[0x1];} Screen;

/* VBlank counters; the object is volatile because every store to ticks/b is reloaded. */
typedef struct {
    u8 a;
    u8 b;
    u8 ticks;
    u8 pad[0x11];
    u32 vblanks;} Counter;

enum {
    DTCM_IRQ_CHECK_OFFSET   = 0x3ff8, /* OS IRQ check flag word in DTCM */
    IRQ_CHECK_VBLANK        = 0x1,
    TICKS_PER_PERIOD        = 0x3c,        /* 60 VBlanks */
    FLAG_SKIP_VRAM_TRANSFER = 0x80,
    FLAG_SHARED_OAM         = 0x200,
    SCREEN_COUNT            = 2,
    OAM_MAIN                = 0x7000000,
    OAM_SCREEN_SHIFT        = 10,          /* 0x400 bytes of OAM per screen */
    OAM_ENTRY_SHIFT         = 3,            /* 8 bytes per OAM entry */
    COPY_ARG                = 0x20,
    SCREEN_DATA_STRIDE      = 0x20,
};

/* VBlank IRQ handler (installed by func_0205d158 via OS_SetIrqFunction(1, ...)).
 * 1. Acknowledge the VBlank in the DTCM IRQ check flag.
 * 2. Count VBlanks; every 60 ticks latch b into a and clear b.
 * 3. Run the pending NNS VRAM transfers unless flag 0x80 is set.
 * 4. For each screen with its dirty byte set (screen index published in
 *    DS_GLOBAL(s32, data_027e02a4) meanwhile): copy max(cur, prev) OAM entries from the
 *    shadow to OAM (both to main OAM when flag 0x200 is set), roll the entry
 *    counts and run the per-screen updates; screen 0 also calls func_0206cdbc.
 * 5. Restore the screen index and call func_020b8e58. */
void func_0205d1a0(void) {
    s32 saved_screen;
    u32 screen;
    u32 *irq_check = DS_PTR(u32, DS_ADDR(SDK_AUTOLOAD_DTCM_START) + DTCM_IRQ_CHECK_OFFSET);
    Screen *states = DS_PTR(Screen, DS_ADDR(data_02103374));

    *irq_check |= IRQ_CHECK_VBLANK;
    saved_screen = DS_GLOBAL(s32, data_027e02a4);
    DS_GLOBAL(Counter, data_02102824).vblanks++;
    DS_GLOBAL(Counter, data_02102824).ticks++;
    if (DS_GLOBAL(Counter, data_02102824).ticks >= TICKS_PER_PERIOD) {
        DS_GLOBAL(Counter, data_02102824).a     = DS_GLOBAL(Counter, data_02102824).b;
        DS_GLOBAL(Counter, data_02102824).b     = 0;
        DS_GLOBAL(Counter, data_02102824).ticks = DS_GLOBAL(Counter, data_02102824).b;
    }
    if ((DS_GLOBAL(u32, data_027e02a8) & FLAG_SKIP_VRAM_TRANSFER) != FLAG_SKIP_VRAM_TRANSFER) {
        NNS_GfdDoVramTransfer();
    }
    func_020627d4(DS_ADDR(data_021042d4), 1);
    for (screen = 0; (s32) screen < SCREEN_COUNT;
         screen++) { // FAKE: signed compare on an unsigned index sets the loop register colouring
        DS_GLOBAL(s32, data_027e02a4) = screen;
        if (DS_PTR(u8, DS_ADDR(data_0210283c))[screen] != 0) {
            Screen *s = &states[screen];
            ds_ptr s_va = DS_ADDR(data_02103374) + screen * (u32) sizeof(Screen);
            u32 entries;
            if (DS_GLOBAL(u32, data_027e02a8) & FLAG_SHARED_OAM) {
                entries = states[screen ^ 1].prev;
                if (s->cur >= entries) {
                    entries = s->cur;
                }
                func_0205e724(0, s_va, OAM_MAIN, entries << OAM_ENTRY_SHIFT, COPY_ARG);
            } else {
                entries = s->prev;
                if (s->cur >= entries) {
                    entries = s->cur;
                }
                func_0205e724(0, s_va, OAM_MAIN + (screen << OAM_SCREEN_SHIFT), entries << OAM_ENTRY_SHIFT, COPY_ARG);
            }
            s->prev = s->cur;
            s->cur  = 0;
            func_02060a2c(screen);
            func_02055c94(screen);
            func_02053d90(DS_ADDR(data_02101b78) + screen * SCREEN_DATA_STRIDE);
            func_02064e64(screen);
            DS_PTR(u8, DS_ADDR(data_0210283c))[screen] = 0;
            if (screen == 0) {
                func_0206cdbc(DS_ADDR(data_021029e0));
            }
        }
    }
    DS_GLOBAL(s32, data_027e02a4) = saved_screen;
    func_020b8e58();
}
