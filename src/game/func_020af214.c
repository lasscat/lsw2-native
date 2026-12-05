/* Converted from lsw2-cpp (func_020af214) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/*
 * Constructor for the class whose vtable is the ten-slot table at
 * data_02100668.  The vtable pointer is installed at [self+0x0]; the
 * post-construction hook is virtual slot 0x14 (ldr r1,[r1,#0x14]/blx r1).
 */
ds_ptr func_020af214(ds_ptr self) {
    /* ldr r1, =data_02100668 ; str r1, [self,#0x0] */
    DS_FIELD_W(ds_ptr, self, 0x0u, DS_ADDR(data_02100668));

    /* add r0,r4,#0x4 ; bl func_020af3a8 */
    func_020af3a8(self + 0x4u);
    /* add r0,r4,#0x640 ; bl func_020ad1a4 */
    func_020ad1a4(self + 0x640u);

    /*
     * r2 = self+0x2b4+0x400 = self+0x6b4, r0 = self+0x2f4+0x400 = self+0x6f4,
     * r1 = 0.  loop: str r1,[r2,#0x4] ; add r2,r2,#0x8 ; cmp r2,r0 ; blo loop.
     */
    {
        ds_ptr p = self + 0x6b4u;
        ds_ptr end = self + 0x6f4u;
        do {
            DS_FIELD_W(u32, p, 0x4u, 0u);
            p += 0x8u;
        } while (p < end);
    }

    /* mov r0,r4 ; ldr r1,[r0,#0x0] ; ldr r1,[r1,#0x14] ; blx r1 */
    DS_VCALL(self, 0x14u, void (*)(ds_ptr), self);

    /* mov r0,r4 ; pop {r4,pc} */
    return self;
}
