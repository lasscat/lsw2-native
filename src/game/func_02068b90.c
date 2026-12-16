/* Converted from lsw2-cpp (func_02068b90) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02068b90 (484 bytes).
 * Names and types are inferred from the binary.
 */

#define OBJ_IDX (DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2A))
/* ARM: ldr [base, index, lsl #2] - explicit 4-byte (factor 4) table stride.
 * The indices are held in u32 temporaries so the lsl #2 is a clean shift. */
#define OBJ_A  (DS_FIELD_R(u32, DS_ADDR(data_02109358), obj_idx << 2))
#define OBJ_B  (DS_FIELD_R(u32, DS_ADDR(data_02109358), arg_idx << 2))

/* HOLD REPAIR: the prior wave replaced the ARM-evidenced direct
 * `bl func_0200aef8` with a union-cast `call.live(...)`, removing the direct
 * call from the game call set.  ARM passes r0=OBJ_A+0xb0, r1=OBJ_B+0xb0,
 * r2=0x32000 and stack[0]=0x32000; the frozen prototype takes three live
 * parameters (ds_ptr, ds_ptr, s32), so the fourth register is the ignored
 * 16-bit stack argument.  The direct call is restored below. */

s32 func_02068b90(s32 arg0, s32 arg1) {
    s32 var_r4;
    s32 var_r6;
    s32 temp;
    ds_ptr var_b;
    u32 obj_idx;
    u32 arg_idx;

    if (DS_GLOBAL(s32, data_027e02a8) & 0x400) {
        goto ret0;
    }
    if (DS_GLOBAL(s32, data_02104d90) & 1) {
        goto ret0;
    }
    obj_idx = OBJ_IDX;
    arg_idx = (u32) arg1;
    if (DS_FIELD_R(u8, OBJ_A, 0x5D6) == 0) {
        goto body;
    }
ret0:
    return 0;
body:
    var_r4 = (((DS_FIELD_R(u32, OBJ_A, 8) & 0x2040803) == 1) & DS_FIELD_R(u8, OBJ_A, 0x40)) != 0;
    var_r6 = (((DS_FIELD_R(u32, OBJ_B, 8) & 0x2040803) == 1) & DS_FIELD_R(u8, OBJ_B, 0x40)) != 0;
    temp   = func_0200aef8(OBJ_A + 0xB0, OBJ_B + 0xB0, 0x32000);
    if (var_r4 && var_r6 && temp) {
        if (DS_FIELD_R(u8, OBJ_A, 0x6BA) == 0 && DS_FIELD_R(u8, OBJ_B, 0x6BA) == 0) {
            goto cont;
        }
    }
    game_audio_play_sfx(0xB7, 0);
    return 0;
cont:
    game_state_push_slot(0);
    var_b = OBJ_B;
    if (arg1 == OBJ_IDX) {
        goto err2;
    }
    if (func_0204a880(var_b + 0x5CE) == 0) {
        goto cont2;
    }
err2:
    game_audio_play_sfx(0xB7, 0);
    goto fin;
cont2:
    if (!(DS_GLOBAL(s32, data_027e02a8) & 0x40)) {
        game_party_swap_slots(DS_ADDR(data_0210930c), OBJ_IDX, arg1);
        game_audio_play_sfx(0xB4, 0);
        goto fin;
    } else {
        ds_ptr mark = ds_stack_mark();
        ds_ptr buf  = ds_stack_alloc(0x1C);
        DS_PTR(u8, buf)[0] = (u8)OBJ_IDX;
        DS_PTR(u8, buf)[1] = (u8)arg1;
        func_020b04f0(DS_ADDR(data_0210794c), 0x2A, buf, 0xFF);
        ds_stack_restore(mark);
        game_audio_play_sfx(0xB4, 0);
    }
fin:
    game_state_pop_slot();
    return 1;
}
