/* Converted from lsw2-cpp (func_02060b44) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u32 v;} Word;

typedef struct {
    Word w[2];} Entry;

typedef struct {
    Entry entries[0x80];
    u8 rest[0x324];} Screen;

void func_02060b44(s32 arg0) {
    Screen *screen = DS_PTR(Screen, DS_ADDR(data_02103374));
    Word *src      = DS_PTR(Word, DS_ADDR(data_020edc50));
    u32 w0         = src[0].v;
    u32 w1         = src[1].v;
    s32 i;

    for (i = 0; i < 0x80; i++) {
        screen[arg0].entries[i].w[0].v = w0;
        screen[arg0].entries[i].w[1].v = w1;
    }
    func_0205e724(3, (s32) (DS_ADDR(data_02103374) + (u32) arg0 * 0x724u), (arg0 << 10) + 0x7000000, 0x400, 0x20);
    DS_FIELD_W(u8, DS_ADDR(data_02103a95), (u32) arg0 * 0x724u, 0U);
}
