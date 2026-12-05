/* Converted from lsw2-cpp (func_020c0d7c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020c0d7c(ds_ptr self) {
    u32    tex_size  = DS_FIELD_R(u32, self, 0x2Cu);
    u32    tex_key   = (u32) DS_ICALL(DS_GLOBAL(ds_ptr, NNS_GfdDefaultFuncAllocTexVram), s32 (*)(s32, s32, s32), (s32) tex_size, 0, 0);
    DS_FIELD_W(u32, self, 0x48u, tex_key);
    ds_ptr tex_vram  = DS_FIELD_R(ds_ptr, self, 0x18u);
    DC_FlushRange(tex_vram, tex_size);
    u32    tex_banks = (u32) (tex_key << 16) >> 13;
    DS_FIELD_W(u32, self, 0x34u, tex_banks);
    (void) NNS_GfdRegisterNewVramTransferTask(0, (s32) tex_banks, (s32) tex_vram, (s32) tex_size);

    u32 pltt_size = DS_FIELD_R(u32, self, 0x30u);
    if (pltt_size != 0u) {
        u32    pltt_bytes = pltt_size << 1;
        u32    pltt_key   = (u32) DS_ICALL(DS_GLOBAL(ds_ptr, NNS_GfdDefaultFuncAllocPlttVram), s32 (*)(s32, s32, s32), (s32) pltt_bytes, 0, 0);
        DS_FIELD_W(u32, self, 0x4Cu, pltt_key);
        ds_ptr pltt_vram  = DS_FIELD_R(ds_ptr, self, 0x1Cu);
        DC_FlushRange(pltt_vram, pltt_bytes);
        u32    pltt_banks = (u32) (pltt_key << 16) >> 13;
        DS_FIELD_W(u32, self, 0x38u, pltt_banks);
        (void) NNS_GfdRegisterNewVramTransferTask(1, (s32) pltt_banks, (s32) pltt_vram, (s32) pltt_bytes);
    }

    DS_FIELD_W(u8, self, 0x15u, 1u);
}
