/* Converted from lsw2-cpp (func_02054e78) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 v;} HalfWord;

typedef struct {
    s32 a;
    s32 b;} Obj;

typedef struct {
    u16 v[3];} Ids;

typedef struct {
    u8 a;
    u8 b;} Pair;

typedef struct {
    Pair v[3];} Col;

typedef struct {
    u16 a;
    Ids ids;
    Col col;} Cfg;

/* IME (0x4000208) save/restore, like the SDK's OS_DisableIrq/OS_RestoreIrq. */
static inline u16 ime_disable(void) {
    u16 prev = DS_MMIO_R16(0x4000208u);
    DS_MMIO_W16(0x4000208u, 0);
    return prev;
}

static inline u16 ime_restore(u16 ime) {
    u16 prev = DS_MMIO_R16(0x4000208u);
    DS_MMIO_W16(0x4000208u, ime);
    return prev;
}

void game_error_show_message(s32 arg0) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr col_va = ds_stack_alloc(sizeof(Col));
    ds_ptr objs_va = ds_stack_alloc(sizeof(Obj) * 2);
    Col *col = DS_PTR(Col, col_va);
    Ids ids;
    u16 first;
    u8 ime;
    u32 i;
    s32 id;
    HalfWord h;

    ids = DS_GLOBAL(Cfg, data_020ed918).ids;
    id = ids.v[arg0];
    if (arg0 == 0x22) {
        DS_GLOBAL(u16, data_02101d78) = 1;
    }
    ime = ime_disable();
    func_020534e0(objs_va);
    func_020534e0(objs_va + (u32)sizeof(Obj));
    col->v[0].a = DS_GLOBAL(Cfg, data_020ed918).col.v[0].a;
    col->v[0].b = DS_GLOBAL(Cfg, data_020ed918).col.v[0].b;
    col->v[1].a = DS_GLOBAL(Cfg, data_020ed918).col.v[1].a;
    col->v[1].b = DS_GLOBAL(Cfg, data_020ed918).col.v[1].b;
    col->v[2].a = DS_GLOBAL(Cfg, data_020ed918).col.v[2].a;
    col->v[2].b = DS_GLOBAL(Cfg, data_020ed918).col.v[2].b;
    DS_GLOBAL(u32, data_027e02a8) |= 0x80;
    game_state_push_slot(0);
    func_020ac278(DS_ADDR(data_027e0874), 4, 0);
    first = DS_GLOBAL(Cfg, data_020ed918).a;
    for (i = 0; i < 2; i++) {
        ds_ptr o = DS_ADDR(data_02101b78) + i * 0x20;
        func_02053f80(o);
        func_02053d40(o, i);
        func_02053ee8(o, 0, 0);
        func_02053fc0(o, 0);
        func_02053ff8(o, 1, 1);
        func_02054080(o, 0, 0);
        h.v = first;
        func_020534f4(objs_va + i * (u32)sizeof(Obj), i, 0, h.v);
        func_0205365c(objs_va + i * (u32)sizeof(Obj), 0);
        func_02053d50(o);
        func_02053d90(o);
        func_0205e6e0(0x5000000 + (s32)i * 0x400, (s32)col_va, 6);
        func_02065658(DS_ADDR(data_02101d8c), objs_va + i * (u32)sizeof(Obj));
        func_0206574c(DS_ADDR(data_02101d8c), 0, -1);
        func_02065a78(DS_ADDR(data_02101d8c), 1, 0x80, 0x46, 0xE8, game_text_decode_string(id), 1);
    }
    game_state_pop_slot();
    ime_restore(ime);
    ds_stack_restore(mark);
}
