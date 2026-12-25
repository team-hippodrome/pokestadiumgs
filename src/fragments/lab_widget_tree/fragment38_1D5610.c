#include "global.h"
#include "controller.h"
#include "fragment38.h"
#include "269B0.h"
#include "3280.h"
#include "36220.h"
#include "36300.h"
#include "3E40.h"
#include "3EA20.h"
#include "4420.h"
#include "44E70.h"
#include "47580.h"
#include "4C2E0.h"
#include "4CC20.h"
#include "585D0.h"
#include "615D0.h"
#include "C180.h"
#include "audio_cue_dispatch.h"
#include "dp_intro.h"
#include "fragment30_globals.h"

u8 *fragment38_main(void) {
    return ((u8 *)D_88904190) + 0x6C;
}

extern s32 func_8004C4B0(s32);
extern void func_88004FF0(s32);
extern ModelPreviewState *ModelPreview_Create(void *,s32,s32);
extern s32 ModelPreview_SetBackgroundCallback(u8 *,s32);
extern void func_88005714(void *);

void LabPC_InitEvolutionView(void) {
    main_pool_push_state(0x45564F56);
    D_88904190 = Util_Malloc(348);
    func_8004C4B0(69);
    ResourceManager_LoadTextureFile(53);
    func_88004FF0(58);
    D_88904190->unk_150 = (s16)(u32)(((f32)Display_GetRefreshRate() * 20.0f) / 2);
    D_88904190->unk_152 = (s16)(u32)(((f32)Display_GetRefreshRate() * 2.0f) / 2);
    D_88904190->unk_154 = (s16)(u32)(((f32)Display_GetRefreshRate() * 10.0f) / 2);
    D_88904190->unk_156 = (s16)(u32)(((f32)Display_GetRefreshRate() * 2.0f) / 2);
    D_88904190->unk_158 = (s16)(u32)(((f32)Display_GetRefreshRate() * 2.0f) / 2);
    D_88904190->unk_15A = (s32)((245760.0f / (f32)Display_GetRefreshRate()) + (0.0f < 245760.0f / (f32)Display_GetRefreshRate() ? 0.5f : -0.5f));
    D_88904190->unk_60 = ModelPreview_Create(D_80128C64, 208, 141);
    *(u16 *)D_88904190->unk_60 &= 0xFFFD;
    ModelPreview_SetBackgroundCallback(((u8 *)D_88904190->unk_60), (s32)func_88005714);
}

void func_88900494(void) {
    Util_Free(D_88904190);
    main_pool_pop_state(0x45564F56);
}

extern s32 func_880007B0(s32);
s32 func_889004C4(void) {
    s32 result;
    s32 zero;

    result = 0;
    if (D_88904190->unk_11C != 0) {
        zero = 0;
        result = zero;
        if (func_880007B0(((s32)D_88904190->unk_68)) != 0) {
            if (D_88904190->unk_13C >= 0xA6) {
                result = 1;
            }
        }
    }
    return result;
}

s32 func_88900528(s32 arg0) {
    s32 result = 0;

    switch (arg0) {
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
            result = 1;
            break;
    }
    return result;
}

void func_8890055C(void) {
    D_88904190->unk_120 = 0;
    D_88904190->unk_124 = 1;
    D_88904190->unk_13E = (s16)(u32)((f32)Display_GetRefreshRate() / 2);
}

void func_88900638(void) {
    D_88904190->unk_120 = 0;
    if ((func_88902B70(((u8 *)D_88904190->unk_68)) != 4) &&
        (func_889004C4() == 0)) {
        D_88904190->unk_124 = 6;
    } else {
        D_88904190->unk_124 = 7;
    }
    D_88904190->unk_13E =
        (s16)(u32)((f32)Display_GetRefreshRate() / 2);
}

void func_88900754(void) {
    unk_D_88904190 *ptr = D_88904190;
    if (((u32)ptr->unk_44) != 0) {
        *(s32 *)(((u8 *)ptr->unk_48) + 0x2C) = 1;
    }
}

extern void Input_SetRepeatController(void *arg0);
void func_8890077C(void) {
    Input_SetRepeatController(D_80087200);
}

extern void func_88002720(s16 *,u16,void *);
extern void func_88004990(u8, s32);

