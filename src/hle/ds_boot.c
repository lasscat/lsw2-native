/*
 * lsw2-native: Pure C11 ARM9 CRT0 Boot Implementation (Entry 0x02000800).
 *
 * Verified instruction-for-instruction against delinked USA ARM9 objects:
 *   - Entry (0x02000800, 312 B)
 *   - func_02000938 (0x02000938, 24 B)
 *   - func_02000950 (0x02000950, 188 B, MIi_UncompressBackward)
 *   - func_02000a0c (0x02000a0c, 136 B, autoload)
 *   - init_cp15 (0x02000a98, 232 B)
 *   - __call_static_initializers (0x020e4534, 44 B)
 */
#include "ds_boot.h"
#include "ds_compat.h"
#include "ds_crash.h"
#include "game_protos.h"

#include <stdio.h>
#include <stdlib.h>

static DsBootCpuState g_boot_cpu;

const DsBootCpuState *ds_boot_cpu_state(void) {
    return &g_boot_cpu;
}

void ds_boot_fill32(u32 fill_word, ds_ptr dst, u32 byte_len) {
    ds_ptr end = dst + byte_len;
    for (ds_ptr cur = dst; cur < end; cur += 4u) {
        *DS_PTR(u32, cur) = fill_word;
    }
}

void ds_boot_uncompress_backward(ds_ptr comp_end) {
    if (comp_end == 0u) {
        return;
    }

    /* ldmdb r0, {r1, r2}: [comp_end - 8] = sizes, [comp_end - 4] = extra_size */
    u32    sizes      = *DS_PTR(u32, comp_end - 8u);
    u32    extra_size = *DS_PTR(u32, comp_end - 4u);
    ds_ptr dst        = comp_end + extra_size;
    ds_ptr src        = comp_end - (sizes >> 24);
    ds_ptr stop       = comp_end - (sizes & 0x00FFFFFFu);

    while (src > stop) {
        src -= 1u;
        u32 flags = (u32)(*DS_PTR(u8, src));
        for (int bit = 0; bit < 8; bit++) {
            if ((flags & 0x80u) == 0u) {
                src -= 1u;
                u8 lit = *DS_PTR(u8, src);
                dst -= 1u;
                *DS_PTR(u8, dst) = lit;
            } else {
                src -= 1u;
                u32 hi = (u32)(*DS_PTR(u8, src));
                src -= 1u;
                u32 lo = (u32)(*DS_PTR(u8, src));

                u32 disp = ((hi << 8) | lo) & 0x0FFFu;
                u32 len  = (hi >> 4) + 3u;
                for (u32 k = 0u; k < len; k++) {
                    /* Matches `ldrb r0, [r2, r7]; strb r0, [r2, #-1]!` with r7 = disp + 2. */
                    u8 val = *DS_PTR(u8, dst + disp + 2u);
                    dst -= 1u;
                    *DS_PTR(u8, dst) = val;
                }
            }
            if (src <= stop) {
                break;
            }
            flags <<= 1;
        }
    }
    /* Cache clean+invalidate [stop & ~31, comp_end + extra_size) is a native no-op barrier. */
}

void ds_boot_autoload(void (*autoload_callback)(void)) {
    ds_ptr build_info = DS_ADDR(BuildInfo);
    ds_ptr tab_cur    = DS_FIELD_R(ds_ptr, build_info, 0x00u);
    ds_ptr tab_end    = DS_FIELD_R(ds_ptr, build_info, 0x04u);
    ds_ptr src_cur    = DS_FIELD_R(ds_ptr, build_info, 0x08u);

    while (tab_cur != tab_end) {
        ds_ptr dest      = *DS_PTR(ds_ptr, tab_cur);
        u32    code_size = *DS_PTR(u32, tab_cur + 4u);
        u32    bss_size  = *DS_PTR(u32, tab_cur + 8u);
        tab_cur += 12u;

        ds_ptr dst_cur  = dest;
        ds_ptr code_end = dest + code_size;
        while ((s32)(dst_cur - code_end) < 0) {
            *DS_PTR(u32, dst_cur) = *DS_PTR(u32, src_cur);
            src_cur += 4u;
            dst_cur += 4u;
        }

        ds_ptr bss_end = dst_cur + bss_size;
        while (dst_cur < bss_end) {
            *DS_PTR(u32, dst_cur) = 0u;
            dst_cur += 4u;
        }
        /* Per-entry cache clean+invalidate [dest & ~31, bss_end) is a native no-op barrier. */
    }

    if (autoload_callback != NULL) {
        autoload_callback();
    }
}

void ds_boot_call_static_initializers(void) {
    ds_ptr cur = DS_ADDR(ARM9_CTOR_START);
    if (cur == 0u) {
        return;
    }
    for (;;) {
        ds_ptr fn_va = *DS_PTR(ds_ptr, cur);
        if (fn_va == 0u) {
            break;
        }
        DS_ICALL0(fn_va, void (*)(void));
        cur += 4u;
    }
}

