/* Converted from lsw2-cpp (func_0200fa74) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Obj {
    ds_ptr vtable;
    ds_ptr f04;} Obj;

void func_0200fa74(ds_ptr self) {
    ds_ptr node = *(ds_ptr *) (self + 4);

    while (node != 0) {
        ds_ptr obj = *(ds_ptr *) node;
        if (obj != 0) {
            DS_VCALL(obj, 0x04u, void (*)(ds_ptr), obj);
        }
        node = *(ds_ptr *) (self + 4);
    }
    DS_VCALL(self, 0x18u, void (*)(ds_ptr), self);
    if (self == (ds_ptr) DS_ADDR(data_021019f4)) {
        func_0205e234(DS_ADDR(data_02101b38));
        func_0205d7a4(DS_ADDR(data_027e0308));
    }
}
