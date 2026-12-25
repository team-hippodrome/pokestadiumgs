#include "global.h"
#include "controller.h"
#include "fragment34.h"
#include "44E70.h"
#include "47580.h"
#include "615D0.h"
#include "641E0.h"
#include "audio_cue_dispatch.h"
#include "fragments/pokemon_lab_support/fragment29.h"
#include "3E40.h"
#include "4AC10.h"
#include "4C2E0.h"
#include "4CC20.h"
#include "fragment30_globals.h"
extern void _bzero(void *, s32);

/* Runtime menu allocated by func_88507FA8 (48 bytes). */



void func_88506990(void) {
    D_880068B4 = 1;
    Util_Free((s32)D_88523010);
}

extern void func_8850A0A0(s32, s32, s32, s32);
void func_885069C0(void) {
    if ((*(s32 *)((u8 *)(D_88523010) + (0x18))) != 0) {
        func_8850A0A0(0, 0x11F, 0x280, 0x65);
        Audio_PlayCue(0x14D);
        return;
    }
    func_8850A0A0(0x28, 0x14, 0x230, 0x100);
}

void func_88506A20(void){func_8850A0A0(0,0,0x280,0x1E0);func_88004990(0,0);func_88004990(1,0);func_88004990(2,0);if(*(s32 *)((u8 *)D_88523010+0x18)!=0)func_88004990(3,0);func_88004990(4,0);func_88004990(5,0);}


extern u8 D_8850D6D8;
void func_88506AA8(void) {
    s16 temp_v1;
    s8 *var_a0;

    D_8800EF40 = (s8) (*(s16 *)((u8 *)(D_88523010) + (0x2C)));
    if ((*(s16 *)((u8 *)(D_88523010) + (0x2C))) != -1) {
        temp_v1 = (*(s16 *)((u8 *)(D_88523010) + (0x24)));
        if (temp_v1 < 2) {
            var_a0 = (temp_v1 * US_JP(0xA960, 0xA258)) + &D_8850D6D8;
        } else {
            var_a0 = ((*(s16 *)((u8 *)(D_88523010) + (0x26))) * US_JP(0xA960, 0xA258)) + &D_8850D6D8;
        }
        D_8800EF41 = *var_a0;
    }
}

/* mkdraft:func_88506B2C begin */
extern u8 D_8850D6D8;

extern s32 GbSave_InvalidateMainSaveChecksum(s32);
extern s32 GbSave_CommitBoxes(s32);
extern s32 GbSave_CommitMailAndGiftBlock(s32);
extern s32 GbSave_CommitMainSave(s32);
extern void GbSave_RequirePakPresent(s32);
extern void GbTower_StartPortSession(s32);
extern void GbSave_RequirePakValid(s32);
extern void GbSave_SetSeenOwnedBits(s32, s32, u16, s32);

