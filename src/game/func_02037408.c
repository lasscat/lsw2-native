/* Converted from lsw2-cpp (func_02037408) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x, y, z;} V3;

void func_02037408(ds_ptr arg0) {
    V3 v;
    v.x = 0;
    v.y = 0;
    v.z = 0;
    {
        s32 *src = (s32 *) &v;
        ds_ptr dest_va = (ds_ptr)((u32)DS_FIELD_R(ds_ptr, arg0, 4) + 0x60u);
        s32 *dest = DS_PTR(s32, dest_va);
        if (dest != src) {
            dest[0] = src[0];
            dest[1] = src[1];
            dest[2] = src[2];
        }
    }
}
