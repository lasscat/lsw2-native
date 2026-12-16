/* Converted from lsw2-cpp (func_020852c8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Frozen ARM call names for the libc wrappers are sprintf/strcat (addresses
 * 0x020e0c54 / 0x020e0ee4); the native prototypes are ds_sprintf/ds_strcat
 * with the same ABI. Alias the frozen names locally so the direct call set is
 * unchanged without redeclaring a libc builtin. */
#define sprintf ds_sprintf
#define strcat  ds_strcat

typedef struct {
    u8 pad00[0x0c];
    ds_ptr f0c;
    ds_ptr f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    u32 f20;
    u8 pad24[0x0c];
    u8 f30[0xc];} Unk_020852c8;

void func_020852c8(ds_ptr p_va) {
    ds_ptr mark;
    ds_ptr text_va;
    ds_ptr v_va;
    s16 *v;
    ds_ptr entry;
    s32 prev;
    s32 y;
    s32 id;

    /* text (buf) and v are passed by address to DS calls; keep them in the
     * DS scratch arena so those addresses are valid DS VAs. */
    mark    = ds_stack_mark();
    text_va = ds_stack_alloc(0x40);
    v_va    = ds_stack_alloc(0x8);
    v = DS_PTR(s16, v_va);

    prev = DS_FIELD_R(s32, p_va, 0x14);
    y    = 0x20;
    MIi_CpuClearFast(0, func_02053b14(DS_FIELD_R(ds_ptr, p_va, 0x10)) + 0x100, 0x440);
    entry = (ds_ptr) ((u32) p_va + 0x30);

    id = (s32) DS_FIELD_R(u32, p_va, 0x20);
    while (id < 0x12 && id < (s32) (DS_FIELD_R(u32, p_va, 0x20) + 8)) {
        sprintf(text_va, DS_ADDR(data_020ff400), game_text_decode_string(id + 0x243));
        if (func_0208671c(DS_ADDR(data_02104d90), id) != 0) {
            strcat(text_va, game_text_decode_string(game_save_is_extra_enabled(DS_ADDR(data_02104d90), id) + 0x53));
        } else {
            strcat(text_va, game_text_decode_string(0x240));
        }
        strcat(text_va, DS_ADDR(data_020ff408));
        if (DS_FIELD_R(s32, p_va, 0x1c) == id) {
            func_0206574c(DS_FIELD_R(ds_ptr, p_va, 0xc), 3, -2);
        } else {
            if (!func_02086740(DS_ADDR(data_02104d90), id)) {
                func_0206574c(DS_FIELD_R(ds_ptr, p_va, 0xc), 9, -2);
            } else {
                func_0206574c(DS_FIELD_R(ds_ptr, p_va, 0xc), 0, -2);
            }
        }
        prev = func_02065be8(DS_FIELD_R(ds_ptr, p_va, 0xc), prev, 0x80, y, text_va, 1);
        v[2] = func_02065840(DS_FIELD_R(ds_ptr, p_va, 0xc), text_va);
        v[3] = 0xe;
        v[0] = 0x80;
        v[0] -= (v[2] + 1) / 2;
        v[1] = (s16) y;
        func_02064b10(entry, v_va, v_va + 4);
        y += 0x10;
        id++;
        entry = (ds_ptr) ((u32) entry + 0xc);
    }
    ds_stack_restore(mark);
}
