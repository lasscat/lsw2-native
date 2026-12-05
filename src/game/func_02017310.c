/* Converted from lsw2-cpp (func_02017310) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02017310 (588 bytes).
 * Spawns a companion entity for the three self types 0x74, 0x75 and 0x6f and
 * copies the position of self over to it.
 */
typedef struct {
    s32 x, y, z;} Vec;

typedef struct {
    u8 pre[0x24];
    Vec pos;
    s32 s[3];
    u16 w[4];
    u8 f[2];} Tpl;

typedef struct {
    u8 pre[0x8c];
    Tpl tpl;
    u8 mid[0x13e];
    u16 type;} Ent;

void func_02017310(ds_ptr self_va) {
    Ent *self = (self_va != 0u) ? DS_PTR(Ent, self_va) : NULL;
    ds_ptr locals_mark = ds_stack_mark();
    u8 *base = DS_PTR(u8, ds_stack_alloc(0xfc));
    s32 *v = (s32 *) (base + 0x18);
    u16 *p = (u16 *) (base + 0x10);
    Tpl *t = (Tpl *) (base + 0xb4);
    u16 type = self->type;

    if (type == 0x74) {
        ds_ptr obj;
        Ent *obj_ent;
        s32 *sp;
        int var;
        v[0] = 0x1000;
        v[1] = 0x1000;
        v[2] = 0x1000;
        p[0] = 0;
        p[1] = self->tpl.w[1];
        p[2] = 0;
        func_020accac(ds_host_to_va(t), ds_host_to_va(&self->tpl.pos), ds_host_to_va(p), ds_host_to_va(v));
        obj = func_02015138(0x7f, 0, ds_host_to_va(t));
        obj_ent = DS_PTR(Ent, obj);
        sp  = (s32 *) &self->tpl.pos;
        if ((obj_ent->tpl.pos.x != sp[0]) || (obj_ent->tpl.pos.y != sp[1]) || (obj_ent->tpl.pos.z != sp[2])) {
            var = 1;
        } else {
            var = 0;
        }
        if (var == 0) {
            ds_stack_restore(locals_mark);
            return;
        }
        if ((void *) &obj_ent->tpl.pos != (void *) sp) {
            obj_ent->tpl.pos.x = sp[0];
            obj_ent->tpl.pos.y = sp[1];
            obj_ent->tpl.pos.z = sp[2];
        }
        obj_ent->tpl.f[1] = 1;
    } else if (type == 0x75) {
        ds_ptr obj;
        Ent *obj_ent;
        s32 *sp;
        int var;
        v[0] = 0x1000;
        v[1] = 0x1000;
        v[2] = 0x1000;
        p[0] = 0;
        p[1] = self->tpl.w[1];
        p[2] = 0;
        func_020accac(ds_host_to_va(t), ds_host_to_va(&self->tpl.pos), ds_host_to_va(p), ds_host_to_va(v));
        obj = func_02015138(0x80, 0, ds_host_to_va(t));
        obj_ent = DS_PTR(Ent, obj);
        sp  = (s32 *) &self->tpl.pos;
        if ((obj_ent->tpl.pos.x != sp[0]) || (obj_ent->tpl.pos.y != sp[1]) || (obj_ent->tpl.pos.z != sp[2])) {
            var = 1;
        } else {
            var = 0;
        }
        if (var == 0) {
            ds_stack_restore(locals_mark);
            return;
        }
        if ((void *) &obj_ent->tpl.pos != (void *) sp) {
            obj_ent->tpl.pos.x = sp[0];
            obj_ent->tpl.pos.y = sp[1];
            obj_ent->tpl.pos.z = sp[2];
        }
        obj_ent->tpl.f[1] = 1;
    } else if (type == 0x6f) {
        ds_ptr obj;
        Ent *obj_ent;
        s32 *sp;
        int var;
        v[0] = 0x1000;
        v[1] = 0x1000;
        v[2] = 0x1000;
        p[0] = 0;
        p[1] = self->tpl.w[1];
        p[2] = 0;
        func_020accac(ds_host_to_va(t), ds_host_to_va(&self->tpl.pos), ds_host_to_va(p), ds_host_to_va(v));
        obj = func_02015138(0x7e, 0, ds_host_to_va(t));
        obj_ent = DS_PTR(Ent, obj);
        sp  = (s32 *) &self->tpl.pos;
        if ((obj_ent->tpl.pos.x != sp[0]) || (obj_ent->tpl.pos.y != sp[1]) || (obj_ent->tpl.pos.z != sp[2])) {
            var = 1;
        } else {
            var = 0;
        }
        if (var == 0) {
            ds_stack_restore(locals_mark);
            return;
        }
        if ((void *) &obj_ent->tpl.pos != (void *) sp) {
            obj_ent->tpl.pos.x = sp[0];
            obj_ent->tpl.pos.y = sp[1];
            obj_ent->tpl.pos.z = sp[2];
        }
        obj_ent->tpl.f[1] = 1;
    }
    ds_stack_restore(locals_mark);
}
