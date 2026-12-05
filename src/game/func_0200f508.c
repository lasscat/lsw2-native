/* Converted from lsw2-cpp (func_0200f508) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0200f508 (200 bytes).
 * Names and types are inferred from the binary.
 */

typedef struct {
    u8 pad_0[0xe];
    u16 f_e;
    u8 pad_10[8];} Entry;

typedef struct {
    u8 pad_0[0x5ce];
    u8 f_5ce[0xed];
    u8 f_6bb;} Obj;

typedef struct {
    u8 pad_0[0x4c];
    ds_ptr slots[4];} Globals;

u8 func_0200f508(ds_ptr arg0_va) {
    u8 i;
    u8 result;
    u8 id;
    u8 id2;
    u8 v2;
    u8 v;
    ds_ptr slot;
    result = func_020039a8(arg0_va);
    for (i = 0; i < 4; i++) {
        slot = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x4cu + ((u32)i << 2));
        if (slot != 0u) {
            id = DS_FIELD_R(u8, slot, 0x6bbu);
            v  = func_020039a8(slot);
            if (v == DS_FIELD_R(u16, (u32)(DS_ADDR(data_020ef57c) + (u32)id * 0x18u), 0xeu)) {
                if (func_0204a880(slot + 0x5ceu) == 0 || func_0204a880(arg0_va + 0x5ceu) != 0) {
                    continue;
                }
                id2 = DS_FIELD_R(u8, arg0_va, 0x6bbu);
                v2  = func_020039a8(arg0_va);
                if (v2 != DS_FIELD_R(u16, (u32)(DS_ADDR(data_020ef57c) + (u32)id2 * 0x18u), 0xeu)) {
                    continue;
                }
            }
            result = func_020039a8(slot);
        }
    }
    return result;
}
