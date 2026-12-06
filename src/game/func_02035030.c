/* Converted from lsw2-cpp (func_02035030) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 v;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 f5;
} Key;

typedef struct {
    u8 pad[0xca];
    u16 fca;
} Target;

typedef struct {
    u8 pad0[4];
    ds_ptr f4;
    u8 pad8[0x14];
    u8 f1c;
    u8 f1d;
    u8 f1e;
    u8 pad1f[0x35];
    u8 f54;
    u8 f55;
    u8 f56;
} Obj;

enum {
    FLAG_SKIP_BLEND = 0x2,
    WEIGHTS_OFFSET  = 13
};

/* Advances the key-frame blend one step: computes the blended key and
 * publishes it. Every local whose address ARM passes as an argument lives in
 * the DS scratch stack. The self pointer is named obj, not the C++ keyword. */
void func_02035030(ds_ptr this_va) {
    Obj *obj = DS_PTR(Obj, this_va);
    ds_ptr mark, flag_va, k1c_va, k22_va, k28_va, k2e_va;
    ds_ptr w_va, keys_va, k38_va, k3e_va, k44_va, k16_va;
    Key *k2e;
    u8 *w;
    u8 *flag;
    u16 v6, v2;

    mark = ds_stack_mark();
    flag_va = ds_stack_alloc(1u);
    k1c_va = ds_stack_alloc(6u);
    k22_va = ds_stack_alloc(6u);
    k28_va = ds_stack_alloc(6u);
    k2e_va = ds_stack_alloc(6u);
    w_va = ds_stack_alloc(4u);
    keys_va = ds_stack_alloc(6u * 3u);
    k38_va = keys_va;
    k3e_va = keys_va + 6u;
    k44_va = keys_va + 12u;
    k16_va = ds_stack_alloc(6u);
    k2e = DS_PTR(Key, k2e_va);
    w = DS_PTR(u8, w_va);
    flag = DS_PTR(u8, flag_va);

    func_02034978(this_va);
    func_020344f0(this_va, 0u);
    if ((obj->f1e & FLAG_SKIP_BLEND) != 0) {
        func_02030038(this_va);
        ds_stack_restore(mark);
        return;
    }

    w[0] = DS_PTR(u8, DS_ADDR(data_020ed284))[WEIGHTS_OFFSET];
    w[1] = DS_PTR(u8, DS_ADDR(data_020ed284))[WEIGHTS_OFFSET + 1];
    w[2] = DS_PTR(u8, DS_ADDR(data_020ed284))[WEIGHTS_OFFSET + 2];
    func_0202732c(k38_va);
    func_0202732c(k3e_va);
    func_0202732c(k44_va);
    func_0202732c(k2e_va);
    *flag = 0;
    func_0202765c(k28_va, obj->f4, (s32) obj->f54,
                  (ds_ptr) ((u32) this_va + 0x55u), (s32) obj->f56,
                  obj->f1c, 1u, flag_va);
    func_02027348(k38_va, k28_va);
    if (*flag != 0) {
        func_02034bd0(this_va, 1);
        func_02034c68(this_va);
        ds_stack_restore(mark);
        return;
    }
    func_020278ac(k22_va, obj->f4);
    func_02027348(k3e_va, k22_va);
    func_02027c70(k1c_va, obj->f4, 2);
    func_02027348(k44_va, k1c_va);
    func_02027388(k16_va, k38_va, w_va, 3u);
    func_02027348(k2e_va, k16_va);
    v2 = k2e->v;
    v6 = (u16) (DS_PTR(Target, obj->f4)->fca + k2e->v);
    (void) v2;
    func_02030540(this_va, (u32) k2e->f2, v6);
    if (k2e->f3 != 0) {
        func_0202ff38(this_va);
    }
    ds_stack_restore(mark);
}
