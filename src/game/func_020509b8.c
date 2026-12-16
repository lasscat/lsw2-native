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
    s32 mode;
    ds_ptr obj;
    u16 w;

    mode = p->fa;
    /* smulbb r5,r4,#0x18; ldrh r5,[data_020ef58a + r5] */
    w = DS_FIELD_R(u16, DS_ADDR(data_020ef58a) + (u32)mode * 24u, 0);
    if (game_save_is_extra_enabled((s32)DS_ADDR(data_02104d90), 0xe)) {
        mode = func_0207b68c(mode) ? 0x43 : 0x10;
    } else if (game_save_is_extra_enabled((s32)DS_ADDR(data_02104d90), 0x10)) {
        mode = func_0207b68c(mode) ? 0x20 : 0x9;
    }

    /* v[3] and f8 are local stack words (sp+4..0xc, sp+0) whose ds_ptr is
       passed to func_020508f8 -> allocated on the DS scratch stack. */
    ds_ptr mark = ds_stack_mark();
    ds_ptr v_va = ds_stack_alloc(12);
    DS_FIELD_W(s32, v_va, 0, p->f0 << 12);
    DS_FIELD_W(s32, v_va, 4, p->f2 << 12);
    DS_FIELD_W(s32, v_va, 8, p->f4 << 12);
    obj = func_020508f8(mode, v_va, p->fb, p->fc, (s32)p->f8);
    ds_stack_restore(mark);

    func_02083cd8(DS_ADDR(data_021098d0), obj, a1, a2);
    if (p->fd != 0xc) {
        func_0202c498(obj + 0x5e0, (s8)p->fd);
        if (p->fd == 0xb) {
            DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 9, 1, 1, 0);
        }
        if (p->fd == 8 && game_save_is_extra_enabled((s32)DS_ADDR(data_02104d90), 9)) {
            func_02004404(obj, 6);
        }
    }
    if (game_save_is_extra_enabled((s32)DS_ADDR(data_02104d90), 0xe) ||
        game_save_is_extra_enabled((s32)DS_ADDR(data_02104d90), 0x10)) {
        func_02003998(obj, (s8)(w & 0xffu));
    }
    return obj;
}
