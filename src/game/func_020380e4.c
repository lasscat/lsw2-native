/* Converted from lsw2-cpp (func_020380e4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020380e4(ds_ptr this) {
    ds_ptr mark;
    ds_ptr frame;
    ds_ptr v_va;
    ds_ptr w_va;
    ds_ptr o;
    ds_ptr r5;
    ds_ptr p;
    ds_ptr q;
    u16 a;
    u16 b;
    u16 c;
    u8 fl;
    s32 t0;
    s32 t1;
    s32 t2;

    mark = ds_stack_mark();
    frame = ds_stack_alloc(0x20);
    v_va = frame + 0x14;
    w_va = frame + 0x8;

    o = DS_FIELD_R(ds_ptr, this, 0x4);
    func_0200ee24(o);
    func_0200e8f0(o, 0);
    if (DS_FIELD_R(u8, o, 0x5da) == DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2a)) {
        func_020aa84c(game_camera_get(), (s32)(o + 0xb0));
    }

    DS_FIELD_W(s32, v_va, 0, DS_FIELD_R(s32, o, 0x6a0));
    DS_FIELD_W(s32, v_va, 4, DS_FIELD_R(s32, o, 0x6a4));
    DS_FIELD_W(s32, v_va, 8, DS_FIELD_R(s32, o, 0x6a8));
    if (func_02093fd0(game_world_get_level_id(DS_ADDR(data_0210930c))) == 0x11) {
        p = (ds_ptr)func_0206704c(DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68), 0x38c));
        q = DS_FIELD_R(ds_ptr, p, 0);
        t2 = (s32)DS_FIELD_R(s16, q, 4) << 12;
        t1 = (s32)DS_FIELD_R(s16, q, 2) << 12;
        t0 = (s32)DS_FIELD_R(s16, q, 0) << 12;
        DS_FIELD_W(s32, w_va, 0, t0);
        DS_FIELD_W(s32, w_va, 4, t1);
        DS_FIELD_W(s32, w_va, 8, t2);
        if (v_va != w_va) {
            DS_FIELD_W(s32, v_va, 0, t0);
            DS_FIELD_W(s32, v_va, 4, t1);
            DS_FIELD_W(s32, v_va, 8, t2);
        }
        func_020a3458(game_camera_get(), 1);
    }

    DS_FIELD_W(s32, frame, 0, 0);
    r5 = game_party_spawn_slot_actor(DS_ADDR(data_0210930c),
                       DS_FIELD_R(u8, o, 0x5da),
                       DS_FIELD_R(u8, o, 0x6bb),
                       (s32)v_va, 0);
    if (r5 + 0x6a0 != o + 0x6a0) {
        DS_FIELD_W(s32, r5, 0x6a0, DS_FIELD_R(s32, o, 0x6a0));
        DS_FIELD_W(s32, r5, 0x6a4, DS_FIELD_R(s32, o, 0x6a4));
        DS_FIELD_W(s32, r5, 0x6a8, DS_FIELD_R(s32, o, 0x6a8));
    }
    DS_FIELD_W(u8, r5, 0x6be, 0x53);
    func_0200b938((s32)(r5 + 0x69c), 2);
    a = DS_FIELD_R(u16, o, 0xca);
    b = DS_FIELD_R(u16, r5, 0xca);
    if (b != a) {
        DS_FIELD_W(u16, r5, 0xca, a);
        DS_FIELD_W(u8, r5, 0xd0, 1);
    }
    c = DS_FIELD_R(u16, o, 0x6b4);
    DS_FIELD_W(u16, r5, 0x6b4, c);
    DS_FIELD_W(u8, r5, 0x6bf, 0x1e);
    DS_FIELD_W(s32, r5, 8, DS_FIELD_R(s32, r5, 8) & ~1u);
    DS_FIELD_W(u8, r5, 0x5d6, 1);
    DS_FIELD_W(s32, r5, 0x84, 0x1d);
    fl = DS_FIELD_R(u8, o, 0x6c4);
    if (!(fl & 2)) {
        func_02004b00(r5);
    }
    {
        ds_ptr p0 = DS_FIELD_R(ds_ptr, o, 0x5f8);
        ds_ptr q2 = DS_FIELD_R(ds_ptr, r5, 0x5f8);
        if (p0 != 0 && q2 != 0 &&
            DS_FIELD_R(u8, p0, 0xe) == 1 && DS_FIELD_R(u8, q2, 0xe) == 1) {
            func_02048a54(q2, DS_FIELD_R(u8, p0, 0x30));
            DS_FIELD_W(u8, q2, 0x1c, DS_FIELD_R(u8, p0, 0x1c));
        }
    }
    DS_FIELD_W(ds_ptr, this, 0x14, r5);
    DS_FIELD_W(u16, this, 0x10, 0x14);
    ds_stack_restore(mark);
}
