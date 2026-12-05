/* Converted from lsw2-cpp (func_0201214c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0201214c (368 bytes).
 * Names and types are inferred from the binary.
 *
 * Every pointer here is a 32-bit DS address (ds_ptr).  The linked-list walk
 * uses byte offsets: `addne r1,r1,#4`, `add r3,ip,#4`, `ldr ip,[ip,#4]`; the
 * baseline used host `void **` so `+= 1` / `+ 4` scaled by sizeof(void*)=8 on
 * LP64.  Translating each DS slot at the point of access with DS_FIELD_R/W
 * keeps the exact 4-byte ARM stepping and avoids host pointer arithmetic.
 */

void func_0201214c(ds_ptr arg0, ds_ptr arg1) {
    u32 temp_r2;
    ds_ptr var_r1;
    ds_ptr var_r3;
    ds_ptr var_r3_2;
    ds_ptr temp_r2_2;
    ds_ptr temp_r2_3;
    ds_ptr var_ip;
    ds_ptr var_ip_2;

    var_r1  = arg1;
    temp_r2 = DS_FIELD_R(u32, arg0, 0x194);
    switch (temp_r2) {
        case 0x8600:
        case 0x600:
        case 0x400:
        case 0x200:
            /* ARM 0x032: r2=arg0+0x200; ldrh [r2,#0x10]; orr #1; strh [r2,#0x10]. */
            DS_FIELD_W(u16, arg0, 0x210, (u16) (DS_FIELD_R(u16, arg0, 0x210) | 1));
            /* ARM 0x03c: mov ip,#5; strb ip,[r0,#0x214]; mov r3,#1; strb [r0,#0x1ad]. */
            DS_FIELD_W(s8, arg0, 0x214, 5);
            DS_FIELD_W(s8, arg0, 0x1AD, 1);
            var_r3 = DS_FIELD_R(ds_ptr, arg0, 0x1D0);
            if (var_r1 != 0) {
                var_r1 += 4;   /* ARM 0x044: addne r1, r1, #0x4 */
            }
            if (var_r3 != 0) {
                var_ip    = DS_FIELD_R(ds_ptr, var_r3, 0); /* ARM 0x047: ldr ip,[r3,#0] */
                temp_r2_2 = arg0 + 0x1D0;                  /* ARM 0x049: add r2,r0,#0x1d0 */
                if (var_ip != temp_r2_2) {
                    do {
                        var_r3 = var_ip + 4;                    /* ARM 0x04c: add r3,ip,#4 */
                        var_ip = DS_FIELD_R(ds_ptr, var_ip, 4); /* ARM 0x04d: ldr ip,[ip,#4] */
                    } while (var_ip != temp_r2_2);             /* ARM 0x04f: cmp ip,r2; bne */
                }
                DS_FIELD_W(ds_ptr, var_r3, 0, DS_FIELD_R(ds_ptr, arg0, 0x1D4)); /* ARM 0x051/0x052 */
            }
            if (var_r1 != 0) {
                DS_FIELD_W(ds_ptr, arg0, 0x1D0, var_r1);                 /* ARM 0x060 */
                DS_FIELD_W(ds_ptr, arg0, 0x1D4, DS_FIELD_R(ds_ptr, var_r1, 0)); /* ARM 0x061/0x063 */
                DS_FIELD_W(ds_ptr, var_r1, 0, arg0 + 0x1D0);             /* ARM 0x064 */
                return;
            }
            DS_FIELD_W(ds_ptr, arg0, 0x1D0, 0); /* ARM 0x068: mov r1,#0; str r1,[r0,#0x1d0] */
            DS_FIELD_W(ds_ptr, arg0, 0x1D4, 0); /* ARM 0x069: str r1,[r0,#0x1d4] */
            return;
        case 0x800:
            /* ARM 0x058: same body with mov ip,#0x12 instead of #5. */
            DS_FIELD_W(u16, arg0, 0x210, (u16) (DS_FIELD_R(u16, arg0, 0x210) | 1));
            DS_FIELD_W(s8, arg0, 0x214, 0x12);
            DS_FIELD_W(s8, arg0, 0x1AD, 1);
            var_r3_2 = DS_FIELD_R(ds_ptr, arg0, 0x1D0);
            if (var_r1 != 0) {
                var_r1 += 4;
            }
            if (var_r3_2 != 0) {
                var_ip_2  = DS_FIELD_R(ds_ptr, var_r3_2, 0);
                temp_r2_3 = arg0 + 0x1D0;
                if (var_ip_2 != temp_r2_3) {
                    do {
                        var_r3_2 = var_ip_2 + 4;
                        var_ip_2 = DS_FIELD_R(ds_ptr, var_ip_2, 4);
                    } while (var_ip_2 != temp_r2_3);
                }
                DS_FIELD_W(ds_ptr, var_r3_2, 0, DS_FIELD_R(ds_ptr, arg0, 0x1D4));
            }
            if (var_r1 != 0) {
                DS_FIELD_W(ds_ptr, arg0, 0x1D0, var_r1);
                DS_FIELD_W(ds_ptr, arg0, 0x1D4, DS_FIELD_R(ds_ptr, var_r1, 0));
                DS_FIELD_W(ds_ptr, var_r1, 0, arg0 + 0x1D0);
                return;
            }
            DS_FIELD_W(ds_ptr, arg0, 0x1D0, 0);
            DS_FIELD_W(ds_ptr, arg0, 0x1D4, 0);
            return;
        case 0x20:
            /* ARM 0x1b4: bl func_0201511c with entry r0/r1 still live. */
            func_0201511c(arg0, (s32) arg1);
            return;
    }
}
