/* Converted from lsw2-cpp (func_0206fe00) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0206fe00 (0x164 bytes).
 *
 * Constructor-like initialiser: it creates the scene manager, resets the
 * render lists held by the global display state and fills in the camera /
 * viewport parameters of the object it is given.
 *
 * The fourth argument of func_020534f4 is a one halfword struct passed by
 * value, so the value read from the global DS_GLOBAL(HalfWord, data_020edef0) is copied through a
 * stack slot before it is handed over.
 */
/* One halfword struct passed by value (see src/auto/func_020534f4.c). */
typedef struct {
    u16 v;} HalfWord;

void func_0206fe00(ds_ptr self) {
    func_02072ad8();
    DS_FIELD_W(s32, self, 0xa0, 1);
    DS_FIELD_W(s32, self, 0x9c, 1);
    func_02053ee8(DS_ADDR(data_02101b98), 0, 0);
    func_02053f44(DS_ADDR(data_02101b98), 0x1000);
    DS_FIELD_W(s32, self, 0x94, -1);
    DS_FIELD_W(u8, self, 0x98, 1);
    func_020867a4(DS_ADDR(data_02104d90));
    func_02087088(DS_ADDR(data_02104d90));
    func_0206d6cc(self + 0x30);
    func_0206d7fc(self + 0x30, 1);
    func_020534f4(self + 0x28, 1, 0, DS_FIELD_R(u16, DS_ADDR(data_020edef0), 0));
    func_0205365c(self + 0x28, 0);
    func_02065600(self + 0x5c, 4);
    func_02065658(self + 0x5c, self + 0x28);
    func_0206574c(self + 0x5c, 3, -1);
    func_0206653c(1, 0, 1, 3, 6, 7, 0);
    func_02055a18(0x8f9, 4, 3, 3, 6, 15);
    func_0206574c(self + 0x5c, 0, -2);
    func_020701a0(self);
    func_02072f30(DS_FIELD_R(s32, DS_ADDR(data_027e02a4), 0), 0xee, 4, 0);
    DS_FIELD_W(s32, self, 0x8c, 0);
}
