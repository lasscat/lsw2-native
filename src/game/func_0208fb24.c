/* Converted from lsw2-cpp (func_0208fb24) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 pad000[8];
    u32 f008;
    u8 pad00C[0xc8];
    u8 fD4[0xd4];
    u16 f1A8;
} Obj;

typedef struct {
    ds_ptr obj;
    u8 pad04[0x20];
} Slot;

typedef struct {
    Slot slots[26];
    u8 pad3A8[0x20];
    u32 f3C8;
    u8 pad3CC[0xac];
    u8 f478;
} Mgr;

void func_0208fb24(ds_ptr m_va) {
    Mgr *m = (m_va != 0u) ? DS_PTR(Mgr, m_va) : NULL;
    u32 i;
    ds_ptr obj_va;

    func_0208fa54(m_va);
    func_02090918(m_va);
    if (m->f478 != 0u) {
        func_020901d0(m_va);
    }
    for (i = 0; i < m->f3C8; i++) {
        Obj *obj;
        obj_va = m->slots[i].obj;
        obj = DS_PTR(Obj, obj_va);
        if ((obj->f008 & 1u) == 1u) {
            func_020104d0((s32) obj_va);
            if ((obj->f1A8 & 0x40u) != 0u) {
                func_01ffad38(obj_va + 0xd4u, DS_GLOBAL(s32, data_020ff9a0), (ds_ptr) 0);
            }
            if ((obj->f1A8 & 4u) != 0u) {
                func_020105fc(obj_va);
            }
        }
    }
}
