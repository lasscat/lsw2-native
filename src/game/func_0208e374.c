/* Converted from lsw2-cpp (func_0208e374) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 v;} HalfWord;

typedef struct {
    s32 v;} UnkVal;

void func_0208e374(ds_ptr self) {
    UnkVal uv;
    UnkVal sz;
    u32 ver;

    func_020534f4(self + 0x34, 1, 0, DS_GLOBAL(u16, data_020f4cf8));
    func_0205365c(self + 0x34, 0);
    func_02065600(self + 0x3c, 4);
    func_02065658(self + 0x3c, self + 0x34);
    func_0206574c(self + 0x3c, 0, 0);
    func_0206653c(1, 0, 1, 3, 6, 7, 0);
    func_02055a18(0x8f9, 4, 3, 3, 6, 15);

    ver = game_world_get_level_id(DS_ADDR(data_0210930c));
    if (ver >= 9 && ver <= 14) {
        DS_FIELD_W(u8, self, 0xe1, 1);
        DS_FIELD_W(s32, self, 0xe8, 6);
    }

    func_02072f30(1, 0xee, 2, 2);

    sz.v = 0x43000;

    uv.v = (0x6c - func_02065840(self + 0x3c, game_text_decode_string(0x3c)) / 2) << 12;
    func_0201ad50(self + 0x30, 2, DS_ADDR(data_020f4cfa), uv.v, sz.v, 0, 1);

    func_020601d8(DS_ADDR(data_02102900), self + 0x34, 1, 5, 0);
    func_0208e874(self, 1);

    ver                          = DS_FIELD_R(s32, DS_ADDR(data_02102900), 0x28);
    DS_FIELD_W(s32, self, 0xf0, ver);
    if (ver == 0x35) {
        DS_FIELD_W(s32, self, 0xf0, 0x30);
    }
}
