/* Converted from lsw2-cpp (func_020b02e0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Plain-name constructor lowered to pure C11. All object state lives in the DS
 * arena and is addressed as 32-bit offsets from `self`; no host pointers. */
ds_ptr func_020b02e0(ds_ptr self) {
    /* r1 = .L_020b03d8 (data_02100984); str r1,[r4,#0]; bl func_0208d1f8(self+4) */
    DS_FIELD_W(ds_ptr, self, 0x0u, DS_ADDR(data_02100984));
    func_0208d1f8(self + 0x4u);

    /* r1 = .L_020b03dc (data_02100968); str r1,[r4,#0] */
    DS_FIELD_W(ds_ptr, self, 0x0u, DS_ADDR(data_02100968));

    /* strb r0(=0),[r4,#0x68]; strh r0,[r4,#0x6a] */
    DS_FIELD_W(u8,  self, 0x68u, 0);
    DS_FIELD_W(u16, self, 0x6au, 0);

    /* .L_020b0318: r5 = self+0x70 .. < self+0xa3c, step 0x344 */
    ds_ptr p = self + 0x70u;
    ds_ptr p_end = self + 0xa3cu;
    do {
        func_020b02a8(p);
        p = p + 0x344u;
    } while (p < p_end);

    /* .L_020b0334: r6 = self+0xa3c .. < self+0x174c, step 0x344 */
    ds_ptr q = self + 0xa3cu;
    ds_ptr q_end = self + 0x174cu;
    do {
        func_020b02a8(q);
        q = q + 0x344u;
    } while (q < q_end);

    /* .L_020b0364 / .L_020b0374: four rows, ten byte clears per row.
     * Baseline uses nested for loops; keep that control-flow shape. */
    for (u32 i = 0u; i < 4u; ++i) {
        func_020b02c8(self + 0xa3cu + (u32)i * 0x344u); /* add r0,r6,r9 */
        for (u32 j = 0u; j < 10u; ++j) {
            DS_FIELD_W(u8, self, 0x40u + (u32)i * 0xau + j, 0); /* strb r8,[r1,#0x40] */
        }
    }

    /* .L_020b03ac: mla r0,r8,r7(0x344),r6(self+0x70); r8=0 carried in.
     * Baseline uses a for loop here as well. */
    for (u32 i = 0u; i < 3u; ++i) {
        func_020b02c8(self + 0x70u + (u32)i * 0x344u);
        DS_FIELD_W(u8, self, 0x174cu + i, 0); /* strb r5,[self+k+0x1000,#0x74c] */
    }

    return self;                                 /* mov r0,r4 */
}
