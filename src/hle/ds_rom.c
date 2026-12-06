/*
 * lsw2-native: Pure C11 Runtime .nds ROM Loader & Arena Staging (M4.2).
 */
#include "ds_rom.h"
#include "ds_compat.h"
#include "game_protos.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static u8         *g_rom_buf    = NULL;
static u32         g_rom_size   = 0u;
static int         g_rom_loaded = 0;
static DsRomHeader g_rom_hdr;
static char        g_rom_owner[11] = "Player";

static u16 rd16_le(const u8 *p) {
    return (u16)p[0] | ((u16)p[1] << 8);
}

static u32 rd32_le(const u8 *p) {
    return (u32)p[0] | ((u32)p[1] << 8) | ((u32)p[2] << 16) | ((u32)p[3] << 24);
}

static int parse_and_validate_header(const u8 *data, u32 size, DsRomHeader *out) {
    if (data == NULL || out == NULL || size < 0x200u) {
        return 0;
    }

    DsRomHeader hdr;
    memset(&hdr, 0, sizeof(hdr));
    memcpy(hdr.title, data + 0x00u, 12u);
    memcpy(hdr.game_code, data + 0x0Cu, 4u);
    memcpy(hdr.maker_code, data + 0x10u, 2u);
    hdr.device_capacity = data[0x14u];

    hdr.arm9_rom_offset = rd32_le(data + 0x20u);
    hdr.arm9_entry_addr = rd32_le(data + 0x24u);
    hdr.arm9_ram_addr   = rd32_le(data + 0x28u);
    hdr.arm9_size       = rd32_le(data + 0x2Cu);

    hdr.arm7_rom_offset = rd32_le(data + 0x30u);
    hdr.arm7_entry_addr = rd32_le(data + 0x34u);
    hdr.arm7_ram_addr   = rd32_le(data + 0x38u);
    hdr.arm7_size       = rd32_le(data + 0x3Cu);

    hdr.fnt_offset = rd32_le(data + 0x40u);
    hdr.fnt_size   = rd32_le(data + 0x44u);
    hdr.fat_offset = rd32_le(data + 0x48u);
    hdr.fat_size   = rd32_le(data + 0x4Cu);

    hdr.secure_crc = rd16_le(data + 0x6Cu);
    hdr.header_crc = rd16_le(data + 0x15Eu);

    if (hdr.arm9_rom_offset > size || hdr.arm9_size > size - hdr.arm9_rom_offset) {
        return 0;
    }
    if (hdr.arm9_ram_addr < DS_MAIN_RAM_BASE) {
        return 0;
    }
    u32 arm9_ram_off = hdr.arm9_ram_addr - DS_MAIN_RAM_BASE;
    if (arm9_ram_off > DS_MAIN_RAM_SIZE || hdr.arm9_size > DS_MAIN_RAM_SIZE - arm9_ram_off) {
        return 0;
    }
    if (hdr.fnt_offset > size || hdr.fnt_size > size - hdr.fnt_offset) {
        return 0;
    }
    if (hdr.fat_offset > size || hdr.fat_size > size - hdr.fat_offset) {
        return 0;
    }

    *out = hdr;
    return 1;
}

void ds_rom_unload(void) {
    free(g_rom_buf);
    g_rom_buf    = NULL;
    g_rom_size   = 0u;
    g_rom_loaded = 0;
    memset(&g_rom_hdr, 0, sizeof(g_rom_hdr));
    memcpy(g_rom_owner, "Player", 7u);
}

int ds_rom_load_memory(const u8 *data, u32 size) {
    DsRomHeader hdr;
    if (!parse_and_validate_header(data, size, &hdr)) {
        return 0;
    }

    u8 *buf = (u8 *)malloc((size_t)size);
    if (buf == NULL) {
        return 0;
    }
    memcpy(buf, data, (size_t)size);

    ds_rom_unload();
    g_rom_buf    = buf;
    g_rom_size   = size;
    g_rom_hdr    = hdr;
    g_rom_loaded = 1;
    return 1;
}

static bool valid_usa_cartridge(const DsRomHeader *header, u32 size) {
    return strcmp(header->game_code, "AL7E") == 0 &&
           header->arm9_entry_addr == 0x02000800u && header->arm9_ram_addr == DS_MAIN_RAM_BASE &&
           header->arm9_rom_offset >= 0x200u && header->arm9_size > 0x800u &&
           header->arm7_rom_offset >= 0x200u && header->arm7_rom_offset <= size &&
           header->arm7_size && header->arm7_size <= size - header->arm7_rom_offset &&
           header->fnt_offset >= 0x200u && header->fnt_size >= 8u &&
           header->fat_offset >= 0x200u && header->fat_size >= 8u;
}

