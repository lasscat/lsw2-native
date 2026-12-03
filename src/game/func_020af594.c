/* Converted from lsw2-cpp (func_020af594) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class ManagerAF594 to DS_VCALL */

s32 func_020af594(ds_ptr obj) {
    if (func_020ad310() == 5) {
        DC_FlushRange(obj + 0x40, 512);
        DC_FlushRange(obj + 0x240, 512);
        while ((*(ds_ptr *) DS_ADDR(data_0210b348))->unknown18(func_020af3c0(obj)) == 0) {
            if (func_020ad310() != 5) {
                return 0;
            }
            if ((*(ds_ptr *) DS_ADDR(data_0210b348))->unknown1c() == 3) {
                return 0;
            }
            func_020ce878();
        }
        for (u16 i = 0; i < 4; i++) {
            void *p   = func_020af3c8(obj, i);
            void *res = (*(ds_ptr *) DS_ADDR(data_0210b348))->unknown24(i);
            if (res != 0) {
                MI_CpuCopy8(res, p, 112);
                func_020af3d8(obj, i, 1);
            } else {
                func_020af3d8(obj, i, 0);
            }
        }
    } else {
        for (u16 i = 0; i < 3; i++) {
            func_020af3d8(obj, i, 0);
        }
        if ((DS_GLOBAL(u32, data_027e02a8) & 64) != 0) {
            return 0;
        }
    }
    return 1;
}
