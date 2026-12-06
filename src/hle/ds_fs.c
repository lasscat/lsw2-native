/*
 * lsw2-native: Pure C11 NitroFS (FS_*) HLE Against Runtime Loaded .nds ROM (M4.2).
 *
 * FSFile field offsets verified against USA ARM9 FS_SeekFile (0x020d2ccc) and
 * func_020d2898 (FS_InitFile):
 *   +0x00 link.prev (ds_ptr)
 *   +0x04 link.next (ds_ptr)
 *   +0x08 arc       (ds_ptr, non-zero DS_ADDR(fsi_arc_rom) when open)
 *   +0x0C stat      (u32, bit 0x10 = FS_FILE_STATUS_IS_FILE)
 *   +0x10 command   (u32, 0xE = invalid, 7 = open by ID, 0 = read)
 *   +0x14 error     (u32, 0 = FS_RESULT_SUCCESS, 1 = FS_RESULT_FAILURE)
 *   +0x18 queue.head (ds_ptr)
 *   +0x1C queue.tail (ds_ptr)
 *   +0x20 own_id    (u32)
 *   +0x24 top       (u32, ROM byte offset)
 *   +0x28 bottom    (u32, ROM byte offset)
 *   +0x2C pos       (u32, ROM byte offset)
 */
#include "ds_compat.h"
#include "ds_os.h"
#include "ds_rom.h"
#include "game_protos.h"

#include <string.h>

enum {
    FS_FILE_STAT_IS_FILE = 0x10u,
    FS_FILE_STAT_BUSY    = 0x20u,
    FS_CMD_READ          = 0u,
    FS_CMD_OPENFILEFAST  = 7u,
    FS_CMD_INVALID       = 0xEu,
    FS_RES_SUCCESS       = 0u,
    FS_RES_FAILURE       = 1u,
    FS_SEEK_SET_MODE     = 0,
    FS_SEEK_CUR_MODE     = 1,
    FS_SEEK_END_MODE     = 2
};

static u16 rd16_le(const u8 *p) {
    return (u16)p[0] | ((u16)p[1] << 8);
}

static u32 rd32_le(const u8 *p) {
    return (u32)p[0] | ((u32)p[1] << 8) | ((u32)p[2] << 16) | ((u32)p[3] << 24);
}

static char ascii_lower(char c) {
    if (c >= 'A' && c <= 'Z') {
        return (char)(c + ('a' - 'A'));
    }
    return c;
}

static int ascii_eq_nocase(const char *a, const u8 *b, u32 len) {
    for (u32 i = 0u; i < len; i++) {
        if (ascii_lower(a[i]) != ascii_lower((char)b[i])) {
            return 0;
        }
    }
    return 1;
}

void FS_Init(s32 dma_no) {
    if (DS_GLOBAL(u32, is_init) == 0u) {
        DS_GLOBAL(u32, is_init) = 1;
        DS_FIELD_W(s32, DS_ADDR(fsi_card_lock_id), 4u, dma_no);
        DS_GLOBAL(s32, fsi_card_lock_id) = func_020ccec8();
    }
}

u32 FS_TryLoadTable(ds_ptr buf, u32 size) {
    const DsRomHeader *hdr = ds_rom_header();
    if (!hdr) return 0u;

    /* FS_LoadArchiveTables allows 31 bytes for alignment, then holds FAT
     * followed by FNT in the aligned buffer. A size query performs no copy. */
    u32 need = (hdr->fat_size + hdr->fnt_size + 0x3Fu) & ~0x1Fu;
    if (buf == 0u || size < need) return need;

    ds_ptr fat = (buf + 0x1Fu) & ~0x1Fu;
    ds_ptr fnt = fat + hdr->fat_size;
    const u8 *rom = ds_rom_data();
    memcpy(DS_PTR(u8, fat), rom + hdr->fat_offset, hdr->fat_size);
    memcpy(DS_PTR(u8, fnt), rom + hdr->fnt_offset, hdr->fnt_size);
    ds_ptr archive = DS_ADDR(fsi_arc_rom);
    DS_FIELD_W(ds_ptr, archive, 0x2Cu, fat);
    DS_FIELD_W(ds_ptr, archive, 0x34u, fnt);
    DS_FIELD_W(ds_ptr, archive, 0x44u, buf);
    DS_FIELD_W(ds_ptr, archive, 0x50u, DS_ADDR(FSi_ReadMemoryCore));
    DS_FIELD_W(u32, archive, 0x1Cu, DS_FIELD_R(u32, archive, 0x1Cu) | 4u);
    return need;
}

void func_020d2898(ds_ptr file_va) {
    if (file_va == 0u) {
        return;
    }
    DS_FIELD_W(u32, file_va, 0x00u, 0u);
    DS_FIELD_W(u32, file_va, 0x04u, 0u);
    DS_FIELD_W(u32, file_va, 0x1Cu, 0u);
    DS_FIELD_W(u32, file_va, 0x18u, 0u);
    DS_FIELD_W(u32, file_va, 0x08u, 0u);
    DS_FIELD_W(u32, file_va, 0x10u, FS_CMD_INVALID);
    DS_FIELD_W(u32, file_va, 0x0Cu, 0u);
}

