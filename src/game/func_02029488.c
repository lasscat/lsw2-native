/* Converted from lsw2-cpp (func_02029488) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Plain-name ROM calls for what the binary shows as a C++ `new` + constructor sequence: the game's
// operator new (func_0205e80c, size 0x1c0) behind a null check, then the actor constructor
// func_0200af90 (stores the derived vptr and returns self).

void func_02029488(ds_ptr arg0, s32 arg1) {
    u16 rot[4];
    s32 scale[3];
    u8 buf[0x48];
    void *obj;

    if (arg0 == 0) {
        return;
    }
    obj = func_0205e80c(0x1c0, 3, 4);
    if (obj == 0) {
        return;
    }
    scale[0] = 0x1000;
    scale[1] = 0x1000;
    scale[2] = 0x1000;
    rot[0] = 0;
    rot[1] = *(u16 *)(arg0 + 0xca);
    rot[2] = 0;
    func_020accac(buf, arg0 + 0xb0, rot, scale);
    func_0200af90(obj, 8, arg1, 1, 0, buf);
}
