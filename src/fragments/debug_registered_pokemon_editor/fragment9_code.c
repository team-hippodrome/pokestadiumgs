#include "global.h"
#include "fragment9.h"
#include "47580.h"
#include "517E0.h"
#include "8470.h"
#include "74020.h"
#include "615D0.h"
#include "4CC20.h"
#include "638E0.h"
#include "4AC10.h"
#include "78D0.h"
#include "3280.h"
#include "C180.h"
#include "4C2E0.h"
#include "7A50.h"
#include "65820.h"
#include "6670.h"
#include "controller.h"


/* fragment9_code .rodata, 0x8FB038D0-0x8FB03B47: read-only tables and the
 * debug-menu strings, laid out in address order ahead of the jump tables. */
const u8 D_8FB038D0[8] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
const u8 D_8FB038D8[272] = { 0xA4, 0xA2, 0xA4, 0xA4, 0xA4, 0xA6, 0xA4, 0xA8, 0xA4, 0xAA, 0xA4, 0xAB, 0xA4, 0xAD, 0xA4, 0xAF, 0xA4, 0xB1, 0xA4, 0xB3, 0xA4, 0xB5, 0xA4, 0xB7, 0xA4, 0xB9, 0xA4, 0xBB, 0xA4, 0xBD, 0xA4, 0xBF, 0xA4, 0xC1, 0xA4, 0xC4, 0xA4, 0xC6, 0xA4, 0xC8, 0xA4, 0xCA, 0xA4, 0xCB, 0xA4, 0xCC, 0xA4, 0xCD, 0xA4, 0xCE, 0xA4, 0xCF, 0xA4, 0xD2, 0xA4, 0xD5, 0xA4, 0xD8, 0xA4, 0xDB, 0xA4, 0xDE, 0xA4, 0xDF, 0xA4, 0xE0, 0xA4, 0xE1, 0xA4, 0xE2, 0xA4, 0xE4, 0xA1, 0xA1, 0xA4, 0xE6, 0xA1, 0xA1, 0xA4, 0xE8, 0xA4, 0xE9, 0xA4, 0xEA, 0xA4, 0xEB, 0xA4, 0xEC, 0xA4, 0xED, 0xA4, 0xEF, 0xA4, 0xF2, 0xA4, 0xF3, 0x21, 0x2B, 0x21, 0x2C, 0xA4, 0xA1, 0xA4, 0xA3, 0xA4, 0xA5, 0xA4, 0xA7, 0xA4, 0xA9, 0xA4, 0xE3, 0xA4, 0xE5, 0xA4, 0xE7, 0xA4, 0xC3, 0xA1, 0xA3, 0xA5, 0xA2, 0xA5, 0xA4, 0xA5, 0xA6, 0xA5, 0xA8, 0xA5, 0xAA, 0xA5, 0xAB, 0xA5, 0xAD, 0xA5, 0xAF, 0xA5, 0xB1, 0xA5, 0xB3, 0xA5, 0xB5, 0xA5, 0xB7, 0xA5, 0xB9, 0xA5, 0xBB, 0xA5, 0xBD, 0xA5, 0xBF, 0xA5, 0xC1, 0xA5, 0xC4, 0xA5, 0xC6, 0xA5, 0xC8, 0xA5, 0xCA, 0xA5, 0xCB, 0xA5, 0xCC, 0xA5, 0xCD, 0xA5, 0xCE, 0xA5, 0xCF, 0xA5, 0xD2, 0xA5, 0xD5, 0xA4, 0xD8, 0xA5, 0xDB, 0xA5, 0xDE, 0xA5, 0xDF, 0xA5, 0xE0, 0xA5, 0xE1, 0xA5, 0xE2, 0xA5, 0xE4, 0xA1, 0xA1, 0xA5, 0xE6, 0xA1, 0xA1, 0xA5, 0xE8, 0xA5, 0xE9, 0xA4, 0xEA, 0xA5, 0xEB, 0xA5, 0xEC, 0xA5, 0xED, 0xA5, 0xEF, 0xA5, 0xF2, 0xA5, 0xF3, 0x00, 0x24, 0x00, 0x40, 0xA5, 0xA1, 0xA5, 0xA3, 0xA5, 0xA5, 0xA5, 0xA7, 0xA5, 0xA9, 0xA5, 0xE3, 0xA5, 0xE5, 0xA5, 0xE7, 0xA5, 0xC3, 0xA1, 0xBC, 0xA3, 0xB1, 0xA3, 0xB2, 0xA3, 0xB3, 0xA3, 0xB4, 0xA3, 0xB5, 0xA3, 0xB6, 0xA3, 0xB7, 0xA3, 0xB8, 0xA3, 0xB9, 0xA3, 0xB0, 0xA1, 0xA9, 0xA1, 0xAA, 0xA1, 0xDF, 0xA1, 0xA5, 0x00, 0x5E, 0x00, 0x00 };
const u8 D_8FB039E8[80] = { 0xA4, 0xAB, 0xA4, 0xAD, 0xA4, 0xAF, 0xA4, 0xB1, 0xA4, 0xB3, 0xA4, 0xB5, 0xA4, 0xB7, 0xA4, 0xB9, 0xA4, 0xBB, 0xA4, 0xBD, 0xA4, 0xBF, 0xA4, 0xC1, 0xA4, 0xC4, 0xA4, 0xC6, 0xA4, 0xC8, 0xA4, 0xCF, 0xA4, 0xD2, 0xA4, 0xD5, 0xA4, 0xD8, 0xA4, 0xDB, 0xA5, 0xAB, 0xA5, 0xAD, 0xA5, 0xAF, 0xA5, 0xB1, 0xA5, 0xB3, 0xA5, 0xB5, 0xA5, 0xB7, 0xA5, 0xB9, 0xA5, 0xBB, 0xA5, 0xBD, 0xA5, 0xBF, 0xA5, 0xC1, 0xA5, 0xC4, 0xA5, 0xC6, 0xA5, 0xC8, 0xA5, 0xCF, 0xA5, 0xD2, 0xA5, 0xD5, 0xA5, 0xD8, 0xA5, 0xDB };
const u8 D_8FB03A38[4] = { 0xA4, 0xCF, 0xA4, 0xD2 };
const u8 D_8FB03A3C[16] = { 0xA4, 0xD5, 0xA4, 0xD8, 0xA4, 0xDB, 0xA5, 0xCF, 0xA5, 0xD2, 0xA5, 0xD5, 0xA5, 0xD8, 0xA5, 0xDB };
const char D_8FB03A4C[8] = "None";
const char D_8FB03A54[8] = "%3d:";
const char D_8FB03A5C[8] = "%3d:";
const char D_8FB03A64[8] = "%3d:";
const u8 D_8FB03A6C[4] = { 0x00, 0x00, 0x00, 0x00 };
const char D_8FB03A70[4] = "%s:";
const char D_8FB03A74[8] = "%s%s";
const char D_8FB03A7C[4] = "*";
const char D_8FB03A80[4] = "+";
const u8 D_8FB03A84[4] = { 0x00, 0x00, 0x00, 0x00 };
const char D_8FB03A88[4] = "%s:";
const char D_8FB03A8C[4] = "%s:";
const char D_8FB03A90[4] = "%s:";
const char D_8FB03A94[8] = "%05d";
const char D_8FB03A9C[4] = "%s:";
const char D_8FB03AA0[8] = "%05d";
const char D_8FB03AA8[4] = "%s:";
const char D_8FB03AAC[4] = "%2d";
const char D_8FB03AB0[4] = "%s:";
const char D_8FB03AB4[8] = "%05d";
const char D_8FB03ABC[4] = "%s:";
const char D_8FB03AC0[4] = "%d";
const char D_8FB03AC4[4] = "%s:";
const char D_8FB03AC8[4] = "%5d";
const char D_8FB03ACC[4] = "%s:";
const char D_8FB03AD0[8] = "%04X";
const char D_8FB03AD8[4] = "%s:";
const char D_8FB03ADC[8] = "%d(%d)";
const char D_8FB03AE4[4] = "%s:";
const char D_8FB03AE8[4] = "%d";
const char D_8FB03AEC[4] = "%s:";
const char D_8FB03AF0[8] = "%03d";
const char D_8FB03AF8[4] = "%s:";
const char D_8FB03AFC[8] = "%03d";
const char D_8FB03B04[4] = "%s:";
const char D_8FB03B08[8] = "%03d";
const char D_8FB03B10[4] = "%s:";
const char D_8FB03B14[4] = "%s";
const char D_8FB03B18[4] = "%s:";
const char D_8FB03B1C[8] = "%d:%s";
const char D_8FB03B24[4] = "%s:";
const char D_8FB03B28[4] = "%s";
const char D_8FB03B2C[28] = "Registered PokeMon Editor";

void func_8FB00020(s32 arg0, s32 arg1, s32 arg2) {
    gSPDisplayList(D_800D0510++, D_80094DE0);
    gDPPipeSync(D_800D0510++);
    gDPSetFillColor(D_800D0510++, 0xFFC7FFC1);
    gDPFillRectangle(D_800D0510++, arg0, arg1, arg0 + arg2, arg1 + 2);
}


// The state func_8FB02560 passes as unk_D_8FB03DF8 (index at 0x34); this view
// adds the ten 0x220-byte rows that follow it at 0x4C.

extern void _bcopy(const void *, void *, s32);
s32 func_8FB000D0(u8 *destination, u8 *context) {
    switch (*(u16 *)*(void **)(context + 68)) {
        case 34:
            _bcopy(*(u8 **)(context + 72) + 52, destination + 14, 12);
            *(s16 *)(destination + 12) = 0;
            return 1;
        case 6:
            _bcopy(((unk_func_8FB02108 *)context)->rows[*(s32 *)(context + 56)].info, destination + 14, 12);
            *(s16 *)(destination + 12) = 0;
            return 1;
    }
    return 0;
}

