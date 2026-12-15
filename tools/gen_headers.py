#!/usr/bin/env python3
"""Deterministic header generator for lsw2-native (Milestone M1).

Reads (READ-ONLY) from ../lsw2-cpp:
  - config/usa/**/symbols.txt and config/usa/arm9/lcf_symbols.txt
  - src/auto/*.{c,cpp} (plus branch/job sources from config/source_manifest.json)
  - include/m2c_protos.h

Generates:
  - include/ds_symbols.h  (compile-time 32-bit NDS symbol addresses for DS_ADDR)
  - include/game_protos.h (normalized 32-bit NDS ABI prototypes for all game & SDK fns)

Never modifies ../lsw2-cpp, ../lsw2port, or ../lsw2-repair-checkpoint.
"""
import argparse
import json
import re
import subprocess
import sys
from pathlib import Path

from function_names import DEFAULT_REGISTRY, load_registry, write_or_check_outputs

NATIVE_ROOT = Path(__file__).resolve().parent.parent
WS_ROOT = NATIVE_ROOT.parent
CPP_ROOT = WS_ROOT / "lsw2-cpp"
MANIFEST_PATH = NATIVE_ROOT / "config" / "source_manifest.json"
INCLUDE_DIR = NATIVE_ROOT / "include"

# DS function names that collide with host C/POSIX libc symbols.
# Renamed to ds_<name> in native C code and game_protos.h.
LIBC_COLLISIONS = {
    "main", "Entry", "abort", "exit", "fabs", "frexp", "ldexp", "modf",
    "memcpy", "memset", "memmove", "memcmp", "memchr",
    "strcpy", "strncpy", "strcat", "strncat", "strchr", "strrchr", "strstr",
    "strcmp", "strncmp", "strlen", "strspn", "strcspn", "strpbrk", "strtok",
    "sprintf", "snprintf", "vsprintf", "vsnprintf", "printf", "vprintf", "sscanf",
    "fprintf", "vfprintf", "fflush", "fopen", "fclose", "fread", "fwrite",
    "fseek", "ftell", "fgets", "fputs", "fgetc", "fputc", "puts", "putchar", "getchar",
    "wcstombs", "wctomb", "mbstowcs", "mbtowc", "mblen",
    "malloc", "calloc", "realloc", "free", "qsort", "bsearch", "abs", "labs",
    "div", "ldiv", "rand", "srand", "atoi", "atol", "strtol", "strtoul",
    "sin", "cos", "tan", "sqrt", "pow", "floor", "ceil", "fmod", "log", "exp",
    "atan", "atan2", "asin", "acos", "signal", "raise", "clock", "time",
}

