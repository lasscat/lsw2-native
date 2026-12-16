/* Converted from lsw2-cpp (func_0208ea58) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 unk_00[8];
    u32 flags;} Menu;

typedef struct {
    u8 unk_00[6];
    u8 enabled;} Slot;

typedef struct {
    u8 unk_00[0x30];
    ds_ptr menu;
    u8 unk_34[8];
    u8 unk_3c[0xa4];
    u8 flag_e0;
    u8 flag_e1;
    u8 flag_e2;
    u8 flag_e3;
    u8 unk_e4[8];
    u32 state;
    s32 unk_f0;} UnkFile;

typedef struct {
    u8 pad[0x6bb];
    u8 val;} Slot2;
typedef struct {
    u8 pad[0x4c];
    ds_ptr slots[2];} Ctx;

/*
 * Runs one step of the file object's state (0..5; other values do nothing).
 * When bit 0x40 of DS_GLOBAL(u32, data_027e02a8) is set, most states only post a message id
 * through func_020b04f0. States 2, 3 and the flag_e1 branch of 4 allocate an
 * object with func_0205e80c (size, 3, 4), construct it when the allocation
 * succeeded and hand the result to func_0205eb6c. States 4 and 5 clear bit 0
 * of menu->flags and call func_020601ac when flag_e3 is clear.
 */
