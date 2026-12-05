/* Converted from lsw2-cpp (func_02032518) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* A two byte aggregate, passed by value. */
typedef struct {
    u16 v;} HalfVal;

/* The animated object; only the status word at +0x08 is inspected here. */
typedef struct {
    u8 pad0[8];
    u32 status;} Entity;

/* The controller object. */
typedef struct {
    u8 pad0[4];
    ds_ptr ent; /* +0x04 */
    u32 pad8;
    u8 flag_c;      /* +0x0c */
    u8 flag_d;      /* +0x0d */
    u8 pad_e[2];
    ds_ptr target; /* +0x10 */
    HalfVal h14;    /* +0x14 */
    u8 flag_16;     /* +0x16 */} Obj;

void func_02032518(ds_ptr o_va) {
    Obj *o = (o_va != 0u) ? DS_PTR(Obj, o_va) : NULL;
    /* The halfword scratch values are volatile: the stores and reloads they
     * generate are part of the original code. */
    volatile u16 zero;
    HalfVal res;
    volatile u16 copy;
    u16 tmp;

    if (o->flag_d != 0) {
        return;
    }
    if (o->target != 0u && (DS_FIELD_R(u32, o->target, 0x08) & 0x802u) != 0u) {
        o->target = 0u;
        o->flag_c |= 1;
        return;
    }
    {
        int done = 0;
        int flag = 0;
        if (o->flag_16 == 0) {
            zero = 0;
            tmp  = zero;
            copy = tmp;
            flag = (o->h14.v != copy);
        }
        if (flag && (o->target != 0u)) {
            done = 1;
        }
        if (!done) {
            return;
        }
    }
    {
        ds_ptr mark = ds_stack_mark();
        ds_ptr res_va = ds_stack_alloc(sizeof(u16));
        u16 *pres = DS_PTR(u16, res_va);

        func_0201811c(res_va, o->ent, o->target, 0);
        res.v = *pres;
        func_02018210(o->ent, res.v, o->h14.v);
        ds_stack_restore(mark);
    }
}
