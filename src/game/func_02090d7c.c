/* Converted from lsw2-cpp (func_02090d7c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class AnimatedNode to DS_VCALL */

void func_02090d7c(ds_ptr self) {
    func_020ac680(DS_ADDR(data_027e0874));
    *(s8 *) (DS_ADDR(data_027e0874) + 0x40) = 0;
    G3X_SetFog(0, 0, *(u16 *) (DS_ADDR(data_027e0874) + 0x44), *(u16 *) (DS_ADDR(data_027e0874) + 0x46));
    func_02083a5c(self + 0x1c4 + 0x400);
    u16 value = func_020917b4(self);
    void *obj = *(void **) (self + 0x68);
    if (obj != 0 && obj != 0) {
        func_0208f890(obj);
        func_0205e84c(obj);
    }
    *(u32 *) (self + 0x68) = 0;
    func_02095f6c(self + 0x21c + 0x400, 0);
    void *other = *(void **) (self + 0x3c);
    if (other != 0) {
        func_02074ffc(other);
        func_0205e84c(other);
    }
    *(u32 *) (self + 0x3c) = 0;
    func_0208d458(self + 0x94);
    func_02094610(self + 0xa4);
    func_0201ce94(self + 0x74);
    func_020acba8(*(void **) (self + 0x40));
    ds_ptr node = *(ds_ptr *) (self + 0x40);
    if (node != 0) {
        DS_VCALL(node, 0x04u, void (*)(ds_ptr), node);
    }
    *(u32 *) (self + 0x40) = 0;
    func_0200fa74(DS_ADDR(data_021019f4) + DS_GLOBAL(s32, data_027e02a4) * 0x38);
    for (s32 i = 0; i < 4; i++) {
        ((u32 *) (self + 0x4c))[i] = 0;
    }
    func_020184a0(DS_ADDR(data_02101ae4), *(u32 *) (self + 0x44));
    *(u32 *) (self + 0x44) = 0;
    func_020966e8(self);
    func_0206113c(DS_ADDR(data_027e03a0), 3);
    u16 result = func_02094010(value);
    if (result != 0xffff) {
        func_020612d4(DS_ADDR(data_027e03a0), result, *(void **) (self + 0x6c));
    }
    func_0205df94(self + 0x1a0);
    func_0205df94(DS_ADDR(data_027e0410));
    func_0209100c(self, 0);
    *(u32 *) (self + 0x5c) = 0;
    func_020184b0(DS_ADDR(data_02101ae4));
    func_020bbe10(0);
    func_02062890(DS_ADDR(data_021042d4));
}
