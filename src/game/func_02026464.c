/* Converted from lsw2-cpp (func_02026464) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02026464 (336 bytes).
 * Names and types are inferred from the binary.
 *
 * The switch cases 0x90/0xea/0xeb/0x147 share the default body; the original
 * kept them as explicit labels, which is why the compiler emits the
 * comparison tree over {0x2e,0x2f,0x5e,0x67,0x90,0xea,0xeb,0x147}.
 */
ds_ptr func_02026464(ds_ptr self, u32 arg1, s32 arg2, ds_ptr arg3) {
    ds_ptr p;
    ds_ptr q;
    ds_ptr base;
    ds_ptr tbl;
    u16 idx;
    u16 val;
    ds_ptr entry;

    func_02011384(self, arg1, arg2, (s32) arg3);
    DS_FIELD_W(ds_ptr, self, 0, DS_ADDR(data_020fdb50));
    DS_FIELD_W(s32, self, 0x218, 0);
    DS_FIELD_W(s32, self, 0x21c, 0);
    DS_FIELD_W(u16, self, 0x220, DS_FIELD_R(u16, arg3, 0x3e));
    DS_FIELD_W(u16, self, 0x222, 0);
    DS_FIELD_W(u16, self, 0x224, 0);
    DS_FIELD_W(u8, self, 0x226, 0);
    DS_FIELD_W(u8, self, 0x227, 0);
    DS_FIELD_W(s32, self, 0x228, 4);
    DS_FIELD_W(u16, self, 0x1be, 0xc);

    switch (arg1) {
        case 0x2e:
        case 0x2f:
            p    = DS_FIELD_R(ds_ptr, self, 0xdc);
            q    = p + (u32)DS_FIELD_R(u16, p, 0xe);
            base = q + (u32)DS_FIELD_R(s32, q, 0xc);
            tbl  = base + 0x40u;
            idx  = DS_FIELD_R(u16, tbl, 6);
            val  = DS_FIELD_R(u16, tbl, idx);
            if (arg1 == 0x2e) {
                entry = tbl + (u32)idx + (u32)val * 2u;
            } else {
                entry = tbl + (u32)idx + (u32)val * 3u;
            }
            DS_FIELD_W(s32, self, 0x218, (s32)(tbl + (u32)DS_FIELD_R(s32, entry, 4)));
            /* the field is read back from memory, not reused from the store */
            DS_FIELD_W(s32, self, 0x21c, DS_FIELD_R(s32, self, 0x218) + 0x10);
            break;
        case 0x5e:
        case 0x67:
            break;
        case 0x90:
        case 0xea:
        case 0xeb:
        case 0x147:
        default:
            DS_FIELD_W(s32, self, 0x120, (s32) self);
            func_020c3c34(self + 0xf4, (s32)DS_ADDR(func_02026f88), 0, 6, 2);
            break;
    }
    return self;
}
