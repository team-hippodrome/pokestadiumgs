#include "global.h"
#include "fragment8.h"
#include "56F90.h"
#include "585D0.h"
#include "641E0.h"
#include "78D0.h"
#include "C180.h"
#include "audio_cue_dispatch.h"
#include "fragments/menu_widget_library/fragment11.h"
#include "47580.h"
#include "8470.h"
#include "4CC20.h"
#include "3280.h"
#include "65820.h"
#include "4420.h"
#include "3A00.h"
#include "63CF0.h"
#include "pokemon.h"
extern void _bzero(void *, s32);
extern void _bzero(void *, s32);

extern s32 Move_GetName(u8);

s32 func_82F00020(u32 arg0) {
    switch (arg0) {
    case 7:
        return ResourceManager_GetTexture(332, 0);
    case 26:
        return ResourceManager_GetTexture(332, 1);
    case 23:
        return ResourceManager_GetTexture(332, 2);
    case 27:
        return ResourceManager_GetTexture(332, 4);
    case 1:
        return ResourceManager_GetTexture(332, 5);
    case 20:
        return ResourceManager_GetTexture(332, 6);
    case 2:
    case 6:
        return ResourceManager_GetTexture(332, 7);
    case 8:
        return ResourceManager_GetTexture(332, 8);
    case 22:
        return ResourceManager_GetTexture(332, 9);
    case 4:
        return ResourceManager_GetTexture(332, 10);
    case 25:
        return ResourceManager_GetTexture(332, 11);
    case 0:
        return ResourceManager_GetTexture(332, 12);
    case 3:
        return ResourceManager_GetTexture(332, 13);
    case 24:
        return ResourceManager_GetTexture(332, 14);
    case 5:
        return ResourceManager_GetTexture(332, 15);
    case 9:
        return ResourceManager_GetTexture(332, 16);
    case 21:
        return ResourceManager_GetTexture(332, 17);
    case 19:
        return ResourceManager_GetTexture(332, 3);
    default:
        return ResourceManager_GetTexture(332, 12);
    }
}



void func_82F001CC(u8 *arg0, u8 *arg1, s32 arg2) {
    s32 moveCount;
    s32 i;
    u8 *p;
    s32 moves[14];
    s32 level;
    s32 tmpm;
    short hasMove;
    u8 version;
    u8 tmp;
    s32 j;
    tmp += 0;
    moveCount = 0;
    if (arg1[0] > 0) {
        p = (u8 *)Pokemon_GetLearnset(arg1[0]);
        if (p != 0) {
            version = arg2;
            i = 0;
            for (; p[1] > 0 && i < 14; p += 3) {
                hasMove = 0;
                level = Pokemon_GetMoveLearnLevelForVersion(version, arg1[0], p[1], arg1[0x1D]);
                if (level > 0) {
                    for (j = 0; j < 4; j++) {
                        if (p[1] == arg1[j + 2]) {
                            hasMove = 1;
                            break;
                        }
                    }
                    if (hasMove == 0) {
                        for (j = 0; j < i; j++) {
                            if (p[1] == arg0[j]) {
                                hasMove = 1;
                                break;
                            }
                        }
                        if (hasMove == 0) {
                            moves[i] = (u8)level;
                            arg0[i] = p[1];
                            i++;
                        }
                    }
                }
            }
            moveCount = i;
            for (i = 0; i < moveCount; i++) {
                for (j = i; j < moveCount; j++) {
                    if (moves[i] > moves[j]) {
                        tmpm = moves[i];
                        tmp = arg0[i];
                        arg0[i] = arg0[j];
                        moves[i] = moves[j];
                        arg0[j] = tmp;
                        moves[j] = tmpm;
                    }
                }
            }
        }
    }
    for (i = moveCount; i < 14; i++) {
        arg0[i] = 0;
    }
}

/* mkdraft:func_82F00460 begin */

u8 *Icon_LoadForPokemon(u8 *destination, s32 id, u8 *mon);
void func_82F001CC(u8 *, u8 *, s32);


