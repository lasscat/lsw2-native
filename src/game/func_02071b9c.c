/* Converted from lsw2-cpp (func_02071b9c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Obj Obj;
typedef struct ObjVt {
    void (*f00)(Obj *);
    void (*f04)(Obj *);
    void (*f08)(Obj *);
    void (*f0c)(Obj *);
    void (*f10)(Obj *);
    void (*f14)(Obj *);
    void (*f18)(Obj *);
    void (*f1c)(Obj *);
    void (*f20)(Obj *);
    void (*f24)(Obj *);
    void (*f28)(Obj *);
    void (*f2c)(Obj *);
    void (*f30)(Obj *);
    void (*f34)(Obj *);
    void (*f38)(Obj *);
    void (*f3c)(Obj *);
    void (*f40)(Obj *);
    void (*f44)(Obj *);
    void (*f48)(Obj *);
    void (*f4c)(Obj *);
    s32 (*f50)(Obj *);} ObjVt;
typedef struct Obj {
    ds_ptr vt;} Obj;

typedef struct Mgr Mgr;
typedef struct MgrVt {
    u8 *(*get)(Mgr *, s32);} MgrVt;
typedef struct Mgr {
    ds_ptr vt;} Mgr;

typedef struct {
    u8 pad0[2];
    u16 mask;
    u8 pad4[2];
    u8 count;} State;

typedef struct {
    u8 count;
    u8 total;
    u8 pad[0x1a];} Msg;

void func_02071b9c(ds_ptr self) {
    s32 old  = DS_FIELD_R(s32, self, 0xb0);
    s32 flag = 0;
    s32 result;
    s32 count;
    s32 i;
    s32 mask;

    if (func_020724e0(self, 1) != 0) {
        if (DS_FIELD_R(s32, self, 0xb0) != 1) {
            DS_FIELD_W(s32, self, 0xb0, 1);
        } else {
            func_02072198(self);
            return;
        }
    } else if (func_020724e0(self, flag) != 0) {
        if (DS_FIELD_R(s32, self, 0xb0) == 0) {
            flag = 1;
        } else {
            DS_FIELD_W(s32, self, 0xb0, flag);
        }
    }

    if (game_input_is_just_pressed(DS_ADDR(data_021027f8), 0x20, 4) != 0) {
        DS_FIELD_W(s32, self, 0xb0, 1);
    } else if (game_input_is_just_pressed(DS_ADDR(data_021027f8), 0x10, 4) != 0) {
        DS_FIELD_W(s32, self, 0xb0, 0);
    }

    if (game_input_is_just_pressed(DS_ADDR(data_021027f8), 2, 4) != 0 ||
        (game_input_is_just_pressed(DS_ADDR(data_021027f8), 1, 4) != 0 && DS_FIELD_R(s32, self, 0xb0) == 1)) {
        func_02072198(self);
        return;
    }

    if (game_input_is_just_pressed(DS_ADDR(data_021027f8), 1, 4) != 0 && DS_FIELD_R(s32, self, 0xb0) == 0) {
        flag = 1;
    }

    if (DS_FIELD_R(s32, self, 0xb0) != old) {
        func_02065600(self + 0x64, 4);
        if (DS_FIELD_R(s32, self, 0xb0) == 1) {
            func_0206574c(self + 0x64, 3, -2);
        } else {
            func_0206574c(self + 0x64, 0, -2);
        }
        func_02065be8(self + 0x64, 0x61, 0x56, 0x98, game_text_decode_string(0x69), 1);
        if (DS_FIELD_R(s32, self, 0xb0) == 0) {
            func_0206574c(self + 0x64, 3, -2);
        } else {
            func_0206574c(self + 0x64, 0, -2);
        }
        func_02065be8(self + 0x64, 0x101, 0xaa, 0x98, game_text_decode_string(0x8a), 1);
        func_02065600(self + 0x64, 3);
        func_0206574c(self + 0x64, 9, -2);
    }

    func_02072444(self);
    if (DS_FIELD_R(s32, self, 0xa4) < 3) {
        func_02072250(self);
    }

    result = 0;
    switch (DS_FIELD_R(s32, self, 0xa4)) {
        case 0:
            break;
        case 1:
            if (func_020b01bc() == 2 && (func_020b01cc(2) != 0 || func_020b01cc(3) != 0 || func_020b01cc(4) != 0)) {
                func_02072404(self, 2);
            }
            break;
        case 2:
            if (func_020b01bc() == 2 && (func_020b01cc(2) != 0 || func_020b01cc(3) != 0 || func_020b01cc(4) != 0) &&
                flag != 0) {
                func_020affbc();
                func_02072404(self, 3);
                DS_FIELD_W(s32, self, 0x9c, DS_FIELD_R(s32, DS_ADDR(data_02108d90), 0x4c8));
            }
            break;
        case 3:
            if (func_020b01bc() == 3) {
                if (func_020b01cc(4) == 0 && func_020b01cc(3) == 0 && func_020b01cc(4) == 0) {
                    func_020b01a8();
                    while (func_020b01bc() != 0 && func_020b01bc() != 5 && func_020b01bc() != 1) {
                    }
                    DS_VCALL(DS_GLOBAL(ds_ptr, data_0210b348), 4, void (*)(ds_ptr),
                             DS_GLOBAL(ds_ptr, data_0210b348));
                    while (DS_VCALL(DS_GLOBAL(ds_ptr, data_0210b348), 0x50, s32 (*)(ds_ptr),
                                    DS_GLOBAL(ds_ptr, data_0210b348)) == 0) {
                        DS_VCALL(DS_GLOBAL(ds_ptr, data_0210b348), 8, void (*)(ds_ptr),
                                 DS_GLOBAL(ds_ptr, data_0210b348));
                    }
                    game_state_request_transition(DS_ADDR(data_02102900), 0x26, 1, 0, 7, 0);
                } else if (func_020b006c() != 0) {
                    result = 0x14;
                    func_020536a8(self + 0x30, 1);
                    mask  = func_020b01cc(4);
                    count = 0;
                    for (i = 0; i < func_02073044(); i++) {
                        if (mask & (1 << i)) {
                            count++;
                        }
                    }
                    DS_FIELD_W(s32, self, 0xac, count + 1);
                    func_020b00cc();
                    while (func_020b01bc() != 0 && func_020b01bc() != 5) {
                    }
                    DS_VCALL(DS_GLOBAL(ds_ptr, data_0210b348), 4, void (*)(ds_ptr),
                             DS_GLOBAL(ds_ptr, data_0210b348));
                    while (DS_VCALL(DS_GLOBAL(ds_ptr, data_0210b348), 0x50, s32 (*)(ds_ptr),
                                    DS_GLOBAL(ds_ptr, data_0210b348)) == 0) {
                        DS_VCALL(DS_GLOBAL(ds_ptr, data_0210b348), 8, void (*)(ds_ptr),
                                 DS_GLOBAL(ds_ptr, data_0210b348));
                    }
                    func_0207281c();
                    game_state_request_transition(DS_ADDR(data_02102900), 0x21, 1, 0, 0, 1);
                } else {
                    func_020536a8(self + 0x30, 1);
                    result = (((s64) DS_FIELD_R(s32, DS_ADDR(data_02108d90), 0x4c8) - DS_FIELD_R(s32, self, 0x9c)) * 20) / 50 + 1;
                    if (result >= 21) {
                        result = 20;
                    }
                }
            }
            break;
        case 4: {
            s32 n;
            s32 j;
            s32 bits;
            ds_ptr mark;
            ds_ptr msg_va;
            Msg *msg;
            bits               = DS_FIELD_R(u16, DS_VCALL(DS_GLOBAL(ds_ptr, data_021092f4), 0,
                                                   ds_ptr (*)(ds_ptr, s32),
                                                   DS_GLOBAL(ds_ptr, data_021092f4), result), 0x66);
            DS_GLOBAL(State, data_02104d2c).mask = bits;
            n                  = result;
            for (j = n; j < func_02073044(); j++) {
                if (bits & (1 << j)) {
                    n++;
                }
            }
            DS_GLOBAL(State, data_02104d2c).count = n;
            if (n == DS_FIELD_R(s32, self, 0xac)) {
                game_input_set_player_count(DS_ADDR(data_021027f8), DS_GLOBAL(State, data_02104d2c).count);
                func_02073054(DS_GLOBAL(State, data_02104d2c).count);
                mark   = ds_stack_mark();
                msg_va = ds_stack_alloc(sizeof(Msg));
                msg    = DS_PTR(Msg, msg_va);
                msg->total = func_02073044();
                msg->count = DS_GLOBAL(State, data_02104d2c).count;
                func_020b04f0(DS_ADDR(data_0210794c), 0x13, msg_va, 0xff);
                ds_stack_restore(mark);
                DS_FIELD_W(s32, self, 0xa0, 5);
            }
            break;
        }
    }

    game_sprite_set_frame(DS_FIELD_R(ds_ptr, self, 0x98), result);
}
