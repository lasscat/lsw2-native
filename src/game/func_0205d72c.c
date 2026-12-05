/* Converted from lsw2-cpp (func_0205d72c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// The vtable address point of the derived class lives in the ROM data; only its
// address is stored here (literal .L_0205d760 -> data_020fe5dc). Partial
// interface: the observed virtual at slot 0x18 is lowered to DS_VCALL.

ds_ptr func_0205d72c(ds_ptr obj) {
    DS_FIELD_W(ds_ptr, obj, 0, DS_ADDR(data_020fe5dc));
    DS_VCALL(obj, 0x18u, void (*)(ds_ptr), obj);
    func_0205df2c(obj + 0x14);
    func_0205d3f4(obj);
    return obj;
}
