/* Converted from lsw2-cpp (func_02054c80) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 v;} HalfWord;

typedef struct {
    s16 f00;
    s16 f02;} ShortPair;

typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;} Byte4;

/* Flag bits or-ed into the flags word forwarded to func_020549e4. */
enum {
    DRAW_FLAG_KIND_A      = 0x10,
    DRAW_FLAG_ALT         = 0x20,
    DRAW_FLAG_ENTRY_BIT30 = 0x40,
    DRAW_FLAG_KIND_B      = 0x80,
};

/* Table-entry word 1 bit tested above (bit 30), and global bit 9 in DS_GLOBAL(u32, data_027e02a8). */
enum {
    ENTRY_WORD_BIT30    = 0x40000000,
    GLOBAL_NO_OWNER_BIT = 0x200,
};

/* Derives extra flag bits from the object's table entry (32-byte entries in DS_ADDR(data_02101b78),
 * indexed by obj[0]; obj[1] is a level/state), then forwards everything to func_020549e4. */
void func_02054c80(ds_ptr out, ds_ptr obj_va, u32 arg2, u32 flags, u32 arg4, u32 arg5, u32 arg6, u32 arg7, ds_ptr src_pair_va, s32 bytes) {
    s32 *obj = (obj_va != 0u) ? DS_PTR(s32, obj_va) : NULL;
    ShortPair *src_pair = (src_pair_va != 0u) ? DS_PTR(ShortPair, src_pair_va) : NULL;
    ds_ptr mark = ds_stack_mark();
    ds_ptr pair_va = ds_stack_alloc((u32) sizeof(ShortPair));
    ShortPair *pp = DS_PTR(ShortPair, pair_va);
    HalfWord hw;
    u32 owner;

    if (func_02053964(obj_va) != 0) {
        flags |= DRAW_FLAG_KIND_B;
    } else if (func_020539c8(obj_va) != 0) {
        flags |= DRAW_FLAG_KIND_A;
    }
    if (func_02053a28(obj_va) != 0) {
        flags |= DRAW_FLAG_ALT;
        if ((flags & DRAW_FLAG_KIND_A) == 0) {
            if (DS_FIELD_R(u32, DS_ADDR(data_02101b78) + ((u32) obj[0] << 5), 4) & ENTRY_WORD_BIT30) {
                flags |= DRAW_FLAG_ENTRY_BIT30;
            }
        }
    }
    pp->f00 = src_pair->f00;
    pp->f02 = src_pair->f02;
    if (DS_GLOBAL(u32, data_027e02a8) & GLOBAL_NO_OWNER_BIT) {
        owner = 0;
    } else {
        owner = (u32) obj[0];
    }
    hw.v = func_02053a9c(obj_va);
    func_020549e4(out, owner, (s32) hw.v, arg2, flags, arg4, obj[1], arg5, arg6, arg7, pair_va, bytes);
    ds_stack_restore(mark);
}
