/* Converted from lsw2-cpp (func_02053850) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02053850 (56 bytes):
 *     ds_ptr entry = func_020531d8(indices);
 *     halfword [entry+0x1C] = value;   // ldrh/strh, unsigned 16-bit
 *     word     [entry+0x4]  |= 1;      // ldr/orr/str
 * The value is reloaded from the argument home slot (ldrh), an unsigned
 * halfword load, so it is passed as u16.
 */
typedef struct {
    u32 field_00;
    u32 field_04;
    u8 pad[0x14];
    u16 field_1C;} TableEntry;

void func_02053850(ds_ptr indices, u16 value) {
    ds_ptr entry = func_020531d8(indices);
    DS_FIELD_W(u16, entry, 0x1c, value);
    entry = func_020531d8(indices);
    DS_FIELD_W(u32, entry, 0x4, DS_FIELD_R(u32, entry, 0x4) | 1u);
}
