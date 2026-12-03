/* Converted from lsw2-cpp (func_0205de08) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Node of the list reached through obj->f04.
typedef struct C5DE08Node {
    ds_ptr f00;
    ds_ptr f04; // next
    ds_ptr f08;} C5DE08Node;

// Partial interface: the unknown virtuals keep their observed vtable slots;
// declarations only, the original vtable stays in the ROM data.
typedef struct C5DE08 {
    ds_ptr vtable;
    ds_ptr f04;
    u32 f08;
    u16 f0c;
    u32 f10;
    ds_ptr f14;} C5DE08;

void func_0205de08(ds_ptr obj) {
    C5DE08Node *var_r5;
    C5DE08Node *var_r6 = obj->f04;
    if (var_r6 != 0) {
        s32 var_r4 = 0;
        do {
            C5DE08Node *var_r1 = var_r6;
            if (var_r1 != 0) {
                var_r1 = (C5DE08Node *) ((char *) var_r1 - 4);
            }
            if (var_r1 != 0) {
                var_r1 = (C5DE08Node *) ((char *) var_r1 + 4);
            }
            var_r5 = DS_VCALL(obj, 0x1cu, ds_ptr (*)(ds_ptr, ds_ptr, s32), obj, var_r1, var_r4);
            if (var_r6 != 0) {
                var_r6 = (C5DE08Node *) ((char *) var_r6 - 4);
            }
            func_0205e310(obj->f14, var_r6);
            obj->f0c = (u16) (obj->f0c - 1);
            var_r6   = var_r5;
        } while (var_r5 != 0);
    }
    func_0205d568(obj);
}
