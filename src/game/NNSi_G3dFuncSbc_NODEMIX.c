/* Converted from lsw2-cpp (NNSi_G3dFuncSbc_NODEMIX) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    FX32_SHIFT          = 12,
    RATIO_TO_FX32_SHIFT = 4,
    NODEMIX_HEADER_SIZE = 3u,
    NODEMIX_ENTRY_SIZE  = 3u,
    EVP_CACHE_STRIDE    = 100u,
    EVP_MTX_STRIDE      = 84u,
    EVP_MTX_INVM_OFF    = 0u,
    EVP_MTX_INVN_OFF    = 48u,
    GX_MTXMODE_PROJECTION      = 0u,
    GX_MTXMODE_POSITION        = 1u,
    GX_MTXMODE_POSITION_VECTOR = 2u
};

static inline s32 bitvec_check(ds_ptr vec_va, u32 idx) {
    u32 word = DS_FIELD_R(u32, vec_va, (idx >> 5) << 2);
    return (word & (1u << (idx & 31u))) ? 1 : 0;
}

static inline void bitvec_set(ds_ptr vec_va, u32 idx) {
    u32 off  = (idx >> 5) << 2;
    u32 word = DS_FIELD_R(u32, vec_va, off);
    DS_FIELD_W(u32, vec_va, off, word | (1u << (idx & 31u)));
}

void NNSi_G3dFuncSbc_NODEMIX(ds_ptr rs_va, u32 opt) {
    (void)opt;
    ds_ptr mark    = ds_stack_mark();
    ds_ptr sum_va  = ds_stack_alloc(96u);
    ds_ptr sum_m   = sum_va;
    ds_ptr sum_n   = sum_va + 48u;
    s32 *sm        = DS_PTR(s32, sum_m);
    s32 *sn        = DS_PTR(s32, sum_n);
    ds_ptr r_obj   = DS_FIELD_R(ds_ptr, rs_va, 0x04u);
    ds_ptr res_mdl = DS_FIELD_R(ds_ptr, r_obj, 0x04u);
    ds_ptr evp_va  = res_mdl + DS_FIELD_R(u32, res_mdl, 0x10u);
    ds_ptr c_va    = DS_FIELD_R(ds_ptr, rs_va, 0x00u);
    u32 num        = DS_FIELD_R(u8, c_va, 2u);
    ds_ptr p_va    = c_va + NODEMIX_HEADER_SIZE;
    ds_ptr vec_va  = 0u;
    s64 weight     = 0;

    MIi_CpuClearFast(0u, sum_va, 96u);
    NNS_G3dGeFlushBuffer();

    DS_MMIO_W32(DS_REG_MTX_MODE, GX_MTXMODE_PROJECTION);
    DS_MMIO_W32(DS_REG_MTX_STORE, 1u);
    DS_MMIO_W32(DS_REG_MTX_IDENTITY, 0u);
    DS_MMIO_W32(DS_REG_MTX_MODE, GX_MTXMODE_POSITION_VECTOR);

    for (u32 i = 0u; i < num; i++) {
        u32 idx_node  = DS_FIELD_R(u8, p_va, 1u);
        s32 is_cached = bitvec_check(rs_va + 0xCCu, idx_node);
        ds_ptr pos_va = DS_ADDR(data_02113a5c) + idx_node * EVP_CACHE_STRIDE;

        if (!is_cached) {
            bitvec_set(rs_va + 0xCCu, idx_node);
            DS_MMIO_W32(DS_REG_MTX_RESTORE, DS_FIELD_R(u8, p_va, 0u));
            DS_MMIO_W32(DS_REG_MTX_MODE, GX_MTXMODE_POSITION);
            G3_MultMtx43((s32)(evp_va + idx_node * EVP_MTX_STRIDE + EVP_MTX_INVM_OFF));
        }

        if (i != 0u) {
            const s32 *vm = DS_PTR(const s32, vec_va);
            for (u32 k = 0u; k < 9u; k++) {
                sn[k] += (s32)((weight * (s64)vm[k]) >> FX32_SHIFT);
            }
        }

        if (!is_cached) {
            while (G3X_GetClipMtx(pos_va) != 0) {
            }
            DS_MMIO_W32(DS_REG_MTX_MODE, GX_MTXMODE_POSITION_VECTOR);
            G3_MultMtx33((s32)(evp_va + idx_node * EVP_MTX_STRIDE + EVP_MTX_INVN_OFF));
        }

        weight = (s64)(DS_FIELD_R(u8, p_va, 2u) << RATIO_TO_FX32_SHIFT);
        {
            const s32 *pm = DS_PTR(const s32, pos_va);
            for (u32 r = 0u; r < 4u; r++) {
                for (u32 c = 0u; c < 3u; c++) {
                    sm[r * 3u + c] += (s32)((weight * (s64)pm[r * 4u + c]) >> FX32_SHIFT);
                }
            }
        }

        p_va += NODEMIX_ENTRY_SIZE;
        vec_va = DS_ADDR(data_02113a9c) + idx_node * EVP_CACHE_STRIDE;
        if (!is_cached) {
            while (G3X_GetVectorMtx(vec_va) != 0) {
            }
        }
    }

    if (vec_va != 0u) {
        const s32 *vm = DS_PTR(const s32, vec_va);
        for (u32 k = 0u; k < 9u; k++) {
            sn[k] += (s32)((weight * (s64)vm[k]) >> FX32_SHIFT);
        }
    }

    G3_LoadMtx43((s32)sum_n);
    DS_MMIO_W32(DS_REG_MTX_MODE, GX_MTXMODE_POSITION);
    G3_LoadMtx43((s32)sum_m);

    DS_MMIO_W32(DS_REG_MTX_MODE, GX_MTXMODE_PROJECTION);
    DS_MMIO_W32(DS_REG_MTX_RESTORE, 1u);
    DS_MMIO_W32(DS_REG_MTX_MODE, GX_MTXMODE_POSITION_VECTOR);
    DS_MMIO_W32(DS_REG_MTX_STORE, DS_FIELD_R(u8, c_va, 1u));
    DS_FIELD_W(ds_ptr, rs_va, 0x00u, c_va + NODEMIX_ENTRY_SIZE * (num + 1u));
    ds_stack_restore(mark);
}
