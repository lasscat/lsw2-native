/* Converted from lsw2-cpp (func_02001d20) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable class CObj to DS_VCALL */

typedef struct {
    u8 b[4];
} Bytes4;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

typedef void (*FnSlot30)(ds_ptr, s32, s32);
typedef void (*FnSlot24)(ds_ptr, s32, s32, s32, s32);
typedef void (*FnSlot34)(ds_ptr, s32);
typedef void (*FnSlot8)(ds_ptr, ds_ptr);

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline void refresh_flags(ds_ptr self) {
    u32 bits = (u32)func_020062b4(self) | 1;

    DS_FIELD_R(u32, self, 0x1B8) |= bits;
    DS_FIELD_W(s32, self, 0x194, func_0200631c((s32)self));
}

static inline void add_row_parts(ds_ptr self, u32 kind, ds_ptr values) {
    u8 i;
    u16 id;

    for (i = 0; i < 5; i++) {
        id = DS_FIELD_R(u16, DS_ADDR(data_02104d90) + (u32)kind * 0xC + (u32)i * 2 + 0x4000, 0xD2);
        if (id != 0xFA) {
            func_020063d4(self, id, values);
        }
    }
    DS_FIELD_W(u8, self, 0x6C3, DS_FIELD_R(u8, DS_ADDR(data_02108e6c), (u32)kind * 0xC));
    func_02004404(self, DS_FIELD_R(u8, self, 0x6C3));
}

static inline u16 char_id(u8 c) {
    u16 id = 0x276;

    if (c != 0x28) {
        id = DS_FIELD_R(u16, DS_ADDR(data_020f6ba8), (u32)c * 0x24);
    }
    return id;
}

/* The body is the same as func_020029c4 (identical code, same vtable pointer
 * DS_GLOBAL(s32, data_020fccc8) stored after the func_0200c04c call); the ROM has both copies.
 * Constructor shape: base call, vtable store at offset 0, member setup calls
 * (0x5ce, 0x5e0), field defaults, then self is returned.
 */
