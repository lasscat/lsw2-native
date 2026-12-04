/* Converted from lsw2-cpp (func_02093c9c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02093c9c(ds_ptr arg0, s32 arg1) {
    func_02093c6c((s32)arg0, arg1);
    if (DS_GLOBAL(s32, data_027e02a8) & 3) {
        func_02001688(0);
        func_0200fae8();
        func_020016c0();
        func_02001688(1);
        func_0200fae8();
        func_020016c0();
        func_020b9248();
        func_020b918c();
        func_020b9088();
        return;
    }
    func_02001688(1);
    func_0200faf8();
    func_020016c0();
    func_02001688(0);
    func_0200faf8();
    func_020016c0();
    func_020b91c8();
    func_020b909c();
}
