/* Converted from lsw2-cpp (func_0207009c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Decl-only C++ vtable classes lowered to DS_VCALL slots 0x0, 0x8 and 0xc.
 * The original vtables remain in the ROM data. */
void func_0207009c(ds_ptr obj) {
    ds_ptr mgr = DS_GLOBAL(ds_ptr, data_021092f4);   /* ldr r1,=.L; ldr r0,[r1,#0] */

    /* ldr r2,[r0,#0]; ldr r2,[r2,#0]; mov r1,#0; blx r2 -- result is the base of ldrh */
    ds_ptr target = DS_VCALL(mgr, 0x0u, ds_ptr (*)(ds_ptr, s32), mgr, 0);
    if ((DS_FIELD_R(u16, target, 0x66u) & 1u) != 0u) { /* ldrh [r0,#0x66]; tst #1; beq else */
        ds_ptr text;
        if (func_0207300c() != 0) {                    /* cmp r0,#0; popne */
            return;
        }
        game_input_set_player_count(DS_ADDR(data_021027f8), 2);      /* r0=.L_02070198, r1=2 */
        func_020730d0(2);
        func_02073054(2);

        func_0205365c(obj + 0x28u, 0);                 /* add r0,r4,#0x28; mov r1,#0 */
        func_0206574c(obj + 0x5cu, 6, -2);             /* r1=6, r2=6-8=-2 */
        /* ARM: the text lookup (0x7a) is called BEFORE the panel setup;
           keep it in its own statement so source order matches exactly. */
        text = game_text_decode_string(122);
        func_02065be8(obj + 0x5cu, 1, 127, 12, text, 1);
        func_0206574c(obj + 0x5cu, 0, -2);             /* r1=0, r2=0-2=-2 */
        return;
    }

    /* .L_02070150 */
    DS_FIELD_W(u32, obj, 0x90u, 1);                    /* mov r1,#1; str r1,[r4,#0x90] */
    {
        ds_ptr mgr2 = DS_GLOBAL(ds_ptr, data_0210b348); /* ldr r0,.L_0207019c; ldr r0,[r0,#0] */
        DS_VCALL(mgr2, 0x8u, void (*)(ds_ptr), mgr2);   /* ldr r1,[r1,#8]; blx r1 */
    }

    func_0207086c(obj);                                /* mov r0,r4; bl */

    DS_FIELD_W(u32, obj, 0x8cu, 14);                   /* mov r1,#0xe; str r1,[r4,#0x8c] */
    DS_VCALL(obj, 0xcu, void (*)(ds_ptr), obj);        /* ldr r1,[r0,#0]; ldr r1,[r1,#0xc]; blx r1 */
}
