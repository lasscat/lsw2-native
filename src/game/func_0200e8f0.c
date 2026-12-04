/* Converted from lsw2-cpp (func_0200e8f0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 a;
    u8 b;
} Entry;

typedef struct {
    u8 pad[0x1de];
    Entry slots[25];
} Obj;

void func_0200e8f0(ds_ptr self, ds_ptr arg) {
    ds_ptr p;
    ds_ptr q;
    u32 flags;
    Obj *o;
    int b;
    u32 i;
    int count;

    if (arg == 0u) {
        func_0201d884(DS_FIELD_R(ds_ptr, self, 0x810));
        p = DS_FIELD_R(ds_ptr, self, 0x6ac);
        if (p != 0u) {
            flags = DS_FIELD_R(u32, p, 0x194);
            if ((flags & 0x200800u) != 0u) {
                func_02012650(p, self);
            }
        }
    } else {
        p = DS_FIELD_R(ds_ptr, self, 0x6ac);
        if (p != 0u && p != arg) {
            flags = DS_FIELD_R(u32, p, 0x194);
            if ((flags & 0x200800u) != 0u) {
                func_02012650(p, self);
            } else if ((flags & 0x1400700u) != 0u) {
                func_0201d884(DS_FIELD_R(ds_ptr, self, 0x810));
            }
        }
        if (func_0204a880(self + 0x5ceu) != 0) {
            flags = DS_FIELD_R(u32, arg, 0x194);
            if ((flags & 0x1400700u) != 0u) {
                func_0201d870(DS_FIELD_R(ds_ptr, self, 0x810), arg);
            } else if (arg != DS_FIELD_R(ds_ptr, self, 0x6ac) && (flags & 0x200800u) != 0u) {
                func_02012458(arg, self);
            }
        }
    }

    if (arg != 0u && DS_FIELD_R(ds_ptr, self, 0x6ac) != arg) {
        if ((DS_FIELD_R(u16, arg, 0xc) & 4u) != 0u) {
            count = 0;
            o = DS_PTR(Obj, arg);
            for (i = 0; i < 25u; i++) {
                if (!((o->slots[i].a != 0xffu) && (o->slots[i].b != 0u))) {
                    b = 0;
                } else {
                    b = 1;
                }
                if (b) {
                    count++;
                }
            }
            if (count != 0) {
                q = (ds_ptr)func_0201785c(arg);
                if (q != 0u) {
                    flags = DS_FIELD_R(u32, q, 0x194);
                    if ((flags & 0x200000u) != 0u) {
                        p = (ds_ptr)func_02093b70(DS_ADDR(data_0210930c), q);
                        if (p != 0u) {
                            func_0202db24((s32)p, (s32)self, (s32)q);
                        }
                    }
                }
            }
        }
    }
    DS_FIELD_W(ds_ptr, self, 0x6ac, arg);
}
