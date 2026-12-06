/*
 * lsw2-native: Pure C11 Cartridge, Spinlock ID & Backup Save HLE (M4.2).
 */
#include "ds_compat.h"
#include "ds_rom.h"
#include "ds_host_file.h"
#include "game_protos.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum {
    DS_SPINLOCK_WORD0 = 0x027FFFB0u,
    DS_SPINLOCK_WORD1 = 0x027FFFB4u,
    DS_OS_LOCK_ERR    = -3
};

static u8    *g_backup_buf        = NULL;
static u32    g_backup_size       = 0u;
static s32    g_backup_type       = 0;
static int    g_backup_identified = 0;
static int    g_backup_lock_depth = 0;
static s32    g_backup_lock_id    = 0;
static int    g_card_lock_depth   = 0;
static ds_ptr g_pulled_out_cb     = 0u;
static char  *g_save_path;
static u8    *g_mem_save_buf;
static u32    g_mem_save_size;
static bool   g_mem_save_enabled;

/* --------------------------------------------------------------------------
 * Spinlock IDs (OS_GetLockID / OS_ReleaseLockID @ 0x027FFFB0)
 * -------------------------------------------------------------------------- */

static u32 count_leading_zeros_u32(u32 x) {
    u32 n = 0u;
    while ((x & 0x80000000u) == 0u) {
        n++;
        x <<= 1;
    }
    return n;
}

s32 func_020ccec8(void) {
    u32 w0 = *DS_PTR(u32, DS_SPINLOCK_WORD0);
    if (w0 != 0u) {
        u32 lz = count_leading_zeros_u32(w0);
        *DS_PTR(u32, DS_SPINLOCK_WORD0) = w0 & ~(0x80000000u >> lz);
        return (s32)(0x40u + lz);
    }
    u32 w1 = *DS_PTR(u32, DS_SPINLOCK_WORD1);
    if (w1 != 0u) {
        u32 lz = count_leading_zeros_u32(w1);
        *DS_PTR(u32, DS_SPINLOCK_WORD1) = w1 & ~(0x80000000u >> lz);
        return (s32)(0x60u + lz);
    }
    return DS_OS_LOCK_ERR;
}

s32 func_020ccf20(s32 lock_id) {
    if (lock_id >= 0x40 && lock_id < 0x60) {
        u32 bit = 0x80000000u >> (u32)(lock_id - 0x40);
        *DS_PTR(u32, DS_SPINLOCK_WORD0) |= bit;
        return 0;
    }
    if (lock_id >= 0x60 && lock_id < 0x80) {
        u32 bit = 0x80000000u >> (u32)(lock_id - 0x60);
        *DS_PTR(u32, DS_SPINLOCK_WORD1) |= bit;
        return 0;
    }
    return -1;
}

/* --------------------------------------------------------------------------
 * Card ROM Lock & ID
 * -------------------------------------------------------------------------- */

void MIi_LockCard(void) {
    ds_ptr params = DS_ADDR(mii_card_param);
    if (DS_FIELD_R(u32, params, 0u) == 0u) {
        u16 id = (u16)func_020ccec8();
        DS_FIELD_W(u32, params, 0u, 1u);
        DS_FIELD_W(u16, params, 4u, id);
    }
    g_card_lock_depth++;
}

void MIi_UnlockCard(void) {
    if (g_card_lock_depth > 0) {
        g_card_lock_depth--;
    }
}

u32 CARDi_ReadRomID(void) {
    return ds_rom_chip_id();
}

void CARD_SetPulledOutCallback(s32 cb_va) {
    g_pulled_out_cb = (ds_ptr)cb_va;
    DS_FIELD_W(ds_ptr, DS_ADDR(CARDi_IsPulledOutFlag), 4u, g_pulled_out_cb);
}

/* --------------------------------------------------------------------------
 * Save File Persistence & Backup Chip HLE
 * -------------------------------------------------------------------------- */

static char  *g_save_dir;

static char *resolve_save_path(void) {
    if (!g_save_dir) return NULL;
    const DsRomHeader *hdr = ds_rom_header();
    const char *code = hdr && hdr->game_code[0] ? hdr->game_code : "LSW2";
    char name[9];
    snprintf(name, sizeof name, "%.4s.sav", code);
    return ds_host_join_path(g_save_dir, name);
}

static void flush_save_file(void) {
    if (g_mem_save_enabled || g_backup_buf == NULL || g_backup_size == 0u) {
        return;
    }
    char *derived = g_save_path ? NULL : resolve_save_path();
    const char *path = g_save_path ? g_save_path : derived;
    if (path && !ds_host_write_atomic(path, g_backup_buf, g_backup_size)) {
        fprintf(stderr, "lsw2-native: could not write save '%s'\n", path);
    }
    free(derived);
}

static void load_save_file(void) {
    if (g_backup_buf == NULL || g_backup_size == 0u) {
        return;
    }
    if (g_mem_save_enabled) {
        if (g_mem_save_buf != NULL && g_mem_save_size > 0u) {
            u32 copy_size = g_mem_save_size < g_backup_size ? g_mem_save_size : g_backup_size;
            memcpy(g_backup_buf, g_mem_save_buf, (size_t)copy_size);
        }
        return;
    }
    char *derived = g_save_path ? NULL : resolve_save_path();
    const char *path = g_save_path ? g_save_path : derived;
    FILE *fp = path ? fopen(path, "rb") : NULL;
    if (fp != NULL) {
        (void)fread(g_backup_buf, 1u, (size_t)g_backup_size, fp);
        fclose(fp);
    }
    free(derived);
}

