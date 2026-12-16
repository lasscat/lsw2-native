/* Converted from lsw2-cpp (func_02090d7c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02090d7c(ds_ptr self) {
    u16 value;
    ds_ptr obj;
    ds_ptr other;
    ds_ptr node;
    u16 result;
    s32 i;

    func_020ac680(DS_ADDR(data_027e0874));
    DS_FIELD_W(s8, DS_ADDR(data_027e0874), 0x40, 0);
    G3X_SetFog(0,
               0,
               (s32)DS_FIELD_R(u16, DS_ADDR(data_027e0874), 0x44),
               (s32)DS_FIELD_R(u16, DS_ADDR(data_027e0874), 0x46));
    func_02083a5c(self + 0x1C4u + 0x400u);
    value = (u16)game_world_get_level_id(self);
    obj = DS_FIELD_R(ds_ptr, self, 0x68);
    if (obj != 0) {
        func_0208f890(obj);
        func_0205e84c((s32)obj);
    }
    DS_FIELD_W(ds_ptr, self, 0x68, 0);
    func_02095f6c(self + 0x21Cu + 0x400u);
    other = DS_FIELD_R(ds_ptr, self, 0x3C);
    if (other != 0) {
        func_02074ffc((s32)other);
        func_0205e84c((s32)other);
    }
    DS_FIELD_W(ds_ptr, self, 0x3C, 0);
    func_0208d458((s32)(self + 0x94u));
    func_02094610(self + 0xA4u);
    func_0201ce94(self + 0x74u);
    func_020acba8(DS_FIELD_R(ds_ptr, self, 0x40));
    node = DS_FIELD_R(ds_ptr, self, 0x40);
    if (node != 0) {
        DS_VCALL(node, 0x04u, void (*)(ds_ptr), node);
    }
    DS_FIELD_W(ds_ptr, self, 0x40, 0);
    func_0200fa74(DS_ADDR(data_021019f4) + (u32)DS_GLOBAL(s32, data_027e02a4) * 0x38u);
    for (i = 0; i < 4; i++) {
        DS_FIELD_W(u32, self, 0x4Cu + (u32)i * 4u, 0u);
    }
    func_020184a0((s32)DS_ADDR(data_02101ae4), DS_FIELD_R(s32, self, 0x44));
    DS_FIELD_W(u32, self, 0x44, 0u);
    func_020966e8(self);
    func_0206113c(DS_ADDR(data_027e03a0), 3);
    result = func_02094010((s32)value);
    if (result != 0xFFFFu) {
        func_020612d4(DS_ADDR(data_027e03a0), (s32)result, DS_FIELD_R(s32, self, 0x6C));
    }
    func_0205df94(self + 0x1A0u);
    func_0205df94(DS_ADDR(data_027e0410));
    func_0209100c(self, 0);
    DS_FIELD_W(u32, self, 0x5C, 0u);
    func_020184b0(DS_ADDR(data_02101ae4));
    func_020bbe10(0);
    func_02062890(DS_ADDR(data_021042d4));
}
