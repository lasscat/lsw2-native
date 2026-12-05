/*
 * lsw2-native: Milestone M4.2 Verification Suite.
 *
 * Verifies:
 *   1. Runtime .nds ROM loader (ds_rom_load_memory/file, validation, chip ID,
 *      ds_rom_stage_arena: ARM9/ARM7 images, 0x027FFE00 header copy, boot area,
 *      firmware user settings CRC-16, spinlock masks, POSTFLG).
 *   2. NitroFS HLE (FS_Init, FS_TryLoadTable, func_020d2898, FS_OpenFile with
 *      root/nested/prefix/../case-insensitive paths, FS_SeekFile SET/CUR/END
 *      clamping, func_020d2cbc reads, func_020d2bc0 close).
 *   3. Cartridge, spinlock ID & backup save HLE (func_020ccec8/func_020ccf20,
 *      MIi_LockCard/UnlockCard, CARDi_ReadRomID, CARD_SetPulledOutCallback,
 *      CARD_IdentifyBackup, CARD_IsAvailable, CARD_LockBackup/UnlockBackup,
 *      CARDi_RequestStreamCommand read/write/erase + file persistence + cb).
 *   4. Optional real USA ROM end-to-end boot (when LSW2_ROM is set):
 *      stages real ROM, runs ds_boot_run() with real BLZ decompression, ITCM/DTCM
 *      autoload, Main BSS zero, all 40 __sinit_* ctors to Checkpoint B1, and
 *      opens/reads real NitroFS "rom.bin" & "../Sound/SoundData.rom".
 */
#include "ds_boot.h"
#include "ds_compat.h"
#include "ds_fn_table.h"
#include "ds_rom.h"
#include "game_protos.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int g_asserts = 0;

#define CHECK(cond)                                                         \
    do {                                                                    \
        g_asserts++;                                                        \
        if (!(cond)) {                                                      \
            fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
            exit(1);                                                        \
        }                                                                   \
    } while (0)

static void wr16_le(u8 *p, u16 v) {
    p[0] = (u8)(v & 0xFFu);
    p[1] = (u8)((v >> 8) & 0xFFu);
}

static void wr32_le(u8 *p, u32 v) {
    p[0] = (u8)(v & 0xFFu);
    p[1] = (u8)((v >> 8) & 0xFFu);
    p[2] = (u8)((v >> 16) & 0xFFu);
    p[3] = (u8)((v >> 24) & 0xFFu);
}

static void build_synthetic_rom(u8 *rom, u32 size) {
    memset(rom, 0, size);

    memcpy(rom + 0x00u, "LEGOSW2", 7u);
    memcpy(rom + 0x0Cu, "AL7E", 4u);
    memcpy(rom + 0x10u, "64", 2u);
    rom[0x14u] = 0x08u; /* 128 KiB << 8 = 32 MiB */

    /* ARM9: off=0x400, ram=0x02000000, size=0x100 */
    wr32_le(rom + 0x20u, 0x400u);
    wr32_le(rom + 0x24u, 0x02000800u);
    wr32_le(rom + 0x28u, 0x02000000u);
    wr32_le(rom + 0x2Cu, 0x100u);

    /* ARM7: off=0x500, ram=0x02380000, size=0x40 */
    wr32_le(rom + 0x30u, 0x500u);
    wr32_le(rom + 0x34u, 0x02380000u);
    wr32_le(rom + 0x38u, 0x02380000u);
    wr32_le(rom + 0x3Cu, 0x40u);

    /* FNT off=0x600 size=0x31, FAT off=0x700 size=0x10 */
    wr32_le(rom + 0x40u, 0x600u);
    wr32_le(rom + 0x44u, 0x31u);
    wr32_le(rom + 0x48u, 0x700u);
    wr32_le(rom + 0x4Cu, 0x10u);

    wr16_le(rom + 0x6Cu, 0x1234u);
    wr16_le(rom + 0x15Eu, 0xABCDu);

    for (u32 i = 0u; i < 0x100u; i++) {
        rom[0x400u + i] = (u8)(0xA0u ^ i);
    }
    for (u32 i = 0u; i < 0x40u; i++) {
        rom[0x500u + i] = (u8)(0x70u + i);
    }

    /* FNT directory table: 0xF000 (root) and 0xF001 (Sound) */
    wr32_le(rom + 0x600u, 0x10u);
    wr16_le(rom + 0x604u, 0u);
    wr16_le(rom + 0x606u, 2u); /* num_dirs */

    wr32_le(rom + 0x608u, 0x22u);
    wr16_le(rom + 0x60Cu, 1u);
    wr16_le(rom + 0x60Eu, 0xF000u);

    /* Root subtable at 0x610 */
    rom[0x610u] = 7u;
    memcpy(rom + 0x611u, "rom.bin", 7u);
    rom[0x618u] = 0x85u; /* dir len=5 */
    memcpy(rom + 0x619u, "Sound", 5u);
    wr16_le(rom + 0x61Eu, 0xF001u);
    rom[0x620u] = 0u;

    /* Sound subtable at 0x622 */
    rom[0x622u] = 13u;
    memcpy(rom + 0x623u, "SoundData.rom", 13u);
    rom[0x630u] = 0u;

    /* FAT entries */
    wr32_le(rom + 0x700u, 0x1000u);
    wr32_le(rom + 0x704u, 0x1020u); /* rom.bin: 32 B */
    wr32_le(rom + 0x708u, 0x1200u);
    wr32_le(rom + 0x70Cu, 0x1218u); /* SoundData.rom: 24 B */

    for (u32 i = 0u; i < 32u; i++) {
        rom[0x1000u + i] = (u8)(0x10u + i);
    }
    for (u32 i = 0u; i < 24u; i++) {
        rom[0x1200u + i] = (u8)(0x80u + i);
    }
}