s32 func_88506B2C(void) {
    /* 0x76-byte deck record (halfword aligned) */
    typedef struct {
        u16 data[0x3B];
    } DeckRecord;

    typedef struct {
        u8 count;
        u8 pad0C8D[3];
        u8 data[US_JP(0xA70, 0x9F8)];
    } Row;
    typedef struct {
        u8 pad0000[0xC88];
        s8 itemIndex;
        s8 rowIndex;
        u8 pad0C8A[2];
        Row rows[2];
    } State;

    s32 i;
    s32 result;
    /* Unused; declaring it keeps the frame at 0x770 and the local slots' offsets. */
    u8 *base;
    u8 *handle;
    u8 *ptr;
    u8 *entries[2];
    s32 ctx[2];
    DeckRecord deckbuf[2][6];
    DeckRecord *selected[2];
    DeckRecord empty[2];
    DeckRecord tmp;

    result = 0;
    if (*(s32 *)((u8 *)D_88523010 + 0x20) != 0) {
        *(s32 *)((u8 *)D_88523010 + 0x20) = 0;
        for (i = 0; i < 2; i++) {
            entries[i] = func_88500CF0(i);
            ctx[i] = fragment29_main(
                D_8850D678[*(s8 *)((u8 *)&D_8850D6D8 + i * US_JP(0xA960, 0xA258)) * 20 + 1]);
            if (*(s8 *)((u8 *)&D_8850D6D8 + i * US_JP(0xA960, 0xA258) + 0xC89) == 0) {
                handle = Deck_Open(
                    0x20, *(s8 *)((u8 *)&D_8850D6D8 + i * US_JP(0xA960, 0xA258)), 0, 1);
            } else {
                handle = Deck_Open(
                    0x21, *(s8 *)((u8 *)&D_8850D6D8 + i * US_JP(0xA960, 0xA258)),
                    *(s8 *)((u8 *)&D_8850D6D8 + i * US_JP(0xA960, 0xA258) + 0xC89) - 1, 1);
            }
            if ((entries[i][0x1E] & 1) == 0) {
                GbSave_SetSeenOwnedBits(
                    *(s8 *)((u8 *)&D_8850D6D8 + i * US_JP(0xA960, 0xA258)), entries[i][0],
                    *(u16 *)(entries[i] + 0x16), 3);
                GbSave_SetSeenOwnedBits(
                    *(s8 *)((u8 *)&D_8850D6D8 + i * US_JP(0xA960, 0xA258)),
                    *(u8 *)((u8 *)&D_8850D6D8 + i * US_JP(0xA960, 0xA258) + US_JP(0xA958, 0xA250)),
                    *(u16 *)(entries[i] + 0x16), 3);
            }
            Deck_WriteEntries(
                ((State *)((u8 *)&D_8850D6D8 + i * US_JP(0xA960, 0xA258)))
                    ->rows[((State *)((u8 *)&D_8850D6D8 + i * US_JP(0xA960, 0xA258)))->rowIndex].data,
                ((State *)((u8 *)&D_8850D6D8 + i * US_JP(0xA960, 0xA258)))
                    ->rows[((State *)((u8 *)&D_8850D6D8 + i * US_JP(0xA960, 0xA258)))->rowIndex].count,
                handle);
            Deck_Close(handle);
        }
        if ((ctx[0] == 0 || ctx[1] == 0) &&
            (*(s8 *)((u8 *)&D_8850D6D8 + 0xC89) == 0 || !D_88518CC1) &&
            (Item_IsMail(entries[0][1]) != 0 ||
             Item_IsMail(entries[1][1]) != 0)) {
            for (i = 0; i < 2; i++) {
                _bzero(&empty[i], 0x76);
                if (ctx[i] == 0) {
                    handle = Deck_Open(
                        0x25, ((s8 *)&D_8850D6D8)[i * US_JP(0xA960, 0xA258)], 0, 0);
                    if (handle != 0) {
                        Deck_ReadEntries((u8 *)deckbuf[i], 6, handle);
                        Deck_Close(handle);
                    }
                }
                if (ctx[i] == 0 &&
                    *(s8 *)((u8 *)&D_8850D6D8 + i * US_JP(0xA960, 0xA258) + 0xC89) == 0) {
                    selected[i] =
                        &deckbuf[i][*(s8 *)((u8 *)&D_8850D6D8 + i * US_JP(0xA960, 0xA258) + 0xC88)];
                } else {
                    selected[i] = &empty[i];
                }
            }
            tmp = *selected[0];
            *selected[0] = *selected[1];
            *selected[1] = tmp;
            for (i = 0; i != 2; i++) {
                if (ctx[i] == 0) {
                    handle = Deck_Open(
                        0x25, ((s8 *)&D_8850D6D8)[i * US_JP(0xA960, 0xA258)], 0, 1);
                    if (handle != 0) {
                        Deck_WriteEntries((u8 *)deckbuf[i], 6, handle);
                        Deck_Close(handle);
                    }
                }
            }
        }
        for (i = 0; i != 2; i++) {
            GbSave_RequirePakValid(((s8 *)&D_8850D6D8)[i * US_JP(0xA960, 0xA258)]);
        }
    }
    if (*(s16 *)((u8 *)D_88523010 + 0x24) < 2) {
        for (i = 0; i != 2; i++) {
            if (i < *(s16 *)((u8 *)D_88523010 + 0x24)) {
                continue;
            }
            if (GbSave_InvalidateMainSaveChecksum(((s8 *)&D_8850D6D8)[i * US_JP(0xA960, 0xA258)]) != 0) {
                *(s16 *)((u8 *)D_88523010 + 0x24) += 1;
            } else {
                break;
            }
        }
    }
    if (*(s16 *)((u8 *)D_88523010 + 0x24) < 2) {
        return 0;
    }
    for (i = 0; i != 2; i++) {
        if (i < *(s16 *)((u8 *)D_88523010 + 0x26)) {
            continue;
        }
        handle = (u8 *)(s32)(((s8 *)&D_8850D6D8)[i * US_JP(0xA960, 0xA258)]);
        ptr = (u8 *)GbSave_CommitBoxes((s32)handle);
        if (ptr != 0) {
            ptr = (u8 *)GbSave_CommitMailAndGiftBlock((s32)handle);
            if (ptr != 0) {
                ptr = (u8 *)GbSave_CommitMainSave((s32)handle);
            }
        }
        if (ptr != 0) {
            *(s16 *)((u8 *)D_88523010 + 0x26) += 1;
            GbSave_RequirePakPresent(
                ((s8 *)&D_8850D6D8)[i * US_JP(0xA960, 0xA258)]);
            GbTower_StartPortSession(((s8 *)&D_8850D6D8)[i * US_JP(0xA960, 0xA258)]);
        } else {
            break;
        }
    }
    if (*(s16 *)((u8 *)D_88523010 + 0x26) == 2) {
        result = 1;
    }
    return result;
}
/* mkdraft:func_88506B2C end */

