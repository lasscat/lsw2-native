/*
 * lsw2-native: Pure C11 Engine Sprite-List / Object-List SDK Helpers (0x020c09xx/0fxx).
 *
 * Verified against USA ARM9 binary and ../lsw2-cpp/src/auto/.
 * Completely decoupled from lsw2game.
 */
#include "ds_compat.h"
#include "game_protos.h"
#include "ds_gx.h"

/* --------------------------------------------------------------------------
 * Object / Node Initialization & VCall Helpers
 * -------------------------------------------------------------------------- */

void func_020c099c(ds_ptr obj) {
    DS_VCALL(obj, 0x0Cu, void (*)(ds_ptr), obj);
}

static void engine_init_node(ds_ptr node, u32 arg) {
    DS_VCALL(node, 0x00u, void (*)(ds_ptr, u32), node, arg);
    u8 flag14 = DS_FIELD_R(u8, node, 0x14u);
    if (flag14 != 0u) {
        DS_VCALL(node, 0x04u, void (*)(ds_ptr), node);
        DS_FIELD_W(u8, node, 0x15u, 1u);
    } else {
        DS_FIELD_W(u8, node, 0x15u, 0u);
    }
    DS_FIELD_W(u32, node, 0x0Cu, 0u);
    DS_FIELD_W(u32, node, 0x10u, 0u);
}

void func_020c0f68(void) {
    s32    idx = 0;
    ds_ptr cur = DS_FIELD_R(ds_ptr, DS_ADDR(data_0211179c), 0x7C0u);
    while (cur != 0u) {
        DS_FIELD_W(s32, cur, 0x04u, idx);
        cur = DS_FIELD_R(ds_ptr, cur, 0x6Cu);
        idx++;
    }
}

ds_ptr func_020c0fd0(ds_ptr list, u32 id, u32 arg2, u8 arg3) {
    u32    count = DS_FIELD_R(u32, list, 0x7B4u);
    ds_ptr head  = DS_FIELD_R(ds_ptr, list, 0x7B8u);
    ds_ptr tail  = DS_FIELD_R(ds_ptr, list, 0x7BCu);
    ds_ptr node  = (count != 0u) ? head : tail;

    while (node != tail) {
        if (DS_FIELD_R(u32, node, 0x08u) == id) {
            return node;
        }
        node = DS_FIELD_R(ds_ptr, node, 0x6Cu);
    }

    node = DS_FIELD_R(ds_ptr, list, 0x7C0u);
    DS_FIELD_W(ds_ptr, list, 0x7C0u, DS_FIELD_R(ds_ptr, node, 0x6Cu));

    ds_ptr tail_prev = DS_FIELD_R(ds_ptr, tail, 0x70u);
    if (tail_prev != 0u) {
        DS_FIELD_W(ds_ptr, tail_prev, 0x6Cu, node);
    }
    DS_FIELD_W(ds_ptr, node, 0x70u, tail_prev);
    DS_FIELD_W(ds_ptr, node, 0x6Cu, tail);
    DS_FIELD_W(ds_ptr, tail, 0x70u, node);

    if (tail == head || count == 0u) {
        DS_FIELD_W(ds_ptr, node, 0x70u, tail);
        DS_FIELD_W(ds_ptr, list, 0x7B8u, node);
    }
    DS_FIELD_W(u32, list, 0x7B4u, count + 1u);
    DS_FIELD_W(u32, node, 0x08u, id);
    DS_FIELD_W(u8, node, 0x14u, arg3);
    DS_FIELD_W(u32, node, 0x0Cu, 0u);
    DS_FIELD_W(u32, node, 0x10u, 0u);
    engine_init_node(node, arg2);
    return node;
}

/* --------------------------------------------------------------------------
 * Sprite Queue Depth Sorting (func_020c0f98 -> 0x020c1090)
 * -------------------------------------------------------------------------- */

static s32 engine_fx_mul(s32 a, s32 b) {
    return (s32)(((s64)a * b + 0x800) >> 12);
}

