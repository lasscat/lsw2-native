/* Converted from lsw2-cpp (func_0203b0a8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    FX_ONE           = 0x1000,
    ACTOR_SIZE       = 0x1c0,
    ACTOR_HEAP       = 3,
    ACTOR_ALIGN      = 4,
    ACTOR_TYPE_FLAGS = 8,
    ACTOR_MODEL_IDX  = 6,
    ACTOR_SCALE      = 1,
    FLAG_BIT24       = 0x1000000,
    ACTION_ID_19     = 0x19,
    INTERACT_ARG     = 4,
    TIMER_INIT       = 30,
    STATE_INIT       = 0,
    STATE_ACTIVE     = 1,
    STATE_WAIT       = 2,
    STATE_IDLE       = 3,
    STATE_CLEANUP    = 4
};

typedef void (*ActorActionFn)(ds_ptr self, s32 a0, s32 a1, s32 a2, s32 a3);
typedef s32  (*TargetGetFn)(ds_ptr self);
typedef void (*EntityInteractFn)(ds_ptr self, ds_ptr target, s32 value, s32 flag);

/* f64 -> 20.12 fixed point via the DS stack out parameter of func_02007f24. */
static s32 fx_from_double(f64 value) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr out  = ds_stack_alloc(4u);
    s32 r;

    func_02007f24(out, value);
    r = DS_FIELD_R(s32, out, 0);
    ds_stack_restore(mark);
    return r;
}

