/* Converted from lsw2-cpp (func_02090918) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u32 f00;
    u32 f04;
    s32 f08;
    u8 f0C;
    u8 f0D;
    u8 f0E;
    u8 f0F;
} Elem;

typedef struct {
    ds_ptr f00;
    ds_ptr f04;
} Ctx;

typedef struct {
    u8 pad000[0x38C];
    ds_ptr f38C;
    u8 pad390[0x98];
    Elem f428[5];
} Sub;

void func_02090918(ds_ptr s_va) {
    Sub *s = (s_va != 0u) ? DS_PTR(Sub, s_va) : NULL;
    u32 i;

    for (i = 0; i < 5u; i++) {
        Elem *e = &s->f428[i];
        if (e->f0D != 0) {
            u32 tick = OS_GetTick();
            e->f08   = e->f08 - (s32) (tick - e->f00);
            e->f04   = (u32) _ll_udiv(((u64) (s64) e->f08) << 6, 0x1FF6210u);
            e->f00   = tick;
            if (e->f08 <= 0) {
                if (e->f0F != 0) {
                    func_0206763c(DS_PTR(Ctx, s->f38C)->f04 + 0x28u, e->f0F);
                }
                if (e->f0E != 0) {
                    func_020675d8(DS_PTR(Ctx, s->f38C)->f04 + 0x28u, e->f0E);
                }
                e->f0D = 0;
                e->f0C = 0;
            }
        }
    }
}
