/* Converted from lsw2-cpp (func_0201cc30) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x, y, z;} Vec3;

typedef struct {
    u8 pad[0x38];
    ds_ptr anims;} Shared4;

typedef struct {
    u8 pad[4];
    ds_ptr s4;} Shared;

typedef struct {
    u8 pad[0x68];
    ds_ptr g68;} Globals;

typedef struct {
    u8 pad[0x1d1];
    u8 f1d1;
    u8 f1d2;
    u8 f1d3;
    u8 f1d4;
    u8 f1d5;} Obj;

typedef struct {
    u8 pad[0x5da];
    u8 slot;} Owner;

void func_0201cc30(ds_ptr obj_va, ds_ptr owner_va) {
    Obj *obj = (obj_va != 0u) ? DS_PTR(Obj, obj_va) : NULL;
    Owner *owner = (owner_va != 0u) ? DS_PTR(Owner, owner_va) : NULL;
    u8 slot    = owner->slot;
    void *eng  = func_020aaeb4();
    Shared *sh = *(Shared **) (DS_GLOBAL(Globals, data_0210930c).g68 + 0x38c);
    u8 t;

    if (obj == DS_ADDR(data_02101b24)[slot]) {
        return;
    }
    t = obj->f1d3;
    if (t != 0) {
        func_020a0418(eng, sh->s4->anims + (t - 1) * 8, 1);
    } else {
        t = obj->f1d4;
        if (t != 0) {
            func_020a0418(eng, sh->s4->anims + (t - 1) * 8, 0);
        }
    }
    t = obj->f1d5;
    if (t != 0) {
        Vec3 v;
        v.x = 0;
        v.y = (t - 1) << 12;
        v.z = 0;
        func_020a98f8(eng, &v);
    }
    t = obj->f1d1;
    if (t != 0) {
        func_020a95d4(eng, t - 1, 0x1e);
    }
    t = obj->f1d2;
    if (t != 0) {
        func_020675d8((u8 *) (*(Shared **) (DS_GLOBAL(Globals, data_0210930c).g68 + 0x38c))->s4 + 0x28, t);
    }
    DS_ADDR(data_02101b24)[slot] = obj;
}