s32 func_8FB00170(void* arg0, void* arg1) {
    *(u16*)((u8*)arg0 + 0) = 230;
    *(u16*)((u8*)arg0 + 2) = 150;
    *(u16*)((u8*)arg0 + 4) = 300;
    *(u16*)((u8*)arg0 + 6) = 210;
    *(u16*)((u8*)arg0 + 32) = *(u16*)((u8*)*(void**)((u8*)arg1 + 68) + 12);
    *(s16*)((u8*)arg0 + 8) = 0;
    *(s16*)((u8*)arg0 + 10) = 0;
    return func_8FB000D0(arg0, arg1);
}

extern s32 Pokemon_GetSpeciesName(u8);
s32 func_8FB001C0(u8 *arg0, u8 *arg1) {
    switch (*(u16 *)*(void **)(arg1 + 68)) {
        case 34:
            if (*(s8 *)(arg0 + 14) != 0) {
                _bcopy(arg0 + 14, *(u8 **)(arg1 + 72) + 52, 12);
            } else {
                HAL_Strcpy((s8 *)*(u8 **)(arg1 + 72) + 52,
                           (s8 *)Pokemon_GetSpeciesName(**(u8 **)(arg1 + 72)));
            }
            return 1;
        case 6:
            if (*(s8 *)(arg0 + 14) != 0) {
                _bcopy(arg0 + 14,
                       ((unk_func_8FB02108 *)arg1)->rows[*(s32 *)(arg1 + 56)].info, 12);
            } else {
                HAL_Strcpy((s8 *)*(u8 **)(arg1 + 72) + 52,
                           Text_GetString(42, 86));
            }
            return 1;
    }
    return 0;
}

/* Same layout as NameEditTextView below, with the cursor at byte 12 named. */
void func_8FB002BC(NameEditBuffer *arg0, u16 arg1) {
    u16 prev;
    s32 i;
    s32 k;
    s32 lim;
    s32 j;

    prev = (*(u8 *)&arg0->text[arg0->pos - 2] << 8) | (u8)arg0->text[arg0->pos - 1];
    switch (arg1) {
    case 0x212B:
        if (arg0->pos > 0) {
            for (i = 0; i < 40; i++) {
                if (prev == ((u16 *)D_8FB039E8)[i]) {
                    arg0->text[arg0->pos - 1] += 1;
                }
            }
        }
        return;
    case 0x212C:
        if (arg0->pos > 0) {
            for (i = 0; i < 10; i++) {
                if (prev == ((u16 *)D_8FB03A38)[i]) {
                    arg0->text[arg0->pos - 1] += 2;
                }
            }
        }
        return;
    default:
        if (arg1 >= 0x100) {
            if (arg0->pos < arg0->cap - 1) {
                for (k = arg0->cap - 4; k >= arg0->pos; k--) {
                    arg0->text[k + 2] = arg0->text[k];
                }
                arg0->text[arg0->pos] = (arg1 >> 8) & 0xFF;
                arg0->pos++;
                arg0->text[arg0->pos] = arg1 & 0xFF;
                arg0->pos++;
            }
        } else {
            if (arg0->pos < arg0->cap) {
                for (k = arg0->cap - 3; k >= arg0->pos; k--) {
                    arg0->text[k + 1] = arg0->text[k];
                }
                arg0->text[arg0->pos] = arg1;
                arg0->pos++;
            }
        }
        break;
    }
    lim = arg0->cap;
    lim--;
    k = 0;
    j = 0;
    if (lim > 0) {
        if (arg0->text[0] != 0) {
            do {
                k += 2;
                if (arg0->text[j] & 0x80) {
                    j += 2;
                } else {
                    j += 1;
                }
            } while (k < lim && arg0->text[j] != 0);
        }
    }
    arg0->text[j] = 0;
    if (j < arg0->pos) {
        arg0->pos = j;
    }
}


extern const u8 D_8FB038D8[];
extern void Audio_PlayCue();
// Text starts at byte 14; the capacity halfword follows it at byte 32.
// func_8FB000D0 loads a name here and func_8FB001C0 copies it back.

// Move over the 15-by-9 key grid and edit one- or two-byte text characters.
s32 func_8FB005E4(u8 *arg0) {
    s32 result;
    s16 repeat;
    u16 character;

    result = 0;
    repeat = *(u16 *)((u8 *)D_80087200 + 12);
    if (repeat != 0) {
        Audio_PlayCue(1);
        switch (repeat) {
            case 0x200:
                (*(s16 *)(arg0 + 8))--;
                if (*(s16 *)(arg0 + 8) < 0) {
                    *(s16 *)(arg0 + 8) = 14;
                }
                break;
            case 0x100:
                (*(s16 *)(arg0 + 8))++;
                if (*(s16 *)(arg0 + 8) >= 15) {
                    *(s16 *)(arg0 + 8) = 0;
                }
                break;
            case 0x800:
                (*(s16 *)(arg0 + 10))--;
                if (*(s16 *)(arg0 + 10) < 0) {
                    *(s16 *)(arg0 + 10) = 8;
                }
                break;
            case 0x400:
                (*(s16 *)(arg0 + 10))++;
                if (*(s16 *)(arg0 + 10) >= 9) {
                    *(s16 *)(arg0 + 10) = 0;
                }
                break;
        }
    }
    if (*(u16 *)((u8 *)D_80087200 + 12) & 0x8000) {
        character = ((u16 (*)[15])D_8FB038D8)[*(s16 *)(arg0 + 10)][*(s16 *)(arg0 + 8)];
        Audio_PlayCue(2);
        if (*(u16 *)((u8 *)D_80087200 + 6) & 0x20) {
            if (((character >= 42155) && (character < 42185)) ||
                ((character >= 42191) && (character < 42204)) ||
                ((character >= 42411) && (character < 42441)) ||
                ((character >= 42447) && (character < 42460))) {
                // FAKE: unsigned promotion retains the retail source register before u16 narrowing.
                character += 1U;
            }
        } else if (*(u16 *)((u8 *)D_80087200 + 6) & 0x10) {
            if (((character >= 42191) && (character < 42204)) ||
                ((character >= 42447) && (character < 42460))) {
                character += 2;
            }
        }
        if (character != 94) {
            func_8FB002BC((void *)arg0, character);
        } else {
            result = 1;
        }
    } else if (*(u16 *)((u8 *)D_80087200 + 12) & 0x4000) {
        result = 2;
    } else if (*(u16 *)((u8 *)D_80087200 + 12) & 0x1000) {
        // FAKE: one source line preserves as1 scheduling of these independent stores.
        *(s16 *)(arg0 + 10) = 8; *(s16 *)(arg0 + 8) = 14;
    } else if (*(u16 *)((u8 *)D_80087200 + 12) & 8) {
        arg0[14] = 0;
        *(s16 *)(arg0 + 12) = 0;
    } else if (*(u16 *)((u8 *)D_80087200 + 12) & 4) {
        if (*(s16 *)(arg0 + 12) > 0) {
            if (((NameEditTextView *)arg0)->text[*(s16 *)(arg0 + 12) - 1] & 0x80) {
                *(s16 *)(arg0 + 12) -= 2;
            } else {
                (*(s16 *)(arg0 + 12))--;
            }
            if (*(s16 *)(arg0 + 12) < 0) {
                *(s16 *)(arg0 + 12) = 0;
            }
        }
    } else if (*(u16 *)((u8 *)D_80087200 + 12) & 2) {
        if (*(s16 *)(arg0 + 12) > 0) {
            s32 previous;
            s32 i;

            if (((NameEditTextView *)arg0)->text[*(s16 *)(arg0 + 12) - 1] & 0x80) {
                previous = *(s16 *)(arg0 + 12) - 2;
            } else {
                previous = *(s16 *)(arg0 + 12) - 1;
            }
            if (previous < 0) {
                previous = 0;
            }
            for (i = 0; i < *(u16 *)(arg0 + 32) - *(s16 *)(arg0 + 12); i++) {
                *(s8 *)(arg0 + previous + i + 14) = ((NameEditTextView *)arg0)->text[*(s16 *)(arg0 + 12) + i];
            }
            *(s16 *)(arg0 + 12) = previous;
        }
    } else if (*(u16 *)((u8 *)D_80087200 + 12) & 1) {
        if (((NameEditTextView *)arg0)->text[*(s16 *)(arg0 + 12)] & 0x80) {
            *(s16 *)(arg0 + 12) += 2;
        } else if (((NameEditTextView *)arg0)->text[*(s16 *)(arg0 + 12)] != 0) {
            (*(s16 *)(arg0 + 12))++;
        }
    }
    return result;
}

/* mkdraft:func_8FB009C0 begin */
extern const u8 D_8FB038D8[];
extern void Font_DrawString(s32, s32, s32, u8 *, s32);
extern void func_8FB00020(s32, s32, s32);


