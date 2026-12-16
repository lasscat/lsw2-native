/* Converted from lsw2-cpp (func_020b0410) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 len;
    u8 flag;
    u16 value;} Record;

typedef union {
    u32 words[0xD1];
    Record rec[0xD1];
} Player;

typedef struct {
    u8 pad0[0x40];
    u8 last[0x9FC];
    Player player[4];} Mgr;

void func_020b0410(ds_ptr mgr_va) {
    Mgr *mgr = (mgr_va != 0u) ? DS_PTR(Mgr, mgr_va) : NULL;
    u8 pos;
    u8 i;
    s32 j;
    Record *rec;

    game_state_push_slot(0);
    for (i = 0; (s32) i < func_02073034(); i++) {
        pos = 0;
        j   = -1;
        while ((mgr->player[i].words[pos] & 0xFF) != 0) {
            j++;
            rec = &mgr->player[i].rec[pos];
            pos += mgr->player[i].words[pos] & 0xFF;
            if (rec->value != mgr->last[i * 10 + j] && rec->flag != 0) {
                mgr->last[i * 10 + j] = rec->value;
                func_020b1248(mgr_va, ds_host_to_va(rec), i);
                if (DS_GLOBAL(ds_ptr, data_021092f4) == 0) {
                    game_state_pop_slot();
                    return;
                }
            }
        }
    }
    game_state_pop_slot();
}
