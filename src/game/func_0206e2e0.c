/* Converted from lsw2-cpp (func_0206e2e0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* 0x1c-byte payload buffer passed to func_020b04f0. */
typedef struct {
    u16 a;
    u8 b;
    u8 c;
    u8 pad[0x1C - 4];} Payload;

typedef struct {
    u8 pad[0x0C];
    ds_ptr f0C;
    u8 pad1[0x14 - 0x10];
    u32 f14;
    u32 f18;
    u32 f1C;
    u8 pad2[0x28 - 0x20];
    u8 f28;
    u8 f29;
    u8 f2A;} Obj;

void func_0206e2e0(ds_ptr obj_va) {
    Obj *obj = (obj_va != 0u) ? DS_PTR(Obj, obj_va) : NULL;
    switch (obj->f28) {
        case 3:
            func_0206e4ac(obj_va);
            return;
        case 6:
            func_0206e6b0(obj_va);
            return;
        case 0:
            if (DS_GLOBAL(s32, data_027e02a8) & 0x40) {
                ds_ptr mark = ds_stack_mark();
                ds_ptr p_va = ds_stack_alloc((u32) sizeof(Payload));
                Payload *p  = DS_PTR(Payload, p_va);
                p->b = (u8) obj->f14;
                p->c = (u8) obj->f18;
                p->a = obj->f29;
                func_020b04f0(DS_ADDR(data_0210794c), 48, p_va, 255);
                ds_stack_restore(mark);
                return;
            }
            game_save_set_flag(DS_ADDR(data_02104d90), 10, 0);
            game_state_request_transition(DS_ADDR(data_02102900), 15, 0, 0, 0, 0);
            game_state_request_transition(DS_ADDR(data_02102900), 28, 1, obj->f14, obj->f18, obj->f29);
            DS_GLOBAL(u32, data_02104d90) &= ~1;
            return;
        case 1:
            if (DS_GLOBAL(s32, data_027e02a8) & 0x40) {
                ds_ptr mark = ds_stack_mark();
                ds_ptr p_va = ds_stack_alloc((u32) sizeof(Payload));
                Payload *p  = DS_PTR(Payload, p_va);
                p->b = (u8) obj->f1C;
                p->a = obj->f2A;
                func_020b04f0(DS_ADDR(data_0210794c), 49, p_va, 255);
                ds_stack_restore(mark);
                return;
            }
            game_save_set_flag(DS_ADDR(data_02104d90), 10, 1);
            game_state_queue_slot_message(DS_ADDR(data_02102900), 1, 24, 2, obj->f1C, obj->f2A);
            return;
        case 4:
            obj->f28 = 5;
            func_020660c0(obj->f0C, 1, 9, 220, 0);
            game_state_queue_slot_message(DS_ADDR(data_02102900), 1, 11, 0);
            func_02087044(DS_ADDR(data_02104d90));
            return;
    }
}
