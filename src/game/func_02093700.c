/* Converted from lsw2-cpp (func_02093700) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02093700 (600 bytes).
 * Names and types are inferred from the binary.
 */

typedef struct {
    s16 a[3];
    u8 pad_a[2];
    s32 b[3];
    s32 c[3];
    struct {
        u16 x;
        u8 y;
    } d;
    u8 pad[0x18];
    u8 sub[0x48];
} Locals;

void func_02093700(ds_ptr arg0) {
    ds_ptr mark;
    ds_ptr loc_va;
    ds_ptr a_va;
    ds_ptr b_va;
    ds_ptr c_va;
    ds_ptr d_va;
    ds_ptr sub_va;
    Locals *loc;
    u16 cur;
    u32 val;
    ds_ptr ptr;
    ds_ptr obj;
    u8 idx;

    if (DS_GLOBAL(u32, data_027e02a8) & 0x40) {
        if (DS_VCALL(DS_GLOBAL(ds_ptr, data_021092f4), 0x1C, s32 (*)(ds_ptr), DS_GLOBAL(ds_ptr, data_021092f4)) != 0) {
            return;
        }
    }
    if (DS_GLOBAL(s32, data_02104d90) & 1) {
        return;
    }
    if (DS_FIELD_R(s32, arg0, 0x70) > 0) {
        DS_FIELD_R(s32, arg0, 0x70) -= 1;
        return;
    }
    switch (game_world_get_level_id(arg0) - 0xA) {
        case 0:
        case 1:
        case 2:
        case 4:
            if (func_02093958(arg0, 2) >= 8) {
                return;
            }
            cur = (u16) func_02062ab4(0, 0x47);
            idx = 0;
            for (;;) {
                if (idx >= 5) {
                    return;
                }
                if (game_save_is_character_unlocked(DS_ADDR(data_02104d90), cur) != 0) {
                    if (func_020931b0(arg0, cur) == 0) {
                        break;
                    }
                }
                cur = (u16) func_02062ab4(0, 0x47);
                idx++;
            }
            val                          = (u16) (func_02090678(DS_FIELD_R(ds_ptr, arg0, 0x68)) - 1);
            val                          = func_02062b10(val);
            ptr                          = func_02090668(DS_FIELD_R(ds_ptr, arg0, 0x68), val, 0);
            DS_FIELD_W(s32, arg0, 0x70, 0xF0);
            mark   = ds_stack_mark();
            loc_va = ds_stack_alloc(sizeof(Locals));
            loc    = DS_PTR(Locals, loc_va);
            a_va   = loc_va + 0;
            b_va   = loc_va + 8;
            c_va   = loc_va + 0x14;
            d_va   = loc_va + 0x20;
            sub_va = loc_va + 0x3C;
            if (DS_GLOBAL(u32, data_027e02a8) & 0x40) {
                loc->d.y = cur;
                loc->d.x = (u16) val;
                func_020b04f0(DS_ADDR(data_0210794c), 0x34, d_va, 0xFF);
                ds_stack_restore(mark);
                return;
            }
            obj = func_0205e80c(0x6F8, 0, 4);
            if (obj != 0) {
                loc->c[0] = 0x1000;
                loc->c[1] = 0x1000;
                loc->c[2] = 0x1000;
                loc->a[0] = 0;
                loc->a[1] = 0;
                loc->a[2] = 0;
                {
                    ds_ptr p = DS_FIELD_R(ds_ptr, ptr, 0u);
                    s32 t2   = DS_FIELD_R(s16, p, 4u) << 12;
                    s32 t1   = DS_FIELD_R(s16, p, 2u) << 12;
                    s32 t0   = DS_FIELD_R(s16, p, 0u) << 12;
                    loc->b[0] = t0;
                    loc->b[1] = t1;
                    loc->b[2] = t2;
                }
                func_020accac(sub_va, b_va, a_va, c_va);
                obj = func_020029c4(obj, 2, cur, 0, sub_va);
            }
            func_02093690(arg0, obj);
            func_02004b78(obj, 0x22);
            ds_stack_restore(mark);
            return;
        default:
            return;
    }
}
