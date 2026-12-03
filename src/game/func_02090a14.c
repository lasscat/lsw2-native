/* Converted from lsw2-cpp (func_02090a14) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02090a14(ds_ptr self) {
    s32 i;
    s8 *b;
    u16 *p;
    u16 *e;

    func_020966a4(self);
    DS_FIELD_W(s32, self, 0x3c, 0);
    DS_FIELD_W(s32, self, 0x40, 0);
    DS_FIELD_W(s8, self, 0x48, 0);
    DS_FIELD_W(s32, self, 0x5c, 0);
    p                            = (u16 *) (self + 0x60);
    do {
        *p++ = 0xffff;
    } while ((u8 *) p < (u8 *) (self + 0x68));
    DS_FIELD_W(s32, self, 0x68, 0);
    func_0201cd88(self + 0x74);
    func_0208d3e4(self + 0x94);
    func_02094380(self + 0xa4);
    func_020550c4(self + 0x1a0);
    func_02083940(self + 0x5c4);
    func_02095f18(self + 0x61c);
    DS_FIELD_W(s8, self, 0x924, 0);
    DS_FIELD_W(s8, self, 0x925, 0);
    DS_FIELD_W(s32, self, 0x928, 0);
    DS_FIELD_W(s8, self, 0x92c, 0);
    DS_FIELD_W(s8, self, 0x92d, 0);
    DS_FIELD_W(s32, self, 0x958, 0x1000);
    DS_FIELD_W(s32, self, 0x95c, 0x1000);
    DS_FIELD_W(s32, self, 0x960, 0);
    b                             = self;
    for (i = 0; i < 4; i++) {
        ((s32 *) (self + 0x4c))[i] = 0;
        b[0x92e + i]                      = 0xff;
        b[0x932 + i]                      = 0;
    }
    return self;
}
