/* Converted from lsw2-cpp (func_02077e60) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02077e60(s32 arg0, s32 arg1) {
    func_020660e4(arg0 + 0x40, 0, 0x13, 0x1E, 0);
    func_020660e4(arg0 + 0x70, 0, 0x11, 0x1E, 0);
    func_020660e4(arg0 + 0x70, 0, 0x12, 0x1E, 0);
    if (arg1 >= 0x535) {
        return;
    }
    func_02065a78(arg0 + 0x70, 0x89, 0x80, 0x8D, 0xB4, game_text_decode_string(arg1), 1);
}