s32 func_82F00460(u8 *arg0) {
    s32 i;
    u8 index;
    u8 *mon;

    if (*(u8 *)(arg0 + US_JP(0xEDF, 0xEC7)) == *(u8 *)(arg0 + US_JP(0xECE, 0xEB6))) {
        return 0;
    }
    func_82F001CC(arg0 + US_JP(0xED1, 0xEB9), ((u8 (*)[US_JP(0x58, 0x54)])arg0)[*(u8 *)(arg0 + US_JP(0xECE, 0xEB6))] - US_JP(0x20, 0x1C), *(s32 *)(arg0 + US_JP(0xEC8, 0xEB0)));
    mon = ((u8 (*)[US_JP(0x58, 0x54)])arg0)[*(u8 *)(arg0 + US_JP(0xECE, 0xEB6))];
    if (*(u8 *)(mon - US_JP(0x20, 0x1C)) == 0) {
        return 0;
    }
    func_8004C54C(0x19, (s32)(mon + US_JP(0x14, 0x18)));
    Icon_LoadForPokemon(arg0 + US_JP(0x248, 0x230), 0, ((u8 (*)[US_JP(0x58, 0x54)])arg0)[*(u8 *)(arg0 + US_JP(0xECE, 0xEB6))] - US_JP(0x20, 0x1C));
    // Read the selected slot once: the store to 0xEDF and the loop's stride both use it.
    index = *(u8 *)(arg0 + US_JP(0xECE, 0xEB6));
    *(s32 *)(arg0 + US_JP(0xEE4, 0xECC)) = 1;
    *(u8 *)(arg0 + US_JP(0xEDF, 0xEC7)) = index;
    // Clear the busy flag if any of the slot's four state bytes is zero.
    for (i = 0; i < 4; i++) {
        if (*(u8 *)((u8 *)arg0 + index * US_JP(0x58, 0x54) + i - US_JP(0x1E, 0x1A)) == 0) {
            *(s32 *)(arg0 + US_JP(0xEE4, 0xECC)) = 0;
            break;
        }
    }
    return 1;
}
/* mkdraft:func_82F00460 end */

void func_82F00580(u8 *arg0) {
    // FAKE: the comma expression puts arg0 second in the addu; diff score 10 without it.
    func_8004C54C(65, Move_GetName((arg0[US_JP(0xECF, 0xEB7)] + (0, arg0))[US_JP(0xED0, 0xEB8)]));
    func_8004C54C(66, Move_GetName(((u8(*)[US_JP(0x58, 0x54)])arg0)[arg0[US_JP(0xECE, 0xEB6)]][arg0[US_JP(0xED0, 0xEB8)] - US_JP(31, 27)]));
}

void func_82F005F8(void *arg0, s32 arg1) {
    if (arg1 == 1) {
        *(u8 *)((u8 *)(u32)arg0 + 0x1E) = 0;
        Audio_PlayCue(0x14);
        return;
    }
    if (arg1 != 0) {
        *(u8 *)((u8 *)(u32)arg0 + 0x1E) = 1;
        Audio_PlayCue(3);
    }
}


void func_82F00644(void *arg0, s32 arg1) {
    if (arg1 != 0) {
        (*(s8 *)((u8 *)(arg0) + (0x1E))) = 1;
        Audio_PlayCue(3);
    }
}


void func_82F00670(void *arg0, s32 arg1) {
    if (arg1 != 0) {
        (*(s8 *)((u8 *)(arg0) + (0x1E))) = 1;
        Audio_PlayCue(3);
    }
}


void func_82F0069C(void *arg0, s32 arg1) {
    if (arg1 != 0) {
        (*(s8 *)((u8 *)(arg0) + (0x1E))) = 1;
        Audio_PlayCue(3);
    }
}


void func_82F006C8(void *arg0, s32 arg1) {
    if (arg1 != 0) {
        (*(s8 *)((u8 *)(arg0) + (0x1E))) = 6;
        Audio_PlayCue(3);
    }
}

void func_82F006F4(void *arg0) {
    (*(s8 **)((u8 *)arg0 + US_JP(0xEF4, 0xEDC)))[US_JP(0x244, 0x22C)] =
        *(s8 *)((u8 *)arg0 - ((s32)0 - (s32)*(u8 *)((u8 *)arg0 + US_JP(0xECE, 0xEB6))) + US_JP(0xEEB, 0xED3));
    (*(s8 **)((u8 *)arg0 + US_JP(0xEF4, 0xEDC)))[US_JP(0x245, 0x22D)] =
        *(u8 *)((u8 *)arg0 + US_JP(0xED0, 0xEB8)) - 1;
    (*(s8 **)((u8 *)arg0 + US_JP(0xEF4, 0xEDC)))[US_JP(0x246, 0x22E)] =
        *(u8 *)((u8 *)arg0 - ((s32)0 - (s32)*(u8 *)((u8 *)arg0 + US_JP(0xECF, 0xEB7))) + US_JP(0xED0, 0xEB8));
}

void func_82F00730(void *arg0, s32 arg1) {
    if (arg1 == 1) {
        (*(s8 *)((u8 *)(arg0) + (0x1E))) = 0;
        Audio_PlayCue(0x11);
        func_82F006F4(arg0);
        return;
    }
    if (arg1 != 0) {
        (*(s8 *)((u8 *)(arg0) + (0x1E))) = 6;
        Audio_PlayCue(3);
    }
}

