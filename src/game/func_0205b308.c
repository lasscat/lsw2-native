/* Converted from lsw2-cpp (func_0205b308) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u32 key : 16;
    u32 cnt : 7;
    u32 flag : 1;
    u32 rest : 8;} Packed;

typedef struct {
    s32 data;
    s32 unk_04;
    Packed packed;} Payload;

typedef struct Node {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0c;
    ds_ptr payload;} Node;

typedef struct {
    s32 size;
    s32 sentinel;
    ds_ptr first;} Tree;

typedef struct {
    ds_ptr next;
    ds_ptr last;} Cursor;

void func_0205b308(ds_ptr tree_va, s32 force) {
    ds_ptr mark;
    ds_ptr next_va;
    ds_ptr key_va;
    ds_ptr *next;
    u16 *key;
    ds_ptr cur;
    ds_ptr end;
    ds_ptr payload;
    u32 w;
    u32 cnt;
    Cursor c;

    cur = DS_FIELD_R(ds_ptr, tree_va, 0x8);
    end = tree_va + 0x4u;
    c.last = cur;

    mark    = ds_stack_mark();
    next_va = ds_stack_alloc(sizeof(ds_ptr));
    key_va  = ds_stack_alloc(sizeof(u16));
    next    = DS_PTR(ds_ptr, next_va);
    key     = DS_PTR(u16, key_va);

    if (cur == end) {
        ds_stack_restore(mark);
        return;
    }
    do {
        *next = cur;
        func_0205b5d8(next_va);
        payload = DS_FIELD_R(ds_ptr, cur, 0x10);
        w       = DS_FIELD_R(u32, payload, 0x8);
        /* flag = (w << 8) >> 31 (ARM lsl #8 / lsrs #0x1f). */
        if (((w << 8) >> 31) == 0u) {
            /* cnt = (w << 9) >> 25 (ARM lsl #9 / lsrs #0x19). */
            cnt = (w << 9) >> 25;
            if (force == 0 && cnt != 0u) {
                w = (w & ~0x7f0000u) | ((cnt - 1u) << 16);
                DS_FIELD_W(u32, payload, 0x8, w);
            } else {
                *key = (u16) DS_FIELD_R(u32, payload, 0x8);
                func_0205e5b0((s32) DS_FIELD_R(s32, payload, 0));
                func_0205e84c((s32) payload);
                func_0205b3cc((s32) tree_va, (s32) key_va);
            }
        }
        cur = *next;
    } while (cur != end);
    c.last = cur;
    ds_stack_restore(mark);
}
