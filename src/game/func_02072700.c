/* Converted from lsw2-cpp (func_02072700) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/*
 * Frozen ARM authority (jobs/func_02072700/arm.txt), 0x02072700 size 0x118:
 *   r4 = self; ldrb [self+0x30] selects the branch; word [self+0x2c] is an arg.
 *   Literal pool (all four verified rtype-2 relocations, ds addresses):
 *     02072808 -> data_0210b348 (0x0210b348), 0207280c -> data_02102900 (0x02102900)
 *     02072810 -> data_021092f4 (0x021092f4), 02072814 -> data_021027f8 (0x021027f8)
 *   flag==0 path:
 *     obj = *data_0210b348 (word); vtable=[obj+0]; slot 0x10 (ldr ip,[ip,#0x10]/blx ip);
 *       call(obj, 5, word[self+0x2c], 1); on nonzero result: byte[self+0x30]=1, return;
 *     else func_02072cd0(); func_0205ecc4(data_02102900, 38, 1, 0, 1, 0); return.
 *   flag!=0 path:
 *     link = *data_021092f4 (word); vtable=[link+0]; slot 0 (ldr r2,[r2,#0]/blx r2);
 *       result = call(link, 0); halfword [result+0x66] & 1:
 *         set: if func_0207300c()!=0 return; else func_0205ce5c(data_021027f8, 2);
 *              func_020730d0(2); func_02073054(2); return.
 *         clear: obj = *data_0210b348; vtable=[obj+0]; slot 0x8 (ldr r1,[r1,#8]/blx r1);
 *              call(obj); func_02072cd0(); func_0205ecc4(data_02102900, 38, 1, 0, 1, 0).
 * No local buffer whose address is passed to a callee -> no scratch stack needed.
 */
void func_02072700(ds_ptr self) {
    ds_ptr obj;
    ds_ptr result;
    s32 rc;

    if (DS_FIELD_R(u8, self, 0x30u) == 0) {
        obj = DS_GLOBAL(ds_ptr, data_0210b348);
        rc = DS_VCALL(obj, 0x10u, s32 (*)(ds_ptr, s32, u32, s32),
                      obj, 5, DS_FIELD_R(u32, self, 0x2cu), 1);
        if (rc != 0) {
            DS_FIELD_W(u8, self, 0x30u, 1);
            return;
        }
        func_02072cd0();
        game_state_request_transition((s32)DS_ADDR(data_02102900), 38, 1, 0, 1, 0);
        return;
    }

    obj = DS_GLOBAL(ds_ptr, data_021092f4);
    result = DS_VCALL(obj, 0x0u, ds_ptr (*)(ds_ptr, s32), obj, 0);
    if ((DS_FIELD_R(u16, result, 0x66u) & 1u) != 0) {
        if (func_0207300c() != 0) {
            return;
        }
        game_input_set_player_count(DS_ADDR(data_021027f8), 2);
        func_020730d0(2);
        func_02073054(2);
        return;
    }

    obj = DS_GLOBAL(ds_ptr, data_0210b348);
    DS_VCALL(obj, 0x8u, void (*)(ds_ptr), obj);
    func_02072cd0();
    game_state_request_transition((s32)DS_ADDR(data_02102900), 38, 1, 0, 1, 0);
}
