/* Converted from lsw2-cpp (func_02067440) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Element list: 8 byte records {void *ptr; u8 flag;} built by func_02067b00. */
typedef struct ElemList {
    u8 pad0[0xc];
    ds_ptr elems;
    u8 pad10[0x1c - 0x10];
    u16 count;
} ElemList;

/* Chunk allocator: keeps the pointer to the last allocated chunk. */
typedef struct ChunkList {
    u8 pad0[0xc];
    ds_ptr chunk;
} ChunkList;

/* Offset table: u16 offsets at 0x10 + off, followed by one byte per entry. */
typedef struct OffTable {
    u8 pad0[0xa];
    u16 off;
    u8 padC[4];
    u8 data[1];
} OffTable;

void func_02067440(ds_ptr a_va, ds_ptr b_va, ds_ptr c_va) {
    ElemList *a  = (a_va != 0u) ? DS_PTR(ElemList, a_va) : NULL;
    ChunkList *b = (b_va != 0u) ? DS_PTR(ChunkList, b_va) : NULL;
    OffTable *c  = (c_va != 0u) ? DS_PTR(OffTable, c_va) : NULL;
    ds_ptr tab_va;
    ds_ptr bytes_va;
    ds_ptr p;
    u32 i;
    u16 off;

    if (a->count == 0u) {
        return;
    }
    p = b->chunk;
    if (p != 0u) {
        p = func_020e4600(p, a->count, 8u, 0u, DS_ADDR(func_02067af0), 0u);
    }
    a->elems = p;
    b->chunk += (u32)a->count * 8u + 8u;
    tab_va   = c_va + 0x10u + (u32)c->off;
    bytes_va = tab_va + (u32)a->count * 2u;
    for (i = 0u; i < (u32)a->count; i++) {
        off = DS_FIELD_R(u16, tab_va, i * 2u);
        func_02067b00(a->elems + i * 8u, (s8)DS_FIELD_R(u8, bytes_va, i), (s32)(tab_va + (u32)off));
    }
}
