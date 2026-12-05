/* Converted from lsw2-cpp (func_02083e94) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 v;} HalfWord;
typedef struct {
    HalfWord a;
    HalfWord b;} HwPair;
typedef struct {
    s32 x;
    s32 y;} Vec;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;} Quad;
typedef struct {
    s16 a;
    s16 b;} ShortPair;
typedef struct {
    s32 v;} S32Box;

void func_02083e94(ds_ptr arg0) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr obj_va = ds_stack_alloc(sizeof(Vec));
    ds_ptr out_va = ds_stack_alloc(sizeof(Vec));
    ds_ptr pair_va = ds_stack_alloc(sizeof(ShortPair));
    ds_ptr pos_va = ds_stack_alloc(sizeof(Vec));
    ds_ptr f_va = ds_stack_alloc(sizeof(u32));
    Quad q;
    HalfWord hw;
    s32 v;

    func_020ac278(DS_ADDR(data_027e0874), 4, 0);
    func_02053ee8(DS_ADDR(data_02101b78), 0, 0);
    func_0206d6cc(arg0 + 0xc80);
    func_0206d7fc(arg0 + 0xc80, 1);

    func_020534e0(obj_va);
    func_020534f4(obj_va, 0, 1, DS_GLOBAL(HwPair, data_020f0230).a.v);
    func_0205365c(obj_va, 0);

    DS_PTR(ShortPair, pair_va)->a = 0;
    DS_PTR(ShortPair, pair_va)->b = 0;
    q.a    = 0;
    q.b    = 0;
    q.c    = 0;
    q.d    = 0;
    func_02054c80(out_va, obj_va, 0x1399, 0, 1, 0x20, 0x20, 0xe0, pair_va,
                  (s32) (*(const u32 *) &q));

    DS_PTR(Vec, pos_va)->x = 0;
    DS_PTR(Vec, pos_va)->y = -0x20000;
    func_020536ec((s32) obj_va, pos_va);

    func_02053ee8(DS_ADDR(data_02101b98), 3, 0);
    func_0206d6cc(arg0 + 0xac + 0xc00);
    func_0206d7fc(arg0 + 0xac + 0xc00, 1);
    func_020534f4(arg0 + 0x68 + 0xc00, 1, 3, DS_GLOBAL(HwPair, data_020f0230).b.v);
    func_0205365c(arg0 + 0x68 + 0xc00, 0);
    func_02065600(arg0 + 0xd8 + 0xc00, 3);
    func_02065658(arg0 + 0xd8 + 0xc00, arg0 + 0x68 + 0xc00);
    func_0206653c(1, 3, 6, 0, 1, 7, 0);
    func_0206574c(arg0 + 0xd8 + 0xc00, 0, 0);
    func_02053f9c(DS_ADDR(data_02101b98), 0);

    func_02007f24(f_va, 1.75);
    DS_FIELD_W(u32, arg0, 0xd14, DS_FIELD_R(u32, f_va, 0));
    v                             = func_0205e818(0xc00, 4, 4);
    DS_FIELD_W(u32, arg0, 0xd08, v);
    DS_FIELD_W(u32, arg0, 0xc5c, v);
    DS_FIELD_W(u32, arg0, 0xc60, 0x4001030);
    hw.v                          = 0;
    func_020602ec(arg0 + 0x30, hw.v, 0);
    func_020602b0(arg0 + 0x30, DS_FIELD_R(HalfWord, arg0, 0xd00 + 0xe).v, 1);
    func_02060290(arg0 + 0x30, DS_FIELD_R(S32Box, arg0, 0x118 + 0xc00).v);
    func_02060618(arg0 + 0x30);
    func_02053f44(DS_ADDR(data_02101b98), 0x2000);
    func_020540b4(DS_ADDR(data_02101b98), 0xb, 3);

    switch (DS_FIELD_R(u32, arg0, 0x8)) {
        case 0:
            DS_FIELD_W(u32, arg0, 0xd20, 5);
            DS_FIELD_W(u32, arg0, 0xd24, 0x2e2);
            break;
        case 1:
            DS_FIELD_W(u32, arg0, 0xd20, 5);
            DS_FIELD_W(u32, arg0, 0xd24, 0x2e8);
            break;
        case 2:
            DS_FIELD_W(u32, arg0, 0xd20, 5);
            DS_FIELD_W(u32, arg0, 0xd24, 0x2ee);
            break;
        case 3:
            DS_FIELD_W(u32, arg0, 0xd20, 5);
            DS_FIELD_W(u32, arg0, 0xd24, 0x2f4);
            break;
        case 4:
            DS_FIELD_W(u32, arg0, 0xd20, 5);
            DS_FIELD_W(u32, arg0, 0xd24, 0x2fa);
            break;
        case 5:
            DS_FIELD_W(u32, arg0, 0xd20, 5);
            DS_FIELD_W(u32, arg0, 0xd24, 0x300);
            break;
        case 6:
            DS_FIELD_W(u32, arg0, 0xd20, 5);
            DS_FIELD_W(u32, arg0, 0xd24, 0x306);
            break;
        case 7:
            DS_FIELD_W(u32, arg0, 0xd20, 5);
            DS_FIELD_W(u32, arg0, 0xd24, 0x30c);
            break;
        case 8:
            DS_FIELD_W(u32, arg0, 0xd20, 5);
            DS_FIELD_W(u32, arg0, 0xd24, 0x312);
            break;
        case 9:
            DS_FIELD_W(u32, arg0, 0xd20, 5);
            DS_FIELD_W(u32, arg0, 0xd24, 0x318);
            break;
        case 10:
            DS_FIELD_W(u32, arg0, 0xd20, 5);
            DS_FIELD_W(u32, arg0, 0xd24, 0x31e);
            break;
        case 11:
            DS_FIELD_W(u32, arg0, 0xd20, 5);
            DS_FIELD_W(u32, arg0, 0xd24, 0x324);
            break;
        case 12:
            DS_FIELD_W(u32, arg0, 0xd20, 5);
            DS_FIELD_W(u32, arg0, 0xd24, 0x32a);
            break;
        case 13:
            DS_FIELD_W(u32, arg0, 0xd20, 5);
            DS_FIELD_W(u32, arg0, 0xd24, 0x330);
            break;
        case 14:
            DS_FIELD_W(u32, arg0, 0xd20, 5);
            DS_FIELD_W(u32, arg0, 0xd24, 0x336);
            break;
        case 15:
            DS_FIELD_W(u32, arg0, 0xd20, 5);
            DS_FIELD_W(u32, arg0, 0xd24, 0x33c);
            break;
        case 19:
            DS_FIELD_W(u32, arg0, 0xd20, 5);
            DS_FIELD_W(u32, arg0, 0xd24, 0x342);
            break;
        case 26:
            DS_FIELD_W(u32, arg0, 0xd20, 0x1ec);
            DS_FIELD_W(u32, arg0, 0xd24, 0x348);
            DS_FIELD_W(u8, arg0, 0xeba, 1);
            break;
    }

    func_020b90e4(0, 0xff);
    func_02084a70(arg0);
    DS_FIELD_W(u8, arg0, 0xeb9, 1);
    ds_stack_restore(mark);
}
