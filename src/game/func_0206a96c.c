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

typedef void (*fn_unknown04)(ds_ptr self);
typedef void (*fn_action)(ds_ptr self, s32 a, s32 b, s32 c, s32 d);

void func_0206a96c(ds_ptr self_va) {
    ds_ptr child_va;
    ds_ptr parent_va;
    ds_ptr obj_va;
    u16 step;

    child_va = DS_FIELD_R(ds_ptr, self_va, 0x2c);
    if (child_va != 0) {
        DS_VCALL(child_va, 4, fn_unknown04, child_va);
    }
    DS_FIELD_W(ds_ptr, self_va, 0x2c, 0);
    step = DS_FIELD_R(u16, self_va, 0x86);
    if (step == 0) {
        parent_va = DS_FIELD_R(ds_ptr, self_va, 0x28);
        func_0209f5d0(parent_va + 0xd4u);
        DS_VCALL(parent_va, 0x24, fn_action, parent_va, 139, 0, 1, 0);
        DS_VCALL(parent_va, 0x24, fn_action, parent_va, 1, 0, 1, 0);
    }
    if (step < 3) {
        obj_va = func_0205e80c(444, 0, 4);
        if (obj_va != 0) {
            ds_ptr mark = ds_stack_mark();
            ds_ptr config = ds_stack_alloc(sizeof(Config));
            Config *cfg = DS_PTR(Config, config);
            cfg->f24 = 0;
            cfg->f28 = 0;
            cfg->f2c = 0;
            cfg->f30 = 0x1000;
            cfg->f34 = 0x1000;
            cfg->f38 = 0x1000;
            cfg->f3c = 0;
            cfg->f3e = 0;
            cfg->f40 = 0;
            cfg->f44 = 1;
            cfg->f45 = 1;
            obj_va = func_0200ff50(obj_va, 4, (s32)step + 614, 0, (s32)config);
            ds_stack_restore(mark);
        }
        DS_FIELD_W(ds_ptr, self_va, 0x2c, obj_va);
        child_va = DS_FIELD_R(ds_ptr, self_va, 0x2c);
        DS_VCALL(child_va, 0x24, fn_action, child_va, 0, 0, 1, 0);
        if (step == 2) {
            DS_VCALL(child_va, 0x24, fn_action, child_va, 138, 1, 1, 0);
        }
        DS_FIELD_W(u16, self_va, 0x86, (u16) (step + 1));
    }
}
