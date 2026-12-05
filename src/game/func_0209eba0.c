/* Converted from lsw2-cpp (func_0209eba0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0209eba0 (104 bytes).
 *
 * Virtual slot 0x08 of the class whose vtable is data_020ffb64 (see
 * func_0209eadc / func_0209ea20). It reads a halfword from the graphics
 * state at +0x0c (func_02053adc), adds the angle 0xb6 (one degree in
 * 16 bit angle units), passes the sum by value to func_02053850 and then
 * runs the two follow-up routines on the object.
 *
 * The out halfword has its DS address passed to func_02053adc, so it is
 * allocated in the DS scratch stack; the angle/spare halfwords remain
 * ordinary locals as in the baseline.
 */
typedef struct {
    u16 v;} Half;

void func_0209eba0(ds_ptr self) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr out_va = ds_stack_alloc(sizeof(u16));
    u16 *pout = DS_PTR(u16, out_va);
    Half res;
    u16 out;
    u16 spare;
    volatile u16 angle;
    ds_ptr gfx = DS_FIELD_R(ds_ptr, self, 0xC);
    u16 *pspare;

    pspare = &spare;
    spare  = 0xB6;
    angle  = 0xB6;
    func_02053adc(out_va, (s32)gfx);
    if (pout) {
        out = *pout;
        res.v = (u16)(out + angle);
    } else {
        res.v = *pspare;
    }
    func_02053850(DS_FIELD_R(ds_ptr, self, 0xC), res.v);
    func_0209ec08(self);
    func_0209ecc0(self);
    ds_stack_restore(mark);
}
