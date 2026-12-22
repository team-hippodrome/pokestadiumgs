#include "global.h"
#include "controller.h"
#include "fragment20.h"
#include "47580.h"
#include "4AC10.h"
#include "8470.h"


s32 D_82615330 = 0;
void func_826005F0(s32 arg0) {
    D_82615330 = arg0;
}

extern s32 Text_GetString(s32, s32);
// IDO copies the two initialized colors from anonymous .data templates (D_82615334, D_82615338).
void func_826005FC(void) {
    s32 i;
    Color_RGB8 top = { 0, 0, 30 };
    Color_RGB8 bottom = { 0, 0, 150 };
    u8 *entry;
    s32 highlighted;

    Ui_DrawGradientPanel(100, 120, 320, 280, (s32)&top, (s32)&bottom);
    Font_ResetDrawState();
    Font_SetActive(8, 0);
    Font_SetEnvColor(255, 255, 255, 255);
    if (*(u16 *)(*(u8 **)D_82615330 + 8) != 0x500) {
        for (i = 0; i < *(s16 *)((u8 *)D_82615330 + 0x14); i++) {
            entry = ((s16 *)((u8 *)D_82615330 + 0x18))[i] * 0x98 + *(u8 **)((u8 *)D_82615330 + 0xC) + 4;
            highlighted = 0;
            if (i == *(s16 *)((u8 *)D_82615330 + 0x16)) {
                highlighted = 1;
            }
            if (!highlighted) {
                Font_SetEnvColor(255, 255, 255, 255);
            } else {
                Font_SetEnvColor(255, 255, 0, 255);
            }
            Font_Printf(120, i * 20 + 220, D_826157D0, Text_GetString(0x29, entry[0] - 1), Text_GetString(0x2A, entry[1] - 1));
        }
    } else {
        Font_Printf(120, 220, D_826157D8, *(s32 *)((u8 *)D_82615330 + 0x98));
    }
    Font_EndDraw();
}

extern void func_82602710(s32);
extern void func_826042A0();
s32 D_8261533C = 1;
void func_826007E4(void) {
    BgStage_DrawFrame();
    func_82602710(D_82615330);
    func_826042A0();
    if (D_8261533C != 0) {
        func_826005FC();
    }
    BgStage_AdvanceFrame();
}

/* D_82615330 is declared s32 earlier in this file; the (u8 *)D_82615330 casts
 * load that value and dereference it as the stage-state pointer. */


s32 func_82600838(s32 arg0) {
    s32 var_a2;
    ControllerState *var_v1;
    /* FAKE: exists only so the three `*base` reads constant-propagate to ugen's
     * `lw $r, D_80087200` macro form (as1: lui %hi + lw %lo with base=dest in
     * v1) instead of routing through the live la of the bare reads; removing it
     * re-joins those loads to the a3 la web and loses the reload pairs. */
    ControllerState **base;

    base = &D_80087200;
    var_a2 = arg0;
    switch (arg0) {
    case 0:
        if (StageContext_GetFadeMode() == 0) {
            var_a2 = 1;
        }
        break;
    case 1:
        if (*(u16 *)((u8 *)*(void **)D_82615330 + 8) != 0x500) {
            if (D_80087200->buttonsRepeat & 0x800) {
                *(s16 *)((u8 *)D_82615330 + 0x16) = *(s16 *)((u8 *)D_82615330 + 0x16) - 1;
                if (*(s16 *)((u8 *)D_82615330 + 0x16) < 0) {
                    *(s16 *)((u8 *)D_82615330 + 0x16) = *(s16 *)((u8 *)D_82615330 + 0x14) - 1;
                }
            }
            if (D_80087200->buttonsRepeat & 0x400) {
                *(s16 *)((u8 *)D_82615330 + 0x16) = *(s16 *)((u8 *)D_82615330 + 0x16) + 1;
                if (*(s16 *)((u8 *)D_82615330 + 0x16) >= *(s16 *)((u8 *)D_82615330 + 0x14)) {
                    *(s16 *)((u8 *)D_82615330 + 0x16) = 0;
                }
            }
            var_v1 = *base;
        } else {
            var_v1 = D_80087200;
            if (var_v1->buttonsRepeat & 0x800) {
                *(s32 *)((u8 *)D_82615330 + 0x98) = *(s32 *)((u8 *)D_82615330 + 0x98) + 1;
                var_v1 = *base;
            }
            if (var_v1->buttonsRepeat & 0x400) {
                *(s32 *)((u8 *)D_82615330 + 0x98) = *(s32 *)((u8 *)D_82615330 + 0x98) - 1;
                var_v1 = *base;
            }
        }
        if (var_v1->buttonsPressed & 0x8000) {
            var_a2 = 3;
        }
        break;
    }
    return var_a2;
}
void func_826009A0(void) {
    s32 temp_v0;
    s32 var_s0;

    var_s0 = 0;
    StageLoader_RunFrames(2);
    StageFade_StartFromOpaque(5);
    do {
        Game_ReadInputs();
        func_82604170();
        func_826007E4();
        temp_v0 = func_82600838(var_s0);
        var_s0 = temp_v0;
    } while (temp_v0 != 3);
    if (*(s16 *)((u8 *)D_82615330 + 0x16) != *(s16 *)(*(u8 **)D_82615330 + 0x88)) {
        *(s16 *)(*(u8 **)D_82615330 + 0x88) = *(s16 *)((u8 *)D_82615330 + 0x16);
        *(*(u8 **)D_82615330 + 0xE) = 0;
    }
}
