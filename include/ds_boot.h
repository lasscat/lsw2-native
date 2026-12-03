/*
 * lsw2-native: Native ARM9 CRT0 Boot Contract (Entry 0x02000800).
 *
 * Replaces the ARM32 crt0 startup cluster (`Entry`, `init_cp15`,
 * `func_02000938`, `func_02000950`, `func_02000a0c`) with pure portable C11
 * runtime routines that reproduce the verified guest-visible memory, MMIO,
 * virtual CPU/stack state, and call ordering up to `ds_main` (`0x02000BC0`).
 */
#ifndef LSW2_DS_BOOT_H
#define LSW2_DS_BOOT_H

#include "ds_mem.h"
#include "ds_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Verified ROM boot constants (from delinked USA ARM9 Entry / init_cp15). */
enum {
    DS_BOOT_IME_CLEAR_WORD   = 0x04000000u, /* exact 32-bit str r12, [r12, #0x208] */
    DS_BOOT_CP15_RESET_CTRL  = 0x00052078u, /* ARM9 BIOS post-boot CP15 c1 value */
    DS_BOOT_CP15_CLEAR_MASK  = 0x000F9005u, /* init_cp15 bic mask */
    DS_BOOT_CP15_SET_MASK    = 0x0005707Du, /* init_cp15 orr mask */
    DS_BOOT_CPSR_SYSTEM      = 0x0000001Fu, /* ARM System mode, I=F=A=T=0 */
    DS_BOOT_SP_SVC           = 0x027E3FC0u, /* DTCM + 0x3FC0 */
    DS_BOOT_SP_IRQ           = 0x027E3F7Cu, /* DTCM + 0x3F80 - 4 (tst/subeq no-op) */
    DS_BOOT_SP_SYS_PRE_MAIN  = 0x027E377Cu, /* DTCM + 0x3F80 - 0x800 - 4 */
    DS_BOOT_SP_SYS_AT_MAIN   = 0x027E3778u, /* 8-byte aligned before bx main */
    DS_BOOT_MAIN_RETURN_LR   = 0xFFFF0000u, /* high exception vector sentinel */
    DS_BOOT_OAM_DISABLE_WORD = 0x00000200u, /* attr0=0x200 disables all 128 OBJs */
    DS_BOOT_SYS_CLEAR_ADDR   = 0x027FFF9Cu, /* system-page word cleared after BSS */
    DS_BOOT_IRQ_VECTOR_ADDR  = 0x027E3FFCu  /* DTCM last word = OS_IrqHandler */
};

typedef enum DsBootStatus {
    DS_BOOT_OK            = 0, /* completed boot (no on_main hook supplied) */
    DS_BOOT_MAIN_RETURNED = 1  /* on_main returned with abort_on_main_return == 0 */
} DsBootStatus;

/* Virtual ARM9 CPU/CP15/banked-stack boot state for inspection & HLE consistency. */
typedef struct DsBootCpuState {
    u32    cpsr;
    u32    cp15_ctrl;
    ds_ptr cp15_dtcm_base;
    ds_ptr sp_svc;
    ds_ptr sp_irq;
    ds_ptr sp_sys;
    ds_ptr lr;
} DsBootCpuState;

/* Pluggable callbacks keeping lsw2runtime decoupled from lsw2game/HLE targets. */
typedef struct DsBootHooks {
    void (*on_autoload_callback)(void);                 /* NULL -> no-op (ROM AutoloadCallback) */
    void (*on_b0_checkpoint)(const DsBootCpuState *);   /* right after 0x027E3FFC store */
    void (*on_pre_sdk_hook)(void);                      /* func_020e3010 (NULL -> no-op) */
    void (*on_sdk_init)(void);                          /* func_0200138c (OS_Init chain) */
    void (*on_static_initializers)(void);               /* NULL -> ds_boot_call_static_initializers */
    void (*on_b1_checkpoint)(const DsBootCpuState *);   /* right before ds_main entry */
    void (*on_main)(void);                              /* ds_main (0x02000BC0) */
    int  abort_on_main_return;                          /* non-zero: log fatal diagnostic & abort() */
} DsBootHooks;

/* Ascending 32-bit word fill (pure C11 equivalent of func_02000938). */
void ds_boot_fill32(u32 fill_word, ds_ptr dst, u32 byte_len);

/* Backward LZ77 decompressor (pure C11 equivalent of func_02000950 / MIi_UncompressBackward). */
void ds_boot_uncompress_backward(ds_ptr comp_end);

/* ROM autoload copier + per-entry BSS zeroer (pure C11 equivalent of func_02000a0c). */
void ds_boot_autoload(void (*autoload_callback)(void));

/* Walk ARM9_CTOR_START (0x020FCBA0) calling each non-NULL ds_ptr via DS_ICALL0. */
void ds_boot_call_static_initializers(void);

/*
 * Execute CRT0 steps 1..10 up to Checkpoint B0 (pre-SDK / post-CRT0-memory):
 *   IME=0 (32-bit 0x04000000), virtual CP15 & banked SPs, DTCM/palette/OAM fills,
 *   optional backward decompression via BuildInfo+0x14, autoload before Main BSS
 *   clear, Main BSS zero [BuildInfo+0x0C, BuildInfo+0x10), 0x027FFF9C = 0,
 *   0x027E3FFC = 0x01FFD2C8.
 */
void ds_boot_crt0_memory(void (*autoload_callback)(void));

/* Execute the complete native Entry boot sequence through B0, SDK init, ctors, B1, and on_main. */
DsBootStatus ds_boot_run(const DsBootHooks *hooks);

/* Read current virtual ARM9 boot CPU state (read-only snapshot). */
const DsBootCpuState *ds_boot_cpu_state(void);

#ifdef __cplusplus
}
#endif

#endif /* LSW2_DS_BOOT_H */
