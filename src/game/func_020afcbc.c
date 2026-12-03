/* Converted from lsw2-cpp (func_020afcbc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 color;
    u8 len;
    u16 name[10];} ParentName;

typedef struct {
    u8 language;
    u8 favoriteColour;
    u8 birthday[2];
    u16 nickName[10];
    u16 nickNameLength;
    u16 comment[26];
    u16 commentLength;} OSOwnerInfo;

typedef struct {
    u32 unk0;
    ds_ptr buf;
    s16 state;
    u16 flags;} ManagerState;

void func_020afcbc(ds_ptr arg0, ds_ptr arg1) {
    ParentName name;
    OSOwnerInfo info;

    OS_GetOwnerInfo(&info);
    name.color = (name.color & ~0xF) | (info.favoriteColour & 0x0F);
    name.len   = info.nickNameLength;
    MI_CpuCopy8(info.nickName, name.name, info.nickNameLength * 2);
    func_0205e624(DS_ADDR(data_0210da88), 0, 0xE);
    DS_GLOBAL(ManagerState, data_0210da80).buf = func_0205e838(0xB100);
    if (func_020dc470(DS_GLOBAL(ManagerState, data_0210da80).buf, &name, arg0, arg1, 2) != 0) {
        OS_Terminate();
    }
    MB_SetParentCommParam(0x100, 3);
    MB_CommSetParentStateCallback(func_020af9a0);
    func_020afcac(1);
}
