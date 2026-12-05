/* Converted from lsw2-cpp (func_0209dd64) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 pad0[0x34];
    s32 f34;
    s32 pad38;
    s32 f3c;
    u8 f40;} Mgr;

typedef struct {
    u8 pad0[0x30];
    u8 f30[0x80];
    s32 fb0;
    u8 fb4;
    u8 fb5;} Obj;

typedef struct {
    s16 a;
    s16 b;} Pair;

typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;} Desc;

typedef struct {
    u32 a;
    u32 b;} Out;

/* Mode values of the manager byte at 0x40 and the resource ids started for them
 * (names guessed from the switch below). */
enum {
    MGR_MODE_4    = 4,
    MGR_MODE_5    = 5,
    RES_ID_MODE_4 = 0xbb2,
    RES_ID_MODE_5 = 0xebe,
    RES_FLAGS     = 0x100,
};

/* Refreshes the widget's cached copy of the manager state (0x3c -> 0xb0, 0x34 -> 0xb4,
 * 0x40 -> 0xb5): redraws the text when any cached value changed and, when the mode
 * changed, resets the sub-object at 0x30 and starts the mode's resource. */
void func_0209dd64(ds_ptr self_va) {
    Obj *self = (self_va != 0u) ? DS_PTR(Obj, self_va) : NULL;
    ds_ptr *pp = DS_PTR(ds_ptr, DS_ADDR(data_02107860));

    func_0209df00(self_va);
    if (self->fb0 != DS_PTR(Mgr, *pp)->f3c || self->fb4 != DS_PTR(Mgr, *pp)->f34 ||
        self->fb4 != DS_PTR(Mgr, *pp)->f34 || // FAKE: repeated compare (folded away); keeps the 0x34 load live
        self->fb5 != DS_PTR(Mgr, *pp)->f40) {
        func_0209e1ac(self_va);
        if (self->fb5 != DS_PTR(Mgr, *pp)->f40) {
            ds_ptr call_mark;
            ds_ptr out_va;
            ds_ptr pair_va;
            s32 desc = 0;
            func_0205365c((ds_ptr)((u32)self_va + (u32)0x30), 0);
            switch (DS_PTR(Mgr, *pp)->f40) {
                case MGR_MODE_5: {
                    Pair *pair;
                    call_mark = ds_stack_mark();
                    out_va = ds_stack_alloc((u32)sizeof(Out));
                    pair_va = ds_stack_alloc((u32)sizeof(Pair));
                    pair = DS_PTR(Pair, pair_va);
                    pair->a = 0;
                    pair->b = 0;
                    func_02054c80(out_va, (ds_ptr)((u32)self_va + (u32)0x30),
                                  RES_ID_MODE_5, 0, 0, 0, 0, RES_FLAGS, pair_va, desc);
                    ds_stack_restore(call_mark);
                    break;
                }
                case MGR_MODE_4: {
                    Pair *pair;
                    call_mark = ds_stack_mark();
                    out_va = ds_stack_alloc((u32)sizeof(Out));
                    pair_va = ds_stack_alloc((u32)sizeof(Pair));
                    pair = DS_PTR(Pair, pair_va);
                    pair->a = 0;
                    pair->b = 0;
                    func_02054c80(out_va, (ds_ptr)((u32)self_va + (u32)0x30),
                                  RES_ID_MODE_4, 0, 0, 0, 0, RES_FLAGS, pair_va, desc);
                    ds_stack_restore(call_mark);
                    break;
                }
            }
        }
    }
    func_02072f94();
    self->fb0 = DS_PTR(Mgr, *pp)->f3c;
    self->fb4 = DS_PTR(Mgr, *pp)->f34;
    self->fb5 = DS_PTR(Mgr, *pp)->f40;
}
