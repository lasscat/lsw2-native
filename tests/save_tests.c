#include "ds_compat.h"
#include "ds_host_file.h"
#include "ds_rom.h"
#include "game_protos.h"

#include <stdio.h>
#include <string.h>

#define CHECK(cond) do { \
    if (!(cond)) { \
        fprintf(stderr, "%s:%d: %s failed\n", __FILE__, __LINE__, #cond); \
        return 1; \
    } \
} while (0)

static bool check_file(const char *path, int expected) {
    unsigned char data[512];
    FILE *file = fopen(path, "rb");
    if (!file) return false;
    bool ok = fread(data, 1, sizeof data, file) == sizeof data && fgetc(file) == EOF;
    for (size_t i = 0; ok && i < sizeof data; i++) ok = data[i] == expected;
    return fclose(file) == 0 && ok;
}

int main(void) {
    const char *directory = "m6-save-tests/nested/saves";
    const char *save = "m6-save-tests/nested/saves/AL7E.sav";
    const char *explicit_path = "m6-save-tests/explicit/slot.sav";
    const char *fixture = "m6-save-tests/header-fixture.nds";
    u8 rom[0x1400] = {0};
    memcpy(rom + 0x0c, "AL7E", 4);
    rom[0x21] = 2;
    rom[0x25] = 8;
    rom[0x27] = 2;
    rom[0x2b] = 2;
    rom[0x2d] = 0x10;
    rom[0x31] = 0x12;
    rom[0x3d] = 1;
    rom[0x41] = 0x13;
    rom[0x44] = 8;
    rom[0x48] = 8;
    rom[0x49] = 0x13;
    rom[0x4c] = 8;
    CHECK(ds_host_write_atomic(fixture, rom, 0x200));
    CHECK(!ds_rom_load_usa_file(fixture, true));
    CHECK(ds_host_write_atomic(fixture, rom, sizeof rom));
    CHECK(ds_rom_load_usa_file(fixture, false) && !ds_rom_is_loaded());
    CHECK(ds_rom_load_usa_file(fixture, true));
    rom[0x0f] = 'P';
    CHECK(ds_host_write_atomic(fixture, rom, sizeof rom));
    CHECK(!ds_rom_load_usa_file(fixture, true));
    CHECK(strcmp(ds_rom_header()->game_code, "AL7E") == 0);
    CHECK(remove(fixture) == 0);
    ds_arena_init();
    ds_card_reset();
    ds_card_set_save_dir(directory);
    remove(save);
    CHECK(CARD_IdentifyBackup(0x901) == 1);

    const ds_ptr source = DS_MAIN_RAM_BASE;
    memset(DS_PTR(u8, source), 'A', 512);
    CHECK(CARDi_RequestStreamCommand(source, 0, 512, 0, 0, 0, 7, 0, 0) == 1);
    CHECK(check_file(save, 'A'));

    FILE *old = fopen(save, "rb");
    CHECK(old);
    memset(DS_PTR(u8, source), 'B', 512);
    CHECK(CARDi_RequestStreamCommand(source, 0, 512, 0, 0, 0, 8, 0, 0) == 1);
    CHECK(check_file(save, 'B'));
    CHECK(fseek(old, 511, SEEK_SET) == 0 && fgetc(old) == 'A');
    CHECK(fclose(old) == 0);

    /* Verify that both a failed replacement and a failed parent lookup
     * leave the existing save readable. */
    CHECK(!ds_host_write_atomic(directory, "bad", 3));
    CHECK(!ds_host_write_atomic("m6-save-tests/nested/saves/AL7E.sav/child", "bad", 3));
    CHECK(check_file(save, 'B'));
    ds_card_reset();
    ds_card_set_save_dir(directory);
    CHECK(CARD_IdentifyBackup(0x901) == 1);
    CHECK(ds_card_backup_data(NULL)[511] == 'B');
    ds_card_set_save_path(explicit_path);
    CHECK(CARDi_RequestStreamCommand(source, 0, 512, 0, 0, 0, 7, 0, 0) == 1);
    CHECK(check_file(explicit_path, 'B'));

    CHECK(remove(explicit_path) == 0);
    CHECK(remove(save) == 0);
    ds_card_reset();
    ds_rom_unload();
    ds_arena_shutdown();
    return 0;
}
