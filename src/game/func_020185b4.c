/* Converted from lsw2-cpp (func_020185b4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable classes to DS_VCALL / DS_FIELD_*. */
/* Partial interface: the unknown virtual keeps its observed vtable slot 0x0c. */
/* MapEntry state is a 32-bit DS address at +0x00, index a byte at +0x06. */
typedef struct MapEntry {
    ds_ptr state; /* +0x00 */
    s16 field04;  /* +0x04 */
    u8 index;     /* +0x06 */
    u8 field07;   /* +0x07 */} MapEntry;

typedef struct Record {
    u8 field00;
    u8 field01;
    u16 field02;
    u16 field04;} Record;

ds_ptr func_020185b4(ds_ptr self) {
    ds_ptr manager = DS_ADDR(data_02101ae4);
    u8 index = DS_FIELD_R(u8, self, 0x06);
    ds_ptr rec = (ds_ptr) ((u32) DS_ADDR(data_020e5d08) + (u32) index * 6u);
    ds_ptr state;

    DS_VCALL(manager, 0x0cu, void (*)(ds_ptr, ds_ptr), manager, self);
    state = DS_FIELD_R(ds_ptr, self, 0x00);
    DS_FIELD_W(u32, state, 0x384, DS_FIELD_R(u32, state, 0x384) | 0x80000000u);
    DS_FIELD_W(ds_ptr, self, 0x00, 0u);
    func_0205ab6c(DS_FIELD_R(u16, rec, 0x02));
    return self;
}
