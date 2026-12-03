/* Converted from lsw2-cpp (func_02005514) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 order[7];
} SlotOrder;

typedef struct {
    u8 pad0[0xC];
    s32 dataOffset;
    u8 pad10[2];
} ResInfo;

typedef struct {
    u8 pad0[0xE];
    u16 infoOffset;
} ResHeader;

typedef struct {
    ds_ptr unk0;
    ds_ptr unk4;
    ds_ptr res;
} SlotModel;

typedef struct {
    ds_ptr model;
    u8 pad4[0x24];
} Slot;

typedef struct {
    u8 pad0[0xDC];
    ds_ptr res;
    u8 padE0[0x1D0 - 0xE0];
    Slot slots[8];
} Owner;

static inline void set_res_mode(ds_ptr res_va, s32 mode) {
    ResHeader *res = DS_PTR(ResHeader, res_va);
    ResInfo *info = DS_PTR(ResInfo, res_va + res->infoOffset);
    func_020c61e0((s32)(res_va + (u32)info->dataOffset), mode, 0x400);
}

static inline void set_all_modes(ds_ptr owner_va, const u8 *order, s32 mode) {
    Owner *owner = DS_PTR(Owner, owner_va);
    u32 i;

    set_res_mode(owner->res, mode);
    for (i = 0; i < 7; i++) {
        ds_ptr model_va = owner->slots[order[i]].model;
        if (model_va != 0u) {
            SlotModel *model = DS_PTR(SlotModel, model_va);
            set_res_mode(model->res, mode);
        }
    }
}

void func_02005514(ds_ptr owner, s32 hide) {
    SlotOrder order = DS_GLOBAL(SlotOrder, data_020e5ca4);

    if (hide != 0) {
        set_all_modes(owner, order.order, 0);
    } else {
        set_all_modes(owner, order.order, 1);
    }
}