static void engine_mtx44_mul_vec3(s32 *out_xyz, ds_ptr mtx_va, const s32 *in_xyz) {
    const s32 *m = DS_PTR(const s32, mtx_va);
    s32        x = in_xyz[0];
    s32        y = in_xyz[1];
    s32        z = in_xyz[2];
    out_xyz[0]   = (s32)(((s64)x * m[0] + (s64)y * m[4] + (s64)z * m[8]) >> 12) + m[12];
    out_xyz[1]   = (s32)(((s64)x * m[1] + (s64)y * m[5] + (s64)z * m[9]) >> 12) + m[13];
    out_xyz[2]   = (s32)(((s64)x * m[2] + (s64)y * m[6] + (s64)z * m[10]) >> 12) + m[14];
}

static void engine_sort_sprites(ds_ptr ctx, ds_ptr cam, s32 min_order) {
    ds_ptr ent_list = DS_ADDR(data_0210f0f4);
    u32    ctx_cnt  = DS_FIELD_R(u32, ctx, 0xCD8u);

    if (ctx_cnt != 0u) {
        ds_ptr ctx_end  = DS_FIELD_R(ds_ptr, ctx, 0xCE0u);
        ds_ptr end_prev = DS_FIELD_R(ds_ptr, ctx_end, 0x10u);
        DS_FIELD_W(ds_ptr, end_prev, 0x0Cu, DS_FIELD_R(ds_ptr, ctx, 0xCE4u));
        DS_FIELD_W(ds_ptr, ctx_end, 0x10u, 0u);
        DS_FIELD_W(ds_ptr, ctx, 0xCE4u, DS_FIELD_R(ds_ptr, ctx, 0xCDCu));
        DS_FIELD_W(u32, ctx, 0xCD8u, 0u);
        DS_FIELD_W(ds_ptr, ctx, 0xCDCu, 0u);
    }

    const s16 *sincos = DS_PTR(const s16, DS_ADDR(data_020f88c4));
    u16        pitch  = DS_FIELD_R(u16, cam, 0x3Cu);
    u16        yaw    = DS_FIELD_R(u16, cam, 0x3Eu);

    s64 sin_p  = ((s64)sincos[(pitch >> 4) * 2u] * -0x1000 + 0x800) >> 12;
    s32 dir_y  = -(s32)sin_p;
    s32 cos_pn = (s32)(((s64)sincos[(pitch >> 4) * 2u + 1u] * -0x1000 + 0x800) >> 12);
    s32 dir_x  = engine_fx_mul(cos_pn, sincos[(yaw >> 4) * 2u]);
    s32 dir_z  = engine_fx_mul(cos_pn, sincos[(yaw >> 4) * 2u + 1u]);

    s32    cam_x = DS_FIELD_R(s32, cam, 0x24u);
    s32    cam_y = DS_FIELD_R(s32, cam, 0x28u);
    s32    cam_z = DS_FIELD_R(s32, cam, 0x2Cu);
    s32    order = 0x3F;

    u32    ent_cnt = DS_FIELD_R(u32, ent_list, 0x2698u);
    ds_ptr ent_end = DS_FIELD_R(ds_ptr, ent_list, 0x26A0u);
    ds_ptr ent     = (ent_cnt != 0u) ? DS_FIELD_R(ds_ptr, ent_list, 0x269Cu) : ent_end;

    while (ent != ent_end) {
        ds_ptr spr   = DS_FIELD_R(ds_ptr, ent, 0x50u);
        s32    layer = (DS_FIELD_R(s32, ent, 0x6Cu) - 1) >> 7;
        if (spr == 0u || layer <= 0) {
            ent = DS_FIELD_R(ds_ptr, ent, 0x90u);
            continue;
        }
        ds_ptr thing  = DS_FIELD_R(ds_ptr, ent, 0x48u);
        u32    tflags = DS_FIELD_R(u32, thing, 0x384u);
        if ((tflags & 0x40000000u) != 0u) {
            ent = DS_FIELD_R(ds_ptr, ent, 0x90u);
            continue;
        }
        if (layer == 0x1F && (tflags & 1u) != 0u) {
            layer = 0x1E;
        }

        s32 epos[3];
        epos[0] = DS_FIELD_R(s32, ent, 0x24u);
        epos[1] = DS_FIELD_R(s32, ent, 0x28u);
        epos[2] = DS_FIELD_R(s32, ent, 0x2Cu);

        s32 pos[3];
        if ((tflags & 0x20000000u) != 0u) {
            engine_mtx44_mul_vec3(pos, thing + 0x3A0u, epos);
        } else if ((tflags & 0x10u) != 0u) {
            pos[0] = epos[0] + DS_FIELD_R(s32, thing, 0x24u);
            pos[1] = epos[1] + DS_FIELD_R(s32, thing, 0x28u);
            pos[2] = epos[2] + DS_FIELD_R(s32, thing, 0x2Cu);
        } else {
            pos[0] = epos[0];
            pos[1] = epos[1];
            pos[2] = epos[2];
        }

        s32 dx    = pos[0] - cam_x;
        s32 dy    = pos[1] - cam_y;
        s32 dz    = pos[2] - cam_z;
        s32    depth = (s32)(((s64)dir_x * dx + (s64)dir_y * dy + (s64)dir_z * dz + 0x800) >> 12);
        ds_ptr node  = DS_FIELD_R(ds_ptr, ctx, 0xCE4u);
        DS_FIELD_W(ds_ptr, node, 0x00u, ent);
        DS_FIELD_W(s32, node, 0x04u, depth);
        DS_FIELD_W(u8, node, 0x0Au, (u8)layer);
        DS_FIELD_W(u16, node, 0x08u, 0u);
        if (depth < 0) {
            ent = DS_FIELD_R(ds_ptr, ent, 0x90u);
            continue;
        }
        if ((tflags & 0x20u) == 0u) {
            DS_FIELD_W(u16, node, 0x08u, 0x8000u);
        }

        s32    kind   = DS_FIELD_R(s32, spr, 0x44u);
        ds_ptr ctx_hd = DS_FIELD_R(ds_ptr, ctx, 0xCDCu);
        ds_ptr ctx_ed = DS_FIELD_R(ds_ptr, ctx, 0xCE0u);
        ds_ptr at;

        if (layer < 0x1F || kind == 1 || kind == 6) {
            DS_FIELD_W(u8, node, 0x0Bu, (u8)order);
            order--;
            if (order < min_order) {
                order = 0x3F;
            }
            at = (DS_FIELD_R(u32, ctx, 0xCD8u) != 0u) ? ctx_hd : ctx_ed;
            while (at != ctx_ed) {
                if (depth >= DS_FIELD_R(s32, at, 0x04u)) {
                    break;
                }
                at = DS_FIELD_R(ds_ptr, at, 0x0Cu);
            }
            if (layer == 0x1F) {
                DS_FIELD_W(u8, node, 0x0Au, 0x1Eu);
            }
        } else {
            DS_FIELD_W(u8, node, 0x0Bu, 0x3Fu);
            at = ctx_ed;
        }

        if (DS_FIELD_R(u8, thing, 0x395u) != 0u && DS_FIELD_R(u8, ent, 0x8Fu) != 0u) {
            u16 log2tile = DS_FIELD_R(u16, spr, 0x28u);
            u8  log2w    = DS_FIELD_R(u8, thing, 0x392u);
            u8  log2h    = DS_FIELD_R(u8, thing, 0x393u);
            u16 frame    = DS_FIELD_R(u16, ent, 0x8Cu);
            u32 bits     = (u32)log2tile - (u32)log2w;
            u32 row      = (u32)frame >> bits;
            u32 col      = (u32)frame & ((1u << bits) - 1u);
            DS_FIELD_W(s32, ent, 0x7Cu, (s32)(col << ((u32)log2w + 15u)));
            DS_FIELD_W(s32, ent, 0x80u, (s32)(((col + 1u) << ((u32)log2w + 15u)) - 1u));
            DS_FIELD_W(s32, ent, 0x84u, (s32)(row << ((u32)log2h + 15u)));
            DS_FIELD_W(s32, ent, 0x88u, (s32)(((row + 1u) << ((u32)log2h + 15u)) - 1u));
            DS_FIELD_W(u8, ent, 0x8Fu, 0u);
        }

        ds_ptr n        = DS_FIELD_R(ds_ptr, ctx, 0xCE4u);
        ds_ptr at_prev  = DS_FIELD_R(ds_ptr, at, 0x10u);
        u32    cur_cnt  = DS_FIELD_R(u32, ctx, 0xCD8u);

        DS_FIELD_W(ds_ptr, ctx, 0xCE4u, DS_FIELD_R(ds_ptr, n, 0x0Cu));
        if (at_prev != 0u) {
            DS_FIELD_W(ds_ptr, at_prev, 0x0Cu, n);
        }
        DS_FIELD_W(ds_ptr, n, 0x10u, at_prev);
        DS_FIELD_W(ds_ptr, n, 0x0Cu, at);
        DS_FIELD_W(ds_ptr, at, 0x10u, n);
        if (at == ctx_hd || cur_cnt == 0u) {
            DS_FIELD_W(ds_ptr, n, 0x10u, ctx_ed);
            DS_FIELD_W(ds_ptr, ctx, 0xCDCu, n);
        }
        DS_FIELD_W(u32, ctx, 0xCD8u, cur_cnt + 1u);

        ent = DS_FIELD_R(ds_ptr, ent, 0x90u);
    }
}

