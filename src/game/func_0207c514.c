/* Converted from lsw2-cpp (func_0207c514) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 v;} HalfWord;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;} Quad;
typedef struct {
    s16 a;
    s16 b;} ShortPair;
typedef struct {
    s32 x;
    s32 y;} Vec;

enum {
    REG_BG0CNT_ADDR      = 0x4000008, /* BG0 control register; low 2 bits clear = priority 0 */
    BG0CNT_PRIORITY_MASK = 3,
    OFF_OBJ_A            = 0x30,  /* sub-object set up by func_020534f4 */
    OFF_OBJ_B            = 0x38,  /* sub-object set up by func_020534f4, then func_02054c80 */
    OFF_OBJ_C            = 0x40,   /* sub-object set up by func_02065600 */
    OFF_OBJ_D            = 0x70,   /* sub-object set up by func_02065600 */
    OFF_OBJ_E            = 0xa4,    /* sub-object set up by func_0205e938 */
};

/* Screen/scene setup: initialises display state, then builds the sub-objects of arg0 (a screen object). */
void func_0207c514(ds_ptr arg0) {
    Vec out;
    ShortPair pair;
    Quad q;
    u32 *ip;

    func_020ac278(DS_ADDR(data_027e0874), 3, 0);
    func_0200171c(1);
    func_02053ee8(DS_ADDR(data_02101b78), 0, 1);
    func_02053f44(DS_ADDR(data_02101b78), 0x1100);
    func_0209320c(DS_ADDR(data_0210930c));
    G3X_SetClearColor(0, 0, 0x7fff, 0x3f, 0);
    func_020a9a24(func_020aaeb4(), 0, 0);
    func_020a9a24(func_020aaeb4(), 0, 1);
    *(u16 *) REG_BG0CNT_ADDR &= ~BG0CNT_PRIORITY_MASK;
    func_020534f4(arg0 + OFF_OBJ_B, 0, 3, DS_ADDR(data_020eff08)[1]);
    func_0205365c(arg0 + OFF_OBJ_B, 0);

    pair.a = 0;
    pair.b = 0;
    q.a    = 0;
    q.b    = 0;
    q.c    = 0;
    q.d    = 0;
    func_02054c80(&out, arg0 + OFF_OBJ_B, 0x10e0, 0x100, 1, 0x10, 0, 0x10, &pair, q);

    func_020534f4(arg0 + OFF_OBJ_A, 0, 1, DS_ADDR(data_020eff08)[3]);
    func_0205365c(arg0 + OFF_OBJ_A, 0);
    func_02065600(arg0 + OFF_OBJ_C, 4);
    func_02065658(arg0 + OFF_OBJ_C, arg0 + OFF_OBJ_A);
    func_0206574c(arg0 + OFF_OBJ_C, 3, -1);
    func_02065600(arg0 + OFF_OBJ_D, 3);
    func_02065658(arg0 + OFF_OBJ_D, arg0 + OFF_OBJ_A);
    func_0206574c(arg0 + OFF_OBJ_D, 3, -1);
    func_0206653c(0, 0, 1, 3, 6, 4, 0);
    func_02055a18(0x8f9, 4, 3, 3, 6, 0xf);
    func_0205e938(arg0 + OFF_OBJ_E, DS_ADDR(data_020effa0), 0xb, 0);
    func_0205ea38(arg0 + OFF_OBJ_E, 0);
    func_0205ea84(arg0 + OFF_OBJ_E, 1);
    DS_FIELD_W(u32, arg0, 0x28, DS_FIELD_R(u32, arg0, 0x10));
    DS_FIELD_W(u32, arg0, 0x2c, func_02093fd0(DS_FIELD_R(u32, arg0, 0x28)));
    ip                           = DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, arg0, 0xa4), 0x20);
    ip[2] |= 1;
    DS_FIELD_W(u32, arg0, 0xa0, 1);
    DS_FIELD_W(u32, arg0, 0xa0, func_02068e34(DS_FIELD_R(u32, arg0, 0xa0), 0x10, 0x10, 0xf, arg0 + OFF_OBJ_A,
                                                 DS_ADDR(data_020ef57c) + DS_FIELD_R(s32, DS_ADDR(data_02104d50), 0xc) * 0x18 + 8, 2));
    func_020b90e4(0x12, 0xff);
}
