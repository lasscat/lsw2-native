/* Converted from lsw2-cpp (func_020bd5d4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* DS memory layouts (byte offsets) recovered from the frozen ARM. */
typedef struct VTableSlots {
    ds_ptr m0;                  /* 0x00 */
    ds_ptr m1;                  /* 0x04 */
    ds_ptr m2;                  /* 0x08 */
} VTableSlots;

typedef struct Obj {
    ds_ptr vtable;              /* 0x00 (str / ldr) */
    u8 pad[0x64];
    u32 f68;                    /* 0x68 */
    u32 f6c;                    /* 0x6C */
    u32 f70;                    /* 0x70 */
} Obj;

ds_ptr func_020bd5d4(ds_ptr arg0) {
    ds_ptr obj;

    /* ldrh r0, [r5,#0]; cmp r0,#3; addls pc,pc,r0,lsl#2 (jump table 0..3) */
    switch (DS_FIELD_R(u16, arg0, 0x0u)) {
    case 0:
        /* mov r0,#0x68; mov r1,#3; mov r2,#4; bl func_0205e80c */
        obj = func_0205e80c(0x68u, 3u, 4);
        /* movs r4,r0; beq .L_020bd6d4 */
        if (obj == 0) {
            break;
        }
        /* mov r1,#0; bl func_020bd534 */
        func_020bd534(obj, 0);
        /* ldr r0,.L_020bd6f0 (data_0210117c); str r0,[r4,#0] */
        DS_FIELD_W(ds_ptr, obj, 0x0u, DS_ADDR(data_0210117c));
        break;
    case 1:
        obj = func_0205e80c(0x74u, 3u, 4);
        if (obj == 0) {
            break;
        }
        func_020bd534(obj, 3);
        /* ldr r1,.L_020bd6f4 (data_02101154); str r1,[r4,#0] */
        DS_FIELD_W(ds_ptr, obj, 0x0u, DS_ADDR(data_02101154));
        DS_FIELD_W(u32, obj, 0x68u, 0u);
        DS_FIELD_W(u32, obj, 0x6Cu, 0u);
        DS_FIELD_W(u32, obj, 0x70u, 0u);
        break;
    case 2:
        obj = func_0205e80c(0x70u, 3u, 4);
        if (obj == 0) {
            break;
        }
        func_020bd534(obj, 0);
        /* ldr r1,.L_020bd6f8 (data_02101190); str r1,[r4,#0] */
        DS_FIELD_W(ds_ptr, obj, 0x0u, DS_ADDR(data_02101190));
        DS_FIELD_W(u32, obj, 0x68u, 0u);
        DS_FIELD_W(u32, obj, 0x6Cu, 0u);
        break;
    case 3:
        obj = func_0205e80c(0x78u, 3u, 4);
        if (obj == 0) {
            break;
        }
        func_020bd534(obj, 3);
        /* ldr r1,.L_020bd6fc (data_02101140); str r1,[r4,#0] */
        DS_FIELD_W(ds_ptr, obj, 0x0u, DS_ADDR(data_02101140));
        DS_FIELD_W(u32, obj, 0x68u, 0u);
        DS_FIELD_W(u32, obj, 0x6Cu, 0u);
        DS_FIELD_W(u32, obj, 0x70u, 0u);
        break;
    }
    /* .L_020bd6d4: mov r0,r4; ldr r2,[r0,#0]; mov r1,r5; ldr r2,[r2,#8]; blx r2 */
    DS_VCALL(obj, 0x08u, void (*)(ds_ptr, ds_ptr), obj, arg0);
    /* mov r0,r4 */
    return obj;
}
