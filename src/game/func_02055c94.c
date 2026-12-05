/* Converted from lsw2-cpp (func_02055c94) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02055c94 (120 bytes).
 *
 * Drains the per-index entry table at data_02101dfc: every entry of row
 * arg0 is handed to func_02055d34 together with the matching slice of the
 * per-index array at DS_GLOBAL(s32, data_02101efc), and the entry counter at DS_ADDR(data_02101dbc)
 * is cleared again afterwards.
 */
typedef struct {
    u16 param0;
    u16 param1;
    u32 value;} Entry;

void func_02055c94(u32 arg0) {
    u32 i;

    for (i = 0; i < DS_FIELD_R(u8, DS_ADDR(data_02101dbc), (u32)arg0); i++) {
        Entry *e   = DS_PTR(Entry, DS_ADDR(data_02101dfc) + (arg0 * 16u + i) * (u32)sizeof(Entry));
        u16 param0 = e->param0;
        u16 param1 = e->param1;
        u32 value  = e->value;

        func_02055d34(value, param0, param1, (0x408 * arg0) + DS_ADDR(data_02101efc) + 0x204);
    }
    DS_FIELD_W(u8, DS_ADDR(data_02101dbc), (u32)arg0, 0);
}
