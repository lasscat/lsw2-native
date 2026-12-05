/* Converted from lsw2-cpp (func_020c09b0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

static void write_extents_and_vecs(ds_ptr self, s32 ext_a, s32 ext_b,
                                   s32 x0, s32 y0, s32 z0,
                                   s32 x1, s32 y1, s32 z1) {
    DS_FIELD_W(s32, self, 0x3Cu, ext_a);
    DS_FIELD_W(s32, self, 0x40u, ext_b);
    DS_FIELD_W(s32, self, 0x50u, x0);
    DS_FIELD_W(s32, self, 0x54u, y0);
    DS_FIELD_W(s32, self, 0x58u, z0);
    DS_FIELD_W(s32, self, 0x5Cu, x1);
    DS_FIELD_W(s32, self, 0x60u, y1);
    DS_FIELD_W(s32, self, 0x64u, z1);
}

void func_020c09b0(ds_ptr self, ds_ptr res) {
    ds_ptr tex = NNS_G3dGetTex(res);
    ds_ptr set = (ds_ptr) func_020c6578((s32) res);
    u16    mdl_ofs_entry = DS_FIELD_R(u16, set, 0x0Eu);
    ds_ptr mdl = set + DS_FIELD_R(u32, set + mdl_ofs_entry, 0x0Cu);

    u32 ofs_sbc = DS_FIELD_R(u32, mdl, 0x04u);
    u32 ofs_mat = DS_FIELD_R(u32, mdl, 0x08u);
    s32 n       = (s32) (ofs_mat - ofs_sbc);
    DS_FIELD_W(u8, self, 0x68u, 0u);
    for (s32 i = 0; i < n; i++) {
        if (DS_FIELD_R(u8, mdl + ofs_sbc + (u32) i, 0u) == 7u) {
            DS_FIELD_W(u8, self, 0x68u, 1u);
            break;
        }
    }

    u32    tex_size  = (u32) DS_FIELD_R(u16, tex, 0x0Cu) << 3;
    u32    pltt_size = (u32) DS_FIELD_R(u16, tex, 0x30u) << 2;
    ds_ptr tex_src   = tex + DS_FIELD_R(u32, tex, 0x14u);
    ds_ptr pltt_src  = tex + DS_FIELD_R(u32, tex, 0x38u);

    ds_ptr tex_data = func_0205e818(tex_size, 3u, 4);
    DS_FIELD_W(ds_ptr, self, 0x18u, tex_data);
    (void) func_0205e6e0((s32) tex_data, (s32) tex_src, (s32) tex_size);
    DS_FIELD_W(u32, self, 0x2Cu, tex_size);

    if (pltt_size != 0u) {
        u32    pltt_bytes = pltt_size << 1;
        ds_ptr pltt_data  = func_0205e818(pltt_bytes, 3u, 4);
        DS_FIELD_W(ds_ptr, self, 0x1Cu, pltt_data);
        (void) func_0205e6e0((s32) pltt_data, (s32) pltt_src, (s32) pltt_bytes);
    }
    DS_FIELD_W(u32, self, 0x30u, pltt_size);

    s16 box_w         = DS_FIELD_R(s16, mdl, 0x32u);
    s16 box_h         = DS_FIELD_R(s16, mdl, 0x34u);
    s16 box_d         = DS_FIELD_R(s16, mdl, 0x36u);
    s32 box_pos_scale = DS_FIELD_R(s32, mdl, 0x38u);

    s32 x = (s32) ((u64) ((s64) box_w * (s64) box_pos_scale + (s64) 0x800) >> 12);
    s32 y = (s32) ((u64) ((s64) box_h * (s64) box_pos_scale + (s64) 0x800) >> 12);
    s32 z = (s32) ((u64) ((s64) box_d * (s64) box_pos_scale + (s64) 0x800) >> 12);

    if (x == 0) {
        if (DS_FIELD_R(u8, self, 0x68u) != 0u) {
            x = z;
            z = 0;
        } else {
            write_extents_and_vecs(
                self, z, y,
                0, y >> 1, z >> 1,
                0, y >> 1, ((s32) (0u - (u32) z)) >> 1
            );
        }
    }
    if (y == 0) {
        if (DS_FIELD_R(u8, self, 0x68u) != 0u) {
            y = z;
            z = 0;
        } else {
            write_extents_and_vecs(
                self, x, z,
                x >> 1, 0, z >> 1,
                x >> 1, 0, ((s32) (0u - (u32) z)) >> 1
            );
        }
    }
    if (z == 0) {
        write_extents_and_vecs(
            self, x, y,
            x >> 1, ((s32) (0u - (u32) y)) >> 1, 0,
            x >> 1, y >> 1, 0
        );
    }

    ds_ptr entry           = tex + 0x3Cu + DS_FIELD_R(u16, tex, 0x42u);
    u32    tex_image_param = DS_FIELD_R(u32, entry, 0x04u);
    u32    extra_param     = DS_FIELD_R(u32, entry, 0x08u);
    s32    width           = (s32) (extra_param & 0x7FFu);
    s32    height          = (s32) ((extra_param >> 11) & 0x7FFu);
    s32    format          = (s32) ((tex_image_param >> 26) & 7u);

    DS_FIELD_W(s32, self, 0x20u, width);
    DS_FIELD_W(s32, self, 0x24u, height);
    DS_FIELD_W(s32, self, 0x44u, format);

    u16 s_shift = 0u;
    while (s_shift < 16u && (((u32) width >> (s_shift + 3u)) & 1u) == 0u) {
        s_shift++;
    }
    DS_FIELD_W(u16, self, 0x28u, s_shift);

    u16 t_shift = 0u;
    while (t_shift < 16u && (((u32) height >> (t_shift + 3u)) & 1u) == 0u) {
        t_shift++;
    }
    DS_FIELD_W(u16, self, 0x2Au, t_shift);

    DS_FIELD_W(s32, self, 0x20u, (s32) (((u32) width << 12) - 1u));
    DS_FIELD_W(s32, self, 0x24u, (s32) (((u32) height << 12) - 1u));
}
