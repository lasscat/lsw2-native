/* Converted from lsw2-cpp (func_0207fd14) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0207fd14(ds_ptr arg0) {
    func_020ac278(DS_ADDR(data_027e0874), 2, 0x1800);
    func_0200171c(1);
    func_02053ee8(DS_ADDR(data_02101b78), 0, 1);
    func_02053f44(DS_ADDR(data_02101b78), 0x1100);
    G3X_SetClearColor(0, 0, 0x7FFF, 0x3F, 0);
    func_020a99bc(game_camera_get(), 0);
    func_02068148(DS_ADDR(data_027e0864));
    func_020b3ab0(DS_ADDR(data_027e0bd0));
    func_02090ae8(DS_ADDR(data_0210930c), 0xF, 1);
    func_02091310(DS_ADDR(data_0210930c), 0);
    func_02093690(DS_ADDR(data_0210930c), DS_FIELD_R(u32, DS_ADDR(data_02109358), (u32)DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2A) << 2));
    DS_FIELD_W(s8, arg0, 0x28, 1);
}
