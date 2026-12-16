/* Converted from lsw2-cpp (func_020629c4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 year;
    s32 month;
    s32 day;
    s32 week;} Date;

typedef struct {
    s32 hour;
    s32 minute;
    s32 second;} Time;

typedef struct {
    u8 f0;
    u8 pad[3];
    s32 a;
    s32 b;
    s32 c;
    ds_ptr tbl;
    s32 g;
    s32 count;
    s32 seed;} Rng;

void game_rng_seed_from_rtc(void) {
    ds_ptr mark;
    ds_ptr date_va;
    ds_ptr time_va;
    Date *date;
    Time *time;
    Rng *r;
    s32 seed;

    mark    = ds_stack_mark();
    time_va = ds_stack_alloc(sizeof(Time));
    date_va = ds_stack_alloc(sizeof(Date));
    RTC_GetDateTime(date_va, time_va);
    date = DS_PTR(Date, date_va);
    time = DS_PTR(Time, time_va);
    r       = DS_PTR(Rng, DS_ADDR(data_02104344));
    r->b    = -1;
    r->a    = -1;
    seed    = (time->hour << 24) + (time->minute << 16) + (time->second << 8) + ((date->day + date->month) << 4) + time->second;
    r->seed = seed;
    r->count += 1;
    game_rng_init_table(seed);
    DS_FIELD_W(u8, DS_ADDR(data_02104344), 0, 0);
    ds_stack_restore(mark);
}
