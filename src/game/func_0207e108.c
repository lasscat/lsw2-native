/* Converted from lsw2-cpp (func_0207e108) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Offsets recovered from the frozen ARM9 disassembly:
 * Self: f0 +0x00, f8 +0x08, fc +0x0c, f10 +0x10, f14 +0x14, f1c +0x1c,
 *       f20 +0x20, f24 +0x24 (byte), f27 +0x27 (byte), node +0x38.
 * Actor: model +0x28; Model: flags +0x08, anim +0x20.
 * Anim: h2 +0x02 (u16); AnimInfo: count +0x06 (u16).
 * Node: vtable +0x00, pos +0xb0 (V3), scale +0xbc (V3), dirty +0xd1 (byte).
 * Cfg: pos +0x24 (V3), scale +0x30 (V3), r0/r1/r2 +0x3c/+0x3e/+0x40 (u16),
 *      f44/f45 +0x44/+0x45 (byte).
 */
enum {
    PERCENT    = 100,
    FX32_ONE   = 0x1000,
    NODE_SIZE  = 0x1BC,
    FRAME_STEP = 10
};

/* Literal at +0x354 of the frozen window: signed divide-by-10 magic. */
enum { DIV10_MAGIC = 0x66666667 };

s32 func_0207e108(ds_ptr self_va) {
    ds_ptr mark = ds_stack_mark();
    s32 pct;
    u32 f1c;
    ds_ptr actor_va;
    ds_ptr model_va;
    ds_ptr mem_va;

    /* ARM order: bl func_0208559c (0x10), bl func_02094038 (0x1c),
     * mul r0,r4,#100, bl _s32_div_f (0x2c).  Live values are captured in
     * sequential locals so no C evaluation order can reorder the producers. */
    {
        s32 produced;
        s32 total;
        s32 scaled;
        produced = game_save_get_level_studs(DS_ADDR(data_02104d94));
        total = func_02094038((s32)DS_FIELD_R(u32, self_va, 0u));
        scaled = produced * PERCENT;
        pct = _s32_div_f(scaled, total);
    }

    /* bl func_0208c7b0 (0x38); str r0,[r5,#0x1c]. */
    f1c = (u32)func_0208c7b0((s32)DS_ADDR(data_02104dc4));
    DS_FIELD_W(u32, self_va, 0x1Cu, f1c);

    /* ldr r1,[pc] @0x344 = data_027e02a8; ldr r0,[r1]; tst r0,#0x40;
     * ldrne r0,[pc] @0x348 = data_02106d90; ldrbne r0,[r0,#0x8d2];
     * strne r0,[r5,#0x1c] (word store of zero-extended byte). */
    if ((DS_GLOBAL(s32, data_027e02a8) & 0x40) != 0) {
        f1c = (u32)DS_FIELD_R(u8, DS_ADDR(data_02106d90), 0x8D2u);
        DS_FIELD_W(u32, self_va, 0x1Cu, f1c);
    }

    /* str r1,#0 -> [r5,#0x20]; strb r1,#0 -> [r5,#0x24]. */
    DS_FIELD_W(u32, self_va, 0x20u, 0u);
    DS_FIELD_W(u8, self_va, 0x24u, 0u);

    /* cmp r4,#0; ble 0x330 -> return 0. */
    if (pct > 0) {
        /* ldr r0,[r5,#0x10]; bl func_0205365c (0x70), r1 = 0. */
        func_0205365c(DS_FIELD_R(ds_ptr, self_va, 0x10u), 0);

        /* add r0,r5,#0x14; mov r1,#0; bl func_0205ea38 (0x7c). */
        func_0205ea38((s32)(self_va + 0x14u), 0);

        /* actor = self->f14; model = actor->model (+0x28); flags (+0x08) |= 1 then |= 8. */
        actor_va = DS_FIELD_R(ds_ptr, self_va, 0x14u);
        model_va = DS_FIELD_R(ds_ptr, actor_va, 0x28u);
        DS_FIELD_W(u32, model_va, 8u, DS_FIELD_R(u32, model_va, 8u) | 1u);
        DS_FIELD_W(u32, model_va, 8u, DS_FIELD_R(u32, model_va, 8u) | 8u);

        /* bl func_0206574c (0xb4) with r1=9, r2=-2. */
        func_0206574c(DS_FIELD_R(ds_ptr, self_va, 0x0Cu), 9, -2);

        /* bl func_02066708 (0xbc) first, result -> stack[0]; then r0=1 ->
         * stack[4]; then bl func_02065be8 (0xdc). Explicit temp preserves order. */
        {
            s32 op = game_text_decode_string(0x154);
            func_02065be8(DS_FIELD_R(ds_ptr, self_va, 0x0Cu), 0x8C, 0x80, 0x23,
                          op, 1);
        }

        /* ldr r0,[r5,#0x08]; r1=12; r2=-2; bl func_0206574c (0xec). */
        func_0206574c(DS_FIELD_R(ds_ptr, self_va, 0x08u), 12, -2);

        /* mov r0,r5; r1=0; r2=pct; bl func_0207e97c (0xfc); f27 = 0xd. */
        func_0207e97c(self_va, 0, pct);
        DS_FIELD_W(u8, self_va, 0x27u, 13u);

        /* ldr r0,[r5,#0x1c]; cmp r0,#0; beq 0x2c0 (anim path).
         * ARM lays out the f1c != 0 node path first, then the anim path, so
         * keep that textual order for the direct-call sequence. */
        if (DS_FIELD_R(u32, self_va, 0x1Cu) != 0u) {
            /* bl func_0205e80c (0x120): r0=0x1bc, r1=3, r2=4. */
            mem_va = func_0205e80c(NODE_SIZE, 3u, 4);
            if (mem_va != 0u) {
                ds_ptr cfg_va = ds_stack_alloc(0x46u);
                /* Cfg word fields +0x24/+0x28/+0x2c (pos=0) and +0x30/+0x34/
                 * +0x38 (scale=0x1000); halfwords +0x3c/+0x3e/+0x40 = 0;
                 * bytes +0x44/+0x45 = 1. */
                DS_FIELD_W(u32, cfg_va, 0x24u, 0u);
                DS_FIELD_W(u32, cfg_va, 0x28u, 0u);
                DS_FIELD_W(u32, cfg_va, 0x2Cu, 0u);
                DS_FIELD_W(u32, cfg_va, 0x30u, (u32)FX32_ONE);
                DS_FIELD_W(u32, cfg_va, 0x34u, (u32)FX32_ONE);
                DS_FIELD_W(u32, cfg_va, 0x38u, (u32)FX32_ONE);
                DS_FIELD_W(u16, cfg_va, 0x3Cu, 0u);
                DS_FIELD_W(u16, cfg_va, 0x3Eu, 0u);
                DS_FIELD_W(u16, cfg_va, 0x40u, 0u);
                DS_FIELD_W(u8, cfg_va, 0x44u, 1u);
                DS_FIELD_W(u8, cfg_va, 0x45u, 1u);
                /* r1=4; str r4(cfg ds_ptr),[sp]; bl func_0200ff50 (0x174). */
                mem_va = func_0200ff50(mem_va, 4, 0x246, 1, (s32)cfg_va);
            }

            /* str r0,[r5,#0x38] -> self->node; beq path jumps here with mem=0. */
            DS_FIELD_W(ds_ptr, self_va, 0x38u, mem_va);

            /* Two slot-0x24 dispatches, inlined (no helper): r0 = self->node,
             * r1 = f20+0xe4 / f20+0x79, r2 = 0, r3 = 1, stack[0] = 0. */
            {
                ds_ptr node_va = DS_FIELD_R(ds_ptr, self_va, 0x38u);
                DS_VCALL(node_va, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32),
                         node_va, (s32)(DS_FIELD_R(ds_ptr, self_va, 0x20u) + 0xE4u),
                         0, 1, 0);
                DS_VCALL(node_va, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32),
                         node_va, (s32)(DS_FIELD_R(ds_ptr, self_va, 0x20u) + 0x79u),
                         0, 1, 0);

                /* ldrb r1,[data_020ff16c,#0xf5]; lsl r2,r1,#12 -> uniform scale;
                 * node->scale (+0xbc/+0xc0/+0xc4) word-wise compare/store,
                 * then strb 1 at +0xd1 when changed. */
                {
                    u32 s = (u32)((s32)DS_FIELD_R(u8, DS_ADDR(data_020ff16c), 0xF5u) << 12);
                    if (DS_FIELD_R(u32, node_va, 0xBCu) != s ||
                        DS_FIELD_R(u32, node_va, 0xC0u) != s ||
                        DS_FIELD_R(u32, node_va, 0xC4u) != s) {
                        DS_FIELD_W(u32, node_va, 0xBCu, s);
                        DS_FIELD_W(u32, node_va, 0xC0u, s);
                        DS_FIELD_W(u32, node_va, 0xC4u, s);
                        DS_FIELD_W(u8, node_va, 0xD1u, 1u);
                    }
                }
                /* pos = {0, -0x50000, -0xfa000}; compare/store words at
                 * +0xb0/+0xb4/+0xb8, then strb 1 at +0xd1 when changed. */
                {
                    u32 px = 0u;
                    u32 py = (u32)(0 - 0x50000);
                    u32 pz = (u32)(0 - 0xFA000);
                    if (DS_FIELD_R(u32, node_va, 0xB0u) != px ||
                        DS_FIELD_R(u32, node_va, 0xB4u) != py ||
                        DS_FIELD_R(u32, node_va, 0xB8u) != pz) {
                        DS_FIELD_W(u32, node_va, 0xB0u, px);
                        DS_FIELD_W(u32, node_va, 0xB4u, py);
                        DS_FIELD_W(u32, node_va, 0xB8u, pz);
                        DS_FIELD_W(u8, node_va, 0xD1u, 1u);
                    }
                }
            }

            /* Final: self->f14->model->flags (+0x08) |= 8; b 0x324. */
            actor_va = DS_FIELD_R(ds_ptr, self_va, 0x14u);
            model_va = DS_FIELD_R(ds_ptr, actor_va, 0x28u);
            DS_FIELD_W(u32, model_va, 8u, DS_FIELD_R(u32, model_va, 8u) | 8u);
        } else {
            s32 frame;
            s32 hi;
            u16 h2;
            u16 count;

            /* Literal 0x66666667 at +0x354, smull / asr #2 / + sign bit,
             * and #0xff -> frame = pct / 10 (exact ARM stride arithmetic). */
            hi = (s32)(((s64)pct * (s64)DIV10_MAGIC) >> 32);
            frame = ((hi >> 2) + (s32)((u32)pct >> 31)) & 0xFF;

            model_va = DS_FIELD_R(ds_ptr,
                                  DS_FIELD_R(ds_ptr, self_va, 0x14u), 0x28u);
            {
                ds_ptr anim_va = DS_FIELD_R(ds_ptr, model_va, 0x20u);
                h2 = (u16)DS_FIELD_R(u16, anim_va, 2u);
                /* First bl func_0205ab44 (0x2e4): r0 = anim->h2, then the
                 * AnimInfo count is read from the returned object at +6. */
                count = (u16)DS_FIELD_R(u16, func_0205ab44(h2), 6u);
                if (frame >= (s32)count) {
                    /* Second bl func_0205ab44 (0x304): re-read h2 into a
                     * separate temporary, then count-1, masked to 8 bits. */
                    u16 h2_again = (u16)DS_FIELD_R(u16, anim_va, 2u);
                    count = (u16)DS_FIELD_R(u16, func_0205ab44(h2_again), 6u);
                    frame = ((s32)count - 1) & 0xFF;
                }
            }
            /* bl func_0201b318 (0x320): r0 = model, r1 = frame. */
            game_sprite_set_frame(model_va, (u8)frame);
        }
        ds_stack_restore(mark);
        return 1;
    }
    ds_stack_restore(mark);
    return 0;
}
