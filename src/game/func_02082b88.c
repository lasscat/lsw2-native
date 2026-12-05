/* Converted from lsw2-cpp (func_02082b88) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;} Byte4;

typedef struct {
    s16 f00;
    s16 f02;} ShortPair;

typedef struct {
    u8 f00[8];} Byte8;

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    u8 pad[0x24];
    Vec3 pos;
    Vec3 scale;
    s16 r0;
    s16 r1;
    s16 r2;
    u8 gap[2];
    u8 f44;
    u8 f45;} Cfg;

typedef struct Model02082b88 {
    ds_ptr vtable;
    u8 pad_04[0xac];
    Vec3 pos;
    Vec3 scale;
    u8 pad_c8[9];
    u8 dirty;
    u8 pad_d2[6];
    u8 fd8[1];} Model02082b88;

typedef struct Info {
    u8 pad00[4];
    u16 f04;
    u16 f06;} Info;

typedef struct Self {
    u8 pad00[0x50];
    u8 f50[0xE4 - 0x50];
    ds_ptr model;
    u8 padE8[0xEC - 0xE8];
    s32 cur[17];
    u8 dirty;
    u8 pad131[3];
    ds_ptr tables[5];
    s32 count[5];} Self;

/*
 * Selects entry idx for one of self's slots. idx at or past count[slot] means "none" (-1).
 * Slots other than 4 store the index (none becomes 0) and set self->dirty when it changes.
 * Slot 4 (only when the index changes): sets dirty, calls the current model's slot-0x04
 * virtual (no args) and clears self->model, then calls func_02054c80 on self->f50 (first
 * Byte4 field 0 for none, 4 otherwise). For a real entry it looks up the table byte via
 * func_0208dad8, remaps id 0x276 to 0x1d9, allocates 0x1bc bytes (func_0205e80c) and
 * constructs the model with func_0200ff50 (zero position, 0x1000 scale config) into self->model,
 * applies func_0201ca1c(id) and the optional f06 value to its fd8 member, calls its
 * slot-0x24 virtual (0x62, 1, 1, 0) and sets a fixed position and a uniform 0x6000 scale.
 */