void func_8FB009C0(void *arg0) {
    struct {
        u16 x;
        u16 y;
        u16 w;
        u16 h;
        s16 unk_8;
        s16 unk_A;
        s16 text_size;
    } *state = arg0;
    u16 *row;
    u16 *last;
    u8 *p;
    u8 *end;
    s32 i;
    s32 n;
    s32 y;

    Ui_DrawGradientPanel(state->x - 70, state->y - 10, state->w + 30, state->h + 20,
                         (s32)&D_8FB03490, (s32)&D_8FB03494);
    Font_ResetDrawState();
    Font_SetActive(8, 0);
    Font_DrawString(D_8FB03DF0, state->x, state->y, (u8 *)arg0 + 14, 1);
    // FAKE: the do/while(0) block changes IDO's saved-register allocation.
    // Removing the block compiles the same statements to 150 instructions with
    // state in s4 and the row step in s5; that variant scores 170 in the differ.
    do {
        Font_SetActive(4, 0);
        row = (u16 *)D_8FB038D8; last = (u16 *)(D_8FB038D8 + 0x10E);
        y = 0;
        do {
            for (i = 0; i != 15; i++) {
                Font_DrawChar(state->x + i * 20 + i / 5 * 5 - 60,
                              state->y + y * 20 + 30, row[i]);
            }
            row += 15;
            y += 1;
        } while (row < last);
        Font_EndDraw();
        n = 0;
    } while (0);
    p = (u8 *)arg0;
    if (state->text_size != 0) {
        end = state->text_size + (u8 *)arg0;
        do {
            if (*(s8 *)(p + 14) & 0x80) {
                p += 2;
            } else {
                p += 1;
            }
            n += 1;
        } while (p != end);
    }
    func_8FB00020(state->x + n * 18, state->y + 20, 20);
    func_8FB00020(state->x + state->unk_8 * 20 + state->unk_8 / 5 * 5 - 60,
                  state->y + state->unk_A * 20 + 46, 16);
}
/* mkdraft:func_8FB009C0 end */

// The leading bytes of the edited Pokemon record: species, held item, then the four moves.

s32 func_8FB00C1C(arg0, arg1) u8 *arg0; u8 *arg1; {
    switch (**(u16 **)(arg1 + 0x44)) {
    case 4:
        *(u16 *)(arg0 + 0xC) = 6;
        *(u16 *)(arg0 + 0xE) = 5;
        *(s16 *)(arg0 + 8) = 0;
        *(s16 *)(arg0 + 0xA) = 0;
        return 1;
    case 1:
        *(u16 *)(arg0 + 0xC) = 6;
        *(u16 *)(arg0 + 0xE) = 5;
        *(s16 *)(arg0 + 8) = 0;
        *(s16 *)(arg0 + 0xA) = 0;
        return 1;
    case 7:
        *(u16 *)(arg0 + 0xC) = 10;
        *(u16 *)(arg0 + 0xE) = 0xFD;
        *(s16 *)(arg0 + 8) = Species_GetNameRank(**(u8 **)(arg1 + 0x48));
        *(s16 *)(arg0 + 0xA) = *(s16 *)(arg0 + 8) - *(u16 *)(arg0 + 0xC) / 2;
        if (*(s16 *)(arg0 + 0xA) < 0) {
            *(s16 *)(arg0 + 0xA) = 0;
        }
        if (*(s16 *)(arg0 + 0xA) > *(u16 *)(arg0 + 0xE) - *(u16 *)(arg0 + 0xC) + 1) {
            *(s16 *)(arg0 + 0xA) = *(u16 *)(arg0 + 0xE) - *(u16 *)(arg0 + 0xC) + 1;
        }
        return 1;
    case 8:
        *(u16 *)(arg0 + 0xC) = 10;
        *(u16 *)(arg0 + 0xE) = 0xFF;
        *(s16 *)(arg0 + 8) = Item_GetNameRank((*(u8 **)(arg1 + 0x48))[1]);
        *(s16 *)(arg0 + 0xA) = *(s16 *)(arg0 + 8) - *(u16 *)(arg0 + 0xC) / 2;
        if (*(s16 *)(arg0 + 0xA) < 0) {
            *(s16 *)(arg0 + 0xA) = 0;
        }
        if (*(s16 *)(arg0 + 0xA) > *(u16 *)(arg0 + 0xE) - *(u16 *)(arg0 + 0xC) + 1) {
            *(s16 *)(arg0 + 0xA) = *(u16 *)(arg0 + 0xE) - *(u16 *)(arg0 + 0xC) + 1;
        }
        return 1;
    case 9: case 10: case 11: case 12:
        *(u16 *)(arg0 + 0xC) = 10;
        *(u16 *)(arg0 + 0xE) = 0xFB;
        *(s16 *)(arg0 + 8) = Move_GetNameRank((*(EditMon8FB **)(arg1 + 0x48))->moves[**(u16 **)(arg1 + 0x44) - 9]);
        *(s16 *)(arg0 + 0xA) = *(s16 *)(arg0 + 8) - *(u16 *)(arg0 + 0xC) / 2;
        if (*(s16 *)(arg0 + 0xA) < 0) {
            *(s16 *)(arg0 + 0xA) = 0;
        }
        if (*(s16 *)(arg0 + 0xA) > *(u16 *)(arg0 + 0xE) - *(u16 *)(arg0 + 0xC) + 1) {
            *(s16 *)(arg0 + 0xA) = *(u16 *)(arg0 + 0xE) - *(u16 *)(arg0 + 0xC) + 1;
        }
        return 1;
    default:
        return 0;
    }
}

s32 func_8FB00E40(u8* arg0, u8* arg1) {
    switch (**(u16**)(arg1 + 68)) {
    case 4:
        *(s32*)(arg1 + 60) = *(s16*)(arg0 + 8);
        break;
    case 1:
        *(s32*)(arg1 + 52) = *(s16*)(arg0 + 8);
        break;
    case 7:
        **(u8**)(arg1 + 72) = Species_GetByNameRank(arg0[9]);
        *(s32*)(*(u8**)(arg1 + 72) + 8) = Pokemon_ExpForLevel(**(u8**)(arg1 + 72), (*(u8**)(arg1 + 72))[29]);
        Pokemon_RecalcStats(*(u8**)(arg1 + 72));
        *(u16*)(*(u8**)(arg1 + 72) + 38) = *(u16*)(*(u8**)(arg1 + 72) + 40);
        HAL_Strcpy((s8*)*(u8**)(arg1 + 72) + 52, (s8*)Pokemon_GetSpeciesName(**(u8**)(arg1 + 72)));
        break;
    case 8:
        (*(u8**)(arg1 + 72))[1] = Item_GetByNameRank(arg0[9]);
        break;
    case 9: case 10: case 11: case 12:
        (*(u8**)(arg1 + 72))[**(u16**)(arg1 + 68) - 7] = Move_GetByNameRank(arg0[9]);
        (*(u8**)(arg1 + 72))[**(u16**)(arg1 + 68) + 15] = Move_GetBasePp(Move_GetByNameRank(arg0[9]));
        break;
    default:
        return 0;
    }
    return 1;
}
s32 func_8FB00C1C();
s32 func_8FB00F78(void *arg0, void *arg1) {
    void *temp_v0;

    temp_v0 = (*(void **)((u8 *)(arg1) + (0x44)));
    (*(u16 *)((u8 *)(arg0) + (0))) = (u16) (*(u16 *)((u8 *)(temp_v0) + (4)));
    (*(u16 *)((u8 *)(arg0) + (2))) = (u16) (*(u16 *)((u8 *)(temp_v0) + (6)));
    (*(s16 *)((u8 *)(arg0) + (4))) = (s16) ((*(u16 *)((u8 *)(temp_v0) + (0xC))) * 0x14);
    if (func_8FB00C1C() != 0) {
        (*(s16 *)((u8 *)(arg0) + (6))) = (s16) ((*(u16 *)((u8 *)(arg0) + (0xC))) * 0x14);
        return 1;
    }
    return 0;
}

/* mkdraft:func_8FB00FE8 begin */



s32 func_8FB00FE8(void *arg0)
{
  s32 result;
  s16 mode;
  mode = *((u16 *) (((u8 *) D_80087200) + 0xC));
  result = 0;
  if (mode != 0)
  {
    Audio_PlayCue(1, arg0);
    switch (mode)
    {
      case 512:
        ((s16 *) arg0)[4] -= *((u16 *) (((u8 *) arg0) + 12));
        if (((s16 *) arg0)[4] < 0)
      {
        ((s16 *) arg0)[4] = 0;
      }
        ((s16 *) arg0)[5] -= *((u16 *) (((u8 *) arg0) + 12));
        if (((s16 *) arg0)[5] < 0)
      {
        ((s16 *) arg0)[5] = 0;
      }
        break;

      case 256:
        ((s16 *) arg0)[4] += *((u16 *) (((u8 *) arg0) + 12));
        if ((*((u16 *) (((u8 *) arg0) + 14))) < ((s16 *) arg0)[4])
      {
        ((s16 *) arg0)[4] = *((u16 *) (((u8 *) arg0) + 14));
      }
        ((s16 *) arg0)[5] += *((u16 *) (((u8 *) arg0) + 12));
        if ((((*((u16 *) (((u8 *) arg0) + 14))) - (*((u16 *) (((u8 *) arg0) + 12)))) + 1) < ((s16 *) arg0)[5])
      {
        ((s16 *) arg0)[5] = ((*((u16 *) (((u8 *) arg0) + 14))) - (*((u16 *) (((u8 *) arg0) + 12)))) + 1;
      }
        break;

      case 2048:
        ((s16 *) arg0)[4]--;
        if (((s16 *) arg0)[4] < 0)
      {
        ((s16 *) arg0)[4] = 0;
      }
        if (((s16 *) arg0)[4] < ((s16 *) arg0)[5])
      {
        ((s16 *) arg0)[5] = ((s16 *) arg0)[4];
      }
        break;

      case 1024:
        ((s16 *) arg0)[4]++;
        if ((*((u16 *) (((u8 *) arg0) + 14))) < ((s16 *) arg0)[4])
      {
        ((s16 *) arg0)[4] = *((u16 *) (((u8 *) arg0) + 14));
      }
        if ((((s16 *) arg0)[5] + (*((u16 *) (((u8 *) arg0) + 12)))) <= ((s16 *) arg0)[4])
      {
        ((s16 *) arg0)[5] = (((s16 *) arg0)[4] - (*((u16 *) (((u8 *) arg0) + 12)))) + 1;
      }
        break;

    }

  }
  if ((*((u16 *) (((u8 *) D_80087200) + 0xC))) & 0x8000)
  {
    result = 1;
  }
  else
    if ((*((u16 *) (((u8 *) D_80087200) + 0xC))) & 0x4000)
  {
    result = 2;
  }
  return result;
}
/* mkdraft:func_8FB00FE8 end */




