/* Converted from lsw2-cpp (func_020b94fc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

#define REG_IME DS_MMIO_R16(0x04000208u)

u32 func_020b94fc(void) {
    u16 temp_r0;
    u8 temp_r2;

    if (!(DS_FIELD_R(u8, DS_ADDR(data_0210db14), 0xA) & 0x80)) {
        return DS_ADDR(data_0210db14);
    }
    temp_r2 = REG_IME;
    REG_IME = 0;
    if (DS_FIELD_R(u8, DS_ADDR(data_0210db14), 0xB) != 0) {
        do {

        } while (SND_RecvCommandReply(0) != 0);
        func_020b3c1c();
        SND_FlushCommand(2);
        DS_FIELD_W(u8, DS_ADDR(data_0210db14), 0xB, 0U);
    }
    DS_FIELD_W(u8, DS_ADDR(data_0210db14), 0xA, (u8) (DS_FIELD_R(u8, DS_ADDR(data_0210db14), 0xA) & ~0x80));
    temp_r0                              = REG_IME;
    REG_IME                              = temp_r2;
    return temp_r0;
}