/* --------------------------------------------------------------------------
 * Test 1 & 2: Synthetic ROM Loader, Arena Staging & NitroFS (FS_*)
 * -------------------------------------------------------------------------- */
static void test_synthetic_rom_and_nitrofs(void) {
    ds_arena_reset();
    ds_rom_unload();
    ds_card_reset();
    ds_fn_table_register_runtime();

    u8 tiny[0x100];
    memset(tiny, 0, sizeof(tiny));
    CHECK(ds_rom_load_memory(tiny, sizeof(tiny)) == 0);
    CHECK(ds_rom_is_loaded() == 0);

    u8 rom[0x4000];
    build_synthetic_rom(rom, sizeof(rom));

    /* Corrupt arm9_size beyond ROM length -> must reject cleanly. */
    u8 bad_rom[0x4000];
    memcpy(bad_rom, rom, sizeof(rom));
    wr32_le(bad_rom + 0x2Cu, 0x10000u);
    CHECK(ds_rom_load_memory(bad_rom, sizeof(bad_rom)) == 0);
    CHECK(ds_rom_is_loaded() == 0);

    CHECK(ds_rom_load_memory(rom, sizeof(rom)) == 1);
    CHECK(ds_rom_is_loaded() == 1);
    CHECK(ds_rom_size() == sizeof(rom));
    const DsRomHeader *hdr = ds_rom_header();
    CHECK(hdr != NULL);
    CHECK(strcmp(hdr->title, "LEGOSW2") == 0);
    CHECK(strcmp(hdr->game_code, "AL7E") == 0);
    CHECK(strcmp(hdr->maker_code, "64") == 0);
    CHECK(ds_rom_chip_id() == 0x00001FC2u);

    CHECK(ds_rom_stage_arena() == 1);
    CHECK(*DS_PTR(u8, 0x02000000u) == 0xA0u);
    CHECK(*DS_PTR(u8, 0x020000FFu) == (0xA0u ^ 0xFFu));
    CHECK(*DS_PTR(u8, 0x02380000u) == 0x70u);
    CHECK(*DS_PTR(u8, 0x0238003Fu) == (0x70u + 0x3Fu));
    CHECK(memcmp(DS_PTR(u8, 0x027FFE00u), "LEGOSW2", 7u) == 0);
    CHECK(*DS_PTR(u32, 0x027FF800u) == 0x00001FC2u);
    CHECK(*DS_PTR(u32, 0x027FFC00u) == 0x00001FC2u);
    CHECK(*DS_PTR(u16, 0x027FFC08u) == 0xABCDu);
    CHECK(*DS_PTR(u16, 0x027FFC0Au) == 0x1234u);
    CHECK(*DS_PTR(u16, 0x027FFC40u) == 1u);
    CHECK(*DS_PTR(u8, 0x027FFC80u) == 5u);
    CHECK(*DS_PTR(u8, 0x027FFCE4u) == 0x31u);
    CHECK(*DS_PTR(u32, 0x027FFFB0u) == 0xFFFFFFFFu);
    CHECK(*DS_PTR(u32, 0x027FFFB4u) == 0xFFFFFFFFu);
    CHECK(DS_MMIO_R8(DS_REG_POSTFLG) == 1u);

    /* NitroFS HLE */
    FS_Init(3);
    const ds_ptr tbl_va = 0x02210000u;
    CHECK(FS_TryLoadTable(0, 0) == 0x80u);
    CHECK(FS_TryLoadTable(tbl_va + 1u, 0x80u) == 0x80u);
    CHECK(memcmp(DS_PTR(u8, tbl_va + 0x20u), rom + 0x700u, 0x10u) == 0);
    CHECK(memcmp(DS_PTR(u8, tbl_va + 0x30u), rom + 0x600u, 0x31u) == 0);

    const ds_ptr file_va = 0x02211000u;
    const ds_ptr path_va = 0x02211100u;
    const ds_ptr dst_va  = 0x02211200u;

    func_020d2898(file_va);
    CHECK(DS_FIELD_R(ds_ptr, file_va, 0x08u) == 0u);
    CHECK(DS_FIELD_R(u32, file_va, 0x10u) == 0xEu);

    /* Missing file fails cleanly */
    strcpy(DS_PTR(char, path_va), "missing.bin");
    CHECK(FS_OpenFile(file_va, path_va) == 0);
    CHECK(DS_FIELD_R(u32, file_va, 0x14u) == 1u);

    /* Open "rom.bin", seek, read, close */
    strcpy(DS_PTR(char, path_va), "rom.bin");
    CHECK(FS_OpenFile(file_va, path_va) == 1);
    CHECK(DS_FIELD_R(ds_ptr, file_va, 0x08u) == DS_ADDR(fsi_arc_rom));
    CHECK(DS_FIELD_R(u32, file_va, 0x24u) == 0x1000u);
    CHECK(DS_FIELD_R(u32, file_va, 0x28u) == 0x1020u);

    CHECK(FS_SeekFile(file_va, 8, 0) == 1);   /* SET +8 -> 0x1008 */
    CHECK(FS_SeekFile(file_va, 4, 1) == 1);   /* CUR +4 -> 0x100C */
    CHECK(func_020d2cbc(file_va, dst_va, 6) == 6);
    for (u32 i = 0u; i < 6u; i++) {
        CHECK(*DS_PTR(u8, dst_va + i) == (u8)(0x10u + 12u + i));
    }

    CHECK(FS_SeekFile(file_va, -5, 2) == 1);  /* END -5 -> 0x101B (5 bytes left) */
    CHECK(func_020d2cbc(file_va, dst_va, 16) == 5);
    CHECK(func_020d2cbc(file_va, dst_va, 16) == 0);
    CHECK(FS_SeekFile(file_va, -100, 0) == 1);
    CHECK(DS_FIELD_R(u32, file_va, 0x2Cu) == 0x1000u);
    CHECK(FS_SeekFile(file_va, 999, 0) == 1);
    CHECK(DS_FIELD_R(u32, file_va, 0x2Cu) == 0x1020u);
    CHECK(FS_SeekFile(file_va, 0, 99) == 0);

    CHECK(func_020d2bc0(file_va) == 1);
    CHECK(func_020d2cbc(file_va, dst_va, 4) == -1);

    /* Prefix, leading slash, "..", and case-insensitive lookup */
    strcpy(DS_PTR(char, path_va), "rom:/rom.bin");
    CHECK(FS_OpenFile(file_va, path_va) == 1);
    CHECK(func_020d2bc0(file_va) == 1);

    strcpy(DS_PTR(char, path_va), "../Sound/SoundData.rom");
    CHECK(FS_OpenFile(file_va, path_va) == 1);
    CHECK(DS_FIELD_R(u32, file_va, 0x24u) == 0x1200u);
    CHECK(DS_FIELD_R(u32, file_va, 0x28u) == 0x1218u);
    CHECK(func_020d2cbc(file_va, dst_va, 24) == 24);
    for (u32 i = 0u; i < 24u; i++) {
        CHECK(*DS_PTR(u8, dst_va + i) == (u8)(0x80u + i));
    }
    CHECK(func_020d2bc0(file_va) == 1);

    strcpy(DS_PTR(char, path_va), "/SOUND/sounddata.ROM");
    CHECK(FS_OpenFile(file_va, path_va) == 1);
    CHECK(func_020d2bc0(file_va) == 1);
}

