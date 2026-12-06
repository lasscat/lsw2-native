/* Converted from lsw2-cpp (func_020166c8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020166c8(ds_ptr arg0) {
    ds_ptr r1;
    s32 r2;

    r1 = arg0 + 0x200;
    r2 = (s32)DS_FIELD_R(u16, r1, 0x12);
    if (r2 > 0xD7) goto L224;
    if (r2 >= 0xD7) goto L484;
    if (r2 > 0x71) goto L134;
    if (r2 >= 0x71) goto L484;
    if (r2 > 0x4A) goto LD0;
    if (r2 >= 0x4A) goto L484;
    if (r2 > 0x29) goto L9C;
    if (r2 >= 0x29) goto L484;
    if (r2 > 0x18) goto L64;
    if (r2 >= 0x18) goto L484;
    if (r2 > 4) return;
    if (r2 < 3) return;
    if (r2 == 3 || r2 == 4) goto L484;
    return;

L64:
    {
        s32 t = r2 - 0x19;
        if (t > 9) return;
        switch (t) {
        case 0: goto L484;
        case 1: return;
        case 2: return;
        case 3: goto L484;
        case 4: return;
        case 5: return;
        case 6: return;
        case 7: return;
        case 8: goto L484;
        case 9: goto L484;
        }
        return;
    }

L9C:
    if (r2 > 0x2C) goto LB4;
    if (r2 >= 0x2C) goto L484;
    if (r2 == 0x2B) goto L484;
    return;

LB4:
    if (r2 == 0x40) goto L484;
    if (r2 > 0x40) goto LC4;
    return;

LC4:
    if (r2 == 0x49) goto L484;
    return;

LD0:
    if (r2 > 0x60) goto L100;
    if (r2 >= 0x60) goto L484;
    if (r2 > 0x52) goto LF4;
    if (r2 >= 0x52) goto L484;
    if (r2 == 0x51) goto L484;
    return;

LF4:
    if (r2 == 0x53) goto L484;
    return;

L100:
    if (r2 > 0x64) goto L118;
    if (r2 >= 0x64) goto L484;
    if (r2 == 0x61) goto L484;
    return;

L118:
    if (r2 > 0x65) goto L128;
    if (r2 == 0x65) goto L484;
    return;

L128:
    if (r2 == 0x69) goto L484;
    return;

L134:
    if (r2 > 0xAA) goto L1A4;
    if (r2 >= 0xAA) goto L484;
    if (r2 > 0x85) goto L170;
    if (r2 >= 0x85) goto L484;
    if (r2 > 0x73) goto L164;
    if (r2 >= 0x73) goto L484;
    if (r2 == 0x72) goto L484;
    return;

L164:
    if (r2 == 0x84) goto L484;
    return;

L170:
    if (r2 > 0x8D) goto L188;
    if (r2 >= 0x8D) goto L484;
    if (r2 == 0x89) goto L484;
    return;

L188:
    if (r2 > 0xA7) goto L198;
    if (r2 == 0xA7) goto L484;
    return;

L198:
    if (r2 == 0xA9) goto L484;
    return;

L1A4:
    if (r2 > 0xC7) goto L1F0;
    if (r2 >= 0xC7) goto L484;
    if (r2 > 0xB7) goto L1E4;
    {
        s32 t = r2 - 0xB3;
        if (t < 0) goto L1D8;
        switch (t) {
        case 0: goto L1D8;
        case 1: goto L484;
        case 2: goto L484;
        case 3: goto L484;
        case 4: goto L484;
        case 5: goto L484;
        default: goto L1D8;
        }
    }

L1D8:
    if (r2 == 0xAB) goto L484;
    return;

L1E4:
    if (r2 == 0xC5) goto L484;
    return;

L1F0:
    if (r2 > 0xCE) goto L208;
    if (r2 >= 0xCE) goto L484;
    if (r2 == 0xCC) goto L484;
    return;

L208:
    if (r2 > 0xD0) goto L218;
    if (r2 == 0xD0) goto L484;
    return;

L218:
    if (r2 == 0xD2) goto L484;
    return;

L224:
    r1 = 0x12D;
    if (r2 > r1) goto L324;
    if (r2 >= r1) goto L484;
    if (r2 > 0xFC) goto L2A4;
    if (r2 >= 0xFC) goto L484;
    if (r2 > 0xEC) goto L270;
    if (r2 >= 0xEC) goto L484;
    if (r2 > 0xD9) goto L264;
    if (r2 >= 0xD9) goto L484;
    if (r2 == 0xD8) goto L484;
    return;

L264:
    if (r2 == 0xE3) goto L484;
    return;

L270:
    if (r2 > 0xF9) goto L288;
    if (r2 >= 0xF9) goto L484;
    if (r2 == 0xF2) goto L484;
    return;

L288:
    if (r2 == 0xFA) goto L484;
    if (r2 > 0xFA) goto L298;
    return;

L298:
    if (r2 == 0xFB) goto L484;
    return;

L2A4:
    {
        s32 v1 = 0x12D;
        s32 v3 = v1 - 0x17;
        if (r2 > v3) goto L2E0;
        if (r2 >= v3) goto L484;
        if (r2 > 0x114) goto L2D0;
        if (r2 >= 0x114) goto L484;
        v1 = v1 - 0x1A;
        if (r2 == v1) goto L484;
        return;
    }

L2D0:
    {
        s32 v1 = 0x12D;
        v1 = v1 - 0x18;
        if (r2 == v1) goto L484;
        return;
    }

L2E0:
    {
        s32 v1 = 0x12D;
        if (r2 > 0x118) goto L2FC;
        if (r2 >= 0x118) goto L484;
        v1 = v1 - 0x16;
        if (r2 == v1) goto L484;
        return;
    }

L2FC:
    {
        s32 v1 = 0x12D;
        s32 v3 = v1 - 0xB;
        if (r2 > v3) goto L318;
        v1 = v1 - 0xB;
        if (r2 == v1) goto L484;
        return;
    }

L318:
    if (r2 == 0x12C) goto L484;
    return;

L324:
    {
        s32 v1 = 0x12D;
        if (r2 > 0x160) goto L3C0;
        if (r2 >= 0x160) goto L484;
        {
            s32 v3 = v1 + 0xC;
            if (r2 > v3) goto L370;
            if (r2 >= v3) goto L484;
            v3 = v1 + 0x9;
            if (r2 > v3) goto L360;
            if (r2 >= v3) goto L484;
            v1 = v1 + 0x1;
            if (r2 == v1) goto L484;
            return;
        }
    }

L360:
    {
        s32 v1 = 0x12D;
        v1 = v1 + 0xA;
        if (r2 == v1) goto L484;
        return;
    }

L370:
    {
        s32 v1 = 0x12D;
        s32 v3 = v1 + 0x14;
        if (r2 > v3) goto L394;
        v1 = v1 + 0x14;
        if (r2 >= v1) goto L484;
        if (r2 == 0x140) goto L484;
        return;
    }

L394:
    {
        s32 v1 = 0x12D;
        s32 v3 = v1 + 0x16;
        if (r2 > v3) goto L3B0;
        v1 = v1 + 0x16;
        if (r2 == v1) goto L484;
        return;
    }

L3B0:
    {
        s32 v1 = 0x12D;
        v1 = v1 + 0x21;
        if (r2 == v1) goto L484;
        return;
    }

L3C0:
    {
        s32 v1 = 0x12D;
        s32 v3 = v1 + 0x3E;
        if (r2 > v3) goto L414;
        if (r2 >= v3) goto L484;
        if (r2 > 0x168) goto L3E8;
        if (r2 >= 0x168) goto L484;
        if (r2 == 0x164) goto L484;
        return;
    }

L3E8:
    {
        s32 v1 = 0x12D;
        s32 v3 = v1 + 0x3C;
        if (r2 > v3) goto L404;
        v1 = v1 + 0x3C;
        if (r2 == v1) goto L484;
        return;
    }

L404:
    {
        s32 v1 = 0x12D;
        v1 = v1 + 0x3D;
        if (r2 == v1) goto L484;
        return;
    }

L414:
    {
        s32 v1 = 0x12D;
        s32 v3 = v1 + 0x40;
        if (r2 > v3) goto L438;
        v1 = v1 + 0x40;
        if (r2 >= v1) goto L484;
        if (r2 == 0x16C) goto L484;
        return;
    }

L438:
    {
        s32 v1 = 0x12D;
        s32 v3 = v1 + 0x49;
        if (r2 > v3) goto L478;
        v1 = v1 + 0x41;
        if (r2 - v1 < 0) return;
        v1 = r2 - v1;
        if (v1 <= 5) {
            switch (v1) {
            case 0: goto L484;
            case 1: goto L484;
            case 2: goto L484;
            case 3: goto L484;
            case 4: goto L484;
            case 5: goto L484;
            }
        }
        return;
    }

L478:
    if (r2 == 0x186) goto L484;
    return;

L484:
    /* ldr r1,[r0]; ldr r1,[r1,#0x50]; blx r1 - vtable at self+0, slot byte
     * 0x50; the slot returns s32 (baseline s32(*)(void *) cast), one arg. */
    DS_VCALL(arg0, 0x50u, s32 (*)(ds_ptr), arg0);
    return;
}
