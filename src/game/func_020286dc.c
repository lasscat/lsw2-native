/* Converted from lsw2-cpp (func_020286dc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* The OwnerLink base is embedded at +4 of an Owner, so links point at owner+4;
 * casting back subtracts 4 (NULL stays NULL). Every field is read at its ARM
 * byte offset through ds_ptr; the three virtuals use the frozen vtable slots. */
static inline ds_ptr ref_owner(ds_ptr link) {
    return (link != 0u) ? link - 4u : 0u;
}

/* Owner field offsets: fd4 0xd4, fd8 0xd8, fe0 0xe0, f148 0x148, f180 0x180.
 * Ref: f0 0x00 (link), fc 0x0c. */
void func_020286dc(ds_ptr self_va, s32 flag) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr values_va = ds_stack_alloc(12u);
    ds_ptr link = DS_FIELD_R(ds_ptr, self_va, 0x00u);
    ds_ptr owner = ref_owner(link);
    ds_ptr src;
    s32 saved;
    s32 val;
    u16 type;
    u16 t;

    type = DS_FIELD_R(u16, owner, 0x180u);
    if (type == 0x11u && flag != 0) {
        ds_stack_restore(mark);
        return;
    }
    if (type == (u16) DS_FIELD_R(s32, self_va, 0x0cu) && flag == 0) {
        ds_stack_restore(mark);
        return;
    }

    src = DS_FIELD_R(ds_ptr, owner, 0x148u);
    saved = (src != 0u) ? DS_FIELD_R(s32, src, 0u) : 0;

    if (flag != 0 && owner != 0u && DS_FIELD_R(ds_ptr, owner, 0xe0u) != 0u) {
        func_02064fa0(DS_FIELD_R(ds_ptr, owner, 0xe0u));
    }

    val = (flag != 0) ? 0x11 : DS_FIELD_R(s32, self_va, 0x0cu);
    DS_VCALL(owner, 0x30u, void (*)(ds_ptr, s32, s32), owner, val, 0);

    if (flag == 0) {
        t = DS_FIELD_R(u16, owner, 0x180u);
        func_020ab40c((s32) (owner + 0xd8u), func_0201ca1c(t));
        func_0201c778(values_va);
        func_02006220(owner, values_va);
        func_020ab574(owner + 0xd8u, (s32) values_va, 1);
    }

    DS_VCALL(owner, 0x34u, void (*)(ds_ptr, s32), owner, 1);
    DS_VCALL(owner, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32),
             owner, 0x19, 0, 1, 0);
    func_0209f948(owner + 0xd4u, saved);
    ds_stack_restore(mark);
}