# Well-known NitroSDK / BIOS SWI / MSL prototypes (overrides stale m2c_protos.h stubs).
KNOWN_HLE_PROTOS = {
    "FS_TryLoadTable": "u32 FS_TryLoadTable(ds_ptr buf, u32 size)",
    # BIOS SWIs
    "SoftReset": "void SoftReset(u32 reset_flags)",
    "Sqrt": "u32 Sqrt(u32 x)",
    "IntrWait": "void IntrWait(s32 clear_flag, u32 irq_mask)",
    "VBlankIntrWait": "void VBlankIntrWait(void)",
    "Halt": "void Halt(void)",
    "CpuSet": "void CpuSet(ds_ptr src, ds_ptr dst, u32 mode_cnt)",
    "CpuFastSet": "void CpuFastSet(ds_ptr src, ds_ptr dst, u32 mode_cnt)",
    "GetCRC16": "u16 GetCRC16(u16 initial, ds_ptr buf, u32 len)",
    "IsDebugger": "s32 IsDebugger(void)",
    "BitUnPack": "void BitUnPack(ds_ptr src, ds_ptr dst, ds_ptr info)",
    "LZ77UnCompReadNormalWrite8bit": "void LZ77UnCompReadNormalWrite8bit(ds_ptr src, ds_ptr dst)",
    "LZ77UnCompReadByCallbackWrite16bit": "s32 LZ77UnCompReadByCallbackWrite16bit(ds_ptr src, ds_ptr dst, ds_ptr param, ds_ptr cb)",
    "RLUnCompReadNormalWrite8bit": "void RLUnCompReadNormalWrite8bit(ds_ptr src, ds_ptr dst)",
    "RLUnCompReadByCallbackWrite16bit": "s32 RLUnCompReadByCallbackWrite16bit(ds_ptr src, ds_ptr dst, ds_ptr param, ds_ptr cb)",
    "HuffUnCompReadByCallback": "s32 HuffUnCompReadByCallback(ds_ptr src, ds_ptr dst, ds_ptr param, ds_ptr cb)",
    "WaitByLoop": "void WaitByLoop(s32 count)",
    "Div": "s32 Div(s32 num, s32 den)",
    "Mod": "s32 Mod(s32 num, s32 den)",
    # Common NitroSDK FX / MI / G3 / OS functions with incomplete m2c_protos.h stubs
    "FX_Div": "s32 FX_Div(s32 num, s32 den)",
    "FX_DivAsync": "void FX_DivAsync(s32 num, s32 den)",
    "FX_Inv": "s32 FX_Inv(s32 denom)",
    "FX_InvAsync": "void FX_InvAsync(s32 denom)",
    "FX_InvFx64c": "s64 FX_InvFx64c(s32 denom)",
    "FX_Sqrt": "s32 FX_Sqrt(s32 x)",
    "FX_InvSqrt": "s32 FX_InvSqrt(s32 x)",
    "FX_AtanIdx": "u16 FX_AtanIdx(s32 x)",
    "FX_Atan2Idx": "u16 FX_Atan2Idx(s32 y, s32 x)",
    "MIi_CpuSend32": "void MIi_CpuSend32(ds_ptr src, u32 dst_mmio, u32 size)",
    "MIi_CpuClear32": "void MIi_CpuClear32(u32 data, ds_ptr dst, u32 size)",
    "MIi_CpuClear16": "void MIi_CpuClear16(u16 data, ds_ptr dst, u32 size)",
    "MIi_CpuCopy32": "void MIi_CpuCopy32(ds_ptr src, ds_ptr dst, u32 size)",
    "MIi_CpuCopy16": "void MIi_CpuCopy16(ds_ptr src, ds_ptr dst, u32 size)",
    "MI_CpuCopy8": "void MI_CpuCopy8(ds_ptr src, ds_ptr dst, u32 size)",
    "MIi_CpuClearFast": "void MIi_CpuClearFast(u32 data, ds_ptr dst, u32 size)",
    "MIi_CpuCopyFast": "void MIi_CpuCopyFast(ds_ptr src, ds_ptr dst, u32 size)",
    "func_020cf27c": "void func_020cf27c(ds_ptr src, ds_ptr dst, u32 size)",
    # Harmonized NitroSDK NNS_G3dFuncSbcTable (0x02101498) & SHP internal handler ABIs
    "func_01ffb658": "void func_01ffb658(ds_ptr rs_va, u32 opt)",
    "func_01ffb680": "void func_01ffb680(ds_ptr rs_va, u32 opt)",
    "func_01ffbd40": "void func_01ffbd40(ds_ptr rs_va, u32 opt)",
    "func_01ffbe94": "void func_01ffbe94(ds_ptr rs_va, u32 opt)",
    "NNSi_G3dFuncSbc_BB": "void NNSi_G3dFuncSbc_BB(ds_ptr rs_va, u32 opt)",
    "NNSi_G3dFuncSbc_BBY": "void NNSi_G3dFuncSbc_BBY(ds_ptr rs_va, u32 opt)",
    "func_020c565c": "void func_020c565c(ds_ptr rs_va, u32 opt)",
    "func_020c5738": "void func_020c5738(ds_ptr rs_va, u32 opt)",
    "func_020c5a4c": "void func_020c5a4c(ds_ptr rs_va, u32 opt)",
    "NNSi_G3dFuncSbc_SHP_InternalDefault": "void NNSi_G3dFuncSbc_SHP_InternalDefault(ds_ptr rs_va, u32 opt, ds_ptr shp_va, u32 idx_shp)",
    "G3X_GetClipMtx": "s32 G3X_GetClipMtx(ds_ptr mtx_out)",
    "G3X_GetVectorMtx": "s32 G3X_GetVectorMtx(ds_ptr mtx_out)",
    "MTX_Copy44To43_": "void MTX_Copy44To43_(ds_ptr src, ds_ptr dst)",
    "OS_SetIrqFunction": "void OS_SetIrqFunction(u32 irq_bit, ds_ptr fn_va)",
    "OS_EnableIrqMask": "u32 OS_EnableIrqMask(u32 mask)",
    "OS_DisableIrqMask": "u32 OS_DisableIrqMask(u32 mask)",
    "OS_DisableInterrupts": "u32 OS_DisableInterrupts(void)",
    "OS_RestoreInterrupts": "u32 OS_RestoreInterrupts(u32 state)",
    "OS_EnableInterrupts": "u32 OS_EnableInterrupts(void)",
    "OS_GetVBlankCount": "u32 OS_GetVBlankCount(void)",
    "OS_SaveContext": "s32 OS_SaveContext(ds_ptr ctx)",
    "OS_LoadContext": "void OS_LoadContext(ds_ptr ctx)",
    "DC_FlushRange": "void DC_FlushRange(ds_ptr start, u32 size)",
    # Hand-written ARM asm functions (M2 native C11 rewrites)
    "func_01ff8000": "void func_01ff8000(ds_ptr src, ds_ptr dst, ds_ptr size_ptr)",
    "func_02001070": "void func_02001070(ds_ptr dst, ds_ptr src, u32 len, ds_ptr coeff, ds_ptr hist)",
    "func_02001084": "void func_02001084(ds_ptr dst, ds_ptr src, u32 len, ds_ptr coeff, ds_ptr hist)",
    # MSL libc-colliding functions (renamed ds_*)
    "memcpy": "ds_ptr ds_memcpy(ds_ptr dst, ds_ptr src, u32 n)",
    "memset": "ds_ptr ds_memset(ds_ptr dst, s32 c, u32 n)",
    "memcmp": "s32 ds_memcmp(ds_ptr a, ds_ptr b, u32 n)",
    "strcpy": "ds_ptr ds_strcpy(ds_ptr dst, ds_ptr src)",
    "strncpy": "ds_ptr ds_strncpy(ds_ptr dst, ds_ptr src, u32 n)",
    "strcat": "ds_ptr ds_strcat(ds_ptr dst, ds_ptr src)",
    "strchr": "ds_ptr ds_strchr(ds_ptr s, s32 c)",
    "sprintf": "s32 ds_sprintf(ds_ptr dst, ds_ptr fmt, ...)",
    "vsnprintf": "s32 ds_vsnprintf(ds_ptr dst, u32 n, ds_ptr fmt, ds_ptr ap)",
    "fabs": "f64 ds_fabs(f64 x)",
    "abort": "void ds_abort(void)",
    "exit": "void ds_exit(s32 status)",
    # ARM32 implicit r1/r2/r3 register-forwarding thunks/constructors verified against callers
    "func_02004b78": "void func_02004b78(ds_ptr obj, s32 arg1)",
    "func_02023c80": "ds_ptr func_02023c80(ds_ptr obj, s32 kind, u32 flags, ds_ptr transform)",
    "clearDataAndInstructionCache": "void clearDataAndInstructionCache(ds_ptr object, ds_ptr entry)",
    "func_0205e4f8": "ds_ptr func_0205e4f8(u32 size, u32 heap_index, s32 alignment)",
    "func_0205e540": "ds_ptr func_0205e540(u32 size, u32 heap_index, s32 alignment)",
    "func_0205e560": "ds_ptr func_0205e560(u32 heap_index, u32 size, s32 alignment)",
    "func_0205e80c": "ds_ptr func_0205e80c(u32 size, u32 heap_index, s32 alignment)",
    "func_0205e818": "ds_ptr func_0205e818(u32 size, u32 heap_index, s32 alignment)",
    "func_0205e824": "ds_ptr func_0205e824(u32 size)",
    "func_0205e838": "ds_ptr func_0205e838(u32 size)",
    "func_0200c85c": "void func_0200c85c(ds_ptr object, s32 slot)",
    "func_0208dad8": "ds_ptr func_0208dad8(u32 id)",
    "func_020b9304": "s32 func_020b9304(u32 handle)",
    # M3 Architect shared-prototype pass (ARM-verified against ../lsw2-cpp):
    # A. NitroSDK / MSL runtime / hand-asm routines
    "func_020e4600": "ds_ptr func_020e4600(ds_ptr ptr, u32 count, u32 elem_size, u32 cookie_size, ds_ptr ctor_va, ds_ptr dtor_va)",
    "func_020e46bc": "void func_020e46bc(ds_ptr ptr, u32 count, u32 elem_size, ds_ptr ctor_va, ds_ptr dtor_va)",
    "func_020dde64": "void func_020dde64(ds_ptr base, u32 count, u32 elem_size, ds_ptr cmp_fn, ds_ptr work_buf)",
    "func_020cf544": "void func_020cf544(ds_ptr src, ds_ptr dst)",
    "DC_InvalidateRange": "void DC_InvalidateRange(ds_ptr start, u32 size)",
    "DC_StoreRange": "void DC_StoreRange(ds_ptr start, u32 size)",
    "OS_SpinWait": "void OS_SpinWait(u32 cycles)",
    "NNS_G3dAllocAnmObj": "ds_ptr NNS_G3dAllocAnmObj(ds_ptr allocator, ds_ptr res_anm, ds_ptr res_mdl)",
    "func_020c61d4": "void func_020c61d4(ds_ptr allocator, ds_ptr obj)",
    "GX_GetSizeOfTex": "u32 GX_GetSizeOfTex(void)",
    "GX_GetSizeOfTexPltt": "u32 GX_GetSizeOfTexPltt(void)",
    "MB_StartParentFromIdle": "s32 MB_StartParentFromIdle(s32 channel)",
    "func_020dc470": "s32 func_020dc470(ds_ptr work, ds_ptr user, s32 group, s32 tag, s32 dma)",
    "func_02000e0c": "void func_02000e0c(ds_ptr dst, ds_ptr src, u32 len, ds_ptr coeff, ds_ptr hist)",
    "func_02000e20": "void func_02000e20(ds_ptr dst, ds_ptr src, u32 len, ds_ptr coeff, ds_ptr hist)",
    # B. Game hand-asm functions previously parsed as (void)
    "func_0200aef8": "s32 func_0200aef8(ds_ptr a, ds_ptr b, s32 radius)",
    "func_0200f5d0": "s32 func_0200f5d0(ds_ptr a, ds_ptr b, s32 radius, ds_ptr out_dist_sq)",
    "func_0201eec4": "s32 func_0201eec4(ds_ptr a, ds_ptr b, s32 radius)",
    "func_0204a400": "void func_0204a400(ds_ptr arg0, ds_ptr arg1, s32 arg2)",
    "func_02055d0c": "void func_02055d0c(ds_ptr src, ds_ptr dst1, ds_ptr dst2, s32 size)",
    # C. Tail-call / constructor return values previously typed void
    "func_02065be8": "s32 func_02065be8(ds_ptr ctx, s32 tile, s32 x, s32 y, ds_ptr text, s32 align)",
    "func_0205ab1c": "ds_ptr func_0205ab1c(u16 id)",
    "func_0205ab30": "ds_ptr func_0205ab30(u16 id)",
    "func_0205ab44": "ds_ptr func_0205ab44(u16 id)",
    "func_0205ab58": "ds_ptr func_0205ab58(u16 id)",
    "func_020b8f70": "s32 func_020b8f70(s32 arg0, s32 arg1)",
    "func_020b9584": "ds_ptr func_020b9584(u16 arg0, ds_ptr arg1)",
    "func_020b95bc": "ds_ptr func_020b95bc(u16 arg0, ds_ptr arg1)",
    "func_020abe14": "ds_ptr func_020abe14(ds_ptr arg0, ds_ptr arg1, s32 arg2)",
    "func_02063418": "s32 func_02063418(s32 arg0)",
    "func_02090688": "s32 func_02090688(ds_ptr arg0, s32 arg1, s32 arg2)",
    "func_020906ec": "u8 func_020906ec(ds_ptr arg0, s32 arg1)",
    "func_020af088": "u32 func_020af088(ds_ptr callback, u16 channel)",
    "func_0205c0bc": "ds_ptr func_0205c0bc(ds_ptr self)",
    "func_02055474": "u32 func_02055474(ds_ptr arg0, ds_ptr arg1, ds_ptr arg2, u32 arg3)",
    # D. Implicit register-forwarding thunks & derived Entity constructors
    "func_02018200": "void func_02018200(ds_ptr arg0, ds_ptr arg1, s32 arg2)",
    "func_0201811c": "void func_0201811c(ds_ptr arg0, ds_ptr arg1, ds_ptr arg2, s32 arg3)",
    "func_02004b68": "s32 func_02004b68(ds_ptr arg0, ds_ptr arg1, ds_ptr arg2, s32 arg3)",
    "func_02093c9c": "void func_02093c9c(ds_ptr arg0, s32 arg1)",
    "func_02090668": "ds_ptr func_02090668(ds_ptr arg0, u32 arg1, u32 arg2)",
    "func_0201c7a0": "ds_ptr func_0201c7a0(ds_ptr arg0, ds_ptr arg1)",
    "func_02053a9c": "s16 func_02053a9c(ds_ptr arg0)",
    "func_02088b78": "void func_02088b78(ds_ptr arg0)",
    "func_020acbc4": "void func_020acbc4(ds_ptr arg0, u16 arg1)",
    "func_02059fa8": "void func_02059fa8(ds_ptr arr, u32 n)",
    "func_020833b0": "s32 func_020833b0(ds_ptr arg0, s32 arg1)",
    "func_0202f784": "ds_ptr func_0202f784(ds_ptr arg0, u32 arg1)",
    "func_0201ef28": "ds_ptr func_0201ef28(ds_ptr obj, u32 kind, u32 flags, ds_ptr transform)",
    "func_0201f5d0": "ds_ptr func_0201f5d0(ds_ptr obj, u32 kind, u32 flags, ds_ptr transform)",
    "func_0201fb68": "ds_ptr func_0201fb68(ds_ptr obj, u32 kind, u32 flags, ds_ptr transform)",
    "func_0202020c": "ds_ptr func_0202020c(ds_ptr obj, u32 kind, u32 flags, ds_ptr transform)",
    "func_02020ba8": "ds_ptr func_02020ba8(ds_ptr obj, u32 kind, u32 flags, ds_ptr transform)",
    # E. C++ methods / trailing arg verified loaded in ARM callers
    "func_02087044": "void func_02087044(ds_ptr self)",
    "func_02087088": "void func_02087088(ds_ptr self)",
    "func_02060198": "s32 func_02060198(ds_ptr self)",
    "func_02088968": "void func_02088968(ds_ptr self)",
    "func_020ace38": "void func_020ace38(ds_ptr self)",
    "func_0206325c": "void func_0206325c(ds_ptr self)",
    "func_02068780": "s32 func_02068780(ds_ptr self)",
    "func_0207086c": "void func_0207086c(ds_ptr self)",
    "func_020ac680": "void func_020ac680(ds_ptr self)",
    "func_0207f4c4": "void func_0207f4c4(ds_ptr self)",
    "func_020bb488": "void func_020bb488(s32 channel, s32 tag)",
    "func_02075b34": "void func_02075b34(ds_ptr vec, u32 new_cap, u32 alloc_tag)",
    # F. Multi-word by-value struct & soft-double ARM ABI corrections
    "func_02007f24": "void func_02007f24(ds_ptr out_va, f64 val)",
    "func_0201a934": "void func_0201a934(ds_ptr obj, s32 size_x, s32 size_y, u16 c)",
    "func_02096828": "ds_ptr func_02096828(ds_ptr factory, ds_vec3 v1, ds_vec3 v2, u32 type, u8 a, u8 b)",
    "func_020b8fa4": "s32 func_020b8fa4(s32 arg0, ds_vec3 arg1, s32 arg2)",
    "func_020bb4fc": "s32 func_020bb4fc(u16 id, u16 flags, s32 a2, s32 a3, ds_vec3 arg, s32 a5)",
    "func_020ba9f0": "s32 func_020ba9f0(u16 id, ds_vec3 arg)",
    "func_020bace0": "void func_020bace0(ds_ptr src, ds_vec3 arg)",
    # G. M3 Architect D1 ABI pass (26 ARM-verified prototypes: 25 D1 targets + callee func_02063444)
    # G1. Derived Entity constructors calling func_02011384 (sole caller: func_02015138.s)
    "func_0201d98c": "ds_ptr func_0201d98c(ds_ptr obj, u32 kind, u32 flags, ds_ptr transform)",
    "func_02021c00": "ds_ptr func_02021c00(ds_ptr obj, u32 kind, u32 flags, ds_ptr transform)",
    "func_020240b0": "ds_ptr func_020240b0(ds_ptr obj, u32 kind, u32 flags, ds_ptr transform)",
    "func_0202526c": "ds_ptr func_0202526c(ds_ptr obj, u32 kind, u32 flags, ds_ptr transform)",
    # G2. Direct-called constructors/wrappers & return-value fix (func_02063444)
    "func_0201c1f8": "ds_ptr func_0201c1f8(ds_ptr arg0, s32 arg1)",
    "func_02044e54": "ds_ptr func_02044e54(ds_ptr arg0, s32 arg1, s32 arg2)",
    "func_02062e2c": "s32 func_02062e2c(s32 arg0)",
    "func_02063444": "s32 func_02063444(s32 arg0)",
    "func_02073750": "void func_02073750(ds_ptr arg0)",
    "func_02089a6c": "void func_02089a6c(ds_ptr arg0)",
    "func_0208dd20": "ds_ptr func_0208dd20(u32 arg0)",
    # G3. Vtable-dispatched methods & tail-call thunks forwarding entry r0..r2
    "func_0200ca20": "void func_0200ca20(ds_ptr arg0, s32 arg1, s32 arg2)",
    "func_0204c508": "s32 func_0204c508(ds_ptr arg0, ds_ptr arg1)",
    "func_0204d1bc": "s32 func_0204d1bc(ds_ptr arg0, ds_ptr arg1)",
    "func_0204f728": "s32 func_0204f728(ds_ptr arg0, ds_ptr arg1)",
    "func_020507c0": "s32 func_020507c0(ds_ptr arg0, ds_ptr arg1)",
    "func_0205d488": "ds_ptr func_0205d488(ds_ptr arg0, s32 arg1)",
    "func_0206d2e0": "void func_0206d2e0(ds_ptr arg0)",
    "func_0206d6c0": "void func_0206d6c0(ds_ptr arg0)",
    "func_02070c90": "void func_02070c90(ds_ptr arg0)",
    "func_020763b4": "void func_020763b4(ds_ptr arg0)",
    "func_02077164": "void func_02077164(ds_ptr arg0)",
    "func_02097bcc": "void func_02097bcc(ds_ptr arg0, ds_ptr arg1)",
    "func_02098b5c": "void func_02098b5c(ds_ptr arg0)",
    "func_0209c900": "void func_0209c900(ds_ptr arg0)",
    "func_020adc88": "s32 func_020adc88(ds_ptr self, s32 enabled)",
    # H. M3 Architect Slice 1 — Part A (24 D2 review-held/BLOCKED) & Part B (ABI Pass #2)
    # H1. Part A callee & factory return fixes
    "func_0203b698": "ds_ptr func_0203b698(ds_ptr arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7)",
    "SND_RecvCommandReply": "ds_ptr SND_RecvCommandReply(u32 flags)",
    "func_0202e6f8": "ds_ptr func_0202e6f8(s32 arg0)",
    "func_0202e794": "ds_ptr func_0202e794(s32 arg0)",
    "func_0202e838": "ds_ptr func_0202e838(s32 arg0)",
    # H2. Part B SDK / runtime / constructor / void-wrapper return fixes
    "WM_StartParent": "s32 WM_StartParent(ds_ptr callback)",
    "func_020d2cbc": "s32 func_020d2cbc(ds_ptr file, ds_ptr dst, s32 len)",
    "_ll_udiv": "u64 _ll_udiv(u64 num, u64 den)",
    "func_0202bdb4": "ds_ptr func_0202bdb4(ds_ptr arg0, s32 arg1, s32 arg2)",
    "func_0202cb90": "ds_ptr func_0202cb90(ds_ptr arg0, s32 arg1, s8 arg2)",
    "func_020327ec": "ds_ptr func_020327ec(ds_ptr arg0, s32 arg1, s16 arg2, s8 arg3)",
    "func_0202dc70": "ds_ptr func_0202dc70(s32 arg0, s32 arg1, s32 arg2)",
    "func_020601d8": "void func_020601d8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4)",
    "func_02066118": "void func_02066118(s32 arg0, s32 arg1, s32 arg2, s32 arg3)",
    "func_0209f53c": "void func_0209f53c(s32 arg0, u32 arg1)",
    "func_02090d58": "void func_02090d58(ds_ptr arg0)",
    # H3. Part B zero-arg fix
    "func_020ba7e0": "void func_020ba7e0(void)",
    # H4. Part B C++ unused-this / trailing-arg methods verified loaded in ARM callers
    "func_02062e18": "void func_02062e18(ds_ptr self)",
    "func_020680d0": "void func_020680d0(ds_ptr self)",
    "func_02077170": "void func_02077170(ds_ptr self)",
    "func_0208c608": "void func_0208c608(ds_ptr self)",
    "func_02095e88": "void func_02095e88(ds_ptr self)",
    "func_020b3af4": "void func_020b3af4(ds_ptr self)",
    "func_020b3af8": "void func_020b3af8(ds_ptr self)",
    "func_020b3afc": "void func_020b3afc(ds_ptr self, s32 flag)",
    "func_02088198": "void func_02088198(ds_ptr self)",
    "func_0208ce8c": "void func_0208ce8c(ds_ptr self)",
    "func_0208f014": "void func_0208f014(ds_ptr self)",
    "func_020af0a8": "ds_ptr func_020af0a8(u16 id)",
    "func_02062fbc": "void func_02062fbc(s32 reason)",
    "func_02012650": "void func_02012650(ds_ptr self, ds_ptr other)",
    "func_02093eac": "void func_02093eac(ds_ptr vec, u32 new_cap, u32 alloc_tag)",
    "func_02075710": "void func_02075710(ds_ptr vec, ds_ptr elem, u32 alloc_tag)",
    "func_020a6f3c": "u8 func_020a6f3c(ds_ptr self, s32 lo, s32 hi)",
    "func_02085e74": "void func_02085e74(ds_ptr self, s8 arg1, s8 arg2, s32 arg3)",
    "func_0207d094": "void func_0207d094(ds_ptr self, s32 arg1)",
    "func_0207e8ac": "void func_0207e8ac(ds_ptr self, s32 arg1)",
    "func_02012458": "void func_02012458(ds_ptr self, ds_ptr other)",
    "func_02088f00": "s32 func_02088f00(ds_ptr self)",
    "func_0208926c": "s32 func_0208926c(ds_ptr self)",
    "func_02089ba8": "void func_02089ba8(ds_ptr self)",
    "func_02095854": "void func_02095854(ds_ptr self)",
    "func_02075698": "void func_02075698(ds_ptr vec, u32 n, u32 alloc_tag)",
    # H5. Part B derived Entity ctor, 2x ds_vec3 path helper, and 8 vtable deserializers
    "func_020257cc": "ds_ptr func_020257cc(ds_ptr obj, u32 kind, u32 flags, ds_ptr transform)",
    "func_020a6cac": "void func_020a6cac(ds_ptr self, ds_ptr out, s32 t, ds_vec3 a, ds_vec3 b, ds_ptr list)",
    "func_020bdcfc": "ds_ptr func_020bdcfc(ds_ptr self, ds_ptr in_va)",
    "func_020be7e8": "ds_ptr func_020be7e8(ds_ptr self, ds_ptr in_va)",
    "func_020be9f8": "ds_ptr func_020be9f8(ds_ptr self, ds_ptr in_va)",
    "func_020bedd4": "ds_ptr func_020bedd4(ds_ptr self, ds_ptr in_va)",
    "func_020bf3d4": "ds_ptr func_020bf3d4(ds_ptr self, ds_ptr in_va)",
    "func_020bf638": "ds_ptr func_020bf638(ds_ptr self, ds_ptr in_va)",
    "func_020bf788": "ds_ptr func_020bf788(ds_ptr self, ds_ptr in_va)",
    "func_020bff38": "ds_ptr func_020bff38(ds_ptr self, ds_ptr in_va)",
    # I. M3 Architect Closeout (25 ARM-verified prototypes)
    # I1. Tail-call / factory return values previously typed void
    "func_01ff9d4c": "s32 func_01ff9d4c(ds_ptr arg0, ds_ptr arg1)",
    "func_0202dcfc": "ds_ptr func_0202dcfc(ds_ptr arg0)",
    "func_0202e088": "ds_ptr func_0202e088(ds_ptr arg0, s32 arg1)",
    "func_0202e434": "ds_ptr func_0202e434(ds_ptr arg0)",
    "func_0202e644": "ds_ptr func_0202e644(ds_ptr arg0)",
    "func_0203ffbc": "ds_ptr func_0203ffbc(ds_ptr arg0)",
    "func_0208d874": "s32 func_0208d874(s32 arg0, ds_ptr arg1)",
    "func_020b9360": "s32 func_020b9360(s32 arg0)",
    # I2. Derived Entity constructors forwarding r0..r3 to func_02011384 (sole caller: func_02015138)
    "func_0201e2ec": "ds_ptr func_0201e2ec(ds_ptr obj, u32 kind, u32 flags, ds_ptr transform)",
    "func_020207fc": "ds_ptr func_020207fc(ds_ptr obj, u32 kind, u32 flags, ds_ptr transform)",
    "func_020215a0": "ds_ptr func_020215a0(ds_ptr obj, u32 kind, u32 flags, ds_ptr transform)",
    "func_02022138": "ds_ptr func_02022138(ds_ptr obj, u32 kind, u32 flags, ds_ptr transform)",
    "func_02023870": "ds_ptr func_02023870(ds_ptr obj, u32 kind, u32 flags, ds_ptr transform)",
    # I3. 2-arg ctor dropping phantom 3rd arg (forwards r0, r1 to func_0204c6e8; sole caller: func_02031214)
    "func_0204c6b8": "ds_ptr func_0204c6b8(ds_ptr arg0, ds_ptr arg1)",
    # I4. C++ unused-this / trailing-arg methods & empty stubs explicitly loaded in ARM callers
    "func_02017bcc": "void func_02017bcc(ds_ptr self, s32 arg1)",
    "func_0201ae44": "void func_0201ae44(ds_ptr self, s32 arg1)",
    "func_020265e4": "void func_020265e4(ds_ptr self, s32 arg1, ...)",
    "func_0202abbc": "void func_0202abbc(ds_ptr self, ds_ptr arg1)",
    "func_02068060": "void func_02068060(ds_ptr self)",
    "func_020709d4": "void func_020709d4(ds_ptr self)",
    "func_020707a4": "void func_020707a4(ds_ptr self)",
    "func_0208816c": "void func_0208816c(ds_ptr self)",
    "func_020ac9ec": "void func_020ac9ec(ds_ptr self)",
    "func_020ad218": "void func_020ad218(ds_ptr self, s32 seed)",
    "func_020ad308": "void func_020ad308(ds_ptr self)",
    # J. M5 PRNG & arg-type fixes
    "func_02062d10": "u32 func_02062d10(void)",
    "func_02018010": "s32 func_02018010(ds_ptr, ds_ptr, u16)",
    # K. M5 2-arg deserializer callbacks in 0x020c0xxx
    "func_020c0434": "ds_ptr func_020c0434(ds_ptr self, ds_ptr in_va)",
    "func_020c06e4": "ds_ptr func_020c06e4(ds_ptr self, ds_ptr in_va)",
    "func_020c088c": "ds_ptr func_020c088c(ds_ptr self, ds_ptr in_va)",
    # L. M5 return-value fix for func_02061194 -> obj->fb4 in func_0209f640
    "func_02061194": "ds_ptr func_02061194(ds_ptr, u32, ds_ptr)",
}

