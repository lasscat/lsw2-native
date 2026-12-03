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
    s32 *p;
    s32 *q;
    s32 *base;
    u8 *tbl;
    u16 idx;
    u16 val;
    s32 *entry;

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
            p    = DS_FIELD_R(s32, self, 0xdc);
            q    = (s32 *) ((u8 *) p + *(u16 *) ((u8 *) p + 0xe));
            base = (s32 *) ((u8 *) p + *(s32 *) ((u8 *) q + 0xc));
            tbl  = (u8 *) base + 0x40;
            if (arg1 == 0x2e) {
                idx   = *(u16 *) ((u8 *) tbl + 6);
                val   = *(u16 *) ((u8 *) tbl + idx);
                entry = (s32 *) ((u8 *) tbl + idx + val * 2);
            } else {
                idx   = *(u16 *) ((u8 *) tbl + 6);
                val   = *(u16 *) ((u8 *) tbl + idx);
                entry = (s32 *) ((u8 *) tbl + idx + val * 3);
            }
            DS_FIELD_W(s32, self, 0x218, (s32) ((u8 *) tbl + *(s32 *) ((u8 *) entry + 4)));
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
            func_020c3c34((void *) (self + 0xf4), (s32) (void *) &func_02026f88, 0, 6, 2);
            break;
    }
    return self;
}
