/* Converted from lsw2-cpp (func_02072900) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 id;              /* 0x00 */
    u16 pad02[3];        /* 0x02 */
    u32 flags;           /* 0x08 */
    u16 pad0c;           /* 0x0c */
    u16 f0e;             /* 0x0e */
    u8 pad10[2];         /* 0x10 */
    u8 f12;              /* 0x12 */
} State;

typedef struct {
    u8 pad00[4];
    u16 name[10];        /* 0x04 */
    u16 length;          /* 0x18 */
    u8 pad1a[0x36];
} OwnerInfo;

enum {
    STATE_INITIALIZED = 1,
    INITIAL_ID_LIMIT  = 0xffff,
    PROCESS_TEXT_MODE = 7,
    SKIP_TEXT_MODE    = 9,
    WIDE_TEXT_BYTES   = 0x30,
    OWNER_BYTE_GROUPS = 6,
    SPECIAL_TEXT_ID   = 0x28d,
    MANAGER_REQUEST   = 4,
    ID_SHIFT          = 2
};

/* Prepare the requested text with the console owner's name substituted for
 * its first text placeholder, then pass its u16 character codes to the manager.
 * All locals whose address is passed to a DS function live in DS scratch. */
void func_02072900(s32 textId) {
    u16 characterCount;
    s32 characterIndex;
    u32 specialText;
    s32 managerValue;
    ds_ptr mark;
    ds_ptr wide_va;
    ds_ptr ownerBytes_va;
    ds_ptr textCtx_va;
    ds_ptr ownerInfo_va;
    u16 *wideText;
    u8 *ownerBytes;
    OwnerInfo *ownerInfo;
    u32 remainingGroups;
    u8 *nextByte;
    ds_ptr mgr_va;

    DS_GLOBAL(State, data_02104d20).f12 = 0;
    DS_GLOBAL(State, data_02104d20).f0e = 0;
    if (!(DS_GLOBAL(State, data_02104d20).flags & STATE_INITIALIZED)) {
        DS_GLOBAL(State, data_02104d20).id = (u16) func_02062b10(INITIAL_ID_LIMIT);
        DS_GLOBAL(State, data_02104d20).flags |= STATE_INITIALIZED;
    }
    while (func_020ad310() != PROCESS_TEXT_MODE && func_020ad310() != SKIP_TEXT_MODE) {
    }
    if (func_020ad310() != PROCESS_TEXT_MODE) {
        return;
    }

    mark         = ds_stack_mark();
    wide_va      = ds_stack_alloc(WIDE_TEXT_BYTES);
    ownerBytes_va = ds_stack_alloc(24u);
    textCtx_va   = ds_stack_alloc(48u);
    ownerInfo_va = ds_stack_alloc((u32)sizeof(OwnerInfo));
    wideText     = DS_PTR(u16, wide_va);
    ownerBytes   = DS_PTR(u8, ownerBytes_va);
    ownerInfo    = DS_PTR(OwnerInfo, ownerInfo_va);

    ds_memset(wide_va, 0, WIDE_TEXT_BYTES);
    remainingGroups = OWNER_BYTE_GROUPS;
    nextByte = ownerBytes;
    do {
        nextByte[0] = 0;
        nextByte[1] = 0;
        nextByte[2] = 0;
        nextByte[3] = 0;
        nextByte += 4;
    } while (--remainingGroups != 0);

    OS_GetOwnerInfo(ownerInfo_va);
    characterCount = ownerInfo->length;
    for (characterIndex = 0; characterIndex < characterCount; characterIndex++) {
        wideText[characterIndex] = ownerInfo->name[characterIndex];
    }
    func_02066b4c(wide_va, characterCount, ownerBytes_va);
    func_0206549c(textCtx_va);
    /* The helper writes placeholder entry zero, used by the @1 expansion. */
    func_02066168((s32) textCtx_va, (s32) ownerBytes_va);
    characterCount = (u16) func_020e0db0(func_02066470((s32) textCtx_va, textId));
    func_02066b84(func_02066470((s32) textCtx_va, textId), characterCount, wide_va);

    /* Include the terminator in the character-code count sent to slot 0x64. */
    mgr_va = DS_GLOBAL(ds_ptr, data_0210b348);
    DS_VCALL(mgr_va, 0x64u, void (*)(ds_ptr, ds_ptr, u32),
             mgr_va, wide_va, (u32) characterCount + 1u);
    managerValue = DS_VCALL(DS_GLOBAL(ds_ptr, data_0210b348), 0x38u,
                            s32 (*)(ds_ptr), DS_GLOBAL(ds_ptr, data_0210b348));

    DS_GLOBAL(State, data_02104d20).id++;
    specialText = (textId == SPECIAL_TEXT_ID) ? 1u : 0u;
    mgr_va = DS_GLOBAL(ds_ptr, data_0210b348);
    DS_VCALL(mgr_va, 0x0cu, void (*)(ds_ptr, s32, u32, s32),
             mgr_va, MANAGER_REQUEST,
             (u32) (u16) (specialText | ((u32) DS_GLOBAL(State, data_02104d20).id << ID_SHIFT)),
             managerValue);

    func_020654a8((s32) textCtx_va);
    ds_stack_restore(mark);
}