IDENT_RE = re.compile(r"^[A-Za-z_][A-Za-z0-9_]*$")


def load_all_symbols():
    """Return (all_syms: dict[name->addr], fn_syms: dict[name->addr])."""
    all_syms = {}
    fn_syms = {}
    usa_dir = CPP_ROOT / "config" / "usa"

    for sf in sorted(usa_dir.rglob("symbols.txt")):
        for line in sf.read_text(errors="replace").splitlines():
            m = re.match(r"(\S+)\s+(kind:\S+)\s+.*addr:0x([0-9a-fA-F]+)", line)
            if not m:
                continue
            name, kind, addr = m.group(1), m.group(2), int(m.group(3), 16)
            if not IDENT_RE.match(name):
                continue
            all_syms[name] = addr
            if kind.startswith("kind:function"):
                fn_syms[name] = addr

    lcf = usa_dir / "arm9" / "lcf_symbols.txt"
    if lcf.is_file():
        for line in lcf.read_text(errors="replace").splitlines():
            m = re.match(r"([A-Za-z_][A-Za-z0-9_]*)\s*=\s*0x([0-9a-fA-F]+);", line)
            if m:
                all_syms.setdefault(m.group(1), int(m.group(2), 16))

    # Add linker-provided region symbols used in src/auto/
    all_syms.setdefault("SDK_AUTOLOAD_ITCM_START", 0x01FF8000)
    all_syms.setdefault("SDK_AUTOLOAD_DTCM_START", 0x027E0000)
    all_syms.setdefault("SDK_AUTOLOAD_DTCM_END", 0x027E4000)

    # Add any data_XXXXXXXX referenced in src/auto/ whose address is in its name
    for p in (CPP_ROOT / "src" / "auto").glob("*.c*"):
        txt = p.read_text(errors="replace")
        for m in re.findall(r"\bdata_([0-9a-f]{8})\b", txt):
            sym = f"data_{m}"
            all_syms.setdefault(sym, int(m, 16))

    return all_syms, fn_syms


