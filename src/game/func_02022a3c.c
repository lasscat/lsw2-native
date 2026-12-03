/* Converted from lsw2-cpp (func_02022a3c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02022a3c (384 bytes). */
/* Four byte aggregate, passed by value. */
typedef struct {
    s32 v;} UnkVal;

/* Twelve byte aggregate, passed by value. */
typedef struct {
    u32 a;
    u32 b;
    u32 c;} UnkTriple;

void func_02022a3c(ds_ptr obj, s32 arg) {
    u16 v = DS_FIELD_R(u16, obj, 0x212);

    if (v != 0x54 && v != 0x15d) {
        u32 p = DS_FIELD_R(u32, obj, 0x224);

        if (p != 0 && DS_FIELD_R(u8, obj, 0x217) == 0) {
            {
                UnkTriple t = *(UnkTriple *) ((u8 *) p + 0xb0);
                func_02023374(obj, t);
            }
            DS_FIELD_W(u32, obj, 0x21c, 0);
            DS_FIELD_W(u32, obj, 0x218, 0);
            if (func_020b9304(DS_FIELD_R(u32, obj, 0x248)) != 0) {
                func_020b9068(DS_FIELD_R(u32, obj, 0x248));
            }
            func_020b8f70(0xb8, 0);
        }

        if (DS_FIELD_R(u32, obj, 0x194) & 0x100000) {
            u32 q = DS_FIELD_R(u32, obj, 0x220);

            if (q != 0 && (DS_FIELD_R(u32, q, 8) & 0x800)) {
                DS_FIELD_W(u32, obj, 0x220, 0);
                DS_FIELD_W(u32, obj, 0x21c, 0);
                DS_FIELD_W(u32, obj, 0x218, 0);
                DS_FIELD_R(u32, obj, 8) |= 0x200;
                DS_FIELD_W(u8, obj, 0x216, 0);
                if (func_020b9304(DS_FIELD_R(u32, obj, 0x248)) != 0) {
                    func_020b9068(DS_FIELD_R(u32, obj, 0x248));
                }
            }

            if (DS_FIELD_R(u32, obj, 0x218) != DS_FIELD_R(u32, obj, 0x21c)) {
                if (DS_FIELD_R(u32, obj, 0x218) == 0) {
                    DS_FIELD_W(u32, DS_FIELD_R(u32, obj, 0x220), 0x6ac, (u32) obj);
                    func_02004b78(DS_FIELD_R(u32, obj, 0x220), 0x2d);
                    DS_FIELD_W(u32, obj, 0x248, func_020b8f70(0x6e, 0));
                }
                DS_FIELD_W(u32, obj, 0x218, DS_FIELD_R(u32, obj, 0x21c));
            }

            if (DS_FIELD_R(u8, obj, 0x216) == 0) {
                DS_FIELD_W(u32, obj, 0x21c, 0);
                DS_FIELD_W(u32, obj, 0x218, 0);
                DS_FIELD_R(u32, obj, 8) |= 0x200;
                if (func_020b9304(DS_FIELD_R(u32, obj, 0x248)) != 0) {
                    func_020b9068(DS_FIELD_R(u32, obj, 0x248));
                }
            }

            func_01ff8abc(obj, 0);
        }
    }

    func_02012744(obj, arg);
}
