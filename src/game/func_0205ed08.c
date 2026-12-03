/* Converted from lsw2-cpp (func_0205ed08) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 v;} UnkVal;

typedef struct Ctx {
    u8 pad0[0x88];
    u32 counter[2];
    u8 pad90[0xdc - 0x90];
    u8 busy[2];} Ctx;

typedef struct Obj18 {
    s32 pad0;
    s32 kind;} Obj18;
typedef struct ObjA {
    u8 pad[0x28];
    u8 f28;
    u8 f29;
    u8 f2a;} ObjA;

extern struct {
    u8 pad[0x18];
    Obj18 *p;
} data_021028e8;
typedef enum {
    DEPTH_Z = 0,
    DEPTH_W = 1
} BufMode;

enum {
    REG_SWAP_BUFFERS = 0x4000540,
    SORT_MANUAL      = 1, /* bit 0: translucent polygons keep submission order */
};

/* Write the 3D SWAP_BUFFERS register: sort mode in bit 0, depth mode in bit 1. */
static inline void swap_buffers(s32 am, BufMode zw) {
    *(volatile u32 *) REG_SWAP_BUFFERS = (u32) ((am) | ((zw) << 1)); // FAKE: volatile local cast for MMIO register store
}

/* Per-frame step called from func_020013a4 with &data_02102900 before its
 * frame-pacing wait loop. Runs a fixed sequence of subsystem updates, then two
 * passes over the context's two slots (DS_GLOBAL(s32, data_027e02a4) holds the slot being
 * processed); func_0205ef84 records a per-slot byte flag in loc.flags. Unless
 * bit 0x200 of DS_GLOBAL(s32, data_027e02a8) is set, slots whose flag is set and whose busy
 * byte is clear get func_0205f168, the remaining idle slots get func_0205f520,
 * and the frame ends by swapping the 3D buffers in manual-sort mode with
 * Z or W depth buffering chosen by byte 0x1b0 of the func_020aaea8 state.
 * With bit 0x200 set, func_0205f1f0 handles the flags and the swap is skipped.
 */

void func_0205ed08(ds_ptr ctx_va) {
    Ctx *ctx = (ctx_va != 0u) ? DS_PTR(Ctx, ctx_va) : NULL;
    struct {
        u16 saved;
        u8 flags[2];
    } loc;
    s32 first = 0;
    u32 i;
    u8 *fp;
    s32 skip;

    loc.flags[0] = 0;
    loc.flags[1] = 0;
    func_020016f0();
    func_0205ce64(DS_ADDR(data_021027f8));
    func_0206468c(DS_ADDR(data_021044a4));
    func_020627d4(DS_ADDR(data_021042d4), 0);
    func_0206c670(DS_ADDR(data_021029e0));
    if ((data_021028e8.p != NULL ? data_021028e8.p->kind : 0) == 4) {
        if ((DS_GLOBAL(s32, data_027e02a8) & 3) == 0) {
            func_020a0440(DS_ADDR(data_02109c88), data_020ff9a0, data_021027f8.f2a);
        }
        if (DS_GLOBAL(s32, data_027e02a8) & 0x40) {
            loc.saved = *(u16 *) (func_020aaeb4() + 0x42);
            {
                void *o             = DS_GLOBAL(ds_ptr, data_021092f4);
                u8 *r               = ((u8 * (**) (void *) )(*(void **) o))[1](o);
                *(u16 *) (r + 0x6a) = loc.saved;
            }
        }
    }
    for (i = 0; i < 2; i++) {
        DS_GLOBAL(s32, data_027e02a4)   = i;
        ctx->counter[i] = ctx->counter[i] + 1;
        {
            s32 r = func_0205ef84(ctx, i, &loc.flags[i]);
            if (first == 0) {
                first = r;
            }
        }
    }
    if (DS_GLOBAL(ObjA, data_021027f8).f29 > 1) {
        func_020b0410(DS_ADDR(data_0210794c));
    }
    func_0205ab98(first);
    for (i = 0; i < 2; i++) {
        DS_GLOBAL(s32, data_027e02a4) = i;
        func_0205f45c(ctx, i);
    }
    skip = (DS_GLOBAL(s32, data_027e02a8) & 0x200) != 0;
    if (!skip) {
        func_020ac6a8(DS_ADDR(data_027e0874), func_020aaea8() + 0x4c);
        for (i = 0, fp = loc.flags; i < 2; i++, fp++) {
            if (*fp != 0 && ctx->busy[i] == 0) {
                DS_GLOBAL(s32, data_027e02a4) = i;
                func_0205f168(ctx, i);
            }
        }
    } else {
        func_0205f1f0(ctx, loc.flags);
    }
    func_020b8e40();
    if (skip) {
        return;
    }
    for (i = 0; i < 2; i++) {
        if (ctx->busy[i] == 0) {
            DS_GLOBAL(s32, data_027e02a4) = i;
            func_0205f520(ctx, i);
        }
    }
    func_020ac7bc(DS_ADDR(data_027e0874));
    swap_buffers(SORT_MANUAL, func_020aaea8()[0x1b0] ? DEPTH_Z : DEPTH_W);
}