def strip_comments(text):
    text = re.sub(r"/\*.*?\*/", " ", text, flags=re.S)
    text = re.sub(r"//[^\n]*", "", text)
    return text


def infer_local_typedefs(clean_text):
    """Inspect local typedef structs/scalars in a TU to classify by-value types."""
    tmap = {}
    # Simple typedef aliases: typedef s32 Fx;
    for m in re.finditer(r"\btypedef\s+((?:unsigned\s+|signed\s+|volatile\s+|const\s+)*[A-Za-z_]\w*(?:\s*\*+)?)\s+([A-Za-z_]\w*)\s*;", clean_text):
        src, dst = m.group(1).strip(), m.group(2).strip()
        if "*" in src:
            tmap[dst] = "ds_ptr"
        else:
            tmap[dst] = normalize_scalar_tokens(src)

    # Struct typedefs: typedef struct [Tag] { ... } Name;
    for m in re.finditer(r"\btypedef\s+struct\s*(?:[A-Za-z_]\w*)?\s*\{([^}]*)\}\s*([A-Za-z_]\w*)\s*;", clean_text):
        body, name = m.group(1), m.group(2)
        fields = [f.strip() for f in body.split(";") if f.strip()]
        # Count scalar fields
        if len(fields) == 1:
            f0 = fields[0]
            if "*" in f0:
                tmap[name] = "ds_ptr"
            elif re.search(r"\b(?:u16|s16|short)\b", f0):
                tmap[name] = "u16" if "u16" in f0 or "unsigned" in f0 else "s16"
            elif re.search(r"\b(?:u8|s8|char)\b", f0):
                tmap[name] = "u8" if "u8" in f0 or "unsigned" in f0 else "s8"
            elif re.search(r"\b(?:s32|u32|int|long|M2C_UNK)\b", f0) and "[" not in f0:
                tmap[name] = "u32" if ("u32" in f0 or "unsigned" in f0) else "s32"
        elif len(fields) == 3 and all(re.search(r"\b(?:s32|u32|fx32|int|long)\b", f) and "*" not in f and "[" not in f for f in fields):
            tmap[name] = "ds_vec3"
        elif len(fields) == 1 and re.search(r"\b(?:s32|u32)\b.*\[\s*3\s*\]", fields[0]):
            tmap[name] = "ds_vec3"
    return tmap


