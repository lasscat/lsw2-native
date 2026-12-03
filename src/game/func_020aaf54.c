/* Converted from lsw2-cpp (func_020aaf54) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020aaf54 (596 bytes).
 * Names and types are inferred from the binary.
 */
typedef struct Chunk {
    ds_ptr f00;
    u8 pad04[0x08];
    u16 f0c;
    u16 f0e;} Chunk;

typedef struct Node {
    u32 f00;
    u8 pad04[0x0c];
    ds_ptr f10;} Node;

typedef struct Obj {
    ds_ptr f00;
    ds_ptr f04;
    ds_ptr f08;
    ds_ptr f0c;
    u16 f10;
    u8 pad12[0x02];
    u16 f14;} Obj;

/* Address of the per-stream data block inside a chunk header. */
#define CHUNK_DATA(base) ((u8 *) (base) + *(u32 *) ((u8 *) (base) + ((Chunk *) (base))->f0e + 0xc))

void func_020aaf54(ds_ptr self, u16 arg1) {
    u16 values[5];
    void *entry;
    Node *found;
    u16 key;
    void *table;
    Chunk *chunk;
    u8 *ptr;
    u32 *p;
    void *val;

    self->f10 = arg1;
    key       = self->f10;
    table     = *(void **) DS_ADDR(data_021027f4);
    func_0205af6c(&entry, table, &key);
    found = entry;
    if (found != (Node *) ((u8 *) table + 4)) {
        func_0205b1e0(table, found->f10, 1);
        chunk = found->f10->f00;
    } else {
        chunk = 0;
    }
    self->f00 = chunk;
    if (chunk == 0) {
        self->f00 = func_0205ab30(self->f10);
        DC_FlushRange(self->f00, func_020c293c(self->f00) + 0x20);
        self->f04 = func_020c6578(self->f00);
        p         = (u32 *) (self->f00 + self->f00->f0c);
        if (self->f00->f0e == 1) {
            val = (DS_FIELD_R(u32, self->f00, 0) == 0x30585442) ? self->f00 + p[0] : NULL;
        } else {
            val = self->f00 + p[1];
        }
        self->f0c = val;
        if (val != 0) {
            func_0201c778(values);
            self->f08 = func_020abe14(DS_ADDR(data_0210a0b4), self->f0c, values);
            if (func_020ab900(self, self->f0c, self->f08) != 0) {
                func_020ab8e4(self, self->f00, self->f0c);
            }
            func_020c4070(self->f04, self->f0c);
        }
    } else {
        self->f04 = func_020c6578(chunk);
        p         = (u32 *) (self->f00 + self->f00->f0c);
        if (self->f00->f0e == 1) {
            val = (DS_FIELD_R(u32, self->f00, 0) == 0x30585442) ? self->f00 + p[0] : NULL;
        } else {
            val = self->f00 + p[1];
        }
        self->f0c = val;
        if (val != 0) {
            ptr       = func_020abc58(DS_ADDR(data_0210a07c), self->f10);
            self->f08 = ptr;
            if (*(u8 *) (ptr + 0xc) & 4) {
                self->f14 |= 1;
            }
        }
    }
    if (self->f0c != 0) {
        func_020c61e0(CHUNK_DATA(self->f04), 0, 0x40);
        func_020c61e0(CHUNK_DATA(self->f04), 0, 0x80);
    }
    func_020c6240(CHUNK_DATA(self->f04), 0, 0x3f000000);
    func_020c6240(CHUNK_DATA(self->f04), 0, 0x8000);
    func_020abbec(DS_ADDR(data_0210a07c), self);
}
