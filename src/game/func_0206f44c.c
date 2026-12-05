/* Converted from lsw2-cpp (func_0206f44c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* One halfword struct passed by value (see func_020534f4). */
typedef struct {
    u16 v;} HalfWord;

/* Owner information block filled in by OS_GetOwnerInfo. */
typedef struct {
    u8 head[4];
    char name[0x14];
    u16 language;
    u8 mid[0x34];
    u16 tail;} OwnerInfo;

/* OS_GetOwnerInfo fills a local block whose DS address is later handed to
 * func_0209bd08, so the block lives in the DS scratch stack. */
void func_0206f44c(ds_ptr self) {
    ds_ptr mark;
    ds_ptr owner_va;
    u16 lang;

    func_02053ee8(DS_ADDR(data_02101b98), 0, 0);
    func_02053f44(DS_ADDR(data_02101b98), 0x1000);
    func_0206d6cc(self + 0x30u);
    func_0206d7fc(self + 0x30u, 1);
    func_020534f4(self + 0x28u, 1, 0, DS_FIELD_R(u16, DS_ADDR(data_020ededc), 0));
    func_0205365c(self + 0x28u, 0);
    func_02065600(self + 0x5cu, 4);
    func_02065658(self + 0x5cu, self + 0x28u);
    func_0206574c(self + 0x5cu, 3, -1);
    func_0206653c(1, 0, 1, 3, 6, 7, 0);
    func_02055a18(0x8f9, 4, 3, 3, 6, 15);
    func_0206574c(self + 0x5cu, 0, -2);
    func_0206f748(self);
    func_02072f30((ds_ptr)DS_FIELD_R(s32, DS_ADDR(data_027e02a4), 0), 0xee, 4, 0);

    DS_FIELD_W(s32, self, 0x8c, 0);
    DS_FIELD_W(u8, self, 0x90, (u8)DS_FIELD_R(s32, self, 0x10));
    DS_FIELD_W(s32, self, 0x94, 1);

    mark = ds_stack_mark();
    owner_va = ds_stack_alloc(0x50);
    OS_GetOwnerInfo(owner_va);
    lang = DS_FIELD_R(u16, owner_va, 0x18);
    func_0209bd08(DS_FIELD_R(s32, DS_ADDR(data_02106d90), 0xad0), 0,
                  (s32)(owner_va + 4u), (s32)(lang & 0xffu));
    ds_stack_restore(mark);
}
