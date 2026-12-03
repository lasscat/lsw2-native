/* Converted from lsw2-cpp (func_020852c8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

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
    Unk_020852c8 *p = (p_va != 0u) ? DS_PTR(Unk_020852c8, p_va) : NULL;
    char buf[0x40];
    char *text;
    s32 prev;
    s32 y;
    u8 *entry;
    s32 id;
    s16 v[4];

    prev = p->f14;
    y    = 0x20;
    MIi_CpuClearFast(NULL, func_02053b14(p->f10) + 0x100, 0x440);
    entry = p->f30;
    text  = buf;

    id = p->f20;
    while (id < 0x12 && id < p->f20 + 8) {
        ds_sprintf(text, DS_ADDR(data_020ff400), func_02066708(id + 0x243));
        if (func_0208671c(DS_ADDR(data_02104d90), id) != 0) {
            ds_strcat(text, func_02066708(func_020867ec(DS_ADDR(data_02104d90), id) + 0x53));
        } else {
            ds_strcat(text, func_02066708(0x240));
        }
        ds_strcat(text, DS_ADDR(data_020ff408));
        if (p->f1c == id) {
            func_0206574c(p->f0c, 3, -2);
        } else {
            if (!func_02086740(DS_ADDR(data_02104d90), id)) {
                func_0206574c(p->f0c, 9, -2);
            } else {
                func_0206574c(p->f0c, 0, -2);
            }
        }
        prev = func_02065be8(p->f0c, prev, 0x80, y, text, 1);
        v[2] = func_02065840(p->f0c, text);
        v[3] = 0xe;
        v[0] = 0x80;
        v[0] -= (v[2] + 1) / 2;
        v[1] = y;
        func_02064b10(entry, &v[0], &v[2]);
        y += 0x10;
        id++;
        entry += 0xc;
    }
}
