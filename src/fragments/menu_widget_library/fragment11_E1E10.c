#include "global.h"
#include "fragment11.h"
#include "47580.h"
#include "4AC10.h"
#include "4CC20.h"
#include "controller.h"


void func_8160A270(u8 *arg0) {
    s32 i;

    for (i = 0; i < 6; i++) {
        *(u8 *)((u8 *)arg0 + i * US_JP(0xCE8, 0xCE0) + 0x3E) &= 0xFFFD;
    }
}
s32 func_8160A2E8(s32 arg0) {
    return ((arg0 % 3) * 0x9A) + 0xC;
}

s32 func_8160A31C(s32 arg0) {
    s32 quotient = arg0 / 3;
    return quotient * 65 + 9;
}

void *func_8160A33C(void *arg0, s32 arg1) {
    while (arg1-- > 0) {
        arg0 = *(void **)((u8 *)arg0 + US_JP(0x4D98, 0x4D68));
    }
    return arg0;
}

void *func_8160A360(void *arg0, s32 arg1) {
    while (arg1-- > 0) {
        arg0 = *(void **)((u8 *)arg0 + US_JP(0x4D94, 0x4D64));
    }
    return arg0;
}

void func_8160A384(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 pad[4];
    u8 buffer[0x180];
    u8 *src;
    u8 *dst;
    u8 *end;

    Save_SelectTeamGroup(arg1);
    _bzero(buffer, 0x180);
    src = (u8 *)arg0 + 0x20;
    dst = buffer + 0x10;
    end = buffer + 0x178;
    while (dst != end) {
        func_80051864(src, dst);
        dst += 0x3C;
        src += US_JP(0xCE8, 0xCE0);
    }
    buffer[0x178] = (u8)arg3;
    Save_WriteTeam(buffer, arg2);
    Save_SetEntryTrainerInfo(0x10, arg2, (u8 *)arg0 + 0x11, (u8 *)arg0 + 0x11,
                  *(u16 *)((u8 *)arg0 + US_JP(0x4D90, 0x4D60)));
    Save_CommitTypedRecord(0x10, arg2);
}

/* mkdraft:func_8160A438 begin */
extern void Icon_LoadForPokemon(s32, s32, s32);


s32 func_8160A438(u8 *arg0, s32 arg1, s32 arg2) {
    u8 pad[4];
    u8 buffer[0x180];
    u8 *src;
    u8 *dst;
    u8 *zero_dst;

    _bzero(buffer, 0x180);
    Save_SelectTeamGroup(arg1);
    Save_ReadTeam(buffer, arg2);
    *(u16 *)(arg0 + US_JP(0x4D90, 0x4D60)) = Save_GetEntryTrainerId(0x10, arg2);
    Save_GetEntryTrainerName(0x10, arg2, arg0 + 0x11);
    zero_dst = arg0;
    src = arg0 + 0x20;
    arg0 = buffer + 0x178;
    dst = buffer + 0x10;
    while (dst != arg0) {
        func_80051830(src, dst);
        if (*(u8 *)(zero_dst + 0x20) > 0) {
            Icon_LoadForPokemon((s32)(zero_dst + US_JP(0x80, 0x78)), 0, (s32)src);
        }
        dst += 0x3C;
        zero_dst += US_JP(0xCE8, 0xCE0);
        src += US_JP(0xCE8, 0xCE0);
        *(s32 *)(zero_dst - US_JP(0xC70, 0xC6C)) = 0;
    }
    return buffer[0x178];
}
/* mkdraft:func_8160A438 end */

/* mkdraft:func_8160A50C begin */

// Advances each nonzero byte of the six-byte group at 0x0B-0x10 of arg0 by
// (s32)(func_816092FC() * 8.0f); a byte whose sum reaches 0x100 stores 0 instead.
// Returns 1 when at least one byte of the group was nonzero. func_8160A6AC clears
// the same group.


s32 func_8160A50C(void *arg0) {
    f32 scale;
    s32 result;
    s32 value;
    s32 i;

    scale = func_816092FC();
    result = 0;
    for (i = 0; i < 6; i++) {
        if (((u8 *)arg0)[i + 0xB] == 0) {
            continue;
        }
        result = 1;
        value = ((u8 *)arg0)[i + 0xB] + (s32)(scale * 8.0f);
        if (value >= 0x100) {
            value = 0;
        }
        ((u8 *)arg0)[i + 0xB] = value;
    }
    return result;
}
/* mkdraft:func_8160A50C end */

