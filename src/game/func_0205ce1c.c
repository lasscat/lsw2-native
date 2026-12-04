/* Converted from lsw2-cpp (func_0205ce1c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* The object initialized by __sinit_020e4fb0 (data_02101dcc): four
   10-byte sub-elements followed by three flag bytes. */
typedef struct Unk0205ce1cElem {
    s16 unk_00;
    s16 unk_02;
    s16 unk_04;
    s16 unk_06;
    s8 unk_08;
    s8 unk_09;} Unk0205ce1cElem;

typedef struct Unk0205ce1c {
    Unk0205ce1cElem unk_00[4];
    u8 unk_28;
    u8 unk_29;
    u8 unk_2a;} Unk0205ce1c;

ds_ptr func_0205ce1c(ds_ptr a0) {
    ds_ptr q   = a0;
    ds_ptr end = (ds_ptr)((u32)a0 + 0x28u);
    do {
        func_02059e30(q);
        q = (ds_ptr)((u32)q + 0xAu);
    } while (q < end);
    DS_FIELD_W(u8, a0, 0x29, 1);
    DS_FIELD_W(u8, a0, 0x28, 0);
    DS_FIELD_W(u8, a0, 0x2a, 0);
    return a0;
}
