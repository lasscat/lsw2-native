/* Converted from lsw2-cpp (func_0208a8d0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* 8-byte list entries: a flag byte, a counter byte and a -1 word. */
typedef struct {
    u8 field_00;
    u8 field_01;
    u16 pad_02;
    s32 field_04;} Unk_0208a8d0_Entry;

/* Sub-object at object+0x2000: the list of 0xb4 entries and a flag byte. */
typedef struct {
    u8 pad_000[0x2c0];
    Unk_0208a8d0_Entry entries[0xb4];
    u8 pad_860[0x208];
    u8 flag;} Unk_0208a8d0_Sub;

typedef struct {
    u8 pad_000[0x2000];
    Unk_0208a8d0_Sub sub;} Unk_0208a8d0;

void func_0208a8d0(s32 arg0) {
    ds_ptr obj;
    u32 i;
    ds_ptr entry;

    obj = (ds_ptr) arg0;

    DS_PTR(Unk_0208a8d0, obj)->sub.flag = 1;

    /* 0x168 records of 0x18 bytes at the start of the object. */
    entry = obj;
    for (i = 0; i < 0x168; i++) {
        func_020891fc((s32) entry);
        entry = (ds_ptr) ((u32) entry + 0x18);
    }

    for (i = 0; i < 0xb4; i++) {
        DS_PTR(Unk_0208a8d0, obj)->sub.entries[i].field_00 = 0xff;
        DS_PTR(Unk_0208a8d0, obj)->sub.entries[i].field_01 = 0;
        DS_PTR(Unk_0208a8d0, obj)->sub.entries[i].field_04 = -1;
    }
}