void func_020c0f98(s32 cam_va, s32 min_order) {
    engine_sort_sprites(DS_ADDR(data_0211179c), (ds_ptr)cam_va, min_order);
}

/* --------------------------------------------------------------------------
 * Sprite Queue Geometry Emission (func_020c0fb8 -> 0x020c1598)
 * -------------------------------------------------------------------------- */

static void engine_ge_cmd1(ds_ptr scratch3, u32 op, u32 v) {
    *DS_PTR(u32, scratch3) = v;
    ds_g3d_ge_buffer_op_n(op, scratch3, 1u);
}

static void engine_ge_cmd2(ds_ptr scratch3, u32 op, u32 a, u32 b) {
    u32 *p = DS_PTR(u32, scratch3);
    p[0]   = a;
    p[1]   = b;
    ds_g3d_ge_buffer_op_n(op, scratch3, 2u);
}

static void engine_ge_vec(ds_ptr scratch3, u32 op, s32 x, s32 y, s32 z) {
    s32 *p = DS_PTR(s32, scratch3);
    p[0]   = x;
    p[1]   = y;
    p[2]   = z;
    ds_g3d_ge_buffer_op_n(op, scratch3, 3u);
}

static void engine_ge_texcoord(ds_ptr scratch3, s32 s, s32 t) {
    u32 packed = (u32)(u16)(s16)(s >> 8) | ((u32)(u16)(s16)(t >> 8) << 16);
    engine_ge_cmd1(scratch3, 0x22u, packed);
}

