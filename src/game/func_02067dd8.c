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
    Vec out;
    ShortPair pair;
    Quad q;

    func_02053f44(DS_ADDR(data_02101b98), 0x1000);
    func_020534f4(arg0 + 0x84, 1, 3, data_020edda8.a);
    pair.a = 0;
    pair.b = 0;
    q.a = 0;
    q.b = 0;
    q.c = 0;
    q.d = 0;
    func_02054c80(&out, arg0 + 0x84, 0x8ee, 0x100, 1, 0x10, 0, 0x10, &pair, q);
    func_020534f4(arg0 + 0x7c, 1, 0, data_020edda8.b);
    func_0205365c(arg0 + 0x7c, 0);
    func_02065658(arg0 + 0x2c, arg0 + 0x7c);
    func_02065600(arg0 + 0x2c, 0);
    func_0206574c(arg0 + 0x2c, 3, 0);
    func_0206653c(1, 0, 1, 7, 7, 7, 0);
    *(s32 *) (arg0 + 0x8c) = 0;
    func_02068060(arg0 + 0x28);
}
