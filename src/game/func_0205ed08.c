/* Converted from lsw2-cpp (func_0205ed08) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "ds_debug.h"
#include "ds_parity.h"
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

typedef struct {
    u16 saved;
    u8 flags[2];
} Loc;

typedef enum {
    DEPTH_Z = 0,
    DEPTH_W = 1
} BufMode;

enum {
    REG_SWAP_BUFFERS = 0x04000540,
    SORT_MANUAL      = 1, /* bit 0: translucent polygons keep submission order */
};

/* Write the 3D SWAP_BUFFERS register: sort mode in bit 0, depth mode in bit 1.
 * ARM 0x0230: lsl r1,r0,#1; ldr r0,[pc]=0x04000540; orr r1,r1,#1; str r1,[r0]
 * -> one aligned 32-bit MMIO store at 0x04000540. */
static inline void swap_buffers(s32 am, BufMode zw) {
    DS_MMIO_W32(REG_SWAP_BUFFERS, (u32)((u32)am | ((u32)zw << 1)));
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

void game_frame_step(ds_ptr ctx_va) {
    ds_parity_update();
    Ctx *ctx = (ctx_va != 0u) ? DS_PTR(Ctx, ctx_va) : NULL;
    ds_ptr loc_va; /* {u16 saved; u8 flags[2]}, ARM sp+0..sp+3 */
    ds_ptr loc_mark;
    s32 first = 0;
    u32 i;
    u8 *fp;
    s32 skip;

    loc_mark = ds_stack_mark();
    loc_va   = ds_stack_alloc((u32)sizeof(Loc));
    DS_PTR(Loc, loc_va)->flags[0] = 0;
    DS_PTR(Loc, loc_va)->flags[1] = 0;
    game_state_drain_slot_stack();
    game_input_update(DS_ADDR(data_021027f8));
    game_touch_update(DS_ADDR(data_021044a4));
    if (!ds_debug_is_world_frozen()) {
        func_020627d4(DS_ADDR(data_021042d4), 0);
    }
    game_dialog_update(DS_ADDR(data_021029e0));
    if ((DS_FIELD_R(ds_ptr, DS_ADDR(data_021028e8), 0x18) != 0u
             ? DS_PTR(Obj18, DS_FIELD_R(ds_ptr, DS_ADDR(data_021028e8), 0x18))->kind
             : 0) == 4) {
        /* ARM 0x006c..0x0080: ldrb r2,[data_021027f8,#0x2a];
         * ldr r1,[data_020ff9a0]; bl func_020a0440(data_02109c88, r1, r2). */
        if ((DS_GLOBAL(s32, data_027e02a8) & 3) == 0 ||
            ds_debug_freecam_mode() != DS_FREECAM_OFF) {
            game_camera_update(DS_ADDR(data_02109c88),
                          (s32)DS_GLOBAL(u32, data_020ff9a0),
                          DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2a));
        }
        if (DS_GLOBAL(s32, data_027e02a8) & 0x40) {
            /* ARM 0x0098: ldrh r1,[func_020aaeb4(),#0x42] */
            DS_PTR(Loc, loc_va)->saved = DS_FIELD_R(u16, game_camera_get(), 0x42);
            {
                /* ARM 0x00a0..0x00b8: obj=[data_021092f4]; vcall slot +4;
                 * *(u16 *)(ret + 0x6a) = saved. */
                ds_ptr o_va = DS_GLOBAL(ds_ptr, data_021092f4);
                ds_ptr r_va = DS_VCALL(o_va, 4, ds_ptr (*)(ds_ptr), o_va);
                DS_FIELD_W(u16, r_va, 0x6au, DS_PTR(Loc, loc_va)->saved);
            }
        }
    }
    for (i = 0; i < 2; i++) {
        ds_ptr flag_va;
        DS_GLOBAL(s32, data_027e02a4)   = (s32)i;
        ctx->counter[i] = ctx->counter[i] + 1;
        /* ARM 0x00e0 r2 = sp+2+i (lsl #0 byte indexing, r6 increments by 1). */
        flag_va = loc_va + 2u + (u32)i;
        {
            s32 r = game_state_update_slot_transition(ctx_va, (s32)i, flag_va);
            if (first == 0) {
                first = r;
            }
        }
    }
    if (DS_GLOBAL(ObjA, data_021027f8).f29 > 1) {
        func_020b0410(DS_ADDR(data_0210794c));
    }
    game_resource_sweep_cache(first);
    for (i = 0; i < 2; i++) {
        DS_GLOBAL(s32, data_027e02a4) = (s32)i;
        game_state_create_slot(ctx_va, (s32)i);
    }
    skip = (DS_GLOBAL(s32, data_027e02a8) & 0x200) != 0;
    if (!skip) {
        func_020ac6a8(DS_ADDR(data_027e0874), (s32)(func_020aaea8() + 0x4cu));
        for (i = 0, fp = DS_PTR(u8, loc_va + 2u); i < 2; i++, fp++) {
            if (*fp != 0 && ctx->busy[i] == 0) {
                DS_GLOBAL(s32, data_027e02a4) = (s32)i;
                game_state_step_slot(ctx_va, (s32)i);
            }
        }
    } else {
        game_frame_step_dual_3d(ctx_va, loc_va + 2u);
    }
    func_020b8e40();
    if (skip) {
        ds_stack_restore(loc_mark);
        return;
    }
    for (i = 0; i < 2; i++) {
        if (ctx->busy[i] == 0) {
            DS_GLOBAL(s32, data_027e02a4) = (s32)i;
            game_state_render_slot((s32)ctx_va, (s32)i);
        }
    }
    func_020ac7bc(DS_ADDR(data_027e0874));
    /* ARM 0x021c..0x023c: ldrb [func_020aaea8(),#0x1b0]; select depth;
     * lsl r1,r0,#1; orr r1,r1,#1; str r1,[0x04000540]. */
    swap_buffers(SORT_MANUAL,
                 DS_FIELD_R(u8, func_020aaea8(), 0x1b0) ? DEPTH_Z : DEPTH_W);
    ds_debug_consume_freeze_step();
    ds_stack_restore(loc_mark);
}
