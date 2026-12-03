/* Converted from lsw2-cpp (func_020ac828) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020ac828 (452 bytes).
 * Names and types are inferred from the binary.
 */
void func_020ac828(ds_ptr arg0, u32 arg1, s8 arg2) {
    switch (arg1) {
        case 0:
            if (arg2 == 1) {
                DS_MMIO_W16(0x04000060, (u16) (DS_MMIO_R16(0x04000060) & 0xFFFFCFFD));
                return;
            }
            DS_MMIO_W16(0x04000060, (u16) ((DS_MMIO_R16(0x04000060) & 0xFFFFCFFD) | 2));
            return;
        case 1:
            if (((u32) (DS_FIELD_R(u16, arg0, 0x50) << 0x1D) >> 0x1F) == arg2) {
                return;
            }
            if (arg2 != 0) {
                DS_MMIO_W16(0x04000060, (u16) ((DS_MMIO_R16(0x04000060) & ~0x3000) | 0x10));
            } else {
                DS_MMIO_W16(0x04000060, (u16) (DS_MMIO_R16(0x04000060) & 0xCFEF));
            }
            DS_FIELD_W(u16, arg0, 0x50, (u16) ((DS_FIELD_R(u16, arg0, 0x50) & ~4) | ((u32) (arg2 << 0x1F) >> 0x1D)));
            return;
        case 2:
            if (((u32) (DS_FIELD_R(u16, arg0, 0x50) << 0x1C) >> 0x1F) == arg2) {
                return;
            }
            if (arg2 != 0) {
                DS_MMIO_W16(0x04000060, (u16) ((DS_MMIO_R16(0x04000060) & ~0x3000) | 8));
            } else {
                DS_MMIO_W16(0x04000060, (u16) (DS_MMIO_R16(0x04000060) & 0xCFF7));
            }
            DS_FIELD_W(u16, arg0, 0x50, (u16) ((DS_FIELD_R(u16, arg0, 0x50) & ~8) | ((u32) (arg2 << 0x1F) >> 0x1C)));
            return;
        case 3:
            if (((u32) (DS_FIELD_R(u16, arg0, 0x50) << 0x1B) >> 0x1F) == arg2) {
                return;
            }
            if (arg2 != 0) {
                DS_MMIO_W16(0x04000060, (u16) ((DS_MMIO_R16(0x04000060) & ~0x3000) | 4));
                DS_MMIO_W16(0x04000060u + 0x2E0, 1);
            } else {
                DS_MMIO_W16(0x04000060, (u16) (DS_MMIO_R16(0x04000060) & 0xCFFB));
            }
            DS_FIELD_W(u16, arg0, 0x50, (u16) ((DS_FIELD_R(u16, arg0, 0x50) & ~0x10) | ((u32) (arg2 << 0x1F) >> 0x1B)));
            return;
        case 4:
            DS_FIELD_W(s8, arg0, 0xE, arg2);
            return;
        case 5:
            DS_FIELD_W(s8, arg0, 0x1E, arg2);
            return;
        case 6:
            DS_FIELD_W(s8, arg0, 0x2E, arg2);
            return;
        case 7:
            DS_FIELD_W(s8, arg0, 0x3E, arg2);
            return;
    }
}
