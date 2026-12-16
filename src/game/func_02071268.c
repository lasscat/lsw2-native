/* Converted from lsw2-cpp (func_02071268) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Partial interface: unknown virtuals retain their observed vtable slots.
 * Declarations only: the original vtable remains in the ROM data. */
/* Lowered decl-only C++ vtable class Thing71268 to DS_VCALL */

typedef struct {
    u8 a : 4;
    u8 b : 1;
    u8 c : 3;} ByteFlags71268;

typedef struct {
    s16 f0;
    s16 f2;
    s16 f4;
    s16 f6;} Rec71268;

typedef struct {
    ByteFlags71268 flags;
    u8 pad[0x29];
    s16 f2a;
    s16 f2c;} Glob71268;

/* self+0x90 / self+0x8c word fields (ldr/str rX, [r4, #0x90|0x8c]). */
#define F90 DS_FIELD_R(s32, self, 0x90u)
#define F8C DS_FIELD_R(s32, self, 0x8cu)

/* data_020edf64 is an array of 8-byte Rec71268 records (lsl #3 stride). */
#define REC(i) DS_FIELD_PTR(Rec71268, DS_ADDR(data_020edf64), (u32)(i) * 8u)

void func_02071268(ds_ptr self) {
    if (DS_GLOBAL(Glob71268, data_021044a4).flags.b) {
        s16 t1    = DS_GLOBAL(Glob71268, data_021044a4).f2a;
        s16 t2    = DS_GLOBAL(Glob71268, data_021044a4).f2c;
        s8 result = -1;
        u8 i;
        for (i = 0; i < 4; i++) {
            s16 a = REC(i)->f0;
            /* The three condition flags are declared in reverse order of
             * use: that ordering reproduces the original register
             * allocation (cond3 -> r3, cond2 -> r12, cond1 -> lr). */
            int cond3 = 0;
            int cond2 = 0;
            int cond1 = 0;
            if (!(t1 < a)) {
                s16 c = REC(i)->f4;
                if (t1 < a + c) {
                    cond1 = 1;
                }
            }
            if (cond1) {
                s16 b = REC(i)->f2;
                if (t2 >= b) {
                    cond2 = 1;
                }
            }
            if (cond2) {
                s16 b = REC(i)->f2;
                s16 d = REC(i)->f6;
                if (t2 < b + d) {
                    cond3 = 1;
                }
            }
            if (cond3) {
                result = (s8) i;
                break;
            }
        }
        if (result == -1) {
            return;
        }
        if (result != F90) {
            F90 = result;
            func_02071184(self);
            return;
        }
        switch (F90) {
            case 0:
                F8C = 0xb;
                break;
            case 1:
                F8C = 0xc;
                break;
            case 2:
                F8C = 0xd;
                break;
            case 3:
                F8C = 0xa;
                break;
        }
        /* ldr r1, [r0, #0x0]; ldr r1, [r1, #0xc]; blx r1 ; receiver r0 = self. */
        DS_VCALL(self, 0xCu, void (*)(ds_ptr), self);
    } else {
        if (game_input_is_just_pressed(DS_ADDR(data_021027f8), 0x40, 4) != 0) {
            s32 v = F90 - 1;
            F90   = v;
            if (v < 0 || v >= 4) {
                F90 = 3;
            }
            func_02071184(self);
            return;
        }
        if (game_input_is_just_pressed(DS_ADDR(data_021027f8), 0x80, 4) != 0) {
            s32 v = F90 + 1;
            F90   = v;
            if (v < 0 || v >= 4) {
                F90 = 0;
            }
            func_02071184(self);
            return;
        }
        if (game_input_is_just_pressed(DS_ADDR(data_021027f8), 1, 4) != 0) {
            switch (F90) {
                case 0:
                    F8C = 0xb;
                    break;
                case 1:
                    F8C = 0xc;
                    break;
                case 2:
                    F8C = 0xd;
                    break;
                case 3:
                    F8C = 0xa;
                    break;
            }
            /* ldr r1, [r0, #0x0]; ldr r1, [r1, #0xc]; blx r1 ; receiver r0 = self. */
            DS_VCALL(self, 0xCu, void (*)(ds_ptr), self);
        }
    }
}
