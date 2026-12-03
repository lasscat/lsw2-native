/* Converted from lsw2-cpp (func_02090c1c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    STATE_READY = 4,
    SLOT_COUNT  = 4,
};

/* Per-frame update of an object: clears the pending flag when the global state reaches 4, runs the
   sub-updates if a child (+0x68) is attached, then notifies each of the 4 slot pointers (+0x4c). */
void func_02090c1c(ds_ptr obj_va) {
    u8 *obj = (obj_va != 0u) ? DS_PTR(u8, obj_va) : NULL;
    s32 state; /* global state value, 0 if no global block */
    s32 i;

    if (obj[0x48] != 0 &DS_ADDR(data_02106d90)[0xc28] != 0) {
        state = DS_GLOBAL(ds_ptr, data_02102900) != NULL ? DS_GLOBAL(ds_ptr, data_02102900)[1] : 0;
        if (state == STATE_READY) {
            func_0208cecc((s32) DS_GLOBAL(ds_ptr, data_02102900));
            obj[0x48] = 0;
        }
    }
    if (*(void **) (obj + 0x68) != NULL) {
        func_02093700(obj);
        func_02093a00(obj);
        func_0208fb24(*(void **) (obj + 0x68));
        if (obj[0x925] != 0) {
            func_0209289c(obj);
            obj[0x925] = 0;
        } else if (*(s32 *) (obj + 0x928) != 0) {
            func_020927f0(obj);
            *(s32 *) (obj + 0x928) = 0;
        }
        if (DS_ADDR(data_021027f8)[0x2a] == 0) {
            func_02091688(obj);
        }
        func_020914d0(obj);
        func_0209679c(obj);
        func_02091604(obj);
        for (i = 0; i < SLOT_COUNT; i++) {
            void *slot = ((void **) (obj + 0x4c))[i];
            if (slot != NULL) {
                func_0200e890(slot, DS_ADDR(data_021019f4));
            }
        }
    }
    func_020612ac(DS_ADDR(data_027e03a0));
    func_0208d5dc(obj + 0x94);
}