s32 FS_OpenFile(ds_ptr file_va, ds_ptr path_va) {
    if (!ds_rom_is_loaded() || file_va == 0u || path_va == 0u) {
        if (file_va != 0u) {
            DS_FIELD_W(u32, file_va, 0x14u, FS_RES_FAILURE);
        }
        return 0;
    }

    const DsRomHeader *hdr      = ds_rom_header();
    const u8          *rom      = ds_rom_data();
    u32                rom_size = ds_rom_size();
    const u8          *fnt      = rom + hdr->fnt_offset;
    const u8          *fat      = rom + hdr->fat_offset;

    if (hdr->fnt_size < 8u) {
        DS_FIELD_W(u32, file_va, 0x14u, FS_RES_FAILURE);
        return 0;
    }

    u16         num_dirs = rd16_le(fnt + 6u);
    const char *p        = DS_PTR(const char, path_va);

    /* Strip optional NitroFS archive prefix (e.g. "rom:/..."). */
    for (u32 i = 0u; i < 4u && p[i] != '\0' && p[i] != '/' && p[i] != '\\'; i++) {
        if (p[i] == ':') {
            p += i + 1u;
            break;
        }
    }

    u16 dir_id = 0xF000u;
    for (;;) {
        while (*p == '/' || *p == '\\') {
            p++;
        }
        if (*p == '\0') {
            DS_FIELD_W(u32, file_va, 0x14u, FS_RES_FAILURE);
            return 0;
        }

        const char *comp = p;
        while (*p != '\0' && *p != '/' && *p != '\\') {
            p++;
        }
        u32 comp_len = (u32)(p - comp);

        while (*p == '/' || *p == '\\') {
            p++;
        }
        int is_final = (*p == '\0');

        if (comp_len == 1u && comp[0] == '.') {
            continue;
        }
        if (comp_len == 2u && comp[0] == '.' && comp[1] == '.') {
            if (is_final) {
                DS_FIELD_W(u32, file_va, 0x14u, FS_RES_FAILURE);
                return 0;
            }
            if (dir_id > 0xF000u) {
                u32 idx = (u32)(dir_id - 0xF000u);
                if (idx >= (u32)num_dirs || (idx + 1u) * 8u > hdr->fnt_size) {
                    DS_FIELD_W(u32, file_va, 0x14u, FS_RES_FAILURE);
                    return 0;
                }
                dir_id = rd16_le(fnt + idx * 8u + 6u);
            }
            continue;
        }

        u32 dir_idx = (u32)(dir_id - 0xF000u);
        if (dir_id < 0xF000u || dir_idx >= (u32)num_dirs || (dir_idx + 1u) * 8u > hdr->fnt_size) {
            DS_FIELD_W(u32, file_va, 0x14u, FS_RES_FAILURE);
            return 0;
        }

        u32 sub_off     = rd32_le(fnt + dir_idx * 8u + 0u);
        u32 cur_file_id = (u32)rd16_le(fnt + dir_idx * 8u + 4u);
        int matched_dir = 0;

        while (sub_off < hdr->fnt_size) {
            u8 tag = fnt[sub_off++];
            if (tag == 0u) {
                break;
            }
            int is_dir = (tag & 0x80u) != 0u;
            u32 nlen   = (u32)(tag & 0x7Fu);
            if (nlen > hdr->fnt_size - sub_off) {
                break;
            }
            const u8 *entry_name = fnt + sub_off;
            sub_off += nlen;

            if (is_dir) {
                if (2u > hdr->fnt_size - sub_off) {
                    break;
                }
                u16 child_dir = rd16_le(fnt + sub_off);
                sub_off += 2u;
                if (!is_final && nlen == comp_len && ascii_eq_nocase(comp, entry_name, nlen)) {
                    dir_id      = child_dir;
                    matched_dir = 1;
                    break;
                }
            } else {
                u32 this_fid = cur_file_id++;
                if (is_final && nlen == comp_len && ascii_eq_nocase(comp, entry_name, nlen)) {
                    if (this_fid * 8u + 8u > hdr->fat_size) {
                        DS_FIELD_W(u32, file_va, 0x14u, FS_RES_FAILURE);
                        return 0;
                    }
                    u32 top    = rd32_le(fat + this_fid * 8u + 0u);
                    u32 bottom = rd32_le(fat + this_fid * 8u + 4u);
                    if (top > bottom || bottom > rom_size) {
                        DS_FIELD_W(u32, file_va, 0x14u, FS_RES_FAILURE);
                        return 0;
                    }

                    DS_FIELD_W(ds_ptr, file_va, 0x08u, DS_ADDR(fsi_arc_rom));
                    DS_FIELD_W(u32, file_va, 0x0Cu, FS_FILE_STAT_IS_FILE);
                    DS_FIELD_W(u32, file_va, 0x10u, FS_CMD_OPENFILEFAST);
                    DS_FIELD_W(u32, file_va, 0x14u, FS_RES_SUCCESS);
                    DS_FIELD_W(u32, file_va, 0x20u, this_fid);
                    DS_FIELD_W(u32, file_va, 0x24u, top);
                    DS_FIELD_W(u32, file_va, 0x28u, bottom);
                    DS_FIELD_W(u32, file_va, 0x2Cu, top);
                    return 1;
                }
            }
        }

        if (!matched_dir) {
            DS_FIELD_W(u32, file_va, 0x14u, FS_RES_FAILURE);
            return 0;
        }
    }
}

