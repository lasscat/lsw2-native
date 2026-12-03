/* Converted from lsw2-cpp (func_020257cc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020257cc (724 bytes).
 * Names and types are inferred from the binary.
 */
typedef struct {
    s32 f0;
    s32 f1;
    s32 f2;} Group;

/* Layout of the object reached through obj->field20. */
typedef struct {
    s32 f00;
    Group f04;
    s32 f10;
    Group f14;
    s32 f20;
    u8 f24;
    u8 f25;
    u8 f26;
    Group f28;} Other;

/* Local configuration block passed to func_0200ff50. */
typedef struct {
    u8 pad[0x24];
    s32 f24;
    s32 f28;
    s32 f2c;
    s32 f30;
    s32 f34;
    s32 f38;
    s16 f3c;
    s16 f3e;
    s16 f40;
    u8 gap[2];
    u8 f44;
    u8 f45;} Cfg;

ds_ptr func_020257cc(ds_ptr arg0, s32 arg1, ds_ptr arg2) {
    Other *src;

    func_02011384(arg0, arg1, arg2);
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fda80));
    DS_FIELD_W(s32, arg0, 0x218, 0);
    DS_FIELD_W(s32, arg0, 0x21c, 0);
    DS_FIELD_W(s32, arg0, 0x220, 0);
    DS_FIELD_W(ds_ptr, arg0, 0x224, 0);
    DS_FIELD_W(ds_ptr, arg0, 0x228, 0);
    DS_FIELD_W(u8, arg0, 0x1bc, 0);
    {
        s32 *s = (s32 *) (arg0 + 0xb0);
        if ((s32 *) (arg0 + 0x218) != s) {
            DS_FIELD_W(s32, arg0, 0x218, s[0]);
            DS_FIELD_W(s32, arg0, 0x21c, s[1]);
            DS_FIELD_W(s32, arg0, 0x220, s[2]);
        }
    }

    {
        void *var_r5;
        var_r5 = func_0205e80c(0x1bc, 1, 4);
        if (var_r5 != NULL) {
            Cfg cfg;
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
            var_r5  = func_0200ff50(var_r5, 0x80, 0x276, arg2, &cfg);
        }

        {
            void **var_r1_2 = DS_FIELD_R(ds_ptr, arg0, 0x224);
            void *temp_r0;
            void **node = (void **) var_r5;
            void *var_r2;

            if (var_r5 != NULL) {
                node = (void **) ((u8 *) var_r5 + 4);
            }
            if (var_r1_2 != NULL) {
                var_r2  = *var_r1_2;
                temp_r0 = arg0 + 0x224;
                if (var_r2 != temp_r0) {
                    do {
                        var_r1_2 = var_r2 + 4;
                        var_r2   = DS_FIELD_R(ds_ptr, var_r2, 4);
                    } while (var_r2 != temp_r0);
                }
                *var_r1_2 = DS_FIELD_R(ds_ptr, arg0, 0x228);
            }
            if (node != NULL) {
                DS_FIELD_W(ds_ptr, arg0, 0x224, node);
                DS_FIELD_W(ds_ptr, arg0, 0x228, *node);
                *node                           = arg0 + 0x224;
            } else {
                DS_FIELD_W(ds_ptr, arg0, 0x224, NULL);
                DS_FIELD_W(ds_ptr, arg0, 0x228, NULL);
            }
        }

        DS_FIELD_W(s32, var_r5, 0x84, 13);
        DS_FIELD_W(s32, var_r5, 8, (DS_FIELD_R(s32, var_r5, 8) & 0xfffffdde) | 0x1000000);
        func_02001990(arg0, 1);

        {
            void *tmp = func_0205e80c(0x30, 0, 4);
            if (tmp != NULL) {
                tmp = func_0205c324(tmp);
            }
            DS_FIELD_W(ds_ptr, var_r5, 0x190, tmp);
        }

        src = DS_FIELD_R(ds_ptr, arg0, 0x20);
        {
            Other *dst = (Other *) func_020082a4((u8 *) var_r5 + 0x10, 5, 0);
            if (&dst->f28 != &src->f28) {
                dst->f28.f0 = src->f28.f0;
                dst->f28.f1 = src->f28.f1;
                dst->f28.f2 = src->f28.f2;
            }
            if (&dst->f04 != &src->f04) {
                dst->f04.f0 = src->f04.f0;
                dst->f04.f1 = src->f04.f1;
                dst->f04.f2 = src->f04.f2;
            }
            dst->f10 = src->f10;
            if (&dst->f14 != &src->f14) {
                dst->f14.f0 = src->f14.f0;
                dst->f14.f1 = src->f14.f1;
                dst->f14.f2 = src->f14.f2;
            }
            dst->f20 = src->f20;
            dst->f26 = src->f26;
        }

        {
            s32 flag;
            if (DS_FIELD_R(s32, var_r5, 0xb0) != DS_FIELD_R(s32, src, 4) ||
                DS_FIELD_R(s32, var_r5, 0xb4) != DS_FIELD_R(s32, src, 8) ||
                DS_FIELD_R(s32, var_r5, 0xb8) != DS_FIELD_R(s32, src, 0xc)) {
                flag = 1;
            } else {
                flag = 0;
            }
            if (flag != 0) {
                if ((s32 *) ((u8 *) var_r5 + 0xb0) != (s32 *) ((u8 *) src + 4)) {
                    DS_FIELD_W(s32, var_r5, 0xb0, DS_FIELD_R(s32, src, 4));
                    DS_FIELD_W(s32, var_r5, 0xb4, DS_FIELD_R(s32, src, 8));
                    DS_FIELD_W(s32, var_r5, 0xb8, DS_FIELD_R(s32, src, 0xc));
                }
                DS_FIELD_W(u8, var_r5, 0xd1, 1);
            }
        }

        func_0205c628(DS_FIELD_R(ds_ptr, var_r5, 0x190), 1);
        func_02055128(DS_ADDR(data_021094ac), var_r5);
        if (arg1 == 0xe5) {
            DS_FIELD_W(s32, arg0, 8, DS_FIELD_R(s32, arg0, 8) & 0xfffffdfe);
        }
    }
    return arg0;
}
