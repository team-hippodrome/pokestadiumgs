#include "global.h"
#include "controller.h"
#include "fragment30.h"
#include "47580.h"
#include "4CC20.h"
#include "641E0.h"
#include "audio_cue_dispatch.h"
#include "fragments/pokemon_lab_support/fragment29.h"
#include "3E40.h"
#include "4AC10.h"
#include "517E0.h"
#include "fragment30_globals.h"
extern void _bzero(void *, s32);



extern void func_88A017B4(u8, s16);
extern void func_88A01990(void);
extern void GbSave_SetMysteryGiftItem(s32, s32);
extern s32 GbSave_CommitAll(s32);
extern void GbSave_RequirePakPresent(s32);
extern void GbTower_StartPortSession(s8);
extern void Save_FlushBank(s32);

s32 func_88102F60(void) {
    s32 result;

    if (D_88104E90->unk_CC != 0) {
        func_88A017B4(D_88104E90->unk_C7, D_88104E90->unk_2C);
        func_88A01990();
        GbSave_SetMysteryGiftItem(D_88006868, 0);
    }
    result = GbSave_CommitAll(D_88006868);
    if (D_88104E90->unk_CC == 0) {
        GbSave_RequirePakPresent(D_88006868);
    }
    if (result != 0) {
        GbTower_StartPortSession(D_88006868);
    }
    if ((D_88104E90->unk_CC != 0) &&
        (D_88104E90->unk_2C == 2)) {
        Save_CommitBankRecords(3);
        Save_FlushBank(3);
    }
    if (result != 0) {
        func_881000B8();
    } else {
        D_88104E90->unk_CC = 0;
    }
    return result;
}

extern void Input_SetRepeatController(void *);
void func_88103058(void) {
    Input_SetRepeatController(D_80087200);
    D_880068B8 = 0;
}


void func_88103080(void) {
    Input_SetRepeatController(D_80087200);
    D_880068B4 = 1;
    Util_Free(D_88104E90);
}

void func_881030BC(void) {
    func_88004990(**(u8 **)(D_88104E90), 0);
    D_880068B8 = 1;
}

/* mkdraft:func_881030F4 begin */
extern s32 GbTower_PollPortState(s8);


// Per-frame update of the GB Tower port menu state at D_88104E90. The u8 at +0xD0 counts
// 0 -> 1 -> 2 and then runs the sequence held in the s8 at +0xD1: 1 runs the GbTower_PollPortState
// checks on port D_88006868 and stores 1 or 3 in the result byte +0xD3, while a result of 2
// moves +0xD1 to 2 and loads the countdown +0xD2 with 3; 2 counts +0xD2 down and plays
// Audio_PlayCue(330) on its last frame, or clears +0xD1 and +0xD2 when it reaches 0; 0 calls
// func_88102F60 and either finishes with +0xD3 = -1 or restarts with +0xD3 = 2.
// While +0xD0 is 0, a set +0xC8 flag (set below by A_BUTTON) is cleared by any button in
// 0xCF00; otherwise B_BUTTON closes the port session through func_881030BC and A_BUTTON sets
// +0xC8 = 1, leaving any other input to func_88002720 with the cursor at +0x2C, the count
// read from +0x10 and the repeat state at +0x30. The result byte +0xD3 is published as
// D_8800EF40, and port D_88006868 as D_8800EF41 unless +0xD3 is -1.
// The same state machine drives the list menu func_88103DC8, which uses the equivalent s8
// fields at D_88104EA0 +0x16C..+0x16F.
//@src/fragments/30/fragment30_170D70.c


void func_881030F4(void) {
    if (D_88104E90->unk_D0 != 0) {
        if (D_88104E90->unk_D0 == 2) {
            if (D_88104E90->unk_D1 == 1) {
                switch (GbTower_PollPortState(D_88006868)) {
                    case 1:
                        D_88104E90->unk_D3 = 1;
                        break;
                    case 3:
                        D_88104E90->unk_D3 = 3;
                        break;
                    case 2:
                        D_88104E90->unk_D1 = 2;
                        D_88104E90->unk_D2 = 3;
                        D_88104E90->unk_D3 = 0;
                        break;
                }
            }
            if (D_88104E90->unk_D1 == 2) {
                D_88104E90->unk_D2 -= 1;
                if (D_88104E90->unk_D2 == 1) {
                    Audio_PlayCue(330);
                } else if (D_88104E90->unk_D2 <= 0) {
                    D_88104E90->unk_D1 = 0;
                    D_88104E90->unk_D2 = 0;
                }
            }
            if (D_88104E90->unk_D1 == 0) {
                if (func_88102F60() != 0) {
                    Audio_PlayCue(17);
                    func_881030BC();
                    D_88104E90->unk_D3 = -1;
                } else {
                    D_88104E90->unk_D1 = 1;
                    Audio_PlayCue(5);
                    D_88104E90->unk_D3 = 2;
                    switch (GbTower_PollPortState(D_88006868)) {
                        case 1:
                            D_88104E90->unk_D3 = 1;
                            break;
                        case 3:
                            D_88104E90->unk_D3 = 3;
                            break;
                    }
                }
            }
        } else {
            D_88104E90->unk_D0 += 1;
        }
    } else if (D_88104E90->unk_C8 != 0) {
        if (D_80087200->buttonsPressed & 0xCF00) {
            Audio_PlayCue(330);
            D_88104E90->unk_C8 = 0;
            D_88104E90->unk_D0 = 1;
        }
    } else {
        if (D_80087200->buttonsPressed & B_BUTTON) {
            Audio_PlayCue(3);
            func_881030BC();
        } else if (D_80087200->buttonsPressed & A_BUTTON) {
            Audio_PlayCue(333);
            D_88104E90->unk_C8 = 1;
        } else {
            func_88002720((u8 *)D_88104E90 + 0x2C, D_88104E90->unk_10,
                          (u8 *)D_88104E90 + 0x30);
        }
    }
    D_8800EF40 = D_88104E90->unk_D3;
    if (D_88104E90->unk_D3 != -1) {
        D_8800EF41 = D_88006868;
    }
}
/* mkdraft:func_881030F4 end */