static int load_rom_file(const char *path, bool usa_only, bool activate) {
    enum {
        MAX_ROM_BYTES = 256u * 1024u * 1024u
    };
    if (path == NULL || path[0] == '\0') {
        return 0;
    }

    FILE *fp = fopen(path, "rb");
    if (fp == NULL) {
        return 0;
    }
    if (fseek(fp, 0, SEEK_END) != 0) {
        fclose(fp);
        return 0;
    }
    long file_len = ftell(fp);
    if (file_len < 0x200l || file_len > (long)MAX_ROM_BYTES) {
        fclose(fp);
        return 0;
    }
    if (fseek(fp, 0, SEEK_SET) != 0) {
        fclose(fp);
        return 0;
    }

    u32 size = (u32)file_len;
    u8 *buf  = (u8 *)malloc((size_t)size);
    if (buf == NULL) {
        fclose(fp);
        return 0;
    }
    size_t got = fread(buf, 1u, (size_t)size, fp);
    fclose(fp);
    if (got != (size_t)size) {
        free(buf);
        return 0;
    }

    DsRomHeader hdr;
    if (!parse_and_validate_header(buf, size, &hdr) ||
        (usa_only && !valid_usa_cartridge(&hdr, size))) {
        free(buf);
        return 0;
    }
    if (!activate) {
        free(buf);
        return 1;
    }

    ds_rom_unload();
    g_rom_buf    = buf;
    g_rom_size   = size;
    g_rom_hdr    = hdr;
    g_rom_loaded = 1;
    return 1;
}

int ds_rom_load_file(const char *path) {
    return load_rom_file(path, false, true);
}

int ds_rom_load_usa_file(const char *path, bool activate) {
    return load_rom_file(path, true, activate);
}

int ds_rom_is_loaded(void) {
    return g_rom_loaded;
}

const DsRomHeader *ds_rom_header(void) {
    return g_rom_loaded ? &g_rom_hdr : NULL;
}

const u8 *ds_rom_data(void) {
    return g_rom_loaded ? g_rom_buf : NULL;
}

u32 ds_rom_size(void) {
    return g_rom_loaded ? g_rom_size : 0u;
}

u32 ds_rom_chip_id(void) {
    if (!g_rom_loaded || g_rom_size <= 0x14u) {
        return 0xC2u;
    }
    u32 cap = (u32)g_rom_buf[0x14u];
    u32 mb  = (cap < 15u) ? ((0x20000u << cap) >> 20) : 0u;
    return 0xC2u | (((mb != 0u ? (mb - 1u) : 0u) & 0xFFu) << 8);
}

static void stage_user_settings(void) {
    static const u8 k_calib[12] = {
        0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u,
        0xF0u, 0x0Fu, 0xF0u, 0x0Bu, 0xFFu, 0xBFu
    };
    static const u8 k_mac[6] = { 0x00u, 0x09u, 0xBFu, 0x11u, 0x22u, 0x33u };
    const char *owner = (g_rom_owner[0] != '\0') ? g_rom_owner : "Player";

    u8 *u = DS_PTR(u8, 0x027FFC80u);
    memset(u, 0, 0x80u);
    u[0x00u] = 5u; /* version */
    u[0x02u] = 0u; /* favorite color */
    u[0x03u] = 1u; /* birth month */
    u[0x04u] = 1u; /* birth day */

    u32 n = 0u;
    while (owner[n] != '\0' && n < 10u) {
        u[0x06u + 2u * n] = (u8)owner[n];
        n++;
    }
    u[0x1Au] = (u8)n;
    memcpy(u + 0x58u, k_calib, sizeof(k_calib));
    u[0x64u] = 0x31u; /* English + settings flags */

    u32 crc = 0xFFFFu;
    for (u32 i = 0u; i < 0x70u; i++) {
        crc ^= (u32)u[i];
        for (int k = 0; k < 8; k++) {
            crc = (crc & 1u) ? ((crc >> 1) ^ 0xA001u) : (crc >> 1);
        }
    }
    u[0x72u] = (u8)crc;
    u[0x73u] = (u8)(crc >> 8);

    memcpy(u + 0x74u, k_mac, sizeof(k_mac));
    u[0x7Au] = 0x41u;
    u[0x7Bu] = 0x10u;
}

