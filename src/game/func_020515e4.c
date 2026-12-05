/* Converted from lsw2-cpp (func_020515e4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x, y, z;} Vec;

typedef struct {
    u8 d[0x48];} Mtx;

ds_ptr func_020515e4(ds_ptr arg0, ds_ptr arg1, ds_ptr arg2) {
    ds_ptr mark;
    ds_ptr m_va;
    ds_ptr pos_va;
    ds_ptr scale_va;
    ds_ptr rot_va;
    ds_ptr obj;
    Vec *pos;
    Vec *scale;
    u16 *rot;
    u16 type;
    s32 pz;
    s32 py;
    s32 px;
    u16 w;
    s32 sz;
    s32 sy;
    s32 sx;

    /* ldrh [data_020ed688 + index*2], index = u16 at arg0+8. */
    type = DS_FIELD_R(u16, DS_ADDR(data_020ed688), (u32) DS_FIELD_R(u16, arg0, 8) * 2);
    if (type >= 444) {
        return 0;
    }

    /* ARM passes the addresses of these locals to DS calls; keep them in the
     * DS scratch arena so those addresses are valid DS VAs. */
    mark     = ds_stack_mark();
    m_va     = ds_stack_alloc(0x48);
    pos_va   = ds_stack_alloc(0xC);
    scale_va = ds_stack_alloc(0xC);
    rot_va   = ds_stack_alloc(0x6);
    pos   = DS_PTR(Vec, pos_va);
    scale = DS_PTR(Vec, scale_va);
    rot   = DS_PTR(u16, rot_va);

    pz      = DS_FIELD_R(s16, arg0, 4) << 12;
    py      = DS_FIELD_R(s16, arg0, 2) << 12;
    px      = DS_FIELD_R(s16, arg0, 0) << 12;
    pos->x  = px;
    pos->y  = py;
    pos->z  = pz;
    w       = (u16) ((DS_FIELD_R(s16, arg0, 0xC) << 16) / 360);
    rot[0]  = 0;
    rot[1]  = w;
    rot[2]  = 0;
    sz      = DS_FIELD_R(s16, arg0, 0x14) << 12;
    sy      = DS_FIELD_R(s16, arg0, 0x12) << 12;
    sx      = DS_FIELD_R(s16, arg0, 0x10) << 12;
    scale->x = sx;
    scale->y = sy;
    scale->z = sz;
    func_020accac(m_va, pos_va, rot_va, scale_va);
    obj = func_02015138(type, 0, m_va);
    func_0208fec8(DS_FIELD_R(s32, DS_ADDR(data_0210930c), 0x68), obj);
    func_02083cd8(DS_ADDR(data_021098d0), obj, arg1, arg2);
    ds_stack_restore(mark);
    return obj;
}