void LabPC_HandleChoiceInput(void) {
    LabPCTextList *list = (LabPCTextList *)(((u8 *)D_88904190) + 8);
    s32 special_sound;

    if (((D_80087200->buttonsPressed) & 0x8000) && list->selected == 0) {
        special_sound = 0;
        switch (D_88904190->unk_120) {
        case 9:
            if (func_889004C4() != 0) {
                D_88904190->unk_124 = 12;
                *(s32 *)(((u8 *)D_88904190->unk_04) + 32) = 0;
                LabPC_OpenChoiceWindow(0);
            } else {
                D_88904190->unk_124 = 13;
                func_88004990((((u8 *)D_88904190->unk_04))[0], 0);
                func_88900DB4();
            }
            break;
        case 11:
            special_sound = 1;
            D_88904190->unk_124 = 10;
            func_88004990((((u8 *)D_88904190->unk_04))[0], 0);
            break;
        case 12:
            if (func_88902B70(((u8 *)D_88904190->unk_68)) == 4) {
                D_88904190->unk_124 = 13;
                func_88004990((((u8 *)D_88904190->unk_04))[0], 0);
                func_88900DB4();
            } else {
                D_88904190->unk_124 = 6;
                func_88004990((((u8 *)D_88904190->unk_04))[0], 0);
            }
            break;
        case 14:
            D_88904190->unk_124 = 6;
            func_88004990((((u8 *)D_88904190->unk_04))[0], 0);
            func_88004990((((u8 *)D_88904190->unk_48))[0], 0);
            break;
        }
        D_88904190->unk_120 = 0;
        D_88904190->unk_13E = D_8800EF18;
        if (special_sound != 0) {
            Audio_PlayCue(334);
        } else {
            Audio_PlayCue(D_88904190->unk_148);
        }
    } else if ((D_80087200->buttonsPressed) & 0xC000) {
        Audio_PlayCue(D_88904190->unk_14C);
        switch (D_88904190->unk_120) {
        case 9:
            D_88904190->unk_124 = 11;
            *(s32 *)(((u8 *)D_88904190->unk_04) + 32) = 0;
            LabPC_OpenChoiceWindow(0);
            break;
        case 11:
            D_88904190->unk_124 = 7;
            func_88004990((((u8 *)D_88904190->unk_04))[0], 0);
            break;
        case 12:
            if (func_88902B70(((u8 *)D_88904190->unk_68)) == 4) {
                D_88904190->unk_124 = 11;
                *(s32 *)(((u8 *)D_88904190->unk_04) + 32) = 0;
                LabPC_OpenChoiceWindow(0);
            } else {
                D_88904190->unk_124 = 10;
                func_88004990((((u8 *)D_88904190->unk_04))[0], 0);
            }
            break;
        case 14:
            D_88904190->unk_124 = 13;
            func_88004990((((u8 *)D_88904190->unk_04))[0], 0);
            D_88904190->unk_44 = 1;
            break;
        }
        D_88904190->unk_120 = 0;
        D_88904190->unk_13E = D_8800EF18;
    } else {
        func_88002720(&list->selected, list->count, &list->mask);
    }
}

extern void func_889033FC(void *arg0, void *arg1);
void func_88900ADC(void) {
    func_889033FC(D_88904190->unk_04, ((u8 *)D_88904190) + 8);
}

typedef struct LabPCChoiceDialog LabPCChoiceDialog;
extern void LabPC_InitTwoChoiceDialog(LabPCChoiceDialog *);
extern u8 func_88004804(s32,s32,s16,s16,s32,s32,u8,u8,u8,
                         s32 *,s32 *,s32 *,s32 *,u8,u8);


void LabPC_OpenChoiceWindow(s32 mode) {
    u8 slot;
    s16 x;
    s16 y;
    s32 style;

    switch (mode) {
    case 0:
        x = D_88904190->unk_12D + 528;
        y = D_88904190->unk_12E + 442;
        style = 8;
        break;
    case 1:
        x = D_88904190->unk_12D + 528;
        y = D_88904190->unk_12E + 345;
        style = 2;
        break;
    }
    LabPC_InitTwoChoiceDialog((LabPCChoiceDialog *)(((u8 *)D_88904190) + 4));
    slot = func_88004804(
        (s32)(((u8 *)D_88904190) + 8), 0, x, y, style, 1,
        D_88904190->unk_129, D_88904190->unk_12A, D_88904190->unk_12B,
        (s32 *)LabPC_HandleChoiceInput, (s32 *)func_88900ADC, (s32 *)func_8890077C, (s32 *)func_88900754, 1, 2);
    D_88904190->unk_04 = (u8 *)D_8800ED50 + slot * 76;
    D_88904190->unk_12C = 3;
}

void func_88900C54(void) {
    Input_SetRepeatController(D_80087200);
}




void LabPC_HandleMovePaneInput(void) {
    LabPCControllerMovePane *pane = (LabPCControllerMovePane *)(((u8 *)D_88904190) + 72);
    u32 pressed = D_80087200->buttonsPressed;

    if (pressed & 0x8000) {
        Audio_PlayCue(D_88904190->unk_148);
        *(s32 *)(pane->window + 44) = 0;
        D_889041A0 = pane->selected;
        D_88904190->unk_120 = 0;
        D_88904190->unk_124 = 14;
        D_88904190->unk_13E = D_8800EF18;
        LabPC_OpenChoiceWindow(1);
    } else if (pressed & 0x4000) {
        Audio_PlayCue(D_88904190->unk_14C);
        func_88004990(pane->window[0], 0);
        D_88904190->unk_120 = 0;
        D_88904190->unk_124 = 11;
        D_88904190->unk_13E = D_8800EF18;
        LabPC_OpenChoiceWindow(0);
    } else {
        func_88002720(&pane->selected, pane->count, D_88006020);
    }
}

extern void func_889035FC(void *arg0);
void func_88900D8C(void) {
    func_889035FC(((u8 *)D_88904190) + 0x48);
}

extern void func_889035A0(void *, u8 *, s16, s16);


void func_88900DB4(void) {
    s32 result;

    func_889035A0(((u8 *)D_88904190) + 0x48, ((u8 *)D_88904190->unk_68),
                  D_88904190->unk_12D, D_88904190->unk_12E);
    result = func_88004804(
        0, 3,
        (s16)(D_88904190->unk_12D + 0x153),
        (s16)(D_88904190->unk_12E + 0x98),
        0, 1,
        D_88904190->unk_129,
        D_88904190->unk_12A,
        D_88904190->unk_12B,
        (s32 *)LabPC_HandleMovePaneInput, (s32 *)func_88900D8C, (s32 *)func_88900C54, (s32 *)&D_88000E4C, 1, 1);
    D_88904190->unk_48 = (u8 *)D_8800ED50 + result * 0x4C;
    *(s16 *)(((u8 *)D_88904190->unk_48) + 0x10) = 0xBE;
    *(s16 *)(((u8 *)D_88904190->unk_48) + 0x12) = 0xC5;
    D_88904190->unk_12C = 3;
}

