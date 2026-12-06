/* Converted from lsw2-cpp (func_02057260) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Vec3 {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct Game {
    u8 pad[0x430C];
    Vec3 vecs[4];
    u8 flags[4];} Game;

typedef struct Source {
    u8 pad0[4];
    Vec3 vec;
    u8 pad1[0x1D];
    u8 flag;} Source;

typedef struct Owner {
    u8 pad[0x808];
    ds_ptr source;} Owner;

enum {
    SLOT_COUNT = 4
};
enum {
    SLOT_FLAGS_OFFSET = 0x433C
};

/* For each of the SLOT_COUNT slots: reset the slot vector to DS_GLOBAL(Vec3, data_020ff9b4) (skipped when the
 * slot address is DS_GLOBAL(Vec3, data_020ff9b4) itself) and the slot flag byte to 0xFF. Then, if owner
 * 19 + i and its source (+0x808) are non-NULL, copy the source vector (+0x4) and flag byte
 * (+0x2D) into the slot instead. */
void func_02057260(void) {
    Source *src;
    const Vec3 *slots = DS_PTR(const Vec3, DS_ADDR(data_0210909c));
    s32 x             = DS_GLOBAL(Vec3, data_020ff9b4).x;
    s32 y             = DS_GLOBAL(Vec3, data_020ff9b4).y;
    s32 z             = DS_GLOBAL(Vec3, data_020ff9b4).z;
    const Vec3 *slot;
    u8 *flag;
    Owner *owner;
    u8 i;
    for (i = 0; i < SLOT_COUNT; i++) {
        slot = &slots[i];
        if (slot != DS_PTR(const Vec3, DS_ADDR(data_020ff9b4))) {
            DS_GLOBAL(Game, data_02104d90).vecs[i].x = x;
            DS_GLOBAL(Game, data_02104d90).vecs[i].y = y;
            DS_GLOBAL(Game, data_02104d90).vecs[i].z = z;
        }
        flag  = DS_PTR(u8, DS_ADDR(data_02104d90) + i + SLOT_FLAGS_OFFSET);
        *flag = 0xFF;
        ds_ptr owner_va = DS_PTR(ds_ptr, DS_ADDR(data_0210930c))[19 + i];
        owner = (owner_va != 0u) ? DS_PTR(Owner, owner_va) : NULL;
        if (owner != NULL && owner->source != 0u) {
            src = DS_PTR(Source, owner->source);
            if (slot != &src->vec) {
                DS_GLOBAL(Game, data_02104d90).vecs[i].x = src->vec.x;
                DS_GLOBAL(Game, data_02104d90).vecs[i].y = src->vec.y;
                DS_GLOBAL(Game, data_02104d90).vecs[i].z = src->vec.z;
            }
            *flag = src->flag;
        }
    }
}