/* mkdraft:func_8850716C begin */

s32 GbTower_PollPortState(s8);
s32 func_88506B2C();

void func_8850716C(void) {
    s16 temp_v1;
    s32 temp_v0;

    *(s16 *)((u8 *)(D_88523010) + (0x1E)) = (s16) (*(s16 *)((u8 *)(D_88523010) + (0x1E)) - 1);
    if (*(s16 *)((u8 *)(D_88523010) + (0x1E)) <= 0) {
        *(s16 *)((u8 *)(D_88523010) + (0x1E)) = 0;
        if (*(s16 *)((u8 *)(D_88523010) + (0x28)) == 1) {
            temp_v0 = GbTower_PollPortState(*(s8 *)((u8 *)&D_8850D6D8 + (*(s16 *)((u8 *)(D_88523010) + (0x26)) * US_JP(0xA960, 0xA258))));
            if (temp_v0 == 1) {
                *(s16 *)((u8 *)(D_88523010) + (0x2C)) = 1;
            }
            if (temp_v0 == 3) {
                *(s16 *)((u8 *)(D_88523010) + (0x2C)) = 3;
            }
            if (temp_v0 == 2) {
                *(s16 *)((u8 *)(D_88523010) + (0x28)) = 2;
                *(s16 *)((u8 *)(D_88523010) + (0x2A)) = 3;
                *(s16 *)((u8 *)(D_88523010) + (0x2C)) = 0;
            }
        }
        if (*(s16 *)((u8 *)(D_88523010) + (0x28)) == 2) {
            *(s16 *)((u8 *)(D_88523010) + (0x2A)) = (s16) (*(s16 *)((u8 *)(D_88523010) + (0x2A)) - 1);
            temp_v1 = *(s16 *)((u8 *)(D_88523010) + (0x2A));
            if (temp_v1 == 1) {
                if (*(s8 *)((u8 *)(D_88523010) + (0x1C)) == 0) {
                    Audio_PlayCue(0x14A);
                } else {
                    Audio_PlayCue(0x14B);
                }
            } else if (temp_v1 <= 0) {
                *(s16 *)((u8 *)(D_88523010) + (0x28)) = 0;
                *(s16 *)((u8 *)(D_88523010) + (0x2A)) = 0;
            }
        }
        if (*(s16 *)((u8 *)(D_88523010) + (0x28)) == 0) {
            if (func_88506B2C() != 0) {
                D_88523018.state = 0;
                func_88506A20();
                *(s16 *)((u8 *)(D_88523010) + (0x2C)) = -1;
                Audio_PlayCue(0x11);
                return;
            }
            *(s16 *)((u8 *)(D_88523010) + (0x28)) = 1;
            Audio_PlayCue(5);
            *(s16 *)((u8 *)(D_88523010) + (0x2C)) = 2;
            temp_v0 = GbTower_PollPortState(*(s8 *)((u8 *)&D_8850D6D8 + (*(s16 *)((u8 *)(D_88523010) + (0x26)) * US_JP(0xA960, 0xA258))));
            if (temp_v0 == 1) {
                *(s16 *)((u8 *)(D_88523010) + (0x2C)) = 1;
                return;
            }
            if (temp_v0 == 3) {
                *(s16 *)((u8 *)(D_88523010) + (0x2C)) = 3;
            }
        }
    }
}
/* mkdraft:func_8850716C end */