void ds_card_reset(void) {
    free(g_backup_buf);
    g_backup_buf        = NULL;
    g_backup_size       = 0u;
    g_backup_type       = 0;
    g_backup_identified = 0;
    g_backup_lock_depth = 0;
    g_backup_lock_id    = 0;
    g_card_lock_depth   = 0;
    g_pulled_out_cb     = 0u;
    free(g_mem_save_buf);
    g_mem_save_buf      = NULL;
    g_mem_save_size     = 0u;
    g_mem_save_enabled  = false;
    ds_card_set_save_path(NULL);
    ds_card_set_save_dir(NULL);
}

bool ds_card_set_memory_save(const u8 *data, u32 size) {
    u8 *copy = NULL;
    if (data != NULL && size > 0u) {
        copy = (u8 *)malloc((size_t)size);
        if (!copy) {
            return false;
        }
        memcpy(copy, data, (size_t)size);
    }
    free(g_mem_save_buf);
    g_mem_save_buf     = copy;
    g_mem_save_size    = copy ? size : 0u;
    g_mem_save_enabled = true;
    return true;
}

static void set_path(char **slot, const char *path) {
    char *copy = NULL;
    if (path && *path) {
        size_t size = strlen(path) + 1;
        copy = malloc(size);
        if (!copy) {
            fprintf(stderr, "lsw2-native: could not store save path '%s'\n", path);
            return;
        }
        memcpy(copy, path, size);
    }
    free(*slot);
    *slot = copy;
}

void ds_card_set_save_path(const char *path) {
    set_path(&g_save_path, path);
}

void ds_card_set_save_dir(const char *dir_path) {
    set_path(&g_save_dir, dir_path);
}

const u8 *ds_card_backup_data(u32 *out_size) {
    if (out_size != NULL) {
        *out_size = g_backup_size;
    }
    return g_backup_buf;
}

static int valid_backup_geometry(u32 dev, u32 size) {
    if (dev == 1u) {
        return (size == 0x200u || size == 0x2000u || size == 0x10000u);
    }
    if (dev == 2u) {
        return (size == 0x40000u || size == 0x80000u || size == 0x100000u || size == 0x200000u);
    }
    if (dev == 3u) {
        return (size == 0x2000u || size == 0x8000u);
    }
    return 0;
}

s32 CARD_IdentifyBackup(s32 type) {
    if (type == 0) {
        g_backup_type       = 0;
        g_backup_identified = 0;
        DS_FIELD_W(u32, DS_ADDR(cardi_common), 0x114u, 0u);
        return 0;
    }

    u32 shift = ((u32)type >> 8) & 0xFFu;
    u32 dev   = (u32)type & 0xFFu;
    if (shift >= 24u) {
        return 0;
    }
    u32 size = 1u << shift;
    if (!valid_backup_geometry(dev, size)) {
        return 0;
    }

    u8 *buf = (u8 *)malloc((size_t)size);
    if (buf == NULL) {
        return 0;
    }
    memset(buf, 0xFF, (size_t)size);

    free(g_backup_buf);
    g_backup_buf        = buf;
    g_backup_size       = size;
    g_backup_type       = type;
    g_backup_identified = 1;

    load_save_file();
    DS_FIELD_W(u32, DS_ADDR(cardi_common), 0x114u, 1u);
    return 1;
}

s32 CARD_IsAvailable(void) {
    return (g_backup_identified || DS_FIELD_R(u32, DS_ADDR(cardi_common), 0x114u) != 0u) ? 1 : 0;
}

void CARD_LockBackup(s32 lock_id) {
    g_backup_lock_id = lock_id;
    g_backup_lock_depth++;
}

void CARD_UnlockBackup(s32 lock_id) {
    DS_UNUSED(lock_id);
    if (g_backup_lock_depth > 0) {
        g_backup_lock_depth--;
    }
}

s32 CARDi_RequestStreamCommand(ds_ptr src, ds_ptr dst, u32 size, s32 callback, ds_ptr cb_arg,
                               s32 is_async, u32 command, u32 command_arg, u32 mode) {
    DS_UNUSED(is_async);
    DS_UNUSED(command_arg);
    DS_UNUSED(mode);

    if (g_backup_buf == NULL || g_backup_size == 0u) {
        return 0;
    }

    switch (command) {
    case 6u: /* CARD_REQ_READ_BACKUP */
        if (src > g_backup_size || size > g_backup_size - src) {
            return 0;
        }
        if (size > 0u) {
            memcpy(DS_PTR(u8, dst), g_backup_buf + src, (size_t)size);
        }
        break;
    case 7u: /* CARD_REQ_WRITE_BACKUP */
    case 8u: /* CARD_REQ_VERIFY_BACKUP / write-verify */
        if (dst > g_backup_size || size > g_backup_size - dst) {
            return 0;
        }
        if (size > 0u) {
            memcpy(g_backup_buf + dst, DS_PTR(const u8, src), (size_t)size);
            flush_save_file();
        }
        break;
    case 10u: /* CARD_REQ_ERASE_SECTOR_BACKUP */
    case 11u: /* CARD_REQ_ERASE_SUBSECTOR_BACKUP */
        if (dst > g_backup_size || size > g_backup_size - dst) {
            return 0;
        }
        if (size > 0u) {
            memset(g_backup_buf + dst, 0xFF, (size_t)size);
            flush_save_file();
        }
        break;
    case 12u: /* CARD_REQ_ERASE_CHIP_BACKUP */
        memset(g_backup_buf, 0xFF, (size_t)g_backup_size);
        flush_save_file();
        break;
    default:
        break;
    }

    if (callback != 0) {
        DS_ICALL((ds_ptr)callback, void (*)(ds_ptr), cb_arg);
    }
    return 1;
}