// Clears bytes 0x0B-0x10 of arg0.
void func_8160A6AC(void *arg0) {
    s32 i;

    for (i = 0; i < 6; i++) {
        ((u8 *)arg0)[i + 0xB] = 0;
    }
}

extern void Icon_LoadForPokemon(s32, s32, s32);
void func_8160A6D0(s32 arg0, s32 arg1) {
    s32 offset = arg1 * US_JP(0xCE8, 0xCE0);
    u8 *temp_v0 = (u8 *)((u32)arg0 + offset);
    if (temp_v0[0x20] != 0) {
        Icon_LoadForPokemon((s32)(temp_v0 + US_JP(0x80, 0x78)), 0x84, 0);
    }
}

extern void Icon_LoadForPokemon(s32, s32, s32);
void func_8160A72C(s32 arg0) {
    s32 var_s0;
    s32 var_s1;

    var_s0 = 0;
    var_s1 = arg0 + US_JP(0x80, 0x78);
    do {
        Icon_LoadForPokemon(var_s1, 0x84, 0);
        var_s0 += US_JP(0xCE8, 0xCE0);
        var_s1 += US_JP(0xCE8, 0xCE0);
    } while (var_s0 != US_JP(0x4D70, 0x4D40));
}

s32 func_8160A780(s32 arg0, s32 slot) {
    s32 i;
    s32 count;
    s32 removed;
    u8 buffer[384];

    removed = 0;
    count = Deck_FindFirstFreeTeamSlot();
    Save_SelectTeamGroup(arg0);
    for (i = slot; i < count; i++) {
        removed = 1;
        _bzero(buffer, sizeof(buffer));
        if (i + 1 < count) {
            Save_ReadTeam(buffer, i + 1);
        }
        Save_WriteTeam(buffer, i);
        Save_CommitTypedRecord(0x10, i);
    }
    if (removed) {
        Save_FlushDirtyBanks();
    }
    return removed;
}

s32 func_8160A844(u8 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 pad[4];
    u8 buffer[0x180];
    u8 *src;
    u8 *dst;
    u8 *zero_dst;

    Save_SelectTeamGroup(arg2);
    Save_ReadTeam(buffer, arg3);
    Save_GetEntryTrainerName(0x10, arg3, arg1);
    src = arg0;
    zero_dst = arg0;
    arg0 = buffer + 0x178;
    dst = buffer + 0x10;
    while (dst != arg0) {
        func_80051830(src, dst);
        dst += 0x3C;
        src += US_JP(0x60, 0x5C);
        zero_dst += US_JP(0x60, 0x5C);
        *(s32 *)(zero_dst - 8) = 0;
    }
    return buffer[0x178];
}

s32 func_8160A8DC(arg0)
u8 *arg0;
{
    s32 i = 0;
    s32 stride = US_JP(0xCE8, 0xCE0);
    if (arg0[0x20] != 0) {
        do {
            i++;
            if (i >= 6) {
                break;
            }
        } while (*(u8 *)((u32)arg0 + i * stride + 0x20) != 0);
    }
    return i;
}

s32 func_8160A920(u8 *arg0) {
    return *(s8 *)(arg0 + 8);
}

void func_8160A928(u8 *arg0, s32 arg1) {
    arg1 += 6;
    arg1 %= 6;
    arg0[9] = arg1;
    arg0[8] = arg1;
    *(f32 *)(arg0 + 4) = 0.0f;
}

void func_8160A94C(void* arg0) {
    s32 var_v0;

    for (var_v0 = 0; var_v0 < 6; var_v0++) {
        *((u8*)arg0 + var_v0 * US_JP(3304, 3296) + 0x20) = 0;
    }
}

void func_8160A994(u8 *arg0)
{
  func_8160A94C(arg0);
  *((u16 *) (arg0 + US_JP(0x4D90, 0x4D60))) = 0;
  arg0[0x11] = D_8160C2E0 & 0xFFFFu;
}

#ifdef CC_CHECK
s32 func_8160A8DC(u8 *);
#else
s32 func_8160A8DC();
#endif

s32 func_8160A9CC(void) {
#ifdef CC_CHECK
    return func_8160A8DC((u8 *)0) >= 6;
#else
    return func_8160A8DC() >= 6;
#endif
}

/* mkdraft:func_8160A9F0 begin */