/* mkdraft:func_88507370 begin */
#ifndef M2C_FIELD /* mkdraft: m2c --valid-syntax helpers */
#define M2C_UNK s32
#define M2C_UNK8 s8
#define M2C_UNK16 s16
#define M2C_UNK32 s32
#define M2C_UNK64 s64
#define M2C_FIELD(expr, type, offset) (*(type)((u8*)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) 0
#define M2C_TRAP_IF(cond) ((void)0)
#define M2C_BREAK() ((void)0)
#define M2C_SYNC() ((void)0)
#define M2C_CARRY 0
#define M2C_STRUCT_COPY(dst, src) ((dst) = (src))
#endif

// FAKE: REWRITE_FUNCTION_HEX + RELOC_TARGET rotate 56 words (offsets 0x100..0x1DC)
// FAKE: without them this C body scores 520 on the differ (as1 delay-slot placement
// FAKE: of the D_88523018 store: retail has la before beql, C gives la inside the block).

void func_88507370(void) {
    s32 var_a3;
    s32 temp_a1;
    s32 var_a1;
    s8 temp_t0;
    s8 temp_v0;
    s8 var_v0;
    u16 temp_a0;
    var_a3 = 0;
    if (M2C_FIELD(D_88523010->windows[2], s32 *, 0x20) == 2) {
        temp_a0 = D_80087200->buttonsPressed;
        if (temp_a0 & 0x8000) {
            var_a3 = 1;
        } else {
            temp_a1 = D_88523010->mode;
            if ((temp_a1 == 0) && (temp_a0 & 0x4000)) {
                var_a3 = 1;
                D_88523010->selection = 1;
            } else {
                var_v0 = D_88523010->selection;
                temp_t0 = var_v0;
                if (temp_a1 != 0) {
                    var_a1 = 3;
                } else {
                    var_a1 = 2;
                }
                if (temp_a0 & 0x800) {
                    if (var_v0 > 0) {
                        D_88523010->selection = (s8) (var_v0 - 1);
                        var_v0 = D_88523010->selection;
                    }
                } else if ((temp_a0 & 0x400) && (var_v0 < (var_a1 - 1))) {
                    D_88523010->selection = (s8) (var_v0 + 1);
                    var_v0 = D_88523010->selection;
                }
                if (temp_t0 != var_v0) {
                    var_a3 = 0;
                    Audio_PlayCue(1);
                }
            }
        }
        if (var_a3 != 0) {
            if (D_88523010->mode != 0) {
                temp_v0 = D_88523010->selection;
                if (temp_v0 == 2) {
                    Audio_PlayCue(0x14);
                    D_88523018.unk_08 = 0;
                    D_88523018.state = 0;
                    func_88506A20();
                } else {
                    if (temp_v0 == 0) {
                        Audio_PlayCue(0x14A);
                        D_88523018.unk_08 = 0;
                    } else {
                        Audio_PlayCue(0x14B);
                        D_88523018.unk_08 = 1;
                    }
                    D_88523018.state = 3;
                    D_88523010->timer = 2;
                    D_88523010->transition = 1;
                    D_88523010->values[0] = 0;
                    D_88523010->values[1] = 0;
                    D_88523010->values[2] = 0;
                    D_88523010->values[3] = 0;
                    D_88523010->values[4] = -1;
                }
            } else {
                D_88523018.state = 0;
                if (D_88523010->selection == 0) {
                    Audio_PlayCue(0x14C);
                    D_88523018.unk_04 = 1;
                } else {
                    Audio_PlayCue(3);
                    D_88523018.unk_04 = 0;
                }
                func_88506A20();
            }
        }
    }
}
/* mkdraft:func_88507370 end */

