/* Converted from lsw2-cpp (func_02087844) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Virtual method slots live in the DS arena: slot 1 is a ds_ptr to code. */
typedef void (*Method)(ds_ptr);
typedef struct VObj {
    ds_ptr vtbl;} VObj;

typedef struct Owner {
    u8 pad0[0x28];
    u8 data28[0x40];
    u8 data68[0x5c];
    ds_ptr obj;
    u8 flag_c8;
    u8 flag_c9;
    u8 padca[0x1e];
    u8 sub[1];} Owner;

enum {
    KIND_0_SIZE = 0x28,
    KIND_1_SIZE = 0x38,
    KIND_2_SIZE = 0x50,
    KIND_3_SIZE = 0x34,
    ALLOC_ARG_B = 3,
    ALLOC_ARG_C = 4,
};

/* Per-frame step. While the sub-object at 0xe8 reports a pending kind, the old
   object at 0xc4 is released through virtual slot 1 and a replacement of that
   kind (0..3) is allocated and constructed; returns 0 when handled, else 1. */
s32 func_02087844(ds_ptr self_va) {
    Owner *self = DS_PTR(Owner, self_va);
    ds_ptr sub_va = (ds_ptr) ((u32) self_va + 0xe8u);
    ds_ptr data28_va = (ds_ptr) ((u32) self_va + 0x28u);
    ds_ptr data68_va = (ds_ptr) ((u32) self_va + 0x68u);
    s32 result = 1;
    s32 kind;
    ds_ptr p;

    if (func_0208877c(sub_va) != 0) {
        if (func_02088754(sub_va) != 0) {
            kind   = func_02088790(sub_va);
            result = kind;
            func_0208837c(sub_va, kind, self->flag_c8);
            if (self->obj != 0u) {
                ds_ptr obj_va = self->obj;
                /* ARM: ldr r1,[obj] ; ldr r1,[r1,#4] ; call with r0=obj. */
                DS_VCALL(obj_va, 4, Method, obj_va);
            }
            self->obj = 0u;
            switch (kind) {
                case 0:
                    p = func_0205e80c(KIND_0_SIZE, ALLOC_ARG_B, ALLOC_ARG_C);
                    if (p != 0u) {
                        p = func_02075d00(p, (s32) self_va);
                    }
                    self->obj = p;
                    break;
                case 1:
                    p = func_0205e80c(KIND_1_SIZE, ALLOC_ARG_B, ALLOC_ARG_C);
                    if (p != 0u) {
                        p = func_020682c4(p, (s32) self_va,
                                          (s32) data28_va, (s32) data68_va,
                                          -1, -1, self->flag_c8);
                    }
                    self->obj     = p;
                    self->flag_c9 = 1;
                    break;
                case 2:
                    p = func_0205e80c(KIND_2_SIZE, ALLOC_ARG_B, ALLOC_ARG_C);
                    if (p != 0u) {
                        p = func_0207a9c4(p, self_va, data28_va, data68_va);
                    }
                    self->obj = p;
                    break;
                case 3:
                    p = func_0205e80c(KIND_3_SIZE, ALLOC_ARG_B, ALLOC_ARG_C);
                    if (p != 0u) {
                        p = func_0209e7dc(p, (s32) self_va, data28_va);
                    }
                    self->obj = p;
                    break;
            }
            result = 0;
        }
    } else if (func_02088790(sub_va) != 4) {
        func_02088734(sub_va);
    } else if (func_0208868c(sub_va) != 4) {
        game_audio_play_sfx(0xb4, 0);
        if (func_02088774(sub_va) == 0) {
            func_02075fe0(self->obj);
            func_02088574(sub_va);
        } else if (func_02088774(sub_va) == 1) {
            func_020536a8(data28_va, 0);
            func_020691a0((s32) self->obj);
            func_0208816c(self_va);
        } else if (func_02088774(sub_va) == 3) {
            func_020536a8(data28_va, 0);
        }
    } else {
        result = 0;
    }
    return result;
}
