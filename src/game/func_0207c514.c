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
    ds_ptr mark;
    ds_ptr pair_va;
    ds_ptr out_va;
    ds_ptr ip;
    u16 bg0cnt;

    /* ARM reserves sp-0x28 for the stack args and the out/pair buffers;
     * those buffers are DS addresses passed to func_02054c80, so allocate
     * them in the DS scratch arena and restore before the return. */
    mark    = ds_stack_mark();
    pair_va = ds_stack_alloc(sizeof(ShortPair));
    out_va  = ds_stack_alloc(sizeof(Vec));
    DS_FIELD_W(u16, pair_va, 0, 0); /* strh r1,[sp,#28] : pair.a = 0 */
    DS_FIELD_W(u16, pair_va, 2, 0); /* strh r1,[sp,#30] : pair.b = 0 */

    func_020ac278(DS_ADDR(data_027e0874), 3, 0);
    func_0200171c(1);
    func_02053ee8(DS_ADDR(data_02101b78), 0, 1);
    func_02053f44(DS_ADDR(data_02101b78), 0x1100);
    func_0209320c(DS_ADDR(data_0210930c));
    G3X_SetClearColor(0, 0, 0x7fff, 0x3f, 0);
    func_020a9a24(game_camera_get(), 0, 0);
    func_020a9a24(game_camera_get(), 0, 1);

    /* BG0CNT RMW: ldrh r3,[ip] @ 0x04000008; bic r3,#3; strh r3,[ip].
     * Exact address 0x04000008 and 16-bit width/order preserved. */
    bg0cnt = DS_MMIO_R16(REG_BG0CNT_ADDR);
    DS_MMIO_W16(REG_BG0CNT_ADDR, (u16)(bg0cnt & ~(u16)BG0CNT_PRIORITY_MASK));

    /* ldrh r3,[data_020eff08,#2]; stack zero-extend; passed as s32 arg r3. */
    func_020534f4(arg0 + OFF_OBJ_B, 0, 3, DS_FIELD_R(u16, DS_ADDR(data_020eff08), 2));
    func_0205365c(arg0 + OFF_OBJ_B, 0);

    /* ARM: r0=&out, r1=arg0+0x38, r2=0x10e0, r3=0x100;
     * stack args 1,0x10,0,0x10,&pair, and the 4-byte q value (= 0). */
    func_02054c80(out_va, arg0 + OFF_OBJ_B, 0x10e0, 0x100, 1, 0x10, 0, 0x10, pair_va, 0);

    /* ldrh r2,[data_020eff08,#6]; stack zero-extend; passed as s32 arg r3. */
    func_020534f4(arg0 + OFF_OBJ_A, 0, 1, DS_FIELD_R(u16, DS_ADDR(data_020eff08), 6));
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

    /* ldr ip,[obj+0x20] is a ds_ptr; ldr r3,[ip,#8]; orr #1; str r3,[ip,#8]. */
    ip = DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, arg0, 0xa4), 0x20);
    DS_FIELD_W(u32, ip, 8, DS_FIELD_R(u32, ip, 8) | 1);
    DS_FIELD_W(u32, arg0, 0xa0, 1);

    /* mla r0,r2,r0,r3 : index = (u32)field * 0x18 + base, then +8. */
    DS_FIELD_W(u32, arg0, 0xa0,
               func_02068e34(DS_FIELD_R(u32, arg0, 0xa0), 0x10, 0x10, 0xf, arg0 + OFF_OBJ_A,
                             DS_ADDR(data_020ef57c) +
                                 (u32)DS_FIELD_R(s32, DS_ADDR(data_02104d50), 0xc) * 0x18u + 8u,
                             2));
    func_020b90e4(0x12, 0xff);

    ds_stack_restore(mark);
}