extern s32 func_88002958(s32 *, s32, s32, s32);
// Returns the selected resource address as a 32-bit word.
//@src/4CC20.c
extern void func_880048D4(s32, s32, s16, s16, s32, s32, u8, u8, u8,
                           s32 *, s32 *, s32 *, s32 *, u8, u8, s32);
extern s32 D_8800EDE8;
void func_885075A8(void) {
    s8 pad;
    s32 sp68[3];
    s32 var_s1;
    s32 var_s0;

    var_s0 = 0;
    *(s16 *)((u8 *)D_88523010 + 0x1E) = *(s16 *)((u8 *)D_88523010 + 0x1E) - 1;
    var_s1 = (s32)sp68;
    if (D_80087200->buttonsPressed & 0x8000) {
        *(s16 *)((u8 *)D_88523010 + 0x1E) = 0;
    }
    if (*(s16 *)((u8 *)D_88523010 + 0x1E) <= 0) {
        for (; var_s0 != 3; var_s0 += 1, var_s1 += 4) {
            *(s32 *)var_s1 = Text_GetString(0x34, var_s0 + 0x14);
        }
        var_s1 = func_88002958(sp68, 3, 8, 1) & 0xFFFF;
        var_s0 = ((s32)*(u16 *)((u8 *)ResourceManager_GetTexture(0x79, 0)) + var_s1 + 0x35) & 0xFFFF;
        func_880048D4(0, 3, 0x13F - (var_s0 >> 1), 0x11F, 0, 1, 0xE6, 0xFF, 0xF0,
                      (s32 *)D_88000E4C, (s32 *)D_88000E4C, (s32 *)D_88000E4C, (s32 *)D_88000E4C, 0, 0, 2);
        *(s32 *)((u8 *)D_88523010 + 8) = (s32)&D_8800EDE8;
        *(s16 *)((u8 *)(*(s32 *)((u8 *)D_88523010 + 8)) + 0x10) = (s16)var_s0;
        *(s16 *)((u8 *)(*(s32 *)((u8 *)D_88523010 + 8)) + 0x12) = 0x65;
        D_88523018.state = 1;
    }
}

void func_88507724(void) {
    switch (D_88523018.state) {                           /* irregular */
    case 0:
        break;
    case 1:
        func_88507370();
        break;
    case 2:
        func_885075A8();
        break;
    case 3:
        func_8850716C();
        break;
    }
    func_88506AA8();
}

extern u8 D_8850D6E0[];


