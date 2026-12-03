/* Converted from lsw2-cpp (func_0200c38c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0200c38c (180 bytes). */
void func_0200c38c(ds_ptr arg0) {
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr sp0_va  = ds_stack_alloc(64u);
    u32 var_r5;
    ds_ptr var_r6;
    ds_ptr var_r7;

    var_r7 = arg0;
    NNS_G3dGeFlushBuffer();
    var_r5 = 0;
    DS_MMIO_W32(DS_REG_MTX_MODE, 0u);
    DS_MMIO_W32(DS_REG_MTX_PUSH, 0u);
    DS_MMIO_W32(DS_REG_MTX_IDENTITY, 0u);
    DS_MMIO_W32(DS_REG_MTX_MODE, 2u);
    var_r6 = var_r7 + 0x39Cu;
    do {
        if (DS_FIELD_R(u8, var_r7, 0x3CD) != 0) {
            DS_FIELD_W(s8, var_r7, 0x3CC, 1);
            DS_MMIO_W32(DS_REG_MTX_RESTORE, (u32)DS_FIELD_R(u8, var_r7, 0x3CE));
            do {
            } while (G3X_GetClipMtx(sp0_va) != 0);
            MTX_Copy44To43_(sp0_va, var_r6);
        }
        var_r5 += 1u;
        var_r7 += 0x38u;
        var_r6 += 0x38u;
    } while (var_r5 < 0xAu);
    DS_MMIO_W32(DS_REG_MTX_MODE, 0u);
    DS_MMIO_W32(DS_REG_MTX_POP, 1u);
    DS_MMIO_W32(DS_REG_MTX_MODE, 2u);
    func_020cf528(DS_ADDR(data_027e02bc));
    ds_stack_restore(sp_mark);
}
