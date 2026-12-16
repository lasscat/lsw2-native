/* Converted from lsw2-cpp (func_02023978) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/*
 * Frozen ARM authority (jobs/func_02023978/arm.txt), 0x02023978 size 0x1a4:
 *   r4 = self; saved original r1 (arg1) is reloaded at the tail via
 *   `add r1,sp,#0x14; ldr r1,[r1,#0]` -> func_02012744(self, arg1).
 *   state = byte [self+0x1bc]: 0 -> case0, 1 -> tail only, 2 -> case2, else tail.
 *   case0: a=word[self+0x218], b=word[self+0x21c]; if a!=b:
 *       if a>=1 (signed): func_020b8f70(50,0); vcall slot 0x24 on self with
 *           args (self, 0x8c, 0, 1, 0); v=halfword[self+0x212];
 *           state = (v==0x14 || v==0x126) ? 1 : 2;
 *           if byte[self+0x221]!=0: gp = [[[data_0210930c+0x68]+0x38c]+4]+0x28;
 *               func_020675d8(gp, byte[self+0x221]);
 *           p=(ds_ptr)func_02017800(self,0); if p!=0: vcall slot 0x50 on p.
 *       word[self+0x218] = b.
 *   case2: if a!=b: word[self+0x218]=b; else func_020b8f70(50,0);
 *       word[self+0x21c]=0; word[self+0x218]=0; vcall slot 0x24 on self with
 *       args (self, 0x8b, 0, 1, 0); state=0;
 *       if byte[self+0x222]!=0: same gp chain; func_020675d8(gp, byte[self+0x222]);
 *       p=(ds_ptr)func_02017800(self,0); if p!=0: vcall slot 0x54 on p.
 *   Literal 02023b14 = 0x126 (plain constant); 02023b18 -> data_0210930c @0x0210930c (verified).
 * No local buffers passed as ds_ptr -> no scratch stack allocation needed.
 */
void func_02023978(ds_ptr self, s32 arg1, ...) {
    s32 a;
    s32 b;
    s32 p;
    u16 v;
    ds_ptr gp;

    switch (DS_FIELD_R(u8, self, 0x1bcu)) {
        case 0:
            a = DS_FIELD_R(s32, self, 0x218u);
            b = DS_FIELD_R(s32, self, 0x21cu);
            if (a != b) {
                if (a >= 1) {
                    game_audio_play_sfx(0x32, 0);
                    DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32),
                             self, 0x8c, 0, 1, 0);
                    v = DS_FIELD_R(u16, self, 0x212u);
                    if (v == 0x14 || v == 0x126) {
                        DS_FIELD_W(u8, self, 0x1bcu, 1);
                    } else {
                        DS_FIELD_W(u8, self, 0x1bcu, 2);
                    }
                    if (DS_FIELD_R(u8, self, 0x221u) != 0) {
                        gp = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68u);
                        gp = DS_FIELD_R(ds_ptr, gp, 0x38cu);
                        gp = DS_FIELD_R(ds_ptr, gp, 0x4u) + 0x28u;
                        func_020675d8(gp, DS_FIELD_R(u8, self, 0x221u));
                    }
                    p = (s32) func_02017800((s32)self, 0);
                    if (p != 0) {
                        DS_VCALL((ds_ptr)p, 0x50u, void (*)(ds_ptr), (ds_ptr)p);
                    }
                }
                DS_FIELD_W(s32, self, 0x218u, b);
            }
            break;
        case 1:
            break;
        case 2:
            a = DS_FIELD_R(s32, self, 0x218u);
            b = DS_FIELD_R(s32, self, 0x21cu);
            if (a != b) {
                DS_FIELD_W(s32, self, 0x218u, b);
            } else {
                game_audio_play_sfx(0x32, 0);
                DS_FIELD_W(s32, self, 0x21cu, 0);
                DS_FIELD_W(s32, self, 0x218u, 0);
                DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32),
                         self, 0x8b, 0, 1, 0);
                DS_FIELD_W(u8, self, 0x1bcu, 0);
                if (DS_FIELD_R(u8, self, 0x222u) != 0) {
                    gp = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68u);
                    gp = DS_FIELD_R(ds_ptr, gp, 0x38cu);
                    gp = DS_FIELD_R(ds_ptr, gp, 0x4u) + 0x28u;
                    func_020675d8(gp, DS_FIELD_R(u8, self, 0x222u));
                }
                p = (s32) func_02017800((s32)self, 0);
                if (p != 0) {
                    DS_VCALL((ds_ptr)p, 0x54u, void (*)(ds_ptr), (ds_ptr)p);
                }
            }
            break;
    }
    func_02012744(self, arg1);
}