void func_82F00788(void *arg0) {
    (*(s8 **)((u8 *)arg0 + US_JP(0xEF4, 0xEDC)))[US_JP(0x244, 0x22C)] =
        *(s8 *)((u8 *)arg0 - ((s32)0 - (s32)*(u8 *)((u8 *)arg0 + US_JP(0xECE, 0xEB6))) + US_JP(0xEEB, 0xED3));
    (*(s8 **)((u8 *)arg0 + US_JP(0xEF4, 0xEDC)))[US_JP(0x245, 0x22D)] = -1;
    (*(s8 **)((u8 *)arg0 + US_JP(0xEF4, 0xEDC)))[US_JP(0x246, 0x22E)] =
        *(u8 *)((u8 *)arg0 - ((s32)0 - (s32)*(u8 *)((u8 *)arg0 + US_JP(0xECF, 0xEB7))) + US_JP(0xED0, 0xEB8));
}

void func_82F007C0(void *arg0, s32 arg1) {
    if (arg1 == 1) {
        (*(s8 *)((u8 *)(arg0) + (0x1E))) = 0;
        Audio_PlayCue(0x11);
        func_82F00788(arg0);
        return;
    }
    if (arg1 != 0) {
        (*(s8 *)((u8 *)(arg0) + (0x1E))) = 5;
        Audio_PlayCue(3);
    }
}

extern void GfxImage_FillRectangle(void *, s32, s32, s32, s32, s32);
void func_82F00818(s32 arg0, s32 arg1, s32 arg2) {
    GfxImage_FillRectangle(&D_800D0510, 0, 0, 0x280, 0x1E0, 0);
}

/* mkdraft:func_82F00860 begin */
extern f32 func_818055E0(void *, u8 *);
extern u8 *func_818054D0(void *, u8);
extern void WidgetResources_DrawRecords(s32, s32, s32);
extern void WidgetResources_DrawSelection(s32, s32, s32);

void func_82F00860(s32 arg0, void *arg1, void *arg2) {
    u8 *entry;
    u8 *base;
    f32 fade;
    s32 alpha;
    s32 i;
    u8 *text;

    base = arg1;
    fade = func_818055E0(arg0, base);
    entry = func_818054D0(arg0, *(u8 *)(base + 0x1F));
    WidgetResources_DrawRecords(arg0, (s32)base, (s32)arg2);
    Font_ResetDrawState();
    Font_SetActive(8, 1);
    alpha = (s32)(255.0f * fade);
    Font_SetEnvColor(0xFF, 0xFF, 0xFF, alpha);
    for (i = 0; i != 6; i++) {
        if (*(u8 *)(base + i * US_JP(0x58, 0x54) + 0x38) == 0) {
            continue;
        }
        text = base + i * US_JP(0x58, 0x54) + 0x6C;
        if ((*(s32 *)((u8 *)entry + 0x20) != 0) && ((i + 1) == *(u8 *)(base + US_JP(0xECE, 0xEB6)))) {
            Font_SetEnvColor(0xFF, 0xFF, 0, alpha);
        }
        Font_Printf(*(s16 *)((u8 *)arg2 + 0) + ((i % 2) * 0x6C) + 0xC,
                      *(s16 *)((u8 *)arg2 + 2) + ((i / 2) * 0x1A) + 0xA,
                      text);
        if ((*(s32 *)((u8 *)entry + 0x20) != 0) && ((i + 1) == *(u8 *)(base + US_JP(0xECE, 0xEB6)))) {
            Font_SetEnvColor(0xFF, 0xFF, 0xFF, alpha);
        }
    }
    Font_EndDraw();
    WidgetResources_DrawSelection(arg0, (s32)base, (s32)arg2);
}
/* mkdraft:func_82F00860 end */

void func_82F00A3C(void *arg0, s32 arg1) {
    if (arg1 < 0) {
        *(u8 *)((u8 *)(u32)arg0 + 0x1E) = 10;
        Audio_PlayCue(3);
        return;
    }
    if (arg1 != 0) {
        if (*(u8 *)((u8 *)(u32)arg0 + arg1 * US_JP(0x58, 0x54) - US_JP(0x20, 0x1C)) > 0) {
            if (*(s8 *)((u8 *)(u32)arg0 + arg1 + US_JP(0xEEB, 0xED3)) < 0) {
                *(u8 *)((u8 *)(u32)arg0 + 0x1E) = 4;
                Audio_PlayCue(5);
            } else if (*(s32 *)((u8 *)(u32)arg0 + US_JP(0xEE8, 0xED0)) != 0) {
                *(u8 *)((u8 *)(u32)arg0 + 0x1E) = 3;
                Audio_PlayCue(5);
            } else if (*(u8 *)((u8 *)(u32)arg0 + US_JP(0xED1, 0xEB9)) != 0) {
                *(u8 *)((u8 *)(u32)arg0 + 0x1E) = 5;
                Audio_PlayCue(0x90);
            } else {
                *(u8 *)((u8 *)(u32)arg0 + 0x1E) = 2;
                Audio_PlayCue(5);
            }
        } else {
            Audio_PlayCue(5);
        }
    }
}

