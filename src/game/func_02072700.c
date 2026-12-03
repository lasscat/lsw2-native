/* Converted from lsw2-cpp (func_02072700) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Manager72700 to DS_VCALL */

// Callback table reached through the global link.
typedef struct Callback72700 {
    void *(*fn)(void *, int); // 0x00} Callback72700;

typedef struct Link72700 {
    ds_ptr cb; // 0x00} Link72700;

class Obj72700 {
public:
    u8 pad00[0x2c];
    u32 f2c; // 0x2c
    u8 pad30[0x3];
    u8 f30; // 0x30
};

void func_02072700(ds_ptr self) {
    if (DS_FIELD_R(u8, self, 0x30) == 0) {
        if (DS_GLOBAL(ds_ptr, data_0210b348)->unknown10(5, DS_FIELD_R(u32, self, 0x2c), 1) != 0) {
            DS_FIELD_W(u8, self, 0x30, 1);
            return;
        }
        func_02072cd0();
        func_0205ecc4(DS_ADDR(data_02102900), 38, 1, 0, 1, 0);
        return;
    }
    Link72700 *link = DS_GLOBAL(ds_ptr, data_021092f4);
    void *result    = link->cb->fn(link, 0);
    if (DS_FIELD_R(u16, result, 0x66) & 1) {
        if (func_0207300c() != 0) {
            return;
        }
        func_0205ce5c(DS_ADDR(data_021027f8), 2);
        func_020730d0(2);
        func_02073054(2);
        return;
    }
    DS_GLOBAL(ds_ptr, data_0210b348)->unknown08();
    func_02072cd0();
    func_0205ecc4(DS_ADDR(data_02102900), 38, 1, 0, 1, 0);
}