void ds_boot_crt0_memory(void (*autoload_callback)(void)) {
    ds_ptr dtcm_base = DS_ADDR(SDK_AUTOLOAD_DTCM_START);

    /* 1. 0x02000800..0x02000804: exact 32-bit IME clear (0x04000000 -> 0x04000208). */
    DS_MMIO_W32(DS_REG_IME, DS_BOOT_IME_CLEAR_WORD);

    /* 2. 0x02000808: init_cp15 (virtual CP15 control/TCM state; no guest RAM side effect). */
    g_boot_cpu.cp15_ctrl      = (DS_BOOT_CP15_RESET_CTRL & ~DS_BOOT_CP15_CLEAR_MASK) | DS_BOOT_CP15_SET_MASK;
    g_boot_cpu.cp15_dtcm_base = dtcm_base;

    /* 3. 0x0200080C..0x02000850: banked SVC/IRQ/System stack setup + CPSR = 0x1F. */
    g_boot_cpu.sp_svc = dtcm_base + 0x3FC0u;
    ds_ptr irq_top    = dtcm_base + 0x3FC0u - 0x40u;
    ds_ptr sp_irq     = irq_top - 4u;
    if ((sp_irq & 4u) == 0u) {
        sp_irq -= 4u;
    }
    g_boot_cpu.sp_irq = sp_irq;
    g_boot_cpu.cpsr   = DS_BOOT_CPSR_SYSTEM;
    g_boot_cpu.sp_sys = (irq_top - 0x800u) - 4u;
    g_boot_cpu.lr     = 0u;

    /* 4. 0x02000854..0x02000880: DTCM (16 KiB), main palette (1 KiB), main OAM (1 KiB). */
    ds_boot_fill32(0x00000000u, dtcm_base, 0x4000u);
    ds_boot_fill32(0x00000000u, DS_PAL_BASE, 0x0400u);
    ds_boot_fill32(DS_BOOT_OAM_DISABLE_WORD, DS_OAM_BASE, 0x0400u);

    /* 5. 0x02000884..0x0200088C: backward LZ static-image decompression if BuildInfo+0x14 != 0. */
    ds_ptr build_info = DS_ADDR(BuildInfo);
    ds_ptr comp_end   = DS_FIELD_R(ds_ptr, build_info, 0x14u);
    ds_boot_uncompress_backward(comp_end);

    /* 6. 0x02000890: autoload ITCM/DTCM strictly BEFORE Main BSS clear destroys source blobs/table. */
    ds_boot_autoload(autoload_callback);

    /* 7. 0x02000894..0x020008B4: Main BSS zero [BuildInfo+0x0C, BuildInfo+0x10). */
    ds_ptr bss_start = DS_FIELD_R(ds_ptr, build_info, 0x0Cu);
    ds_ptr bss_end   = DS_FIELD_R(ds_ptr, build_info, 0x10u);
    for (ds_ptr cur = bss_start; cur < bss_end; cur += 4u) {
        *DS_PTR(u32, cur) = 0u;
    }

    /* 8. 0x020008B8..0x020008D4: BSS cache maintenance loop (host no-op barrier). */

    /* 9. 0x020008D8..0x020008DC: clear system-page word 0x027FFF9C. */
    *DS_PTR(u32, DS_BOOT_SYS_CLEAR_ADDR) = 0u;

    /* 10. 0x020008E0..0x020008F0: install NitroSDK IRQ vector target at 0x027E3FFC. */
    *DS_PTR(ds_ptr, dtcm_base + 0x3FC0u + 0x3Cu) = DS_ADDR(func_01ffd2c8);
}

DsBootStatus ds_boot_run(const DsBootHooks *hooks) {
    ds_boot_crt0_memory(hooks ? hooks->on_autoload_callback : NULL);

    if (hooks && hooks->on_b0_checkpoint) {
        hooks->on_b0_checkpoint(&g_boot_cpu);
    }

    /* 11. 0x020008F4: func_020e3010 (empty `bx lr` in ROM). */
    if (hooks && hooks->on_pre_sdk_hook) {
        hooks->on_pre_sdk_hook();
    }

    /* 12. 0x020008F8: func_0200138c (OS_Init / OS_InitTick / OS_InitAlarm / func_020c96f8). */
    if (hooks && hooks->on_sdk_init) {
        hooks->on_sdk_init();
    }

    /* 13. 0x020008FC: __call_static_initializers (walk ARM9_CTOR_START until NULL). */
    if (hooks && hooks->on_static_initializers) {
        hooks->on_static_initializers();
    } else {
        ds_boot_call_static_initializers();
    }

    /* 14. 0x02000900..0x02000910: 8-byte align System SP, set sentinel LR, enter ds_main. */
    g_boot_cpu.lr = DS_BOOT_MAIN_RETURN_LR;
    if ((g_boot_cpu.sp_sys & 4u) != 0u) {
        g_boot_cpu.sp_sys -= 4u;
    }

    if (hooks && hooks->on_b1_checkpoint) {
        hooks->on_b1_checkpoint(&g_boot_cpu);
    }

    if (!hooks || !hooks->on_main) {
        return DS_BOOT_OK;
    }

    hooks->on_main();

    if (hooks->abort_on_main_return) {
        char msg[128];
        snprintf(msg, sizeof(msg),
                 "[lsw2-native] fatal: ds_main returned unexpectedly (ROM sentinel lr=0x%08x)",
                 g_boot_cpu.lr);
        fprintf(stderr, "%s\n", msg);
        ds_runtime_record_fatal(msg);
        abort();
    }
    return DS_BOOT_MAIN_RETURNED;
}