def normalize_scalar_tokens(type_str):
    s = re.sub(r"\b(const|volatile|register|static|inline|extern|struct|enum|union)\b", " ", type_str)
    s = " ".join(s.split())
    mapping = {
        "void": "void",
        "s8": "s8", "signed char": "s8", "char": "s8", "int8_t": "s8", "vs8": "s8",
        "u8": "u8", "unsigned char": "u8", "uint8_t": "u8", "vu8": "u8",
        "s16": "s16", "short": "s16", "signed short": "s16", "int16_t": "s16", "fx16": "s16", "vs16": "s16",
        "u16": "u16", "unsigned short": "u16", "uint16_t": "u16", "vu16": "u16",
        "s32": "s32", "int": "s32", "signed int": "s32", "signed": "s32", "long": "s32", "signed long": "s32",
        "int32_t": "s32", "M2C_UNK": "s32", "fx32": "s32", "BOOL": "s32", "bool": "s32", "vs32": "s32",
        "u32": "u32", "unsigned": "u32", "unsigned int": "u32", "unsigned long": "u32",
        "uint32_t": "u32", "size_t": "u32", "ds_ptr": "ds_ptr", "vu32": "u32",
        "s64": "s64", "long long": "s64", "signed long long": "s64", "int64_t": "s64", "fx64": "s64", "fx64c": "s64", "vs64": "s64",
        "u64": "u64", "unsigned long long": "u64", "uint64_t": "u64", "vu64": "u64",
        "f32": "f32", "float": "f32",
        "f64": "f64", "double": "f64",
        "ds_vec3": "ds_vec3",
    }
    if s in mapping:
        return mapping[s]
    return None


