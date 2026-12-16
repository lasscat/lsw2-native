/* Converted from lsw2-cpp (func_020b07e8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    SLOT_BITMAP     = 0x66, /* u16 slot bitmap in the block returned by vtable slot 0x00 */
    BLOCK_MORE      = 0x6c, /* byte set by func_020b062c when a list did not fit */
    BUFFER_BYTES    = 0x60, /* most func_020b062c copies in one pass */
    SIZE_DEFAULT    = 0xff, /* func_020b04f0 size value meaning "use default" */
    DEFAULT_PAYLOAD = 0x1c, /* payload size func_020b04f0 uses for SIZE_DEFAULT */
    SLOT_STRIDE     = 0x344,
    LIST_BASE       = 0x70,
    COUNT_BASE      = 0x3b0,
    LIMIT_BASE      = 0x174c,
    INCOMING_BASE   = 0xa3c
};

/* One record list: 0x340 bytes of records and the count byte. */
typedef struct Slot {
    u8 data[0x340];
    u8 count;
    u8 pad[3];
} Slot;

/* Obj layout: mask at 0x6a, a[3] at 0x70, b[4] at 0xa3c, limit[3] at 0x174c. */
typedef struct Obj {
    u8 pad0[0x6a];
    u16 mask;
    u8 pad6c[4];
    Slot a[3];
    Slot b[4];
    u8 limit[3];
} Obj;

/* Words at DS_GLOBAL(HolderB07E8, data_021092f4): obj at +0, last result at +8. */
typedef struct HolderB07E8 {
    ds_ptr obj;
    s32 unk4;
    s32 result;
} HolderB07E8;

typedef struct TargetB07E8 {
    u8 pad00[0x64];
    s32 unk64;
    u8 pad68[0x1c];
    s32 unk84;
} TargetB07E8;

/* Exact vtable entry signatures used by the frozen blx sites. */
typedef ds_ptr (*GetBlockFn)(ds_ptr self, s32 index);
typedef s32    (*QueryFn)(ds_ptr self);
typedef ds_ptr (*BufferFn)(ds_ptr self);