s32 FS_SeekFile(ds_ptr file_va, s32 offset, s32 origin) {
    if (file_va == 0u || DS_FIELD_R(ds_ptr, file_va, 0x08u) == 0u) {
        return 0;
    }
    u32 top    = DS_FIELD_R(u32, file_va, 0x24u);
    u32 bottom = DS_FIELD_R(u32, file_va, 0x28u);
    u32 pos    = DS_FIELD_R(u32, file_va, 0x2Cu);

    s64 target;
    switch (origin) {
    case FS_SEEK_SET_MODE:
        target = (s64)top + (s64)offset;
        break;
    case FS_SEEK_CUR_MODE:
        target = (s64)pos + (s64)offset;
        break;
    case FS_SEEK_END_MODE:
        target = (s64)bottom + (s64)offset;
        break;
    default:
        return 0;
    }

    if (target < (s64)top) {
        target = (s64)top;
    }
    if (target > (s64)bottom) {
        target = (s64)bottom;
    }

    DS_FIELD_W(u32, file_va, 0x2Cu, (u32)target);
    return 1;
}

s32 func_020d2cbc(ds_ptr file_va, ds_ptr dst_va, s32 len) {
    if (!ds_rom_is_loaded() || file_va == 0u || len < 0) {
        return -1;
    }
    if (DS_FIELD_R(ds_ptr, file_va, 0x08u) == 0u ||
        (DS_FIELD_R(u32, file_va, 0x0Cu) & FS_FILE_STAT_IS_FILE) == 0u) {
        return -1;
    }

    u32 pos      = DS_FIELD_R(u32, file_va, 0x2Cu);
    u32 bottom   = DS_FIELD_R(u32, file_va, 0x28u);
    u32 rom_size = ds_rom_size();
    u32 avail    = (pos < bottom) ? (bottom - pos) : 0u;
    u32 n        = ((u32)len < avail) ? (u32)len : avail;

    DS_FIELD_W(u32, file_va, 0x10u, FS_CMD_READ);
    DS_FIELD_W(ds_ptr, file_va, 0x30u, dst_va);
    DS_FIELD_W(s32, file_va, 0x34u, len);
    DS_FIELD_W(u32, file_va, 0x38u, n);

    if (n > 0u) {
        if (pos > rom_size || n > rom_size - pos) {
            DS_FIELD_W(u32, file_va, 0x14u, FS_RES_FAILURE);
            return -1;
        }
        memcpy(DS_PTR(u8, dst_va), ds_rom_data() + pos, (size_t)n);
    }

    DS_FIELD_W(u32, file_va, 0x2Cu, pos + n);
    DS_FIELD_W(u32, file_va, 0x14u, FS_RES_SUCCESS);
    if (n > 0u) {
        enum {
            CARD_FIXED_CYCLES        = 4750u,
            FS_READ_CPU_OVERHEAD_CYC = 3000u,
            CARD_CYCLES_PER_8_BYTES  = 59u
        };
        u32 fixed_cycles = CARD_FIXED_CYCLES;
        if (*DS_PTR(u32, 0x027FFC3Cu) != 0u) {
            fixed_cycles += FS_READ_CPU_OVERHEAD_CYC;
        }
        u64 cycles = (u64)fixed_cycles + ((u64)n * (u64)CARD_CYCLES_PER_8_BYTES) / 8ull;
        while (cycles > 0ull) {
            u32 step = (cycles > 0x10000000ull) ? 0x10000000u : (u32)cycles;
            ds_os_advance_clock(step);
            cycles -= step;
        }
    }
    return (s32)n;
}

s32 func_020d2bc0(ds_ptr file_va) {
    if (file_va == 0u) {
        return 0;
    }
    DS_FIELD_W(ds_ptr, file_va, 0x08u, 0u);
    DS_FIELD_W(u32, file_va, 0x10u, FS_CMD_INVALID);
    u32 stat = DS_FIELD_R(u32, file_va, 0x0Cu);
    DS_FIELD_W(u32, file_va, 0x0Cu, stat & ~(FS_FILE_STAT_IS_FILE | FS_FILE_STAT_BUSY));
    return 1;
}