void func_0208ea58(ds_ptr file_va) {
    UnkFile *file = (file_va != 0u) ? DS_PTR(UnkFile, file_va) : NULL;
    ds_ptr slot_va;
    ds_ptr obj;
    u8 i;
    s32 value;

    switch (file->state) {
        case 0:
            if (!(DS_GLOBAL(u32, data_027e02a8) & 0x40)) {
                func_02093c6c(DS_ADDR(data_0210930c), 0);
                game_state_request_transition(DS_ADDR(data_02102900), file->unk_f0, 1, 0, 0, 0);
                return;
            }
            func_020b04f0(DS_ADDR(data_0210794c), 0x2c, 0, 0xff);
            return;
        case 1:
            slot_va = DS_FIELD_R(ds_ptr, DS_ADDR(data_02106d90), 0xbb8);
            if (DS_FIELD_R(u8, slot_va, 6)) {
                if (DS_GLOBAL(u32, data_027e02a8) & 0x40) {
                    func_020b04f0(DS_ADDR(data_0210794c), 0x15, 0, 0xff);
                } else {
                    func_020b111c(slot_va, 1);
                    func_02093c6c(DS_ADDR(data_0210930c), 0);
                    game_state_request_transition(DS_ADDR(data_02102900), file->unk_f0, 1, 0, 0, 0);
                }
            } else {
                if (DS_GLOBAL(u32, data_027e02a8) & 0x40) {
                    func_020b04f0(DS_ADDR(data_0210794c), 0x2d, 0, 0xff);
                } else {
                    func_020b10a8(slot_va);
                    func_02093c6c(DS_ADDR(data_0210930c), 0);
                    DS_FIELD_W(u8, DS_ADDR(data_02106d90), 0xbb2, game_world_get_level_id(DS_ADDR(data_0210930c)));
                    if (game_save_try_store_active_slot(DS_ADDR(data_02104d90), 0)) {
                        game_state_request_transition(DS_ADDR(data_02102900), file->unk_f0, 1, 0, 0, 0);
                    } else {
                        value = game_world_get_level_id(DS_ADDR(data_0210930c));
                        func_02088b84(DS_ADDR(data_02104df4), value);
                        game_state_request_transition(DS_ADDR(data_02102900), 0xf, 0, 0, 0, 0);
                    }
                }
            }
            func_0205365c(file_va + 0x34, 0);
            game_audio_play_sfx(0xb4, 0);
            func_0208e874(file_va, 1);
            return;
        case 2:
            file->flag_e0 = 1;
            func_0205365c(file_va + 0x34, 0);
            DS_FIELD_W(u32, DS_FIELD_R(ds_ptr, file_va, 0x30), 8, DS_FIELD_R(u32, DS_FIELD_R(ds_ptr, file_va, 0x30), 8) & ~1u);
            obj = func_0205e80c(0x50, 3, 4);
            if (obj != 0) {
                obj = func_0206afa8(obj, (s32) file_va, (s32) (file_va + 0x3c), (s32) (file_va + 0x34));
            }
            func_0205eb6c(file_va, (s32) obj, 0);
            return;
        case 3:
            file->flag_e0 = 1;
            func_0205365c(file_va + 0x34, 0);
            DS_FIELD_W(u32, DS_FIELD_R(ds_ptr, file_va, 0x30), 8, DS_FIELD_R(u32, DS_FIELD_R(ds_ptr, file_va, 0x30), 8) & ~1u);
            obj = func_0205e80c(0x90, 3, 4);
            if (obj != 0) {
                obj = func_02084c04(obj, file_va, file_va + 0x3c, file_va + 0x34);
            }
            func_0205eb6c(file_va, (s32) obj, 0);
            return;
        case 4:
            if (file->flag_e1 == 0) {
                if (file->flag_e3 == 0) {
                    DS_FIELD_W(u32, DS_FIELD_R(ds_ptr, file_va, 0x30), 8, DS_FIELD_R(u32, DS_FIELD_R(ds_ptr, file_va, 0x30), 8) & ~1u);
                    game_dialog_open(DS_ADDR(data_02102900), 1, 0x45, 0x45 - 0x46, 2, 0);
                    return;
                }
                file->flag_e3 = 0;
                if (!(DS_GLOBAL(u32, data_027e02a8) & 0x40)) {
                    func_02093c6c(DS_ADDR(data_0210930c), 0);
                    func_0208896c(DS_ADDR(data_02104df4));
                    for (i = 0; i < 2; i++) {
                        ds_ptr sva = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c) + (u32) i * 4u, 0x4c);
                        if (sva != 0u &&
                            game_save_is_character_unlocked((s32) DS_ADDR(data_02104d90), (s32) DS_FIELD_R(u8, sva, 0x6bb)) != 0) {
                            u8 v = DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c) + (u32) i * 4u, 0x4c), 0x6bb);
                            if (v < 0x54) {
                                DS_FIELD_W(u16, DS_ADDR(data_02104d90) + (u32) i * 0x40u + 0x2200u, 0x48, v);
                                DS_FIELD_W(u8, DS_ADDR(data_02104d90) + (u32) i * 0x40u + 0x2000u, 0x262, 4);
                                DS_FIELD_W(u8, DS_ADDR(data_02104d90) + (u32) i * 0x40u + 0x2000u, 0x263, 1);
                            }
                        }
                    }
                    game_state_request_transition(DS_ADDR(data_02102900), 4, 0, 4, 0xe, 0);
                    game_state_request_transition(DS_ADDR(data_02102900), file->unk_f0, 1, 0, 0, 0);
                    func_0208642c(DS_ADDR(data_02104d90));
                    return;
                }
                func_020b04f0(DS_ADDR(data_0210794c), 0x3c, 0, 0xff);
                return;
            }
            if (DS_GLOBAL(u32, data_027e02a8) & 0x40) {
                if (game_save_try_store_active_slot(DS_ADDR(data_02104d90), 0) == 0) {
                    return;
                }
                func_020b04f0(DS_ADDR(data_0210794c), 0x2c, 0, 0xff);
                return;
            }
            file->flag_e0 = 1;
            DS_FIELD_W(u32, DS_FIELD_R(ds_ptr, file_va, 0x30), 8, DS_FIELD_R(u32, DS_FIELD_R(ds_ptr, file_va, 0x30), 8) & ~1u);
            func_0205365c(file_va + 0x34, 0);
            obj = func_0205e80c(0x2c, 3, 4);
            if (obj != 0) {
                obj = func_02069350(obj, (s32) file_va, file_va + 0x3c, (s32) (file_va + 0x34), 1);
            }
            func_0205eb6c(file_va, (s32) obj, 0);
            return;
        case 5:
            if (file->flag_e3 == 0) {
                DS_FIELD_W(u32, DS_FIELD_R(ds_ptr, file_va, 0x30), 8, DS_FIELD_R(u32, DS_FIELD_R(ds_ptr, file_va, 0x30), 8) & ~1u);
                game_dialog_open(DS_ADDR(data_02102900), 1, 0x45, 0x45 - 0x46, 2, 0);
                return;
            }
            if ((DS_GLOBAL(u32, data_027e02a8) & 0x40) && file->flag_e1) {
                func_020b04f0(DS_ADDR(data_0210794c), 0x42, 0, 0xff);
                return;
            }
            if (file->flag_e1 == 0) {
                return;
            }
            file->flag_e3 = 0;
            func_02093c6c(DS_ADDR(data_0210930c), 0);
            slot_va = DS_FIELD_R(ds_ptr, DS_ADDR(data_02106d90), 0xbb8);
            if (DS_FIELD_R(u8, slot_va, 6)) {
                func_020b111c(slot_va, 1);
            }
            game_state_request_transition(DS_ADDR(data_02102900), 0x11, 0, 0, 0, 0);
            game_state_request_transition(DS_ADDR(data_02102900), 0xf, 1, 0, 0, 0);
            return;
    }
}