def normalize_type(raw_type, local_typedefs, is_return=False):
    t = raw_type.strip()
    if not t:
        return "void" if is_return else "s32"
    if t == "...":
        return "..."
    # Function pointer or pointer or array decays to 32-bit ds_ptr
    if "*" in t or "[" in t or "(" in t:
        return "ds_ptr"
    norm = normalize_scalar_tokens(t)
    if norm is not None:
        return norm
    # Strip qualifiers and check local typedefs
    toks = [x for x in re.findall(r"[A-Za-z_]\w*", t) if x not in ("const", "volatile", "register", "struct", "enum", "union")]
    if toks:
        base = toks[0]
        if base in local_typedefs and local_typedefs[base] is not None:
            return local_typedefs[base]
        if base in ("Vec", "Vec3", "VecFx32", "UnkTriple"):
            return "ds_vec3"
        if base in ("UnkVal", "Scalar", "Fx", "Fx32"):
            return "s32"
        if base in ("HalfVal",):
            return "s16"
    # Fallback for unknown 32-bit scalar/enum typedefs
    return "s32"


def split_param_list(params_str):
    """Split comma-separated parameter list respecting nested parens."""
    params = []
    cur = []
    depth = 0
    for ch in params_str:
        if ch == "(":
            depth += 1
            cur.append(ch)
        elif ch == ")":
            depth -= 1
            cur.append(ch)
        elif ch == "," and depth == 0:
            params.append("".join(cur).strip())
            cur = []
        else:
            cur.append(ch)
    tail = "".join(cur).strip()
    if tail:
        params.append(tail)
    return params


