/* Converted from lsw2-cpp (func_020526dc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef s32 (*check_fn)(ds_ptr);

enum {
    OBJ_KIND_SPAWNED = 0x1b,
    NET_MSG_SPAWN    = 0x3a,
    NET_MSG_ALL      = 0xff,
    NET_FLAG_ACTIVE  = 0x40,
    FX_ONE           = 0x1000,
};

/* Spawns object kind 0x1b at the s16 map position in arg0 (12-bit fixed point),
   or sends the spawn over the network when the link flag is set. Returns the
   new object, or 0.  Every local buffer is on the DS stack, matching the ARM
   frame at sp+0x8 (rot), +0x10 (scale), +0x1c (pos), +0x28 (msg), +0x44 (mtx). */
ds_ptr func_020526dc(ds_ptr arg0) {
    ds_ptr mark;
    ds_ptr frame;
    ds_ptr rot_va;
    ds_ptr scale_va;
    ds_ptr pos_va;
    ds_ptr msg_va;
    ds_ptr m_va;
    s32 a;
    s32 b;
    s32 c;
    u8 id;

    if (func_0208c6ac((s32)DS_ADDR(data_02104dc4),
                      (s32)DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68u), 0x47au),
                      (s32)DS_FIELD_R(u8, arg0, 8u)) == 0) {
        mark = ds_stack_mark();
        frame = ds_stack_alloc(0x8c);
        rot_va = frame + 0x8;
        scale_va = frame + 0x10;
        pos_va = frame + 0x1c;
        msg_va = frame + 0x28;
        m_va = frame + 0x44;

        a = (s32)DS_FIELD_R(s16, arg0, 0u) << 12;
        b = (s32)DS_FIELD_R(s16, arg0, 2u) << 12;
        c = (s32)DS_FIELD_R(s16, arg0, 4u) << 12;
        id = DS_FIELD_R(u8, arg0, 8u);

        if (DS_GLOBAL(u32, data_027e02a8) & NET_FLAG_ACTIVE) {
            ds_ptr p = DS_GLOBAL(ds_ptr, data_021092f4);
            /* ARM: ldr r0,[p]; ldr r1,[r0,#0x1c]; blx r1 with r0 = p.
               Vtable is read from [obj,#0]; slot byte offset is 0x1c. */
            if (DS_VCALL(p, 0x1cu, check_fn, p) == 0) {
                DS_FIELD_W(s32, msg_va, 0, a);
                DS_FIELD_W(s32, msg_va, 4, b);
                DS_FIELD_W(s32, msg_va, 8, c);
                DS_FIELD_W(u8, msg_va, 0xc, id);
                func_020b04f0(DS_ADDR(data_0210794c), NET_MSG_SPAWN, msg_va, NET_MSG_ALL);
                ds_stack_restore(mark);
                return 0;
            }
        } else {
            DS_FIELD_W(s32, pos_va, 0, a);
            DS_FIELD_W(s32, pos_va, 4, b);
            DS_FIELD_W(s32, pos_va, 8, c);
            DS_FIELD_W(s32, scale_va, 0, FX_ONE);
            DS_FIELD_W(s32, scale_va, 4, FX_ONE);
            DS_FIELD_W(s32, scale_va, 8, FX_ONE);
            DS_FIELD_W(u16, rot_va, 0, 0);
            DS_FIELD_W(u16, rot_va, 2, 0);
            DS_FIELD_W(u16, rot_va, 4, 0);
            func_020accac(m_va, pos_va, rot_va, scale_va);
            {
                ds_ptr obj = func_02015138(OBJ_KIND_SPAWNED, 0, m_va);
                DS_FIELD_W(s32, frame, 0, 0);
                DS_FIELD_W(s32, frame, 4, 0);
                func_02015dcc(obj, 0, id, 0, 0, 0);
                func_0208fec8(DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68u), obj);
                ds_stack_restore(mark);
                return obj;
            }
        }
    }
    return 0;
}
