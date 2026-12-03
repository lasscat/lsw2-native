/* Converted from lsw2-cpp (func_0206a96c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Entity Entity;

typedef struct EntityVtbl {
    void (*unknown00)(Entity *self);
    void (*unknown04)(Entity *self); /* Slot 0x04. */
    ds_ptr unknown08;
    ds_ptr unknown0c;
    ds_ptr unknown10;
    ds_ptr unknown14;
    ds_ptr unknown18;
    ds_ptr unknown1c;
    ds_ptr unknown20;
    void (*action)(Entity *self, s32 a, s32 b, s32 c, s32 d); /* Slot 0x24. */} EntityVtbl;

typedef struct Entity {
    ds_ptr vt;
    u8 pad04[0xd4 - 0x4];
    u8 f0d4[4]; /* 0xd4. */} Entity;

typedef struct Owner {
    u8 pad00[0x28];
    ds_ptr parent; /* 0x28. */
    ds_ptr child; /* 0x2c. */
    u8 pad30[0x86 - 0x30];
    u16 step; /* 0x86. */} Owner;

/* Configuration block copied into a freshly created object. */
typedef struct Config {
    u8 pad[0x24];
    s32 f24;
    s32 f28;
    s32 f2c;
    s32 f30;
    s32 f34;
    s32 f38;
    u16 f3c;
    u16 f3e;
    u16 f40;
    u16 f42;
    u8 f44;
    u8 f45;} Config;

void func_0206a96c(ds_ptr self_va) {
    Owner *self = (self_va != 0u) ? DS_PTR(Owner, self_va) : NULL;
    Entity *obj;

    if (self->child != 0) {
        self->child->vt->unknown04(self->child);
    }
    self->child = 0;
    if (self->step == 0) {
        func_0209f5d0(self->parent->f0d4);
        self->parent->vt->action(self->parent, 139, 0, 1, 0);
        self->parent->vt->action(self->parent, 1, 0, 1, 0);
    }
    if (self->step < 3) {
        obj = func_0205e80c(444, 0, 4);
        if (obj != 0) {
            Config cfg;
            cfg.f24 = 0;
            cfg.f28 = 0;
            cfg.f2c = 0;
            cfg.f30 = 0x1000;
            cfg.f34 = 0x1000;
            cfg.f38 = 0x1000;
            cfg.f3c = 0;
            cfg.f3e = 0;
            cfg.f40 = 0;
            cfg.f44 = 1;
            cfg.f45 = 1;
            obj = func_0200ff50(obj, 4, self->step + 614, 0, &cfg);
        }
        self->child = obj;
        self->child->vt->action(self->child, 0, 0, 1, 0);
        if (self->step == 2) {
            self->child->vt->action(self->child, 138, 1, 1, 0);
        }
        self->step++;
    }
}
