/* Converted from lsw2-cpp (func_020179b4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020179b4 (168 bytes).
 * Names and types are inferred from the binary.
 */
/* Initialize an Obj: reset its embedded components and state, copy transform
 * data from the supplied 0x48-byte record into the component at +0x8C, then
 * install four identical handlers in the dispatch slots at +0x10 through +0x1C.
 * The two middle constructor arguments are unused here.
 */
ds_ptr func_020179b4(ds_ptr object, s32 arg1, s32 arg2, s32 transform) {
    func_02001778(object, arg1, arg2);
    DS_FIELD_W(ds_ptr, object, 0, DS_ADDR(data_020fd020));
    func_020081f0(object + 0x10);
    func_0205c990(object + 0x2C);
    func_0204fa08(object + 0x40);
    DS_FIELD_W(s32, object, 0x5C, 0);
    DS_FIELD_W(s32, object, 0x60, 0);
    DS_FIELD_W(s32, object, 0x64, 0);
    DS_FIELD_W(s32, object, 0x68, 0);
    DS_FIELD_W(s32, object, 0x6C, 0);
    DS_FIELD_W(s32, object, 0x70, 0);
    DS_FIELD_W(s32, object, 0x74, 0);
    DS_FIELD_W(s32, object, 0x78, 0);
    DS_FIELD_W(s32, object, 0x7C, 0);
    DS_FIELD_W(s32, object, 0x80, 0);
    DS_FIELD_W(s32, object, 0x84, 0x1D);
    DS_FIELD_W(u8, object, 0x88, 0xFF);
    DS_FIELD_W(s8, object, 0x89, 0);
    func_020acd10(object + 0x8C, transform);
    DS_FIELD_W(s8, object, 0x42, 0);
    DS_FIELD_W(ds_ptr, object, 0x10, DS_ADDR(func_020179b0));
    DS_FIELD_W(ds_ptr, object, 0x14, DS_ADDR(func_020179b0));
    DS_FIELD_W(ds_ptr, object, 0x18, DS_ADDR(func_020179b0));
    DS_FIELD_W(ds_ptr, object, 0x1C, DS_ADDR(func_020179b0));
    return object;
}
