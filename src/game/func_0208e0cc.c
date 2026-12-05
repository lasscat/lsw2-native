/* Converted from lsw2-cpp (func_0208e0cc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0208e0cc (196 bytes).
 *
 * r0 = payload, r1 = sentinel, r2 = list.  sp+0 is a 0x38-byte stack list;
 * func_0205d6f8(sp, 10) initialises it.  The word at +0x04 is the list head.
 * All three virtual calls load the vtable point from [obj+0] and call the
 * word at vtable+0x10 (slot 0x10) with r0 = receiver, r1 = payload.
 */
void func_0208e0cc(u32 payload, ds_ptr sentinel, ds_ptr list) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr local = ds_stack_alloc(0x38u);

    func_0205d6f8(local, 0xa);

    while (DS_FIELD_R(u32, list, 4) != sentinel) {
        ds_ptr head = DS_FIELD_R(ds_ptr, list, 4);
        DS_VCALL(local, 0x10u, void (*)(ds_ptr, u32), local,
                 DS_FIELD_R(u32, head, 0));
        func_0205d4c8(list, head);
    }

    DS_VCALL(list, 0x10u, void (*)(ds_ptr, u32), list, payload);

    while (DS_FIELD_R(u32, local, 4) != 0) {
        ds_ptr head = DS_FIELD_R(ds_ptr, local, 4);
        DS_VCALL(list, 0x10u, void (*)(ds_ptr, u32), list,
                 DS_FIELD_R(u32, head, 0));
        func_0205d4c8(local, head);
    }

    func_0205d72c(local);
    ds_stack_restore(mark);
}
