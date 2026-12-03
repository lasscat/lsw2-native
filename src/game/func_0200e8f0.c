/* Converted from lsw2-cpp (func_0200e8f0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 a;
    u8 b;} Entry;

typedef struct {
    u8 pad[0x1de];
    Entry slots[25];} Obj;

void func_0200e8f0(ds_ptr self, ds_ptr arg) {
    void *p;
    void *q;
    u32 flags;
    Obj *o;
    int b;
    u32 i;
    int count;

    if (arg == NULL) {
        func_0201d884(DS_FIELD_R(ds_ptr, self, 0x810));
        p = DS_FIELD_R(ds_ptr, self, 0x6ac);
        if (p != NULL) {
            flags = DS_FIELD_R(u32, p, 0x194);
            if ((flags & 0x200800) != 0) {
                func_02012650(p, self);
            }
        }
    } else {
        p = DS_FIELD_R(ds_ptr, self, 0x6ac);
        if (p != NULL && p != arg) {
            flags = DS_FIELD_R(u32, p, 0x194);
            if ((flags & 0x200800) != 0) {
                func_02012650(p, self);
            } else if ((flags & 0x1400700) != 0) {
                func_0201d884(DS_FIELD_R(ds_ptr, self, 0x810));
            }
        }
        if (func_0204a880((void *) (self + 0x5ce)) != 0) {
            flags = DS_FIELD_R(u32, arg, 0x194);
            if ((flags & 0x1400700) != 0) {
                func_0201d870(DS_FIELD_R(ds_ptr, self, 0x810), arg);
            } else if (arg != DS_FIELD_R(ds_ptr, self, 0x6ac) && (flags & 0x200800) != 0) {
                func_02012458(arg, self);
            }
        }
    }

    if (arg != NULL && DS_FIELD_R(ds_ptr, self, 0x6ac) != arg) {
        if ((DS_FIELD_R(u16, arg, 0xc) & 4) != 0) {
            count = 0;
            o     = (Obj *) arg;
            for (i = 0; i < 25; i++) {
                if (!((o->slots[i].a != 0xff) && (o->slots[i].b != 0))) {
                    b = 0;
                } else {
                    b = 1;
                }
                if (b) {
                    count++;
                }
            }
            if (count != 0) {
                q = (void *) func_0201785c(arg);
                if (q != NULL) {
                    flags = DS_FIELD_R(u32, q, 0x194);
                    if ((flags & 0x200000) != 0) {
                        p = (void *) func_02093b70(DS_ADDR(data_0210930c), q);
                        if (p != 0) {
                            func_0202db24(p, self, q);
                        }
                    }
                }
            }
        }
    }
    DS_FIELD_W(ds_ptr, self, 0x6ac, arg);
}
