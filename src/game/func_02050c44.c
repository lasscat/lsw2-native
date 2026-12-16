/* Converted from lsw2-cpp (func_02050c44) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x, y, z;} Vec;

typedef struct {
    u8 pad[0x4c];
    s32 vals[4];} Tbl;

s32 func_02050c44(ds_ptr arg0) {
    ds_ptr pos_va;
    Vec *pos;
    u8 idx;
    u32 n;
    u32 i;
    s32 vz = DS_FIELD_R(s16, arg0, 4) << 12;
    s32 vy = DS_FIELD_R(s16, arg0, 2) << 12;
    s32 vx = DS_FIELD_R(s16, arg0, 0) << 12;

    pos_va = ds_stack_alloc(sizeof(Vec));
    pos = DS_PTR(Vec, pos_va);
    pos->x = vx;
    pos->y = vy;
    pos->z = vz;
    idx   = DS_FIELD_R(u8, arg0, 8);
    if (game_save_has_flag(DS_ADDR(data_02104d90), 10) != 0) {
        n = 0;
        for (i = 0; i < 4; i++) {
            if (DS_GLOBAL(Tbl, data_0210930c).vals[i] != 0) {
                n++;
            }
        }
        if (n >= 2) {
            return 0;
        }
    }
    return game_party_spawn_slot_actor(DS_ADDR(data_0210930c), DS_FIELD_R(u8, arg0, 9), idx, pos_va, 1);
}