def strip_param_name(param):
    """Extract only the type portion of a C parameter declaration."""
    p = param.strip()
    if p in ("", "void", "..."):
        return p
    if "(" in p and "*" in p:
        # Function pointer parameter -> ds_ptr
        return "void *"
    if "[" in p:
        return "void *"
    # Pointer parameter: anything with '*' becomes ds_ptr anyway
    if "*" in p:
        return "void *"
    # Non-pointer: remove trailing parameter identifier if present
    toks = p.split()
    if len(toks) >= 2:
        # Check if full string is already a multi-word primitive (e.g. "unsigned int", "long long")
        if normalize_scalar_tokens(p) is not None:
            return p
        # Otherwise drop the last token (the variable name)
        cand = " ".join(toks[:-1])
        return cand
    return p


def extract_fn_def_proto(text, name):
    """Parse `<ret> <name>(<params>) {` from source text and normalize to NDS ABI."""
    clean = strip_comments(text)
    tmap = infer_local_typedefs(clean)

    # Match optional extern "C" and return type up to function name + params + '{'
    pat = re.compile(
        rf"(?:^|\n)[ \t]*(?:extern\s+\"C\"\s+)?([A-Za-z_][\w\s\*]*?)\b{re.escape(name)}\s*\(([^;{{}}]*)\)\s*\{{",
        re.M,
    )
    m = pat.search(clean)
    if not m:
        return None
    ret_raw = m.group(1).strip()
    # Reject control-flow false positives or static helpers
    if re.search(r"\bstatic\b", ret_raw):
        return None
    ret_type = normalize_type(ret_raw, tmap, is_return=True)

    params_raw = m.group(2).strip()
    if not params_raw or params_raw == "void":
        norm_params = ["void"]
    else:
        norm_params = []
        for p in split_param_list(params_raw):
            p = p.strip()
            if p == "...":
                # Keep variadic marker only if needed; mwccarm register-save variadics
                # in decomp still accept extra args when called with more args.
                norm_params.append("...")
            else:
                pt = strip_param_name(p)
                norm_params.append(normalize_type(pt, tmap, is_return=False))

    c_name = f"ds_{name}" if name in LIBC_COLLISIONS else name
    return f"{ret_type} {c_name}({', '.join(norm_params)})"


def load_m2c_protos():
    """Parse ../lsw2-cpp/include/m2c_protos.h into name -> normalized proto."""
    protos = {}
    pfile = CPP_ROOT / "include" / "m2c_protos.h"
    if not pfile.is_file():
        return protos
    for line in pfile.read_text(errors="replace").splitlines():
        s = line.strip()
        if not s or s.startswith("#") or s.startswith("/") or s.startswith("/*"):
            continue
        m = re.match(r"^([A-Za-z_][\w\s\*]*?)\b([A-Za-z_]\w*)\s*\(([^;]*)\)\s*;$", s)
        if not m:
            continue
        ret_raw, name, params_raw = m.group(1).strip(), m.group(2), m.group(3).strip()
        ret_type = normalize_type(ret_raw, {}, is_return=True)
        if not params_raw or params_raw == "void":
            norm_params = ["void"]
        else:
            norm_params = []
            for p in split_param_list(params_raw):
                p = p.strip()
                if p == "...":
                    norm_params.append("...")
                else:
                    norm_params.append(normalize_type(strip_param_name(p), {}, is_return=False))
        c_name = f"ds_{name}" if name in LIBC_COLLISIONS else name
        protos[name] = f"{ret_type} {c_name}({', '.join(norm_params)})"
    return protos


def load_source_text_from_manifest_entry(entry):
    tier = entry["source_tier"]
    ref = entry["source_ref"]
    if not ref:
        return None
    if tier in ("head", "job"):
        p = Path(ref)
        return p.read_text(errors="replace") if p.is_file() else None
    if tier == "branch":
        br, rel = ref.split(":", 1)
        try:
            return subprocess.check_output(
                ["git", "-C", str(CPP_ROOT), "show", f"{br}:{rel}"],
                stderr=subprocess.DEVNULL,
            ).decode(errors="replace")
        except subprocess.CalledProcessError:
            return None
    return None


