/* Converted from lsw2-cpp (func_0206f848) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 language;
    u8 favoriteColour;
    u8 birthday[2];
    u16 nickName[10];
    u16 nickNameLength;
    u16 comment[26];
    u16 commentLength;} OSOwnerInfo;

typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 1;
    u8 b7 : 1;
    u8 pad[0x29];
    s16 x;
    s16 y;} Touch;

typedef struct {
    u8 pad0[6];
    u8 count;} Info;

typedef struct {
    u8 pad00[0x5c];
    u8 f5c[0x38];
    s32 f94;
    u8 pad98[4];
    s32 f9c;
    s32 fa0;} Obj;

typedef struct {
    u8 a;
    u8 b;
    u8 rest[0x1a];} Msg;

typedef struct VObj {
    void (**vt)(struct VObj *, s32);} VObj;

enum {
    KEY_A     = 0x1,         /* NDS pad masks passed to func_0205d0d0 */
    KEY_RIGHT = 0x10,
    KEY_LEFT  = 0x20,
    BOX_L_X0  = 0x46,     /* touch box that selects choice 1 */
    BOX_L_X1  = 0x78,
    BOX_R_X0  = 0x9a,     /* touch box that selects choice 0 */
    BOX_R_X1  = 0xcc,
    BOX_Y0    = 0x90,
    BOX_Y1    = 0xae,
};

/*
 * Per-frame update of a two-choice prompt. self->f9c holds the current
 * choice (1 = left, 0 = right). If the count byte in DS_GLOBAL(Info, data_02104d2c) changed
 * since the last frame (and is > 1), a message 0x13 carrying it is sent.
 * Touch (DS_GLOBAL(Touch, data_021044a4) bit 4, x/y at 0x2a/0x2c) inside a box moves the
 * choice; touching the box of the choice already held confirms it
 * (func_0206fb40 for 1, func_0206fbb4 for 0). LEFT/RIGHT keys move the
 * choice and A confirms it. When the choice changed, the two labels
 * (text 0x69 at x 0x56, text 0x8a at x 0xaa, y 0x98) are redrawn into
 * self->f5c with the selected one in style 3, the other in style 0.
 */
void func_0206f848(ds_ptr self_va) {
    Obj *self = (self_va != 0u) ? DS_PTR(Obj, self_va) : NULL;
    ds_ptr mark;
    ds_ptr info_va;    /* ARM sp+0x24, OS_GetOwnerInfo out buffer */
    ds_ptr msg_va;     /* ARM sp+0x8,  func_020b04f0 Msg */
    ds_ptr ctx_va;     /* ARM r5 + 0x5c, self->f5c as a DS address */
    s32 prev;
    s32 pos;

    mark   = ds_stack_mark();
    info_va = ds_stack_alloc((u32)sizeof(OSOwnerInfo));
    msg_va  = ds_stack_alloc((u32)sizeof(Msg));
    ctx_va  = (ds_ptr)((u32)self_va + 0x5c);

    prev = self->f9c;
    OS_GetOwnerInfo(info_va);
    func_0206fbf4(self_va);
    if (DS_GLOBAL(Info, data_02104d2c).count > 1 && self->f94 != DS_GLOBAL(Info, data_02104d2c).count) {
        game_input_set_player_count(DS_ADDR(data_021027f8), (s8)DS_GLOBAL(Info, data_02104d2c).count);
        func_02073054(DS_GLOBAL(Info, data_02104d2c).count);
        DS_FIELD_W(u8, msg_va, 1, (u8)func_02073044());
        DS_FIELD_W(u8, msg_va, 0, DS_GLOBAL(Info, data_02104d2c).count);
        func_020b04f0(DS_ADDR(data_0210794c), 0x13, msg_va, 0xff);
    }
    {
        ds_ptr obj_va = DS_GLOBAL(ds_ptr, data_021092f4);
        DS_VCALL(obj_va, 0, void (*)(ds_ptr, s32), obj_va, 0);
    }
    if (DS_GLOBAL(Touch, data_021044a4).b4) {
        s16 x = DS_GLOBAL(Touch, data_021044a4).x;
        s16 y = DS_GLOBAL(Touch, data_021044a4).y;
        if (x >= BOX_L_X0 && x < BOX_L_X1 && y >= BOX_Y0 && y < BOX_Y1 && self->f9c == 1) {
            func_0206fb40(self_va);
        } else if (x >= BOX_L_X0 && x < BOX_L_X1 && y >= BOX_Y0 && y < BOX_Y1) {
            self->f9c = 1;
        } else if (x >= BOX_R_X0 && x < BOX_R_X1 && y >= BOX_Y0 && y < BOX_Y1 && self->f9c == 0) {
            func_0206fbb4(self_va);
        } else if (x >= BOX_R_X0 && x < BOX_R_X1 && y >= BOX_Y0 && y < BOX_Y1) {
            self->f9c = 0;
        }
    }
    if (game_input_is_just_pressed(DS_ADDR(data_021027f8), KEY_LEFT, 4)) {
        self->f9c = 1;
    } else if (game_input_is_just_pressed(DS_ADDR(data_021027f8), KEY_RIGHT, 4)) {
        self->f9c = 0;
    }
    if (game_input_is_just_pressed(DS_ADDR(data_021027f8), KEY_A, 4)) {
        if (self->f9c == 1) {
            func_0206fb40(self_va);
        } else if (self->f9c == 0) {
            func_0206fbb4(self_va);
        }
    }
    if (self->f9c != prev) {
        func_02065600(ctx_va, 4);
        if (self->f9c == 1) {
            func_0206574c(ctx_va, 3, -2);
        } else {
            func_0206574c(ctx_va, 0, -2);
        }
        pos = self->fa0;
        pos = func_02065be8(ctx_va, pos, 0x56, 0x98, game_text_decode_string(0x69), 1);
        if (self->f9c == 0) {
            func_0206574c(ctx_va, 3, -2);
        } else {
            func_0206574c(ctx_va, 0, -2);
        }
        func_02065be8(ctx_va, pos, 0xaa, 0x98, game_text_decode_string(0x8a), 1);
        func_02065600(ctx_va, 3);
        func_0206574c(ctx_va, 9, -2);
    }
    self->f94 = DS_GLOBAL(Info, data_02104d2c).count;
    ds_stack_restore(mark);
}