void func_02082b88(ds_ptr self_va, s32 slot, s32 idx) {
    Self *self = (self_va != 0u) ? DS_PTR(Self, self_va) : NULL;
    enum {
        MODEL_SLOT = 4,
        NO_ENTRY   = -1,
        MODEL_SIZE = 0x1bc,
        NO_VALUE   = 0xffff,
    };
    ds_ptr mark = ds_stack_mark();
    ds_ptr locals = ds_stack_alloc(0xa4u);

    if (idx >= self->count[slot]) {
        idx = NO_ENTRY;
    }
    if (slot == MODEL_SLOT) {
        ds_ptr pair_va = locals + 0x2cu;
        ds_ptr out_va = locals + 0x30u;
        ds_ptr pos_va = locals + 0x44u;
        ds_ptr values_va = locals + 0x50u;
        ds_ptr scale_va = locals + 0x38u;
        ds_ptr cfg_va = locals + 0x5cu;
        ds_ptr model_va;
        ds_ptr mem;
        Info *info;
        u16 id;
        u16 anim_id;

        if (idx == self->cur[slot]) {
            ds_stack_restore(mark);
            return;
        }
        self->cur[slot] = idx;
        self->dirty     = 1;
        model_va = self->model;
        if (model_va != 0u) {
            DS_VCALL(model_va, 0x4u, void (*)(ds_ptr), model_va);
        }
        self->model = 0u;
        if (idx == NO_ENTRY) {
            DS_PTR(ShortPair, pair_va)->f00 = 0x1b;
            DS_PTR(ShortPair, pair_va)->f02 = 5;
            /* ARM sp+0x14..0x17 bytes: 00 24 04 06 -> little-endian word 0x06042400. */
            func_02054c80(out_va, self_va + 0x50u, 0x59eu, 0x10du, 1u, 0x10u, 0u, 0u,
                          pair_va, (s32)0x06042400u);
            ds_stack_restore(mark);
            return;
        }
        DS_PTR(ShortPair, pair_va)->f00 = 0x1b;
        DS_PTR(ShortPair, pair_va)->f02 = 5;
        /* ARM sp+0x14..0x17 bytes: 04 24 04 06 -> little-endian word 0x06042404. */
        func_02054c80(out_va, self_va + 0x50u, 0x59eu, 0x10du, 1u, 0x10u, 0u, 0u,
                      pair_va, (s32)0x06042404u);
        info = DS_PTR(Info, func_0208dad8((u32) DS_FIELD_R(u8, self->tables[slot], (u32) idx)));
        id   = info->f04;
        if (id == 0x276u) {
            id = 0x1d9u;
        }
        mem = func_0205e80c(MODEL_SIZE, 3u, 4);
        if (mem != 0u) {
            Cfg *cfg = DS_PTR(Cfg, cfg_va);
            cfg->pos.x = 0;
            cfg->pos.y = 0;
            cfg->pos.z = 0;
            cfg->scale.x = 0x1000;
            cfg->scale.y = 0x1000;
            cfg->scale.z = 0x1000;
            cfg->r0 = 0;
            cfg->r1 = 0;
            cfg->r2 = 0;
            cfg->f44 = 1;
            cfg->f45 = 1;
            model_va = func_0200ff50(mem, 4, (s32) id, 1, cfg_va);
        } else {
            model_va = mem;
        }
        self->model = model_va;

        /* Two separate calls in the frozen ARM order (no nested evaluation). */
        anim_id = func_0201ca1c(id);
        func_020ab40c((s32) (model_va + 0xd8u), anim_id);
        func_0201c778(values_va);
        if (info->f06 != NO_VALUE) {
            func_0201c858(values_va, 0, info->f06);
        }
        func_020ab574(model_va + 0xd8u, values_va, 1);

        DS_VCALL(model_va, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32),
                 model_va, 0x62, 1, 1, 0);

        DS_PTR(Vec3, pos_va)->x = 0xe8000;
        DS_PTR(Vec3, pos_va)->y = 0x70000;
        DS_PTR(Vec3, pos_va)->z = (s32) (0x70000u - 0x138000u);
        if (DS_FIELD_R(s32, model_va, 0xb0) != 0xe8000 ||
            DS_FIELD_R(s32, model_va, 0xb4) != 0x70000 ||
            DS_FIELD_R(s32, model_va, 0xb8) != (s32) (0x70000u - 0x138000u)) {
            if ((model_va + 0xb0u) != pos_va) {
                DS_FIELD_W(s32, model_va, 0xb0, DS_FIELD_R(s32, pos_va, 0));
                DS_FIELD_W(s32, model_va, 0xb4, DS_FIELD_R(s32, pos_va, 4));
                DS_FIELD_W(s32, model_va, 0xb8, DS_FIELD_R(s32, pos_va, 8));
            }
            DS_FIELD_W(u8, model_va, 0xd1, 1);
        }

        DS_PTR(Vec3, scale_va)->x = 0x6000;
        DS_PTR(Vec3, scale_va)->y = 0x6000;
        DS_PTR(Vec3, scale_va)->z = 0x6000;
        if (DS_FIELD_R(s32, model_va, 0xbc) != 0x6000 ||
            DS_FIELD_R(s32, model_va, 0xc0) != 0x6000 ||
            DS_FIELD_R(s32, model_va, 0xc4) != 0x6000) {
            if ((model_va + 0xbcu) != scale_va) {
                DS_FIELD_W(s32, model_va, 0xbc, DS_FIELD_R(s32, scale_va, 0));
                DS_FIELD_W(s32, model_va, 0xc0, DS_FIELD_R(s32, scale_va, 4));
                DS_FIELD_W(s32, model_va, 0xc4, DS_FIELD_R(s32, scale_va, 8));
            }
            DS_FIELD_W(u8, model_va, 0xd1, 1);
        }
    } else {
        if (idx == NO_ENTRY) {
            idx = 0;
        }
        if (idx != self->cur[slot]) {
            self->cur[slot] = idx;
            self->dirty     = 1;
        }
    }
    ds_stack_restore(mark);
}