def load_callsite_protos() -> dict:
    """Scan ../lsw2-cpp/src/auto/* for extern function prototypes (fallback for SDK/asm fns)."""
    callsite = {}
    for p in sorted((CPP_ROOT / "src" / "auto").glob("*.c*")):
        if p.suffix not in (".c", ".cpp"):
            continue
        clean = strip_comments(p.read_text(errors="replace"))
        for line in clean.splitlines():
            s = line.strip()
            if not s.endswith(";") or s.startswith(("return ", "if ", "while ", "for ")):
                continue
            m = re.match(
                r'^(?:extern\s+(?:"C"\s+)?)?([A-Za-z_][\w\s\*]*?)\b([A-Za-z_]\w*)\s*\(([^;()]*)\)\s*;$',
                s,
            )
            if not m:
                continue
            ret_raw, name, params_raw = m.group(1).strip(), m.group(2), m.group(3).strip()
            if ret_raw in ("return", "goto", "else") or not params_raw:
                continue
            ret_type = normalize_type(ret_raw, {}, is_return=True)
            if params_raw == "void":
                norm_params = ["void"]
            else:
                norm_params = [
                    "..." if pr.strip() == "..." else normalize_type(strip_param_name(pr), {}, is_return=False)
                    for pr in split_param_list(params_raw)
                ]
            c_name = f"ds_{name}" if name in LIBC_COLLISIONS else name
            proto = f"{ret_type} {c_name}({', '.join(norm_params)})"
            # Prefer a declaration with explicit parameters over a void-only one
            if name not in callsite or "(void)" in callsite[name]:
                callsite[name] = proto
    return callsite


def render_headers(registry_path=DEFAULT_REGISTRY):
    all_syms, fn_syms = load_all_symbols()

    # 1. Keep original DS symbols/addresses independent of native naming.
    sym_lines = [
        "/*",
        " * AUTO-GENERATED by tools/gen_headers.py — DO NOT EDIT BY HAND.",
        " * Compile-time 32-bit NDS virtual addresses for DS_ADDR(sym) / DS_GLOBAL(T, sym).",
        " */",
        "#ifndef LSW2_DS_SYMBOLS_H",
        "#define LSW2_DS_SYMBOLS_H",
        "",
    ]
    for name in sorted(all_syms.keys()):
        sym_lines.append(f"#define ds_sym_addr_{name} 0x{all_syms[name]:08x}u")
    sym_lines += ["", "#endif /* LSW2_DS_SYMBOLS_H */", ""]

    # 2. Extract prototypes for every function symbol
    m2c_protos = load_m2c_protos()
    callsite_protos = load_callsite_protos()
    manifest = json.loads(MANIFEST_PATH.read_text())
    manifest_by_name = {f["name"]: f for f in manifest["functions"]}

    # Also scan ALL src/auto/* files (including SDK functions >= 0x020c0000)
    auto_files = {}
    for p in (CPP_ROOT / "src" / "auto").glob("*.c*"):
        if p.suffix in (".c", ".cpp"):
            auto_files[p.stem] = p

    resolved = {}
    counts = {"override": 0, "source": 0, "m2c_protos": 0, "callsite": 0, "fallback": 0}

    for name in sorted(fn_syms.keys()):
        if name in KNOWN_HLE_PROTOS:
            resolved[name] = KNOWN_HLE_PROTOS[name]
            counts["override"] += 1
            continue

        proto = None
        if name in auto_files:
            proto = extract_fn_def_proto(auto_files[name].read_text(errors="replace"), name)
        elif name in manifest_by_name:
            txt = load_source_text_from_manifest_entry(manifest_by_name[name])
            if txt:
                proto = extract_fn_def_proto(txt, name)

        if proto:
            resolved[name] = proto
            counts["source"] += 1
        elif name in m2c_protos:
            resolved[name] = m2c_protos[name]
            counts["m2c_protos"] += 1
        elif name in callsite_protos:
            resolved[name] = callsite_protos[name]
            counts["callsite"] += 1
        else:
            c_name = f"ds_{name}" if name in LIBC_COLLISIONS else name
            resolved[name] = f"void {c_name}(void) /* fallback: no source proto */"
            counts["fallback"] += 1

    native_identifiers = {
        match.group(1)
        for declaration in resolved.values()
        if (match := re.match(r"^[\w\s*]+?\b([A-Za-z_]\w*)\s*\(", declaration))
    }
    registry = load_registry(
        registry_path,
        fn_syms,
        reserved_names=set(all_syms) | native_identifiers | LIBC_COLLISIONS,
    )

    proto_lines = [
        "/*",
        " * AUTO-GENERATED by tools/gen_headers.py — DO NOT EDIT BY HAND.",
        " * Normalized 32-bit NDS ABI prototypes for all ARM9 game & SDK/HLE functions.",
        " * All DS pointers use `ds_ptr` (uint32_t); libc-colliding names use `ds_` prefix.",
        " */",
        "#ifndef LSW2_GAME_PROTOS_H",
        "#define LSW2_GAME_PROTOS_H",
        "",
        '#include "ds_types.h"',
        "",
        "#ifdef __cplusplus",
        'extern "C" {',
        "#endif",
        "",
    ]
    for name in sorted(resolved.keys()):
        addr = fn_syms[name]
        decl = registry.rename_prototype(name, resolved[name])
        if "/*" in decl:
            proto_lines.append(f"{decl.split('/*')[0].strip()}; /* 0x{addr:08x} {decl.split('/*', 1)[1].strip()}")
        else:
            proto_lines.append(f"{decl}; /* 0x{addr:08x} */")
    proto_lines += [
        "",
        "#ifdef __cplusplus",
        "}",
        "#endif",
        "",
        "#endif /* LSW2_GAME_PROTOS_H */",
        "",
    ]
    return "\n".join(sym_lines), "\n".join(proto_lines), len(all_syms), counts


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--registry", type=Path, default=DEFAULT_REGISTRY)
    parser.add_argument("--output-dir", type=Path, default=INCLUDE_DIR)
    parser.add_argument("--check", action="store_true", help="compare only; never write")
    args = parser.parse_args(argv)
    try:
        symbols, protos, symbol_count, counts = render_headers(args.registry)
        outputs = {
            args.output_dir / "ds_symbols.h": symbols,
            args.output_dir / "game_protos.h": protos,
        }
        if not write_or_check_outputs(outputs, args.check):
            return 1
    except (OSError, ValueError) as error:
        print(f"[gen_headers] ERROR: {error}", file=sys.stderr)
        return 1
    action = "Checked" if args.check else "Generated"
    print(f"{action} ds_symbols.h ({symbol_count} symbols)")
    print(f"{action} game_protos.h ({sum(counts.values())} prototypes): {counts}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
