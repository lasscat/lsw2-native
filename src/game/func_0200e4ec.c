/* Converted from lsw2-cpp (func_0200e4ec) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class EntityE4EC to DS_VCALL */

/* Linked list of candidate entities. */
typedef struct NodeE4EC {
    ds_ptr obj;
    ds_ptr next;} NodeE4EC;

/* DS_GLOBAL(s32, data_0210930c) -> 0x68 -> 0x38c -> 0x4 */
#define G68 DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68)
#define GSH DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, G68, 0x38c), 0x4)

void func_0200e4ec(ds_ptr self) {
    if (self != DS_ADDR(data_02109358)[DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2a)]) {
        return;
    }
    s32 flag = 0;
    if (DS_FIELD_R(u8, func_020aaeb4(), 0x4a) == 0 || DS_FIELD_R(u8, func_020aaeb4(), 0x25c) != 0) {
        flag = 1;
    }
    ds_ptr found                     = 0;
    ds_ptr prev                      = DS_FIELD_R(ds_ptr, self, 0x804);
    DS_FIELD_W(ds_ptr, self, 0x804, 0);
    NodeE4EC *node                        = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x4);
    while (node != 0) {
        ds_ptr obj = node->obj;
        s32 kind        = DS_FIELD_R(u8, obj, 0x1c);
        if (flag == 0 && kind >= 1 && kind <= 4) {
            if (DS_VCALL(obj, 0x0cu, s32 (*)(ds_ptr, ds_ptr), obj, self + 0xb0) != 0) {
                ds_ptr cur = DS_FIELD_R(ds_ptr, self, 0x804);
                if (cur == 0) {
                    DS_FIELD_W(ds_ptr, self, 0x804, obj);
                } else if (obj != cur && DS_FIELD_R(u8, obj, 0x2d) > DS_FIELD_R(u8, cur, 0x2d)) {
                    DS_FIELD_W(ds_ptr, self, 0x804, obj);
                }
            }
        } else if (kind == 0xc) {
            if (DS_VCALL(obj, 0x0cu, s32 (*)(ds_ptr, ds_ptr), obj, self + 0xb0) != 0) {
                found = obj;
            }
        }
        node = node->next;
    }
    if (flag == 0) {
        if (DS_FIELD_R(ds_ptr, self, 0x804) != prev && DS_FIELD_R(ds_ptr, self, 0x804) != 0) {
            func_0200e738(self, DS_FIELD_R(ds_ptr, self, 0x804));
            if (prev == 0 || DS_FIELD_R(u8, prev, 0x1e) != DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, self, 0x804), 0x1e)) {
                func_020675d8((u8 *) GSH + 0x28, DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, self, 0x804), 0x1e));
            }
        }
    }
    if (found == DS_FIELD_R(ds_ptr, self, 0x80c)) {
        return;
    }
    if (found == 0 && DS_FIELD_R(ds_ptr, self, 0x80c) != 0) {
        if (DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, self, 0x80c), 0x2e) != 0) {
            func_020675d8((u8 *) GSH + 0x28, DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, self, 0x80c), 0x2e));
        }
        if (DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, self, 0x80c), 0x2c) != 0) {
            func_0209017c(G68, 4, (u8 *) DS_FIELD_R(ds_ptr, self, 0x80c) + 0x2f);
        }
        DS_FIELD_W(ds_ptr, self, 0x80c, 0);
        return;
    }
    if (found == 0) {
        return;
    }
    if (DS_FIELD_R(ds_ptr, self, 0x80c) != 0) {
        return;
    }
    DS_FIELD_W(ds_ptr, self, 0x80c, found);
    if (DS_FIELD_R(u8, found, 0x1e) != 0) {
        func_020675d8((u8 *) GSH + 0x28, DS_FIELD_R(u8, found, 0x1e));
    }
    if (DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, self, 0x80c), 0x2d) != 0) {
        func_02090140(G68, 4, (u8 *) DS_FIELD_R(ds_ptr, self, 0x80c) + 0x2f);
    } else {
        func_02090124(G68, 4, (u8 *) DS_FIELD_R(ds_ptr, self, 0x80c) + 0x2f);
    }
}
