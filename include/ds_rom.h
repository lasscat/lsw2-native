/*
 * lsw2-native: Runtime .nds ROM Loader, Arena Staging & Backup Save Config (M4.2).
 *
 * Loads a user-supplied NDS ROM at runtime into the 32-bit virtual arena
 * (ARM9 image, ARM7 image, header copy, boot area, user settings, spinlocks)
 * while keeping all ROM assets and saves outside Git.
 */
#ifndef LSW2_DS_ROM_H
#define LSW2_DS_ROM_H

#include <stdbool.h>
#include "ds_types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct DsRomHeader {
    char title[13];        /* 12-byte ROM title + NUL */
    char game_code[5];     /* 4-byte game code (e.g. "AL7E") + NUL */
    char maker_code[3];    /* 2-byte maker code + NUL */
    u8   device_capacity;  /* header +0x14: chip size = 128 KiB << cap */
    u32  arm9_rom_offset;  /* +0x20 */
    u32  arm9_entry_addr;  /* +0x24 */
    u32  arm9_ram_addr;    /* +0x28 */
    u32  arm9_size;        /* +0x2C */
    u32  arm7_rom_offset;  /* +0x30 */
    u32  arm7_entry_addr;  /* +0x34 */
    u32  arm7_ram_addr;    /* +0x38 */
    u32  arm7_size;        /* +0x3C */
    u32  fnt_offset;       /* +0x40 */
    u32  fnt_size;         /* +0x44 */
    u32  fat_offset;       /* +0x48 */
    u32  fat_size;         /* +0x4C */
    u16  secure_crc;       /* +0x6C */
    u16  header_crc;       /* +0x15E */
} DsRomHeader;

/* Load a .nds ROM from a host file path or an in-memory buffer. Returns 1 on success, 0 on error. */
int  ds_rom_load_file(const char *path);
/* Check the desktop USA cartridge requirements, optionally making it active. */
int  ds_rom_load_usa_file(const char *path, bool activate);
int  ds_rom_load_memory(const u8 *data, u32 size);
void ds_rom_unload(void);

/* Query loaded ROM state. */
int                ds_rom_is_loaded(void);
const DsRomHeader *ds_rom_header(void);
const u8          *ds_rom_data(void);
u32                ds_rom_size(void);

/* Compute NDS Macronix cartridge chip ID matching melonDS 1.1 / lsw2port (e.g. 0x00001FC2 for 32 MiB). */
u32 ds_rom_chip_id(void);

/* Stage loaded ROM into g_ds_mem (ARM9 binary, ARM7 binary, 0x027FFE00 header copy,
 * 0x027FF800/0x027FFC00 boot area, 0x027FFC80 user settings, 0x027FFFB0 spinlock mask,
 * POSTFLG=1). Call before ds_boot_crt0_memory() / ds_boot_run(). Returns 1 on success. */
int  ds_rom_stage_arena(void);
void ds_rom_set_owner(const char *owner);

/* Cartridge backup save backend configuration (src/hle/ds_card.c). */
void      ds_card_reset(void);
void      ds_card_set_save_path(const char *path);
void      ds_card_set_save_dir(const char *dir_path); /* auto-derives <dir>/<GAME_CODE>.sav */
bool      ds_card_set_memory_save(const u8 *data, u32 size);
const u8 *ds_card_backup_data(u32 *out_size);

#ifdef __cplusplus
}
#endif

#endif /* LSW2_DS_ROM_H */