extern u8 *Item_GetName(u8);

extern s32 Pokemon_IsMoveLegal(s32,u8,s32);



void func_8FB011DC(void *arg0, void *arg1) {
    s32 i;
    s32 value;
    u8 key;
    u8 *mon = *(u8 **)((u8 *)arg1 + 72);
    s32 y;
    s32 pick;
    Ui_DrawGradientPanel(*(u16 *)((u8 *)arg0 + 0) - 10,*(u16 *)((u8 *)arg0 + 2) - 10,*(u16 *)((u8 *)arg0 + 4) + 20,*(u16 *)((u8 *)arg0 + 6) + 20,(s32)D_8FB03490,(s32)D_8FB03494);
    Font_ResetDrawState();
    Font_SetActive(4,0);
    for (i = 0; i < *(u16 *)((u8 *)arg0 + 12); i++) {
        Font_SetEnvColor(255,255,255,255);
        if (**(u16 **)((u8 *)arg1 + 68) != 1 && **(u16 **)((u8 *)arg1 + 68) != 4 && *(s16 *)((u8 *)arg0 + 10) + i == 0) {
            Font_DrawString(D_8FB03DF0,*(u16 *)((u8 *)arg0 + 0) + 80,*(u16 *)((u8 *)arg0 + 2),D_8FB03A4C,1);
        } else {
            switch (**(u16 **)((u8 *)arg1 + 68)) {
            case 4:
                Font_DrawString(D_8FB03DF0,*(u16 *)((u8 *)arg0 + 0),*(u16 *)((u8 *)arg0 + 2) + i * 20,((unk_func_8FB02108 *)arg1)->rows[*(s32 *)((u8 *)arg1 + 56)].entries[(u32)*(s16 *)((u8 *)arg0 + 10)] + i * US_JP(88U, 84U) + 52,1);
                break;
            case 1:
                Font_DrawString(D_8FB03DF0,*(u16 *)((u8 *)arg0 + 0),*(u16 *)((u8 *)arg0 + 2) + i * 20,((u8 **)arg1 + *(s16 *)((u8 *)arg0 + 10))[i],1);
                break;
            case 7:
                value = Species_GetByNameRank(*(s16 *)((u8 *)arg0 + 10) + i);
                Font_SetEnvColor(255,255,255,255);
                y = i * 20;
                Font_PrintfAligned(*(u16 *)((u8 *)arg0 + 0) + 80,*(u16 *)((u8 *)arg0 + 2) + y,2,D_8FB03A54,value);
                Font_DrawString(D_8FB03DF0,*(u16 *)((u8 *)arg0 + 0) + 80,*(u16 *)((u8 *)arg0 + 2) + y,Species_GetName(value),1);
                break;
            case 9:
            case 10:
            case 11:
            case 12:
                pick = Move_GetByNameRank(*(s16 *)((u8 *)arg0 + 10) + i);
                if (Pokemon_IsMoveLegal(mon[0],pick,mon[29])) {
                    Font_SetEnvColor(255,255,255,255);
                    key = pick;
                } else {
                    key = pick;
                    if (Pokemon_IsMoveLegal(mon[0],key,100)) Font_SetEnvColor(255,255,100,255);
                    else Font_SetEnvColor(255,100,100,255);
                }
                y = i * 20;
                Font_PrintfAligned(*(u16 *)((u8 *)arg0 + 0) + 80,*(u16 *)((u8 *)arg0 + 2) + y,2,D_8FB03A5C,pick);
                Font_DrawString(D_8FB03DF0,*(u16 *)((u8 *)arg0 + 0) + 80,*(u16 *)((u8 *)arg0 + 2) + y,Move_GetName(key),1);
                break;
            case 8:
                y = i * 20;
                Font_PrintfAligned(*(u16 *)((u8 *)arg0 + 0) + 80,*(u16 *)((u8 *)arg0 + 2) + y,2,D_8FB03A64,Item_GetByNameRank(*(s16 *)((u8 *)arg0 + 10) + i));
                value = Item_GetByNameRank(*(s16 *)((u8 *)arg0 + 10) + i);
                Font_DrawString(D_8FB03DF0,*(u16 *)((u8 *)arg0 + 0) + 80,*(u16 *)((u8 *)arg0 + 2) + y,Item_GetName(value),1);
                break;
            }
        }
    }
    Font_EndDraw();
    func_8FB00020(*(u16 *)((u8 *)arg0 + 0),(*(s16 *)((u8 *)arg0 + 8) - *(s16 *)((u8 *)arg0 + 10)) * 20 + *(u16 *)((u8 *)arg0 + 2) + 16,*(u16 *)((u8 *)arg0 + 4));
}
s32 func_8FB01634(void *arg0_, void *arg1_) {
    u8 *arg0 = arg0_;
    u8 *arg1 = arg1_;
    u8 *rec;
    switch (**(u16 **)(arg1 + 0x44)) {
    case 5:
        *(u16 *)(arg1 + *(s32 *)(arg1 + 0x38) * US_JP(0x220, 0x208) + 0x58) = *(s32 *)(arg0 + 0x14);
        break;
    case 3:
        *(s32 *)(arg1 + 0x38) = *(s32 *)(arg0 + 0x14) - 1;
        break;
    case 13:
        *(u16 *)(*(u8 **)(arg1 + 0x48) + 6) = *(s32 *)(arg0 + 0x14);
        break;
    case 25:
        *(u8 *)(*(u8 **)(arg1 + 0x48) + 0x1D) = *(s32 *)(arg0 + 0x14);
        *(s32 *)(*(u8 **)(arg1 + 0x48) + 8) = Pokemon_ExpForLevel(**(u8 **)(arg1 + 0x48), *(u16 *)(arg0 + 0x16));
        Pokemon_RecalcStats(*(u8 **)(arg1 + 0x48));
        rec = *(u8 **)(arg1 + 0x48);
        *(u16 *)(rec + 0x26) = *(u16 *)(rec + 0x28);
        break;
    case 26:
        *(u8 *)(*(u8 **)(arg1 + 0x48) + 0x20) = *(s32 *)(arg0 + 0x14);
        break;
    case 20:
        *(u16 *)(*(u8 **)(arg1 + 0x48) + 0x16) = *(s32 *)(arg0 + 0x14);
        Pokemon_RecalcStats(*(u8 **)(arg1 + 0x48));
        rec = *(u8 **)(arg1 + 0x48);
        *(u16 *)(rec + 0x26) = *(u16 *)(rec + 0x28);
        break;
    case 27:
        rec = *(u8 **)(arg1 + 0x48);
        {
            s32 v = *(s32 *)(arg0 + 0x14);
            u16 lim = *(u16 *)(rec + 0x28);
            if (v < lim) {
                *(u16 *)(rec + 0x26) = v;
            } else {
                *(u16 *)(rec + 0x26) = lim;
            }
        }
        break;
    case 28:
        rec = *(u8 **)(arg1 + 0x48);
        *(u16 *)(*(u8 **)(arg1 + 0x48) + 0xc) = Pokemon_StatExpForTarget(0, rec[0], *(u16 *)(arg0 + 0x16), rec[0x1D], *(u16 *)(rec + 0x16));
        rec = *(u8 **)(arg1 + 0x48);
        *(u16 *)(*(u8 **)(arg1 + 0x48) + 0x28) = Pokemon_CalculateStat(0, rec[0], *(u16 *)(rec + 0xc), rec[0x1D], *(u16 *)(rec + 0x16));
        break;
    case 29:
        rec = *(u8 **)(arg1 + 0x48);
        *(u16 *)(*(u8 **)(arg1 + 0x48) + 0xe) = Pokemon_StatExpForTarget(1, rec[0], *(u16 *)(arg0 + 0x16), rec[0x1D], *(u16 *)(rec + 0x16));
        rec = *(u8 **)(arg1 + 0x48);
        *(u16 *)(*(u8 **)(arg1 + 0x48) + 0x2a) = Pokemon_CalculateStat(1, rec[0], *(u16 *)(rec + 0xe), rec[0x1D], *(u16 *)(rec + 0x16));
        break;
    case 30:
        rec = *(u8 **)(arg1 + 0x48);
        *(u16 *)(*(u8 **)(arg1 + 0x48) + 0x10) = Pokemon_StatExpForTarget(2, rec[0], *(u16 *)(arg0 + 0x16), rec[0x1D], *(u16 *)(rec + 0x16));
        rec = *(u8 **)(arg1 + 0x48);
        *(u16 *)(*(u8 **)(arg1 + 0x48) + 0x2c) = Pokemon_CalculateStat(2, rec[0], *(u16 *)(rec + 0x10), rec[0x1D], *(u16 *)(rec + 0x16));
        break;
    case 31:
        rec = *(u8 **)(arg1 + 0x48);
        *(u16 *)(*(u8 **)(arg1 + 0x48) + 0x12) = Pokemon_StatExpForTarget(3, rec[0], *(u16 *)(arg0 + 0x16), rec[0x1D], *(u16 *)(rec + 0x16));
        rec = *(u8 **)(arg1 + 0x48);
        *(u16 *)(*(u8 **)(arg1 + 0x48) + 0x2e) = Pokemon_CalculateStat(3, rec[0], *(u16 *)(rec + 0x12), rec[0x1D], *(u16 *)(rec + 0x16));
        break;
    case 32:
        rec = *(u8 **)(arg1 + 0x48);
        *(u16 *)(*(u8 **)(arg1 + 0x48) + 0x14) = Pokemon_StatExpForTarget(4, rec[0], *(u16 *)(arg0 + 0x16), rec[0x1D], *(u16 *)(rec + 0x16));
        rec = *(u8 **)(arg1 + 0x48);
        *(u16 *)(*(u8 **)(arg1 + 0x48) + 0x30) = Pokemon_CalculateStat(4, rec[0], *(u16 *)(rec + 0x14), rec[0x1D], *(u16 *)(rec + 0x16));
        break;
    case 33:
        rec = *(u8 **)(arg1 + 0x48);
        *(u16 *)(*(u8 **)(arg1 + 0x48) + 0x14) = Pokemon_StatExpForTarget(5, rec[0], *(u16 *)(arg0 + 0x16), rec[0x1D], *(u16 *)(rec + 0x16));
        rec = *(u8 **)(arg1 + 0x48);
        *(u16 *)(*(u8 **)(arg1 + 0x48) + 0x32) = Pokemon_CalculateStat(5, rec[0], *(u16 *)(rec + 0x14), rec[0x1D], *(u16 *)(rec + 0x16));
        break;
    case 35:
        *(u8 *)(*(u8 **)(arg1 + 0x48) + 0x1C) = *(s32 *)(arg0 + 0x14);
        break;
    case 21:
        *(u8 *)(*(u8 **)(arg1 + 0x48) + 0x18) = (*(s32 *)(arg0 + 0x14) << 6) | Move_GetMaxPp((*(u8 **)(arg1 + 0x48))[2], (*(s32 *)(arg0 + 0x14) << 6) & 0xFF);
        break;
    case 22:
        *(u8 *)(*(u8 **)(arg1 + 0x48) + 0x19) = (*(s32 *)(arg0 + 0x14) << 6) | Move_GetMaxPp((*(u8 **)(arg1 + 0x48))[3], (*(s32 *)(arg0 + 0x14) << 6) & 0xFF);
        break;
    case 23:
        *(u8 *)(*(u8 **)(arg1 + 0x48) + 0x1a) = (*(s32 *)(arg0 + 0x14) << 6) | Move_GetMaxPp((*(u8 **)(arg1 + 0x48))[4], (*(s32 *)(arg0 + 0x14) << 6) & 0xFF);
        break;
    case 24:
        *(u8 *)(*(u8 **)(arg1 + 0x48) + 0x1b) = (*(s32 *)(arg0 + 0x14) << 6) | Move_GetMaxPp((*(u8 **)(arg1 + 0x48))[5], (*(s32 *)(arg0 + 0x14) << 6) & 0xFF);
        break;
    case 37:
        {
            s32 v = *(u16 *)(arg0 + 0x16);
            *(u16 *)(*(u8 **)(arg1 + 0x48) + 0x14) = v;
            *(u16 *)(*(u8 **)(arg1 + 0x48) + 0x10) = v;
            *(u16 *)(*(u8 **)(arg1 + 0x48) + 0xE) = v;
            *(u16 *)(*(u8 **)(arg1 + 0x48) + 0xC) = v;
        }
        Pokemon_RecalcStats(*(u8 **)(arg1 + 0x48));
        return 1;
    default:
        return 0;
    }
    return 1;
}


