/* Converted from lsw2-cpp (func_0207168c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 v;} HalfWord;
typedef struct {
    s16 a;
    s16 b;} ShortPair;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;} Quad;
typedef struct {
    s32 x;
    s32 y;} Vec;
typedef struct {
    s32 v;} UnkVal;

enum {
    SPRITE_A_OFF   = 0x28,
    SPRITE_B_OFF   = 0x30,
    SUBOBJ_OFF     = 0x38,
    UI_PART_OFF    = 0x64,
    TEXT_OFF       = 0x94,
    TEXT_PTR_OFF   = 0x98,
    BUF_SIZE       = 0x1000,
    SPRITE_ID      = 0xed2,
    TEXT_SIZE_VAL  = 0x55000,
    TEXT_POS_VAL   = 0x1e000,
    OWNER_NAME_OFF = 0x4,   /* name inside the OS_GetOwnerInfo record */
    OWNER_LEN_OFF  = 0x18,  /* u16 name length inside that record */
    OWNERS_PTR_OFF = 0xad0, /* pointer in DS_ADDR(data_02106d90) to the slot records */
};

/* Initialises a screen object: sets up the sprite at +0x30 and the
 * sub-object at +0x38, a second sprite at +0x28 that feeds the UI part at
 * +0x64, two text fields at +0x94 and +0x98 (20.12 fixed point values), then
 * stores the console owner's name into slot 0 of the slot records
 * (func_0209bd08, as in func_02072250). Roles of the fields at +0xa0,
 * +0xb6 and +0xb8 are not established. */
void func_0207168c(ds_ptr self) {
    ds_ptr mark;
    ds_ptr out_va;
    ds_ptr pair_va;
    ds_ptr owner_va;

    /* Locals whose addresses the ARM passes as 32-bit DS addresses live in
     * the DS scratch stack: out (sp+0x30), pair (sp+0x2c), owner (sp+0x38). */
    mark     = ds_stack_mark();
    out_va   = ds_stack_alloc((u32)sizeof(Vec));
    pair_va  = ds_stack_alloc((u32)sizeof(ShortPair));
    owner_va = ds_stack_alloc(0x50u);

    func_02053ee8(DS_ADDR(data_02101b98), 0, 0);
    func_02053f44(DS_ADDR(data_02101b98), BUF_SIZE);
    func_0206d6cc(self + SUBOBJ_OFF);
    func_0206d7fc(self + 0x38, 1);
    /* ldrh at data_020edf84 + 2: u16 array, element 1. */
    func_020534f4(self + SPRITE_B_OFF, 1, 1, DS_PTR(u16, DS_ADDR(data_020edf84))[1]);

    /* pair.a = pair.b = 0 (strh at pair_va +0 / +2). */
    DS_FIELD_W(s16, pair_va, 0, 0);
    DS_FIELD_W(s16, pair_va, 2, 0);
    /* q is passed by value as one s32; all four bytes are zero. */
    func_02054c80(out_va, self + SPRITE_B_OFF, SPRITE_ID, 0x100u, 1u, 0x20u, 0u, 0x10u, pair_va, 0);
    func_020536a8(self + SPRITE_B_OFF, 0);

    func_020534f4(self + SPRITE_A_OFF, 1, 0, DS_PTR(u16, DS_ADDR(data_020edf84))[0]);
    func_0205365c(self + SPRITE_A_OFF, 0);
    func_02065600(self + UI_PART_OFF, 4);
    func_02065658(self + UI_PART_OFF, self + SPRITE_A_OFF);
    func_0206574c(self + UI_PART_OFF, 3, -1);
    func_0206653c(1, 0, 1, 3, 6, 7, 0);
    func_02055a18(0x8f9, 4, 3, 3, 6, 15);
    func_0206574c(self + UI_PART_OFF, 0, -2);
    func_020719e0(self);

    /* The data_020edf88 literal relocations carry the ADDRESSES +6 and +0:
     * these arguments are ds_ptr (u16 array element addresses), not values. */
    func_0201ad50(self + TEXT_OFF, 0, DS_ADDR(data_020edf88) + 6u, 0xee000, 0x4000, 0, (ds_ptr)1);
    func_0201ad50(self + TEXT_PTR_OFF, 1, DS_ADDR(data_020edf88) + 0u, TEXT_POS_VAL, TEXT_SIZE_VAL, 0, (ds_ptr)1);

    DS_FIELD_W(s32, self, 0xa0, 0);
    DS_FIELD_W(u8, self, 0xb6, DS_FIELD_R(s32, self, 0x10));
    DS_FIELD_W(s32, self, 0xb8, 1);

    OS_GetOwnerInfo(owner_va);
    /* ldrh at owner+0x18 -> (u16 & 0xff) as s32; name starts at owner+4. */
    func_0209bd08(DS_FIELD_R(s32, DS_ADDR(data_02106d90), OWNERS_PTR_OFF), 0,
                  (s32)(owner_va + (u32)OWNER_NAME_OFF),
                  (s32)(DS_FIELD_R(u16, owner_va, OWNER_LEN_OFF) & 0xffu));

    ds_stack_restore(mark);
}