// The lowest level total of any three of the panel's Pokemon (600 at most).
s32 func_8160A9F0(u8 *arg0) {
    typedef struct { u8 bytes[US_JP(0xCE8, 0xCE0)]; } Record;
    s32 limit = func_8160A8DC(arg0);
    s32 best_sum = 0x258;
    s32 i, j, k;

    for (i = 0; i < limit; i++) {
        for (j = i + 1; j < limit; j++) {
            for (k = j + 1; k < limit; k++) {
                s32 sum = ((Record *)arg0)[i].bytes[0x3D] +
                          ((Record *)arg0)[j].bytes[0x3D] +
                          ((Record *)arg0)[k].bytes[0x3D];
                if (best_sum >= sum) {
                    best_sum = sum;
                }
            }
        }
    }
    return best_sum;
}
/* mkdraft:func_8160A9F0 end */

extern void func_81600F0C(s32, s16, s16, s32, s32);
extern void Icon_Draw(s32, s32, s32, s32, s32);
extern void func_816099E0(s32, s32, f32, f32);

void func_8160ABF0(s32 arg0, s32 arg1, void *arg2, void *arg3, s32 arg4, s32 arg5, f32 arg6, s32 arg7, s32 arg8, s32 arg9) {
    s32 i;
    s32 x;
    s32 y;
    s32 p;
    f32 a;
    char *s4;

    if (arg7 != 0) {
        func_81607360(arg7);
    }
    if (arg5 != 0) {
        func_81600F0C(arg5, arg0, arg1 - 0x12, 0x1D9, 0x12);
    } else {
        func_81608044(arg0, arg1 - 0x12, 0x1D9, 0x12, 0.0f, (s32 *)&D_8160BF1C);
    }
    if (arg9 != 0) {
        func_81607408();
    }
    func_81604944(arg0, arg1, 0x1D9, 0x8F, arg4 != 0 ? (s32 *)arg4 : (s32 *)&D_8160BF14, (s32 *)&D_8160BF10);
    gSPDisplayList(D_800D0510++, D_80094E38);
    a = 255.0f * arg6;
    gDPSetEnvColor(D_800D0510++, 0xFF, 0xFF, 0xFF, (u32)a);
    for (i = 0; i < 6; i++) {
        p = arg8;
        if (((Rec8160ABF0 *)arg2)[i].flag != 0) {
            p = i * US_JP(0xCE8, 0xCE0) + (s32)arg2 + US_JP(0x60, 0x58);
        }
        if (p != 0) {
            x = func_8160A2E8(i);
            Icon_Draw(x + arg0, func_8160A31C(i) + arg1, p, 0, 1);
        }
    }
    if (i) {} // FAKE
    func_8160852C();
    gDPSetEnvColor(D_800D0510++, 0xFF, 0xFF, 0xFF, (u32)a);
    for (i = 0; i < 6; i++) {
        if (((Rec8160ABF0 *)arg2)[i].flag != 0) {
            x = func_8160A2E8(i);
            y = func_8160A31C(i);
            func_81608550(x + arg0, y + arg1 + 0x29, ((Rec8160ABF0 *)arg2)[i].lvl, 1, arg6);
        }
    }
    if (arg8 != 0) {
        for (i = 0; i < 6; i++) {
            f32 f = (f32)((u8 *)arg3)[i] / 255.0f;
            if (((u8 *)arg3)[i] != 0) {
                x = func_8160A2E8(i);
                y = func_8160A31C(i);
                func_816099E0(x + arg0 + 0x10, y + arg1 + 0x10, 1.0f, f);
            }
        }
    }
    gSPDisplayList(D_800D0510++, D_80094F50);
    Font_ResetDrawState();
    Font_SetEnvColor(0xFF, 0xFF, 0xFF, (s32)a);
    for (i = 0; i < 6; i++) {
        u8 *rec = (u8 *)arg2 + i * US_JP(0xCE8, 0xCE0);
        if (*rec != 0) {
            s4 = D_8160C2E4;
            Font_MeasureTextExtent(4, 1, (char *)rec + 0x34);
            if (rec[1] != 0) {
                s4 = Text_GetString(8, rec[1] - 1);
            }
            Font_SetActive(4, -1);
            y = func_8160A2E8(i);
            x = func_8160A31C(i);
            Font_Printf(y + arg0 + 0x29, x + arg1 + 0x16, D_8160C2E8, Text_GetString(0xD, 0x15), rec[0x1D]);
            Font_SetActive(4, 1);
            x = func_8160A2E8(i);
            Font_Printf(x + arg0 + 0x14, func_8160A31C(i) + arg1 + 0x29, s4);
            Font_SetActive(4, 1);
            y = func_8160A2E8(i);
            x = func_8160A31C(i);
            Font_Printf(y + arg0 + 0x29, x + arg1 + 2, D_8160C2F0, (char *)rec + 0x34, func_816087C8(rec));
        }
    }
    Font_EndDraw();
    func_81608A38(arg0, arg1, 7, arg6);
    if (arg7 != 0) {
        func_81607408();
    }
}