extern void func_8002602C(void);

void func_88900EE4(void) {
    Audio_PlayCue(D_88904190->unk_148);
    func_8002602C();
    func_88004990(*(u8 *)(((u8 *)D_88904190->unk_00)), 0);
    *(s32 *)(((u8 *)D_88904190->unk_00) + 0x34) = 1;
    ((void (*)(void))(u32)D_88904190->unk_130)();
}

extern void func_80060F68(s8 *, s8 *);

extern u8 func_880032C4(void);

extern void Audio_PlayMusic(s32);

extern void Audio_FadeOutMusic(s32);

extern void func_88902BE0(u8 *, u8);

extern s32 ModelAnim_SetResourceAnimation(void *, void *, s32);

extern void ModelPreview_SetPokemon(void *, void *);

void func_88900F54(void) {
    enum { ready_status = 1 };
    u16 old_hp;
    s8 name[64];
    u16 ready;
    if (*(u8 *)(((u8 *)D_88904190) + 300) != 0 && ready_status == func_880032C4()) {
        *(u8 *)(((u8 *)D_88904190) + 300) -= 1;
        if (*(u8 *)(((u8 *)D_88904190) + 300) == 0) *(s32 *)(*(u8 * *)(((u8 *)D_88904190) + 0) + 52) = 0;
        return;
    }
    switch (*(s32 *)(((u8 *)D_88904190) + 288)) {
    case 0:
        *(s16 *)(((u8 *)D_88904190) + 318) -= *(s8 *)(((u8 *)D_88904190) + 320);
        if (*(s16 *)(((u8 *)D_88904190) + 318) <= 0) {
            *(s32 *)(((u8 *)D_88904190) + 288) = *(s32 *)(((u8 *)D_88904190) + 292);
            switch (*(s32 *)(((u8 *)D_88904190) + 288)) {
            case 1:
                *(s16 *)(((u8 *)D_88904190) + 318) = *(s16 *)(((u8 *)D_88904190) + 336);
                *(s8 *)(((u8 *)D_88904190) + 320) = 1;
                Audio_PlayMusic(48);
                Audio_PlayCue(325);
                break;
            case 6:
                func_88902BE0(*(u8 * *)(((u8 *)D_88904190) + 104), *(u8 *)(((u8 *)D_88904190) + 316));
                Audio_PlayMusic(50);
                break;
            case 5:
                *(s16 *)(((u8 *)D_88904190) + 318) = (u32)(((f32)Display_GetRefreshRate() * 0.4f) / 2);
                Audio_PlayCue(148);
                break;
            }
        }
        break;
    case 1:
        *(s16 *)(((u8 *)D_88904190) + 318) -= *(s8 *)(((u8 *)D_88904190) + 320);
        *(s16 *)(((u8 *)D_88904190) + 322) = (*(s16 *)(((u8 *)D_88904190) + 336) - *(s16 *)(((u8 *)D_88904190) + 318)) * 240 / *(s16 *)(((u8 *)D_88904190) + 336);
        *(s16 *)(((u8 *)D_88904190) + 326) = 4096 - *(s16 *)(((u8 *)D_88904190) + 318) * 2816 / *(s16 *)(((u8 *)D_88904190) + 336);
        *(s16 *)(((u8 *)D_88904190) + 324) += *(s16 *)(((u8 *)D_88904190) + 346);
        if (*(s16 *)(((u8 *)D_88904190) + 336) - *(s16 *)(((u8 *)D_88904190) + 338) == *(s16 *)(((u8 *)D_88904190) + 318)) {
            *(s32 *)(((u8 *)D_88904190) + 288) = 2;
            *(s16 *)(((u8 *)D_88904190) + 318) = *(s16 *)(((u8 *)D_88904190) + 340);
        } else if (*(s16 *)(((u8 *)D_88904190) + 318) <= 0) {

            old_hp = *(u16 *)((*(u8 **)(((u8 *)D_88904190) + 104)) + 40);
            func_80060F68(name, Species_GetName((*(u8 **)(((u8 *)D_88904190) + 104))[0]));
            if (HAL_Strcmp((s8 *)(*(u8 * *)(((u8 *)D_88904190) + 104) + 52), name) == 0) {
                func_80060F68(name, Species_GetName(*(u8 *)(((u8 *)D_88904190) + 308)));
                HAL_Strcpy((s8 *)(*(u8 * *)(((u8 *)D_88904190) + 104) + 52), name);
            }
            (*(u8 **)(((u8 *)D_88904190) + 104))[0] = *(u8 *)(((u8 *)D_88904190) + 308);
            Pokemon_RecalcStats(*(u8 * *)(((u8 *)D_88904190) + 104));

            *(u16 *)((*(u8 **)(((u8 *)D_88904190) + 104)) + 38) = *(u16 *)((*(u8 **)(((u8 *)D_88904190) + 104)) + 40) + *(u16 *)((*(u8 **)(((u8 *)D_88904190) + 104)) + 38) - old_hp;
            *(u8 *)(((u8 *)D_88904190) + 308) = 0;
            *(u8 *)(((u8 *)D_88904190) + 316) = func_88902E4C((u32 *)(((u8 *)D_88904190) + 312), *(u8 * *)(((u8 *)D_88904190) + 104), *(s8 *)(((u8 *)D_88904190) + 282));
            if (*(u8 *)(((u8 *)D_88904190) + 316) != 0) LabPC_FormatColoredMoveName((char *)D_88904190 + 154, *(u8 *)(((u8 *)D_88904190) + 316));
            if (*(s32 *)(((u8 *)D_88904190) + 92) == 0) {

                switch ((*(u8 **)(((u8 *)D_88904190) + 104))[0]) {
                case 186: case 199: case 208: case 212: case 230: case 233:
                    (*(u8 **)(((u8 *)D_88904190) + 104))[1] = 0;
                    break;
                }
            }
            while (Display_IsFrameReady() == 0) {}
            ModelPreview_SetPokemon(*(u8 * *)(((u8 *)D_88904190) + 96), *(u8 * *)(((u8 *)D_88904190) + 104));

            ModelAnim_SetResourceAnimation(*(void **)((*(u8 **)(((u8 *)D_88904190) + 96)) + 20), *(void **)((*(u8 **)(((u8 *)D_88904190) + 96)) + 28), *(s8 *)(((u8 *)D_88904190) + 309));
            *(s32 *)(*(u8 **)(*(u8 * *)(((u8 *)D_88904190) + 96) + 28) + 76) = 0;
            *(u16 *)*(u8 * *)(((u8 *)D_88904190) + 96) &= 0xFFFB;
            *(s32 *)(((u8 *)D_88904190) + 288) = 3;
            *(s16 *)(((u8 *)D_88904190) + 318) = *(s16 *)(((u8 *)D_88904190) + 342);
            *(s8 *)(((u8 *)D_88904190) + 320) = 1;
            *(u8 *)(((u8 *)D_88904190) + 296) |= 4;
        } else if (*(s16 *)(((u8 *)D_88904190) + 318) >= *(s16 *)(((u8 *)D_88904190) + 336)) {
            *(s32 *)(((u8 *)D_88904190) + 288) = 4;
            *(s16 *)(((u8 *)D_88904190) + 318) = *(s16 *)(((u8 *)D_88904190) + 344);
            *(s8 *)(((u8 *)D_88904190) + 320) = 1;
            *(s16 *)(((u8 *)D_88904190) + 322) = 0;
            *(s16 *)(((u8 *)D_88904190) + 324) = 0;
            *(s16 *)(((u8 *)D_88904190) + 326) = 0;
        }
        break;
    case 2:
        *(s16 *)(((u8 *)D_88904190) + 324) += *(s16 *)(((u8 *)D_88904190) + 346);
        if ((*(u8 *)(((u8 *)D_88904190) + 296) & 1) && (D_80087200->buttonsPressed & 0x4000)) {
            *(s32 *)(((u8 *)D_88904190) + 288) = 1;
            *(s16 *)(((u8 *)D_88904190) + 318) = *(s16 *)(((u8 *)D_88904190) + 336) - *(s16 *)(((u8 *)D_88904190) + 338);
            *(s8 *)(((u8 *)D_88904190) + 320) = -1;
            *(u8 *)(((u8 *)D_88904190) + 296) |= 2;
            Audio_PlayCue(335);
            Audio_FadeOutMusic(30);
        } else {
            *(s16 *)(((u8 *)D_88904190) + 318) -= *(s8 *)(((u8 *)D_88904190) + 320);
            if (*(s16 *)(((u8 *)D_88904190) + 318) <= 0 || (D_80087200->buttonsPressed & 0x8000)) {
                *(s32 *)(((u8 *)D_88904190) + 288) = 1;
                *(s16 *)(((u8 *)D_88904190) + 318) = *(s16 *)(((u8 *)D_88904190) + 336) - *(s16 *)(((u8 *)D_88904190) + 338);
                *(s8 *)(((u8 *)D_88904190) + 320) = *(s16 *)(((u8 *)D_88904190) + 318) / *(s16 *)(((u8 *)D_88904190) + 342);
            }
        }
        break;
    case 3:
        *(s16 *)(((u8 *)D_88904190) + 318) -= *(s8 *)(((u8 *)D_88904190) + 320);
        *(s16 *)(((u8 *)D_88904190) + 322) = 240 * *(s16 *)(((u8 *)D_88904190) + 318) / *(s16 *)(((u8 *)D_88904190) + 342);
        *(s16 *)(((u8 *)D_88904190) + 326) = 1280 - (*(s16 *)(((u8 *)D_88904190) + 318) * -2816) / *(s16 *)(((u8 *)D_88904190) + 342);
        *(s16 *)(((u8 *)D_88904190) + 324) += *(s16 *)(((u8 *)D_88904190) + 346);
        if (*(s16 *)(((u8 *)D_88904190) + 318) == 25) Audio_FadeOutMusic(30);
        else if (*(s16 *)(((u8 *)D_88904190) + 318) == 15) Audio_PlayGbCry((*(u8 **)(((u8 *)D_88904190) + 104))[0]);
        else if (*(s16 *)(((u8 *)D_88904190) + 318) <= 0) {
            *(s32 *)(((u8 *)D_88904190) + 288) = 4;
            *(s16 *)(((u8 *)D_88904190) + 318) = *(s16 *)(((u8 *)D_88904190) + 344);
            *(s8 *)(((u8 *)D_88904190) + 320) = 1;
            *(s16 *)(((u8 *)D_88904190) + 322) = 0;
            *(s16 *)(((u8 *)D_88904190) + 324) = 0;
            *(s16 *)(((u8 *)D_88904190) + 326) = 0;
            *(s32 *)(*(u8 **)(*(u8 * *)(((u8 *)D_88904190) + 96) + 28) + 76) = 65536;
            Audio_PlayMusic(49);
        }
        break;
    case 4:
        if ((*(u8 *)(((u8 *)D_88904190) + 296) & 4) && ModelAnim_IsFinished(*(void **)(*(u8 * *)(((u8 *)D_88904190) + 96) + 28))) {

            if (*(s8 *)(((u8 *)D_88904190) + 309) == *(s16 *)(*(u8 **)((*(u8 **)(((u8 *)D_88904190) + 96)) + 28) + 64)) {
                ModelAnim_SetResourceAnimation(*(void **)((*(u8 **)(((u8 *)D_88904190) + 96)) + 20), *(void **)((*(u8 **)(((u8 *)D_88904190) + 96)) + 28), 1);
                *(u16 *)*(u8 * *)(((u8 *)D_88904190) + 96) |= 4;
                *(u8 *)(((u8 *)D_88904190) + 296) |= 8;
                break;
            }
        }
        if (*(s16 *)(((u8 *)D_88904190) + 318) != 0) {
            *(s16 *)(((u8 *)D_88904190) + 318) -= *(s8 *)(((u8 *)D_88904190) + 320);
            if (*(s16 *)(((u8 *)D_88904190) + 318) < 0) *(s16 *)(((u8 *)D_88904190) + 318) = 0;
        } else {
            ready = 1;
            if (*(u8 *)(((u8 *)D_88904190) + 296) & 4) ready = (*(u8 *)(((u8 *)D_88904190) + 296) & 8) != 0;
            if (ready) {
                if ((*(u8 *)(((u8 *)D_88904190) + 296) & 4) && *(u8 *)(((u8 *)D_88904190) + 316)) {
                    if (D_80087200->buttonsPressed & 0x8000) {
                        Audio_PlayCue(*(s32 *)(((u8 *)D_88904190) + 328));
                        func_88900638();
                        Audio_PlayMusic(8);
                    }
                } else if (D_80087200->buttonsPressed & 0xC000) {
                    func_88900EE4();
                    Audio_PlayMusic(8);
                }
            }
        }
        break;
    case 5:
        if (*(s16 *)(((u8 *)D_88904190) + 318) != 0) *(s16 *)(((u8 *)D_88904190) + 318) -= 1;
        else if (D_80087200->buttonsPressed & 0xC000) func_88900EE4();
        break;
    case 6: case 10:
        if (D_80087200->buttonsPressed & 0x8000) {
            if (*(s32 *)(((u8 *)D_88904190) + 288) == 6) Audio_PlayMusic(8);
            *(u8 *)(((u8 *)D_88904190) + 316) = func_88902CF0(((u8 *)D_88904190) + 312, *(u8 * *)(((u8 *)D_88904190) + 104), *(s8 *)(((u8 *)D_88904190) + 282));
            if (*(u8 *)(((u8 *)D_88904190) + 316) != 0) {
                LabPC_FormatColoredMoveName((char *)D_88904190 + 154, *(u8 *)(((u8 *)D_88904190) + 316));
                *(s32 *)(((u8 *)D_88904190) + 288) = 0;
                if (func_88902B70(*(u8 * *)(((u8 *)D_88904190) + 104)) != 4 && func_889004C4() == 0) *(s32 *)(((u8 *)D_88904190) + 292) = 6;
                else *(s32 *)(((u8 *)D_88904190) + 292) = 7;
                *(s16 *)(((u8 *)D_88904190) + 318) = D_8800EF18;
                Audio_PlayCue(*(s32 *)(((u8 *)D_88904190) + 328));
            } else if (*(u8 *)(((u8 *)D_88904190) + 308) != 0) {
                Audio_PlayCue(*(s32 *)(((u8 *)D_88904190) + 328));
                func_8890055C();
            } else func_88900EE4();
        }
        break;
    case 7:
        if (D_80087200->buttonsPressed & 0x8000) {
            Audio_PlayCue(*(s32 *)(((u8 *)D_88904190) + 328));
            *(s32 *)(((u8 *)D_88904190) + 288) = 0;
            if (func_88902B70(*(u8 * *)(((u8 *)D_88904190) + 104)) == 4) *(s32 *)(((u8 *)D_88904190) + 292) = 8;
            else {
                *(s32 *)(((u8 *)D_88904190) + 292) = 12;
                LabPC_OpenChoiceWindow(0);
            }
            *(s16 *)(((u8 *)D_88904190) + 318) = D_8800EF18;
        }
        break;
    case 8:
        if (D_80087200->buttonsPressed & 0x8000) {
            Audio_PlayCue(*(s32 *)(((u8 *)D_88904190) + 328));
            *(s32 *)(((u8 *)D_88904190) + 288) = 0;
            *(s32 *)(((u8 *)D_88904190) + 292) = 9;
            *(s16 *)(((u8 *)D_88904190) + 318) = D_8800EF18;
            LabPC_OpenChoiceWindow(0);
        }
        break;
    }
}






