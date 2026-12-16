/* Converted from lsw2-cpp (func_02077f04) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02077f04(s32 arg0, s32 arg1) {
    func_020660e4(arg0 + 0x40, 0, 0x11, 0x1E, 0);
    func_020660e4(arg0 + 0x40, 0, 0x12, 0x1E, 0);
    func_020660e4(arg0 + 0x40, 0, 0x13, 0x1E, 0);
    func_020660e4(arg0 + 0x40, 0, 0x14, 0x1E, 0);
    func_020660e4(arg0 + 0x40, 0, 0x15, 0x1E, 0);
    func_020660e4(arg0 + 0x40, 0, 0x16, 0x1E, 0);
    func_020660e4(arg0 + 0x40, 0, 0x17, 0x1E, 0);
    func_020660e4(arg0 + 0x40, 0, 0x10, 0x1E, 0);
    if (arg1 >= 0x535) {
        return;
    }
    func_0206574c(arg0 + 0x40, 9, -1);
    func_02065a78(arg0 + 0x40, 0x89, 0x72, 0x8D, 0xC8, game_text_decode_string(arg1), 1);
}
