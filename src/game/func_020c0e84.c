/* Converted from lsw2-cpp (func_020c0e84) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020c0e84(ds_ptr self) {
    if (DS_FIELD_R(u8, self, 0x15u) != 0u) {
        DS_VCALL(self, 0x08u, void (*)(ds_ptr), self);
    }
    func_0205e860(DS_FIELD_R(s32, self, 0x18u));
    if (DS_FIELD_R(u32, self, 0x30u) != 0u) {
        func_0205e860(DS_FIELD_R(s32, self, 0x1Cu));
    }
    DS_FIELD_W(u32, self, 0x18u, 0u);
    DS_FIELD_W(u32, self, 0x1Cu, 0u);

    u32    id   = DS_FIELD_R(u32, self, 0x04u);
    ds_ptr list = DS_ADDR(data_0211179c);
    ds_ptr tail = DS_FIELD_R(ds_ptr, list, 0x7BCu);
    ds_ptr node = (DS_FIELD_R(u32, list, 0x7B4u) != 0u) ? DS_FIELD_R(ds_ptr, list, 0x7B8u) : tail;

    while (node != tail) {
        if (id == DS_FIELD_R(u32, node, 0x04u)) {
            ds_ptr prev = DS_FIELD_R(ds_ptr, node, 0x70u);
            ds_ptr next = DS_FIELD_R(ds_ptr, node, 0x6Cu);
            if (prev != 0u) {
                DS_FIELD_W(ds_ptr, prev, 0x6Cu, next);
            }
            if (next != 0u) {
                DS_FIELD_W(ds_ptr, next, 0x70u, prev);
            }
            if (node == DS_FIELD_R(ds_ptr, list, 0x7B8u)) {
                DS_FIELD_W(ds_ptr, list, 0x7B8u, next);
            }
            DS_FIELD_W(ds_ptr, node, 0x6Cu, DS_FIELD_R(ds_ptr, list, 0x7C0u));
            DS_FIELD_W(ds_ptr, list, 0x7C0u, node);
            DS_FIELD_W(u32, list, 0x7B4u, DS_FIELD_R(u32, list, 0x7B4u) - 1u);
            return;
        }
        node = DS_FIELD_R(ds_ptr, node, 0x6Cu);
    }
}