/* mkdraft:func_82F00B28 begin */
extern s32 func_80062F98(u8);
extern s32 func_80063044(u8);


void func_82F00B28(void *arg0, s32 arg1) {
    u8 *base = (u8 *)(u32)arg0;
    s32 result[2];

    if (arg1 < 0) {
        // FAKE: empty if/else on a short-circuit condition. The bodyless branches leave a
        // two-predecessor merge block ahead of the store below; without it IDO folds that
        // store's saved-parameter use back to $a0, while retail reaches it through $a2
        // (`sb $t6, 0x1E($a2)` at 0xCD1EC). Diff score 5 without the if/else.
        if ((arg1 == -1) || (arg1 == 1)) {
        } else {
        }
        *(base + 0x1E) = 5;
        Audio_PlayCue(3);
        return;
    }
    if (arg1 == 0) {
        return;
    }
    // Records are 0x58 bytes long, selected by the u8 index at 0xEDF; arg1 then indexes the
    // byte inside the record, biased by 0x1F.
    if (((u8 (*)[US_JP(0x58, 0x54)])base)[base[US_JP(0xEDF, 0xEC7)]][arg1 - US_JP(0x1F, 0x1B)] != 0) {
        s32 value = ((u8 (*)[US_JP(0x58, 0x54)])base)[base[US_JP(0xEDF, 0xEC7)]][arg1 - US_JP(0x1F, 0x1B)];

        //!bug switch values outside 0..7 leave result uninitialized; the unsigned bound test
        // also sends negative values down that path.
        switch (*(s32 *)(base + US_JP(0xEC8, 0xEB0))) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            result[0] = func_80063044(value);
            break;
        case 5:
        case 6:
        case 7:
            result[0] = func_80062F98(value);
            break;
        }
        if (result[0] >= 0x33) {
            *(base + 0x1E) = 7;
            Audio_PlayCue(5);
        } else {
            *(base + 0x1E) = 8;
            Audio_PlayCue(2);
        }
    } else {
        Audio_PlayCue(5);
    }
}
/* mkdraft:func_82F00B28 end */

extern s32 func_80064474(u8, u16);
// Returns the gender-symbol string shown after a Pokemon's name. func_80064474
// returns 0 (genderless), 1 or 2 from the species byte at +0x0 and the word at
// +0x16. Species 29 and 32 (Nidoran) get the empty string D_82F031CC while the
// name at +0x34 still equals the species name from Pokemon_GetSpeciesName.
//@src/641E0.c
u8 *func_82F00C2C(u8 *pokemon) {
    u8 gender;
    s32 species;

    gender = func_80064474(pokemon[0], *(u16 *)(pokemon + 0x16));
    species = pokemon[0];
    if (((species == NIDORAN_FEMALE) || (species == NIDORAN_MALE)) &&
        (HAL_Strcmp((s8 *)(pokemon + 0x34), (s8 *)Pokemon_GetSpeciesName(pokemon[0])) == 0)) {
        return D_82F031CC;
    }
    switch (gender) {
        case 0:
            return "";
        case 1:
            return Text_GetString(13, 29);
        case 2:
            return Text_GetString(13, 30);
    }
    //!bug no return for a gender value other than 0, 1 or 2; $v0 still holds that value.
}

