/* Converted from lsw2-cpp (func_020917c8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "ds_debug.h"
#include "game_protos.h"

typedef struct {
    s32 x, y, z;} Vec3;

typedef struct {
    u8 pad0[0xb0];
    Vec3 pos;
    u8 padbc[0x6a0 - 0xbc];
    Vec3 f_6a0;
    u8 pad6ac[0x7fc - 0x6ac];
    s32 f_7fc;
    u8 pad800[4];
    s32 f_804;} Ent;

typedef struct {
    u8 pad0[0x4c];
    ds_ptr slots[4];} Globals;

typedef struct {
    u8 pad0[0x29];
    u8 count;
    u8 active;} PadState;

static inline void vec_copy(Vec3 *d, const Vec3 *s) {
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

ds_ptr game_party_swap_slot_character(ds_ptr arg0_va, s32 arg1, s32 arg2) {
    Globals *arg0 = DS_PTR(Globals, arg0_va);
    ds_ptr mark;
    ds_ptr sp10_va;
    ds_ptr e;
    ds_ptr r4;
    Vec3 sp4;
    s32 v804;
    u32 i;

    if (!ds_debug_bypass_swap_fit() && game_party_check_swap_fit(arg0_va, arg1, arg2) == 0) {
        game_audio_play_sfx(0xb7, 0);
        return arg0->slots[arg1];
    }

    mark = ds_stack_mark();
    e = arg0->slots[arg1];
    /* ARM copies the three words of pos into a local buffer at sp+0x10 and
     * passes that buffer's DS address to func_02091b88. */
    sp10_va = ds_stack_alloc((u32)sizeof(Vec3));
    vec_copy(DS_PTR(Vec3, sp10_va), DS_PTR(Vec3, (ds_ptr)((u32)e + 0xb0)));
    vec_copy(&sp4, DS_PTR(Vec3, (ds_ptr)((u32)e + 0x6a0)));
    v804 = DS_FIELD_R(s32, e, 0x804);

    r4 = game_party_spawn_slot_actor(DS_ADDR(data_0210930c), arg1, arg2, (s32)sp10_va, 1);
    ds_stack_restore(mark);

    vec_set(DS_PTR(Vec3, (ds_ptr)((u32)r4 + 0x6a0)), &sp4);

    if (arg1 == (s32)DS_GLOBAL(PadState, data_021027f8).active) {
        game_camera_set_target(game_camera_get(), r4);
    }

    DS_FIELD_W(s32, r4, 0x804, v804);

    for (i = 0; i < DS_GLOBAL(PadState, data_021027f8).count; i++) {
        ds_ptr slot = arg0->slots[i];
        if (slot != 0u) {
            DS_FIELD_W(s32, slot, 0x7fc, 0);
        }
    }

    game_party_spawn_slot_effect(arg0_va, (ds_ptr)((u32)r4 + 0xb0));
    return r4;
}
