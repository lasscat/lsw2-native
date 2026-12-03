/* Converted from lsw2-cpp (func_0205938c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Row of the table reached through obj->f04->rows.
// Only the byte at +5 (the iteration count) is observed.
typedef struct C5938CRow {
    u32 f00;
    u8 f04;
    u8 f05; // iteration count
    u16 f06;} C5938CRow;

// Holder of the row table; only the table pointer (offset 0x2c) is observed.
typedef struct C5938CHolder {
    u8 pad[0x2c];
    ds_ptr rows;} C5938CHolder;

// Object that owns the table holder (field at offset 4).
class C5938CObject {
public:
    u32 f00;
    C5938CHolder *f04;
};

// Item reached through the table.
// Partial interface: the unknown virtuals keep their observed vtable slots;
// declarations only, the original vtable stays in the ROM data.
typedef struct C5938CItem {
    ds_ptr vtable;
    u32 f04;
    u32 f08;
    u16 f0c;} C5938CItem;

void func_0205938c(ds_ptr obj_va, ds_ptr p_va) {
    C5938CObject *obj = (obj_va != 0u) ? DS_PTR(C5938CObject, obj_va) : NULL;
    u8 *p = (p_va != 0u) ? DS_PTR(u8, p_va) : NULL;
    u8 v                 = *p;
    C5938CHolder *holder = obj->f04;
    u8 count;
    if (v != 0) {
        count = holder->rows[v - 1].f05;
    } else {
        count = 0;
    }
    u32 index;
    u32 i = 1;
    if (count >= 1) {
        index = v - 1;
        do {
            ds_ptr item = (ds_ptr)func_02067080(obj, index, i);
            if (item != 0 && item->f0c == 4) {
                DS_VCALL(item, 0x44u, void (*)(ds_ptr), item);
            }
            i++;
        } while (i <= count);
    }
}
