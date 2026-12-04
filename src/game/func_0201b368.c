/* Converted from lsw2-cpp (func_0201b368) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Cell {
    u32 pad : 18;
    u32 col : 2;
    u32 row : 2;
    u32 rest : 10;} Cell;

typedef struct Obj {
    u8 pad0[0x10];
    u32 lo : 13;
    u32 wide : 1;
    u32 hi : 18;
    u8 pad1[7];
    u8 idx;
    u8 pad2[4];
    ds_ptr res;} Obj;

u32 func_0201b368(ds_ptr obj_va) {
    Obj *obj = (obj_va != 0u) ? DS_PTR(Obj, obj_va) : NULL;
    u8 *p;
    u8 *base;
    u8 *src;
    u32 sum;
    u32 n;
    Cell cell;

    p    = DS_PTR(u8, func_0205ab44(DS_FIELD_R(u16, obj->res, 0x2)));
    base = p + 12;
    base += *(u16 *) (p + 12 + obj->idx * 2);
    src = base + 10 + p[0xb] * 6 + p[0xa] * 2;
    n   = base[0] & 0x1f;
    sum = 0;
    for (; n != 0; n--) {
        u8 *d = (u8 *) &cell;
        d[0]  = src[0];
        d[1]  = src[1];
        d[2]  = src[2];
        d[3]  = src[3];
        src += 4;
        {
            u8 *row = DS_PTR(u8, DS_ADDR(data_027e01f0) + (u32)cell.row * 4);
            sum += row[cell.col] << obj->wide;
        }
    }
    if (obj->wide == 1) {
        return sum << 5;
    }
    return ((sum + 1) & ~1) << 6;
}