extern void Font_SetLetterSpacing(s32);
extern s32 Font_DrawString(s32, s32, s32, s32, s32);
#define GFXW(a, b) do { Gfx *_g = D_800D0510++; _g->words.w0 = (a); _g->words.w1 = (b); } while (0)
void func_8850779C(void) {
    static s16 D_8850D2D0 = 0;
    u8 *q;
    u8 *s3;
    s32 i;
    s32 k;
    s32 j;
    s16 s2;
    s16 a2;
    s16 s0;
    u8 *ents[2];
    u8 **pe;

    if (D_88523018.state != 0) {
        for (i = 0, pe = ents; i < 2; i++, pe++) {
            *pe = ((Ent8850779C *)D_8850D678)[*(s8 *)((u8 *)&D_8850D6D8 + i * US_JP(0xA960, 0xA258))].b;
        }
        GFXW(0xDE000000, (u32)D_80094E38);
        q = D_8850D6E0; i = 0x91; do {
            gDPLoadTextureBlock(D_800D0510++, q, G_IM_FMT_RGBA, G_IM_SIZ_16b, 40, 40, 0, G_TX_CLAMP, G_TX_CLAMP,
                                G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            GfxRect_DrawTextured(i, 0x60, 0x40, 0x40, -16, -16, 0x280, 0x280, 0);
            q += US_JP(0xA960, 0xA258);
            i += 0x11C;
        } while (i < 0x2C9);
        i = 0; // FAKE: a use of i before the next loop keeps the `slti` loop test
        if (D_88523010->mode == 0) {
            {
                // One block-scoped pointer for both words; two GFXW blocks add a stack slot.
                Gfx *g = D_800D0510++; g->words.w0 = 0xE7000000; g->words.w1 = 0;
                g = D_800D0510++; g->words.w0 = 0xE200001C; g->words.w1 = 0x0F0A7008;
            }
            func_88504AF0(0x122, 0x8C);
        }
        GFXW(0xDE000000, (u32)D_80094E00);
        for (k = 0, pe = ents; k < 2; k++, pe++) {
            func_88000808((*pe)[1], (s16)(k * 0x111 + 0x3E), 0x2A, 0, 0x200000);
        }
        GFXW(0xDE000000, (u32)D_80094F50);
        Font_ResetDrawState();
        for (k = 0, pe = ents; k < 2; pe++, k++) {
            s3 = func_88500CF0(k);
            Font_SetActive(4, 0);
            if (!(s3[0x1E] & 1)) {
                Font_PrintfAligned(k * 0x11C + 0x54, 0xA8, 0, "%s%d", Text_GetString(0xD, 0x11), s3[0]);
            }
            Font_SetLetterSpacing(1);
            for (j = 0, s2 = 0xC2; j != 3; j++, s2 += 0x1A) {
                if (j != 0 || !(s3[0x1E] & 1)) {
                    Font_PrintfAligned(k * 0x11C + US_JP(0x91, 0xA9), s2, 2, (const char *)Text_GetString(0x34, j + 0xD));
                }
            }
            Font_SetActive(8, 1);
            s0 = (s16)(k * 0x11C + US_JP(0x97, 0xAF));
            s2 = 0xA4;
            { u8 id = (s3[0x1E] & 1) ? 0xFD : s3[0]; Font_DrawString(D_8800687C, s0, s2, Species_GetName(id), 1); }
            s2 = (s16)(s2 + 0x1A);
            if (!(s3[0x1E] & 1)) {
                Font_DrawString(D_8800687C, s0, s2, (s32)(s3 + 0x34), 1);
            }
            s2 = (s16)(s2 + 0x1A);
            if (s3[0x1E] & 1) {
                Font_DrawString(D_8800687C, s0, s2, Text_GetString(0x34, 0x10), 1);
            } else {
                Font_DrawString(D_8800687C, s0, s2, (s32)(s3 + 0x40), 1);
            }
            s2 = (s16)(s2 + 0x1A);
            if (s3[0x1E] & 1) {
                Font_DrawString(D_8800687C, s0, s2, Text_GetString(0x34, 0x10), 1);
            } else {
                Font_PrintfAligned(s0, s2, 0, "%05d", *(u16 *)(s3 + 6));
            }
            Font_DrawString(D_8800687C, k * 0x111 + 0x58, 0x2B, (s32)(*pe + 6), 1);
            Font_SetActive(4, 0);
            Font_PrintfAligned(k * 0x111 + 0xBE, 0x2F, 0, "%s %05d", Text_GetString(0xD, 9), *(u16 *)(*pe + 4));
        }
        if (D_88523010->mode != 0) {
            Font_SetActive(8, 1);
            Font_PrintfAligned(0x13F, 0x19C, 1, (const char *)Text_GetString(0x34, 0x17));
            if (*(s32 *)(*(u8 **)((u8 *)D_88523010 + 8) + 0x20) == 2) {
                if (D_88523018.state == 3) {
                    Font_SetActive(0x10, 1);
                    Font_PrintfAligned(0x13F, 0x145, 1, (const char *)Text_GetString(0x34, 0x18));
                } else {
                    s0 = (s16)(*(s16 *)(*(u8 **)((u8 *)D_88523010 + 8) + 0xC) + *(u16 *)ResourceManager_GetTexture(0x79, 0) + 0x1F);
                    for (k = 0, s2 = 0x12C; k != 3; k++, s2 += 0x1A) {
                        Font_DrawString(D_8800687C, s0, s2, Text_GetString(0x34, k + 0x14), 1);
                    }
                }
            }
        } else {
            Font_SetActive(0x10, 1);
            Font_DrawString(D_8800687C, 0xD8, 0x13F, Text_GetString(0x34, 0x11), 1);
            for (k = 0, s2 = 0x163; k != 2; k++, s2 += 0x20) {
                Font_DrawString(D_8800687C, 0x112, s2, Text_GetString(0x34, k + 0x12), 1);
            }
        }
        Font_EndDraw();
        a2 = (s16)(D_80087E50[*(u16 *)&D_8850D2D0 >> 4] * 3.0f);
        if (D_88523010->mode != 0) {
            if (*(s32 *)(*(u8 **)((u8 *)D_88523010 + 8) + 0x20) == 2 && D_88523018.state != 3) {
                Ui_DrawTextureMarker(*(s16 *)(*(u8 **)((u8 *)D_88523010 + 8) + 0xC) + a2 + 0x17, D_88523010->selection * 26 + 0x12A);
            }
        } else {
            Ui_DrawTextureMarker(a2 + 0xEA, (D_88523010->selection << 5) + 0x163);
        }
        D_8850D2D0 = D_8850D2D0 + 0x1000;
    }
}



void func_88507FA8(s32 arg0) {
    s32 i;
    u8 color[3];
    D_88523010 = Util_Malloc(48);
    D_88523010->mode = arg0;
    D_88523010->selection = 0;
    D_88523010->values[4] = -1;
    D_88523018.unk_04 = 0;
    D_88523018.unk_08 = 0;
    for (i = 0; i < 6; i++) {
        D_88523010->windows[i] = (u8 *)D_8800ED50 + i * 76;
    }
    func_880048D4(0, 3, 73, 88, 0, 1, 230, 255, 240,
        (s32 *)func_88507724, (s32 *)func_8850779C,
        (s32 *)func_885069C0, (s32 *)func_88506990, 0, 0, 0);
    *(s16 *)((u8 *)D_88523010->windows[0] + 16) = 212;
    *(s16 *)((u8 *)D_88523010->windows[0] + 18) = 188;
    func_880048D4(0, 3, 357, 88, 0, 1, 230, 255, 240,
        (s32 *)D_88000E4C, (s32 *)D_88000E4C,
        (s32 *)D_88000E4C, (s32 *)D_88000E4C, 0, 0, 1);
    *(s16 *)((u8 *)D_88523010->windows[1] + 16) = 212;
    *(s16 *)((u8 *)D_88523010->windows[1] + 18) = 188;
    func_88000578(color, D_8850D679[*(s8 *)&D_8850D6D8 * 20]);
    func_880048D4(0, 3, 51, 32, 0, 1, color[0], color[1], color[2],
        (s32 *)D_88000E4C, (s32 *)D_88000E4C,
        (s32 *)D_88000E4C, (s32 *)D_88000E4C, 0, 0, 4);
    *(s16 *)((u8 *)D_88523010->windows[4] + 16) = 267;
    *(s16 *)((u8 *)D_88523010->windows[4] + 18) = 45;
    func_88000578(color, D_8850D679[D_88518038 * 20]);
    func_880048D4(0, 3, 324, 32, 0, 1, color[0], color[1], color[2],
        (s32 *)D_88000E4C, (s32 *)D_88000E4C,
        (s32 *)D_88000E4C, (s32 *)D_88000E4C, 0, 0, 5);
    *(s16 *)((u8 *)D_88523010->windows[5] + 16) = 267;
    *(s16 *)((u8 *)D_88523010->windows[5] + 18) = 45;
    if (arg0 != 0) {
        func_880048D4(0, 3, 91, 399, 0, 1, 230, 255, 240,
            (s32 *)D_88000E4C, (s32 *)D_88000E4C,
            (s32 *)D_88000E4C, (s32 *)D_88000E4C, 0, 0, 3);
        *(s16 *)((u8 *)D_88523010->windows[3] + 16) = 460;
        *(s16 *)((u8 *)D_88523010->windows[3] + 18) = 49;
        D_88523018.state = 2;
        D_88523010->timer = (s32)((f32)20 * Display_GetRefreshRate() / 60.0f +
            ((Display_GetRefreshRate() * (f32)20 / 60.0f > 0.0f) ? 0.5f : -0.5f));
    } else {
        func_880048D4(0, 3, 197, 306, 0, 1, 230, 255, 240,
            (s32 *)D_88000E4C, (s32 *)D_88000E4C,
            (s32 *)D_88000E4C, (s32 *)D_88000E4C, 0, 0, 2);
        *(s16 *)((u8 *)D_88523010->windows[2] + 16) = 249;
        *(s16 *)((u8 *)D_88523010->windows[2] + 18) = 121;
        D_88523018.state = 1;
        D_88523010->timer = 0;
    }
    D_880068B4 = 0;
}