/* --------------------------------------------------------------------------
 * Test 3: Spinlock IDs, Card ROM ID & Backup Save Persistence
 * -------------------------------------------------------------------------- */
static int    g_card_cb_calls = 0;
static ds_ptr g_card_cb_arg   = 0u;

static void mock_card_cb(ds_ptr arg) {
    g_card_cb_calls += 1;
    g_card_cb_arg = arg;
}

static void test_card_spinlock_and_backup(void) {
    const char *tmp_sav = "/tmp/lsw2_m4_2_test.sav";
    remove(tmp_sav);

    /* FS_Init owns ID 0x40. Exhaust the remaining pool and reacquire released IDs. */
    CHECK(DS_GLOBAL(s32, fsi_card_lock_id) == 0x40);
    for (int i = 1; i < 64; i++) {
        CHECK(func_020ccec8() == (0x40 + i));
    }
    CHECK(func_020ccec8() == -3);
    CHECK(func_020ccf20(0x55) == 0);
    CHECK(func_020ccec8() == 0x55);
    CHECK(func_020ccec8() == -3);
    CHECK(func_020ccf20(0x7Au) == 0);
    CHECK(func_020ccec8() == 0x7A);

    /* Card ROM lock, ID, pulled-out callback */
    CHECK(func_020ccf20(0x55) == 0);
    MIi_LockCard();
    CHECK(DS_FIELD_R(u16, DS_ADDR(mii_card_param), 4u) == 0x55u);
    CHECK(CARDi_ReadRomID() == 0x00001FC2u);
    MIi_UnlockCard();
    CARD_SetPulledOutCallback((s32)0x0205509Cu);
    CHECK(DS_FIELD_R(ds_ptr, DS_ADDR(CARDi_IsPulledOutFlag), 4u) == 0x0205509Cu);

    /* Backup save chip + persistence */
    ds_card_reset();
    ds_card_set_save_path(tmp_sav);
    CHECK(CARD_IsAvailable() == 0);
    CHECK(CARD_IdentifyBackup(0x901) == 1); /* 512 B EEPROM */
    CHECK(CARD_IsAvailable() == 1);

    u32       bak_sz = 0u;
    const u8 *bak    = ds_card_backup_data(&bak_sz);
    CHECK(bak != NULL && bak_sz == 0x200u);
    CHECK(bak[0] == 0xFFu && bak[511] == 0xFFu);

    const ds_ptr src_va = 0x02212000u;
    const ds_ptr dst_va = 0x02212100u;
    for (u32 i = 0u; i < 32u; i++) {
        *DS_PTR(u8, src_va + i) = (u8)(0xC0u + i);
    }

    const ds_ptr cb_va = 0x02091110u;
    ds_register_fn(cb_va, (void *)mock_card_cb);
    g_card_cb_calls = 0;
    g_card_cb_arg   = 0u;

    CHECK(func_020ccf20(0x7A) == 0);
    s32 lid = func_020ccec8();
    CARD_LockBackup(lid);
    CHECK(CARDi_RequestStreamCommand(0u, dst_va, 16u, 0, 0u, 0, 6u, 1u, 0u) == 1);
    for (u32 i = 0u; i < 16u; i++) {
        CHECK(*DS_PTR(u8, dst_va + i) == 0xFFu);
    }

    CHECK(CARDi_RequestStreamCommand(src_va, 0x40u, 32u, (s32)cb_va, 0x1234u, 0, 8u, 0xAu, 2u) == 1);
    CHECK(g_card_cb_calls == 1);
    CHECK(g_card_cb_arg == 0x1234u);
    CARD_UnlockBackup(lid);

    /* Reset backup in memory and re-identify -> must reload from tmp_sav. */
    ds_card_reset();
    ds_card_set_save_path(tmp_sav);
    CHECK(CARD_IdentifyBackup(0x901) == 1);
    memset(DS_PTR(u8, dst_va), 0, 32u);
    CHECK(CARDi_RequestStreamCommand(0x40u, dst_va, 32u, 0, 0u, 0, 6u, 1u, 0u) == 1);
    for (u32 i = 0u; i < 32u; i++) {
        CHECK(*DS_PTR(u8, dst_va + i) == (u8)(0xC0u + i));
    }

    /* Erase range & chip erase */
    CHECK(CARDi_RequestStreamCommand(0u, 0x40u, 16u, 0, 0u, 0, 10u, 0u, 0u) == 1);
    CHECK(CARDi_RequestStreamCommand(0x40u, dst_va, 32u, 0, 0u, 0, 6u, 1u, 0u) == 1);
    for (u32 i = 0u; i < 16u; i++) {
        CHECK(*DS_PTR(u8, dst_va + i) == 0xFFu);
        CHECK(*DS_PTR(u8, dst_va + 16u + i) == (u8)(0xD0u + i));
    }
    CHECK(CARDi_RequestStreamCommand(0u, 0u, 0u, 0, 0u, 0, 12u, 0u, 0u) == 1);
    bak = ds_card_backup_data(&bak_sz);
    CHECK(bak[0x55] == 0xFFu);

    ds_card_reset();
    remove(tmp_sav);
}

