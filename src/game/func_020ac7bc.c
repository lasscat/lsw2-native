/* Converted from lsw2-cpp (func_020ac7bc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020ac7bc (108 bytes).
 * Names and types are inferred from the binary.
 */
void func_020ac7bc(ds_ptr arg0) {
    MTX_Identity33_(DS_ADDR(data_027e0cd0));
    DS_FIELD_W(s32, DS_ADDR(NNS_G3dGlb), 0xFC, (s32) (DS_FIELD_R(s32, DS_ADDR(NNS_G3dGlb), 0xFC) & ~0xA4));
    func_020c42dc(DS_ADDR(data_020ff9b4));
    ds_ptr mark = ds_stack_mark();
    ds_ptr scale = ds_stack_alloc(3u * sizeof(s32));
    s32 *vec = DS_PTR(s32, scale);
    vec[0] = 0x1000;
    vec[1] = 0x1000;
    vec[2] = 0x1000;
    func_020c4304(scale);
    ds_stack_restore(mark);
    func_020c4234();
    NNS_G3dGeFlushBuffer();
    DS_FIELD_W(u16, arg0, 0x52, (u16) (DS_FIELD_R(u16, arg0, 0x52) & ~8));
}
