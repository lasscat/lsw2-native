/* Converted from lsw2-cpp (func_020bd5d4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct VTableSlots {
    ds_ptr m0;
    ds_ptr m1;
    ds_ptr m2;} VTableSlots;

typedef struct Obj {
    ds_ptr vtable;
    u8 pad[0x64];
    u32 f68;
    u32 f6c;
    u32 f70;} Obj;

ds_ptr func_020bd5d4(ds_ptr arg0) {
    ds_ptr obj;

    switch (*(u16 *) arg0) {
        case 0:
            obj = (ds_ptr) func_0205e80c(0x68, 3, 4);
            if (obj == 0) {
                break;
            }
            func_020bd534(obj, 0);
            *(void **) obj = (void *) DS_ADDR(data_0210117c);
            break;
        case 1:
            obj = (ds_ptr) func_0205e80c(0x74, 3, 4);
            if (obj == 0) {
                break;
            }
            func_020bd534(obj, 3);
            *(void **) obj = (void *) DS_ADDR(data_02101154);
            obj->f68       = 0;
            obj->f6c       = 0;
            obj->f70       = 0;
            break;
        case 2:
            obj = (ds_ptr) func_0205e80c(0x70, 3, 4);
            if (obj == 0) {
                break;
            }
            func_020bd534(obj, 0);
            *(void **) obj = (void *) DS_ADDR(data_02101190);
            obj->f68       = 0;
            obj->f6c       = 0;
            break;
        case 3:
            obj = (ds_ptr) func_0205e80c(0x78, 3, 4);
            if (obj == 0) {
                break;
            }
            func_020bd534(obj, 3);
            *(void **) obj = (void *) DS_ADDR(data_02101140);
            obj->f68       = 0;
            obj->f6c       = 0;
            obj->f70       = 0;
            break;
    }
    DS_VCALL(obj, 0x08u, void (*)(ds_ptr, ds_ptr), obj, arg0);
    return obj;
}
