/* Converted from lsw2-cpp (func_020abf98) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020abf98 (408 bytes).
 *
 * 3D display/geometry setup: initialises the display matrix registers at
 * 0x04000060 (MATRIX), the window input register at 0x04000050 and the
 * polygon registers at 0x04000540 / 0x04000580, then hands the scene buffer
 * to the geometry engine.
 */

typedef struct {
    u16 f0 : 5;
    u16 f1 : 5;
    u16 f2 : 5;
    u16 f3 : 1;} Regs16;

void func_020abf98(s32 arg0) {
    /* Declared in this order so that "a" lands at sp+4 and "b" at sp+6,
     * which is the layout the original code passes to func_020ac130. */
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr b_va = ds_stack_alloc(sizeof(Regs16));
    ds_ptr a_va = ds_stack_alloc(sizeof(Regs16));
    Regs16 *b = DS_PTR(Regs16, b_va);
    Regs16 *a = DS_PTR(Regs16, a_va);
    ds_ptr self = (ds_ptr)arg0;

    NNS_G3dInit();
    func_020c5dec(1);
    func_020ac9ec(self);

    DS_MMIO_W16(0x04000060u, (DS_MMIO_R16(0x04000060u) & (u16)~0x3002u) | 0x2u);
    DS_MMIO_W16(0x04000060u, (DS_MMIO_R16(0x04000060u) & (u16)~0x3000u) | 0x10u);
    DS_MMIO_W16(0x04000050u, 0u);
    DS_MMIO_W32(0x04000540u, 3u);
    DS_MMIO_W16(0x04000060u, DS_MMIO_R16(0x04000060u) & 0xcffbu);
    DS_MMIO_W16(0x04000060u, (DS_MMIO_R16(0x04000060u) & (u16)~0x3000u) | 0x8u);
    DS_MMIO_W32(0x04000580u, 0xbfff0000u);

    func_020c98ec();

    DS_MMIO_W32(0x04001000u, DS_MMIO_R32(0x04001000u) | 0x10000u);
    NNS_G3dGeSetBuffer(DS_ADDR(data_027e08cc));
    func_020ac680(self);
    func_020ac278(self, 4, 0);

    a->f0 = 12;
    b->f0 = 31;
    a->f1 = 12;
    b->f1 = 31;
    a->f2 = 12;
    b->f2 = 31;
    a->f3 = 0;
    b->f3 = 0;

    func_020ac130(self, b_va, a_va);
    func_020ac828(self, 1u, 1);
    G3X_SetClearColor(0, 0x1f, 0x7fff, 0x3f, 0);
    func_020aca80(arg0);
    DS_FIELD_W(u32, self, 0x48u, 0xdu);
    ds_stack_restore(sp_mark);
}
