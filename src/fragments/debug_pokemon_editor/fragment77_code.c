#include "global.h"
#include "controller.h"
#include "fragment77.h"
#include "47580.h"
#include "585D0.h"
#include "74020.h"
#include "8470.h"
#include "615D0.h"
#include "638E0.h"
#include "4AC10.h"
#include "4C2E0.h"
#include "4AAD0.h"
#include "3280.h"
#include "78D0.h"
#include "56F90.h"
#include "7A50.h"
#include "audio_cue_dispatch.h"
#include "C180.h"
#include "65820.h"
#include "4CC20.h"
#include "4420.h"


/* Existing suffix of D_8F80397C, across the aligned rodata boundary. */
const u32 D_8F803990[1] = { 0x32640000 };

void func_8F800020(s32 arg0, s32 arg1, s32 arg2) {
    gSPDisplayList(D_800D0510++, D_80094DE0);
    gDPPipeSync(D_800D0510++);
    gDPSetFillColor(D_800D0510++, 0xFFC7FFC1);
    gDPFillRectangle(D_800D0510++, arg0, arg1, arg0 + arg2, arg1 + 2);
}

/* mkdraft:func_8F8000D0 begin */
extern s32 Font_DrawString(u8 *state, s32 x, s32 y, const char *text, s32 draw);
extern s32 *Item_GetName();
extern s32 Pokemon_IsMoveLegal(s32 arg0, u8 arg1, s32 arg2);
extern s32 Pokemon_GetPokerusState(s32 arg0);


void func_8F8000D0(void *arg0, s32 arg1) {
    u8 value;
    // karodo: never read or written. The declaration alone keeps `result` in the 0x28
    // slot; dropping it moves `result` to 0x2C and scores 8.
    u8 *text;
    s32 slot;
    s32 result;

    if (arg1 != 0) {
        Font_SetEnvColor(0xFF, 0xFF, 0, 0xFF);
    } else {
        Font_SetEnvColor(0xFF, 0xFF, 0xFF, 0xFF);
    }
    switch (*(u16 *)((u8 *)arg0)) {
        case 0:
        case 1:
        case 2:
            Font_DrawString((u8 *)D_8F809FEC, *(u16 *)((u8 *)arg0 + 2), *(u16 *)((u8 *)arg0 + 4), (const char *)((u8 *)arg0 + 0x10), 1);
            break;
        case 3:
            Font_PrintfAligned(*(u16 *)((u8 *)arg0 + 2), *(u16 *)((u8 *)arg0 + 4), 2, (const char *)D_8F8038A0, (const char *)((u8 *)arg0 + 0x10));
            if (D_8F809FB0->unk_00 != 0) {
                slot = D_8F809FB0->unk_00;
                result = (s32)Species_GetName(slot);
                Font_Printf(*(u16 *)((u8 *)arg0 + 2), *(u16 *)((u8 *)arg0 + 4), (const char *)D_8F8038A4, result,
                              Pokemon_GetPokerusState(D_8F809FB0->unk_20) == 1 ? D_8F8038AC :
                              Pokemon_GetPokerusState(D_8F809FB0->unk_20) == 2 ? D_8F8038B0 : D_8F8038B4);
            }
            break;
        case 4:
            Font_PrintfAligned(*(u16 *)((u8 *)arg0 + 2), *(u16 *)((u8 *)arg0 + 4), 2, (const char *)D_8F8038B8, (const char *)((u8 *)arg0 + 0x10));
            {
                slot = D_8F809FB0->unk_01;
                if (slot != 0) {
                    Font_DrawString((u8 *)D_8F809FEC, *(u16 *)((u8 *)arg0 + 2), *(u16 *)((u8 *)arg0 + 4), (const char *)Item_GetName(), 1);
                }
            }
            break;
        case 5:
        case 6:
        case 7:
        case 8:
            Font_PrintfAligned(*(u16 *)((u8 *)arg0 + 2), *(u16 *)((u8 *)arg0 + 4), 2, (const char *)D_8F8038BC, (const char *)((u8 *)arg0 + 0x10));
            // FAKE: the [0][...] indirection through a one-element array exists only
            // to make ugen emit the address add as (base, index); plain D_8F809FB0[...]
            // scores 10. Both uses below share this shape.
            if (((u8 (*)[1])D_8F809FB0)[0][*(u16 *)((u8 *)arg0) - 3] == 0) {
                return;
            }
            value = (u8)(s32)((u8 (*)[1])D_8F809FB0)[0][*(u16 *)((u8 *)arg0) - 3];
            if (Pokemon_IsMoveLegal(D_8F809FB0->unk_00, value, D_8F809FB0->unk_1D) != 0) {
                Font_SetEnvColor(0xFF, 0xFF, 0xFF, 0xFF);
            } else if (Pokemon_IsMoveLegal(D_8F809FB0->unk_00, value, 0x64) != 0) {
                Font_SetEnvColor(0xFF, 0xFF, 0x64, 0xFF);
            } else {
                Font_SetEnvColor(0xFF, 0x64, 0x64, 0xFF);
            }
            Font_Printf(*(u16 *)((u8 *)arg0 + 2), *(u16 *)((u8 *)arg0 + 4), (const char *)Move_GetName(value));
            Font_SetEnvColor(0xFF, 0xFF, 0xFF, 0xFF);
            break;
        case 9:
            Font_PrintfAligned(*(u16 *)((u8 *)arg0 + 2), *(u16 *)((u8 *)arg0 + 4), 2, (const char *)D_8F8038C0, (const char *)((u8 *)arg0 + 0x10));
            Font_Printf(*(u16 *)((u8 *)arg0 + 2), *(u16 *)((u8 *)arg0 + 4), (const char *)D_8F8038C4, D_8F809FB0->unk_06);
            break;
        case 33:
            Font_PrintfAligned(*(u16 *)((u8 *)arg0 + 2), *(u16 *)((u8 *)arg0 + 4), 2, (const char *)D_8F8038CC, (const char *)((u8 *)arg0 + 0x10));
            Font_Printf(*(u16 *)((u8 *)arg0 + 2), *(u16 *)((u8 *)arg0 + 4), (const char *)D_8F8038D0, D_8F809FF0);
            break;
        case 10:
            Font_PrintfAligned(*(u16 *)((u8 *)arg0 + 2), *(u16 *)((u8 *)arg0 + 4), 2, (const char *)D_8F8038D8, (const char *)((u8 *)arg0 + 0x10));
            Font_Printf(*(u16 *)((u8 *)arg0 + 2), *(u16 *)((u8 *)arg0 + 4), (const char *)D_8F8038DC, D_8F809FB0->unk_08);
            break;
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            Font_PrintfAligned(*(u16 *)((u8 *)arg0 + 2), *(u16 *)((u8 *)arg0 + 4), 2, (const char *)D_8F8038E0, (const char *)((u8 *)arg0 + 0x10));
            // FAKE: indexing a u16 cast of the table makes ugen emit the address add
            // as (base, scaled index); the scaled pointer form scores 120.
            Font_Printf(*(u16 *)((u8 *)arg0 + 2), *(u16 *)((u8 *)arg0 + 4), (const char *)D_8F8038E4, ((u16 *)((u8 *)D_8F809FB0))[*(u16 *)((u8 *)arg0) - 5]);
            break;
        case 16:
            Font_PrintfAligned(*(u16 *)((u8 *)arg0 + 2), *(u16 *)((u8 *)arg0 + 4), 2, (const char *)D_8F8038E8, (const char *)((u8 *)arg0 + 0x10));
            Font_Printf(*(u16 *)((u8 *)arg0 + 2), *(u16 *)((u8 *)arg0 + 4), (const char *)D_8F8038EC, D_8F809FB0->unk_16);
            break;
        case 17:
        case 18:
        case 19:
        case 20:
            Font_PrintfAligned(*(u16 *)((u8 *)arg0 + 2), *(u16 *)((u8 *)arg0 + 4), 2, (const char *)D_8F8038F4, (const char *)((u8 *)arg0 + 0x10));
            // FAKE: the [0][...] indirection through a one-element array exists only
            // to make ugen emit the address add as (base, index); plain D_8F809FB0[...]
            // scores 20.
            Font_Printf(*(u16 *)((u8 *)arg0 + 2), *(u16 *)((u8 *)arg0 + 4), (const char *)D_8F8038F8, ((u8 (*)[1])D_8F809FB0)[0][*(u16 *)((u8 *)arg0) + 0xD]);
            break;
        case 23:
            Font_PrintfAligned(*(u16 *)((u8 *)arg0 + 2), *(u16 *)((u8 *)arg0 + 4), 2, (const char *)D_8F803900, (const char *)((u8 *)arg0 + 0x10));
            Font_Printf(*(u16 *)((u8 *)arg0 + 2), *(u16 *)((u8 *)arg0 + 4), (const char *)D_8F803904, D_8F809FB0->unk_20);
            break;
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
        case 30:
            Font_PrintfAligned(*(u16 *)((u8 *)arg0 + 2), *(u16 *)((u8 *)arg0 + 4), 2, (const char *)D_8F803908, (const char *)((u8 *)arg0 + 0x10));
            // FAKE: indexing a u16 cast of the table makes ugen emit the address add
            // as (base, scaled index); the scaled pointer form scores 120.
            Font_Printf(*(u16 *)((u8 *)arg0 + 2), *(u16 *)((u8 *)arg0 + 4), (const char *)D_8F80390C, ((u16 *)((u8 *)D_8F809FB0))[*(u16 *)((u8 *)arg0) - 5]);
            break;
        case 21:
        case 22:
            Font_PrintfAligned(*(u16 *)((u8 *)arg0 + 2), *(u16 *)((u8 *)arg0 + 4), 2, (const char *)D_8F803914, (const char *)((u8 *)arg0 + 0x10));
            // FAKE: the [0][...] indirection through a one-element array exists only
            // to make ugen emit the address add as (base, index); plain D_8F809FB0[...]
            // scores 20.
            Font_Printf(*(u16 *)((u8 *)arg0 + 2), *(u16 *)((u8 *)arg0 + 4), (const char *)D_8F803918, ((u8 (*)[1])D_8F809FB0)[0][*(u16 *)((u8 *)arg0) + 7]);
            break;
        case 31:
            Font_PrintfAligned(*(u16 *)((u8 *)arg0 + 2), *(u16 *)((u8 *)arg0 + 4), 2, (const char *)D_8F803920, (const char *)((u8 *)arg0 + 0x10));
            Font_Printf(*(u16 *)((u8 *)arg0 + 2), *(u16 *)((u8 *)arg0 + 4), (const char *)D_8F803924, (const char *)(((u8 *)D_8F809FB0) + 0x34));
            break;
        case 32:
            Font_PrintfAligned(*(u16 *)((u8 *)arg0 + 2), *(u16 *)((u8 *)arg0 + 4), 2, (const char *)D_8F803928, (const char *)((u8 *)arg0 + 0x10));
            Font_Printf(*(u16 *)((u8 *)arg0 + 2), *(u16 *)((u8 *)arg0 + 4), (const char *)D_8F80392C, (const char *)(((u8 *)D_8F809FB0) + 0x40));
            break;
    }
}
/* mkdraft:func_8F8000D0 end */

