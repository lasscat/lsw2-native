/* Converted from lsw2-cpp (func_020714bc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_020714bc(ds_ptr this_va, s32 a, s32 b, s32 c, s32 d) {
    ds_ptr p;

    DS_FIELD_W(ds_ptr, this_va, 0x0u, DS_ADDR(data_020fe6d0));
    DS_FIELD_W(s32, this_va, 0x4u, a);                 /* stmib r4,{r1,r2,r3} */
    DS_FIELD_W(s32, this_va, 0x8u, b);
    DS_FIELD_W(s32, this_va, 0xCu, c);
    DS_FIELD_W(s32, this_va, 0x10u, d);                /* [sp,#0x10] */
    DS_FIELD_W(s32, this_va, 0x14u, 0);
    DS_FIELD_W(s32, this_va, 0x18u, 0);
    DS_FIELD_W(s32, this_va, 0x1Cu, 0);
    DS_FIELD_W(s32, this_va, 0x20u, 0);
    DS_FIELD_W(s32, this_va, 0x24u, 0);
    DS_FIELD_W(ds_ptr, this_va, 0x0u, DS_ADDR(data_020feb10)); /* final f0 store */
    func_020534e0(this_va + 0x28u);                   /* s28 */
    func_020534e0(this_va + 0x30u);                   /* s30 */
    func_0206d4d0(this_va + 0x38u, 1, 4, 2, 3);       /* 5th arg (stack) = 3 */
    func_0206549c(this_va + 0x64u);                   /* &s64 */
    DS_FIELD_W(s32, this_va, 0x94u, 0);
    DS_FIELD_W(s32, this_va, 0x98u, 0);
    DS_FIELD_W(s32, this_va, 0x9Cu, (s32)0x80000000u);
    DS_FIELD_W(s32, this_va, 0xA4u, 0);
    DS_FIELD_W(s32, this_va, 0xB0u, 2);
    DS_FIELD_W(u16, this_va, 0xB4u, (u16)func_02062b10(0xffff));
    func_0205e624(this_va + 0xBCu, 0u, 0x3Cu);
    func_0205e624(this_va + 0xF8u, 0u, 0x80u);
    func_0205e624(this_va + 0x178u, 0u, 0x100u);
    p = game_text_decode_string(func_020666f8() + 0x15);
    func_02066b84(p, (u32)(func_020e0db0(p) + 1), this_va + 0xF8u);
    p = game_text_decode_string(func_020666f8() + 0x1c);
    func_02066b84(p, (u32)(func_020e0db0(p) + 1), this_va + 0x178u);
    DS_FIELD_W(ds_ptr, this_va, 0xBCu, DS_ADDR(data_020edfa4));
    DS_FIELD_W(ds_ptr, this_va, 0xC0u, this_va + 0xF8u);  /* address of ff8 */
    DS_FIELD_W(ds_ptr, this_va, 0xC4u, this_va + 0x178u); /* address of f178 */
    DS_FIELD_W(ds_ptr, this_va, 0xC8u, DS_ADDR(data_020edfb8));
    DS_FIELD_W(ds_ptr, this_va, 0xCCu, DS_ADDR(data_020edfd0));
    DS_FIELD_W(s32, this_va, 0xD0u, 0x400141);
    DS_FIELD_W(u8, this_va, 0xD4u, 4);
    if (d == 2) {
        func_020730d0(4);                             /* r0 still = 4 */
    }
    return this_va;
}
