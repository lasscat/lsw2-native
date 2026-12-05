/* Converted from lsw2-cpp (func_02067dd8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02067dd8 (304 bytes).
 *
 * Initialises two sub-objects at self+0x84 and self+0x7c (halfword values taken
 * from DS_GLOBAL(HwPair, data_020edda8)), wires the object at self+0x2c to the one at self+0x7c,
 * sets a 2D placement on the first and finally clears the pointer at self+0x8c.
 */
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

void func_02067dd8(ds_ptr arg0) {
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr out_va = ds_stack_alloc(sizeof(Vec));
    ds_ptr pair_va = ds_stack_alloc(sizeof(ShortPair));
    ShortPair *pair = DS_PTR(ShortPair, pair_va);

    func_02053f44(DS_ADDR(data_02101b98), 0x1000);
    func_020534f4(arg0 + 0x84u, 1, 3, DS_FIELD_R(u16, DS_ADDR(data_020edda8), 0u));
    pair->a = 0;
    pair->b = 0;
    func_02054c80(out_va, arg0 + 0x84u, 0x8eeu, 0x100u, 1u, 0x10u, 0u, 0x10u, pair_va, 0);
    ds_stack_restore(sp_mark);
    func_020534f4(arg0 + 0x7cu, 1, 0, DS_FIELD_R(u16, DS_ADDR(data_020edda8), 2u));
    func_0205365c(arg0 + 0x7cu, 0);
    func_02065658(arg0 + 0x2cu, arg0 + 0x7cu);
    func_02065600(arg0 + 0x2cu, 0);
    func_0206574c(arg0 + 0x2cu, 3, 0);
    func_0206653c(1, 0, 1, 7, 7, 7, 0);
    DS_FIELD_W(s32, arg0, 0x8cu, 0);
    func_02068060(arg0 + 0x28u);
}
