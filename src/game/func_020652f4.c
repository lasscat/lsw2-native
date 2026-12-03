/* Converted from lsw2-cpp (func_020652f4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Queue enabled texture (type 0) and palette (type 1) VRAM transfer tasks.
 * Descriptor counts at 0x0C, 0x1C, and 0x30 use 8-byte units. Each group's
 * low status bit is set after submission is attempted; group two splits its
 * byte count across full-size and half-size texture tasks. */
void func_020652f4(s32 arg0, ds_ptr transferRecord) {
    s32 secondTextureSourceOffset;
    u32 firstTextureBytes;
    u32 paletteBytes;
    u32 secondTextureBytes;
    u32 secondTextureAddressWord;
    u32 secondTextureBank;

    firstTextureBytes = DS_FIELD_R(u16, transferRecord, 0xC) * 8;
    if (firstTextureBytes != 0) {
        NNS_GfdRegisterNewVramTransferTask(0, (u32) (DS_FIELD_R(s32, transferRecord, 8) << 0x10) >> 0xD,
                                           transferRecord + DS_FIELD_R(s32, transferRecord, 0x14), firstTextureBytes);
        DS_FIELD_W(u16, transferRecord, 0x10, (u16) (DS_FIELD_R(u16, transferRecord, 0x10) | 1));
    }
    secondTextureBytes = DS_FIELD_R(u16, transferRecord, 0x1C) * 8;
    if (secondTextureBytes != 0) {
        secondTextureAddressWord  = DS_FIELD_R(s32, transferRecord, 0x18) << 0x10;
        secondTextureBank         = secondTextureAddressWord >> 0xD;
        secondTextureSourceOffset = DS_FIELD_R(s32, transferRecord, 0x28);
        NNS_GfdRegisterNewVramTransferTask(0, secondTextureBank, transferRecord + DS_FIELD_R(s32, transferRecord, 0x24),
                                           secondTextureBytes);
        NNS_GfdRegisterNewVramTransferTask(0,
                                           ((u32) (0x1FFFF & (secondTextureAddressWord >> 0xD)) >> 1) + 0x20000 +
                                               ((u32) (secondTextureBank & 0x40000) >> 2),
                                           transferRecord + secondTextureSourceOffset, secondTextureBytes >> 1);
        DS_FIELD_W(u16, transferRecord, 0x20, (u16) (DS_FIELD_R(u16, transferRecord, 0x20) | 1));
    }
    paletteBytes = DS_FIELD_R(u16, transferRecord, 0x30) * 8;
    if (paletteBytes == 0) {
        return;
    }
    NNS_GfdRegisterNewVramTransferTask(1, (u32) (DS_FIELD_R(s32, transferRecord, 0x2C) << 0x10) >> 0xD,
                                       transferRecord + DS_FIELD_R(s32, transferRecord, 0x38), paletteBytes);
    DS_FIELD_W(u16, transferRecord, 0x32, (u16) (DS_FIELD_R(u16, transferRecord, 0x32) | 1));
}
