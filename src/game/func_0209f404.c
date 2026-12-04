/* Converted from lsw2-cpp (func_0209f404) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0209f404 (144 bytes).
 * Names and types are inferred from the binary.
 */
typedef void *(*InitFn)(void *);
typedef s32 (*HandlerFn)(s32);

/* Constructor of the object at arg0: base constructor, virtual table pointer,
 * five 8 byte elements at +0x74 built by func_020e46bc, then the fields at
 * +0x9C .. +0xB8. Returns the object. */
ds_ptr func_0209f404(ds_ptr arg0) {
    func_020acae8(arg0);
    DS_FIELD_W(s32, arg0, 0x0, DS_ADDR(data_020ffbb8));
    func_020e46bc(arg0 + 0x74, 5, 8, DS_ADDR(func_0209f180), DS_ADDR(func_0209f19c));
    DS_FIELD_W(s32, arg0, 0x9C, 0);
    DS_FIELD_W(s32, arg0, 0xA0, 0);
    DS_FIELD_W(s32, arg0, 0xA4, 0x1000);
    DS_FIELD_W(s32, arg0, 0xA8, 0);
    DS_FIELD_W(u16, arg0, 0xAC, 0x276);
    DS_FIELD_W(u16, arg0, 0xAE, 0xF5);
    DS_FIELD_W(u8, arg0, 0xB0, 0);
    DS_FIELD_W(u8, arg0, 0xB1, 0);
    DS_FIELD_W(s32, arg0, 0xB4, 0);
    DS_FIELD_W(s32, arg0, 0xB8, 0);
    DS_FIELD_W(u16, arg0, 0xB2, 0);
    DS_FIELD_R(u16, arg0, 0xB2) |= 2;
    return arg0;
}
