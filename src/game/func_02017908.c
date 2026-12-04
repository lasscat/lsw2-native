/* Converted from lsw2-cpp (func_02017908) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02017908 (168 bytes).
 * Names and types are inferred from the binary.
 */
/* Initialize the shared object layout: initialize embedded state at +0x10,
 * +0x2C, and +0x40; clear the following word fields; copy the caller's
 * configuration into +0x8C; and install four shared callback pointers.
 * Callers such as func_0200fe94 and func_020199d0 continue initialization
 * after this base setup. The meanings of the cleared fields and sentinels
 * are not established here.
 */
ds_ptr func_02017908(ds_ptr self, s32 arg1, s32 arg2, s32 initialConfig) {
    func_02001778(self, arg1, arg2);
    DS_FIELD_W(ds_ptr, self, 0, DS_ADDR(data_020fd020));
    func_020081f0(self + 0x10);
    func_0205c990(self + 0x2C);
    func_0204fa08(self + 0x40);
    DS_FIELD_W(s32, self, 0x5C, 0);
    DS_FIELD_W(s32, self, 0x60, 0);
    DS_FIELD_W(s32, self, 0x64, 0);
    DS_FIELD_W(s32, self, 0x68, 0);
    DS_FIELD_W(s32, self, 0x6C, 0);
    DS_FIELD_W(s32, self, 0x70, 0);
    DS_FIELD_W(s32, self, 0x74, 0);
    DS_FIELD_W(s32, self, 0x78, 0);
    DS_FIELD_W(s32, self, 0x7C, 0);
    DS_FIELD_W(s32, self, 0x80, 0);
    DS_FIELD_W(s32, self, 0x84, 0x1D);
    DS_FIELD_W(u8, self, 0x88, 0xFF);
    DS_FIELD_W(s8, self, 0x89, 0);
    func_020acd10(self + 0x8C, initialConfig);
    DS_FIELD_W(s8, self, 0x42, 0);
    DS_FIELD_W(ds_ptr, self, 0x10, DS_ADDR(func_020179b0));
    DS_FIELD_W(ds_ptr, self, 0x14, DS_ADDR(func_020179b0));
    DS_FIELD_W(ds_ptr, self, 0x18, DS_ADDR(func_020179b0));
    DS_FIELD_W(ds_ptr, self, 0x1C, DS_ADDR(func_020179b0));
    return self;
}