/* mkdraft:func_8F8006B0 begin */
extern u16 D_8F809FC2;
extern s16 D_8F809FC8;
extern s16 D_8F809FCA;
extern s32 D_8F803470, D_8F803474;
extern void func_8F800020(s32, s32, s32);


#ifdef VERSION_JP
s32 func_8F8006B0(void) {
    F77EditorState* state = &D_8F809FC0;
    s32 y;
    s32 i;
    s32 j;
#ifdef VERSION_JP
    s32 k;
#endif

    Ui_DrawGradientPanel(state->numeric.geometry[0] - 0x46, state->numeric.geometry[1] - 0xA,
                         state->numeric.geometry[2] + 0x1E, state->numeric.geometry[3] + 0x14,
                         (s32)&D_8F803470, (s32)&D_8F803474);
    Font_ResetDrawState();
    Font_SetActive(8, 0);
    Font_DrawString((u8 *)D_8F809FEC, state->numeric.geometry[0], state->numeric.geometry[1], state->text.buffer, 1);
    Font_SetActive(4, 0);
    for (y = 0; y < 9; y++) {
#ifdef VERSION_JP
        for (k = 0; k < 15; k++) {
            Font_DrawChar(state->numeric.geometry[0] + k * 20 + (k / 5) * 5 - 0x3C,
                          state->numeric.geometry[1] + y * 20 + 0x1E, D_jp_8F803CBC[y][k]);
#else
        for (j = 0; j < 15; j++) {
            Font_DrawChar(state->numeric.geometry[0] + j * 20 + (j / 5) * 5 - 0x3C,
                          state->numeric.geometry[1] + y * 20 + 0x1E, D_jp_8F803CBC[y][j]);
#endif
        }
    }
    Font_EndDraw();
    // Count the characters before the cursor; EUC-JP characters take two bytes.
    j = 0;
    for (i = 0; i != state->text.cursor; j++) {
        if (state->text.buffer[i] & 0x80) {
            i += 2;
        } else {
            i++;
        }
    }
    func_8F800020(state->numeric.geometry[0] + j * 18, state->numeric.geometry[1] + 0x14, 0x14);
    func_8F800020(state->numeric.geometry[0] + D_8F809FC8 * 20 + (D_8F809FC8 / 5) * 5 - 0x3C,
                  state->numeric.geometry[1] + D_8F809FCA * 20 + 0x2E, 0x10);
}
#else
s32 func_8F8006B0(void) {
    F77EditorState* state = &D_8F809FC0;
    s32 x;
    s32 y;
    s32 i;
    s32 j;
    u8* row;
    u8* end;

    Ui_DrawGradientPanel(state->numeric.geometry[0] - 0x28, state->numeric.geometry[1] - 0xA,
                         state->numeric.geometry[2] + 0x1E, state->numeric.geometry[3] + 0x14,
                         (s32)&D_8F803470, (s32)&D_8F803474);
    Font_ResetDrawState();
    Font_SetActive(8, 0);
    x = 0;
    for (i = 0; state->text.buffer[i] != 0; ) {
        Font_DrawChar(state->numeric.geometry[0] + x, state->numeric.geometry[1],
                      state->text.buffer[i]);
        x += US_JP(11, 6);
        i++;
    }
    Font_SetActive(4, 0);
    row = D_8F8037DC, end = D_8F803845, y = 0;
    do {
        for (j = 0; j < 15; j++) {
            Font_DrawChar(state->numeric.geometry[0] + j * 12 + (j / 5) * 5 - 0x1E,
                          state->numeric.geometry[1] + y * 20 + 0x1E, row[j]);
        }
        row += 15;
        y++;
    } while (row != end);
    Font_EndDraw();
    func_8F800020(state->numeric.geometry[0] + D_8F809FCC * US_JP(11, 6), state->numeric.geometry[1] + 0x14,
                  0xA);
    func_8F800020(state->numeric.geometry[0] + D_8F809FC8 * 12 + (D_8F809FC8 / 5) * 5 - 0x1E,
                  state->numeric.geometry[1] + D_8F809FCA * 20 + 0x2E, 8);
}
#endif
/* mkdraft:func_8F8006B0 end */

extern s32 D_8F803470, D_8F803474;
extern u16 D_8F809FC2, D_8F809FC4;
extern s16 D_8F809FC8, D_8F809FCA;
extern s32 D_8F809F98, D_8F809FB4, D_8F809FEC;
extern char D_8F803930[], D_8F803938[], D_8F80393C[], D_8F803944[], D_8F80394C[];
extern s32 Font_DrawString(u8 *state, s32 x, s32 y, const char *text, s32 draw);
extern s32 *Item_GetName();
extern s32 Pokemon_IsMoveLegal(s32, u8, s32);
extern void func_8F800020(s32, s32, s32);


void func_8F800924(void) {
    s32 index;
    s32 value;
    u8 key;
    F77EditorState *state = &D_8F809FC0;

    Ui_DrawGradientPanel(state->numeric.geometry[0] - 10, state->numeric.geometry[1] - 10,
                         state->numeric.geometry[2] + 20, state->numeric.geometry[3] + 20,
                         (s32)&D_8F803470, (s32)&D_8F803474);
    Font_ResetDrawState();
    Font_SetActive(4, 0);
    index = 0;
    if (*(u16 *)&D_8F809FCC > 0) {  /* the file declares this global s16; the ROM reads it unsigned (lhu) */
        do {
            Font_SetEnvColor(0xFF, 0xFF, 0xFF, 0xFF);
            if (*(s16 *)((u8 *)state + 0xA) + index == 0) {
                if (D_8F8034CC[D_8F809FB4][0] == 1) {
                    Font_DrawString((u8 *)D_8F809FEC, state->numeric.geometry[0], state->numeric.geometry[1],
                                  D_8F803930, 1);
                } else {
                    Font_DrawString((u8 *)D_8F809FEC, state->numeric.geometry[0] + 0x50, state->numeric.geometry[1],
                                  D_8F803938, 1);
                }
            } else {
                switch (D_8F8034CC[D_8F809FB4][0]) {
                case 1:
                    Font_DrawString((u8 *)D_8F809FEC, state->numeric.geometry[0], state->numeric.geometry[1] + index * 20,
                                  (char *)&D_8F803E08 + (u32)*(s16 *)((u8 *)state + 0xA) * US_JP(0x6F8, 0x9F0) + (u32)index * US_JP(0x6F8, 0x9F0) - 0x14,
                                  1);
                    break;
                case 2:
                    break;
                case 3: {
                    s32 row = index * 20;
                    value = Species_GetByNameRank(*(s16 *)((u8 *)state + 0xA) + index);
                    if (value >= 0x98 && GbSave_IsGen1Cartridge(D_8F809F98) != 0) {
                        Font_SetEnvColor(100, 100, 100, 0xFF);
                    } else {
                        Font_SetEnvColor(0xFF, 0xFF, 0xFF, 0xFF);
                    }
                    Font_PrintfAligned(state->numeric.geometry[0] + 0x50, state->numeric.geometry[1] + row, 2,
                                  D_8F80393C, value);
                    Font_DrawString((u8 *)D_8F809FEC, state->numeric.geometry[0] + 0x50, state->numeric.geometry[1] + row,
                                  (const char *)Species_GetName(value), 1);
                    break;
                }
                case 5:
                case 6:
                case 7:
                case 8: {
                    s32 row = index * 20;
                    s32 pick = Move_GetByNameRank(*(s16 *)((u8 *)state + 0xA) + index);
                    if (GbSave_IsGen1Cartridge(D_8F809F98) != 0 && pick >= 0xA6) {
                        key = pick;
                        Font_SetEnvColor(100, 100, 100, 0xFF);
                    } else {
                        key = pick;
                        if (Pokemon_IsMoveLegal(D_8F809FB0->unk_00, key, D_8F809FB0->unk_1D) != 0) {
                            Font_SetEnvColor(0xFF, 0xFF, 0xFF, 0xFF);
                        } else if (Pokemon_IsMoveLegal(D_8F809FB0->unk_00, key, 100) != 0) {
                            Font_SetEnvColor(0xFF, 0xFF, 100, 0xFF);
                        } else {
                            Font_SetEnvColor(0xFF, 100, 100, 0xFF);
                        }
                    }
                    Font_PrintfAligned(state->numeric.geometry[0] + 0x50, state->numeric.geometry[1] + row, 2,
                                  D_8F803944, pick);
                    Font_DrawString((u8 *)D_8F809FEC, state->numeric.geometry[0] + 0x50, state->numeric.geometry[1] + row,
                                  (const char *)Move_GetName(key), 1);
                    break;
                }
                case 4: {
                    s32 row = index * 20;
                    s32 sel;
                    value = Item_GetByNameRank(*(s16 *)((u8 *)state + 0xA) + index);
                    Font_PrintfAligned(state->numeric.geometry[0] + 0x50, state->numeric.geometry[1] + row, 2,
                                  D_8F80394C, value);
                    sel = Item_GetByNameRank(*(s16 *)((u8 *)state + 0xA) + index);  /* FAKE: the original passes the call straight into Item_GetName; see below */
                    Font_DrawString((u8 *)D_8F809FEC, state->numeric.geometry[0] + 0x50, state->numeric.geometry[1] + row,
                                  (const char *)Item_GetName((u8)sel), 1);  /* FAKE: u8 conversion of an s32 temp reproduces the retail argument mask (andi a0,v0,0xFF); Item_GetName's K&R declaration in this file suppresses it. Score without: 330 */
                    break;
                }
                }
            }
            index++;
        } while (index < state->halfwords[6]);
    }
    Font_EndDraw();
    func_8F800020(state->numeric.geometry[0],
                  (D_8F809FC8 - *(s16 *)((u8 *)state + 0xA)) * 20 + 16 + state->numeric.geometry[1], D_8F809FC4);
}

extern s32 D_8F803470, D_8F803474;
extern void func_8F800020(s32, s32, s32);
void func_8F800E50(void) {
    s32 index;
    F77EditorState* state = &D_8F809FC0;

    Ui_DrawGradientPanel(state->numeric.geometry[0] - 10, state->numeric.geometry[1] - 10,
                         state->numeric.geometry[2] + 20, state->numeric.geometry[3] + 20,
                         (s32)&D_8F803470, (s32)&D_8F803474);
    Font_ResetDrawState();
    Font_SetActive(4, 0);
    for (index = state->numeric.last; index >= 0; index--) {
        Font_DrawChar(state->numeric.geometry[0] + (state->numeric.last - index) * 20,
                      state->numeric.geometry[1], state->numeric.digits[index] + 0x30);
    }
    Font_EndDraw();
    func_8F800020(state->numeric.geometry[0] + (state->numeric.last - state->numeric.selected) * 20,
                  state->numeric.geometry[1] + 18, 20);
}

void func_8F800F7C(void) {
    s32 index;
    F77EditorState* state = &D_8F809FC0;

    Ui_DrawGradientPanel(state->numeric.geometry[0] - 10, state->numeric.geometry[1] - 10,
                         state->numeric.geometry[2] + 20, state->numeric.geometry[3] + 20,
                         (s32)&D_8F803470, (s32)&D_8F803474);
    Font_ResetDrawState();
    Font_SetActive(4, 0);
    for (index = state->numeric.last; index >= 0; index--) {
        if (state->numeric.digits[index] < 10) {
            Font_DrawChar(state->numeric.geometry[0] + (state->numeric.last - index) * 20,
                          state->numeric.geometry[1], state->numeric.digits[index] + 0x30);
        } else {
            Font_DrawChar(state->numeric.geometry[0] + (state->numeric.last - index) * 20,
                          state->numeric.geometry[1], state->numeric.digits[index] + 0x37);
        }
    }
    Font_EndDraw();
    func_8F800020(state->numeric.geometry[0] + (state->numeric.last - state->numeric.selected) * 20,
                  state->numeric.geometry[1] + 18, 20);
}

extern s32 D_8F809F98, D_8F809F9C, D_8F809FA4, D_8F809FB4;
extern char D_8F803478[][12], D_8F803848[][12];
extern char D_8F803954[], D_8F803964[], D_8F80396C[], D_8F803974[], D_8F80397C[];
extern u16 D_8F809FE6;
extern u8 D_8F809FE4, D_8F809FE8, D_8F809FE9, D_8F809FEA;
extern s32 func_8005D92C(s32);
extern void func_8F8000D0(void*, s32);
void func_8F8010E4(void) {
    s32 index;

    BgStage_DrawFrame();
    GfxImage_FillCurrent(&D_800D0510, 0x89);
    Font_ResetDrawState();
    Font_SetActive(16, 0);
    Font_PrintfAligned(320, 30, 1, D_8F803954);
#ifdef VERSION_JP
    Font_SetActive(2, 0);
    Font_Printf(380, 60, D_jp_8F803F5C);
#endif
    Font_SetActive(8, 0);
    Font_Printf(100, 400, D_8F803964,
                  D_8F809F9C ? (char*)&D_8F803E08 + D_8F809F9C * US_JP(0x6F8, 0x9F0) - 0x14 : D_8F80396C,
                  D_8F809FA4 + 1);
    Font_Printf(100, 375, D_8F803974, (char*)D_8F803478 + func_8005D92C(D_8F809F98) * 12 - 12);
    if (!GbSave_IsGen1Cartridge(D_8F809F98)) {
        Font_Printf(100, 350, D_8F80397C, (char*)D_8F803848 + (D_8F809FE6 % 7) * 12,
                      D_8F809FE8, D_8F809FE9, D_8F809FEA, D_8F809FE4 * 2);
    }
    for (index = 0; index < 23; index++) {
        func_8F8000D0(D_8F8034CC[index], index == D_8F809FB4);
    }
    Font_EndDraw();
}

extern s32 D_8F809F98, D_8F809F9C, D_8F809FA0, D_8F809FA4;
extern u8 *D_8F809FA8;
extern u8 D_8F803BF0, D_8F803BF4, D_8F803E08;
extern s32 func_80062390(void*, s32, u8*);
void func_8F8012C0(u8 slot) {
    u8* data;

    if (slot == 0) {
        data = Deck_Open(0x20, D_8F809F98, 0, 0);
        D_8F803BF0 = func_80062390(&D_8F803BF4, 6, data);
        D_8F809FA0 = D_8F803BF0;
        D_8F809FA8 = &D_8F803BF4;
    } else {
        data = Deck_Open(0x21, D_8F809F98, slot - 1, 0);
        *((u8*)&D_8F803E08 + slot * US_JP(0x6F8, 0x9F0) - US_JP(0x6F8, 0x9F0)) =
            func_80062390((u8*)&D_8F803E08 + slot * US_JP(0x6F8, 0x9F0) - US_JP(0x6F4, 0x9EC), 30, data);
        D_8F809FA0 = *((u8*)&D_8F803E08 + slot * US_JP(0x6F8, 0x9F0) - US_JP(0x6F8, 0x9F0));
        D_8F809FA8 = (u8*)&D_8F803E08 + slot * US_JP(0x6F8, 0x9F0) - US_JP(0x6F4, 0x9EC);
    }
    Deck_Close(data);
    D_8F809F9C = slot;
    D_8F809FA4 = 0;
    D_8F809FB0 = D_8F809FA8 + D_8F809FA4 * US_JP(0x58, 0x54);
}

extern s32 D_8F809F98;
extern u8 D_8F803BF0;
extern u8 D_8F803BF4;
extern void func_8006249C(void *, s32, u8 *);
void func_8F8013FC(u8 arg0) {
    u8 *sp1C;

    GbSave_SetTrainerId(D_8F809F98, D_8F809FF0);
    if (arg0 == 0) {
        sp1C = Deck_Open(0x20, D_8F809F98, 0, 1);
        func_8006249C(&D_8F803BF4, (s32)D_8F803BF0, sp1C);
        GbSave_CommitMainSave(D_8F809F98);
    } else {
        sp1C = Deck_Open(0x21, D_8F809F98, arg0 - 1, 1);
        func_8006249C((u8 *)&D_8F803E08 + (s32)arg0 * US_JP(0x6F8, 0x9F0) - US_JP(0x6F4, 0x9EC),
                      *(u8 *)((u8 *)&D_8F803E08 + (s32)arg0 * US_JP(0x6F8, 0x9F0) - US_JP(0x6F8, 0x9F0)),
                      sp1C);
        GbSave_CommitBoxes(D_8F809F98);
    }
    Deck_Close(sp1C);
}

extern s32 D_8F809FB4, D_8F809FB8;
void func_8F8014E4(void) {
    D_8F809FE4++;
    if (D_8F809FE4 >= 30) {
        D_8F809FE4 -= 30;
        D_8F809FEA++;
        if (D_8F809FEA >= 60) {
            D_8F809FEA -= 60;
            D_8F809FE9++;
            if (D_8F809FE9 >= 60) {
                D_8F809FE9 -= 60;
                D_8F809FE8++;
                if (D_8F809FE8 >= 24) {
                    D_8F809FE8 -= 24;
                    D_8F809FE6++;
                    D_8F809FE6 &= 0xFF;
                }
            }
        }
    }
}

extern s32 D_8F809FB4, D_8F809F9C;
extern void _bcopy(const void*, void*, s32);
void func_8F8015A8(void) {
    s32 kind = D_8F8034CC[D_8F809FB4][0];
    s32 step;

    switch (kind) {
    case 1:
        D_8F809FC0.halfwords[6] = 10;
        D_8F809FC0.halfwords[7] = US_JP(14, 9);
        D_8F809FC0.halfwords[4] = D_8F809F9C;
        D_8F809FC0.halfwords[5] = 0;
        break;
    case 3:
        D_8F809FC0.halfwords[6] = 10;
        D_8F809FC0.halfwords[7] = 253;
        D_8F809FC0.halfwords[4] = Species_GetNameRank(D_8F809FB0->unk_00);
        step = D_8F809FC0.halfwords[6];
        D_8F809FC0.halfwords[5] = ((s16*)D_8F809FC0.halfwords)[4] - step / 2;
        if (((s16*)D_8F809FC0.halfwords)[5] < 0) {
            D_8F809FC0.halfwords[5] = 0;
        }
        if (((s16*)D_8F809FC0.halfwords)[5] > D_8F809FC0.halfwords[7] - step + 1) {
            D_8F809FC0.halfwords[5] = D_8F809FC0.halfwords[7] - step + 1;
        }
        break;
    case 4:
        D_8F809FC0.halfwords[6] = 10;
        D_8F809FC0.halfwords[7] = 255;
        D_8F809FC0.halfwords[4] = Item_GetNameRank(D_8F809FB0->unk_01);
        step = D_8F809FC0.halfwords[6];
        D_8F809FC0.halfwords[5] = ((s16*)D_8F809FC0.halfwords)[4] - step / 2;
        if (((s16*)D_8F809FC0.halfwords)[5] < 0) {
            D_8F809FC0.halfwords[5] = 0;
        }
        if (((s16*)D_8F809FC0.halfwords)[5] > D_8F809FC0.halfwords[7] - step + 1) {
            D_8F809FC0.halfwords[5] = D_8F809FC0.halfwords[7] - step + 1;
        }
        break;
    case 5:
    case 6:
    case 7:
    case 8:
        D_8F809FC0.halfwords[6] = 10;
        D_8F809FC0.halfwords[7] = 251;
        D_8F809FC0.halfwords[4] = Move_GetNameRank(*(((u8 *)D_8F809FB0) + kind - 3));
        step = D_8F809FC0.halfwords[6];
        D_8F809FC0.halfwords[5] = ((s16*)D_8F809FC0.halfwords)[4] - step / 2;
        if (((s16*)D_8F809FC0.halfwords)[5] < 0) {
            D_8F809FC0.halfwords[5] = 0;
        }
        if (((s16*)D_8F809FC0.halfwords)[5] > D_8F809FC0.halfwords[7] - step + 1) {
            D_8F809FC0.halfwords[5] = D_8F809FC0.halfwords[7] - step + 1;
        }
        break;
    case 9:
        D_8F809FC0.words[5] = D_8F809FB0->unk_06;
        break;
    case 16:
        D_8F809FC0.words[5] = D_8F809FB0->unk_16;
        break;
    case 22:
        D_8F809FC0.words[5] = D_8F809FB0->unk_1D;
        break;
    case 23:
        D_8F809FC0.words[5] = D_8F809FB0->unk_20;
        break;
    case 24:
        D_8F809FC0.words[5] = D_8F809FB0->unk_26;
        break;
    case 25:
        D_8F809FC0.words[5] = D_8F809FB0->unk_28;
        break;
    case 26:
        D_8F809FC0.words[5] = D_8F809FB0->unk_2A;
        break;
    case 27:
        D_8F809FC0.words[5] = D_8F809FB0->unk_2C;
        break;
    case 28:
        D_8F809FC0.words[5] = D_8F809FB0->unk_2E;
        break;
    case 29:
        D_8F809FC0.words[5] = D_8F809FB0->unk_30;
        break;
    case 30:
        D_8F809FC0.words[5] = D_8F809FB0->unk_32;
        break;
    case 31:
        _bcopy(((u8 *)D_8F809FB0) + 52, &D_8F809FCE, 12);
        D_8F809FC0.text.cursor = 0;
        break;
    case 32:
        _bcopy(((u8 *)D_8F809FB0) + 64, &D_8F809FCE, 12);
        D_8F809FC0.text.cursor = 0;
        break;
    case 21:
        D_8F809FC0.words[5] = D_8F809FB0->unk_1C;
        break;
    case 33:
        D_8F809FC0.words[5] = D_8F809FF0;
        break;
    }
}

extern s32 D_8F809FB4, D_8F809F98, D_8F809FD4;
extern u16 D_8F8034CC[][17], D_8F809FD6, D_8F809FF0;
extern s32 Pokemon_GetSpeciesName(u8);
extern u16 Pokemon_StatExpForTarget(s32, s32, u16, u16, u16);
extern s16 func_8006183C(s32, s32, s32, s32, s32);
extern void func_8F8012C0(u8);
void func_8F801988(void) {
    s32 value;
    s32 hp;

    switch (D_8F8034CC[D_8F809FB4][0]) {
    case 1:
        func_8F8012C0(D_8F809FC9);
        break;
    case 3:
        value = Species_GetByNameRank(D_8F809FC9);
        if (value < 252 && (!GbSave_IsGen1Cartridge(D_8F809F98) || value < 152)) {
            D_8F809FB0->unk_00 = value;
            D_8F809FB0->unk_08 = Pokemon_ExpForLevel(D_8F809FB0->unk_00, D_8F809FB0->unk_1D);
            Pokemon_RecalcStats(D_8F809FB0);
            D_8F809FB0->unk_26 = D_8F809FB0->unk_28;
            HAL_Strcpy((s8*)(((u8 *)D_8F809FB0) + 0x34), (s8*)Pokemon_GetSpeciesName(D_8F809FB0->unk_00));
        }
        break;
    case 4:
        D_8F809FB0->unk_01 = Item_GetByNameRank(D_8F809FC9);
        break;
    case 5:
    case 6:
    case 7:
    case 8:
        value = Move_GetByNameRank(D_8F809FC9);
        if (!GbSave_IsGen1Cartridge(D_8F809F98) || value < 166) {
            *(((u8 *)D_8F809FB0) + D_8F8034CC[D_8F809FB4][0] - 3) = value;
            *(((u8 *)D_8F809FB0) + D_8F8034CC[D_8F809FB4][0] + 0x13) = Move_GetBasePp(Move_GetByNameRank(D_8F809FC9));
        }
        break;
    case 9:
        D_8F809FB0->unk_06 = D_8F809FD4;
        break;
    case 22:
        D_8F809FB0->unk_1D = D_8F809FC0.words[5];
        D_8F809FB0->unk_08 = Pokemon_ExpForLevel(D_8F809FB0->unk_00, D_8F809FC0.halfwords[11]);
        Pokemon_RecalcStats(D_8F809FB0);
        D_8F809FB0->unk_26 = D_8F809FB0->unk_28;
        break;
    case 23:
        D_8F809FB0->unk_20 = D_8F809FD4;
        break;
    case 16:
        D_8F809FB0->unk_16 = D_8F809FD4;
        Pokemon_RecalcStats(D_8F809FB0);
        D_8F809FB0->unk_26 = D_8F809FB0->unk_28;
        break;
    case 24:
        hp = D_8F809FB0->unk_28;
        if (D_8F809FD4 < hp) {
            D_8F809FB0->unk_26 = D_8F809FD4;
        } else {
            D_8F809FB0->unk_26 = hp;
        }
        break;
    case 25:
        D_8F809FB0->unk_0C = Pokemon_StatExpForTarget(0, D_8F809FB0->unk_00, D_8F809FD6, D_8F809FB0->unk_1D,
                                               D_8F809FB0->unk_16);
        D_8F809FB0->unk_28 = func_8006183C(0, D_8F809FB0->unk_00, D_8F809FB0->unk_0C,
                                               D_8F809FB0->unk_1D, D_8F809FB0->unk_16);
        break;
    case 26:
        D_8F809FB0->unk_0E = Pokemon_StatExpForTarget(1, D_8F809FB0->unk_00, D_8F809FD6, D_8F809FB0->unk_1D,
                                               D_8F809FB0->unk_16);
        D_8F809FB0->unk_2A = func_8006183C(1, D_8F809FB0->unk_00, D_8F809FB0->unk_0E,
                                               D_8F809FB0->unk_1D, D_8F809FB0->unk_16);
        break;
    case 27:
        D_8F809FB0->unk_10 = Pokemon_StatExpForTarget(2, D_8F809FB0->unk_00, D_8F809FD6, D_8F809FB0->unk_1D,
                                               D_8F809FB0->unk_16);
        D_8F809FB0->unk_2C = func_8006183C(2, D_8F809FB0->unk_00, D_8F809FB0->unk_10,
                                               D_8F809FB0->unk_1D, D_8F809FB0->unk_16);
        break;
    case 28:
        D_8F809FB0->unk_12 = Pokemon_StatExpForTarget(3, D_8F809FB0->unk_00, D_8F809FD6, D_8F809FB0->unk_1D,
                                               D_8F809FB0->unk_16);
        D_8F809FB0->unk_2E = func_8006183C(3, D_8F809FB0->unk_00, D_8F809FB0->unk_12,
                                               D_8F809FB0->unk_1D, D_8F809FB0->unk_16);
        break;
    case 29:
        D_8F809FB0->unk_14 = Pokemon_StatExpForTarget(4, D_8F809FB0->unk_00, D_8F809FD6, D_8F809FB0->unk_1D,
                                               D_8F809FB0->unk_16);
        D_8F809FB0->unk_30 = func_8006183C(4, D_8F809FB0->unk_00, D_8F809FB0->unk_14,
                                               D_8F809FB0->unk_1D, D_8F809FB0->unk_16);
        break;
    case 30:
        D_8F809FB0->unk_14 = Pokemon_StatExpForTarget(5, D_8F809FB0->unk_00, D_8F809FD6, D_8F809FB0->unk_1D,
                                               D_8F809FB0->unk_16);
        D_8F809FB0->unk_32 = func_8006183C(5, D_8F809FB0->unk_00, D_8F809FB0->unk_14,
                                               D_8F809FB0->unk_1D, D_8F809FB0->unk_16);
        break;
    case 31:
        if (D_8F809FCE != 0) {
            _bcopy(D_8F809FC0.text.buffer, ((u8 *)D_8F809FB0) + 0x34, 12);
        } else {
            HAL_Strcpy((s8*)(((u8 *)D_8F809FB0) + 0x34), (s8*)Pokemon_GetSpeciesName(D_8F809FB0->unk_00));
        }
        break;
    case 32:
        _bcopy(&D_8F809FCE, ((u8 *)D_8F809FB0) + 0x40, 12);
        GbText_EncodeTrainerName(((u8 *)D_8F809FB0) + 0x4C, (s8*)(((u8 *)D_8F809FB0) + 0x40));
        break;
    case 21:
        D_8F809FB0->unk_1C = D_8F809FD4;
        break;
    case 33:
        D_8F809FF0 = D_8F809FD4;
        break;
    }
}

extern s32 D_8F809FB4;
void func_8F801F44(void) {
    D_8F809FC0.halfwords[0] = D_8F8034CC[D_8F809FB4][1];
    D_8F809FC0.halfwords[1] = D_8F8034CC[D_8F809FB4][2];
    D_8F809FC0.halfwords[2] = D_8F8034CC[D_8F809FB4][5] * 20;
    func_8F8015A8();
    D_8F809FC0.halfwords[3] = D_8F809FC0.halfwords[6] * 20;
}

s32 func_8F801FC4(void) {
    // Function-scope statics at 0x8F809FC8 (cursor, top row, page size, last row):
    // retail never reloads them after a store and rematerializes each address.
    static struct {
        s16 cur;
        s16 top;
    } sList;
    static u16 sPage;
    static u16 sMax;
    s32 result = 0;
    s16 input;
    s32 raw;
    s32 buttons;
    u16 max;
    u16 page;

    raw = Input_GetRepeatedDPad(); input = raw;
    if (raw) {
        Audio_PlayCue(1);
        switch (input) {
            case 0x200:
                page = sPage;
                sList.cur -= page;
                if (sList.cur < 0) {
                    sList.cur = 0;
                }
                sList.top -= page;
                if (sList.top < 0) {
                    sList.top = 0;
                }
                break;
            case 0x100:
                page = sPage;
                sList.cur += page;
                max = sMax;
                if (sList.cur > max) {
                    sList.cur = max;
                }
                sList.top += page;
                if (sList.top > max - page + 1) {
                    sList.top = max - page + 1;
                }
                break;
            case 0x800:
                sList.cur--;
                if (sList.cur < 0) {
                    sList.cur = 0;
                }
                if (sList.cur < sList.top) {
                    sList.top = sList.cur;
                }
                break;
            case 0x400:
                sList.cur++;
                if (sList.cur > sMax) {
                    sList.cur = sMax;
                }
                if (sList.cur >= sList.top + sPage) {
                    sList.top = sList.cur - sPage + 1;
                }
                break;
        }
    }
    buttons = D_80087200->buttonsPressed;
    if (buttons & 0x8000) {
        result = 1;
    } else if (buttons & 0x4000) {
        result = 2;
    }
    return result;
}

s32 func_8F8021E8(void) {
    s32 event;

    event = func_8F801FC4();
    func_8F800924();
    if (event == 1) {
        Audio_PlayCue(2);
        if (((s16*)D_8F809FC0.halfwords)[4] < D_8F8034CC[D_8F809FB4][3]) {
            ((s16*)D_8F809FC0.halfwords)[4] = D_8F8034CC[D_8F809FB4][3];
        }
        if (((s16*)D_8F809FC0.halfwords)[4] > D_8F8034CC[D_8F809FB4][4]) {
            ((s16*)D_8F809FC0.halfwords)[4] = D_8F8034CC[D_8F809FB4][4];
        }
        func_8F801988();
        D_8F809FB8 = 0;
    } else if (event == 2) {
        Audio_PlayCue(3);
        D_8F809FB8 = 0;
    }
    return 1;
}

void func_8F8022B4(void) {
    D_8F809FC0.halfwords[0] = 230;
    D_8F809FC0.halfwords[1] = 150;
    D_8F809FC0.halfwords[2] = US_JP(180, 300);
    D_8F809FC0.halfwords[3] = US_JP(170, 210);
    D_8F809FC0.halfwords[16] = D_8F8034D6[D_8F809FB4][0];
    D_8F809FC0.halfwords[4] = 0;
    D_8F809FC0.halfwords[5] = 0;
    func_8F8015A8();
}

#ifdef VERSION_JP
void func_8F802324(u16 character) {
    F77EditorState* state = &D_8F809FC0;
    u16 previous = (*(u8 *)&state->text.buffer[state->text.cursor - 2] << 8) | *(u8 *)&state->text.buffer[state->text.cursor - 1];
    s32 index;
    s32 i;
#ifdef VERSION_JP
    s32 k;
#endif

    switch (character) {
    case 0x212B:
        if (state->text.cursor > 0) {
#ifdef VERSION_JP
            for (k = 0; k < 40; k++) {
                if (previous == D_jp_8F803DCC[k]) {
#else
            for (i = 0; i < 40; i++) {
                if (previous == D_jp_8F803DCC[i]) {
#endif
                    state->text.buffer[state->text.cursor - 1]++;
                }
            }
        }
        break;
    case 0x212C:
        if (state->text.cursor > 0) {
#ifdef VERSION_JP
            for (k = 0; k < 10; k++) {
                if (previous == D_jp_8F803E1C[k]) {
#else
            for (i = 0; i < 10; i++) {
                if (previous == D_jp_8F803E1C[i]) {
#endif
                    state->text.buffer[state->text.cursor - 1] += 2;
                }
            }
        }
        break;
    default:
        if (character >= 0x100) {
            if (state->text.cursor < state->text.capacity - 1) {
#ifdef VERSION_JP
                for (i = state->text.capacity - 4; i >= state->text.cursor; i--) {
                    state->text.buffer[i + 2] = state->text.buffer[i];
                }
                state->text.buffer[state->text.cursor] = (character >> 8) & 0xFF;
#else
                for (index = state->text.capacity - 4; index >= state->text.cursor; index--) {
                    state->text.buffer[index + 2] = state->text.buffer[index];
                }
                state->text.buffer[state->text.cursor] = character >> 8;
#endif
                state->text.cursor++;
#ifdef VERSION_JP
                state->text.buffer[state->text.cursor] = character & 0xFF;
#else
                state->text.buffer[state->text.cursor] = character;
#endif
                state->text.cursor++;
            }
        } else {
            if (state->text.cursor < state->text.capacity) {
#ifdef VERSION_JP
                for (i = state->text.capacity - 3; i >= state->text.cursor; i--) {
                    state->text.buffer[i + 1] = state->text.buffer[i];
#else
                for (index = state->text.capacity - 3; index >= state->text.cursor; index--) {
                    state->text.buffer[index + 1] = state->text.buffer[index];
#endif
                }
                state->text.buffer[state->text.cursor] = character;
                state->text.cursor++;
            }
        }
        // End the text after the last whole character that fits.
#ifdef VERSION_JP
        for (i = 0, index = 0; i < state->text.capacity - 1 && state->text.buffer[index] != 0; i += 2) {
#else
        index = 0;
        for (i = 0; i < state->text.capacity - 1 && state->text.buffer[index] != 0; i += 2) {
#endif
            if (state->text.buffer[index] & 0x80) {
                index += 2;
            } else {
                index++;
            }
        }
        state->text.buffer[index] = 0;
        if (index < state->text.cursor) {
            state->text.cursor = index;
        }
        break;
    }
}
#else
void func_8F802324(u8 character) {
    s32 index;
    F77EditorState* state = &D_8F809FC0;

    if (state->text.cursor < state->text.capacity - 1) {
        for (index = state->text.capacity - 2; index > state->text.cursor; index--) {
            state->text.buffer[index] = state->text.buffer[index - 1];
        }
        state->text.buffer[state->text.cursor] = character;
        state->text.cursor++;
    }
}
#endif

F77EditorState D_8F809FC0;
#define CX (*(s16 *)&st->text.fields[4])
#define CY (*(s16 *)&st->text.fields[5])
#ifdef VERSION_JP
s32 func_8F8023B8(void)
{
#ifndef VERSION_JP
  F77EditorState *st = &D_8F809FC0;
#endif
  s32 result = 0;
  s16 input;
  s32 raw;
  u16 ch;
#ifdef VERSION_JP
  F77EditorState *st = &D_8F809FC0;
#else
  s32 start;
  s32 buttons;
#endif
  s32 i;
  raw = Input_GetRepeatedDPad();
  input = raw;
  if (raw)
  {
    Audio_PlayCue(1);
    switch (input)
    {
      case 0x200:
        CX -= 1;
        if (CX < 0) CX = 14;
        break;
      case 0x100:
        CX += 1;
        if (CX >= 15) CX = 0;
        break;
      case 0x800:
        CY -= 1;
        if (CY < 0) CY = 8;
        break;
      case 0x400:
        CY += 1;
        if (CY >= 9) CY = 0;
        break;
    }
  }
#ifdef VERSION_JP
  if (D_80087200->buttonsPressed & 0x8000)
#else
  buttons = D_80087200->buttonsPressed;
  if (buttons & 0x8000)
#endif
  {
    ch = D_jp_8F803CBC[CY][CX];
    Audio_PlayCue(2);
    // L adds a voiced sound mark (the next code), R a semi-voiced one.
#ifdef VERSION_JP
    if (D_80087200->buttonsHeld & 0x20)
#else
    buttons = D_80087200->buttonsHeld;
    if (buttons & 0x20)
#endif
    {
      if ((ch >= 0xA4AB && ch < 0xA4C9) || (ch >= 0xA4CF && ch < 0xA4DC) ||
          (ch >= 0xA5AB && ch < 0xA5C9) || (ch >= 0xA5CF && ch < 0xA5DC))
      {
        ch += 1;
      }
    }
#ifdef VERSION_JP
    else if (D_80087200->buttonsHeld & 0x10)
#else
    else if (buttons & 0x10)
#endif
    {
      if ((ch >= 0xA4CF && ch < 0xA4DC) || (ch >= 0xA5CF && ch < 0xA5DC))
      {
        ch += 2;
      }
    }
    if (ch != 0x5E)
    {
      func_8F802324(ch);
    }
    else
    {
      result = 1;
    }
  }
#ifdef VERSION_JP
  else if (D_80087200->buttonsPressed & 0x4000)
#else
  else if (buttons & 0x4000)
#endif
  {
    result = 2;
  }
#ifdef VERSION_JP
  else if (D_80087200->buttonsPressed & 0x1000)
#else
  else if (buttons & 0x1000)
#endif
  {
    CY = 8;
    CX = 14;
  }
#ifdef VERSION_JP
  else if (D_80087200->buttonsPressed & 8)
#else
  else if (buttons & 8)
#endif
  {
    st->text.buffer[0] = 0;
    st->text.cursor = 0;
  }
#ifdef VERSION_JP
  else if (D_80087200->buttonsPressed & 4)
#else
  else if (buttons & 4)
#endif
  {
    if (st->text.cursor > 0)
    {
      if (st->text.buffer[st->text.cursor - 1] & 0x80) st->text.cursor -= 2;
      else st->text.cursor -= 1;
      if (st->text.cursor < 0) st->text.cursor = 0;
    }
  }
#ifdef VERSION_JP
  else if (D_80087200->buttonsPressed & 2)
#else
  else if (buttons & 2)
#endif
  {
    if (st->text.cursor > 0)
    {
#ifdef VERSION_JP
      if (st->text.buffer[st->text.cursor - 1] & 0x80) raw = st->text.cursor - 2;
      else raw = st->text.cursor - 1;
      if (raw < 0) raw = 0;
#else
      if (st->text.buffer[st->text.cursor - 1] & 0x80) start = st->text.cursor - 2;
      else start = st->text.cursor - 1;
      if (start < 0) start = 0;
#endif
      for (i = 0; i < st->text.capacity - st->text.cursor; i++)
#ifdef VERSION_JP
        st->text.buffer[raw + i] = st->text.buffer[st->text.cursor + i];
      st->text.cursor = raw;
    }
  }
  else if (D_80087200->buttonsPressed & 1)
#else
        st->text.buffer[start + i] = st->text.buffer[st->text.cursor + i];
      st->text.cursor = start;
    }
  }
  else if (buttons & 1)
#endif
  {
    if (st->text.buffer[st->text.cursor] & 0x80) st->text.cursor += 2;
    else if (st->text.buffer[st->text.cursor] != 0) st->text.cursor += 1;
  }
  return result;
}
#else
s32 func_8F8023B8(void)
{
  F77EditorState *st = &D_8F809FC0;
  s32 result = 0;
  s16 input;
  s32 raw;
  u8 ch;
  s32 buttons;
  s32 i;
  raw = Input_GetRepeatedDPad();
  input = raw;
  if (raw)
  {
    Audio_PlayCue(1);
    switch (input)
    {
      case 0x200:
        CX -= 1;
        if (CX < 0) CX = 14;
        break;
      case 0x100:
        CX += 1;
        if (CX >= 15) CX = 0;
        break;
      case 0x800:
        CY -= 1;
        if (CY < 0) CY = 6;
        break;
      case 0x400:
        CY += 1;
        if (CY >= 7) CY = 0;
        break;
    }
  }
  buttons = D_80087200->buttonsPressed;
  if (buttons & 0x8000)
  {
    ch = D_8F8037DC[CX + CY * 15];
    Audio_PlayCue(2);
    if (ch != 0xA5)
    {
      func_8F802324(ch);
    }
    else
    {
      result = 1;
    }
  }
  else if (buttons & 0x4000)
  {
    result = 2;
  }
  else if (buttons & 0x1000)
  {
    CY = 6;
    CX = 14;
  }
  else if (buttons & 8)
  {
    st->text.buffer[0] = 0;
    st->text.cursor = 0;
  }
  else if (buttons & 4)
  {
    if (st->text.cursor > 0) st->text.cursor--;
  }
  else if (buttons & 2)
  {
    if (st->text.cursor > 0)
    {
      st->text.cursor--;
      for (i = st->text.cursor; i < st->text.capacity; i++)
        st->text.buffer[i] = st->text.buffer[i + 1];
    }
  }
  else if (buttons & 1)
  {
    if (st->text.cursor < st->text.capacity - 1) st->text.cursor++;
  }
  return result;
}
#endif

extern s32 func_8F8023B8(void);
extern s32 D_8F809FB8;
s32 func_8F802670(void) {
    s32 sp1C;

    sp1C = func_8F8023B8();
    func_8F8006B0();
    if (sp1C == 1) {
        func_8F801988();
        D_8F809FB8 = 0;
    } else if (sp1C == 2) {
        Audio_PlayCue(3);
        D_8F809FB8 = 0;
    }
    return 1;
}

void func_8F8026DC(void) {
    s32 value;
    s32 index;

    D_8F809FC0.halfwords[0] = D_8F8034CC[D_8F809FB4][1];
    D_8F809FC0.halfwords[1] = D_8F8034CC[D_8F809FB4][2];
    D_8F809FC0.halfwords[2] = D_8F8034CC[D_8F809FB4][5] * 20;
    D_8F809FC0.halfwords[3] = 20;
    D_8F809FC0.halfwords[4] = 0;
    D_8F809FC0.halfwords[5] = D_8F8034CC[D_8F809FB4][5] - 1;
    func_8F8015A8();
    value = ((s32*)D_8F809FC0.halfwords)[5];
    index = 0;
    if (index <= D_8F809FC0.halfwords[5]) {
        do {
            D_8F809FC0.bytes[index + 12] = value % 10;
            value /= 10;
            index++;
        } while (index <= D_8F809FC0.halfwords[5]);
    }
}

s32 func_8F8027C4(void) {
    s32 raw;
    s32 result = 0;
    s16 input;
    s32 buttons;
    u32 value;
    s32 index;
    F77EditorState* state = &D_8F809FC0;

    /* IDO schedules this conversion with the input call on the same source line. */
    raw = Input_GetRepeatedDPad(); input = raw;
    if (raw) {
        Audio_PlayCue(1);
        switch (input) {
        case 0x200:
            state->numeric.selected++;
            if (state->numeric.selected > state->numeric.last) {
                state->numeric.selected = state->numeric.last;
            }
            break;
        case 0x100:
            state->numeric.selected--;
            if (state->numeric.selected < 0) {
                state->numeric.selected = 0;
            }
            break;
        case 0x800:
            state->numeric.digits[state->numeric.selected]++;
            if (state->numeric.digits[state->numeric.selected] >= 10) {
                state->numeric.digits[state->numeric.selected] = 0;
            }
            break;
        case 0x400:
            state->numeric.digits[state->numeric.selected]--;
            if (state->numeric.digits[state->numeric.selected] < 0) {
                state->numeric.digits[state->numeric.selected] = 9;
            }
            break;
        }
    }
    buttons = D_80087200->buttonsPressed;
    if (buttons & 0x8000) {
        value = 0;
        for (index = state->numeric.last; index >= 0; index--) {
            value = value * 10 + state->numeric.digits[index];
        }
        state->numeric.value = value;
        result = 1;
    } else if (buttons & 0x4000) {
        result = 2;
    }
    return result;
}

s32 func_8F80299C(void) {
    s32 event;

    event = func_8F8027C4();
    func_8F800E50();
    if (event == 1) {
        Audio_PlayCue(2);
        if (((s32*)D_8F809FC0.halfwords)[5] < D_8F8034CC[D_8F809FB4][3]) {
            ((s32*)D_8F809FC0.halfwords)[5] = D_8F8034CC[D_8F809FB4][3];
        }
        if (((s32*)D_8F809FC0.halfwords)[5] > D_8F8034CC[D_8F809FB4][4]) {
            ((s32*)D_8F809FC0.halfwords)[5] = D_8F8034CC[D_8F809FB4][4];
        }
        func_8F801988();
        D_8F809FB8 = 0;
    } else if (event == 2) {
        Audio_PlayCue(3);
        D_8F809FB8 = 0;
    }
    return 1;
}

void func_8F802A68(void) {
    s32 value;
    s32 index;

    D_8F809FC0.halfwords[0] = D_8F8034CC[D_8F809FB4][1];
    D_8F809FC0.halfwords[1] = D_8F8034CC[D_8F809FB4][2];
    D_8F809FC0.halfwords[2] = D_8F8034CC[D_8F809FB4][5] * 20;
    D_8F809FC0.halfwords[3] = 20;
    D_8F809FC0.halfwords[4] = 0;
    D_8F809FC0.halfwords[5] = D_8F8034CC[D_8F809FB4][5] - 1;
    func_8F8015A8();
    value = ((s32*)D_8F809FC0.halfwords)[5];
    index = 0;
    if (index <= D_8F809FC0.halfwords[5]) {
        do {
            D_8F809FC0.bytes[index + 12] = value % 16;
            value /= 16;
            index++;
        } while (index <= D_8F809FC0.halfwords[5]);
    }
}

s32 func_8F802B40(void) {
    s32 raw;
    s32 result = 0;
    s16 input;
    s32 buttons;
    u32 value;
    s32 index;
    F77EditorState* state = &D_8F809FC0;

    /* IDO schedules this conversion with the input call on the same source line. */
    raw = Input_GetRepeatedDPad(); input = raw;
    if (raw) {
        Audio_PlayCue(1);
        switch (input) {
        case 0x200:
            state->numeric.selected++;
            if (state->numeric.selected > state->numeric.last) {
                state->numeric.selected = state->numeric.last;
            }
            break;
        case 0x100:
            state->numeric.selected--;
            if (state->numeric.selected < 0) {
                state->numeric.selected = 0;
            }
            break;
        case 0x800:
            state->numeric.digits[state->numeric.selected]++;
            if (state->numeric.digits[state->numeric.selected] >= 16) {
                state->numeric.digits[state->numeric.selected] = 0;
            }
            break;
        case 0x400:
            state->numeric.digits[state->numeric.selected]--;
            if (state->numeric.digits[state->numeric.selected] < 0) {
                state->numeric.digits[state->numeric.selected] = 15;
            }
            break;
        }
    }
    buttons = D_80087200->buttonsPressed;
    if (buttons & 0x8000) {
        value = 0;
        for (index = state->numeric.last; index >= 0; index--) {
            value = value * 16 + state->numeric.digits[index];
        }
        state->numeric.value = value;
        result = 1;
    } else if (buttons & 0x4000) {
        result = 2;
    }
    return result;
}

s32 func_8F802D0C(void) {
    s32 event;

    event = func_8F802B40();
    func_8F800F7C();
    if (event == 1) {
        Audio_PlayCue(2);
        if (((s32*)D_8F809FC0.halfwords)[5] < D_8F8034CC[D_8F809FB4][3]) {
            ((s32*)D_8F809FC0.halfwords)[5] = D_8F8034CC[D_8F809FB4][3];
        }
        if (((s32*)D_8F809FC0.halfwords)[5] > D_8F8034CC[D_8F809FB4][4]) {
            ((s32*)D_8F809FC0.halfwords)[5] = D_8F8034CC[D_8F809FB4][4];
        }
        func_8F801988();
        D_8F809FB8 = 0;
    } else if (event == 2) {
        Audio_PlayCue(3);
        D_8F809FB8 = 0;
    }
    return 1;
}

extern s32 D_8F809FB8, D_8F809FB4, D_8F809F9C;
extern void func_8F8013FC(u8);
s32 func_8F802DD8(void) {
    s32 result = 1;

    switch (D_8F8034CC[D_8F809FB4][0]) {
    case 0:
        result = 0;
        break;
    case 1:
        func_8F801F44();
        D_8F809FB8 = 4;
        break;
    case 2:
        func_8F8013FC(D_8F809F9F);
        break;
    case 3: case 4: case 5: case 6: case 7: case 8:
        func_8F801F44();
        D_8F809FB8 = 4;
        break;
    case 16:
        func_8F802A68();
        D_8F809FB8 = 2;
        break;
    case 9: case 21: case 22: case 24: case 25: case 26: case 27: case 28: case 29: case 30: case 33:
        func_8F8026DC();
        D_8F809FB8 = 1;
        break;
    case 31: case 32:
        func_8F8022B4();
        D_8F809FB8 = 3;
        break;
    }
    return result;
}

extern s32 D_8F809FB4, D_8F809FA0, D_8F809FA4;
s32 func_8F802ECC(void) {
    s32 result = 1;
    s32 input;
    s32 buttons;

    input = Input_GetRepeatedDPad();
    buttons = D_80087200->buttonsPressed;
    if (buttons & 0x8000) {
        Audio_PlayCue(2);
        result = func_8F802DD8();
    } else if (buttons & 0x4000) {
        Audio_PlayCue(3);
        D_8F809FB4 = 0;
    } else if (input == 0x800) {
        Audio_PlayCue(1);
        D_8F809FB4 = ((u8*)D_8F8034CC[D_8F809FB4])[12];
    } else if (input == 0x400) {
        Audio_PlayCue(1);
        D_8F809FB4 = ((u8*)D_8F8034CC[D_8F809FB4])[13];
    } else if (input == 0x200) {
        Audio_PlayCue(1);
        D_8F809FB4 = ((u8*)D_8F8034CC[D_8F809FB4])[14];
    } else if (input == 0x100) {
        Audio_PlayCue(1);
        D_8F809FB4 = ((u8*)D_8F8034CC[D_8F809FB4])[15];
    } else {
        if (buttons & 8) {
            Audio_PlayCue(1);
            D_8F809FA4--;
            if (D_8F809FA4 < 0) {
                if (D_8F809FA0 - 1 > 0) {
                    D_8F809FA4 = D_8F809FA0 - 1;
                } else {
                    D_8F809FA4 = 0;
                }
            }
            D_8F809FB0 = D_8F809FA8 + D_8F809FA4 * US_JP(0x58, 0x54);
        } else if (buttons & 4) {
            Audio_PlayCue(1);
            D_8F809FA4++;
            if (D_8F809FA4 >= D_8F809FA0) {
                D_8F809FA4 = 0;
            }
            D_8F809FB0 = D_8F809FA8 + D_8F809FA4 * US_JP(0x58, 0x54);
        }
    }
    return result;
}

void func_8F803130(void) {
    s32 running = 0;

    do {
        Game_ReadInputs();
        func_8F8014E4();
        func_8F8010E4();
        switch (D_8F809FB8) {
        case 0: running = func_8F802ECC(); break;
        case 4: running = func_8F8021E8(); break;
        case 1: running = func_8F80299C(); break;
        case 2: running = func_8F802D0C(); break;
        case 3: running = func_8F802670(); break;
        }
        BgStage_AdvanceFrame();
    } while (running);
}

extern u16 D_8F809FE6, D_8F809FF0;
extern void Input_SetRepeatController(s32);
extern void func_8005F37C(s32, s32, s32, s32, s32);
void func_8F8031F8(s32 id) {
    s32 index;

    D_8F809F98 = id;
    D_8F809FB4 = 1;
    D_8F809F9C = 0;
    D_8F809FA4 = 0;
    D_8F809FA0 = 0;
    D_8F809FA8 = &D_8F803BF4;
    D_8F809FB0 = D_8F809FA8 + D_8F809FA4 * US_JP(0x58, 0x54);
    D_8F809FB8 = 0;
    Input_SetRepeatController(D_80087200);
    GbSave_LoadAllBuffers(D_8F809F98);
    func_8005F37C((u8)D_8F809F98, (s32)&D_8F809FE6, (s32)&D_8F809FE8, (s32)&D_8F809FE9, (s32)&D_8F809FEA);
    D_8F809FE4 = 0;
    func_8F8012C0((u8)D_8F809F9C);
    for (index = 0; index < US_JP(14, 9); index++) {
        GbSave_GetBoxName(D_8F809F98, index, D_8F8044EC + index * US_JP(0x6F8, 0x9F0));
    }
    D_8F809FF0 = GbSave_GetTrainerId(D_8F809F98);
}

extern void func_8004C4B0(s32);
extern void func_8F8031F8(s32);
extern void func_80047610(void);
extern s32 D_1000000;
extern u8 D_446E30[];
extern u8 D_447D00[];
s32 fragment77_main(s32 arg0, s32 arg1) {
    s32 sp24;

    main_pool_push_state(0x504D4544);
    if (!(GbSave_GetPresentPortMask() & 1)) {
        return 0;
    }
    Gfx_InitDisplayListBuffers(0x10000, 0);
    sp24 = StageContext_Allocate(1, 0, 2, 0, 2, 1);
    D_8F809FEC = Font_Init(0x1E, 0);
    ResourceManager_Init(3);
    func_8004C4B0(6);
    func_8004C4B0(8);
    func_8004C4B0(0x41);
    Asset_LoadToSegment((((u32)&D_1000000) & 0x0F000000) >> 24,
                        &D_446E30, &D_447D00, 0);
    func_8F8031F8(0);
    GbPak_EnablePullShutdown(0);
    StageContext_Activate(sp24);
    StageLoader_RunFrames(2);
    StageFade_StartFromOpaque(0x10);
    func_8F803130();
    StageContext_Deactivate();
    func_80047610();
    GbPak_DisablePullShutdown(0);
    Gfx_FreeDisplayListBuffers();
    main_pool_pop_state(0x504D4544);
    return 0;
}
