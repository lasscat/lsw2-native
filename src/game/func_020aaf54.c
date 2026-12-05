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

/* Obj field byte offsets (ARM: strh/ldrh/ldr relative to r4). */
#define OBJ_F00 0x0u
#define OBJ_F04 0x4u
#define OBJ_F08 0x8u
#define OBJ_F0C 0xcu
#define OBJ_F10 0x10u
#define OBJ_F14 0x14u

/* ARM: r0 = r3 + ldrh[r3+0xe]; r0 = ldr[r0+0xc]; r0 = r3 + r0. */
#define CHUNK_DATA(base) \
    ((base) + DS_FIELD_R(u32, (base) + DS_FIELD_R(u16, (base), 0xe), 0xc))

void func_020aaf54(ds_ptr self, u16 arg1) {
    ds_ptr mark;
    ds_ptr frame;
    ds_ptr values;
    ds_ptr table;
    ds_ptr found;
    ds_ptr chunk;
    ds_ptr p;
    ds_ptr val;

    mark   = ds_stack_mark();
    frame  = ds_stack_alloc(0x14);
    values = frame + 0x8;

    DS_FIELD_W(u16, self, OBJ_F10, arg1);
    table  = DS_FIELD_R(u32, DS_ADDR(data_021027f4), 0x0);
    DS_FIELD_W(u16, frame, 0x0, DS_FIELD_R(u16, self, OBJ_F10));

    func_0205af6c(frame + 0x4, table, frame + 0x0);

    found = DS_FIELD_R(u32, frame, 0x4);
    chunk = 0;
    if (found != table + 0x4) {
        func_0205b1e0(table, DS_FIELD_R(u32, found, 0x10), 1);
        chunk = DS_FIELD_R(u32, DS_FIELD_R(u32, found, 0x10), 0x0);
    }
    DS_FIELD_W(u32, self, OBJ_F00, chunk);

    if (chunk == 0) {
        DS_FIELD_W(u32, self, OBJ_F00, func_0205ab30(DS_FIELD_R(u16, self, OBJ_F10)));
        DC_FlushRange(DS_FIELD_R(u32, self, OBJ_F00),
                      (u32)func_020c293c(DS_FIELD_R(u32, self, OBJ_F00)) + 0x20u);
        DS_FIELD_W(u32, self, OBJ_F04, func_020c6578(DS_FIELD_R(u32, self, OBJ_F00)));

        p = DS_FIELD_R(u32, self, OBJ_F00) +
            DS_FIELD_R(u16, DS_FIELD_R(u32, self, OBJ_F00), 0xc);
        if (DS_FIELD_R(u16, DS_FIELD_R(u32, self, OBJ_F00), 0xe) == 1) {
            val = (DS_FIELD_R(u32, DS_FIELD_R(u32, self, OBJ_F00), 0x0) == 0x30585442u)
                  ? DS_FIELD_R(u32, self, OBJ_F00) + DS_FIELD_R(u32, p, 0x0)
                  : 0;
        } else {
            val = DS_FIELD_R(u32, self, OBJ_F00) + DS_FIELD_R(u32, p, 0x4);
        }
        DS_FIELD_W(u32, self, OBJ_F0C, val);
        if (val != 0) {
            func_0201c778(values);
            DS_FIELD_W(u32, self, OBJ_F08,
                       func_020abe14(DS_ADDR(data_0210a0b4),
                                     DS_FIELD_R(u32, self, OBJ_F0C), values));
            if (func_020ab900(self, DS_FIELD_R(u32, self, OBJ_F0C),
                              DS_FIELD_R(u32, self, OBJ_F08)) != 0) {
                func_020ab8e4(self, DS_FIELD_R(u32, self, OBJ_F00),
                              DS_FIELD_R(u32, self, OBJ_F0C));
            }
            func_020c4070(DS_FIELD_R(u32, self, OBJ_F04),
                          DS_FIELD_R(u32, self, OBJ_F0C));
        }
    } else {
        DS_FIELD_W(u32, self, OBJ_F04, func_020c6578(chunk));

        p = DS_FIELD_R(u32, self, OBJ_F00) +
            DS_FIELD_R(u16, DS_FIELD_R(u32, self, OBJ_F00), 0xc);
        if (DS_FIELD_R(u16, DS_FIELD_R(u32, self, OBJ_F00), 0xe) == 1) {
            val = (DS_FIELD_R(u32, DS_FIELD_R(u32, self, OBJ_F00), 0x0) == 0x30585442u)
                  ? DS_FIELD_R(u32, self, OBJ_F00) + DS_FIELD_R(u32, p, 0x0)
                  : 0;
        } else {
            val = DS_FIELD_R(u32, self, OBJ_F00) + DS_FIELD_R(u32, p, 0x4);
        }
        DS_FIELD_W(u32, self, OBJ_F0C, val);
        if (val != 0) {
            DS_FIELD_W(u32, self, OBJ_F08,
                       func_020abc58(DS_ADDR(data_0210a07c),
                                     DS_FIELD_R(u16, self, OBJ_F10)));
            if ((DS_FIELD_R(u8, DS_FIELD_R(u32, self, OBJ_F08), 0xc) & 4u) != 0) {
                DS_FIELD_W(u16, self, OBJ_F14,
                           (u16)(DS_FIELD_R(u16, self, OBJ_F14) | 1u));
            }
        }
    }

    if (DS_FIELD_R(u32, self, OBJ_F0C) != 0) {
        func_020c61e0(CHUNK_DATA(DS_FIELD_R(u32, self, OBJ_F04)), 0, 0x40);
        func_020c61e0(CHUNK_DATA(DS_FIELD_R(u32, self, OBJ_F04)), 0, 0x80);
    }
    func_020c6240(CHUNK_DATA(DS_FIELD_R(u32, self, OBJ_F04)), 0, 0x3f000000);
    func_020c6240(CHUNK_DATA(DS_FIELD_R(u32, self, OBJ_F04)), 0, 0x8000);
    func_020abbec(DS_ADDR(data_0210a07c), self);

    ds_stack_restore(mark);
}
