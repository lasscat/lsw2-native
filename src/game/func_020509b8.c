/* Converted from lsw2-cpp (func_020509b8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable class TileMap to DS_VCALL */

typedef struct {
    s16 f0;
    s16 f2;
    s16 f4;
    u16 f6;
    u16 f8;
    u8 fa;
    u8 fb;
    u8 fc;
    u8 fd;} In;

ds_ptr func_020509b8(ds_ptr p_va, s32 a1, s32 a2) {
    In *p = (p_va != 0u) ? DS_PTR(In, p_va) : NULL;
    s32 v[3];
    s32 mode;
    ds_ptr obj;
    u16 w;
    s32 ta, tb, tc;

    mode = p->fa;
    w    = *(u16 *) ((u8 *) DS_ADDR(data_020ef58a) + (s16) mode * 24);
    if (func_020867ec(DS_ADDR(data_02104d90), 0xe)) {
        mode = func_0207b68c(mode) ? 0x43 : 0x10;
    } else if (func_020867ec(DS_ADDR(data_02104d90), 0x10)) {
        mode = func_0207b68c(mode) ? 0x20 : 0x9;
    }
    tc   = p->f4 << 12;
    tb   = p->f2 << 12;
    ta   = p->f0 << 12;
    v[0] = ta;
    v[1] = tb;
    v[2] = tc;
    obj  = func_020508f8(mode, v, p->fb, p->fc, p->f8);
    func_02083cd8((ds_ptr) DS_ADDR(data_021098d0), obj, a1, a2);
    if (p->fd != 0xc) {
        func_0202c498((void *) ((u8 *) obj + 0x5e0), p->fd);
        if (p->fd == 0xb) {
            DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 9, 1, 1, 0);
        }
        if (p->fd == 8 && func_020867ec(DS_ADDR(data_02104d90), 9)) {
            func_02004404((void *) obj, 6);
        }
    }
    if (func_020867ec(DS_ADDR(data_02104d90), 0xe) || func_020867ec(DS_ADDR(data_02104d90), 0x10)) {
        func_02003998((void *) obj, w);
    }
    return obj;
}
