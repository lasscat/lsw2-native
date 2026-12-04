/*
 * lsw2-native: Pure C11 NitroSDK MI Memory Copy & FIFO Send HLE Helpers.
 *
 * Verified instruction-for-instruction against delinked USA ARM9 objects:
 *   - MIi_CpuSend32 (0x020cf20c, 28 B): advancing 32-bit loads -> fixed MMIO dst
 *   - func_020cf27c (0x020cf27c, 64 B, MIi_CpuCopyFast): ascending 32-bit word copy
 *   - MI_CpuCopy8   (0x020cf3dc): ascending byte copy
 */
#include "ds_compat.h"
#include "game_protos.h"

void MIi_CpuSend32(ds_ptr src, u32 dst_mmio, u32 size) {
    ds_ptr end = src + size;
    for (ds_ptr cur = src; cur < end; cur += 4u) {
        DS_MMIO_W32(dst_mmio, *DS_PTR(u32, cur));
    }
}

void func_020cf27c(ds_ptr src, ds_ptr dst, u32 size) {
    ds_ptr dst_end = dst + size;
    for (ds_ptr cur_dst = dst, cur_src = src; cur_dst < dst_end; cur_dst += 4u, cur_src += 4u) {
        *DS_PTR(u32, cur_dst) = *DS_PTR(u32, cur_src);
    }
}

void MI_CpuCopy8(ds_ptr src, ds_ptr dst, u32 size) {
    for (u32 i = 0u; i < size; i++) {
        *DS_PTR(u8, dst + i) = *DS_PTR(u8, src + i);
    }
}
