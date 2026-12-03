/* Converted from lsw2-cpp (func_02053398) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02053398 (328 bytes).
 *
 * func_02053398 flushes one 0x38 byte table entry of data_02101bb8
 * (a [][4] array of 0xe0 byte groups) into the NDS 2D palette RAM at
 * 0x04000000:
 *
 *     entry = &data_02101bb8[a][b];
 *     if (DS_GLOBAL(s32, data_027e02a8) & 0x200) a = 0;      // global "no rows" mask
 *     if (entry->field_34 & 4)  palette[4 + b]          = entry->field_00;
 *     if (entry->field_34 & 1)  palette[8 + 2*b]        = entry->field_08 >> 12;
 *                                palette[9 + 2*b]        = entry->field_0C >> 12;
 *     if (entry->field_34 & 2)  palette[0x10 .. 0x17]    = entry->field_22..30;
 *                                (b == 3 uses 0x18 .. 0x1F)
 *
 * The bit field in field_34 is cleared after every group is written, so each
 * group is pushed to the palette exactly once.
 */
typedef struct {
    u16 field_00;
    u8 pad_02[6];
    s32 field_08;
    s32 field_0C;
    u8 pad_10[0x12];
    u16 field_22;
    u16 field_24;
    u16 field_26;
    u16 field_28;
    u8 pad_2A[2];
    s32 field_2C;
    s32 field_30;
    u32 field_34;} TableEntry;

void func_02053398(s32 a, s32 b) {
    TableEntry *e = DS_PTR(TableEntry, DS_ADDR(data_02101bb8) + (u32)a * 0xE0u + (u32)b * 0x38u);
    u32 base;

    if (DS_GLOBAL(s32, data_027e02a8) & 0x200) {
        a = 0;
    }
    base = 0x04000000u + ((u32)a << 12);

    if (e->field_34 & 4) {
        DS_MMIO_W16(base + 8u + (u32)b * 2u, e->field_00);
        e->field_34 &= ~4;
    }

    if (e->field_34 & 1) {
        DS_MMIO_W16(base + 0x10u + (u32)b * 4u, e->field_08 >> 12);
        DS_MMIO_W16(base + 0x12u + (u32)b * 4u, e->field_0C >> 12);
        e->field_34 &= ~1;
    }

    if (e->field_34 & 2) {
        if (b == 2) {
            DS_MMIO_W16(base + 0x20u, e->field_22);
            DS_MMIO_W16(base + 0x22u, e->field_24);
            DS_MMIO_W16(base + 0x24u, e->field_26);
            DS_MMIO_W16(base + 0x26u, e->field_28);
            DS_MMIO_W32(base + 0x28u, e->field_2C);
            DS_MMIO_W32(base + 0x2Cu, e->field_30);
        } else if (b == 3) {
            DS_MMIO_W16(base + 0x30u, e->field_22);
            DS_MMIO_W16(base + 0x32u, e->field_24);
            DS_MMIO_W16(base + 0x34u, e->field_26);
            DS_MMIO_W16(base + 0x36u, e->field_28);
            DS_MMIO_W32(base + 0x38u, e->field_2C);
            DS_MMIO_W32(base + 0x3Cu, e->field_30);
        }
        e->field_34 &= ~2;
    }
}