extern s32 ModelPreview_Render(u8 *);
extern void BgStage_DrawFrame(void);
extern void func_88002C2C(s32, s32, s32);
extern s32 Texture_GetWidth(u8 *);
extern void func_88002CB8(s16, s16, s32, s32);
extern void func_88002EC0(s16, s16, s32, s32, s32);

extern void Font_DrawString(u8 *, s32, s32, void *, s32);
extern void Gfx_SetScissorRect(Gfx **, s16, s16, s32, s32);
extern void func_880015F4(s16, s16, s32, s32, s32, s32, s32, s32);

#define GW(a, b) { Gfx *g_ = D_800D0510++; ((u32 *)g_)[0] = (a); ((u32 *)g_)[1] = (b); }
#define PX(d) ((s16)(D_88904190->unk_12D + (d)))
#define PY(d) ((s16)(D_88904190->unk_12E + (d)))

void func_88901A24(void) {
    u32 i;
    u16 strId;
    u8 *tex;
    s16 y;
    u8 pct;
    s32 flag;

    flag = 0;
    if (((u8 *)D_88904190)[0x12C] != 0) {
        if (*(s32 *)(((u8 *)D_88904190) + 0x120) != 13 && *(s32 *)(((u8 *)D_88904190) + 0x120) != 14) {
            flag = 1;
        }
    }
    *(s32 *)(((u8 *)D_88904190) + 0x64) = ModelPreview_Render(*(u8 **)(((u8 *)D_88904190) + 0x60));
    BgStage_DrawFrame();
    GW(0xDE000000, (u32)D_80094E38);
    Texture_LoadBlock(D_8800ECC4);
    Texture_LoadMultiBlock(D_8800ECC0, 0x80, 1);
    func_88002C2C(((u8 *)D_88904190)[0x129], ((u8 *)D_88904190)[0x12A], ((u8 *)D_88904190)[0x12B]);
    if (flag != 0) {
        GfxRect_DrawTextured(PX(0xA4), PY(0x97), 0x16B, 0xA7, 0, 0, (s32)((1024.0f * (f32)Texture_GetWidth(D_8800ECC4)) / 363.0f + (0.0f < (((f32)Texture_GetWidth(D_8800ECC4) * 1024.0f) / 363.0f) ? 0.5f : -0.5f)), 0, 0);
    }
    if (*(s32 *)(((u8 *)D_88904190) + 0x120) == 12) {
        GW(0xE7000000, 0);
        GW(0xFB000000, 0xFFAA8CFF);
    }
    GfxRect_DrawTextured(PX(0xA4), PY(0x147), 0x16B, 0x72, 0, 0, (s32)((1024.0f * (f32)Texture_GetWidth(D_8800ECC4)) / 363.0f + (0.0f < (((f32)Texture_GetWidth(D_8800ECC4) * 1024.0f) / 363.0f) ? 0.5f : -0.5f)), 0, 0);
    GW(0xE7000000, 0);
    GW(0xE200001C, 0x0F0A7008);
    if (flag != 0) {
        if (*(s32 *)(((u8 *)D_88904190) + 0x120) == 12) {
            GW(0xFB000000, ((((u8 *)D_88904190)[0x12A] & 0xFF) << 16) | ((((u8 *)D_88904190)[0x12B] & 0xFF) << 8) | 0xFF | ((((u8 *)D_88904190)[0x129] & 0xFF) << 24));
        }
        func_88002CB8(PX(0x9F), PY(0x92), 0x178, 0xB4);
        if (*(s32 *)(((u8 *)D_88904190) + 0x120) == 12) {
            GW(0xE7000000, 0);
            GW(0xFB000000, 0xFFAA8CFF);
        }
    }
    func_88002CB8(PX(0x9F), PY(0x142), 0x178, 0x7F);
    if (flag != 0) {
        Texture_LoadMultiBlock(D_8800ECC8, 0x100, 2);
        GW(0xE7000000, 0);
        GW(0xFB000000, -1);
        func_88002EC0(PX(0xEE), PY(0xA1), 0xD6, 0x93, 3);
    }
    switch (*(s32 *)(((u8 *)D_88904190) + 0x120)) {
        case 6:
        case 7:
        case 8:
        case 10:
            GW(0xDE000000, (u32)D_80094E00);
            Texture_Draw(*(s8 *)(((u8 *)D_88904190) + 0x12D) + 0x1E9, *(s8 *)(((u8 *)D_88904190) + 0x12E) + 0x195, ResourceManager_GetTexture(0x35, D_88903E48[((u8 *)D_88904190)[0x13D]]), 0, 0x200000);
            ((u8 *)D_88904190)[0x13D]++;
            if (((u8 *)D_88904190)[0x13D] >= 0xCU) {
                ((u8 *)D_88904190)[0x13D] = 0;
            }
        break;
    }
    GW(0xDE000000, (u32)D_80094F50);
    if (*(s32 *)(((u8 *)D_88904190) + 0x120) != 0) {
        char buf[0x100];

        Font_ResetDrawState();
        Font_SetActive(8, 1);
        Font_SetLineHeight(0x1A);
        if (func_88900528(*(s32 *)(((u8 *)D_88904190) + 0x120)) != 0) {
            func_8004C54C(0x1A, *(u8 **)(((u8 *)D_88904190) + 0x68) + 0x34);
            switch (*(s32 *)(((u8 *)D_88904190) + 0x120)) {
                case 8:
                case 13:
                case 14:
                    break;
                default:
                    func_8004C54C(0x41, ((u8 *)D_88904190) + 0x9A);
                    break;
            }
        } else {
            func_8004C54C(0x1A, ((u8 *)D_88904190) + 0x6C);
        }
        switch (*(s32 *)(((u8 *)D_88904190) + 0x120)) {
            case 1:
            case 2:
            case 3:
                strId = 6;
                break;
            case 4:
                if (((u8 *)D_88904190)[0x128] & 2) {
                    strId = 7;
                } else {
                    func_8004C54C(0x22, Species_GetName(**(u8 **)(((u8 *)D_88904190) + 0x68)));
                    strId = 8;
                }
                break;
            case 5:
                if ((*(u8 **)(((u8 *)D_88904190) + 0x68))[0x1E] & 1) {
                    func_8004C54C(0x20, (*(u8 **)(((u8 *)D_88904190) + 0x68)) + 0x34);
                } else {
                    func_8004C54C(0x20, Species_GetName((*(u8 **)(((u8 *)D_88904190) + 0x68))[0]));
                }
                func_8004C54C(0x15, ((u8 *)D_88904190) + 0x8C);
                strId = 9;
                break;
            case 6: strId = 10; break;
            case 7: strId = 11; break;
            case 8: strId = 12; break;
            case 9: strId = 13; break;
            case 10: strId = 14; break;
            case 11: strId = 15; break;
            case 12: strId = 16; break;
            case 13: strId = 17; break;
            case 14: strId = 18; break;
        }
        Font_DrawString(D_8800687C, *(s8 *)(((u8 *)D_88904190) + 0x12D) + 0xAE, *(s8 *)(((u8 *)D_88904190) + 0x12E) + 0x14F,
                      Text_FormatString(buf, 0x100, 0x45, strId), 1);
        Font_EndDraw();
    }
    switch (*(s32 *)(((u8 *)D_88904190) + 0x120)) {
        case 1:
        case 2:
        case 3:
            GW(0xDE000000, (u32)D_88903E10);
            switch (*(s32 *)(((u8 *)D_88904190) + 0x120)) {
                case 1:
                    pct = ((*(s16 *)(((u8 *)D_88904190) + 0x150) - *(s16 *)(((u8 *)D_88904190) + 0x13E)) * 255) / *(s16 *)(((u8 *)D_88904190) + 0x150);
                    break;
                case 2:
                    pct = (*(s16 *)(((u8 *)D_88904190) + 0x152) * 255) / *(s16 *)(((u8 *)D_88904190) + 0x150);
                    break;
                case 3:
                    pct = (*(s16 *)(((u8 *)D_88904190) + 0x13E) * 255) / *(s16 *)(((u8 *)D_88904190) + 0x156);
                    break;
            }
            GW(0xFA000000 | (pct & 0xFF), -1);
            Gfx_SetScissorRect(&D_800D0510, PX(0xF1), PY(0xA4), 0xD0, 0x8D);
            tex = *(u8 **)(((u8 *)D_88904190) + 0x64);
            y = *(s8 *)(((u8 *)D_88904190) + 0x12E) + 0xA4;
            for (i = 0; i != 0x8D; y++, i++, tex += 0x1A0) {
                GW(0xFD100000, (u32)tex);
                GW(0xF5100000, 0x07080200);
                GW(0xE6000000, 0);
                GW(0xF3000000, 0x070CF028);
                GW(0xE7000000, 0);
                GW(0xF5106800, 0x00080200);
                GW(0xF2000000, 0x0033C000);
                GfxRect_DrawTextured(
                    *(s8 *)(((u8 *)D_88904190) + 0x12D) + (s32)(((f32)*(s16 *)(((u8 *)D_88904190) + 0x142) * D_80087E50[(u16)(*(s16 *)(((u8 *)D_88904190) + 0x146) * i + *(s16 *)(((u8 *)D_88904190) + 0x144)) >> 4]) + (0.0f < ((f32)*(s16 *)(((u8 *)D_88904190) + 0x142) * D_80087E50[(u16)(*(s16 *)(((u8 *)D_88904190) + 0x146) * i + *(s16 *)(((u8 *)D_88904190) + 0x144)) >> 4]) ? 0.5f : -0.5f)) + 0xF1,
                    y, 0xD0, 1, -0x10, -0x10, 0x400, 0x400, 0);
            }
            break;
        default:
            GW(0xDE000000, (u32)D_80094E00);
            switch (*(s32 *)(((u8 *)D_88904190) + 0x120)) {
                case 13:
                case 14:
                    Gfx_SetScissorRect(&D_800D0510, PX(0xF1), PY(0xA4), 0x62, 0x8D);
                    break;
            }
            func_880015F4(PX(0xF1), PY(0xA4), 0xD0, 0x8D, *(s32 *)(((u8 *)D_88904190) + 0x64), 0, 2, 0);
            break;
    }
    Gfx_SetScissorRect(&D_800D0510, 0, 0, 0x280, 0x1E0);
}

