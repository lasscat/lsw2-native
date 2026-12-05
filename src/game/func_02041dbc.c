/* Converted from lsw2-cpp (func_02041dbc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* DS memory layouts (byte offsets) recovered from the frozen ARM. */
typedef struct Parent41dbc {
    ds_ptr vtable;              /* 0x000 */
    u8 pad4[0x8 - 0x4];
    u32 flags;                  /* 0x008 */
    u8 padc[0xB0 - 0xC];
    s32 px;                     /* 0x0B0 */
    s32 py;                     /* 0x0B4 */
    s32 pz;                     /* 0x0B8 */
    u8 padbc[0x690 - 0xBC];
    ds_ptr ctrl;                /* 0x690 */
} Parent41dbc;

typedef struct Node41dbc {
    s32 f0;                     /* 0x00 */
    ds_ptr owner;               /* 0x04 */
    ds_ptr parent;              /* 0x08 */
    s32 pos[3];                 /* 0x0C, 0x10, 0x14 */
    u32 pad18;                  /* 0x18 */
    ds_ptr arr[2];              /* 0x1C, 0x20 */
    s32 vel[3];                 /* 0x24, 0x28, 0x2C */
    u8 pad30[8];                /* 0x30 */
} Node41dbc;

typedef struct Ctrl41dbc {
    ds_ptr vptr;                /* 0x00 */
    ds_ptr parent;              /* 0x04 */
    u32 f8;                     /* 0x08 */
    u8 c;                       /* 0x0C */
    u8 d;                       /* 0x0D */
    ds_ptr node;                /* 0x10 */
} Ctrl41dbc;

ds_ptr func_02041dbc(ds_ptr self, ds_ptr parent) {
    ds_ptr n;
    ds_ptr p;
    s32 pz, px, py, off;

    /* r5 = self (no NULL guard in the frozen ARM). */
    /* ldr r2,.L_02041edc (data_020fdbc4); str r2,[r5,#0] */
    DS_FIELD_W(ds_ptr, self, 0x0u, DS_ADDR(data_020fdbc4));
    /* str r1,[r5,#4] */
    DS_FIELD_W(ds_ptr, self, 0x4u, parent);
    /* mov r0,#0; strb r0,[r5,#0xc]; strb r0,[r5,#0xd] */
    DS_FIELD_W(u8, self, 0xCu, 0u);
    DS_FIELD_W(u8, self, 0xDu, 0u);
    /* ldr r1,.L_02041ee0 (data_020fe21c); str r1,[r5,#0] (overwrite vptr) */
    DS_FIELD_W(ds_ptr, self, 0x0u, DS_ADDR(data_020fe21c));
    /* mov r0,#0x38; bl func_0205e824; movs r4,r0 */
    n = func_0205e824(0x38u);
    /* movs r4,r0; beq .L_02041ec4: a zero allocation skips only the node
     * body and falls to the shared tail. Use one if-block, no goto/label. */
    if (n != 0u) {
    /* Node constructor (inlined from Node::Init):
       str r5,[r4,#4] -> owner */
    DS_FIELD_W(ds_ptr, n, 0x4u, self);
    /* str r0(#0),[r4,#0xc]/#0x10/#0x14 -> pos.{x,y,z} = 0 */
    DS_FIELD_W(s32, n, 0xCu, 0);
    DS_FIELD_W(s32, n, 0x10u, 0);
    DS_FIELD_W(s32, n, 0x14u, 0);
    /* ldr ip,.L_02041ee4 (func_02040078); ldr r3,.L_02041ee8 (func_020402d0)
       add r0,r4,#0x1c; mov r1,#2; mov r2,#4; str ip,[sp,#0]; bl func_020e46bc */
    func_020e46bc(n + 0x1Cu, 2u, 4u, DS_ADDR(func_020402d0), DS_ADDR(func_02040078));
    /* str r0(#0),[r4,#0x24]/#0x28/#0x2c -> vel.{x,y,z} = 0 */
    DS_FIELD_W(s32, n, 0x24u, 0);
    DS_FIELD_W(s32, n, 0x28u, 0);
    DS_FIELD_W(s32, n, 0x2Cu, 0);

    /* ldr r0,[r4,#4]; ldr r1,[r0,#4]; str r1,[r4,#8] -> n.parent = owner.parent */
    p = DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, n, 0x4u), 0x4u);
    DS_FIELD_W(ds_ptr, n, 0x8u, p);
    /* ldr r0,[r1,#8]; bic r0,#0x20; str r0,[r1,#8] -> p.flags &= ~0x20 */
    DS_FIELD_W(u32, p, 0x8u, DS_FIELD_R(u32, p, 0x8u) & ~0x20u);
    /* ldr r0,[r4,#8]; bl func_02004acc */
    func_02004acc(p);
    /* mov r0,#0; str r0,[r4,#0] -> n.f0 = 0 */
    DS_FIELD_W(s32, n, 0x0u, 0);

    /* ldr r1,[r4,#8] (=p); ldr r0,.L_02041eec (data_020fe208)
       ldr ip,[r1,#0xb8] (pz); ldr r2,[r1,#0xb0] (px); ldr r3,[r1,#0xb4] (py)
       ldr r1,[r0,#0] (global); add r3,r3,r1 (py+global) */
    pz = DS_FIELD_R(s32, p, 0xB8u);
    px = DS_FIELD_R(s32, p, 0xB0u);
    py = DS_FIELD_R(s32, p, 0xB4u);
    off = DS_GLOBAL(s32, data_020fe208);
    /* cmp r1(&n.pos),r0(&local v): distinct addresses, so strne always fires.
       n.pos = v (field-wise copy) */
    DS_FIELD_W(s32, n, 0xCu, px);
    DS_FIELD_W(s32, n, 0x10u, py + off);
    DS_FIELD_W(s32, n, 0x14u, pz);

    /* ldr r0,[r4,#8]; ldr ip,[r0,#0]; ldr ip,[ip,#0x24]; blx ip
       receiver p, args (189,1,1,0) -- vtable slot 0x24 (36) */
    DS_VCALL(p, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), p, 189, 1, 1, 0);
    }

    /* str r4,[r5,#0x10] -> self.node = n (even when n == 0) */
    DS_FIELD_W(ds_ptr, self, 0x10u, n);
    /* ldr r1,[r5,#4]; mov r0,r5; str r5,[r1,#0x690] -> self.parent.ctrl = self */
    DS_FIELD_W(ds_ptr, DS_FIELD_R(ds_ptr, self, 0x4u), 0x690u, self);
    /* return r5 */
    return self;
}
