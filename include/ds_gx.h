/*
 * lsw2-native: Internal Graphics / G3D / GFD HLE Bridges (M4.3b).
 */
#ifndef LSW2_DS_GX_H
#define LSW2_DS_GX_H

#include "ds_types.h"

#ifdef __cplusplus
extern "C" {
#endif

void ds_g3x_init(void);
void ds_gx_vram_transfer(u32 type, ds_ptr src_va, u32 dst_off, u32 size);
void ds_g3d_ge_buffer_op_n(u32 op, ds_ptr args, u32 num);
void ds_g3d_ge_flush_buffer(void);
void ds_g3d_glb_flush_vp(void);

#ifdef __cplusplus
}
#endif

#endif /* LSW2_DS_GX_H */