s32 func_8FB01A74(arg0, arg1) s32 *arg0; u8 *arg1; {
    u8 *p;
    switch (*(u16 *)*(u8 **)(arg1 + 0x44)) {
    case 37: arg0[5] = *(u16 *)(*(u8 **)(arg1 + 0x48) + 0xC); break;
    case 5: arg0[5] = ((u16 (*)[US_JP(0x110, 0x104)])(arg1 + 0x58))[*(s32 *)(arg1 + 0x38)][0]; break;
    case 3: arg0[5] = *(s32 *)(arg1 + 0x38) + 1; break;
    case 13: arg0[5] = *(u16 *)(*(u8 **)(arg1 + 0x48) + 6); break;
    case 20: arg0[5] = *(u16 *)(*(u8 **)(arg1 + 0x48) + 0x16); break;
    case 25: arg0[5] = *(u8 *)(*(u8 **)(arg1 + 0x48) + 0x1D); break;
    case 26: arg0[5] = *(u8 *)(*(u8 **)(arg1 + 0x48) + 0x20); break;
    case 27: arg0[5] = *(u16 *)(*(u8 **)(arg1 + 0x48) + 0x26); break;
    case 28: arg0[5] = *(u16 *)(*(u8 **)(arg1 + 0x48) + 0x28); break;
    case 29: arg0[5] = *(u16 *)(*(u8 **)(arg1 + 0x48) + 0x2A); break;
    case 30: arg0[5] = *(u16 *)(*(u8 **)(arg1 + 0x48) + 0x2C); break;
    case 31: arg0[5] = *(u16 *)(*(u8 **)(arg1 + 0x48) + 0x2E); break;
    case 32: arg0[5] = *(u16 *)(*(u8 **)(arg1 + 0x48) + 0x30); break;
    case 33: arg0[5] = *(u16 *)(*(u8 **)(arg1 + 0x48) + 0x32); break;
    case 21: arg0[5] = (s32)(*(u8 *)(*(u8 **)(arg1 + 0x48) + 0x18) & 0xC0) >> 6; break;
    case 22: arg0[5] = (s32)(*(u8 *)(*(u8 **)(arg1 + 0x48) + 0x19) & 0xC0) >> 6; break;
    case 23: arg0[5] = (s32)(*(u8 *)(*(u8 **)(arg1 + 0x48) + 0x1A) & 0xC0) >> 6; break;
    case 24: arg0[5] = (s32)(*(u8 *)(*(u8 **)(arg1 + 0x48) + 0x1B) & 0xC0) >> 6; break;
    case 35: arg0[5] = *(u8 *)(*(u8 **)(arg1 + 0x48) + 0x1C); break;
    default: return 0;
    }
    return 1;
}

/* Initializes the number-display widget state at
 * arg0 (the same struct drawn by func_8FB01EC4/func_8FB01FCC
 * //@src/fragments/9/fragment9_code.c: u16 x,y,w,h at 0..8, s16 offset at
 * 8, u16 count at 0xA, digit bytes at 0xC, s32 value at 0x14). Geometry
 * comes from the sub-struct at arg1+0x44 (u16 x at +4, u16 y at +6, u16
 * digit count at +0xC): width = digitCount * 20, height fixed 20, offset 0,
 * count = digitCount - 1. If the guard call func_8FB01A74 returns nonzero,
 * the value at +0x14 is decomposed LSB-first into the digit byte array at
 * +0xC in radix arg2 (digits[0] = value % radix, value /= radix, i from 0
 * while i <= count). Returns 1 when the digits were filled, else 0.
 */

s32 func_8FB01A74();

s32 func_8FB01C14(void *arg0, void *arg1, s32 arg2) {
    s32 var_v0;
    s32 var_v1;
    u8 *var_a0;

    (*(u16 *)((u8 *)(arg0) + (0))) = (u16) (*(u16 *)((u8 *)(*(void **)((u8 *)(arg1) + (0x44))) + (4)));
    (*(u16 *)((u8 *)(arg0) + (2))) = (u16) (*(u16 *)((u8 *)(*(void **)((u8 *)(arg1) + (0x44))) + (6)));
    (*(s16 *)((u8 *)(arg0) + (4))) = (s16) ((*(u16 *)((u8 *)(*(void **)((u8 *)(arg1) + (0x44))) + (0xC))) * 20);
    /* The u16 lvalue type below is load-bearing: with s16, uopt CSEs this
     * store's 20 with the multiply's literal 20 above into one shared
     * register (li vN,0x14 + multu t1,vN), losing the sll/addu/sll chain
     * and shifting every later t-temp up one slot. As a u16 store the
     * constant stays a distinct node from the int multiply constant. */
    (*(u16 *)((u8 *)(arg0) + (6))) = 20;
    (*(s16 *)((u8 *)(arg0) + (8))) = 0;
    (*(u16 *)((u8 *)(arg0) + (0xA))) = (u16) ((*(u16 *)((u8 *)(*(void **)((u8 *)(arg1) + (0x44))) + (0xC))) - 1);
    if (func_8FB01A74() != 0) {
        var_v0 = (*(s32 *)((u8 *)(arg0) + (0x14)));
        var_v1 = 0;
        var_a0 = (u8 *)arg0;
        if ((s32)(*(u16 *)((u8 *)(arg0) + (0xA))) >= 0) {
            do {
                (*(s8 *)((u8 *)(var_a0) + (0xC))) = (s8) (var_v0 % arg2);
                var_v1 += 1;
                var_v0 = var_v0 / arg2;
                var_a0 += 1;
            } while ((s32)(*(u16 *)((u8 *)(arg0) + (0xA))) >= var_v1);
        }
        return 1;
    }
    return 0;
}
/* mkdraft:func_8FB01CF8 begin */



s32 func_8FB01CF8(u8 *arg0, s32 arg1, s32 arg2) {
    struct { u16 x; u16 y; u16 w; u16 h; s16 offset; u16 count; } *state = (void *)arg0;
    s32 mode = 0;
    s16 input;
    u32 value;
    s32 index;
    u8 *record;

    input = *(u16 *)((u8 *)D_80087200 + 0xC);
    if (input != 0) {
        Audio_PlayCue(1);
        switch (input) {
            case 0x200:
                state->offset += 1;
                if (state->count < state->offset) {
                    state->offset = state->count;
                }
                break;
            case 0x100:
                state->offset -= 1;
                if (state->offset < 0) {
                    state->offset = 0;
                }
                break;
            case 0x800:
                *(s8 *)((u8 *)state + state->offset + 0xC) += 1;
                if (*(s8 *)((u8 *)state + state->offset + 0xC) >= 10) {
                    *(s8 *)((u8 *)state + state->offset + 0xC) = 0;
                }
                break;
            case 0x400:
                *(s8 *)((u8 *)state + state->offset + 0xC) -= 1;
                if (*(s8 *)((u8 *)state + state->offset + 0xC) < 0) {
                    *(s8 *)((u8 *)state + state->offset + 0xC) = 9;
                }
                break;
        }
    }
    if (*(u16 *)((u8 *)D_80087200 + 0xC) & 0x8000) {
        value = 0;
        index = *(u16 *)(arg0 + 0xA);
        record = arg0 + index;
        mode = 1;
        if (index >= 0) {
            do {
                value = value * arg2 + *(s8 *)(record + 0xC);
                index -= 1;
                record -= 1;
            } while (index >= 0);
        }
        *(u32 *)(arg0 + 0x14) = value;
    } else if (*(u16 *)((u8 *)D_80087200 + 0xC) & 0x4000) {
        mode = 2;
    }
    return mode;
}
/* mkdraft:func_8FB01CF8 end */