extern void WidgetResources_DrawRecords(s32, s32, s32);
extern void WidgetResources_DrawSelection(s32, s32, s32);
extern s32 Move_GetType(u8);
extern u8 *func_81602C68(s32);
extern void func_818006FC(s32, s32, s32, f32);
// FAKE: Icon_Draw is void in src/4CC20.c; an int-returning declaration keeps $v0 busy after
// the call so the display-list pointers below land in $v1 as in the ROM.
extern s32 Icon_Draw(s32, s32, s32, s32, s32);
// 0x58-byte party records; arg1[0xECE] selects one (1-based) from the array at arg1 + 0x38.
void func_82F00CF4(s32 arg0, u8 *arg1, s16 *arg2) {
    s16 x;
    u8 *mon;
    s16 y;
    f32 fade;
    u8 *entry;
    u8 *rgb;
    s32 i;
    s32 alpha;
    u8 type; // FAKE: holding the first type in a declared u8 orders the beq operands and stack temps.

    mon = ((MonRec58 *)(arg1 + 0x38))[arg1[US_JP(0xECE, 0xEB6)] - 1].b;
    fade = func_818055E0((void *)arg0, arg1);
    entry = func_818054D0((void *)arg0, arg1[0x1F]);
    x = arg2[0];
    y = arg2[1];
    WidgetResources_DrawRecords(arg0, (s32)arg1, (s32)arg2);
    func_818006FC(x + 0xC, y + 0x68, 0x82, fade);
    func_818006FC(x + 0xC, y + 0xD8, 0x82, fade);
    if (mon[0] > 0) {
        gSPDisplayList(D_800D0510++, D_80094E38);
        gDPSetEnvColor(D_800D0510++, 0xFF, 0xFF, 0xFF, (u32)(255.0f * fade));
        for (i = 0; i < 4; i++) {
            alpha = Move_GetType(mon[2 + i]);
            if (mon[2 + i] != 0) {
                Texture_Draw(x + 0xC, y + i * 26 + 0x70, (s32)func_82F00020(alpha), 0, 0);
            }
        }
        Texture_Draw(x + 0x3E, y + 0x4E, (s32)func_82F00020(Pokemon_GetType1(mon[0])), 0, 0);
        if ((type = Pokemon_GetType1(mon[0])) != Pokemon_GetType2(mon[0])) {
            Texture_Draw(x + 0x56, y + 0x4E, (s32)func_82F00020(Pokemon_GetType2(mon[0])), 0, 0);
        }
        Icon_Draw(x + 0xC, y + 0x24, (s32)arg1 + US_JP(0x248, 0x230), 0, 1);
        gSPDisplayList(D_800D0510++, D_80094F50);
        Font_ResetDrawState();
        alpha = 255.0f * fade;
        Font_SetEnvColor(0xFF, 0xFF, 0xFF, alpha);
        Font_SetActive(8, 1);
        Font_Printf(x + 0xC, y + 0xA, "%s%s", mon + 0x34, func_82F00C2C(mon));
        Font_SetActive(4, -1);
        Font_Printf(x + 0x36, y + 0x26, "%s%d", Text_GetString(13, 0x15), mon[0x1D]);
        Font_SetActive(4, 0);
        Font_Printf(x + 0x56, y + 0x3A, "%d", *(u16 *)(mon + 0x28));
        Font_SetActive(4, 1);
        for (i = 0; i < 4; i++) {
            if (mon[2 + i] > 0) {
                rgb = func_81602C68(Move_GetType(mon[2 + i]));
                if (*(s32 *)(entry + 0x20) != 0 && (i + 1) == arg1[US_JP(0xED0, 0xEB8)]) {
                    Font_SetEnvColor(0xFF, 0xFF, 0, alpha);
                } else {
                    Font_SetEnvColor(rgb[0], rgb[1], rgb[2], alpha);
                }
                Font_Printf(x + 0x24, y + i * 26 + 0x72, Move_GetName(mon[2 + i]));
            }
        }
        Font_SetEnvColor(0xFF, 0xFF, 0xFF, alpha);
        Font_SetActive(4, 1);
        Font_PrintfAligned(x + 0x7A, y + 0xE0, 2, "%d", *(u16 *)(mon + 0x2A));
        Font_PrintfAligned(x + 0x7A, y + 0xF4, 2, "%d", *(u16 *)(mon + 0x2C));
        Font_PrintfAligned(x + 0x7A, y + 0x108, 2, "%d", *(u16 *)(mon + 0x30));
        Font_PrintfAligned(x + 0x7A, y + 0x11C, 2, "%d", *(u16 *)(mon + 0x32));
        Font_PrintfAligned(x + 0x7A, y + 0x130, 2, "%d", *(u16 *)(mon + 0x2E));
        Font_EndDraw();
    }
    WidgetResources_DrawSelection(arg0, (s32)arg1, (s32)arg2);
}
void func_82F01220(void *arg0, s32 arg1) {
    if (arg1 < 0) {
        ((u8 *)arg0)[0x1E] = 1;
        Audio_PlayCue(3);
        return;
    }
    if (((u8 *)arg0)[US_JP(0xED0, 0xEB8) + arg1] > 0) {
        Audio_PlayCue(0x90);
        ((u8 *)arg0)[0x1E] = (*(s32 *)((u8 *)arg0 + US_JP(0xEE4, 0xECC)) != 0) ? 6 : 9;
    } else if (arg1 != 0) {
        Audio_PlayCue(5);
    }
}

