/* Converted from lsw2-cpp (func_020bb028) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020bb028 (344 bytes).
 * Names and types are inferred from the binary.
 */

void func_020bb028(void) {
    s32 i;

    func_0205e624(DS_ADDR(data_0210dc20), 0, 0x5CC);
    func_0205e624(DS_ADDR(data_0210dbd0), 0, 0x50);
    func_020d2898(DS_ADDR(data_0210db88));
    FS_OpenFile(DS_ADDR(data_0210db88), DS_ADDR(data_021009e8));
    func_020b3bb8();
    func_020ba778(0, 0);
    game_audio_read_archive(DS_ADDR(data_0210dbd0), 0x28);
    for (i = 0; i < 10; i++) {
        func_020ba778(DS_PTR(s32, DS_ADDR(data_0210dbd0))[i], 0);
        game_audio_read_archive((s32)(DS_ADDR(data_0210dbf8) + (u32)i * 4), 4);
    }
    DS_FIELD_W(s8, DS_ADDR(data_0210db84), 0xC0, 0x7F);
    DS_FIELD_W(s8, DS_ADDR(data_0210db84), 0xC1, 0x7F);
    DS_FIELD_W(u16, DS_ADDR(data_0210e184), 0x64, 0);
    DS_FIELD_W(s8, DS_ADDR(data_0210db84), 0x666, 0);
    DS_FIELD_W(s8, DS_ADDR(data_0210db84), 0x667, 0);
    DS_FIELD_W(s8, DS_ADDR(data_0210db84), 0x5D8, 7);
    for (i = 0; i < 16; i++) {
        *DS_PTR(u8, DS_ADDR(data_0210dc20) + (u32)i + 4) = 0xFF;
    }
    for (i = 0; i < 32; i++) {
        *DS_PTR(u8, DS_ADDR(data_0210dc20) + 4 * (u32)i + 0x41A) = 0xFF;
    }
    SND_WaitForFreeCommand(3);
    SND_SetMasterVolume(0x7F);
    SND_SetOutputSelector(0, 0, 0, 0);
    SND_LockChannel(0xFFFF, 0);
    func_020bb49c(4);
}