extern void func_8FB00020(s32, s32, s32);
void func_8FB01EC4(void *arg0) {
    s32 var_s0;
    u8 *var_s1;
    struct { u16 x; u16 y; u16 w; u16 h; s16 offset; u16 count; } *state = arg0;
    Ui_DrawGradientPanel(state->x - 0xA, state->y - 0xA, state->w + 0x14, state->h + 0x14, (s32)&D_8FB03490, (s32)&D_8FB03494);
    Font_ResetDrawState();
    Font_SetActive(4, 0);
    var_s0 = state->count;
    var_s1 = (u8 *)arg0 + var_s0;
    if (var_s0 >= 0) {
        do {
            Font_DrawChar(state->x + ((state->count - var_s0) * 0x14), state->y, *(s8 *)(var_s1 + 0xC) + 0x30);
            var_s0 -= 1;
            var_s1 -= 1;
        } while (var_s0 >= 0);
    }
    Font_EndDraw();
    func_8FB00020(state->x + ((state->count - state->offset) * 0x14), state->y + 0x12, 0x14);
}

void func_8FB01FCC(void *arg0) {
    s8 temp_v0;
    u16 temp_v1;
    s32 var_s0;
    u8 *var_s2;
    struct { u16 x; u16 y; u16 w; u16 h; s16 offset; u16 count; } *state = arg0;
    Ui_DrawGradientPanel(state->x - 0xA, state->y - 0xA, state->w + 0x14, state->h + 0x14, (s32)&D_8FB03490, (s32)&D_8FB03494);
    Font_ResetDrawState();
    Font_SetActive(4, 0);
    var_s0 = state->count;
    var_s2 = (u8 *)arg0 + var_s0;
    if (var_s0 >= 0) {
        do {
            temp_v0 = *(s8 *)(var_s2 + 0xC);
            temp_v1 = state->count;
            if (temp_v0 < 0xA) {
                Font_DrawChar(state->x + ((temp_v1 - var_s0) * 0x14), state->y, temp_v0 + 0x30);
            } else {
                Font_DrawChar(state->x + ((temp_v1 - var_s0) * 0x14), state->y, temp_v0 + 0x37);
            }
            var_s0 -= 1;
            var_s2 -= 1;
        } while (var_s0 >= 0);
    }
    Font_EndDraw();
    func_8FB00020(state->x + ((state->count - state->offset) * 0x14), state->y + 0x12, 0x14);
}


void func_8FB02108(unk_func_8FB02108 *state) {
    s32 i;
    s32 pad; // FAKE: reserves the stack word above buffer; diff score 15 without it.
    struct {
        u8 header[0x10];
        u8 entries[6][0x3C];
        u8 tail[8];
    } buffer;
    s32 j;

    for (i = 0; i < 10; i++) {
        _bzero(&buffer, sizeof(buffer));
        Save_SelectTeamGroup(state->index);
        Save_ReadTeam(&buffer, i);
        state->rows[i].unk_0C = Save_GetEntryTrainerId(16, i);
        Save_GetEntryTrainerName(16, i, state->rows[i].info);
        for (j = 0; j < 6; j++) {
            func_80051830(state->rows[i].entries[j], buffer.entries[j]);
        }
    }
}

extern void func_80051864(s32, s32);
extern void Save_CommitTypedRecord(s32, s32);
// _bzero comes from global.h (include/229E0.h).

// Shapes this function needs to compile to the retail code:
//  - The zero-fill of the unused tail slots is an indexed `for (; count < 6; count++)`
//    loop over the entries array. IDO strength-reduces the `count * 0x3C` index into
//    the single temp `sll/subu/sll/addu` chain the target has; a pointer do/while
//    instead emits a 60 constant (`multu`) and does not match.
//  - `count` is dead after the fill (it is a local, and IDO keeps the increment), which
//    is exactly what retail does.
//  - The `jr ra`/`nop` pair after this function in retail is an unnamed 8-byte
//    padding stub; no C is needed for it.


void func_8FB021F8(unk_func_8FB02108 *state) {
    s32 count;
    s32 slot;
    s32 i;
    u8 *msg;
    struct { u8 header[0x10]; u8 entries[6][0x3C]; u8 tail[8]; } buffer;
    u8 padMid[0xC];
    struct { u8 header[0x10]; u8 entries[6][0x3C]; u8 tail[8]; } blank;
    s32 offset;
    u8 *base;
    u8 *name;
    u8 *row;
    u8 padBot[0x4];

    slot = 0;
    Save_SelectTeamGroup(state->index);
    offset = 0;
    base = (u8 *)state;
    name = (u8 *)state + 0x4C;
    row = (u8 *)state;
    for (; offset < US_JP(0x1540, 0x1450); offset += US_JP(0x220, 0x208), base += US_JP(0x220, 0x208), name += US_JP(0x220, 0x208), row += US_JP(0x220, 0x208)) {
        count = 0;
        msg = name;
        if (*(s8 *)(base + 0x4C) == 0) {
            msg = Text_GetString(0x2A, 0x56);
        }
        _bzero(&buffer, 0x180);
        for (i = 0; i != US_JP(0x210, 0x1F8); i += US_JP(0x58, 0x54)) {
            if (*(u8 *)(row + i + 0x5C) != 0) {
                func_80051864((s32)(row + i + 0x5C),
                              (s32)((u8 *)&buffer.entries[count++][0]));
            }
        }
        if (count != 0) {
            if (count < 6) {
                if (*(s32 *)((u8 *)state + state->index * 4 + 0x18) == 0) {
                    for (; count < 6; count++) {
                        _bzero(&buffer.entries[count][0], 0x3C);
                    }
                } else {
                    continue;
                }
            }
            Save_WriteTeam(&buffer, slot);
            Save_SetEntryTrainerInfo(0x10, slot, msg, msg, *(u16 *)(base + 0x58));
            Save_CommitTypedRecord(0x10, slot);
            slot++;
        }
    }
    for (; slot < 10; slot++) {
        _bzero(&blank, 0x180);
        Save_WriteTeam(&blank, slot);
        Save_CommitTypedRecord(0x10, slot);
    }
    Save_FlushDirtyBanks();
}

extern s32 BattleSetup_GetModeForTeamGroup(s32);
struct MsgState *func_8FB02418(s32 arg0)
{
  s32 temp_v0;
  temp_v0 = BattleSetup_GetModeForTeamGroup(arg0);
  return BattleRules_GetPreset(BattleSetup_GetRulesForRoom(temp_v0 & 0xFFFF, (temp_v0 & 0xFF) & 0xFFu, 0));
}

extern const u8 D_8FB03A6C[];
void *func_8FB02454(void *arg0) {
    u16 temp_a1;
    void *temp_v0;
    void *var_v1;

    temp_a1 = *(u16 *)((u8 *)func_8FB02418((s32)arg0) + 0x3E);
    temp_v0 = Text_GetString(15, temp_a1);
    if (temp_v0 != NULL) {
        var_v1 = temp_v0;
    } else {
        var_v1 = &D_8FB03A6C;
    }
    return var_v1;
}

extern struct MsgState *func_8FB02418(s32);
s32 func_8FB02494(s32 arg0) {
    return (func_8FB02418(arg0)->flags >> 31) == 0;
}

/* mkdraft:Fragment9_UpdateSelectionPointers begin */

void Fragment9_UpdateSelectionPointers(void *state) {
    s32 row_index;

    if (*(s32 *)((u8 *)state + 0x38) < 0) {
        *(s32 *)((u8 *)state + 0x38) = 9;
    }
    if (*(s32 *)((u8 *)state + 0x38) >= 0xA) {
        *(s32 *)((u8 *)state + 0x38) = 0;
    }
    if (*(s32 *)((u8 *)state + 0x3C) < 0) {
        *(s32 *)((u8 *)state + 0x3C) = 5;
    }
    if (*(s32 *)((u8 *)state + 0x3C) >= 6) {
        *(s32 *)((u8 *)state + 0x3C) = 0;
    }
    row_index = *(s32 *)((u8 *)state + 0x3C);
    *(s32 *)((u8 *)state + 0x48) = (s32)(&((Fragment9SelectionColumn *)((u8 *)state + 0x5C))[*(s32 *)((u8 *)state + 0x38)][row_index * US_JP(0x58, 0x54)]);
    *(s32 *)((u8 *)state + 0x44) = (s32)((*(s32 *)((u8 *)state + 0x30) * 0x24) + (s32)&D_8FB034A0);
}
/* mkdraft:Fragment9_UpdateSelectionPointers end */

// Leading fields of the D_8FB03DF8 state. func_8FB031E0 draws images[index] with
// Font_PrintfAligned; func_8FB029B4 dispatches on mode and func_8FB032C4 runs until mode is 2.
//@src/fragments/9/fragment9_code.c

extern void Save_EnsureBankLoaded(s32);
// Loads the image of each of the six entries (func_8FB02454) and whether its message
// state has bit 31 of its flags clear (func_8FB02494), then resets the selection.
void func_8FB02560(unk_D_8FB03DF8 *state) {
    s32 i;

    for (i = 0; i < 6; i++) {
        state->images[i] = func_8FB02454((void *)i);
        state->available[i] = func_8FB02494(i);
    }
    state->unk_30 = 0;
    state->unk_38 = 0;
    state->index = 0;
    state->mode = 0;
    Save_EnsureBankLoaded(0);
    Save_EnsureBankLoaded(1);
    Save_SelectTeamGroup(state->index);
    Deck_CompactRegisteredTeams();
    Fragment9_UpdateSelectionPointers(state);
    func_8FB02108((unk_func_8FB02108 *)state);
}

