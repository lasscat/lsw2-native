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
    Vec obj;
    Vec out;
    ShortPair pair;
    Quad q;
    Vec pos;
    u32 f;
    HalfWord hw;
    s32 v;

    func_020ac278(DS_ADDR(data_027e0874), 4, 0);
    func_02053ee8(DS_ADDR(data_02101b78), 0, 0);
    func_0206d6cc((void *) (arg0 + 0xc80));
    func_0206d7fc((void *) (arg0 + 0xc80), 1);

    func_020534e0(&obj);
    func_020534f4(&obj, 0, 1, data_020f0230.a);
    func_0205365c(&obj, 0);

    pair.a = 0;
    pair.b = 0;
    q.a    = 0;
    q.b    = 0;
    q.c    = 0;
    q.d    = 0;
    func_02054c80(&out, &obj, 0x1399, 0, 1, 0x20, 0x20, 0xe0, &pair, q);

    pos.x = 0;
    pos.y = -0x20000;
    func_020536ec(&obj, &pos);

    func_02053ee8(DS_ADDR(data_02101b98), 3, 0);
    func_0206d6cc((void *) (arg0 + 0xac + 0xc00));
    func_0206d7fc((void *) (arg0 + 0xac + 0xc00), 1);
    func_020534f4((void *) (arg0 + 0x68 + 0xc00), 1, 3, data_020f0230.b);
    func_0205365c((void *) (arg0 + 0x68 + 0xc00), 0);
    func_02065600((void *) (arg0 + 0xd8 + 0xc00), 3);
    func_02065658((void *) (arg0 + 0xd8 + 0xc00), (void *) (arg0 + 0x68 + 0xc00));
    func_0206653c(1, 3, 6, 0, 1, 7, 0);
    func_0206574c((void *) (arg0 + 0xd8 + 0xc00), 0, 0);
    func_02053f9c(DS_ADDR(data_02101b98), 0);

    func_02007f24(&f, 0, 1.75f);
    DS_FIELD_W(u32, arg0, 0xd14, f);
    v                             = func_0205e818(0xc00, 4, 4);
    DS_FIELD_W(u32, arg0, 0xd08, v);
    DS_FIELD_W(u32, arg0, 0xc5c, v);
    DS_FIELD_W(u32, arg0, 0xc60, 0x4001030);
    hw.v                          = 0;
    func_020602ec((void *) (arg0 + 0x30), hw, 0);
    func_020602b0((void *) (arg0 + 0x30), *(HalfWord *) (arg0 + 0xd00 + 0xe), 1);
    func_02060290((void *) (arg0 + 0x30), *(S32Box *) (arg0 + 0x118 + 0xc00));
    func_02060618((void *) (arg0 + 0x30));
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
}
