/* Converted from lsw2-cpp (func_0202e838) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 value;} Fixed;

void func_0202e838(s32 arg0) {
    s32 sp1C[3];
    Fixed first;
    Fixed second;
    s32 temp_r0;

    func_02018278(sp1C, arg0, func_0202cb44(arg0 + 0x5E0), 0x14, 0x28, 0xF, 0x28);
    func_0202db74(&first, arg0);
    temp_r0 = func_0205e80c(0x40, 1, 4);
    if (temp_r0 != 0) {
        second.value = -0x1000;
        func_02032b44(temp_r0, arg0, sp1C, first, 1, 0, 6, 0, second);
    }
}
