/* Converted from lsw2-cpp (func_0201f318) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/*
 * Frozen ARM byte offsets (ARM mode, 4 bytes/instruction; bl relocation
 * offsets 120/276/576 equal (line-1)*4 for lines 31/70/145 of arm.txt):
 *   ldrb [r6,#444] / strb [r6,#444]   state          = 0x1bc (byte)
 *   ldrh [self+0x100,#78] / [other+0x100,#78] flags = 0x14e (half)
 *   ldrsh/strh [self+0x100,#190]      countdown      = 0x1be (half, signed)
 *   ldr [r6,#328]                     position ptr   = 0x148 (word)
 *   str [r6,#404]                     reset word     = 0x194 (word)
 *   str [r6,#536]                     distance word  = 0x218 (word)
 *   ldr [r6,#540]                     linked object  = 0x21c (word)
 *   add r0,r4,r5,lsl#2; ldr [r0,#76]  World.objs[i]  = 0x4c + i*4 (word)
 *   ldrb [r7,#41]                     Cfg.count      = 0x29 (byte)
 *   add r0/self,#176 (0xb0)           proximity source at +0xb0
 *   ldr r4,[vtable,#36] @ 0x24        action byte slot = 0x24
 *   ldr r1,[vtable,#84] @ 0x54        linked-object byte slot = 0x54
 *   saved r1 at [sp,#44]              forwardedArg (2nd argument)
 */

enum {
    PROXIMITY_RADIUS          = 0x19000,
    HORIZONTAL_DISTANCE_LIMIT = 0x32000,
    SEPARATION_RESET_VALUE    = 0x190,
    PROXIMITY_ACTION          = 0x57,
    COUNTDOWN_ACTION          = 0x56,
    SELF_SOURCE_OFFSET        = 0xb0,
    ENTITY_LIST_OFFSET        = 0x4c
};

void func_0201f318(ds_ptr self, s32 forwardedArg, ...)
{
    ds_ptr dist_va;
    ds_ptr mark;
    u8 state;

    /* ARM case 2 passes sp+8 as a DS address to func_02007eb4. */
    mark = ds_stack_mark();
    dist_va = ds_stack_alloc(4u);
    state = DS_FIELD_R(u8, self, 0x1bcu);

    /* Frozen jump table: 0/6 -> end, 1 -> proximity, 2 -> separation,
     * 3 -> linked-state reset, 4 -> countdown, 5 -> linked-flag test. */
    switch (state) {
    case 0:
    case 6:
        break;
    case 1: {
        u32 entityIndex;
        u8 count = DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x29u);

        for (entityIndex = 0; entityIndex < (u32)count; entityIndex++) {
            ds_ptr other = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c),
                                      (u32)ENTITY_LIST_OFFSET + entityIndex * 4u);
            if (other != 0) {
                if (func_0200aef8(self + (u32)SELF_SOURCE_OFFSET,
                                  other + (u32)SELF_SOURCE_OFFSET,
                                  PROXIMITY_RADIUS) != 0) {
                    DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32),
                             self, PROXIMITY_ACTION, 0, 1, 0);
                    DS_FIELD_W(u8, self, 0x1bcu, 2u);
                    break;
                }
            }
        }
        break;
    }
    case 2:
        if (((DS_FIELD_R(u16, self, 0x14eu) >> 1) & 1u) == 1u) {
            u32 entityIndex;
            u8 count = DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x29u);

            for (entityIndex = 0; entityIndex < (u32)count; entityIndex++) {
                ds_ptr other = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c),
                                          (u32)ENTITY_LIST_OFFSET + entityIndex * 4u);
                if (other != 0) {
                    func_02007eb4(dist_va, self + (u32)SELF_SOURCE_OFFSET,
                                  other + (u32)SELF_SOURCE_OFFSET);
                    if (DS_FIELD_R(s32, dist_va, 0) > HORIZONTAL_DISTANCE_LIMIT) {
                        DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32),
                                 self, 0, 0, 1, 0);
                        DS_FIELD_W(u8, self, 0x1bcu, 1u);
                        DS_FIELD_W(s32, self, 0x218u, SEPARATION_RESET_VALUE);
                        break;
                    }
                }
            }
        }
        break;
    case 3: {
        ds_ptr other = DS_FIELD_R(ds_ptr, self, 0x21cu);
        if (other != 0) {
            DS_FIELD_W(u8, self, 0x1bcu, 6u);
            DS_FIELD_W(s32, self, 0x194u, 0);
        }
        break;
    }
    case 4: {
        DS_FIELD_W(s16, self, 0x1beu, (s16)(DS_FIELD_R(s16, self, 0x1beu) - 1));
        if (DS_FIELD_R(s16, self, 0x1beu) == 0) {
            ds_ptr other;

            DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32),
                     self, COUNTDOWN_ACTION, 0, 1, 1);
            DS_FIELD_W(s32, DS_FIELD_R(ds_ptr, self, 0x148u), 0, 0);
            DS_FIELD_W(u16, self, 0x14eu,
                       (u16)(DS_FIELD_R(u16, self, 0x14eu) & ~1u));
            other = DS_FIELD_R(ds_ptr, self, 0x21cu);
            if (other != 0) {
                DS_VCALL(other, 0x54u, void (*)(ds_ptr), other);
            }
            DS_FIELD_W(u8, self, 0x1bcu, 5u);
        }
        break;
    }
    case 5: {
        ds_ptr other = DS_FIELD_R(ds_ptr, self, 0x21cu);
        if (other != 0) {
            if (((DS_FIELD_R(u16, other, 0x14eu) >> 1) & 1u) == 1u) {
                DS_FIELD_W(u8, self, 0x1bcu, 0u);
            }
        }
        break;
    }
    }

    ds_stack_restore(mark);
    func_02012744(self, forwardedArg);
}
