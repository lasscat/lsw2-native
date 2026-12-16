/* Converted from lsw2-cpp (func_02092b74) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "ds_debug.h"
#include "game_protos.h"

/* Exact ARM9 Obj layout (offsets recovered from the frozen ELF32 disassembly):
 *   +0x00 vtable, +0x08 flags, +0x20 node, +0x40 f40,
 *   +0x60..0x6c in (V3), +0x6c..0x78 acc (V3), +0x78..0x84 out (V3),
 *   +0xbc..0xc8 scale (3 x Fx).
 * Node: +0x26 f26 (byte). Owner: +0x384 f384. Parent: +0x68 owner ds_ptr.
 */
enum {
    FX_SHIFT  = 12,
    FX_ROUND  = 0x800,
    FLAG_0004 = 0x4,
    FLAG_0080 = 0x80,
    FLAG_0100 = 0x100,
    FLAG_2000 = 0x2000
};

/* Slot 0x18: ldr r1,[obj]; ldr r1,[r1,#24] (byte offset 0x18). */
static void notify(ds_ptr obj_va) {
    DS_VCALL(obj_va, 0x18u, void (*)(ds_ptr), obj_va);
}

/* void func_02092b74(ds_ptr arg0_va, ds_ptr arg1_va); r5=arg0, r4=arg1. */
void game_physics_step_actor(ds_ptr arg0_va, ds_ptr arg1_va) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr owner_va;
    ds_ptr owner_val;
    s32 flags;
    s32 vx, vy, vz;
    ds_ptr node_va;

    owner_va = DS_FIELD_R(ds_ptr, arg0_va, 0x68u);
    if (owner_va == 0u) {
        ds_stack_restore(mark);
        return;
    }
    owner_val = DS_FIELD_R(ds_ptr, owner_va, 0x384u);
    if (owner_val == 0u) {
        ds_stack_restore(mark);
        return;
    }

    flags = (s32)DS_FIELD_R(u32, arg1_va, 8u);

    vx = (s32)(((s64)(s32)DS_FIELD_R(u32, arg1_va, 0x60u) *
                (s64)(s32)DS_FIELD_R(u32, arg1_va, 0xBCu) + FX_ROUND) >> FX_SHIFT);
    vy = (s32)(((s64)(s32)DS_FIELD_R(u32, arg1_va, 0x64u) *
                (s64)(s32)DS_FIELD_R(u32, arg1_va, 0xC0u) + FX_ROUND) >> FX_SHIFT);
    vz = (s32)(((s64)(s32)DS_FIELD_R(u32, arg1_va, 0x68u) *
                (s64)(s32)DS_FIELD_R(u32, arg1_va, 0xC4u) + FX_ROUND) >> FX_SHIFT);
    vx += (s32)DS_FIELD_R(u32, arg1_va, 0x6Cu);
    vy += (s32)DS_FIELD_R(u32, arg1_va, 0x70u);
    vz += (s32)DS_FIELD_R(u32, arg1_va, 0x74u);

    {
        ds_ptr def_va = DS_ADDR(data_020ff9b4);
        DS_FIELD_W(u32, arg1_va, 0x6Cu, DS_FIELD_R(u32, def_va, 0u));
        DS_FIELD_W(u32, arg1_va, 0x70u, DS_FIELD_R(u32, def_va, 4u));
        DS_FIELD_W(u32, arg1_va, 0x74u, DS_FIELD_R(u32, def_va, 8u));
    }

    node_va = DS_FIELD_R(ds_ptr, arg1_va, 0x20u);
    {
        bool debug_noclip = false;
        if (ds_debug_any_gameplay_mod() && ds_debug_is_active_player(arg1_va)) {
            int spd = ds_debug_move_speed();
            if (spd > 1) {
                vx = (s32)((s64)vx * spd);
                vz = (s32)((s64)vz * spd);
            }
            if (ds_debug_noclip()) {
                u16 btn = ds_debug_buttons();
                vy = 0;
                if ((btn & (1u << 1)) != 0u) {
                    vy = 0x2000;
                } else if ((btn & (1u << 2)) != 0u) {
                    vy = -0x2000;
                }
                DS_FIELD_W(s32, arg1_va, 0x64u, 0);
                debug_noclip = true;
            } else if (ds_debug_moon_jump() && (ds_debug_buttons() & (1u << 1)) != 0u) {
                if (vy < 0x2000) {
                    vy = 0x2000;
                }
                DS_FIELD_W(s32, arg1_va, 0x64u, 0x2000);
            }
        }
        if (debug_noclip || !((flags & FLAG_0004) == FLAG_0004 &&
              node_va != 0u && DS_FIELD_R(u8, node_va, 0x26u) != 0u)) {
            ds_ptr v_va = ds_stack_alloc(12u);
            DS_FIELD_W(u32, v_va, 0u, (u32)vx);
            DS_FIELD_W(u32, v_va, 4u, (u32)vy);
            DS_FIELD_W(u32, v_va, 8u, (u32)vz);
            DS_FIELD_W(u32, arg1_va, 0x78u, DS_FIELD_R(u32, v_va, 0u));
            DS_FIELD_W(u32, arg1_va, 0x7Cu, DS_FIELD_R(u32, v_va, 4u));
            DS_FIELD_W(u32, arg1_va, 0x80u, DS_FIELD_R(u32, v_va, 8u));
            notify(arg1_va);
            ds_stack_restore(mark);
            return;
        }
    }

    if ((flags & FLAG_2000) != FLAG_2000) {
        if ((flags & FLAG_0080) == FLAG_0080 || (flags & FLAG_0100) == FLAG_0100) {
            ds_ptr v_va = ds_stack_alloc(12u);
            DS_FIELD_W(u32, v_va, 0u, (u32)vx);
            DS_FIELD_W(u32, v_va, 4u, (u32)vy);
            DS_FIELD_W(u32, v_va, 8u, (u32)vz);
            func_0204fa60(arg1_va + 0x40u, arg1_va, v_va, owner_val, arg1_va + 0x78u);
            notify(arg1_va);
        } else if (vx != 0 || vy != 0 || vz != 0) {
            ds_ptr v_va = ds_stack_alloc(12u);
            ds_ptr r_va = ds_stack_alloc(12u);
            DS_FIELD_W(u32, v_va, 0u, (u32)vx);
            DS_FIELD_W(u32, v_va, 4u, (u32)vy);
            DS_FIELD_W(u32, v_va, 8u, (u32)vz);
            func_0204f39c(r_va, arg1_va, v_va, owner_val);
            DS_FIELD_W(u32, arg1_va, 0x78u, DS_FIELD_R(u32, r_va, 0u));
            DS_FIELD_W(u32, arg1_va, 0x7Cu, DS_FIELD_R(u32, r_va, 4u));
            DS_FIELD_W(u32, arg1_va, 0x80u, DS_FIELD_R(u32, r_va, 8u));
            notify(arg1_va);
        } else {
            ds_ptr src_va = DS_ADDR(data_020ff9b4);
            DS_FIELD_W(u32, arg1_va, 0x78u, DS_FIELD_R(u32, src_va, 0u));
            DS_FIELD_W(u32, arg1_va, 0x7Cu, DS_FIELD_R(u32, src_va, 4u));
            DS_FIELD_W(u32, arg1_va, 0x80u, DS_FIELD_R(u32, src_va, 8u));
        }
    } else if ((flags & FLAG_0080) == FLAG_0080 && (flags & FLAG_0100) == FLAG_0100) {
        if (vx != 0 || vy != 0 || vz != 0) {
            ds_ptr m_va   = ds_stack_alloc(24u);
            ds_ptr big_va = ds_stack_alloc(72u);
            ds_ptr v_va   = ds_stack_alloc(12u);
            DS_FIELD_W(u32, v_va, 0u, (u32)vx);
            DS_FIELD_W(u32, v_va, 4u, (u32)vy);
            DS_FIELD_W(u32, v_va, 8u, (u32)vz);
            (void)func_0204c5fc(m_va, (s32)(node_va + 4u), (s32)(node_va + 20u));
            func_0204dbd8(big_va, arg1_va, node_va, m_va, v_va, owner_val);
            DS_FIELD_W(u32, arg1_va, 0x78u, DS_FIELD_R(u32, big_va, 0u));
            DS_FIELD_W(u32, arg1_va, 0x7Cu, DS_FIELD_R(u32, big_va, 4u));
            DS_FIELD_W(u32, arg1_va, 0x80u, DS_FIELD_R(u32, big_va, 8u));
            notify(arg1_va);
        } else {
            ds_ptr src_va = DS_ADDR(data_020ff9b4);
            DS_FIELD_W(u32, arg1_va, 0x78u, DS_FIELD_R(u32, src_va, 0u));
            DS_FIELD_W(u32, arg1_va, 0x7Cu, DS_FIELD_R(u32, src_va, 4u));
            DS_FIELD_W(u32, arg1_va, 0x80u, DS_FIELD_R(u32, src_va, 8u));
        }
    }

    ds_stack_restore(mark);
}