#undef GW
#undef PX
#undef PY

extern void *BinArchive_Open();

// Evolution dispatcher for the lab PC's evolution view (LabPC_OpenEvolutionView
// passes its kind/mode through). Mode 0 evolves by level through
// func_88903220, 1 through LabPC_FindLevelUpEvolution with the clock flag,
// 2/4/7 through the table lookups func_8890311C and func_889031EC, and
// 3/5/6 through the fire/water/leaf stone checks. The resulting species is
// stored at D_88904190->unk_134; when it is nonzero the function pushes the
// 'EXCL' main-pool state, opens the archive RomTable_GetArchiveAddress(0) returns, and
// copies byte 0x13B0 of the entry BinArchive_GetFile selects with species - 1
// into D_88904190[0x135] before popping the state again.
void func_88902624(s32 mode, u8 *pokemon, s8 level) {
    typedef struct { u8 bytes[0x136]; } ResourceRecord;
    u8 *record;

    switch (mode) {
        case 0:
            D_88904190->unk_134 = func_88903220(pokemon, level);
            break;
        case 1:
            D_88904190->unk_134 = LabPC_FindLevelUpEvolution(pokemon, 1);
            break;
        case 2:
            D_88904190->unk_134 = func_88903084(pokemon[0]);
            break;
        case 3:
            D_88904190->unk_134 = LabPC_FindFireStoneEvolution(pokemon[0]);
            break;
        case 4:
            D_88904190->unk_134 = func_8890311C(pokemon[0]);
            break;
        case 5:
            D_88904190->unk_134 = LabPC_FindWaterStoneEvolution(pokemon[0]);
            break;
        case 6:
            D_88904190->unk_134 = LabPC_FindLeafStoneEvolution(pokemon[0]);
            break;
        case 7:
            D_88904190->unk_134 = func_889031EC(pokemon[0]);
            break;
    }
    if (D_88904190->unk_134 != 0) {
        main_pool_push_state(0x4558434C);
        record = (ResourceRecord *)RomTable_GetArchiveAddress(0);
        record = (ResourceRecord *)BinArchive_Open(record, 0, 1, 1);
        ((u8 *)D_88904190)[0x135] = ((u8 *)BinArchive_GetFile(record, D_88904190->unk_134 - 1))[0x13B0];
        main_pool_pop_state(0x4558434C);
    }
}

