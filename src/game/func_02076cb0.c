/* Converted from lsw2-cpp (func_02076cb0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Record of the table at DS_ADDR(data_020eedac): 20 bytes each, the first byte is the
   kind (6 means "skip this entry").  See func_02086278 / func_02086330. */
typedef struct {
    u8 kind;
    u8 pad_01[0x13];} Rec_02076cb0;

void func_02076cb0(ds_ptr buf_va) {
    u8 *buf = (buf_va != 0u) ? DS_PTR(u8, buf_va) : NULL;
    s32 i;
    s32 idx = 0;

    for (i = 0; i < 7; i++) {
        buf[i] = i;
        while (DS_PTR(Rec_02076cb0, DS_ADDR(data_020eedac))[idx].kind == 6) {
            idx++;
        }
        buf[i + 7]   = idx;
        buf[i + 0xe] = i;
        idx++;
    }
    for (i = 0; i < 6; i++) {
        buf[i + 0x15] = 0;
    }
}