static void engine_ge_vtx(ds_ptr scratch3, s16 x, s16 y, s16 z) {
    engine_ge_cmd2(scratch3, 0x23u, (u32)(u16)x | ((u32)(u16)y << 16), (u32)(u16)z);
}

static void engine_render_sprites(ds_ptr ctx, ds_ptr cam) {
    if (DS_FIELD_R(u32, DS_ADDR(data_0210f0f4), 0x2698u) == 0u) {
        return;
    }

    const s16 *sincos = DS_PTR(const s16, DS_ADDR(data_020f88c4));
    u16        ang_x  = DS_FIELD_R(u16, cam, 0x3Cu);
    u16        ang_y  = DS_FIELD_R(u16, cam, 0x3Eu);

    ds_ptr sp_end = DS_FIELD_R(ds_ptr, ctx, 0x7BCu);
    ds_ptr sp     = (DS_FIELD_R(s32, ctx, 0x7B4u) != 0) ? DS_FIELD_R(ds_ptr, ctx, 0x7B8u) : sp_end;

    while (sp != sp_end) {
        s32    slot    = DS_FIELD_R(s32, sp, 0x04u);
        ds_ptr c_va    = ctx + 0xCE8u + (u32)slot * 24u;
        s32    ax      = DS_FIELD_R(s32, sp, 0x50u);
        s32    ay      = DS_FIELD_R(s32, sp, 0x54u);
        s32    az      = DS_FIELD_R(s32, sp, 0x58u);
        s32    bx      = DS_FIELD_R(s32, sp, 0x5Cu);
        s32    by      = DS_FIELD_R(s32, sp, 0x60u);
        s32    bz      = DS_FIELD_R(s32, sp, 0x64u);

        if (DS_FIELD_R(u8, sp, 0x68u) != 0u) {
            s32 sn_x = sincos[(ang_x >> 4) * 2u];
            s32 cs_x = sincos[(ang_x >> 4) * 2u + 1u];
            s32 ny   = (s32)(((s64)ay * cs_x + 0x800) >> 12) - (s32)(((s64)az * sn_x + 0x800) >> 12);
            s32 nz   = (s32)(((s64)az * cs_x + 0x800) >> 12) + (s32)(((s64)ay * sn_x + 0x800) >> 12);
            ay = ny;
            az = nz;

            ny = (s32)(((s64)by * cs_x + 0x800) >> 12) - (s32)(((s64)bz * sn_x + 0x800) >> 12);
            nz = (s32)(((s64)bz * cs_x + 0x800) >> 12) + (s32)(((s64)by * sn_x + 0x800) >> 12);
            by = ny;
            bz = nz;

            s32 sn_y = sincos[(ang_y >> 4) * 2u];
            s32 cs_y = sincos[(ang_y >> 4) * 2u + 1u];
            s32 nx   = (s32)(((s64)ax * cs_y + 0x800) >> 12) + (s32)(((s64)az * sn_y + 0x800) >> 12);
            nz       = (s32)(((s64)az * cs_y + 0x800) >> 12) - (s32)(((s64)ax * sn_y + 0x800) >> 12);
            ax = nx;
            az = nz;

            nx = (s32)(((s64)bx * cs_y + 0x800) >> 12) + (s32)(((s64)bz * sn_y + 0x800) >> 12);
            nz = (s32)(((s64)bz * cs_y + 0x800) >> 12) - (s32)(((s64)bx * sn_y + 0x800) >> 12);
            bx = nx;
            bz = nz;
        }

        DS_FIELD_W(s32, c_va, 0x00u, ax);
        DS_FIELD_W(s32, c_va, 0x04u, ay);
        DS_FIELD_W(s32, c_va, 0x08u, az);
        DS_FIELD_W(s32, c_va, 0x0Cu, bx);
        DS_FIELD_W(s32, c_va, 0x10u, by);
        DS_FIELD_W(s32, c_va, 0x14u, bz);

        sp = DS_FIELD_R(ds_ptr, sp, 0x6Cu);
    }

    ds_ptr mark     = ds_stack_mark();
    ds_ptr scratch3 = ds_stack_alloc(12u);

    ds_g3d_glb_flush_vp();
    engine_ge_cmd1(scratch3, 0x10u, 3u);
    ds_g3d_ge_buffer_op_n(0x15u, 0u, 0u);
    engine_ge_cmd1(scratch3, 0x10u, 2u);
    engine_ge_cmd1(scratch3, 0x30u, 0x7FFFFFFFu);
    engine_ge_cmd1(scratch3, 0x31u, 0x00007FFFu);

    const u32 *tbl_t  = DS_PTR(const u32, DS_ADDR(data_020f8760));
    const u32 *tbl_s  = DS_PTR(const u32, DS_ADDR(data_020f8780));
    ds_ptr     e_end  = DS_FIELD_R(ds_ptr, ctx, 0xCE0u);
    ds_ptr     e      = (DS_FIELD_R(s32, ctx, 0xCD8u) != 0) ? DS_FIELD_R(ds_ptr, ctx, 0xCDCu) : e_end;

    while (e != e_end) {
        ds_ptr obj   = DS_FIELD_R(ds_ptr, e, 0x00u);
        ds_ptr spr   = DS_FIELD_R(ds_ptr, obj, 0x50u);
        s32    slot  = DS_FIELD_R(s32, spr, 0x04u);
        ds_ptr c_va  = ctx + 0xCE8u + (u32)slot * 24u;
        s16    ax    = (s16)DS_FIELD_R(s32, c_va, 0x00u);
        s16    ay    = (s16)DS_FIELD_R(s32, c_va, 0x04u);
        s16    az    = (s16)DS_FIELD_R(s32, c_va, 0x08u);
        s16    bx    = (s16)DS_FIELD_R(s32, c_va, 0x0Cu);
        s16    by    = (s16)DS_FIELD_R(s32, c_va, 0x10u);
        s16    bz    = (s16)DS_FIELD_R(s32, c_va, 0x14u);

        s32    tex_fmt = DS_FIELD_R(s32, spr, 0x44u);
        u32    c0      = (tex_fmt == 1 || tex_fmt == 6) ? 0u : 1u;
        u16    size_s  = DS_FIELD_R(u16, spr, 0x28u);
        u16    size_t  = DS_FIELD_R(u16, spr, 0x2Au);
        u32    tex_prm = (DS_FIELD_R(u32, spr, 0x34u) >> 3) | ((u32)tex_fmt << 26) | 0x40000000u |
                         (tbl_s[size_s] << 20) | (tbl_t[size_t] << 23) | (c0 << 29);
        engine_ge_cmd1(scratch3, 0x2Au, tex_prm);

        if (DS_FIELD_R(s32, spr, 0x30u) != 0) {
            u32 pltt_addr = DS_FIELD_R(u32, spr, 0x38u);
            engine_ge_cmd1(scratch3, 0x2Bu, pltt_addr >> (4u - (u32)(tex_fmt == 2)));
        }

        u16 attr  = DS_FIELD_R(u16, e, 0x08u);
        u8  alpha = DS_FIELD_R(u8, e, 0x0Au);
        u8  id    = DS_FIELD_R(u8, e, 0x0Bu);
        u32 poly  = (u32)attr | (3u << 6) | ((u32)id << 24) | ((u32)alpha << 16);
        engine_ge_cmd1(scratch3, 0x29u, poly);

        ds_g3d_ge_buffer_op_n(0x11u, 0u, 0u);
        ds_ptr mdl   = DS_FIELD_R(ds_ptr, obj, 0x48u);
        u32    flags = DS_FIELD_R(u32, mdl, 0x384u);
        if ((flags & 0x20000000u) != 0u) {
            ds_g3d_ge_buffer_op_n(0x16u, mdl + 0x3A0u, 16u);
        }

        s32 px = DS_FIELD_R(s32, obj, 0x24u);
        s32 py = DS_FIELD_R(s32, obj, 0x28u);
        s32 pz = DS_FIELD_R(s32, obj, 0x2Cu);
        if ((flags & 0x10u) != 0u) {
            px += DS_FIELD_R(s32, mdl, 0x24u);
            py += DS_FIELD_R(s32, mdl, 0x28u);
            pz += DS_FIELD_R(s32, mdl, 0x2Cu);
        }
        engine_ge_vec(scratch3, 0x1Cu, px, py, pz);
        engine_ge_vec(scratch3, 0x1Bu,
                      DS_FIELD_R(s32, obj, 0x30u),
                      DS_FIELD_R(s32, obj, 0x34u),
                      DS_FIELD_R(s32, obj, 0x38u));

        engine_ge_cmd1(scratch3, 0x40u, 1u);
        if (DS_FIELD_R(u8, mdl, 0x395u) == 0u) {
            s32 w = DS_FIELD_R(s32, spr, 0x20u);
            s32 h = DS_FIELD_R(s32, spr, 0x24u);
            engine_ge_texcoord(scratch3, w, h);
            engine_ge_vtx(scratch3, ax, ay, az);
            engine_ge_texcoord(scratch3, 0, h);
            engine_ge_vtx(scratch3, (s16)-bx, (s16)-by, (s16)-bz);
            engine_ge_texcoord(scratch3, 0, 0);
            engine_ge_vtx(scratch3, (s16)-ax, (s16)-ay, (s16)-az);
            engine_ge_texcoord(scratch3, w, 0);
            engine_ge_vtx(scratch3, bx, by, bz);
        } else {
            s32 s0 = DS_FIELD_R(s32, obj, 0x7Cu);
            s32 s1 = DS_FIELD_R(s32, obj, 0x80u);
            s32 t0 = DS_FIELD_R(s32, obj, 0x84u);
            s32 t1 = DS_FIELD_R(s32, obj, 0x88u);
            engine_ge_texcoord(scratch3, s1, t1);
            engine_ge_vtx(scratch3, ax, ay, az);
            engine_ge_texcoord(scratch3, s0, t1);
            engine_ge_vtx(scratch3, (s16)-bx, (s16)-by, (s16)-bz);
            engine_ge_texcoord(scratch3, s0, t0);
            engine_ge_vtx(scratch3, (s16)-ax, (s16)-ay, (s16)-az);
            engine_ge_texcoord(scratch3, s1, t0);
            engine_ge_vtx(scratch3, bx, by, bz);
        }
        ds_g3d_ge_buffer_op_n(0x41u, 0u, 0u);
        engine_ge_cmd1(scratch3, 0x12u, 1u);

        e = DS_FIELD_R(ds_ptr, e, 0x0Cu);
    }

    ds_stack_restore(mark);
}

void func_020c0fb8(s32 cam_va) {
    engine_render_sprites(DS_ADDR(data_0211179c), (ds_ptr)cam_va);
}
