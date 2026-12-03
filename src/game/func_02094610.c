/* Converted from lsw2-cpp (func_02094610) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Node of the chain reached through obj->f04.
typedef struct C94610Node {
    ds_ptr f00;
    ds_ptr f04; // next} C94610Node;

// Row of the table at obj + 0xb0 (16 bytes each, four rows).
typedef struct C94610Row {
    u32 f00;
    u32 f04;
    u32 f08;
    u32 f0c;} C94610Row;

// Polymorphic member embedded at obj + 0x38.
// Partial interface: the unknown virtuals keep their observed vtable slots;
// declarations only, the original vtable stays in the ROM data.
typedef struct C94610Sub {
    ds_ptr vtable;
    u32 f04;} C94610Sub;

// Receiver of the function.
// Partial interface: the unknown virtuals keep their observed vtable slots;
// declarations only, the original vtable stays in the ROM data.
typedef struct C94610 {
    ds_ptr vtable;
    ds_ptr f04;
    u8 pad[0x30];
    C94610Sub sub38;
    u8 pad2[0x70];
    C94610Row rows[4];} C94610;

void func_02094610(ds_ptr obj) {
    C94610Node *node = obj->f04;
    if (node != 0) {
        do {
            void *data = node->f00;
            if (data != 0) {
                func_0205e84c(data);
            }
            node = node->f04;
        } while (node != 0);
    }
    DS_VCALL(obj, 0x18u, void (*)(ds_ptr), obj);
    obj->sub38.unknown18();
    for (u32 i = 0; i < 4; i++) {
        func_020653d4(&obj->rows[i]);
    }
    DS_FIELD_W(u8, obj, 0xf7, 0);
}
