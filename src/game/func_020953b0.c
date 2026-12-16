/* Converted from lsw2-cpp (func_020953b0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* C11 lowering of the baseline C++ value types. No helper functions: every
 * former method body is inlined into func_020953b0 below. */
typedef struct {
    s32 v;
} Fixed;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} V3;

/* Reconstructed from USA ARM9 at 0x020953b0 (408 bytes).
 * r0=self; r8=current node ([self+0x3c] chain), r9=particle ([node+0]),
 * r5=next node ([node+4]). A 0x2c-byte stack frame holds the target vector
 * at +0x20, the 12.12 scale copies at +0x0..+0x10 and the result copies at
 * +0x14/0x18/0x1c. */
void func_020953b0(ds_ptr self_va) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr frame = ds_stack_alloc(0x2cu);
    ds_ptr target = frame + 0x20u;
    ds_ptr node = DS_FIELD_R(ds_ptr, self_va, 0x3c);
    ds_ptr p = DS_FIELD_R(ds_ptr, node, 0x00);
    ds_ptr next;
    s32 n;
    u32 id;
    V3 tgt;
    V3 d;
    V3 pv;
    V3 np;
    V3 q;
    Fixed scale;
    s32 qx;
    s32 qy;
    s32 qz;
    u32 word_va;
    u32 w;
    u32 sh;

    func_02095548(target, self_va, p);
    tgt.x = DS_FIELD_R(s32, target, 0x00);
    tgt.y = DS_FIELD_R(s32, target, 0x04);
    tgt.z = DS_FIELD_R(s32, target, 0x08);

    do {
        scale.v = (s32) ((u32) DS_FIELD_R(u16, p, 0x1e) << 12);

        d.z = tgt.z - DS_FIELD_R(s32, p, 0x08);
        d.x = tgt.x - DS_FIELD_R(s32, p, 0x00);
        d.y = tgt.y - DS_FIELD_R(s32, p, 0x04);

        /* ARM stores the scale at sp+0x10 and sp+0 before the three FX_Div
         * calls; the remaining scale copies at +0xc/+0x8/+0x4 come after.
         * Explicit x, y, z temporaries fix the divide evaluation order. */
        DS_FIELD_W(s32, frame, 0x10, scale.v);
        DS_FIELD_W(s32, frame, 0x00, scale.v);
        qx = FX_Div(d.x, scale.v);
        qy = FX_Div(d.y, scale.v);
        qz = FX_Div(d.z, scale.v);
        q.x = qx;
        q.y = qy;
        q.z = qz;

        pv.x = DS_FIELD_R(s32, p, 0x00);
        pv.y = DS_FIELD_R(s32, p, 0x04);
        pv.z = DS_FIELD_R(s32, p, 0x08);
        np.x = pv.x + q.x;
        np.y = pv.y + q.y;
        np.z = pv.z + q.z;
        pv.x = np.x;
        pv.y = np.y;
        pv.z = np.z;
        DS_FIELD_W(s32, p, 0x00, pv.x);
        DS_FIELD_W(s32, p, 0x04, pv.y);
        DS_FIELD_W(s32, p, 0x08, pv.z);

        DS_FIELD_W(s32, frame, 0x14, DS_FIELD_R(s32, p, 0x00));
        DS_FIELD_W(s32, frame, 0x18, DS_FIELD_R(s32, p, 0x04));
        DS_FIELD_W(s32, frame, 0x1c, DS_FIELD_R(s32, p, 0x08));

        next = DS_FIELD_R(ds_ptr, node, 0x04);
        DS_FIELD_W(u16, p, 0x1e, (u16) (DS_FIELD_R(u16, p, 0x1e) - 1u));

        if (DS_FIELD_R(u16, p, 0x1e) == 0) {
            func_0205d4c8(self_va + 0x38u, node);
            DS_VCALL(self_va, 0x0cu, void (*)(ds_ptr, ds_ptr), self_va, p);
            id = (u32) DS_FIELD_R(u16, p, 0x1c);
            if (id != 0xffffu) {
                n = (s32) DS_FIELD_R(u16, DS_ADDR(data_02104d90) + 0x2900u +
                        (u32) game_world_get_level_id(DS_ADDR(data_0210930c)) * 2u + 0x72u, 0x00);
                n += (s32) id;
                if ((u32) n < 0x400u) {
                    word_va = DS_ADDR(data_02104d90) + 0x2a08u + (((u32) n >> 5) << 2);
                    w = DS_FIELD_R(u32, word_va, 0u);
                    sh = (u32) n & 31u;
                    DS_FIELD_W(u32, word_va, 0u, (w & ~(1u << sh)) | (1u << sh));
                }
            }
            if (p != 0u) {
                func_0205e84c((s32) p);
            }
            p = 0u;
        }
        if (next != 0u) {
            p = DS_FIELD_R(ds_ptr, next, 0x00);
        }
        node = next;

        DS_FIELD_W(s32, frame, 0x0c, scale.v);
        DS_FIELD_W(s32, frame, 0x08, scale.v);
        DS_FIELD_W(s32, frame, 0x04, scale.v);
    } while (node != 0u);

    ds_stack_restore(mark);
}
