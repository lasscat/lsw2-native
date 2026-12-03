/* Converted from lsw2-cpp (func_020b8d80) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020b8f04(void (*)(s32, s32, s32));     /* extern */
typedef struct {
    s32 heap;          /* +0x00 */
    u8 unk4[0x20];     /* +0x04 */
    u8 state[0xC];     /* +0x24, 0x0210db14 */} SndWork;

void func_020b8d80(void) {
    func_0205e624(DS_GLOBAL(SndWork, data_0210daf0).state, 0, 0xC);
    func_020bb028();
    func_020b8f20(DS_FIELD_R(u8, DS_ADDR(data_02104364), 9));
    func_020b8f48(DS_FIELD_R(u8, DS_ADDR(data_02104364), 0xA));
    DS_FIELD_W(u8, DS_ADDR(data_0210db14), 9, 0xFF);
    DS_FIELD_W(u8, DS_ADDR(data_0210db14), 0xA, 0);
    func_020b8f04(func_020b9434);
    DS_GLOBAL(u8, data_0210db14) = 1;
    func_020b8e18();
}
