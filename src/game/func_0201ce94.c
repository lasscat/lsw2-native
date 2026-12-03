/* Converted from lsw2-cpp (func_0201ce94) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0201ce94 (0x70 bytes).
 *
 * The global pool at DS_ADDR(data_021019f4) holds two 0x38-byte objects and
 * DS_GLOBAL(s32, data_027e02a4) is the index of the current one.
 */

class Element1CE94;

// Partial interface of the pooled object: unknown virtuals keep their
// observed vtable slots. Declarations only, no vtable is emitted.
typedef struct Object1CE94 {
    ds_ptr vtable;
    u8 pad[0x34];} Object1CE94;

// Partial interface of the eight elements the argument points to.
/* Lowered decl-only C++ vtable class Element1CE94 to DS_VCALL */

void func_0201ce94(ds_ptr arr) {
    for (u32 i = 0; i < 8; i++) {
        if (arr[i] != 0) {
            ds_ptr ent = DS_ADDR(data_021019f4)[DS_GLOBAL(s32, data_027e02a4)];
            DS_VCALL(ent, 0x08u, void (*)(ds_ptr, ds_ptr), ent, arr[i]);
            if (arr[i] != 0) {
                arr[i]->unknown04();
            }
            arr[i] = 0;
        }
    }
}