extern void ModelPreview_SetPokemon(void *, void *);
extern u8 D_880068C0[];
extern void func_88005048(void);

u8 LabPC_OpenEvolutionView(s32 kind, u8 *pokemon, s8 slot, s32 context,
                         s32 *cb2, s32 *cb3, void (*done)(void), u8 delay) {
    ModelPreview_SetPokemon(D_88904190->unk_60, pokemon);
    Audio_InitializeBufferMemory(D_880068C0);
    if (kind == 0) {
        D_88904190->unk_12D = -26;
        D_88904190->unk_12E = -57;
        Color_SetRGB((Color_RGBA8 *)(((u8 *)D_88904190) + 297), 230, 255, 240);
        D_88904190->unk_148 = 2;
        D_88904190->unk_14C = 3;
    } else {
        D_88904190->unk_12D = US_JP(8, 0);
        D_88904190->unk_12E = 0;
        Color_SetRGB((Color_RGBA8 *)(((u8 *)D_88904190) + 297), 220, 220, 180);
        D_88904190->unk_148 = 71;
        D_88904190->unk_14C = 72;
    }
    D_88904190->unk_00 = (u8 *)D_8800ED50 + func_88004804(
        0, 3, (s16)(D_88904190->unk_12D + 159),
        (s16)(D_88904190->unk_12E + 146), 0, 2,
        D_88904190->unk_129, D_88904190->unk_12A, D_88904190->unk_12B,
        (s32 *)func_88900F54, (s32 *)func_88901A24, cb2, cb3, delay, 0) * 76;
    *(s16 *)(((u8 *)D_88904190->unk_00) + 16) = 376;
    *(s16 *)(((u8 *)D_88904190->unk_00) + 18) = 303;
    D_88904190->unk_5C = kind;
    D_88904190->unk_68 = pokemon;
    D_88904190->unk_11A = slot;
    D_88904190->unk_11C = context;
    *(void (**)(void))(((u8 *)D_88904190) + 304) = done;
    HAL_Strcpy((s8 *)(((u8 *)D_88904190) + 108), (s8 *)(pokemon + 52));
    GbSave_GetPlayerName(slot, (s32)(((u8 *)D_88904190) + 140));
    func_88902624(kind, pokemon, slot);
    D_88904190->unk_12C = 3;
    D_88904190->unk_128 = 0;
    if (kind == 1) {
        D_88904190->unk_128 |= 1;
        D_88904190->unk_13C = func_88902E4C((u32 *)(((u8 *)D_88904190) + 312), pokemon, slot);
    }
    if (kind == 1 && D_88904190->unk_13C != 0) {
        LabPC_FormatColoredMoveName((char *)(((u8 *)D_88904190) + 154), D_88904190->unk_13C);
        func_88900638();
    } else if (kind == 0 && D_88904190->unk_134 == 0) {
        D_88904190->unk_120 = 0;
        D_88904190->unk_124 = 5;
        D_88904190->unk_13E = (s16)(u32)((f32)Display_GetRefreshRate() / 2);
    } else {
        func_8890055C();
    }
    D_88904190->unk_13D = 0;
    *(u8 *)(((u8 *)D_88904190) + 320) = 1;
    D_88904190->unk_142 = 0;
    D_88904190->unk_144 = 0;
    D_88904190->unk_146 = 0;
    func_88005048();
    return D_88904190->unk_134;
}