/* --------------------------------------------------------------------------
 * Test 4: Optional Real USA ROM End-to-End Boot (Checkpoint B0/B1 + NitroFS)
 * -------------------------------------------------------------------------- */
static int            g_real_b0 = 0;
static int            g_real_b1 = 0;
static DsBootCpuState g_real_b1_cpu;

static void real_b0(const DsBootCpuState *cpu) {
    DS_UNUSED(cpu);
    g_real_b0 += 1;
}

static void real_b1(const DsBootCpuState *cpu) {
    g_real_b1 += 1;
    g_real_b1_cpu = *cpu;
}

static void test_optional_real_usa_rom(void) {
    const char *rom_path = getenv("LSW2_ROM");
    if (rom_path == NULL || rom_path[0] == '\0') {
        return;
    }

    ds_arena_reset();
    ds_rom_unload();
    ds_card_reset();
    g_real_b0             = 0;
    g_real_b1             = 0;

    CHECK(ds_rom_load_file(rom_path) == 1);
    const DsRomHeader *hdr = ds_rom_header();
    CHECK(hdr != NULL);
    CHECK(strcmp(hdr->game_code, "AL7E") == 0);
    CHECK(ds_rom_chip_id() == 0x00001FC2u);

    ds_fn_table_register_runtime();
    ds_fn_table_register_ctors();
    CHECK(ds_rom_stage_arena() == 1);

    DsBootHooks hooks;
    memset(&hooks, 0, sizeof(hooks));
    hooks.on_autoload_callback = AutoloadCallback;
    hooks.on_b0_checkpoint     = real_b0;
    hooks.on_sdk_init          = func_020c96f8;
    hooks.on_b1_checkpoint     = real_b1;

    CHECK(ds_boot_run(&hooks) == DS_BOOT_OK);
    CHECK(g_real_b0 == 1);
    CHECK(g_real_b1 == 1);
    CHECK(g_real_b1_cpu.sp_sys == DS_BOOT_SP_SYS_AT_MAIN);
    CHECK(g_real_b1_cpu.lr == DS_BOOT_MAIN_RETURN_LR);

    /* Verify ITCM autoloaded (0x01ff8000 non-zero), Main BSS zeroed, and ctors ran. */
    CHECK(*DS_PTR(u32, DS_ITCM_BASE) != 0u);
    CHECK(DS_GLOBAL(s32, data_020fdd60) == (s32)(4096.0 * 0.6));
    CHECK(DS_GLOBAL(s32, data_02101b70) == 0x1000);

    u32    dtor_count = 0u;
    ds_ptr cur        = DS_GLOBAL(ds_ptr, __global_destructor_chain);
    while (cur != 0u) {
        cur = DS_FIELD_R(ds_ptr, cur, 0u);
        dtor_count += 1u;
        CHECK(dtor_count <= 32u);
    }
    CHECK(dtor_count == 21u);

    /* Real NitroFS file lookups & reads matching base.nds FAT/FNT. */
    FS_Init(3);
    const ds_ptr file_va = DS_ADDR(data_027e0340);
    const ds_ptr buf_va  = 0x02280000u;

    func_020d2898(file_va);
    CHECK(FS_OpenFile(file_va, DS_ADDR(data_020fe554)) == 1); /* "rom.bin" */
    u32 rom_bin_size = DS_FIELD_R(u32, file_va, 0x28u) - DS_FIELD_R(u32, file_va, 0x24u);
    CHECK(rom_bin_size == 0x0117C1F0u);
    CHECK(func_020d2cbc(file_va, buf_va, 16) == 16);
    CHECK(func_020d2bc0(file_va) == 1);

    func_020d2898(file_va);
    CHECK(FS_OpenFile(file_va, DS_ADDR(data_021009e8)) == 1); /* "../Sound/SoundData.rom" */
    u32 snd_size = DS_FIELD_R(u32, file_va, 0x28u) - DS_FIELD_R(u32, file_va, 0x24u);
    CHECK(snd_size == 0x003756A0u);
    CHECK(func_020d2cbc(file_va, buf_va, 16) == 16);
    CHECK(func_020d2bc0(file_va) == 1);

    printf("[m4_2_tests] real USA ROM (%s) B0/B1 + NitroFS PASS\n", hdr->game_code);
}

int main(void) {
    ds_arena_init();
    test_synthetic_rom_and_nitrofs();
    test_card_spinlock_and_backup();
    test_optional_real_usa_rom();
    ds_card_reset();
    ds_rom_unload();
    ds_arena_shutdown();
    printf("[m4_2_tests] PASS (%d assertions)\n", g_asserts);
    return 0;
}