/* mkdraft:func_8FB02608 begin */
extern s32 func_8FB01C14(void *, void *, s32);

// Mode 0 of func_8FB029B4. Runs the page selected by the u16 at offset 2 of
// the record at arg0 + 0x44 on the page state at arg0 + 0x158C (10 units per
// scroll for list pages, 16 for grid pages) and returns its result.
s32 func_8FB02608(void *arg0) {
    s32 var_v1;

    var_v1 = 0;
    switch (*(u16 *)((u8 *)*(void **)((u8 *)arg0 + 0x44) + 2)) {
        case 0:
            var_v1 = func_8FB01C14((u8 *)arg0 + US_JP(0x158C, 0x149C), arg0, 0xA);
            break;
        case 1:
            var_v1 = func_8FB01C14((u8 *)arg0 + US_JP(0x158C, 0x149C), arg0, 0x10);
            break;
        case 2:
            var_v1 = func_8FB00170((u8 *)arg0 + US_JP(0x158C, 0x149C), arg0);
            break;
        case 4:
            break;
        case 3:
            var_v1 = func_8FB00F78((u8 *)arg0 + US_JP(0x158C, 0x149C), arg0);
            break;
    }
    return var_v1;
}
/* mkdraft:func_8FB02608 end */


void func_8FB02698(void *arg0) {
    u16 buttons;
    u16 pressed;

    buttons = *(u16 *)((u8 *)D_80087200 + 0xC);
    if (buttons & 0x8000) {
        Audio_PlayCue(2);
        if (func_8FB02608(arg0) != 0) {
            *(s32 *)((u8 *)arg0 + 0x40) = 1;
        } else {
            pressed = *(u16 *)((u8 *)*(void **)((u8 *)arg0 + 0x44));
            if (pressed != 0) {
                if (pressed == 2) {
                    func_8FB021F8(arg0);
                    func_8FB02108(arg0);
                    *(s32 *)((u8 *)arg0 + 0x3C) = 0;
                    *(s32 *)((u8 *)arg0 + 0x38) = 0;
                    Fragment9_UpdateSelectionPointers(arg0);
                }
            } else {
                *(s32 *)((u8 *)arg0 + 0x40) = 2;
            }
        }
    } else if (buttons & 0x4000) {
        Audio_PlayCue(3);
        *(s32 *)((u8 *)arg0 + 0x30) = 2;
    } else {
        pressed = buttons;
        if (pressed == 0x800) {
            Audio_PlayCue(1);
            *(s32 *)((u8 *)arg0 + 0x30) =
                ((u8 *)&D_8FB034AE)[*(s32 *)((u8 *)arg0 + 0x30) * 0x24];
        } else if (pressed == 0x400) {
            Audio_PlayCue(1);
            *(s32 *)((u8 *)arg0 + 0x30) =
                ((u8 *)&D_8FB034AF)[*(s32 *)((u8 *)arg0 + 0x30) * 0x24];
        } else if (pressed == 0x200) {
            Audio_PlayCue(1);
            *(s32 *)((u8 *)arg0 + 0x30) =
                ((u8 *)&D_8FB034B0)[*(s32 *)((u8 *)arg0 + 0x30) * 0x24];
        } else if (pressed == 0x100) {
            Audio_PlayCue(1);
            *(s32 *)((u8 *)arg0 + 0x30) =
                ((u8 *)&D_8FB034B1)[*(s32 *)((u8 *)arg0 + 0x30) * 0x24];
        } else if (pressed & 8) {
            Audio_PlayCue(1);
            *(s32 *)((u8 *)arg0 + 0x3C) -= 1;
        } else if (pressed & 4) {
            Audio_PlayCue(1);
            *(s32 *)((u8 *)arg0 + 0x3C) += 1;
        }
    }
}

/* mkdraft:func_8FB02878 begin */
extern s32 func_8FB00FE8(void *);
extern s32 func_8FB01CF8(u8 *, s32, s32);
/* func_8FB001C0 (s32 (u8 *, u8 *)) and func_8FB02108 (void (unk_func_8FB02108 *))
 * are defined earlier in this file; the calls below compile to the same
 * $a0/$a1 setups under those signatures as under the void * spellings the
 * candidate was verified with. */

// Mode 1 of func_8FB029B4. Runs the page selected by the u16 at offset 2 of the record at
// arg0 + 0x44 on the page state at arg0 + 0x158C (func_8FB03164 draws the same pages) and
// acts on its result: 0 keeps mode 1; 1 calls func_8FB01634, func_8FB001C0 or func_8FB00E40
// for the page, calls func_8FB02108 when the record's first u16 is 1, and returns to mode 0;
// 2 (also the result for page 4) returns to mode 0.
void func_8FB02878(void *arg0) {
    s32 result = 2;

    switch (*(u16 *)(*(u8 **)((u8 *)arg0 + 0x44) + 2)) {
        case 0:
            result = func_8FB01CF8((u8 *)arg0 + US_JP(0x158C, 0x149C), arg0, 10);
            break;
        case 1:
            result = func_8FB01CF8((u8 *)arg0 + US_JP(0x158C, 0x149C), arg0, 16);
            break;
        case 2:
            result = func_8FB005E4((u8 *)arg0 + US_JP(0x158C, 0x149C));
            break;
        case 3:
            result = func_8FB00FE8((u8 *)arg0 + US_JP(0x158C, 0x149C));
            break;
        case 4:
            break;
    }

    switch (result) {
        case 0:
            break;
        case 1:
            // FAKE: result is reused to hold the record pointer at arg0 + 0x44; diff score 30 without it.
            result = *(s32 *)((u8 *)arg0 + 0x44);
            switch (((u16 *)result)[1]) {
                case 0:
                case 1:
                    func_8FB01634((u8 *)arg0 + US_JP(0x158C, 0x149C), arg0);
                    break;
                case 2:
                    func_8FB001C0((u8 *)arg0 + US_JP(0x158C, 0x149C), arg0);
                    break;
                case 3:
                    func_8FB00E40((u8 *)arg0 + US_JP(0x158C, 0x149C), arg0);
                    break;
                case 4:
                    break;
            }
            result = *(s32 *)((u8 *)arg0 + 0x44);
            if (*(u16 *)result == 1) {
                func_8FB02108(arg0);
            }
            // Retail stores 0 to the mode here and again in case 2's body.
            *(s32 *)((u8 *)arg0 + 0x40) = 0;
            // fallthrough
        case 2:
            *(s32 *)((u8 *)arg0 + 0x40) = 0;
            break;
    }
}
/* mkdraft:func_8FB02878 end */

void func_8FB029B4(void *arg0) {
    s32 temp_v0;

    temp_v0 = (*(s32 *)((u8 *)(arg0) + (0x40)));
    switch (temp_v0) {                              /* irregular */
    case 0:
        func_8FB02698(arg0);
        break;
    case 1:
        func_8FB02878(arg0);
        break;
    }
    Fragment9_UpdateSelectionPointers(arg0);
}

