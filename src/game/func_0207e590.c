/* Converted from lsw2-cpp (func_0207e590) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

enum {
    FX32_SHIFT = 12,
    FX32_ONE   = 0x1000
};

typedef struct {
    u8 pad[0x24];
    Vec3 pos;
    Vec3 scale;
    s16 r0;
    s16 r1;
    s16 r2;
    u8 f44;
    u8 f45;
} Cfg;

static inline s32 vec_ne(const Vec3 *a, const Vec3 *b) {
    if (a->x != b->x || a->y != b->y || a->z != b->z) {
        return 1;
    }
    return 0;
}

s32 func_0207e590(ds_ptr menu_va) {
    s32 ok;
    ds_ptr mem;
    ds_ptr pair;
    ds_ptr part;
    ds_ptr node;
    u32 index;
    ds_ptr text;

    index = DS_FIELD_R(u32, menu_va, 0x00u);
    ok = func_0208c72c(DS_ADDR(data_02104dc4), index);
    if ((DS_GLOBAL(u32, data_027e02a8) & 0x40u) != 0u) {
        ok = (s32)DS_FIELD_R(u8, DS_ADDR(data_02106d90), 0x8d1u);
    }
    if (ok == 0) {
        return 0;
    }

    func_0205365c(DS_FIELD_R(ds_ptr, menu_va, 0x10u), 0);
    func_0205ea38((s32)(menu_va + 0x14u), 0);

    pair = DS_FIELD_R(ds_ptr, menu_va, 0x14u);
    part = DS_FIELD_R(ds_ptr, pair, 0x2cu);
    DS_FIELD_W(u32, part, 0x08u, DS_FIELD_R(u32, part, 0x08u) | 1u);
    DS_FIELD_W(u8, part, 0x18u, 3u);
    DS_FIELD_W(u8, part, 0x19u, 3u);
    DS_FIELD_W(u32, part, 0x08u, DS_FIELD_R(u32, part, 0x08u) | 8u);

    func_0206574c(DS_FIELD_R(ds_ptr, menu_va, 0x0cu), 9, -2);
    text = game_text_decode_string(0x158);
    func_02065be8(DS_FIELD_R(ds_ptr, menu_va, 0x0cu), 0x8c, 0x80, 0x22, text, 1);
    func_0206574c(DS_FIELD_R(ds_ptr, menu_va, 0x08u), 0xc, -2);
    func_0207f068(menu_va, 0, ok);
    DS_FIELD_W(u8, menu_va, 0x27u, 0x11u);

    mem = func_0205e80c((u32)0x1bcu, 3u, 4);
    if (mem != 0u) {
        ds_ptr mark   = ds_stack_mark();
        ds_ptr cfg_va = ds_stack_alloc((u32)sizeof(Cfg));
        DS_FIELD_W(s32, cfg_va, 0x24u, 0);
        DS_FIELD_W(s32, cfg_va, 0x28u, 0);
        DS_FIELD_W(s32, cfg_va, 0x2cu, 0);
        DS_FIELD_W(s32, cfg_va, 0x30u, FX32_ONE);
        DS_FIELD_W(s32, cfg_va, 0x34u, FX32_ONE);
        DS_FIELD_W(s32, cfg_va, 0x38u, FX32_ONE);
        DS_FIELD_W(s16, cfg_va, 0x3cu, 0);
        DS_FIELD_W(s16, cfg_va, 0x3eu, 0);
        DS_FIELD_W(s16, cfg_va, 0x40u, 0);
        DS_FIELD_W(u8, cfg_va, 0x44u, 1u);
        DS_FIELD_W(u8, cfg_va, 0x45u, 1u);
        mem = func_0200ff50(mem, 4,
                            DS_FIELD_R(s32, DS_ADDR(data_020ff1dc), index * 8u),
                            1, (s32)cfg_va);
        ds_stack_restore(mark);
    }
    DS_FIELD_W(ds_ptr, menu_va, 0x3cu, mem);

    node = DS_FIELD_R(ds_ptr, menu_va, 0x3cu);
    DS_VCALL(node, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), node, 0xe4, 0, 1, 0);
    DS_VCALL(node, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), node, 0x79, 0, 1, 0);

    {
        s32 s = (s32)DS_FIELD_R(u8, DS_ADDR(data_020ff1e0), index * 8u + 1u) << FX32_SHIFT;
        Vec3 scale;
        Vec3 cur;
        scale.x = s;
        scale.y = s;
        scale.z = s;
        cur.x = DS_FIELD_R(s32, node, 0xbcu);
        cur.y = DS_FIELD_R(s32, node, 0xc0u);
        cur.z = DS_FIELD_R(s32, node, 0xc4u);
        if (vec_ne(&cur, &scale)) {
            DS_FIELD_W(s32, node, 0xbcu, scale.x);
            DS_FIELD_W(s32, node, 0xc0u, scale.y);
            DS_FIELD_W(s32, node, 0xc4u, scale.z);
            DS_FIELD_W(u8, node, 0xd1u, 1u);
        }
    }

    {
        Vec3 pos;
        Vec3 cur;
        pos.x = 0;
        pos.y = -0x50000;
        pos.z = -0xfa000;
        node = DS_FIELD_R(ds_ptr, menu_va, 0x3cu);
        cur.x = DS_FIELD_R(s32, node, 0xb0u);
        cur.y = DS_FIELD_R(s32, node, 0xb4u);
        cur.z = DS_FIELD_R(s32, node, 0xb8u);
        if (vec_ne(&cur, &pos)) {
            DS_FIELD_W(s32, node, 0xb0u, pos.x);
            DS_FIELD_W(s32, node, 0xb4u, pos.y);
            DS_FIELD_W(s32, node, 0xb8u, pos.z);
            DS_FIELD_W(u8, node, 0xd1u, 1u);
        }
    }
    return 1;
}
