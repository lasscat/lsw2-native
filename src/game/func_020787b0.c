/* Converted from lsw2-cpp (func_020787b0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 f00[0x145];
    s8 f145[6];} Obj;

void func_020787b0(ds_ptr arg0_va) {
    Obj *arg0 = (arg0_va != 0u) ? DS_PTR(Obj, arg0_va) : NULL;
    s8 result = -1;
    s32 i;
    s32 ok;
    s32 j;
    const u8 *p = DS_PTR(const u8, DS_ADDR(data_020fed9c));
    const u8 *eedac = DS_PTR(const u8, DS_ADDR(data_020eedac));

    for (i = 0; i < 0x6C; i++) {
        ok = 1;

        for (j = 0; j < 6; j++) {
            if ((s32)arg0->f145[j] != (s32)p[j]) {
                ok = 0;
                break;
            }
        }
        if (ok) {
            result = (s8)i;
            break;
        }
        p += 6;
    }

    switch (result + 1) {
        case 1:
            game_save_unlock_all_extras((s32)DS_ADDR(data_02104d90));
            break;
        case 2:
            game_save_unlock_all_characters((s32)DS_ADDR(data_02104d90));
            break;
        case 3:
            game_save_unlock_all_parts((s32)DS_ADDR(data_02104d90));
            break;
        case 4:
            game_save_unlock_all_weapons((s32)DS_ADDR(data_02104d90));
            break;
        case 5:
            game_save_add_studs(DS_ADDR(data_02104d94), 0x7a120);
            break;
        case 6:
            game_save_add_studs(DS_ADDR(data_02104d94), 10);
            break;
        case 7:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 0) == 0) {
                if (eedac[1] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 0);
                } else if (eedac[1] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 0);
                }
            }
            break;
        case 8:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 1) == 0) {
                if (eedac[21] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 1);
                } else if (eedac[21] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 1);
                }
            }
            break;
        case 9:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 2) == 0) {
                if (eedac[41] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 2);
                } else if (eedac[41] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 2);
                }
            }
            break;
        case 10:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 7) == 0) {
                if (eedac[141] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 7);
                } else if (eedac[141] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 7);
                }
            }
            break;
        case 11:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 8) == 0) {
                if (eedac[161] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 8);
                } else if (eedac[161] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 8);
                }
            }
            break;
        case 12:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 9) == 0) {
                if (eedac[181] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 9);
                } else if (eedac[181] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 9);
                }
            }
            break;
        case 13:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 10) == 0) {
                if (eedac[201] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 10);
                } else if (eedac[201] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 10);
                }
            }
            break;
        case 14:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 11) == 0) {
                if (eedac[221] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 11);
                } else if (eedac[221] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 11);
                }
            }
            break;
        case 15:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 12) == 0) {
                if (eedac[241] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 12);
                } else if (eedac[241] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 12);
                }
            }
            break;
        case 16:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 13) == 0) {
                if (eedac[261] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 13);
                } else if (eedac[261] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 13);
                }
            }
            break;
        case 17:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 14) == 0) {
                if (eedac[281] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 14);
                } else if (eedac[281] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 14);
                }
            }
            break;
        case 18:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 15) == 0) {
                if (eedac[301] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 15);
                } else if (eedac[301] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 15);
                }
            }
            break;
        case 19:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 16) == 0) {
                if (eedac[321] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 16);
                } else if (eedac[321] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 16);
                }
            }
            break;
        case 20:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 17) == 0) {
                if (eedac[341] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 17);
                } else if (eedac[341] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 17);
                }
            }
            break;
        case 21:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 18) == 0) {
                if (eedac[361] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 18);
                } else if (eedac[361] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 18);
                }
            }
            break;
        case 22:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 21) == 0) {
                if (eedac[421] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 21);
                } else if (eedac[421] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 21);
                }
            }
            break;
        case 23:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 22) == 0) {
                if (eedac[441] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 22);
                } else if (eedac[441] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 22);
                }
            }
            break;
        case 24:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 23) == 0) {
                if (eedac[461] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 23);
                } else if (eedac[461] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 23);
                }
            }
            break;
        case 25:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 24) == 0) {
                if (eedac[481] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 24);
                } else if (eedac[481] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 24);
                }
            }
            break;
        case 26:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 25) == 0) {
                if (eedac[501] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 25);
                } else if (eedac[501] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 25);
                }
            }
            break;
        case 27:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 26) == 0) {
                if (eedac[521] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 26);
                } else if (eedac[521] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 26);
                }
            }
            break;
        case 28:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 27) == 0) {
                if (eedac[541] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 27);
                } else if (eedac[541] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 27);
                }
            }
            break;
        case 29:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 28) == 0) {
                if (eedac[561] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 28);
                } else if (eedac[561] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 28);
                }
            }
            break;
        case 30:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 29) == 0) {
                if (eedac[581] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 29);
                } else if (eedac[581] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 29);
                }
            }
            break;
        case 31:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 31) == 0) {
                if (eedac[621] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 31);
                } else if (eedac[621] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 31);
                }
            }
            break;
        case 32:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 32) == 0) {
                if (eedac[641] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 32);
                } else if (eedac[641] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 32);
                }
            }
            break;
        case 33:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 33) == 0) {
                if (eedac[661] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 33);
                } else if (eedac[661] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 33);
                }
            }
            break;
        case 34:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 34) == 0) {
                if (eedac[681] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 34);
                } else if (eedac[681] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 34);
                }
            }
            break;
        case 35:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 36) == 0) {
                if (eedac[721] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 36);
                } else if (eedac[721] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 36);
                }
            }
            break;
        case 36:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 37) == 0) {
                if (eedac[741] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 37);
                } else if (eedac[741] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 37);
                }
            }
            break;
        case 37:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 38) == 0) {
                if (eedac[761] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 38);
                } else if (eedac[761] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 38);
                }
            }
            break;
        case 38:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 39) == 0) {
                if (eedac[781] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 39);
                } else if (eedac[781] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 39);
                }
            }
            break;
        case 39:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 40) == 0) {
                if (eedac[801] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 40);
                } else if (eedac[801] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 40);
                }
            }
            break;
        case 40:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 41) == 0) {
                if (eedac[821] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 41);
                } else if (eedac[821] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 41);
                }
            }
            break;
        case 41:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 42) == 0) {
                if (eedac[841] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 42);
                } else if (eedac[841] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 42);
                }
            }
            break;
        case 42:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 43) == 0) {
                if (eedac[861] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 43);
                } else if (eedac[861] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 43);
                }
            }
            break;
        case 43:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 44) == 0) {
                if (eedac[881] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 44);
                } else if (eedac[881] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 44);
                }
            }
            break;
        case 44:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 46) == 0) {
                if (eedac[921] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 46);
                } else if (eedac[921] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 46);
                }
            }
            break;
        case 45:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 47) == 0) {
                if (eedac[941] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 47);
                } else if (eedac[941] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 47);
                }
            }
            break;
        case 46:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 48) == 0) {
                if (eedac[961] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 48);
                } else if (eedac[961] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 48);
                }
            }
            break;
        case 47:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 50) == 0) {
                if (eedac[1001] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 50);
                } else if (eedac[1001] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 50);
                }
            }
            break;
        case 48:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 51) == 0) {
                if (eedac[1021] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 51);
                } else if (eedac[1021] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 51);
                }
            }
            break;
        case 49:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 52) == 0) {
                if (eedac[1041] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 52);
                } else if (eedac[1041] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 52);
                }
            }
            break;
        case 50:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 53) == 0) {
                if (eedac[1061] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 53);
                } else if (eedac[1061] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 53);
                }
            }
            break;
        case 51:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 54) == 0) {
                if (eedac[1081] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 54);
                } else if (eedac[1081] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 54);
                }
            }
            break;
        case 52:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 58) == 0) {
                if (eedac[1161] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 58);
                } else if (eedac[1161] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 58);
                }
            }
            break;
        case 53:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 59) == 0) {
                if (eedac[1181] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 59);
                } else if (eedac[1181] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 59);
                }
            }
            break;
        case 54:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 60) == 0) {
                if (eedac[1201] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 60);
                } else if (eedac[1201] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 60);
                }
            }
            break;
        case 55:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 61) == 0) {
                if (eedac[1221] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 61);
                } else if (eedac[1221] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 61);
                }
            }
            break;
        case 56:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 62) == 0) {
                if (eedac[1241] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 62);
                } else if (eedac[1241] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 62);
                }
            }
            break;
        case 57:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 63) == 0) {
                if (eedac[1261] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 63);
                } else if (eedac[1261] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 63);
                }
            }
            break;
        case 58:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 64) == 0) {
                if (eedac[1281] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 64);
                } else if (eedac[1281] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 64);
                }
            }
            break;
        case 59:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 65) == 0) {
                if (eedac[1301] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 65);
                } else if (eedac[1301] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 65);
                }
            }
            break;
        case 60:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 66) == 0) {
                if (eedac[1321] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 66);
                } else if (eedac[1321] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 66);
                }
            }
            break;
        case 61:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 67) == 0) {
                if (eedac[1341] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 67);
                } else if (eedac[1341] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 67);
                }
            }
            break;
        case 62:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 68) == 0) {
                if (eedac[1361] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 68);
                } else if (eedac[1361] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 68);
                }
            }
            break;
        case 63:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 69) == 0) {
                if (eedac[1381] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 69);
                } else if (eedac[1381] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 69);
                }
            }
            break;
        case 64:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 70) == 0) {
                if (eedac[1401] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 70);
                } else if (eedac[1401] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 70);
                }
            }
            break;
        case 65:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 71) == 0) {
                if (eedac[1421] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 71);
                } else if (eedac[1421] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 71);
                }
            }
            break;
        case 66:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 85) == 0) {
                if (eedac[1701] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 85);
                } else if (eedac[1701] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 85);
                }
            }
            break;
        case 67:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 87) == 0) {
                if (eedac[1741] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 87);
                } else if (eedac[1741] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 87);
                }
            }
            break;
        case 68:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 88) == 0) {
                if (eedac[1761] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 88);
                } else if (eedac[1761] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 88);
                }
            }
            break;
        case 69:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 89) == 0) {
                if (eedac[1781] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 89);
                } else if (eedac[1781] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 89);
                }
            }
            break;
        case 70:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 90) == 0) {
                if (eedac[1801] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 90);
                } else if (eedac[1801] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 90);
                }
            }
            break;
        case 71:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 91) == 0) {
                if (eedac[1821] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 91);
                } else if (eedac[1821] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 91);
                }
            }
            break;
        case 72:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 92) == 0) {
                if (eedac[1841] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 92);
                } else if (eedac[1841] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 92);
                }
            }
            break;
        case 73:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 93) == 0) {
                if (eedac[1861] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 93);
                } else if (eedac[1861] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 93);
                }
            }
            break;
        case 74:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 94) == 0) {
                if (eedac[1881] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 94);
                } else if (eedac[1881] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 94);
                }
            }
            break;
        case 75:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 95) == 0) {
                if (eedac[1901] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 95);
                } else if (eedac[1901] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 95);
                }
            }
            break;
        case 76:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 96) == 0) {
                if (eedac[1921] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 96);
                } else if (eedac[1921] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 96);
                }
            }
            break;
        case 77:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 97) == 0) {
                if (eedac[1941] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 97);
                } else if (eedac[1941] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 97);
                }
            }
            break;
        case 78:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 98) == 0) {
                if (eedac[1961] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 98);
                } else if (eedac[1961] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 98);
                }
            }
            break;
        case 79:
            if (game_save_is_character_unlocked((s32)DS_ADDR(data_02104d90), 99) == 0) {
                if (eedac[1981] == 1) {
                    game_save_unlock_character(DS_ADDR(data_02104d90), 99);
                } else if (eedac[1981] == 0) {
                    game_save_set_character_purchasable(DS_ADDR(data_02104d90), 99);
                }
            }
            break;
        case 80:
            game_save_unlock_extra(DS_ADDR(data_02104d90), 0);
            break;
        case 81:
            game_save_unlock_extra(DS_ADDR(data_02104d90), 1);
            break;
        case 82:
            game_save_unlock_extra(DS_ADDR(data_02104d90), 2);
            break;
        case 83:
            game_save_unlock_extra(DS_ADDR(data_02104d90), 3);
            break;
        case 84:
            game_save_unlock_extra(DS_ADDR(data_02104d90), 4);
            break;
        case 85:
            game_save_unlock_extra(DS_ADDR(data_02104d90), 5);
            break;
        case 86:
            game_save_unlock_extra(DS_ADDR(data_02104d90), 6);
            break;
        case 87:
            game_save_unlock_extra(DS_ADDR(data_02104d90), 7);
            break;
        case 88:
            game_save_unlock_extra(DS_ADDR(data_02104d90), 8);
            break;
        case 89:
            game_save_unlock_extra(DS_ADDR(data_02104d90), 9);
            break;
        case 90:
            game_save_unlock_extra(DS_ADDR(data_02104d90), 10);
            break;
        case 91:
            game_save_unlock_extra(DS_ADDR(data_02104d90), 11);
            break;
        case 92:
            game_save_unlock_extra(DS_ADDR(data_02104d90), 12);
            break;
        case 93:
            game_save_unlock_extra(DS_ADDR(data_02104d90), 13);
            break;
        case 94:
            game_save_unlock_extra(DS_ADDR(data_02104d90), 14);
            break;
        case 95:
            game_save_unlock_extra(DS_ADDR(data_02104d90), 15);
            break;
        case 96:
            game_save_unlock_extra(DS_ADDR(data_02104d90), 16);
            break;
        case 97:
            game_save_unlock_extra(DS_ADDR(data_02104d90), 17);
            break;
        case 98:
            game_save_unlock_extra(DS_ADDR(data_02104d90), 18);
            break;
        case 99:
            game_save_unlock_extra(DS_ADDR(data_02104d90), 19);
            break;
        case 100:
            game_save_unlock_extra(DS_ADDR(data_02104d90), 20);
            break;
        case 101:
            game_save_unlock_extra(DS_ADDR(data_02104d90), 21);
            break;
        case 102:
            game_save_unlock_extra(DS_ADDR(data_02104d90), 22);
            break;
        case 103:
            game_save_unlock_extra(DS_ADDR(data_02104d90), 23);
            break;
        case 104:
            game_save_unlock_extra(DS_ADDR(data_02104d90), 24);
            break;
        case 105:
            game_save_unlock_extra(DS_ADDR(data_02104d90), 25);
            break;
        case 106:
            game_save_unlock_extra(DS_ADDR(data_02104d90), 26);
            break;
        case 107:
            game_save_unlock_extra(DS_ADDR(data_02104d90), 27);
            break;
        case 108:
            game_save_unlock_extra(DS_ADDR(data_02104d90), 28);
            break;
        default:
            break;
    }

    if (result != -1) {
        game_audio_play_sfx(0x6D, 0);
        if (game_save_try_store_active_slot(DS_ADDR(data_02104d90), 0) == 0) {
            return;
        }
        func_02087044(DS_ADDR(data_02104d90));
        game_state_request_transition((s32)DS_ADDR(data_02102900), 0x30, 1, 0, 1, 0);
    } else {
        game_audio_play_sfx(0x70, 0);
    }
}