/* mkdraft:func_8160B128 begin */


void func_8160B128(s32 x, s32 y, s32 arg2, s32 arg3, s32 arg4, s8 *arg5, u16 arg6, s32 arg7, f32 scale, s32 rect) {
    s32 valid;
    s32 cond;

    cond = arg7 > 0 && arg7 < 6;
    if (rect != 0) {
        func_81607360(rect);
    }
    valid = arg2 >= 0;
    func_81605D24(x - 6, y - 9, (cond ? 0xB1 : 0) + 0x121, 0x28, D_8160BF24[valid ? 4 : arg4]);
    if (valid) {
        func_8160615C(x, y, arg2 + 1, 1.0f);
    } else {
        func_81605F94(x - 1, y - 0x12, arg3, D_8160BF20, 1.0f);
    }
    if (cond) {
        gSPDisplayList(D_800D0510++, D_80094E38);
        gDPSetEnvColor(D_800D0510++, 0xFF, 0x6E, 0x3C, 0xFF);
        Texture_Draw(x + 0x12E, y - 0x11, ResourceManager_GetTexture(0x30, 0), 0, 0);
        gSPDisplayList(D_800D0510++, D_80094F50);
    }
    Font_ResetDrawState();
    Font_SetEnvColor(0xFF, 0xFF, 0xFF, (s32)(255.0f * scale));
    if (arg5[0] != 0) {
        Font_SetActive(8, 1);
        Font_Printf(x + 0x34, y - 0x11, (char *)arg5);
        Font_SetActive(4, 0);
        Font_Printf(x + 0x9F, y - 0xD, D_8160C2F8, Text_GetString(0xD, 9), arg6);
    }
    if (cond) {
        Font_SetActive(4, 0);
        Font_Printf(x + 0x142, y - 0xF, Text_GetString(0xF, arg7 + 0x3A));
    }
    Font_EndDraw();
    if (rect != 0) {
        func_81607408();
    }
}
/* mkdraft:func_8160B128 end */

extern s32 func_8160A8DC(u8 *);


void func_8160B3E0(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, f32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13) {
    s16 rect[4];
    s32 var_v1;

    if (arg3 < 0) {
        var_v1 = *(s32 *)arg0;
    } else {
        var_v1 = 0;
    }
    func_8160ABF0(arg1, arg2, arg0 + 0x20, arg0 + 0xB, var_v1, arg7, arg6, arg8, arg13, arg12);
    if (arg9 != 0) {
        var_v1 = func_8160A8DC(arg0);
    } else {
        var_v1 = 0;
    }
    func_8160B128(arg1, arg2, arg3, arg4, arg5, arg0 + 0x11, *(u16 *)(arg0 + US_JP(0x4D90, 0x4D60)), var_v1, arg6, arg8);
    if (arg10 != 0) {
        func_8160B5BC(arg0, (u8 *)rect);
        if (arg11 != 0) {
            Ui_DrawGoldCorners(rect[0] + arg1, rect[1] + arg2, rect[2], rect[3]);
            return;
        }
        Ui_DrawSelectionCorners(rect[0] + arg1, rect[1] + arg2, rect[2], rect[3], 0x96, 0x96, 0x5A, 0);
    }
}

void func_8160B54C(s32 arg0, s32 arg1, s32 arg2) {
    func_81607360(arg2);
    func_81604944(arg0, arg1, 0x1D9, 0x8F, &D_8160BF18, &D_8160BF10);
    func_81608A38(arg0, arg1, 7, 1.0f);
    func_81607408();
}

// The cursor's rect within the panel, between the previous and the current entry while it moves.
void func_8160B5BC(u8 *arg0, u8 *arg1) {
    f32 ratio;
    f32 inv_ratio;

    *(s16 *)(arg1 + 4) = 140;
    *(s16 *)(arg1 + 6) = 57;
    if (*(s8 *)(arg0 + 8) == *(s8 *)(arg0 + 9)) {
        *(s16 *)(arg1 + 0) = func_8160A2E8(*(s8 *)(arg0 + 8));
        *(s16 *)(arg1 + 2) = func_8160A31C(*(s8 *)(arg0 + 8));
        return;
    }
    ratio = *(f32 *)(arg0 + 4) / 4;
    inv_ratio = 1.0f - ratio;
    *(s16 *)(arg1 + 0) = (s16)((func_8160A2E8(*(s8 *)(arg0 + 8)) * ratio) + (func_8160A2E8(*(s8 *)(arg0 + 9)) * inv_ratio));
    *(s16 *)(arg1 + 2) = (s16)((func_8160A31C(*(s8 *)(arg0 + 8)) * ratio) + (func_8160A31C(*(s8 *)(arg0 + 9)) * inv_ratio));
}


