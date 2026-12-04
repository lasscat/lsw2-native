/* Converted from lsw2-cpp (func_0205c5d4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    ds_ptr ptrs[7];
    u8 pad1[0x0c];
    u16 f28;
    u8 pad2[4];
    u8 f2e;} Obj;

void func_0205c5d4(ds_ptr arg0_va) {
    Obj *arg0 = (arg0_va != 0u) ? DS_PTR(Obj, arg0_va) : NULL;
    s32 i;
    for (i = 0; i < 7; i++) {
        ds_ptr p = arg0->ptrs[i];
        if (p != 0) {
            func_0205c0d0(p);
            func_0205e84c((s32)p);
        }
        arg0->ptrs[i] = 0;
    }
    arg0->f28 = 0xFFFF;
    arg0->f2e = 0;
    arg0->f28 = 0xFFFF;
}
