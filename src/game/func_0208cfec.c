/* Converted from lsw2-cpp (func_0208cfec) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable class Entity to DS_VCALL (slot byte offset 0x24). */

s32 func_0208cfec(ds_ptr arg0_va, s32 arg1, ds_ptr arg2_va) {
    ds_ptr sub = arg0_va + (u32) 0x2cu;
    ds_ptr base = DS_ADDR(data_0210930c);
    u32 i;
    ds_ptr e;

    switch (arg1) {
        case 7:
            for (i = 0; i < 4u; i++) {
                e = DS_FIELD_R(ds_ptr, base + (u32) i * 4u, 0x4cu);
                if (e != 0u) {
                    DS_FIELD_W(u8, e, 0x5d6u, 1);
                    DS_FIELD_W(u16, e, 0x1a8u, (u16) (DS_FIELD_R(u16, e, 0x1a8u) | 0x10u));
                    DS_FIELD_W(u32, e, 0x8u, DS_FIELD_R(u32, e, 0x8u) | 0x200u);
                    if (DS_FIELD_R(u8, e, 0x40u) != 0u) {
                        /* vcall: r0=e, r1=0, r2=1, r3=0, [sp]=0 */
                        DS_VCALL(e, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), e, 0, 1, 0, 0);
                    }
                }
            }
            func_0208bf58((s32) sub);
            return 1;
        case 17:
            DS_FIELD_W(u32, arg0_va, 0xa4u, DS_FIELD_R(u32, arg0_va, 0xa4u) | 0x2u);
            return 1;
        case 25:
            func_0208b374(sub, (u32) DS_FIELD_R(s32, arg2_va, 0u));
            return 1;
        case 26:
            func_0208b3f0(sub, DS_FIELD_R(s32, arg2_va, 0u));
            return 1;
        case 18:
            func_0208bf74(sub);
            return 1;
        case 19:
            func_0208bfec(sub);
            game_state_push_slot(0);
            func_0208aaf0(sub);
            game_state_pop_slot();
            return 1;
        case 20:
            func_0208b54c(sub, DS_FIELD_R(ds_ptr, arg2_va, 0u));
            return 1;
        case 21:
            /* ldm r0,{r1,r2,r3}: three word loads from arg2_va */
            func_0208c024(sub, DS_FIELD_R(s32, arg2_va, 0u),
                          (s8) DS_FIELD_R(s32, arg2_va, 4u),
                          (s8) DS_FIELD_R(s32, arg2_va, 8u));
            return 1;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 22:
        case 23:
        case 24:
        default:
            return 0;
    }
}