void func_0203b0a8(ds_ptr self) {
    ds_ptr entity;
    ds_ptr target;
    ds_ptr actor;
    ds_ptr a;
    ds_ptr mark;
    ds_ptr mtx;
    ds_ptr scale;
    ds_ptr rot;
    s32 timer;
    s32 value;

    func_0203b4f0(self);
    switch ((s32) DS_FIELD_R(u8, self, 0x0d)) {
        case STATE_INIT:
            entity = DS_FIELD_R(ds_ptr, self, 0x04);
            target = DS_FIELD_R(ds_ptr, self, 0x10);
            if ((DS_FIELD_R(u32, entity, 0x194) & (u32) FLAG_BIT24) != 0u && target != 0u) {
                DS_FIELD_W(u8, entity, 0x1ad, 1);
                DS_FIELD_W(u8, entity, 0x6ba, 1);
                DS_VCALL(entity, 0x24, ActorActionFn, entity, ACTION_ID_19, 1, 1, 0);

                a = func_0205e80c((u32) ACTOR_SIZE, (u32) ACTOR_HEAP, ACTOR_ALIGN);
                if (a != 0u) {
                    mark  = ds_stack_mark();
                    rot   = ds_stack_alloc(8u);
                    scale = ds_stack_alloc(12u);
                    mtx   = ds_stack_alloc(0x48u);
                    DS_FIELD_W(s32, scale, 0, FX_ONE);
                    DS_FIELD_W(s32, scale, 4, FX_ONE);
                    DS_FIELD_W(s32, scale, 8, FX_ONE);
                    DS_FIELD_W(u16, rot, 0, 0);
                    DS_FIELD_W(u16, rot, 2, DS_FIELD_R(u16, entity, 0xca));
                    DS_FIELD_W(u16, rot, 4, 0);
                    func_020accac(mtx, entity + 0xb0, rot, scale);
                    a = func_0200af90(a, ACTOR_TYPE_FLAGS, ACTOR_MODEL_IDX,
                                      ACTOR_SCALE, 0, (s32) mtx);
                    ds_stack_restore(mark);
                }
                DS_FIELD_W(ds_ptr, self, 0x30, a);
                func_02018200(entity, target, 0);
                DS_FIELD_W(s32, self, 0x14, TIMER_INIT);
                DS_FIELD_W(u8, self, 0x0d, STATE_ACTIVE);
                DS_FIELD_W(s32, self, 0x20, DS_FIELD_R(s32, entity, 0xb4));
                DS_FIELD_W(s32, entity, 0x64, fx_from_double(0.4));
                DS_FIELD_W(u8, entity, 0x40, 0);
            } else {
                DS_FIELD_W(u8, self, 0x0c,
                           (u8) (DS_FIELD_R(u8, self, 0x0c) | 1u));
            }
            return;

        case STATE_ACTIVE:
            entity = DS_FIELD_R(ds_ptr, self, 0x04);
            target = DS_FIELD_R(ds_ptr, self, 0x10);
            timer  = DS_FIELD_R(s32, self, 0x14);
            DS_FIELD_W(s32, self, 0x14, timer - 1);
            if (timer == 0) {
                DS_FIELD_W(s32, entity, 0x64, 0);
                DS_FIELD_W(u8, self, 0x0d, STATE_WAIT);
                func_0203b574(self, 0);
                DS_VCALL(entity, 0x24, ActorActionFn,
                         entity, ACTION_ID_19, 0, 1, 0);
                DS_FIELD_W(u32, entity, 0x194, 0);
                value = DS_VCALL(target, 0x44, TargetGetFn, target);
                DS_VCALL(entity, 0x2c, EntityInteractFn,
                         entity, target, value, INTERACT_ARG);
            } else {
                if (DS_FIELD_R(s32, entity, 0xb4) - DS_FIELD_R(s32, self, 0x20)
                    >= fx_from_double(6.0)) {
                    DS_FIELD_W(s32, entity, 0x64, fx_from_double(0.115));
                } else {
                    DS_FIELD_W(s32, entity, 0x64, fx_from_double(0.4));
                }
                if ((DS_FIELD_R(s32, self, 0x14) & 1) == 0) {
                    func_0203b574(self, 1);
                } else {
                    func_0203b574(self, 0);
                }
            }
            actor = DS_FIELD_R(ds_ptr, self, 0x30);
            /* Inlined v3_ne / v3_set: ARM compares and copies the three
             * entity.pos words at +0xb0/+0xb4/+0xb8, then marks actor +0xd1. */
            if (DS_FIELD_R(s32, actor, 0xb0) != DS_FIELD_R(s32, entity, 0xb0) ||
                DS_FIELD_R(s32, actor, 0xb4) != DS_FIELD_R(s32, entity, 0xb4) ||
                DS_FIELD_R(s32, actor, 0xb8) != DS_FIELD_R(s32, entity, 0xb8)) {
                if ((actor + 0xb0) != (entity + 0xb0)) {
                    DS_FIELD_W(s32, actor, 0xb0, DS_FIELD_R(s32, entity, 0xb0));
                    DS_FIELD_W(s32, actor, 0xb4, DS_FIELD_R(s32, entity, 0xb4));
                    DS_FIELD_W(s32, actor, 0xb8, DS_FIELD_R(s32, entity, 0xb8));
                }
                DS_FIELD_W(u8, actor, 0xd1, 1);
            }
            return;

        case STATE_WAIT:
            entity = DS_FIELD_R(ds_ptr, self, 0x04);
            if (((DS_FIELD_R(u16, entity, 0x14e) << 30) >> 31) != 1) {
                return;
            }
            func_0203b574(self, 0);
            DS_VCALL(entity, 0x24, ActorActionFn, entity, 0, 0, 1, 0);
            DS_FIELD_W(u8, self, 0x0d, STATE_CLEANUP);
            DS_FIELD_W(u8, entity, 0x40, 1);
            return;

        case STATE_IDLE:
            return;

        case STATE_CLEANUP:
            entity = DS_FIELD_R(ds_ptr, self, 0x04);
            DS_FIELD_W(u8, entity, 0x40, 1);
            value = DS_FIELD_R(s32,
                               DS_ADDR(data_020ef590) +
                                   (u32) DS_FIELD_R(u8, entity, 0x6bb) * 0x18u,
                               0);
            DS_FIELD_W(s32, entity, 0x194, value);
            DS_FIELD_W(u8, entity, 0x6ba, 0);
            DS_FIELD_W(u8, entity, 0x1ad, 0);
            DS_FIELD_W(u8, self, 0x0c,
                       (u8) (DS_FIELD_R(u8, self, 0x0c) | 1u));
            return;

        default:
            return;
    }
}
