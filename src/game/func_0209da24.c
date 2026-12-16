/* Converted from lsw2-cpp (func_0209da24) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Mode values of the manager byte at 0x40 and the resource ids started for them on the
 * sub-object at 0x30 (same switch as func_0209dd64), plus the 20.12 fixed point shift used
 * for the by-value word positions handed to func_0201ad50 (see func_02072f30). */
enum {
    MGR_MODE_4    = 4,
    MGR_MODE_5    = 5,
    RES_ID_MODE_4 = 0xbb2,
    RES_ID_MODE_5 = 0xebe,
    RES_FLAGS     = 0x100,
    FX32_SHIFT    = 12
};

/* Sets up the widget: resets the two objects at DS_GLOBAL(s32, data_02101b98) /
 * DS_GLOBAL(s32, data_02101b78) (scale 0x1000), reinitialises the screen block at
 * DS_GLOBAL(s32, data_027e0874), prepares the sub-objects at 0x28, 0x30, 0x38 and
 * 0x68, starts the mode's resource on 0x30 when the manager byte 0x40 is 4 or 5,
 * creates two objects per row for three rows (0x94[i] and 0xa0[i]; the first word
 * is 0x20000 or 0xc7000, the second 31 + 40*i, both 20.12 fixed point), then
 * caches the manager state (0x3c -> 0xb0, 0x34 -> 0xb4, 0x40 -> 0xb5), clears
 * 0xac and redraws the text block through func_0209e1ac.
 * All field addresses are the exact byte offsets from the frozen ARM window. */
void func_0209da24(ds_ptr self_va) {
    ds_ptr f28_va = self_va + 0x28;
    ds_ptr f30_va = self_va + 0x30;
    ds_ptr f38_va = self_va + 0x38;
    ds_ptr f68_va = self_va + 0x68;
    ds_ptr mark;
    ds_ptr out5_va;
    ds_ptr pair5_va;
    ds_ptr out4_va;
    ds_ptr pair4_va;
    ds_ptr pp;
    ds_ptr mgr;
    s32 desc5;
    s32 desc4;
    s32 secondFx;
    s32 firstA;
    s32 firstB;
    u8 i;

    mark     = ds_stack_mark();
    out5_va  = ds_stack_alloc(8);
    pair5_va = ds_stack_alloc(4);
    out4_va  = ds_stack_alloc(8);
    pair4_va = ds_stack_alloc(4);

    func_02053ee8(DS_ADDR(data_02101b98), 0, 0);
    func_02053f44(DS_ADDR(data_02101b98), 0x1000);
    func_02053ee8(DS_ADDR(data_02101b78), 0, 0);
    func_02053f44(DS_ADDR(data_02101b78), 0x1000);
    game_state_push_slot(0);
    func_020ac278(DS_ADDR(data_027e0874), 4, 0);
    game_state_pop_slot();
    func_020534f4(f28_va, 1, 0, DS_FIELD_R(u16, DS_ADDR(data_020f7794), 2));
    func_0205365c(f28_va, 0);
    func_02065600(f38_va, 4);
    func_02065658(f38_va, f28_va);
    func_0206574c(f38_va, 3, -1);
    func_0206653c(1, 0, 1, 3, 7, 7, 0);
    func_020534f4(f30_va, 0, 1, DS_FIELD_R(u16, DS_ADDR(data_020f7794), 0));
    func_0205365c(f30_va, 0);

    pp  = DS_ADDR(data_02107860);
    mgr = DS_FIELD_R(ds_ptr, pp, 0);
    switch (DS_FIELD_R(u8, mgr, 0x40)) {
        case MGR_MODE_5:
            DS_FIELD_W(s16, pair5_va, 0, 0);
            DS_FIELD_W(s16, pair5_va, 2, 0);
            desc5 = 0;
            func_02054c80(out5_va, f30_va, RES_ID_MODE_5, 0, 0, 0, 0,
                          RES_FLAGS, pair5_va, desc5);
            break;
        case MGR_MODE_4:
            DS_FIELD_W(s16, pair4_va, 0, 0);
            DS_FIELD_W(s16, pair4_va, 2, 0);
            desc4 = 0;
            func_02054c80(out4_va, f30_va, RES_ID_MODE_4, 0, 0, 0, 0,
                          RES_FLAGS, pair4_va, desc4);
            break;
        default:
            break;
    }
    func_02055a18(0x8f9, 4, 3, 3, 6, 0xf);
    func_0206d6cc(f68_va);
    func_0206d7fc(f68_va, 1);
    func_02072f30((ds_ptr)DS_GLOBAL(s32, data_027e02a4), 0xd9, 0x9f, 0);

    for (i = 0; i < 3; i++) {
        secondFx = ((s32)i * 0x28 + 0x1f) << FX32_SHIFT;
        firstA   = 0x20000;
        func_0201ad50(self_va + 0x94 + (u32)i * 4, 1, DS_ADDR(data_020f7798),
                      firstA, secondFx, 0, (ds_ptr)DS_GLOBAL(s32, data_027e02a4));
        firstB = 0xc7000;
        func_0201ad50(self_va + 0xA0 + (u32)i * 4, 1, DS_ADDR(data_020f7798) + 6,
                      firstB, secondFx, 0, (ds_ptr)DS_GLOBAL(s32, data_027e02a4));
    }

    DS_FIELD_W(s32, self_va, 0xB0, DS_FIELD_R(s32, mgr, 0x3C));
    DS_FIELD_W(u8, self_va, 0xB4, DS_FIELD_R(s32, mgr, 0x34));
    DS_FIELD_W(u8, self_va, 0xB5, DS_FIELD_R(u8, mgr, 0x40));
    DS_FIELD_W(u8, self_va, 0xAC, 0);
    func_0209e1ac(self_va);
    ds_stack_restore(mark);
}
