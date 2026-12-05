/* Converted from lsw2-cpp (func_020bbeb0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;} File;

typedef struct {
    u32 f0;
    u16 f4;
    u8 f6;
    u8 f7;
    u8 f8;
    u8 f9;
    u8 fa;
    u8 fb;
    u8 fc;} Rec;

typedef struct {
    u8 pad[0x90];
    u16 f90;} Sub;

void func_020bbeb0(ds_ptr arg0, ds_ptr arg1) {
    File *src = DS_PTR(File, arg1);
    Sub *sub  = DS_PTR(Sub, arg0 + 0x300);
    Rec *rec;
    s32 count;
    s32 i;
    ds_ptr p;

    count = src->f0;
    rec   = DS_PTR(Rec, arg1 + (u32)src->f2);

    DS_FIELD_W(u32, arg0, 0x38c, rec->f0);
    sub->f90                      = rec->f4;
    DS_FIELD_W(u8, arg0, 0x392, rec->f6);
    DS_FIELD_W(u8, arg0, 0x393, rec->f7);
    DS_FIELD_W(u8, arg0, 0x394, rec->f8);
    DS_FIELD_W(u8, arg0, 0x395, rec->f9);
    DS_FIELD_W(u8, arg0, 0x396, rec->fa);
    DS_FIELD_W(u8, arg0, 0x397, rec->fb);
    DS_FIELD_R(u32, arg0, 0x384) |= rec->fc;

    p                              = func_020bd5d4(arg1 + (u32)src->f4);
    DS_FIELD_W(ds_ptr, arg0, 0x48, p);
    DS_FIELD_W(u8, arg0, 0x39c, (DS_FIELD_R(s32, p, 0x10) > 0) ? 1 : 0);

    for (i = 2; i < count; i++) {
        func_020bc530(arg0, func_020be37c(arg1 + (u32)DS_FIELD_R(u16, arg1, (u32)i * 2 + 2)));
    }
}
