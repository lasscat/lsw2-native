/* Converted from lsw2-cpp (func_0201cdb8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Manager1CDB8 to DS_VCALL */

/* Configuration block copied into a freshly created object. */
typedef struct Config {
    u8 pad[0x24];
    s32 f24;
    s32 f28;
    s32 f2c;
    s32 f30;
    s32 f34;
    s32 f38;
    u16 f3c;
    u16 f3e;
    u16 f40;
    u16 f42;
    u8 f44;
    u8 f45;} Config;

s32 func_0201cdb8(ds_ptr table, s32 key) {
    s32 slot = func_0201cf04(table, key);
    if (slot == 0xffff) {
        slot      = func_0201cf44(table);
        void *obj = func_0205e80c(0x1bc, 3, 4);
        if (obj != 0) {
            Config cfg;
            cfg.f24 = 0;
            cfg.f28 = 0;
            cfg.f2c = 0;
            cfg.f30 = 0x1000;
            cfg.f34 = 0x1000;
            cfg.f38 = 0x1000;
            cfg.f3c = 0;
            cfg.f3e = 0;
            cfg.f40 = 0;
            cfg.f44 = 1;
            cfg.f45 = 1;
            obj     = func_0200ff50(obj, 4, key, 0, &cfg);
        }
        table[slot] = (s32) obj;
        func_02001990(obj, 0);
        ds_ptr mgr = (ds_ptr)(DS_ADDR(data_021019f4) + DS_GLOBAL(s32, data_027e02a4) * 0x38);
        DS_VCALL(mgr, 0x0cu, void (*)(ds_ptr, ds_ptr), mgr, table[slot]);
    }
    return slot;
}
