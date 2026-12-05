/* Converted from lsw2-cpp (func_02050e2c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x, y, z;} Vec;

typedef struct {
    u8 pre[0x48];} Tpl;

ds_ptr func_02050e2c(ds_ptr arg0, s32 a1, s32 a2) {
    ds_ptr mark;
    ds_ptr t_va;
    ds_ptr pos_va;
    ds_ptr p_va;
    ds_ptr v_va;
    ds_ptr obj;
    Vec *pos;
    u16 *p;
    s32 *v;
    u16 w;
    s32 vz;
    s32 vy;
    s32 vx;

    /* ARM builds these locals on sp and passes their addresses to DS calls;
     * allocate them in the DS scratch arena so those addresses are valid DS VAs. */
    mark   = ds_stack_mark();
    t_va   = ds_stack_alloc(0x48);
    pos_va = ds_stack_alloc(0xC);
    p_va   = ds_stack_alloc(0x8);
    v_va   = ds_stack_alloc(0xC);
    pos = DS_PTR(Vec, pos_va);
    p   = DS_PTR(u16, p_va);
    v   = DS_PTR(s32, v_va);

    vz    = DS_FIELD_R(s16, arg0, 4) << 12;
    vy    = DS_FIELD_R(s16, arg0, 2) << 12;
    vx    = DS_FIELD_R(s16, arg0, 0) << 12;
    pos->x = vx;
    pos->y = vy;
    pos->z = vz;
    w     = (u16) ((DS_FIELD_R(u16, arg0, 0xA) << 16) / 360);
    p[0]  = 0;
    p[1]  = w;
    p[2]  = 0;
    v[0]  = 0x1000;
    v[1]  = 0x1000;
    v[2]  = 0x1000;
    func_020accac(t_va, pos_va, p_va, v_va);
    obj = func_02015138(DS_FIELD_R(u16, arg0, 8), 0, t_va);
    func_02015dcc(obj, DS_FIELD_R(u8, arg0, 0xD), DS_FIELD_R(u8, arg0, 0xC), DS_FIELD_R(u8, arg0, 0xE),
                  DS_FIELD_R(u8, arg0, 0xF), DS_FIELD_R(u8, arg0, 0x10));
    func_02083cd8(DS_ADDR(data_021098d0), obj, a1, a2);
    func_0208fec8(DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68), obj);
    ds_stack_restore(mark);
    return obj;
}
