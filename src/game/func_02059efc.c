/* Converted from lsw2-cpp (func_02059efc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u32 func_02059efc(ds_ptr src_va, ds_ptr dst) {
    u32 word;
    u32 kind;
    u32 size;

    word = DS_FIELD_R(u32, src_va, 0x0);
    kind = ((word << 24) >> 28) & ~8u;
    size = word >> 8;

    switch (kind) {
        case 0:
            func_0205e6e0((s32) dst, (s32) (src_va + 4), (s32) size);
            break;
        case 2:
            func_020cf544(src_va, dst);
            break;
        case 6: {
            ds_ptr mark    = ds_stack_mark();
            ds_ptr size_va = ds_stack_alloc(4u);
            DS_FIELD_W(u32, size_va, 0u, size);
            func_01ff8000(src_va + 4, dst, size_va);
            ds_stack_restore(mark);
            break;
        }
        case 8:
            break;
    }
    if (((word << 24) >> 28) & 8u) {
        func_02059fa8(dst, size);
    }
    return size;
}
