/* Converted from lsw2-cpp (func_020af594) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class ManagerAF594 to DS_VCALL */

s32 func_020af594(ds_ptr obj) {
    ds_ptr mgr;
    s32 r;

    if (func_020ad310() == 5) {
        DC_FlushRange(obj + 0x40, 0x200);
        DC_FlushRange(obj + 0x240, 0x200);
        /* ARM calls func_020af3c0 first, then loads the manager/vtable
         * and dispatches slot 0x18; keep that order inside the while. */
        while ((r = func_020af3c0((s32) obj),
                mgr = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210b348), 0),
                DS_VCALL(mgr, 0x18u, s32 (*)(ds_ptr, s32), mgr, r)) == 0) {
            if (func_020ad310() != 5) {
                return 0;
            }
            mgr = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210b348), 0);
            if (DS_VCALL(mgr, 0x1cu, s32 (*)(ds_ptr), mgr) == 3) {
                return 0;
            }
            func_020ce878();
        }
        for (u16 i = 0; i < 4; i++) {
            s32 p   = func_020af3c8((s32) obj, i);
            mgr = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210b348), 0);
            s32 res = DS_VCALL(mgr, 0x24u, s32 (*)(ds_ptr, s32), mgr, (s32) i);
            if (res != 0) {
                MI_CpuCopy8((ds_ptr) res, (ds_ptr) p, 0x70);
                func_020af3d8((s32) obj, i, 1);
            } else {
                func_020af3d8((s32) obj, i, 0);
            }
        }
    } else {
        for (u16 i = 0; i < 3; i++) {
            func_020af3d8((s32) obj, i, 0);
        }
        if ((DS_GLOBAL(u32, data_027e02a8) & 0x40u) != 0) {
            return 0;
        }
    }
    return 1;
}