void func_82F012AC(s32 arg0, u8 *arg1, s16 *arg2) {
    f32 fade;
    f32 alpha_float;
    u8 *entry;
    s32 alpha;
    s32 i;
    s32 x, y;
    u8 *move;
    u8 *color;
    s32 type;
    Gfx **display;

    entry = func_818054D0((void *)arg0, arg1[31]);
    fade = func_818055E0((void *)arg0, arg1);
    WidgetResources_DrawRecords(arg0, (s32)arg1, (s32)arg2);
    func_818006FC(arg2[0] + 12, arg2[1] + 32, 326, fade);
    Font_ResetDrawState();
    Font_SetActive(8, 1);
    alpha_float = 255.0f * fade;
    alpha = (s32)alpha_float;
    Font_SetEnvColor(255, 255, 255, alpha);
    for (i = 0, move = arg1; i < 14; i++, move++) {
        x = (i % 2) * 168;
        x += arg2[0] + 36;
        y = (i / 2) * 26;
        y += arg2[1] + 40;
        if (!arg1) {}
        if (!arg1) {}
        if (move[US_JP(3793, 3769)] > 0) {
            color = func_81602C68(Move_GetType(move[US_JP(3793, 3769)]));
            if (*(s32 *)(entry + 32) && i + 1 == arg1[US_JP(3791, 3767)]) {
                Font_SetEnvColor(255, 255, 0, (s32)((f32)255.0 * fade));
            } else {
                Font_SetEnvColor(color[0], color[1], color[2], alpha);
            }
            Font_Printf(x, y, Move_GetName(move[US_JP(3793, 3769)]));
        }
    }
    Font_EndDraw();
    display = (Gfx **)&D_800D0510;
    gSPDisplayList((*display)++, D_80094E38);
    gDPSetEnvColor((*display)++, 255, 255, 255, (u32)alpha_float);
    for (i = 0, move = arg1; i != 14; i++, move++) {
        type = Move_GetType(move[US_JP(3793, 3769)]);
        x = (i % 2) * 168;
        x += arg2[0] + 12;
        y = (i / 2) * 26;
        y += arg2[1] + 40;
        if (!arg1) {}
        if (move[US_JP(3793, 3769)] != 0) {
            Texture_Draw(x, y, func_82F00020(type), 0, 0);
        }
    }
    gSPDisplayList(D_800D0510++, D_80094F50);
    WidgetResources_DrawSelection(arg0, (s32)arg1, (s32)arg2);
}
extern s32 Move_GetPower(u8);
extern u32 Move_GetAccuracy(u8);
void func_82F01658(s32 x, s32 y, s32 arg2, f32 arg3) {
    f32 pct;
    s32 level;
    s32 w;
    u8 *rgb;
    s32 alpha;

    level = Move_GetPower((u8)arg2);

    if (arg2 == 0) {
        return;
    }
    if (arg3 < 0.01) {
        return;
    }
    rgb = func_81602C68(Move_GetType((u8)arg2));
    Font_ResetDrawState();
    Font_SetActive(8, 0);
    alpha = 255.0f * arg3;
    Font_SetEnvColor(rgb[0], rgb[1], rgb[2], alpha);
    Font_Printf(x + 0xB, y + 0xB, Move_GetName((u8)arg2));
    Font_SetActive(4, 0);
    w = Font_MeasureTextExtent(4, 0, "%s%s", Text_GetString(0xD, 1), Text_GetString(0xD, 0x16));
    Font_Printf(x + w + 0x97, y + 0xF, Type_GetName(Move_GetType((u8)arg2)));
    Font_SetEnvColor(0xFF, 0xFF, 0xFF, alpha);
    Font_Printf(x + 0x97, y + 0xF, "%s%s", Text_GetString(0xD, 1), Text_GetString(0xD, 0x16));
    if (level < 2) {
        Font_Printf(x + 0xB, y + 0x23, "%s%s---", Text_GetString(0xD, 0xF), Text_GetString(0xD, 0x16));
    } else {
        Font_Printf(x + 0xB, y + 0x23, "%s%s%3d", Text_GetString(0xD, 0xF), Text_GetString(0xD, 0x16), level);
    }
    pct = Move_GetAccuracy((u8)arg2) * 100.0f / 255.0f;
    Font_Printf(x + 0x89, y + 0x23, "%s%s%3.0f", Text_GetString(0xD, 0x10), Text_GetString(0xD, 0x16), pct);
    Font_SetLineHeight(0x14);
    Font_Printf(x + 0xB, y + 0x3B, Text_GetString(7, arg2 - 1));
    Font_EndDraw();
}

extern void WidgetResources_DrawRecords(s32, s32, s32);
extern void WidgetResources_DrawSelection(s32, s32, s32);
void func_82F01958(void *arg0, void *arg1, s16 *arg2) {
    s32 value;
    f32 weight;

    weight = func_818055E0(arg0, (u8 *)arg1);
    WidgetResources_DrawRecords((s32)arg0, (s32)arg1, (s32)arg2);
    value = ((unk_func_82F01958 *)arg1)->unk_ED0[((unk_func_82F01958 *)arg1)->unk_ECF];
    func_82F01658(arg2[0], arg2[1], value, weight);
    WidgetResources_DrawSelection((s32)arg0, (s32)arg1, (s32)arg2);
}