extern s32 Pokemon_GetPokerusState(u8);
void func_8FB02A10(void *arg0, s32 arg1) {
    s32 pad[3]; // FAKE
    u8 *team;
    u8 *mon;
    u8 key;
    s32 sel;
    s32 v;
    u8 *name;
    u8 *ent;

    sel = arg1 == *(s32 *)((u8 *)arg0 + 0x30);
    team = (u8 *)&((unk_func_8FB02108 *)arg0)->rows[*(s32 *)((u8 *)arg0 + 0x38)];
    mon = ((unk_func_8FB02108_row *)team)->entries[*(s32 *)((u8 *)arg0 + 0x3C)];
    if (sel) {
        Font_SetEnvColor(0xFF, 0xFF, 0, 0xFF);
    } else {
        Font_SetEnvColor(0xFF, 0xFF, 0xFF, 0xFF);
    }
    ent = D_8FB034A0 + arg1 * 0x24;
    switch (*(u16 *)ent) {
        default:
            break;
        case 0:
        case 1:
        case 2:
            Font_DrawString(D_8FB03DF0, *(u16 *)(ent + 4), *(u16 *)(ent + 6), ent + 0x12, 1);
            break;
        case 7:
            Font_PrintfAligned(*(u16 *)(ent + 4), *(u16 *)(ent + 6), 2, D_8FB03A70, ent + 0x12);
            if (mon[0] != 0) {
                v = mon[0];
                name = Species_GetName(v);
                Font_Printf(*(u16 *)(ent + 4), *(u16 *)(ent + 6), D_8FB03A74, name,
                              (Pokemon_GetPokerusState(mon[0x20]) == 1) ? D_8FB03A7C
                              : (Pokemon_GetPokerusState(mon[0x20]) == 2) ? D_8FB03A80 : (const char *)D_8FB03A84);
            }
            break;
        case 8:
            Font_PrintfAligned(*(u16 *)(ent + 4), *(u16 *)(ent + 6), 2, D_8FB03A88, ent + 0x12);
            if (mon[1] != 0) {
                Font_DrawString(D_8FB03DF0, *(u16 *)(ent + 4), *(u16 *)(ent + 6), Item_GetName(mon[1]), 1);
            }
            break;
        case 9:
        case 10:
        case 11:
        case 12:
            Font_PrintfAligned(*(u16 *)(ent + 4), *(u16 *)(ent + 6), 2, D_8FB03A8C, ent + 0x12);
            if (((Mon8FB *)mon)->moves[*(u16 *)ent - 9] != 0) {
                key = ((Mon8FB *)mon)->moves[*(u16 *)ent - 9];
                if (Pokemon_IsMoveLegal(mon[0], key, mon[0x1D])) {
                    Font_SetEnvColor(0xFF, 0xFF, 0xFF, 0xFF);
                } else if (Pokemon_IsMoveLegal(mon[0], key, 100)) {
                    Font_SetEnvColor(0xFF, 0xFF, 100, 0xFF);
                } else {
                    Font_SetEnvColor(0xFF, 100, 100, 0xFF);
                }
                Font_Printf(*(u16 *)(ent + 4), *(u16 *)(ent + 6), Move_GetName(key));
                Font_SetEnvColor(0xFF, 0xFF, 0xFF, 0xFF);
            }
            break;
        case 13:
            Font_PrintfAligned(*(u16 *)(ent + 4), *(u16 *)(ent + 6), 2, D_8FB03A90, ent + 0x12);
            Font_Printf(*(u16 *)(ent + 4), *(u16 *)(ent + 6), D_8FB03A94, *(u16 *)(mon + 6));
            break;
        case 37:
            Font_PrintfAligned(*(u16 *)(ent + 4), *(u16 *)(ent + 6), 2, D_8FB03A9C, ent + 0x12);
            Font_Printf(*(u16 *)(ent + 4), *(u16 *)(ent + 6), D_8FB03AA0, *(u16 *)(mon + 0xC));
            break;
        case 3:
            Font_PrintfAligned(*(u16 *)(ent + 4), *(u16 *)(ent + 6), 2, D_8FB03AA8, ent + 0x12);
            Font_Printf(*(u16 *)(ent + 4), *(u16 *)(ent + 6), D_8FB03AAC, *(s32 *)((u8 *)arg0 + 0x38) + 1);
            break;
        case 5:
            Font_PrintfAligned(*(u16 *)(ent + 4), *(u16 *)(ent + 6), 2, D_8FB03AB0, ent + 0x12);
            Font_Printf(*(u16 *)(ent + 4), *(u16 *)(ent + 6), D_8FB03AB4, *(u16 *)(team + 0xC));
            break;
        case 14:
            Font_PrintfAligned(*(u16 *)(ent + 4), *(u16 *)(ent + 6), 2, D_8FB03ABC, ent + 0x12);
            Font_Printf(*(u16 *)(ent + 4), *(u16 *)(ent + 6), D_8FB03AC0, *(s32 *)(mon + 8));
            break;
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
            Font_PrintfAligned(*(u16 *)(ent + 4), *(u16 *)(ent + 6), 2, D_8FB03AC4, ent + 0x12);
            Font_Printf(*(u16 *)(ent + 4), *(u16 *)(ent + 6), D_8FB03AC8, ((u16 *)mon)[*(u16 *)ent - 9]);
            break;
        case 20:
            Font_PrintfAligned(*(u16 *)(ent + 4), *(u16 *)(ent + 6), 2, D_8FB03ACC, ent + 0x12);
            Font_Printf(*(u16 *)(ent + 4), *(u16 *)(ent + 6), D_8FB03AD0, *(u16 *)(mon + 0x16));
            break;
        case 21:
        case 22:
        case 23:
        case 24:
            Font_PrintfAligned(*(u16 *)(ent + 4), *(u16 *)(ent + 6), 2, D_8FB03AD8, ent + 0x12);
            key = ((Mon8FB *)mon)->pp[*(u16 *)ent - 21];
            Font_Printf(*(u16 *)(ent + 4), *(u16 *)(ent + 6), D_8FB03ADC, (key & 0xC0) >> 6, key & 0x3F);
            break;
        case 26:
            Font_PrintfAligned(*(u16 *)(ent + 4), *(u16 *)(ent + 6), 2, D_8FB03AE4, ent + 0x12);
            Font_Printf(*(u16 *)(ent + 4), *(u16 *)(ent + 6), D_8FB03AE8, mon[0x20]);
            break;
        case 27:
        case 28:
        case 29:
        case 30:
        case 31:
        case 32:
        case 33:
            Font_PrintfAligned(*(u16 *)(ent + 4), *(u16 *)(ent + 6), 2, D_8FB03AEC, ent + 0x12);
            Font_Printf(*(u16 *)(ent + 4), *(u16 *)(ent + 6), D_8FB03AF0, ((u16 *)mon)[*(u16 *)ent - 8]);
            break;
        case 35:
            Font_PrintfAligned(*(u16 *)(ent + 4), *(u16 *)(ent + 6), 2, D_8FB03AF8, ent + 0x12);
            Font_Printf(*(u16 *)(ent + 4), *(u16 *)(ent + 6), D_8FB03AFC, mon[0x1C]);
            break;
        case 25:
            Font_PrintfAligned(*(u16 *)(ent + 4), *(u16 *)(ent + 6), 2, D_8FB03B04, ent + 0x12);
            Font_Printf(*(u16 *)(ent + 4), *(u16 *)(ent + 6), D_8FB03B08, mon[0x1D]);
            break;
        case 34:
            Font_PrintfAligned(*(u16 *)(ent + 4), *(u16 *)(ent + 6), 2, D_8FB03B10, ent + 0x12);
            Font_Printf(*(u16 *)(ent + 4), *(u16 *)(ent + 6), D_8FB03B14, mon + 0x34);
            break;
        case 4:
            Font_PrintfAligned(*(u16 *)(ent + 4), *(u16 *)(ent + 6), 2, D_8FB03B18, ent + 0x12);
            Font_Printf(*(u16 *)(ent + 4), *(u16 *)(ent + 6), D_8FB03B1C, *(s32 *)((u8 *)arg0 + 0x3C) + 1,
                          ((unk_func_8FB02108_row *)team)->entries[*(s32 *)((u8 *)arg0 + 0x3C)] + 0x34);
            break;
        case 6:
            Font_PrintfAligned(*(u16 *)(ent + 4), *(u16 *)(ent + 6), 2, D_8FB03B24, ent + 0x12);
            Font_Printf(*(u16 *)(ent + 4), *(u16 *)(ent + 6), D_8FB03B28, team);
            break;
    }
}

void func_8FB03164(void *arg0) {
    switch ((*(u16 *)((u8 *)(*(void **)((u8 *)(arg0) + (0x44))) + (2)))) {
    case 0:
        func_8FB01EC4((void *)((u8 *)(arg0) + (US_JP(0x158C, 0x149C))));
        break;
    case 1:
        func_8FB01FCC((void *)((u8 *)(arg0) + (US_JP(0x158C, 0x149C))));
        break;
    case 2:
        func_8FB009C0((void *)((u8 *)(arg0) + (US_JP(0x158C, 0x149C))));
        break;
    case 3:
        func_8FB011DC((void *)((u8 *)(arg0) + (US_JP(0x158C, 0x149C))), arg0);
        break;
    case 4:
        break;
    }
}

extern const char D_8FB03B2C[];
extern void func_8FB02A10(void *, s32);
void func_8FB031E0(void *arg0) {
    s32 var_s0;
    s32 var_s1;
    struct { u8 pad[0x34]; s32 index; } *state = arg0;
    BgStage_DrawFrame();
    GfxImage_FillCurrent(&D_800D0510, 0x89);
    Font_ResetDrawState();
    Font_SetActive(0x10, 0);
    Font_PrintfAligned(0x140, 0x1E, 1, (s32)&D_8FB03B2C);
    Font_SetActive(8, 0);
    var_s0 = 0;
    var_s1 = 0x1E;
    do {
        func_8FB02A10(arg0, var_s0);
        var_s0 += 1;
    } while (var_s0 != var_s1);
    Font_PrintfAligned(0x64, 0x46, 1, *(s32 *)((u8 *)arg0 + (state->index << 2)));
    Font_EndDraw();
    if (*(s32 *)((u8 *)arg0 + 0x40) == 1) {
        func_8FB03164(arg0);
    }
    BgStage_AdvanceFrame();
}


void func_8FB032C4(s32 arg0, s32 arg1) {
    if ((*(s32 *)((u8 *)(&D_8FB03DF8) + (0x40))) != 2) {
        do {
            Game_ReadInputs();
            func_8FB029B4(&D_8FB03DF8);
            func_8FB031E0(&D_8FB03DF8);
        } while ((*(s32 *)((u8 *)(&D_8FB03DF8) + (0x40))) != 2);
    }
}

extern void func_8004C4B0(s32);
void func_8FB03328(s32 arg0, s32 arg1) {
    s32 sp24;
    Cont_SetRepeatDelays(0xF, 2);
    Gfx_InitDisplayListBuffers(0x10000, 0);
    sp24 = StageContext_Allocate(1, 0, 2, 0, 2, 1);
    ResourceManager_Init(0x107);
    func_8004C4B0(6);
    func_8004C4B0(8);
    func_8004C4B0(0x41);
    func_8004C4B0(0xF);
    func_8004C4B0(0x2A);
    D_8FB03DF0 = Font_Init(0x1E, 0);
    func_8FB02560((unk_D_8FB03DF8 *)&D_8FB03DF8);
    StageContext_Activate(sp24);
    StageLoader_RunFrames(2);
    StageFade_StartFromOpaque(0x10);
}

extern void func_80047610();
extern void func_8004C398();

void func_8FB033F0(s32 arg0, s32 arg1) {
    StageContext_Deactivate();
    func_80047610();
    func_8004C398();
    Gfx_FreeDisplayListBuffers();
}

extern void func_8FB032C4(s32, s32);
extern void func_8FB03328(s32, s32);
s32 fragment9_main(s32 arg0, s32 arg1) {
    main_pool_push_state(0x52504D45);
    func_8FB03328(arg0, arg1);
    func_8FB032C4(arg0, arg1);
    func_8FB033F0(arg0, arg1);
    main_pool_pop_state(0x52504D45);
    return 0;
}