s32 func_8160B6E4(void *arg0) {
    s8 a3;
    s8 v1;
    u16 a2;
    u8 *entry;

    a3 = ((s8 *)arg0)[9];
    v1 = ((s8 *)arg0)[8];
    if (v1 == a3) {
        entry = (u8 *)D_800CE060 + ((u8 *)arg0)[0xA] * 40;
        a2 = *(u16 *)(entry + 0xC);
        if ((a2 & 0x800) && (v1 >= 3)) {
            Audio_PlayCue(1);
            a3 = ((s8 *)arg0)[9];
            ((s8 *)arg0)[8] = ((s8 *)arg0)[8] - 3;
            v1 = ((s8 *)arg0)[8];
        } else if ((a2 & 0x400) && (v1 < 3)) {
            Audio_PlayCue(1);
            a3 = ((s8 *)arg0)[9];
            ((s8 *)arg0)[8] = ((s8 *)arg0)[8] + 3;
            v1 = ((s8 *)arg0)[8];
        } else if ((a2 & 0x100) && (v1 % 3 != 2)) {
            Audio_PlayCue(1);
            a3 = ((s8 *)arg0)[9];
            ((s8 *)arg0)[8] = ((s8 *)arg0)[8] + 1;
            v1 = ((s8 *)arg0)[8];
        } else if ((a2 & 0x200) && (v1 % 3 != 0)) {
            Audio_PlayCue(1);
            a3 = ((s8 *)arg0)[9];
            ((s8 *)arg0)[8] = ((s8 *)arg0)[8] - 1;
            v1 = ((s8 *)arg0)[8];
        }
    }
    return v1 != a3;
}

f32 func_816092FC();

s32 func_8160B828(void *arg0)
{
  if ((*((s8 *) (((u8 *) arg0) + 8))) != (*((s8 *) (((u8 *) arg0) + 9))))
  {
    *((f32 *) (((u8 *) arg0) + 4)) = (f32) (func_816092FC() + (*((f32 *) (((u8 *) arg0) + 4))));
    if ((*((f32 *) (((u8 *) arg0) + 4))) >= 4.0f)
    {
      *((s8 *) (((u8 *) arg0) + 9)) = (s8) (*((s8 *) (((u8 *) arg0) + 8)));
      *((f32 *) (((u8 *) arg0) + 4)) = 0.0f;
    }
    return 1;
  }
  *((f32 *) (((u8 *) arg0) + 4)) = 0.0f;
  return 0;
}
void func_8160B8A8(u8 *arg0, s32 arg1, s32 arg2) {
    arg0[9] = 0;
    arg0[10] = arg1;
    *(s32 *)arg0 = arg2;
    ((s8 *)arg0)[8] = ((s8 *)arg0)[9];
    *(f32 *)(arg0 + 4) = 0.0f;
    func_8160A6AC(arg0);
}

s32 func_8160B8E0(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3) {
    struct Record { u32 words[US_JP(826, 824)]; };
    u8 *entry;

    entry = (u8 *)((u32)arg0 + arg2 * US_JP(0xCE8, 0xCE0));
    if (*(s32 *)(entry + US_JP(0x78, 0x74)) == 0 ||
        *(s32 *)(arg1 + US_JP(0x58, 0x54)) != *(s32 *)(entry + US_JP(0x78, 0x74)) ||
        arg1[0] != entry[0x20]) {
        *(struct Record *)(entry + 0x20) = *(struct Record *)arg1;
        arg0[arg2 + 0xB] = 1;
        if (arg3 != 0) {
            Audio_PlayCue(0x98);
        }
        return 1;
    }
    return 0;
}

s32 func_8160B9A0(u8 *arg0, s32 arg1, s32 arg2) {
    u8 *entry = (u8 *)((u32)arg0 + arg1 * US_JP(0xCE8, 0xCE0));
    if (entry[0x20] != 0) {
        entry[0x20] = 0;
        *(s32 *)(entry + US_JP(0x78, 0x74)) = 0;
        arg0[arg1 + 0xB] = 1;
        if (arg2 != 0) {
            Audio_PlayCue(0x98);
        }
        return 1;
    }
    return 0;
}
