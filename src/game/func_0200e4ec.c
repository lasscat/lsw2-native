/* Converted from lsw2-cpp (func_0200e4ec) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Partial interface: unknown virtuals retain their observed vtable slots.
 * ldr r2,[r0,#0] ; ldr r2,[r2,#0xc] ; blx r2 (receiver r0 = obj, r1 = self+0xb0). */

/* DS_ADDR(data_0210930c) -> 0x68 -> 0x38c -> 0x4 */
#define G68 DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68)
#define GSH DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, G68, 0x38c), 0x4)

void func_0200e4ec(ds_ptr self) {
    /* ldrb r1,[data_021027f8,#0x2a] ; ldr r0,[r2, r1, lsl #0x2]
     * (table data_02109358 indexed by byte * 4). */
    if (self != DS_FIELD_R(ds_ptr, DS_ADDR(data_02109358),
                           (u32)DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2a) * 4u)) {
        return;
    }
    s32 flag = 0;
    if (DS_FIELD_R(u8, game_camera_get(), 0x4a) == 0 || DS_FIELD_R(u8, game_camera_get(), 0x25c) != 0) {
        flag = 1;
    }
    ds_ptr found = 0;
    ds_ptr prev = DS_FIELD_R(ds_ptr, self, 0x804);
    DS_FIELD_W(ds_ptr, self, 0x804, 0);
    /* ldr r7,[data_0210930c,#0x4] ; node->obj at +0, node->next at +4. */
    ds_ptr node = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x4);
    while (node != 0) {
        ds_ptr obj = DS_FIELD_R(ds_ptr, node, 0x0);
        s32 kind = DS_FIELD_R(u8, obj, 0x1c);
        if (flag == 0 && kind >= 1 && kind <= 4) {
            if (DS_VCALL(obj, 0x0cu, s32 (*)(ds_ptr, ds_ptr), obj, self + 0xb0u) != 0) {
                ds_ptr cur = DS_FIELD_R(ds_ptr, self, 0x804);
                if (cur == 0) {
                    DS_FIELD_W(ds_ptr, self, 0x804, obj);
                } else if (obj != cur && DS_FIELD_R(u8, obj, 0x2d) > DS_FIELD_R(u8, cur, 0x2d)) {
                    DS_FIELD_W(ds_ptr, self, 0x804, obj);
                }
            }
        } else if (kind == 0xc) {
            if (DS_VCALL(obj, 0x0cu, s32 (*)(ds_ptr, ds_ptr), obj, self + 0xb0u) != 0) {
                found = obj;
            }
        }
        node = DS_FIELD_R(ds_ptr, node, 0x4);
    }
    if (flag == 0) {
        ds_ptr cur = DS_FIELD_R(ds_ptr, self, 0x804);
        if (cur != prev && cur != 0) {
            func_0200e738(self, cur);
            /* .L_0200e624: r1 reloaded from cur+0x1e on both paths. */
            if (prev == 0 || DS_FIELD_R(u8, prev, 0x1e) != DS_FIELD_R(u8, cur, 0x1e)) {
                func_020675d8(GSH + 0x28u, DS_FIELD_R(u8, cur, 0x1e));
            }
        }
    }
    {
        ds_ptr old = DS_FIELD_R(ds_ptr, self, 0x80c);
        if (found == old) {
            return;
        }
        if (found == 0 && old != 0) {
            if (DS_FIELD_R(u8, old, 0x2e) != 0) {
                func_020675d8(GSH + 0x28u, DS_FIELD_R(u8, old, 0x2e));
            }
            if (DS_FIELD_R(u8, old, 0x2c) != 0) {
                func_0209017c(G68, 4, old + 0x2fu);
            }
            DS_FIELD_W(ds_ptr, self, 0x80c, 0);
            return;
        }
        if (found == 0) {
            return;
        }
        if (old != 0) {
            return;
        }
        DS_FIELD_W(ds_ptr, self, 0x80c, found);
        if (DS_FIELD_R(u8, found, 0x1e) != 0) {
            func_020675d8(GSH + 0x28u, DS_FIELD_R(u8, found, 0x1e));
        }
        if (DS_FIELD_R(u8, found, 0x2d) != 0) {
            func_02090140(G68, 4, found + 0x2fu);
        } else {
            func_02090124(G68, 4, found + 0x2fu);
        }
    }
}