void ds_rom_set_owner(const char *owner) {
    u32 n = 0u;
    memset(g_rom_owner, 0, sizeof(g_rom_owner));
    if (owner != NULL) {
        while (owner[n] != '\0' && n < 10u) {
            g_rom_owner[n] = owner[n];
            n++;
        }
    }
    if (g_rom_loaded) {
        stage_user_settings();
    }
}

int ds_rom_stage_arena(void) {
    if (!g_rom_loaded) {
        return 0;
    }

    ds_arena_init();

    /* 1. Load ARM9 image into Main RAM. */
    memcpy(DS_PTR(u8, g_rom_hdr.arm9_ram_addr),
           g_rom_buf + g_rom_hdr.arm9_rom_offset,
           (size_t)g_rom_hdr.arm9_size);

    /* 2. Copy ROM header to 0x027FFE00 (NitroSDK FS/CARD) and 0x027FFA80 (firmware copy). */
    memcpy(DS_PTR(u8, 0x027FFE00u), g_rom_buf, 0x170u);
    memcpy(DS_PTR(u8, 0x027FFA80u), g_rom_buf, 0x160u);

    /* 3. Load ARM7 image if mapped within Main RAM (matches NDS loader / lsw2port). */
    if (g_rom_hdr.arm7_size > 0u &&
        g_rom_hdr.arm7_ram_addr >= DS_MAIN_RAM_BASE &&
        g_rom_hdr.arm7_rom_offset <= g_rom_size &&
        g_rom_hdr.arm7_size <= g_rom_size - g_rom_hdr.arm7_rom_offset) {
        u32 arm7_ram_off = g_rom_hdr.arm7_ram_addr - DS_MAIN_RAM_BASE;
        if (arm7_ram_off <= DS_MAIN_RAM_SIZE &&
            g_rom_hdr.arm7_size <= DS_MAIN_RAM_SIZE - arm7_ram_off) {
            memcpy(DS_PTR(u8, g_rom_hdr.arm7_ram_addr),
                   g_rom_buf + g_rom_hdr.arm7_rom_offset,
                   (size_t)g_rom_hdr.arm7_size);
        }
    }

    /* 4. Populate NDS boot area (0x027FF800 / 0x027FFC00), empty GBA slot, spinlocks & POSTFLG. */
    static const u32 k_copies[2]    = { 0x027FF800u, 0x027FFC00u };
    static const u8  k_no_cart[12]  = {
        0xFFu, 0xFFu, 0xFFu, 0xFFu, 0xFFu, 0x00u,
        0xFFu, 0xFFu, 0xFFu, 0xFFu, 0xFFu, 0xFFu
    };
    u32 id = ds_rom_chip_id();
    for (u32 i = 0u; i < 2u; i++) {
        *DS_PTR(u32, k_copies[i] + 0x00u) = id;
        *DS_PTR(u32, k_copies[i] + 0x04u) = id;
        *DS_PTR(u16, k_copies[i] + 0x08u) = g_rom_hdr.header_crc;
        *DS_PTR(u16, k_copies[i] + 0x0Au) = g_rom_hdr.secure_crc;
    }
    *DS_PTR(u16, 0x027FF850u) = 0x5835u;
    *DS_PTR(u16, 0x027FFC10u) = 0x5835u;
    memcpy(DS_PTR(u8, 0x027FFC30u), k_no_cart, sizeof(k_no_cart));
    *DS_PTR(u32, 0x027FFC3Cu) = 0u;
    *DS_PTR(u16, 0x027FFC40u) = 1u; /* OS_BOOTTYPE_ROM */
    *DS_PTR(u32, 0x027FF868u) = 0x0001FE00u;

    stage_user_settings();

    *DS_PTR(u32, 0x027FFF8Cu) = 0xFFFFFFFFu; /* ARM7 modules ready */
    *DS_PTR(u32, 0x027FFFB0u) = 0xFFFFFFFFu; /* OS_GetLockID bitmask 0x40..0x5F */
    *DS_PTR(u32, 0x027FFFB4u) = 0xFFFFFFFFu; /* OS_GetLockID bitmask 0x60..0x7F */
    DS_MMIO_W8(DS_REG_POSTFLG, 1u);

    return 1;
}