ds_ptr game_actor_init_character_base(ds_ptr self, s32 a1, u32 kind, s32 a3, ds_ptr a4) {
    Bytes4 picks;
    ds_ptr mark;
    ds_ptr values_va;
    s32 off;
    u16 id;
    u32 i;
    u8 c;
    u16 st;
    ds_ptr parts_base;

    mark = ds_stack_mark();
    values_va = ds_stack_alloc(sizeof(u16) * 6);

    off = (s32)(kind * 0x18);
    id  = DS_FIELD_R(u16, DS_ADDR(data_020ef57c), (u32)off);
    func_0200c04c(self, a1, (s32)id, a3, a4);
    DS_FIELD_W(ds_ptr, self, 0, DS_ADDR(data_020fccc8));
    func_0204a18c(self + 0x5CE);
    func_0202be6c(self + 0x5E0);
    DS_FIELD_R(u8, self, 0x69D) &= ~0x7F;
    DS_FIELD_W(s32, self, 0x6A0, 0);
    DS_FIELD_W(s32, self, 0x6A4, 0);
    DS_FIELD_W(s32, self, 0x6A8, 0);
    DS_FIELD_W(s32, self, 0x6AC, 0);
    DS_FIELD_W(s32, self, 0x6B0, 0);
    DS_FIELD_W(u16, self, 0x6B4, 0);
    DS_FIELD_W(u8, self, 0x6BA, 0);
    DS_FIELD_W(u8, self, 0x6BB, kind);
    DS_FIELD_W(u8, self, 0x6BC, 0);
    DS_FIELD_W(u8, self, 0x6BD, 0);
    DS_FIELD_W(u8, self, 0x6BE, 0);
    DS_FIELD_W(u8, self, 0x6BF, 0);
    DS_FIELD_W(u8, self, 0x6C0, 0);
    DS_FIELD_W(u8, self, 0x6C1, 0);
    DS_FIELD_W(u8, self, 0x6C2, 0);
    DS_FIELD_W(u8, self, 0x6C3, 0x28);
    DS_FIELD_W(u8, self, 0x6C4, 2);
    DS_FIELD_W(s32, self, 0x6C8, 0);
    DS_FIELD_W(s32, self, 0x6CC, 0);
    DS_FIELD_W(s32, self, 0x6E4, 0);
    DS_FIELD_W(u8, self, 0x6F2, 0);
    DS_FIELD_W(u8, self, 0x6F3, 0);
    DS_FIELD_W(u8, self, 0x6F4, 10);
    if (DS_FIELD_R(u8, self, 0x6BB) == 0x55) {
        if (func_02093fa8(game_world_get_level_id(DS_ADDR(data_0210930c))) == 2) {
            DS_FIELD_W(u8, self, 0x6BB, 0x56);
        }
    }
    DS_FIELD_W(u8, self, 0x5D9, DS_FIELD_R(u8, DS_ADDR(data_020ef583), (u32)off));
    DS_FIELD_W(s16, self, 0x6B8, DS_FIELD_R(u8, DS_ADDR(data_020ef57f), (u32)off));
    DS_FIELD_W(s16, self, 0x6B6, DS_FIELD_R(s16, self, 0x6B8));
    for (i = 0; i < 5; i++) {
        DS_FIELD_W(u16, self + 0x6E8, (u32)i * 2, 0xFA);
    }
    func_02006b24(self);
    DS_FIELD_W(s32, self, 0x194, DS_FIELD_R(s32, DS_ADDR(data_020ef590), (u32)off));
    DS_FIELD_R(u32, self, 0x1B8) |= DS_FIELD_R(u32, DS_ADDR(data_020eea28), (u32)kind * 4) | 1;
    DS_FIELD_R(u32, self, 0x8) |= 0x3A0;
    func_02001990(self, 1);
    DS_FIELD_W(s32, self, 0x84, 1);
    DS_FIELD_W(ds_ptr, self, 0x18, DS_ADDR(func_02004c80));
    if (DS_FIELD_R(u16, self, 0xC) != 1) {
        c = DS_FIELD_R(u8, self, 0x6BB);
        if (c == 0x54 || c == 0x55 || c == 0x37) {
            DS_FIELD_R(u32, self, 0x8) |= 0x2000000;
            DS_FIELD_W(s32, self, 0x84, 2);
        }
    }
    c = DS_FIELD_R(u8, self, 0x6BB);
    if (c == 0x54 || c == 0x55 || c == 0x12) {
        DS_FIELD_R(u32, self, 0x8) |= 0x8000000;
    }
    func_020ab40c((s32)(self + 0xD8), func_0201ca1c(DS_FIELD_R(u16, self, 0x180)));
    func_0201c778(values_va);
    if (kind == 0x48) {
        func_020063d4(self, DS_FIELD_R(u16, DS_ADDR(data_02107890), 0xA6), values_va);
        func_020063d4(self, DS_FIELD_R(u16, DS_ADDR(data_02107890), 0xA8), values_va);
        func_020063d4(self, DS_FIELD_R(u16, DS_ADDR(data_02107890), 0xAA), values_va);
        func_020063d4(self, DS_FIELD_R(u16, DS_ADDR(data_02107890), 0xAC), values_va);
        func_020063d4(self, DS_FIELD_R(u16, DS_ADDR(data_02107890), 0xAE), values_va);
        func_02004404(self, DS_FIELD_R(u16, DS_ADDR(data_02107890), 0xB0));
        refresh_flags(self);
    } else if (kind == 0x4F) {
        s32 p0 = func_0208db80(0);
        s32 p1 = func_0208db80(1);
        s32 p2 = func_0208db80(2);
        s32 p3 = func_0208db80(3);
        s32 p4 = func_0208db80(4);

        DS_FIELD_W(u8, self, 0x6C3, func_02062ae4(0x27));
        func_020063d4(self, (u16)p0, values_va);
        func_020063d4(self, (u16)p1, values_va);
        func_020063d4(self, (u16)p2, values_va);
        func_020063d4(self, (u16)p3, values_va);
        if (p4 != 0xFA) {
            func_020063d4(self, (u16)p4, values_va);
        } else {
            DS_FIELD_W(u16, self, 0x6F0, 0xFA);
        }
        func_02004404(self, DS_FIELD_R(u8, self, 0x6C3));
        refresh_flags(self);
    } else if (kind >= 0x49 && kind <= 0x4E) {
        if (DS_GLOBAL(s32, data_027e02a8) & 0x40) {
            if (kind >= 0x49 && kind <= 0x4B) {
                add_row_parts(self, kind, values_va);
            } else {
                add_row_parts(self, kind, values_va);
            }
        } else {
            parts_base = DS_ADDR(data_02104de2) + (u32)(kind - 0x49) * 6;

            if (DS_FIELD_R(u8, parts_base, 0) != 0xFA) {
                func_020063d4(self, DS_FIELD_R(u8, parts_base, 0), values_va);
            }
            if (DS_FIELD_R(u8, parts_base, 1) != 0xFA) {
                func_020063d4(self, DS_FIELD_R(u8, parts_base, 1), values_va);
            }
            if (DS_FIELD_R(u8, parts_base, 2) != 0xFA) {
                func_020063d4(self, DS_FIELD_R(u8, parts_base, 2), values_va);
            }
            if (DS_FIELD_R(u8, parts_base, 3) != 0xFA) {
                func_020063d4(self, DS_FIELD_R(u8, parts_base, 3), values_va);
            }
            if (DS_FIELD_R(u8, parts_base, 4) != 0xFA) {
                func_020063d4(self, DS_FIELD_R(u8, parts_base, 4), values_va);
            }
            DS_FIELD_W(u8, self, 0x6C3, DS_FIELD_R(u8, parts_base, 5));
            func_02004404(self, DS_FIELD_R(u8, self, 0x6C3));
        }
        refresh_flags(self);
    } else if (kind >= 0x50 && kind <= 0x53) {
        func_02003784(self, (s32)kind, values_va);
        refresh_flags(self);
    } else {
        func_02006220(self, values_va);
    }
    if (DS_FIELD_R(u16, self, 0x6EC) == 0x87 || DS_FIELD_R(u16, self, 0x6EA) == 0x47) {
        func_020063d4(self, 0x87, values_va);
        func_020063d4(self, 0x47, values_va);
    }
    if (DS_FIELD_R(u16, self, 0x6EC) == 0xA3 || DS_FIELD_R(u16, self, 0x6EA) == 0x5E) {
        func_020063d4(self, 0xA3, values_va);
        func_020063d4(self, 0x5E, values_va);
        func_0201c858(values_va, 1, 0x10E7);
        func_0201c858(values_va, 2, 0xFFFF);
        DS_VCALL(self, 0x30, FnSlot30, self, 0x11, 0);
    }
    func_020ab574((s32)(self + 0xD8), (s32)values_va, 1);
    if (kind == 0x37) {
        DS_FIELD_R(u32, self, 0x8) &= ~0x4000;
    } else {
        func_0200c85c(self, 7);
        func_0200c85c(self, 6);
    }
    if (id != 0x276) {
        s32 mode = 0;
        u8 f     = DS_FIELD_R(u8, self, 0x6C4);

        if (((f & 2) && !(f & 1)) || (u32)(DS_FIELD_R(u8, self, 0x6C3) - 0x26) <= 1) {
            mode = 9;
        }
        DS_VCALL(self, 0x24, FnSlot24, self, mode, 1, 1, 0);
    }
    func_02003ac4(self);
    func_02003cb8(self);
    st = DS_FIELD_R(u16, self, 0x180);
    if (st == 4) {
        func_0200c724(self, 0x20E, 9, 8);
        func_0200c724(self, 0x1C8, 10, 8);
    } else if (st == 0 || st == 8 || st == 0x10 || st == 0x14 || st == 0x15 || st == 1 || st == 2 || st == 3 || st == 5 ||
               st == 0xB || st == 0xC || st == 0xE || st == 0xF || st == 0x11) {
        func_0200c724(self, 0x1C8, 10, 2);
        func_0200c724(self, 0x1E2, 11, 2);
    } else if (st == 9) {
        func_0200c724(self, 0x1C8, 10, 9);
        func_0200c724(self, 0x1E2, 11, 9);
    }
    game_actor_clear_slot_flag((s32)self, 10);
    game_actor_clear_slot_flag((s32)self, 11);
    st = DS_FIELD_R(u16, self, 0x180);
    if (st == 8 || st == 0x10 || (u32)(st - 0x14) <= 1) {
        switch (DS_FIELD_R(u16, self, 0x6F0)) {
            case 0xE9:
                func_020063d4(self, 0xF9, 0);
                break;
            case 0xEC:
                func_020063d4(self, 0xED, 0);
                break;
            case 0xF0:
                func_020063d4(self, 0xF5, 0);
                break;
            case 0xF8:
                func_020063d4(self, 0xF6, 0);
                break;
            case 0xEB:
                func_020063d4(self, 0xF3, 0);
                break;
            case 0xF1:
                func_020063d4(self, 0xF4, 0);
                break;
        }
    }
    if (DS_FIELD_R(u16, self, 0x180) == 0xB) {
        u16 cid = char_id(DS_FIELD_R(u8, self, 0x6C3));

        DS_FIELD_W(u8, self, 0x6C4, 4);
        if (cid != 0x276) {
            func_02004b00(self);
        }
    }
    st = DS_FIELD_R(u16, self, 0x180);
    if (st == 0 || st == 8 || st == 0x10 || st == 0x14 || st == 0x15 || st == 1 || st == 2 || st == 3 || st == 5 ||
        st == 0xB || st == 0xC || st == 0xE || st == 0xF || st == 0x11) {
        if (game_save_is_extra_enabled((s32)DS_ADDR(data_02104d90), 0x11)) {
            c = DS_FIELD_R(u8, self, 0x6C3);
            if (c != 0x28 & DS_FIELD_R(u8, DS_ADDR(data_020f6bab), (u32)c * 0x24) == 1) {
                func_02004404(self, 0x21);
            } else if (c != 0x28) {
                func_02004404(self, 7);
            }
        }
        if (game_save_is_extra_enabled((s32)DS_ADDR(data_02104d90), 9)) {
            if (func_0207b68c(DS_FIELD_R(u8, self, 0x6BB))) {
                func_020063d4(self, 0xBC, 0);
            } else {
                func_020063d4(self, 0xCA, 0);
            }
            if (DS_FIELD_R(u8, self, 0x6C3) != 0x28 && DS_FIELD_R(u16, self, 0x180) != 0xB) {
                func_02004404(self, 9);
            } else if (DS_FIELD_R(u16, self, 0x180) == 0xB) {
                func_02004404(self, 6);
            }
        }
        if (game_save_is_extra_enabled((s32)DS_ADDR(data_02104d90), 8)) {
            func_020063d4(self, 0xBB, 0);
            if (DS_FIELD_R(u8, self, 0x6C3) != 0x28 &&
                (DS_FIELD_R(u16, self, 0x180) == 0xB || func_02007e40(self) != 0 ||
                 (st = DS_FIELD_R(u16, self, 0x180)) == 8 || st == 0x10 || (u32)(st - 0x14) <= 1)) {
                if (func_02062b3c(0x32)) {
                    func_02004404(self, 0x1A);
                } else {
                    func_02004404(self, 0x1C);
                }
            } else if (DS_FIELD_R(u8, self, 0x6C3) != 0x28) {
                picks = DS_GLOBAL(Bytes4, data_020e5c9c);
                func_02004404(self, picks.b[func_02062ae4(3)]);
            }
        }
        if (game_save_is_extra_enabled((s32)DS_ADDR(data_02104d90), 7)) {
            func_020063d4(self, 0xE4, 0);
        }
    }
    if (DS_FIELD_R(u8, self, 0x6C3) == 0x28 && DS_FIELD_R(u8, self, 0x6BB) > 0x47 && DS_FIELD_R(u8, self, 0x6BB) < 0x54) {
        func_02004404(self, 0x26);
    }
    if (DS_FIELD_R(u8, self, 0x6C3) == 0x26) {
        switch (DS_FIELD_R(u16, self, 0x6EC)) {
            case 0x76:
            case 0x79:
            case 0x7B:
            case 0xAC:
                func_02004404(self, 0x27);
                break;
        }
    }
    DS_VCALL(self, 0x34, FnSlot34, self, 1);
    func_0200636c(self);
    DS_FIELD_R(u32, self, 0x6CC) |= DS_FIELD_R(u8, DS_ADDR(data_020ee89b), (u32)DS_FIELD_R(u8, self, 0x6BB) * 4);
    DS_FIELD_R(u32, self, 0x8) |= 0x20000;
    func_0202c01c(self + 0x5E0, self);
    if ((u32)(DS_FIELD_R(u16, self, 0x180) - 0xF) <= 1) {
        DS_FIELD_R(u16, self, 0x1A8) |= 0x1000;
    }
    DS_VCALL(DS_ADDR(data_027e0308), 0x8, FnSlot8, DS_ADDR(data_027e0308), self);
    {
        Vec3 *src = DS_PTR(Vec3, self + 0xB0);

        vec_set(DS_PTR(Vec3, self + 0x6A0), src);
    }
    ds_stack_restore(mark);
    return self;
}
