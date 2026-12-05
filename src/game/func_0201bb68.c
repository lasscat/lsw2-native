/* Converted from lsw2-cpp (func_0201bb68) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u32 y : 8;
    u32 r8 : 8;
    u32 x : 9;
    u32 r25 : 5;
    u32 hi : 2;
    u32 id : 10;
    u32 rest : 22;} Attr;

typedef struct {
    u8 pad00[8];
    u32 flags8;
    u8 pad0c[4];
    Attr a;
    u8 pad18[3];
    u8 f1b;
    u16 f1c;
    u8 pad1e[2];
    ds_ptr f20;
    u8 pad24[0x1e];
    u16 f42;
    u8 f44;
    u8 f45;
    u8 pad46[0xe];
    s32 f54;
    s32 f58;} Obj;

typedef struct {
    u32 w[2];} Entry;

static inline void set_xy(Attr *p, s32 x, s32 y) {
    p->x = x;
    p->y = y;
}

typedef struct {
    u8 pad[0x721];
    u8 count;
    u8 pad2[2];} Slot;

enum Screen {
    SCR_MAIN,
    SCR_SUB
};
enum {
    TILE_NONE = 0xffff
};

/* Draws the object's sprite: through func_0201bd78 when f44 == 0, else pushes f1c copies of its
   OAM attributes onto the buffer of the screen picked by flags8 bit 31. Returns 0 if no tile. */

s32 func_0201bb68(ds_ptr self_va) {
    Obj *self = (self_va != 0u) ? DS_PTR(Obj, self_va) : NULL;
    Attr a;
    s16 pos[2];
    u32 sub;
    s32 n;
    s32 fx;
    s32 fy;

    if (self->f42 == TILE_NONE) {
        return 0;
    }
    a   = self->a;
    fx  = self->f54;
    sub = self->f45 & 2;
    fy  = self->f58;
    if (self->f44 == 0) {
        ds_ptr mark   = ds_stack_mark();
        ds_ptr argbuf = ds_stack_alloc(0xc);
        pos[0]    = fx >> 12;
        pos[1]    = fy >> 12;
        a.x       = pos[0];
        self->a.x = a.x;
        a.y       = (u8) pos[1];
        self->a.y = a.y;
        DS_PTR(s16, argbuf)[0] = pos[0];
        DS_PTR(s16, argbuf)[1] = pos[1];
        DS_PTR(u32, argbuf)[1] = ((u32 *) &a)[0];
        DS_PTR(u32, argbuf)[2] = ((u32 *) &a)[1];
        func_0201bd78(self_va, func_0205ab44(DS_PTR(u16, self->f20)[1]), self->f1b,
                      (u8) sub, argbuf, self->f42, (u32) argbuf + 4);
        ds_stack_restore(mark);
    } else {
        set_xy(&self->a, fx >> 12, (u8) (fy >> 12));
        self->a.id = self->f42;
        n          = self->f1c;
        if (n > 0) {
            do {
                enum Screen scr = (self->flags8 & 0x80000000) ? SCR_MAIN : SCR_SUB;
                Slot *s         = &DS_PTR(Slot, DS_ADDR(data_02103374))[scr];
                Entry *e        = (Entry *) s + s->count;
                n--;
                e->w[0] = ((u32 *) &self->a)[0];
                e->w[1] = ((u32 *) &self->a)[1];
                s->count++;
                self->a.x += 0x20;
                self->a.id += self->a.hi * 4;
            } while (n > 0);
        }
    }
    return 1;
}
