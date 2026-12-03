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

void func_0206f44c(ds_ptr self) {
    OwnerInfo owner;

    func_02053ee8(DS_ADDR(data_02101b98), 0, 0);
    func_02053f44(DS_ADDR(data_02101b98), 0x1000);
    func_0206d6cc(self + 0x30);
    func_0206d7fc(self + 0x30, 1);
    func_020534f4(self + 0x28, 1, 0, data_020ededc);
    func_0205365c(self + 0x28, 0);
    func_02065600(self + 0x5c, 4);
    func_02065658(self + 0x5c, self + 0x28);
    func_0206574c(self + 0x5c, 3, -1);
    func_0206653c(1, 0, 1, 3, 6, 7, 0);
    func_02055a18(0x8f9, 4, 3, 3, 6, 15);
    func_0206574c(self + 0x5c, 0, -2);
    func_0206f748(self);
    func_02072f30(*DS_ADDR(data_027e02a4), 0xee, 4, 0);
    *(s32 *) (self + 0x8c) = 0;
    *(u8 *) (self + 0x90)  = *(s32 *) (self + 0x10);
    *(s32 *) (self + 0x94) = 1;
    OS_GetOwnerInfo(&owner);
    func_0209bd08(*(s32 *) (DS_ADDR(data_02106d90) + 0xad0), 0, owner.name, owner.language & 0xff);
}