void func_020b07e8(ds_ptr self_va) {
    ds_ptr mark = ds_stack_mark();
    u8 i;

    /* 1. Empty the four incoming b[] lists. */
    for (i = 0; i < 4; i++) {
        func_020b02c8(self_va + INCOMING_BASE + (u32) i * SLOT_STRIDE);
    }

    if (DS_GLOBAL(HolderB07E8, data_021092f4).obj == 0) {
        ds_stack_restore(mark);
        return;
    }

    /* 2. Count the low slot-bitmap bits, queue a record, cache the bitmap.
     *    The slot-0x00 call is `ldr r2,[obj] / ldr r2,[r2] / blx r2`, so it
     *    reads the vptr at +0 and calls the first vtable word via DS_ICALL. */
    if (func_0207300c() != 0) {
        u8 bits = 0;
        u8 old = (u8) func_02073034();
        for (i = 0; i < 4; i++) {
            ds_ptr obj = DS_GLOBAL(HolderB07E8, data_021092f4).obj;
            ds_ptr vt = DS_FIELD_R(ds_ptr, obj, 0);
            ds_ptr block = DS_ICALL(DS_FIELD_R(ds_ptr, vt, 0), GetBlockFn, obj, (s32) i);
            if ((DS_FIELD_R(u16, block, SLOT_BITMAP) & (1u << i)) != 0) {
                bits++;
            }
        }
        if (bits < func_02073044()) {
            func_02073054(bits);
        }
        if (old != (u8) func_02073034()) {
            ds_ptr obj = DS_GLOBAL(HolderB07E8, data_021092f4).obj;
            if (DS_VCALL(obj, 0x1cu, QueryFn, obj) == 0) {
                ds_ptr payload_va = ds_stack_alloc(DEFAULT_PAYLOAD);
                DS_FIELD_W(u8, payload_va, 1, func_02073044());
                DS_FIELD_W(u8, payload_va, 0, func_02073034());
                func_020b04f0(DS_ADDR(data_0210794c), 0x13, payload_va, SIZE_DEFAULT);
            }
        }
        {
            ds_ptr obj = DS_GLOBAL(HolderB07E8, data_021092f4).obj;
            ds_ptr vt = DS_FIELD_R(ds_ptr, obj, 0);
            ds_ptr block = DS_ICALL(DS_FIELD_R(ds_ptr, vt, 0), GetBlockFn, obj, 0);
            DS_FIELD_W(u16, self_va, 0x6a, DS_FIELD_R(u16, block, SLOT_BITMAP));
        }
    }

    /* 3. Copy out one a[] list, collect incoming records, repeat if needed.
     *    Slot 0x04 is `ldr r1,[obj] / ldr r1,[r1,#4] / blx r1`. */
    {
        u8 again;
        do {
            s8 k;
            again = 0;
            for (k = 2; k >= 0; k--) {
                u8 count = DS_FIELD_R(u8, self_va, COUNT_BASE + (u32) k * SLOT_STRIDE);
                u8 limit = DS_FIELD_R(u8, self_va, LIMIT_BASE + (u32) k);
                if ((count != 0 && count < limit) || k == 0) {
                    func_020b062c(self_va,
                                  self_va + LIST_BASE + (u32) k * SLOT_STRIDE,
                                  self_va + LIMIT_BASE + (u32) k);
                    break;
                }
            }
            {
                ds_ptr obj = DS_GLOBAL(HolderB07E8, data_021092f4).obj;
                DS_VCALL(obj, 0x04u, BufferFn, obj);
            }
            func_020ad30c();
            DS_GLOBAL(HolderB07E8, data_021092f4).result = func_020b0bdc();
            {
                ds_ptr obj = DS_GLOBAL(HolderB07E8, data_021092f4).obj;
                ds_ptr vt = DS_FIELD_R(ds_ptr, obj, 0);
                DS_ICALL(DS_FIELD_R(ds_ptr, vt, 0), GetBlockFn, obj, 0);
            }
            func_020ad30c();
            func_020b070c(self_va);
            if (DS_GLOBAL(HolderB07E8, data_021092f4).obj != 0) {
                ds_ptr obj = DS_GLOBAL(HolderB07E8, data_021092f4).obj;
                ds_ptr buffer = DS_VCALL(obj, 0x04u, BufferFn, obj);
                func_0205e624(buffer, 0, BUFFER_BYTES);
                obj = DS_GLOBAL(HolderB07E8, data_021092f4).obj;
                buffer = DS_VCALL(obj, 0x04u, BufferFn, obj);
                DS_FIELD_W(u8, buffer, BLOCK_MORE, 0);
            }
            for (i = 0; ; i++) {
                s32 count;
                ds_ptr obj = DS_GLOBAL(HolderB07E8, data_021092f4).obj;
                ds_ptr vt = DS_FIELD_R(ds_ptr, obj, 0);
                count = func_020ad1c8(
                    DS_ICALL(DS_FIELD_R(ds_ptr, vt, 0), GetBlockFn, obj, (s32) i));
                if ((s32) i > count) {
                    break;
                }
                {
                    ds_ptr block_obj = DS_GLOBAL(HolderB07E8, data_021092f4).obj;
                    ds_ptr block_vt = DS_FIELD_R(ds_ptr, block_obj, 0);
                    ds_ptr block = DS_ICALL(DS_FIELD_R(ds_ptr, block_vt, 0),
                                            GetBlockFn, block_obj, (s32) i);
                    if (DS_FIELD_R(u8, block, BLOCK_MORE) != 0) {
                        again = 1;
                    }
                }
            }
        } while (DS_GLOBAL(HolderB07E8, data_021092f4).obj != 0 && again != 0);
    }

    /* 4. Age the a[] lists. */
    DS_FIELD_W(u8, self_va, LIMIT_BASE + 2, 0);
    func_020b02c8(self_va + LIST_BASE + 2u * SLOT_STRIDE);
    {
        s8 k;
        for (k = 1; k >= 0; k--) {
            u8 count = DS_FIELD_R(u8, self_va, COUNT_BASE + (u32) k * SLOT_STRIDE);
            u8 limit = DS_FIELD_R(u8, self_va, LIMIT_BASE + (u32) k);
            if (count < limit) {
                DS_FIELD_W(u8, self_va, LIMIT_BASE + (u32) k + 1, limit);
                func_0205e6e0((s32) (self_va + LIST_BASE + (u32) (k + 1) * SLOT_STRIDE),
                              (s32) (self_va + LIST_BASE + (u32) k * SLOT_STRIDE),
                              (s32) sizeof(Slot));
            } else {
                DS_FIELD_W(u8, self_va, LIMIT_BASE + (u32) k, 0);
                func_020b02c8(self_va + LIST_BASE + (u32) k * SLOT_STRIDE);
            }
        }
    }
    DS_FIELD_W(u8, self_va, LIMIT_BASE, 0);
    func_020b02c8(self_va + LIST_BASE);

    /* 5. Release the object and reinitialise the target when a result exists. */
    if (DS_GLOBAL(HolderB07E8, data_021092f4).result == 0) {
        ds_stack_restore(mark);
        return;
    }
    DS_GLOBAL(s32, data_027e02a8) &= ~(1 << DS_GLOBAL(s32, data_027e02a4));
    func_02072cd0();
    game_state_request_transition((s32) DS_ADDR(data_02102900), 0xf, 0, 0, 0, 0);
    game_state_request_transition((s32) DS_ADDR(data_02102900), 0x26, 1, 0, 3, 0);
    DS_GLOBAL(TargetB07E8, data_02102900).unk84 = 1;
    DS_GLOBAL(TargetB07E8, data_02102900).unk64 = 1;
    ds_stack_restore(mark);
}
