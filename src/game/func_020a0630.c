/* Converted from lsw2-cpp (func_020a0630) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "ds_debug.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020a0630 (880 bytes). */
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} S_020a0630_Vec;

typedef struct {
    u8 pad0[0x4c];
    S_020a0630_Vec f4c;
    u16 f58;
    u16 f5a;
    u16 f5c;
} S_020a0630_Big;

typedef struct {
    u8 pad00[0x28];
    S_020a0630_Vec f28;
    u8 pad34[0xc];
    u16 f40;
    u16 f42;
    u16 f44;
    u8 pad46[0x192];
    S_020a0630_Vec f1d8;
    u8 pad1e4[0x18];
    u32 f1fc;
    u8 pad200[0x3f];
    u8 f23f;
    u8 f240;
    u8 pad241[0x1f];
    ds_ptr p260;
    u8 pad264[0x9c];
    S_020a0630_Big f300;
} S_020a0630_Self;

void game_camera_step_mode(ds_ptr self_va, ds_ptr unused, u32 arg) {
    S_020a0630_Self *self = (self_va != 0u) ? DS_PTR(S_020a0630_Self, self_va) : NULL;
    u8 sel;

    (void)unused;
    self->f1fc = DS_FIELD_R(u32, DS_ADDR(data_02109358), (arg & 0xFFu) * 4u);
    {
        S_020a0630_Vec *src = &self->f28;
        if (&self->f300.f4c != src) {
            self->f300.f4c.x = src->x;
            self->f300.f4c.y = src->y;
            self->f300.f4c.z = src->z;
        }
    }
    self->f300.f58 = self->f40;
    self->f300.f5a = self->f42;
    self->f300.f5c = self->f44;
    sel = DS_FIELD_R(u8, self_va + arg, 0x208u);
    if (ds_debug_freecam_mode() == DS_FREECAM_REGULAR) {
        ds_debug_freecam_apply(self_va, arg);
    } else {
        if (ds_debug_freecam_mode() == DS_FREECAM_SOURCE) {
            sel = 2u;
        }
    switch (sel) {
        case 1:
            func_020aaad4(self_va, (s32)(self_va + arg));
            func_020a4830(self_va);
            func_020aa76c(self_va, self_va + 0x1D8u);
            func_020a2530(self_va);
            func_020a2440(self_va);
            func_020a210c(self_va);
            func_020a0ec4(self_va);
            func_020a2c9c(self_va);
            func_020a34bc(self_va);
            break;
        case 12:
            func_020a9a30(self_va);
            break;
        case 2:
            func_020a41f4(self_va);
            break;
        case 3: {
            ds_ptr sp_mark = ds_stack_mark();
            ds_ptr v_va = ds_stack_alloc(12u);
            DS_FIELD_W(s32, v_va, 0u, 0);
            DS_FIELD_W(s32, v_va, 4u, 0);
            DS_FIELD_W(s32, v_va, 8u, 0);
            func_020aa794(self_va, v_va);
            func_020a3a48(self_va, v_va);
            func_020a210c(self_va);
            ds_stack_restore(sp_mark);
            break;
        }
        case 4: {
            ds_ptr sp_mark = ds_stack_mark();
            ds_ptr v_va = ds_stack_alloc(12u);
            func_020aaad4(self_va, (s32)(self_va + arg));
            DS_FIELD_W(s32, v_va, 0u, 0);
            DS_FIELD_W(s32, v_va, 4u, 0);
            DS_FIELD_W(s32, v_va, 8u, 0);
            func_020aa794(self_va, v_va);
            func_020a1b64(self_va, v_va);
            func_020aa76c(self_va, self_va + 0x1D8u);
            func_020a2530(self_va);
            func_020a2440(self_va);
            func_020a210c(self_va);
            func_020a0ec4(self_va);
            func_020a34bc(self_va);
            ds_stack_restore(sp_mark);
            break;
        }
        case 5:
            func_020aaad4(self_va, (s32)(self_va + arg));
            func_020a1a0c(self_va);
            func_020aa76c(self_va, self_va + 0x1D8u);
            func_020a2530(self_va);
            func_020a2440(self_va);
            func_020a210c(self_va);
            func_020a34bc(self_va);
            break;
        case 6:
            func_020a16ac(self_va);
            break;
        case 7:
            if (self->p260 != 0u) {
                func_020a3a48(self_va, self->p260);
            } else {
                ds_ptr sp_mark = ds_stack_mark();
                ds_ptr v_va = ds_stack_alloc(12u);
                DS_FIELD_W(s32, v_va, 0u, 0);
                DS_FIELD_W(s32, v_va, 4u, 0);
                DS_FIELD_W(s32, v_va, 8u, 0);
                func_020aa794(self_va, v_va);
                func_020a3a48(self_va, v_va);
                ds_stack_restore(sp_mark);
            }
            break;
        case 8:
            if (self->p260 != 0u) {
                ds_ptr src_va;
                func_020a1b64(self_va, self->p260);
                src_va = self->p260;
                if (self_va + 0x1D8u != src_va) {
                    self->f1d8.x = DS_FIELD_R(s32, src_va, 0u);
                    self->f1d8.y = DS_FIELD_R(s32, src_va, 4u);
                    self->f1d8.z = DS_FIELD_R(s32, src_va, 8u);
                }
                func_020a34bc(self_va);
            } else {
                ds_ptr sp_mark = ds_stack_mark();
                ds_ptr v_va = ds_stack_alloc(12u);
                func_020aaad4(self_va, 0);
                DS_FIELD_W(s32, v_va, 0u, 0);
                DS_FIELD_W(s32, v_va, 4u, 0);
                DS_FIELD_W(s32, v_va, 8u, 0);
                func_020aa794(self_va, v_va);
                func_020a1b64(self_va, v_va);
                func_020aa76c(self_va, self_va + 0x1D8u);
                func_020a2530(self_va);
                func_020a2440(self_va);
                func_020a0ec4(self_va);
                func_020a34bc(self_va);
                ds_stack_restore(sp_mark);
            }
            break;
        case 9:
            func_020a0c9c(self_va);
            func_020a1450(self_va);
            func_020a0ec4(self_va);
            func_020a2c9c(self_va);
            break;
        case 10:
            func_020a09a0(self_va);
            func_020a2c9c(self_va);
            break;
    }
    }
    if (self->f23f != 0u) {
        self->f23f = 0u;
    }
    if (self->f240 != 0u) {
        self->f240 = 0u;
    }
    if (arg == (u32)DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2Au)) {
        func_020a0478(self_va);
    }
}