extern s32 Font_DrawString(s32, s32, s32, void *, s32);
extern void func_88002820(s32, s32, s32, s32, s32, s32, void *);

void func_881033FC(void) {
    typedef struct {
        u8 padC8[0xC8];
        s32 c8;
        u8 padCC[4];
        u8 d0;
    } State;
    typedef struct {
        u8 padB8[0xB8];
        s32 entries[0x10];
    } TableState;
    struct { u8 pad[8]; u8 data[0x100]; } sp38;
    s32 sp34;

    Font_ResetDrawState();
    Font_SetActive(8, 1);
    if (((State *)D_88104E90)->d0 != 0) {
        Font_DrawAlignedText(0x13F, 0xCB, 1, (s32)Text_GetString(0x1E, 0x1B));
        Font_EndDraw();
        return;
    }
    if (((State *)D_88104E90)->c8 != 0) {
        sp34 = (Text_CountLines((s32)Text_GetString(0x1E, 0x14)) * 0x1A) - 6;
        Font_SetLineHeight(0x1A);
        func_8004C54C(0x2A, (s32)Item_GetName(D_88104E90->unk_C7));
        func_8004C54C(0x4A, ((TableState *)D_88104E90)->entries[D_88104E90->unk_2C]);
        Font_DrawAlignedText(0x13F, 0xD5 - (sp34 >> 1), 1,
                       (s32)Text_FormatString(sp38.data, 0x100, 0x1E, 0x14));
        Font_EndDraw();
        return;
    }
    Font_DrawString(D_8800687C, 0x65, 0x9D, (u8 *)D_88104E90 + 0x38, 1);
    func_88002820(0x8B, 0xC5, 0,
                   D_88104E90->unk_0C,
                   D_88104E90->unk_10,
                   D_88104E90->unk_1A,
                   (u8 *)D_88104E90 + 0x30);
    Font_EndDraw();
    Ui_DrawAnimatedTextureMarker(0x65,
                   (s16)(D_88104E90->unk_2C * 0x1A + 0xC5));
}




extern u8 func_88A01074(u8, u8, s32);
extern u8 *func_88002AA8(u8 *, s32, u8 **, u16, s32, s16, s16, s16, s16, s16, s16, s32, s16, void *);
extern u8 func_88004804(s32, s32, s16, s16, s32, s32, u8, u8, u8, s32 *, s32 *, s32 *, s32 *, u8, u8);

s32 func_881035C0(u8 arg0) {
    u32 i;
    s16 selected = 0;
    u8 slot;
    unk_func_881035C0 mask = *(unk_func_881035C0 *)D_88006020;
    u8 *node;

    D_88104E90 = Util_Malloc(212);
    *((u8 *)D_88104E90 + 199) = arg0;
    func_8004C54C(42, (s32)Item_GetName(arg0));
    Text_FormatString((u8 *)D_88104E90 + 56, 64, 30, 16);
    D_88104E90->unk_B8 = Text_GetString(30, 17);
    func_8004C54C(21, (s32)D_8800686D);
    D_88104E90->unk_BC = Text_FormatString((u8 *)D_88104E90 + 120, 64, 30, 18);
    D_88104E90->unk_C0 = Text_GetString(30, 19);
    mask.flags = (u8 *)D_88104E90 + 196;
    _bzero(mask.flags, 3);
    for (i = 0; i < 3; i++) {
        if (func_88A01074(arg0, 1, i) == 0) {
            mask.enabled = 1;
            mask.flags[i] = 1;
            if (i == selected) {
                selected++;
                if (selected == 3) {
                    return 0;
                }
            }
        }
    }
    func_88002AA8((u8 *)D_88104E90 + 4, 0, (u8 **)((u8 *)D_88104E90 + 184), 3,
                  8, 1, 6, 0, 0, 0, 0, 0, selected, &mask);
    slot = func_88004804(0, 3, 80, 140, 0, 3, 255, 255, 255,
                         (s32 *)func_881030F4, (s32 *)func_881033FC,
                         (s32 *)func_88103058, (s32 *)func_88103080, 0, 0);
    node = (u8 *)D_8800ED50 + slot * 76;
    *(u8 **)D_88104E90 = node;
    *(s16 *)(*(u8 **)D_88104E90 + 16) = 479;
    *(s16 *)(*(u8 **)D_88104E90 + 18) = 146;
    D_880068B4 = 0;
    D_88104E90->unk_C8 = 0;
    D_88104E90->unk_CC = 1;
    *((u8 *)D_88104E90 + 208) = 0;
    *((s8 *)D_88104E90 + 209) = 0;
    *((s8 *)D_88104E90 + 210) = 0;
    *((s8 *)D_88104E90 + 211) = -1;
    return 1;
}
