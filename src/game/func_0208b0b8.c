/* Converted from lsw2-cpp (func_0208b0b8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    FRAME_TIMER_RELOAD = 2,
    FRAME_MASK         = 0xf,
    PULSE_TIMER_RELOAD = 4,
    PULSE_LIMIT        = 3,
    NO_PIECE           = 0xff,
    PANEL_RESET_VALUE  = 0x40,
};

#define OBJ_OWNER_LINK 0x6cu
#define OBJ_STATE      0x74u
#define OBJ_FLAGS      0x78u
#define OBJ_FRAME      0x80u
#define OBJ_FRAME_TIMER 0x81u
#define OBJ_PULSE_TIMER 0x82u
#define OBJ_PULSE      0x83u
#define OBJ_PULSE_STEP 0x84u
#define REC0_CUR       0x89u
#define REC_STRIDE     3u

/* The link sits 4 bytes into its owning object (ARM: sub #4 when non-null). */
static inline ds_ptr owner_of(ds_ptr link) {
    return (link != 0u) ? link - 0x4u : 0u;
}

void func_0208b0b8(ds_ptr self_va) {
    ds_ptr self = self_va;
    ds_ptr entry;
    ds_ptr link;
    ds_ptr owner;
    ds_ptr panel;
    ds_ptr row;
    u8 slot;
    u8 i;
    s32 state;
    s8 pulse;
    u8 r;

    if ((DS_FIELD_R(u32, self, OBJ_FLAGS) & 0x14u) != 0) {
        return;
    }
    if (func_0208c4c8(self + 0x40u, self + 0x8u) != 0) {
        func_0208b4f8(self);
    }

    slot  = DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2au);
    state = game_save_get_level_studs(DS_ADDR(data_02104d94));
    if (func_02093fd0(game_world_get_level_id(DS_ADDR(data_0210930c))) == 0x10) {
        state = game_save_get_studs(DS_ADDR(data_02104d94));
    }

    if (DS_FIELD_R(s32, self, OBJ_STATE) != state) {
        if (state != 0) {
            func_0208aedc(self, state);
        } else {
            func_0208ad84(self);
            if (DS_FIELD_R(s32, self, OBJ_STATE) != 0) {
                panel = (ds_ptr)func_02053b14(self + 0x8u);
                DS_FIELD_W(u16, panel, 0x4cu, PANEL_RESET_VALUE);
                DS_FIELD_W(u16, panel, 0x4eu, PANEL_RESET_VALUE);
                DS_FIELD_W(u16, panel, 0x8cu, PANEL_RESET_VALUE);
                DS_FIELD_W(u16, panel, 0x8eu, PANEL_RESET_VALUE);
            }
        }
        DS_FIELD_W(s32, self, OBJ_STATE, state);
    }

    r = (u8)(DS_FIELD_R(u8, self, OBJ_FRAME_TIMER) - 1u);
    DS_FIELD_W(u8, self, OBJ_FRAME_TIMER, r);
    if (r == 0) {
        DS_FIELD_W(u8, self, OBJ_FRAME_TIMER, FRAME_TIMER_RELOAD);
        DS_FIELD_W(u8, self, OBJ_FRAME,
                   (u8)((DS_FIELD_R(u8, self, OBJ_FRAME) + 1u) & FRAME_MASK));
        if (state != 0) {
            func_0208af20(self);
        }
    }

    entry = DS_FIELD_R(ds_ptr, DS_ADDR(data_02109358), (u32)slot * 4u);
    if ((DS_FIELD_R(u32, entry, 0x8u) & 1u) == 1u) {
        func_0208afb0(self, self + REC0_CUR,
                      DS_FIELD_R(s16, entry + 0x600u, 0xb6u), 1);
    }

    {
        u32 flags = DS_FIELD_R(u32, self, OBJ_FLAGS);
        if ((flags & 0x60u) != 0) {
            func_0208c0c0(self, 0);
        } else {
            link  = DS_FIELD_R(ds_ptr, self, OBJ_OWNER_LINK);
            owner = owner_of(link);
            if (owner != 0u) {
                DS_FIELD_W(u8, self, 0x8du,
                           (u8)DS_FIELD_R(s16, owner + 0x600u, 0xb8u));
                func_0208afb0(self, self + 0x8cu,
                              DS_FIELD_R(s16, owner + 0x600u, 0xb6u), 0);
            } else if ((flags & 8u) != 0) {
                func_0208b54c(self, 0);
            }
        }
    }

    r = (u8)(DS_FIELD_R(u8, self, OBJ_PULSE_TIMER) - 1u);
    DS_FIELD_W(u8, self, OBJ_PULSE_TIMER, r);
    if (r == 0) {
        s8 step;
        DS_FIELD_W(u8, self, OBJ_PULSE_TIMER, PULSE_TIMER_RELOAD);
        step  = (s8)DS_FIELD_R(u8, self, OBJ_PULSE_STEP);
        pulse = (s8)((s8)DS_FIELD_R(u8, self, OBJ_PULSE) + step);
        DS_FIELD_W(u8, self, OBJ_PULSE, (u8)pulse);
        if (pulse < 0 || pulse >= PULSE_LIMIT) {
            step = (s8)(step * -1);
            DS_FIELD_W(u8, self, OBJ_PULSE_STEP, (u8)step);
            pulse = (s8)(pulse + step);
            DS_FIELD_W(u8, self, OBJ_PULSE, (u8)pulse);
            pulse = (s8)(pulse + step);
            DS_FIELD_W(u8, self, OBJ_PULSE, (u8)pulse);
        }

        for (i = 0; i < 2; i++) {
            ds_ptr rec = self + REC0_CUR + (u32)i * REC_STRIDE;
            u8 idx = DS_FIELD_R(u8, rec, 0x2u);
            if (idx == NO_PIECE) {
                continue;
            }
            panel = (ds_ptr)func_02053b14(self + 0x8u);
            if (i == 0) {
                row = panel + 0xccu;
            } else {
                u32 count = DS_FIELD_R(u8, rec, 0x1u);
                row = panel + 0x5a0u - (count >> 1) * 4u;
            }
            func_0208b064(self, row + (u32)idx * 4u, pulse);
        }
    }

    {
        u32 flags = DS_FIELD_R(u32, self, OBJ_FLAGS);
        if ((flags & 2u) != 0) {
            DS_FIELD_W(u32, self, OBJ_FLAGS, flags & ~2u);
            slot  = DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2au);
            entry = DS_FIELD_R(ds_ptr, DS_ADDR(data_02109358), (u32)slot * 4u);
            func_0208bb5c(self, DS_FIELD_R(u8, entry, 0x6bbu));
        }
    }
}