void func_82F019CC(void *arg0, void *arg1, s16 *arg2) {
    s32 value;
    f32 weight;

    weight = func_818055E0(arg0, (u8 *)arg1);
    WidgetResources_DrawRecords((s32)arg0, (s32)arg1, (s32)arg2);
    value = ((u8 (*)[US_JP(88, 84)])arg1)[((u8 *)arg1)[US_JP(3790, 3766)]][((u8 *)arg1)[US_JP(3792, 3768)] - US_JP(31, 27)];
    func_82F01658(arg2[0], arg2[1], value, weight);
    WidgetResources_DrawSelection((s32)arg0, (s32)arg1, (s32)arg2);
}

extern u8 func_8005D92C(s32);
extern s32 func_8005DF20(s32);

// 0x58-byte record. func_82F01A5C copies it verbatim from the 0x60-byte
// roster entries into the six-entry buffer at arg0 + 0x38, so only its size
// and the word-aligned copy are established.


s32 func_82F01A5C(void *arg0) {
    unk_func_82F01A5C *out;
    u8 *record;
    u8 *state;
    u8 *probe;
    s32 count;
    s32 index;
    s32 port;
    u8 *base;

    base = (u8 *)arg0 + 0x38;
    // Roster pointer; holds the same object whose buffer is cleared next.
    state = *(u8 **)((u8 *)arg0 + US_JP(0xEF4, 0xEDC));
    _bzero(base, US_JP(0x210, 0x1F8));
    // Count occupied roster entries (stride 0x60), up to six.
    count = 0;
    probe = state;
    while (count != 6) {
        if (*probe == 0) {
            break;
        }
        count++;
        probe += US_JP(0x60, 0x5C);
    }
    if (count > 0) {
        index = 0;
        record = state;
        out = (unk_func_82F01A5C *)base;
        do {
            // 1-based port id; 1-4 are the four Transfer Pak ports.
            port = ((s8 *)record)[US_JP(0x58, 0x54)] - 1;
            *out = *(unk_func_82F01A5C *)record;
            if (port >= 0 && port < 4) {
                if (GbSave_GetPortAvailability(port) == 0) {
                    GbPak_EnablePullShutdown(port);
                    *(s32 *)((u8 *)arg0 + US_JP(0xEC8, 0xEB0)) = func_8005D92C(port);
                    *(s32 *)((u8 *)arg0 + US_JP(0xEE8, 0xED0)) = func_8005DF20(port);
                    ((u8 *)arg0)[US_JP(0xEEC, 0xED4) + index] = index;
                } else {
                    return 0;
                }
            } else {
                // No cartridge in the slot.
                ((s8 *)arg0)[US_JP(0xEEC, 0xED4) + index] = -1;
            }
            index++;
            record += US_JP(0x60, 0x5C);
            out++;
        } while (index != count);
    }
    return 1;
}

extern void WidgetState_Initialize(void *, s32, s32, void *, s32);
s32 func_82F01BAC(void *arg0, s32 arg1, void *arg2) {
    _bzero(arg0, US_JP(0xEF8, 0xEE0));
    *(s32 *)((u8 *)(u32)arg0 + US_JP(0xEF4, 0xEDC)) = (s32)arg2;
    *(s8 *)((u8 *)(u32)arg2 + US_JP(0x244, 0x22C)) = -1;
    if (func_82F01A5C(arg0) == 0) {
        return 0;
    }
    WidgetState_Initialize(
        arg0,
        *(u8 *)((u8 *)(u32)*(s32 *)((u8 *)(u32)arg0 + US_JP(0xEF4, 0xEDC)) + US_JP(0x240, 0x228)),
        0xB,
        D_82F03100,
        arg1);
    *(u8 *)((u8 *)(u32)arg0 + 0x1E) = 1;
    return 1;
}

