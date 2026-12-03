/*
 * lsw2-native: 32-bit Nintendo DS Virtual Arena & Memory Access Contract.
 *
 * All DS RAM/ROM/DTCM/ITCM structures keep their exact 32-bit ARM9 layout
 * inside `g_ds_mem`. Game functions address DS memory via `ds_ptr` (uint32_t)
 * and convert to typed host pointers only at the point of dereference.
 */
#ifndef LSW2_DS_MEM_H
#define LSW2_DS_MEM_H

#include "ds_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Nintendo DS ARM9 memory region bounds. */
enum {
    DS_ITCM_BASE     = 0x01FF8000u,
    DS_ITCM_SIZE     = 0x00008000u, /* 32 KiB */
    DS_MAIN_RAM_BASE = 0x02000000u,
    DS_MAIN_RAM_SIZE = 0x00400000u, /* 4 MiB */
    DS_DTCM_BASE     = 0x027E0000u,
    DS_DTCM_SIZE     = 0x00004000u, /* 16 KiB */
    DS_SYS_RAM_BASE  = 0x027FF000u,
    DS_SYS_RAM_SIZE  = 0x00001000u, /* 4 KiB system/boot/shared area */
    DS_SCRATCH_BASE  = 0x03000000u,
    DS_SCRATCH_SIZE  = 0x00010000u, /* 64 KiB native scratch stack for local &var */
    DS_PAL_BASE      = 0x05000000u,
    DS_PAL_SIZE      = 0x00000800u, /* 2 KiB palettes */
    DS_VRAM_BASE     = 0x06000000u,
    DS_VRAM_SIZE     = 0x00900000u, /* 9 MiB VRAM address window */
    DS_OAM_BASE      = 0x07000000u,
    DS_OAM_SIZE      = 0x00000800u  /* 2 KiB OAM */
};

typedef struct DsArena {
    uint8_t *main_ram;
    uint8_t *itcm;
    uint8_t *dtcm;
    uint8_t *sys_ram;
    uint8_t *scratch;
    uint8_t *palette;
    uint8_t *vram;
    uint8_t *oam;
    ds_ptr   scratch_sp;
} DsArena;

extern DsArena  g_ds_mem;
extern uint8_t *g_ds_main_ram; /* alias of g_ds_mem.main_ram */
extern uint8_t *g_ds_itcm;     /* alias of g_ds_mem.itcm */
extern uint8_t *g_ds_dtcm;     /* alias of g_ds_mem.dtcm */

/* Arena lifecycle (M1 runtime & test harness). */
void ds_arena_init(void);
void ds_arena_reset(void);
void ds_arena_shutdown(void);

/* Translate between 32-bit NDS virtual address and host pointer. */
void  *ds_va_to_host(ds_ptr va);
ds_ptr ds_host_to_va(const void *ptr);

/*
 * Scratch stack inside the 32-bit DS arena (0x03000000..0x0300FFFF) for local
 * C buffers/structs whose `ds_ptr` address must be passed to another DS function.
 */
ds_ptr ds_stack_mark(void);
ds_ptr ds_stack_alloc(u32 size);
void   ds_stack_restore(ds_ptr mark);

/* Typed host pointer from a 32-bit DS virtual address. */
#define DS_PTR(T, va) ((T *)ds_va_to_host((ds_ptr)(va)))

/* Byte-offset struct field access replacing M2C_FIELD(base, T *, offset). */
#define DS_FIELD_PTR(T, base_va, off) \
    ((T *)ds_va_to_host((ds_ptr)((ds_ptr)(base_va) + (u32)(off))))
#define DS_FIELD_R(T, base_va, off) \
    (*DS_FIELD_PTR(T, (base_va), (off)))
#define DS_FIELD_W(T, base_va, off, v) \
    (*DS_FIELD_PTR(T, (base_va), (off)) = (v))

/* Symbol address lookup (resolved via compile-time constants in ds_symbols.h). */
#define DS_ADDR(sym) ((ds_ptr)ds_sym_addr_##sym)

/* Typed lvalue access to a global data symbol inside the DS arena. */
#define DS_GLOBAL(T, sym) (*DS_PTR(T, DS_ADDR(sym)))

#ifdef __cplusplus
}
#endif

#endif /* LSW2_DS_MEM_H */
