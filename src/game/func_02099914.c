/* Converted from lsw2-cpp (func_02099914) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Obj {
    u8 pad0[0x2A98];
    u8 a98[8];
    u8 aa0[0x2C];
    u8 acc[0x36];
    u8 b02;
    u8 pad_b03[3];
    u8 b06;
    s8 b07;
    u8 b08[4];
    u8 b0c[4];
    s8 b10[4];
    u8 b14[4];} Obj;

typedef struct {
    u8 name[0x18];} Name;

typedef struct {
    u8 pad[0x2A];
    u8 f2a;} Globals;

enum {
    A98_OFF        = 0x2a98,  /* ARM sl + 0x298 + 0x2800 */
    ACC_OFF        = 0x2acc,  /* ARM sl + 0x2cc + 0x2800 */
    B07_OFF        = 0x2b07,  /* ARM [r0 + 0x2b00, #7], signed byte */
    B10_OFF        = 0x2b10,  /* ARM [r7 + 0x2b00, #16], signed byte */
    B14_OFF        = 0x2b14,  /* ARM r0 + 0x2000 + 0xb14 */
    NAME_BASE_OFF  = 0x51,    /* ARM base + 0xcb + 0x100 */
    NAME_STRIDE    = 0x18,   /* ARM mul by 24 */
    TABLE_TEXT_OFF = 0x1cb,  /* ARM loaded word + 0xcb + 0x100 */
};

/* func_02099914 - run on the screen object set up by func_02098898. Works on
 * the part at +0x2ACC: two header func_02065be8 calls (the second uses the
 * data_020ffa00 entry picked by the s8 at +0x2B07), then one row per slot
 * i < func_02073034(), skipping slot DS_GLOBAL(Globals, data_021027f8).f2a. A row passes the
 * 0x18-byte name record at DS_GLOBAL(ds_ptr, data_02107860) + 0x51 + i * 0x18 to func_02066168
 * and, when the per-slot flag at +0x2B14 is set, also the data_020ffa00 entry
 * picked by the per-slot s8 at +0x2B10. Each func_02065be8 result is passed to
 * the next call; rows after the skipped slot use offset (i - 1) * 0x18. */
void func_02099914(ds_ptr self_va) {
    Obj *self = (self_va != 0u) ? DS_PTR(Obj, self_va) : NULL;
    ds_ptr a98_va;
    ds_ptr acc_va;
    s32 y;
    ds_ptr slot;
    u8 i;
    s32 x;
    ds_ptr name;

    /* a98/acc are arrays inside the DS object; translate them to DS addresses. */
    a98_va = (ds_ptr)((u32)self_va + A98_OFF);
    acc_va = (ds_ptr)((u32)self_va + ACC_OFF);

    func_0205365c(a98_va, 0);
    func_0206574c(acc_va, 9, -2);
    y = func_02065be8(acc_va, 0x28, 0x80, 8, game_text_decode_string(0x2a6), 1);
    func_0206574c(acc_va, 3, -2);
    if (self->b14[DS_GLOBAL(Globals, data_021027f8).f2a]) {
        func_0206574c(acc_va, 0xC, -2);
    }
    /* ldr r0,[r0, r1, lsl #2] with r1 = sign-extended b07: stride-4 table index. */
    x = func_02065be8(acc_va, y, 0x80, 0x30,
                      game_text_decode_string((s32)(DS_FIELD_R(u32, DS_ADDR(data_020ffa00),
                                                      (u32)(s32)self->b07 * 4u) + TABLE_TEXT_OFF)), 1);
    func_0206574c(acc_va, 0, -2);
    func_02065600(acc_va, 3);
    for (i = 0; i < func_02073034(); i++) {
        if (i != DS_GLOBAL(Globals, data_021027f8).f2a) {
            func_0206574c(acc_va, 0, -2);
            name = (ds_ptr)(DS_GLOBAL(ds_ptr, data_02107860) + NAME_BASE_OFF + (u32)i * NAME_STRIDE);
            func_02066178((s32)acc_va, game_text_decode_string(0x294));
            /* ARM r7 = sl + i (byte offset into the object). */
            slot = (ds_ptr)((u32)self_va + (u32)i);
            if (DS_FIELD_R(u8, slot, B14_OFF) != 0) {
                func_0206574c(acc_va, 0xC, -2);
                func_02066178((s32)acc_va,
                              game_text_decode_string((s32)(DS_FIELD_R(u32, DS_ADDR(data_020ffa00),
                                                              (u32)(s32)DS_FIELD_R(s8, slot, B10_OFF) * 4u)
                                                  + TABLE_TEXT_OFF)));
            }
            func_02066168((s32)acc_va, (s32)name);
            if (i < DS_GLOBAL(Globals, data_021027f8).f2a) {
                x = func_02065be8(acc_va, x, 0x18, (s32)((s32)i * NAME_STRIDE + 0x6b), game_text_decode_string(0x293), 0);
            } else {
                x = func_02065be8(acc_va, x, 0x18, (s32)(((s32)i - 1) * NAME_STRIDE + 0x6b), game_text_decode_string(0x293), 0);
            }
            func_0206574c(acc_va, 0, -2);
        }
    }
    func_02065600(acc_va, 4);
}
