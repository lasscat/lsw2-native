/* Converted from lsw2-cpp (func_02069514) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Inner24 {
    u8 pad0[8];
    u16 flags8;
} Inner24;

typedef struct Inner4 {
    u8 pad0[0x20];
    u32 flags20;
    ds_ptr p24;
} Inner4;

typedef struct Obj {
    u8 pad0[4];
    ds_ptr p4;
    u8 pad8[0xC];
    ds_ptr p14;
    u8 pad18[4];
    u32 state;
    u8 pad20[9];
    u8 f29;
    u8 f2a;
    u8 f2b;
} Obj;

typedef struct Holder {
    u8 pad0[6];
    u8 f6;
} Holder;

void func_02069514(ds_ptr obj_va, s32 a1, s32 a2) {
    Obj *obj = (obj_va != 0u) ? DS_PTR(Obj, obj_va) : NULL;
    ds_ptr h_va;

    if (a1 == 1) {
        obj->f29 = 1;
        return;
    }
    obj->f29 = 0;
    if (obj->f2b != 0) {
        obj->f2b = 0;
        func_02069a8c((s32)obj_va, 1);
        return;
    }
    if (obj->state > 2) {
        if (a2 == 1) {
            Inner4 *p4;
            Inner24 *p24;
            func_0205365c(obj->p14, 0);
            game_state_queue_slot_message(DS_ADDR(data_02102900), 1, 1, 0);
            p4 = DS_PTR(Inner4, obj->p4);
            p4->flags20 |= 4u;
            p24 = DS_PTR(Inner24, p4->p24);
            p24->flags8 |= (u16)1u;
            h_va = DS_FIELD_R(ds_ptr, DS_ADDR(data_02106d90), 0xBB8);
            if (DS_FIELD_R(u8, h_va, 0x6) == 0) {
                return;
            }
            if (DS_GLOBAL(u32, data_027e02a8) & 0x40u) {
                func_020b04f0(DS_ADDR(data_0210794c), 0x15, 0, 0xFF);
            } else {
                func_020b111c(h_va, 1);
            }
        } else {
            func_02069be8(obj_va, obj->state);
        }
    } else if (a2 == 1) {
        DS_GLOBAL(u32, data_027e02a8) |= 0x100u;
        obj->f2a = 1;
    }
}