extern void func_8180132C(s32);
s32 func_81801388(s32, s32);
extern void WidgetState_Update(u8 *);
void func_81600AF0(s32 arg0, s32 arg1, s32 arg2);
extern u8 D_446E30;
extern u8 D_1000000[];
extern u8 D_447D00[];
s32 func_8004C4B0(s32 value);
void WidgetTree_OpenMessagePanel_fragment4(u8 *arg0);
void func_81801F60(u8 *arg0);
void func_81801794(void);
extern void Audio_PlayMusic(s32);
s32 func_81801388(s32, s32);
void func_81600AF0(s32 arg0, s32 arg1, s32 arg2);
s32 func_82F01C34(s32 arg0) {
    Game_ReadInputs();
    WidgetState_Update(&D_82F032C0);
    if (func_82F00460(&D_82F032C0) != 0) {
        func_81600AF0((*(s32 *)((u8 *)(&D_82F032C0) + (4))), (s32) &D_82F02B28, 1);
        func_81600AF0((*(s32 *)((u8 *)(&D_82F032C0) + (4))), (s32) &D_82F02F48, 1);
    }
    if ((*(u8 *)((u8 *)(&D_82F032C0) + (US_JP(0xECF, 0xEB7)))) != (*(u8 *)((u8 *)(&D_82F032C0) + (US_JP(0xEE0, 0xEC8))))) {
        (*(u8 *)((u8 *)(&D_82F032C0) + (US_JP(0xEE0, 0xEC8)))) = (u8) (*(u8 *)((u8 *)(&D_82F032C0) + (US_JP(0xECF, 0xEB7))));
        func_81600AF0((*(s32 *)((u8 *)(&D_82F032C0) + (4))), (s32) &D_82F0305C, 1);
    }
    if ((*(u8 *)((u8 *)(&D_82F032C0) + (US_JP(0xED0, 0xEB8)))) != (*(u8 *)((u8 *)(&D_82F032C0) + (US_JP(0xEE1, 0xEC9))))) {
        (*(u8 *)((u8 *)(&D_82F032C0) + (US_JP(0xEE1, 0xEC9)))) = (u8) (*(u8 *)((u8 *)(&D_82F032C0) + (US_JP(0xED0, 0xEB8))));
        func_81600AF0((*(s32 *)((u8 *)(&D_82F032C0) + (4))), (s32) &D_82F030CC, 1);
    }
    func_82F00580(&D_82F032C0);
    if (((*(u8 *)((u8 *)(&D_82F032C0) + (0x1D))) == 0) && ((*(u8 *)((u8 *)(&D_82F032C0) + (0x1C))) == 0) && ((*(u8 *)((u8 *)(&D_82F032C0) + (0x1E))) == 0)) {
        if (func_81801388(0x10, 1) != 0) {
            arg0 = 1;
        }
    } else {
        func_8180132C(0x10);
    }
    return arg0;
}

extern void func_818017A8();
extern void WidgetDefinitions_Draw(s32 *);

void func_82F01D38(s32 arg0) {
    BgStage_DrawFrame();
    func_818017A8();
    WidgetDefinitions_Draw(&D_82F032C0);
    BgStage_AdvanceFrame();
}

s32 func_82F01C34(s32);
void func_82F01D74(s32 arg0, s32 arg1) {
    s32 temp_v0;
    s32 var_s0;

    var_s0 = 0;
    do {
        temp_v0 = func_82F01C34(var_s0);
        var_s0 = temp_v0;
        func_82F01D38(temp_v0);
    } while (var_s0 != 1);
}

s32 func_8004C4B0(s32 value);
void WidgetTree_OpenMessagePanel_fragment4(u8 *arg0);
void func_81801F60(u8 *arg0);
void func_81801794(void);
void func_82F01DC4(s32 arg0, s32 arg1) {
    s32 sp24;

    Asset_LoadToSegment((s32) ((u32) ((s32) D_1000000 & 0x0F000000) >> 0x18), &D_446E30, D_447D00, 0);
    Gfx_InitDisplayListBuffers(0x10000, 0);
    sp24 = StageContext_Allocate(1, 0, 2, 0, 2, 1);
    ResourceManager_Init(0x10F);
    ResourceManager_LoadTextureFile(0x14C);
    func_8004C4B0(0x49);
    func_8004C4B0(6);
    func_8004C4B0(7);
    func_8004C4B0(0xC);
    func_8004C4B0(0xD);
    WidgetTree_OpenMessagePanel_fragment4(&D_82F032C0);
    func_81801F60(&D_82F031C8);
    Font_Init(0xC, 0);
    StageContext_Activate(sp24);
    StageLoader_RunFrames(2);
    StageFade_StartFromOpaque(1);
    func_81801794();
    Audio_PlayMusic(0x5E);
}

extern void func_80047610();
extern void func_8004C398();

void func_82F01EC8(s32 arg0, s32 arg1) {
    StageContext_Deactivate();
    func_80047610();
    func_8004C398();
    Gfx_FreeDisplayListBuffers();
}

s32 fragment8_main(s32 arg0, s32 arg1) {
    s32 state;
    s32 result;
    main_pool_push_state(0x544D434E);
    state = MainPool_AllocState(main_pool_get_available(), 0);
    result = func_81600E28(state, 1, 0xF);
    MainPool_FinalizeAllocation(state);
    if (func_82F01BAC(&D_82F032C0, result, arg1) != 0) {
        func_82F01DC4(arg0, arg1);
        func_82F01D74(arg0, arg1);
        func_82F01EC8(arg0, arg1);
    }
    main_pool_pop_state(0x544D434E);
    return 0;
}
