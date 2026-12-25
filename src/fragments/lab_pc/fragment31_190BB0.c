#include "global.h"
#include "controller.h"
#include "fragment31.h"
#include "3A00.h"
#include "47580.h"
#include "4CC20.h"
#include "517E0.h"
#include "641E0.h"
#include "74020.h"
#include "audio_cue_dispatch.h"
#include "dp_intro.h"
#include "fragments/lab_widget_tree/fragment38.h"
#include "fragments/pokemon_lab_support/fragment29.h"
#include "36300.h"
#include "fragment30_globals.h"
extern void _bzero(void *, s32);
extern void Gfx_SetScissorRect(Gfx **,s16,s16,s16,s16);
extern void *func_88A00938(void *);
extern s32 Font_DrawString(u8 *,s32,s32,const char *,s32);
extern void func_882027F0(void *,s16,s16,s16,s32,s32,s32);
extern s32 func_88203FB4(void);







extern void func_88002820(s16, s16, s8, u8 **, u16, s16, void *);


void func_8821D930(u8 *arg0) {
    u8 *entry = arg0 + 0x1C;

    gSPDisplayList(D_800D0510++, D_80094DE0);
    func_880008B0(*(s16 *)(arg0 + 0x14), *(s16 *)(arg0 + 0x16), *(s16 *)(arg0 + 0x18));
    Font_ResetDrawState();
    Font_SetLineHeight(0x14);
    Font_SetActive(*(u32 *)(arg0 + 0xC), *(s16 *)(arg0 + 0x10));
    Font_PrintfAligned(*(s16 *)arg0, *(s16 *)(arg0 + 2), *(u32 *)(arg0 + 4), (const char *)(*(u32 *)(arg0 + 8)));
    Font_SetActive(*(u32 *)(entry + 0x10), *(s16 *)(entry + 0x14));
    Font_SetEnvColor(0xFF, 0xFF, 0xFF, 0xFF);
    func_88002820(*(s16 *)entry, *(s16 *)(entry + 2), *(s8 *)(entry + 7), *(u8 **)(entry + 8),
                  *(u16 *)(entry + 0xC), *(s16 *)(entry + 0x16), entry + 0x2C);
    Font_EndDraw();
    func_880009A8(*(s32 *)(entry + 0x24) == 1, *(s16 *)entry,
                  26 * *(s16 *)(entry + 0x28) + *(s16 *)(entry + 2), *(s16 *)(entry + 0xE), 0x14, 6, 6);
}

u8 *func_8821DA70(s32 arg0) {
    switch (arg0) {
        case 0:
        case 1:
        case 2:
            return func_88216D54(arg0);
        case 3:
        case 4:
        case 5:
            return func_88213A3C(arg0);
    }
}

extern s32 GbSave_GetRecordCapacity(s32);


void func_8821DAC0(void *pool, u8 **arg1, u8 **arg2) {
    s16 count;
    u8 **p;
    s32 i;

    count = GbSave_GetRecordCapacity(0x22) + Save_GetRecordCapacity(0x12) * 2 + 0x72;
    *arg1 = mem_pool_alloc(pool, count * 4);
    *arg2 = mem_pool_alloc(pool, count * 4);
    p = arg1;
    for (i = 0; i < 2; i++) {
        func_88001C6C(p + 2, 1, 7, 0xD2, 23, 12,
                      (s32)(540.0f / Display_GetRefreshRate() + ((540.0f / Display_GetRefreshRate() > 0.0f) ? 0.5f : -0.5f)),
                      32, 32, 0xF0C, 70);
        p = arg2;
    }
}

extern s32 GbSave_GetRecordCapacity(s32);
void func_8821DC48(void *pool, u8 *arg1, u8 *arg2, u8 *arg3) {
    s16 count;
    u8 *entries[3];
    s32 i;

    count = GbSave_GetRecordCapacity(0x22) + Save_GetRecordCapacity(0x12) * 2 + 0x72;
    entries[0] = arg1;
    entries[1] = arg2;
    entries[2] = arg3;
    for (i = 0; i < 3; i++) {
        if (i == 0) {
            *(void **)entries[i] = mem_pool_alloc(pool, count * 4);
        } else {
            *(void **)entries[i] = mem_pool_alloc(pool, D_882345F0 * 4);
        }
        func_88001C6C(entries[i] + 8, 1, 7, 0xC7, 23, 12,
                      (s32)(540.0f / Display_GetRefreshRate() + ((540.0f / Display_GetRefreshRate() > 0.0f) ? 0.5f : -0.5f)),
                      32, 32, 0xF0C, 70);
    }
}

void func_8821DE04(void) {
    if (D_882347F0->unk_00 == 0) {
        func_8821E0BC();
        return;
    }
    D_882347F0->unk_04 = 1;
    D_882347F0->unk_08->unk_2C = 1;
}



// Menu update for the LabPC screen holding the record at D_882345F4. Each test asks
// func_88202158 for one action mask; a hit either stores a new mode (3 or 4) for
// func_8821EB00 or opens a LabPC message dialog anchored at the s16 pair at D_882347F0 + 0x6C
// and + 0x6E, whose two text buffers sit at +0x2C and +0x30 of the entry at D_882347F0 + 8.
// No matching action falls through to func_8821E73C(5).


void func_8821DE58(void) {
    u8 buffer[0x80];

    if (((*(u8 *)((u8 *)D_882345F4 + 0xA)) != 0) && ((*(u8 *)((u8 *)D_882345F4 + 0xB)) != 0) &&
        ((*(u8 *)((u8 *)D_882345F4 + 0xC)) != 0) && ((*(u8 *)((u8 *)D_882345F4 + 0xD)) != 0) &&
        (func_88202158(D_88234620, 2) != 0)) {
        D_882347F0->unk_04 = 3;
        func_8821EB00();
        return;
    }
    if (func_88202158(D_88234620, 0x200) != 0) {
        D_882347F0->unk_04 = 4;
        func_8821EB00();
        return;
    }
    if ((*(u8 *)((u8 *)D_882345F4 + 9) == 0x70) && (func_88202158(D_88234620, 0xFC00) != 0)) {
        LabPC_OpenMessageDialog(
            Text_GetString(0x25, 0x63), (s16)(D_882347F0->x + 0xAB),
            (s16)(D_882347F0->y + 0xA3), 4, 0xFF, 0xAA, 0x8C, 2, 2,
            (s32 *)((u8 *)D_882347F0->unk_08 + 0x2C),
            &D_882347F0->unk_08->unk_30, (s32 *)D_88000E4C, func_8821DE04);
        return;
    }
    if (((*(u8 *)((u8 *)D_882345F4 + 0x26) & 2) != 0) && (func_88202158(D_88234620, 0x1000) != 0)) {
        func_8004C54C(0x1A, (s32)((u8 *)D_882345F4 + 0x3C));
        LabPC_OpenMessageDialog(
            Text_FormatString(buffer, 0x80, 0x25, 0x65), (s16)(D_882347F0->x + 0xAB),
            (s16)(D_882347F0->y + 0xA3), 4, 0xFF, 0xAA, 0x8C, 2, 2,
            (s32 *)((u8 *)D_882347F0->unk_08 + 0x2C),
            &D_882347F0->unk_08->unk_30, (s32 *)D_88000E4C, func_8821DE04);
        return;
    }
    func_8821E73C(5);
}


void func_8821E0BC(void) {
    LabPCState *state;

    state = D_882347F0;
    D_88234620 = state->unk_0C->unk_00[state->unk_10->unk_08];
    if (state->unk_00 == 0) {
        state->unk_08->unk_2C = 0;
        D_882347F0->unk_04 = 2;
        D_882347F0->delay = 2;
    } else {
        func_8821DE58();
    }
}

extern void func_88216EFC(s32);


void func_8821E13C(s32 arg0) {
    D_880068B4 = 0;
    D_889041B8 = 2;
    if (arg0 == 0) {
        func_88216EFC(0);
    }
}

void func_8821E174(s32 arg0) {
    D_889041B4 = 0;
    D_882347F0->unk_08->unk_2C = 1;
    D_882347F0->unk_08->unk_30 = 1;
    D_882347F0->unk_08->unk_34 = 1;
    if (arg0 != 0) {
        func_8821DE58();
        return;
    }
    D_882347F0->unk_04 = 1;
    func_88001900();
}

void func_8821E1E4(void) {
    func_88004990(*(u8 *)D_882347F0->unk_08, 0);
    D_880068B8 = 1;
}

/* mkdraft:func_8821E21C begin */




void func_8821E21C(u8 arg0, s32 arg1) {
    s8 sp150[0x80];
    u8 sp50[0x100];

    func_8004C54C(0x1E, LabPC_FormatColoredMoveName(sp150, arg0));
    switch (arg1) {
    case 0:
        LabPC_OpenMessageDialog(Text_FormatString(sp50, 0x100, 0x25, 0x61), 0x24D, 0x118, 2, 0xFFU, 0xAAU, 0x8CU, 2U, 2U, &D_882347F0->unk_58.unk_00->unk_2C, &D_882347F0->unk_08->unk_30, (s32 *) D_88000E4C, D_88000E4C);
        return;
    case 1:
        func_8004C54C(0x1D, D_882345F4 + 0x3C);
        LabPC_OpenMessageDialog(Text_FormatString(sp50, 0x100, 0x25, 0x62), US_JP(0x17C, 0x178), 0x11F, 4, 0xDBU, 0xDCU, 0xB4U, 2U, 0U, &D_880068B4,&D_880068B8, (s32 *) func_88903B00, D_88000E4C);
        return;
    case 2:
        LabPC_OpenMessageDialog(Text_FormatString(sp50, 0x100, 0x25, 0x64), 0x1F6, 0xA1, 2, 0xFFU, 0xAAU, 0x8CU, 0U, 2U, NULL, &D_882347F0->unk_08->unk_30, (s32 *) D_88000E4C, D_88000E4C);
        return;
    case 3:
        LabPC_OpenMessageDialog(Text_FormatString(sp50, 0x100, 0x25, 0x64), 0x1FC, 0x1AC, 8, 0xFFU, 0xAAU, 0x8CU, 0U, 2U, NULL, &D_882347F0->unk_08->unk_30, (s32 *) D_88000E4C, D_88000E4C);
        return;
    }
}
/* mkdraft:func_8821E21C end */

extern void Input_SetRepeatController(void *);
void func_8821E490(void) {
    Input_SetRepeatController(D_80087200);
}

/* mkdraft:func_8821E4B4 begin */

extern void func_882033B0(void *, void *);


void func_8821E4B4(void) {
    s32 state;

    if (D_882347F0->unk_54) {
        state = D_882347F0->unk_04;
        switch (state) {
            case 5:
                func_8821DE04();
                break;
            case 6:
                D_882347F0->unk_04 = 3;
                D_882347F0->unk_58.unk_00->unk_2C = 1;
                break;
            case 7:
                D_882347F0->unk_04 = 4;
                D_882347F0->unk_58.unk_00->unk_2C = 1;
                break;
        }
    } else {
        state = D_882347F0->unk_04;
        if (state != 5 && state != 6) {
            if (state == 7) {
                func_882033B0((s32) D_882345F4, D_88234620);
                func_8821E21C(((u8 *) D_882345F4)[(s8) D_889041A0 + 0xA], 1);
            }
        } else if (func_88202158(D_88234620, 2) != 0) {
            LabPC_StartMoveFieldAnimation();
        } else if (func_88202158(D_88234620, 0xFC00) != 0) {
            D_8823474F = 3;
        } else {
            LabPC_StartStatChangeAnimation();
        }
    }
}
/* mkdraft:func_8821E4B4 end */

void func_8821E5F8(void) {
    void *temp_v0;
    u16 temp_a0;
    s16 temp_v1;
    s32 temp_v0_2;

    temp_a0 = D_80087200->buttonsPressed;
    temp_v0 = (u8 *)D_882347F0 + 0x18;
    if (!temp_v0) {
    }
    if (temp_a0 & 0x8000) {
        func_88004990(*(u8 *)D_882347F0->unk_14, 0);
        temp_v1 = *(s16 *)((u8 *)temp_v0 + 0x28);
        if (temp_v1 == 0) {
            Audio_PlayCue(0x5F);
            func_8821E1E4();
            temp_v0_2 = D_882347F0->unk_04;
            if ((temp_v0_2 == 6) || (temp_v0_2 == 7)) {
                func_88004990(*(u8 *)D_882347F0->unk_58.unk_00, 0);
            }
        } else if (temp_v1 == 1) {
            Audio_PlayCue(0x48);
            D_882347F0->unk_54 = 1;
        }
    } else {
        if (temp_a0 & 0x4000) {
            Audio_PlayCue(0x48);
            func_88004990(*(u8 *)D_882347F0->unk_14, 0);
            D_882347F0->unk_54 = 1;
            return;
        }
        func_88002720((u8 *)temp_v0 + 0x28,
                      *(u16 *)((u8 *)temp_v0 + 0xC),
                      (u8 *)temp_v0 + 0x2C);
    }
}

extern void func_889033FC(void *arg0, void *arg1);
void func_8821E710(void) {
    func_889033FC(D_882347F0->unk_14, D_882347F0->unk_18);
}

/* mkdraft:func_8821E73C begin */
extern void LabPC_InitTwoChoiceDialog(void *);
extern s32 func_88004804(s32,s32,s16,s16,s32,s32,s32,s32,s32, void (*)(void),void (*)(void),void (*)(void), void (*)(void),s32,s32);




s32 func_8821E73C(s32 arg0) {
    s32 result;
    s16 y;
    u8 button;

    D_882347F0->unk_04 = arg0;
    LabPC_InitTwoChoiceDialog(&D_882347F0->unk_14);
    if (arg0 == 5) {
        y = 0x83;
    } else {
        y = 0x162;
    }
    result = func_88004804(
        (s32)D_882347F0->unk_18,
        0,
        0x24D,
        y,
        2,
        1,
        0xDC,
        0xDC,
        0xB4,
        func_8821E5F8,
        func_8821E710,
        func_8821E490,
        func_8821E4B4,
        0,
        3
    );
    *(void **)(&D_882347F0->unk_14) =
        (void *)((result * 0x4C) + (s32)D_8800ED50);
    D_882347F0->unk_08->unk_2C = 0;
    if (arg0 == 5 || arg0 == 6) {
        button = func_88201FE0(D_88234620);
        if (*(u8 *)(*(s32 *)(*(s32 *)D_882345F4) + 8) != 2) goto done;
        if (!func_880007B0((u8 *)D_882345F4 + 8)) goto done;
        if (button < 0xA6) goto done;
        func_8821E21C(button, arg0 == 5 ? 2 : 3);
    }
done:
    ;
}
/* mkdraft:func_8821E73C end */

void func_8821E8C8(void) {
    Input_SetRepeatController(D_80087200);
}

void func_8821E8EC(void) {
    s32 state_mode;

    if ((D_882347F0->unk_68 != 0) &&
        ((state_mode = D_882347F0->unk_04, (state_mode == 3) || (state_mode == 4)))) {
        if (D_882347F0->unk_00 == 0) {
            func_8821E0BC();
            return;
        }
        D_882347F0->unk_04 = 1;
        D_882347F0->unk_08->unk_2C = 1;
    }
}


void func_8821E964(void) {
    u8 *record;
    record = (u8 *)D_882347F0 + 0x58;

    if (D_80087200->buttonsPressed & A_BUTTON) {
        *(s32 *)(*(u8 **)record + 0x2C) = 0;
        D_889041A0 = *(s16 *)(record + 0xC);
        if (D_882347F0->unk_04 == 3) {
            Audio_PlayCue(71);
            func_8821E73C(6);
        } else if (D_882347F0->unk_04 == 4) {
#ifdef VERSION_JP
            if (((*(s16 *)(record + 0xC) + *(u8 **)(record + 0x8))[0x18] & 0xC0) >> 6 == 3) {
#else
            if (((*(s16 *)(record + 0xC) + *(u8 **)(record + 0x8))[0x18] & 0xC0) >> 6 == 3 ||
                (*(s16 *)(record + 0xC) + *(u8 **)(record + 0x8))[2] == 166) {
#endif
                Audio_PlayCue(73);
                func_8821E21C((*(s16 *)(record + 0xC) + *(u8 **)(record + 0x8))[2], 0);
            } else if ((*(s16 *)(record + 0xC) + *(u8 **)(record + 0x8))[2] == 252) {
                Audio_PlayCue(73);
                *(s32 *)(*(u8 **)record + 0x2C) = 1;
            } else {
                Audio_PlayCue(71);
                func_8821E73C(7);
            }
        }
    } else if (D_80087200->buttonsPressed & B_BUTTON) {
        Audio_PlayCue(72);
        func_88004990(**(u8 **)record, 0);
        *(s32 *)(record + 0x10) = 1;
    } else {
        func_88002720(record + 0xC, record[0xE], D_88006020);
    }
}


extern void func_889035FC(s32);
void func_8821EAD8(void) {
    func_889035FC(&D_882347F0->unk_58);
}



extern void func_889035A0(void *, void *, s16, s16);
extern s32 func_88004804(s32,s32,s16,s16,s32,s32,s32,s32,s32,
                          void (*)(void),void (*)(void),void (*)(void),
                          void (*)(void),s32,s32);
void func_8821EB00(void) {
    LabPCState **global;
    s32 result;

    func_889035A0(&D_882347F0->unk_58,
                  (void *)((u8 *)(D_882345F4) + 8), 0x3D, 9);
    result = func_88004804(0, 3, 0x190, 0xA1, 0, 1, 0xDC, 0xDC, 0xB4,
                           func_8821E964, func_8821EAD8,
                           func_8821E8C8, func_8821E8EC, 0, 1);
    global = &D_882347F0;
    (*global)->unk_58.unk_00 = (LabPCStateChild *)((u8 *)D_8800ED50 + (result * 0x4C));
    (*global)->unk_58.unk_00->unk_10 = 0xBE;
    (*global)->unk_58.unk_00->unk_12 = 0xC5;
    (*global)->unk_08->unk_2C = 0;
}

void func_8821EC10(void) {
    func_88001900();
    D_880068B8 = 0;
}

/* mkdraft:func_8821EC34 begin */
extern s32 func_88230B64();

// Dispatches on the record list's mode (D_882347F0->unk_0), then frees the list.
// The trailing mode check (5, 6, 7) only runs when no mode handled above matched.


void func_8821EC34(void) {
    s32 result = 0;
    s32 state;

    state = D_882347F0->unk_00;
    if (state == 3 && D_882347F0->unk_49C != 0) {
        result = 1;
    } else if (state == 5 && D_882347F0->unk_49C != 0) {
        func_882142DC();
        func_88001900();
        D_880068B4 = 1;
    } else if (state == 4 && D_882347F0->unk_49C != 0) {
        if (((u8 *)D_882345F4)[9] != 0) {
            func_88230B64();
        } else {
            func_88214330();
        }
    } else if (state == 2 && D_882347F0->unk_49C != 0) {
        if (Item_IsMail(*(u8 *)D_88234620) != 0) {
            func_88220E08(0);
        } else {
            func_88221034(US_JP(0x17C, 0x178), 0x11F,
                          (s32)(((u8 *)D_882345F4) + 0x3C),
                          Item_GetName(*(u8 *)D_88234620));
            func_88202FA0((void *)D_882345F4, D_88234620);
        }
    } else {
        Input_SetRepeatController(D_80087200);
        func_88001900();
        if (D_882347F0->unk_04 != 5 &&
            D_882347F0->unk_04 != 6 &&
            D_882347F0->unk_04 != 7) {
            D_880068B4 = 1;
        }
        D_882346F4 = 0;
    }
    Util_Free(D_882347F0);
    if (result != 0) {
        func_882206A0(4);
    }
}
/* mkdraft:func_8821EC34 end */

/* mkdraft:func_8821EE00 begin */
extern s32 func_880020CC();


// `pressed` is set in both branches of the guard: IDO 7.1 then leaves the
// redundant `b` plus `addiu v0,1` after the test, matching the target.
//
// FAKE: `selected` is a second name for the same selection pointer and carries
// no state of its own. It only changes IDO's register choice for that pointer;
// reading through `selection` alone gives the same instructions with the
// pointer in $a1 and its loaded unk_00 in $a0, which scores 65.


void func_8821EE00(void) {
    s32 pressed;
    LabPCState *state;
    LabPCStateSelection *selection;
    LabPCStateSelection *selected;

    if (*(u8 *)&D_889041B8 != 0) {
        return;
    }
    state = D_882347F0;
    selection = state->unk_10;
    selected = selection;
    if (selected->unk_00 == 0 && selected->unk_04 == 0 && selected->unk_22 == 0) {
        pressed = 1;
    } else {
        pressed = 0;
    }
    if (pressed && (D_80087200->buttonsPressed & B_BUTTON)) {
        Audio_PlayCue(0x48);
        func_8821E1E4();
        return;
    }
    if (selected->unk_00 == 0 && selected->unk_04 == 0 && selected->unk_22 == 0) {
        pressed = 1;
    } else {
        pressed = 0;
    }
    if (pressed && (D_80087200->buttonsPressed & A_BUTTON)) {
        if (state->unk_0C->unk_04 == 0 ||
            *(u8 *)((u8 *)state + selected->unk_08 + 0x9C) == 1) {
            Audio_PlayCue(0x49);
            return;
        }
        if (state->unk_00 == 4 &&
            *(u8 *)((u8 *)state->unk_0C->unk_00[selected->unk_08] + 9) == 0) {
            func_88214394();
        } else {
            Audio_PlayCue(0x47);
        }
        if (D_882347F0->unk_04 == 1) {
            func_8821E0BC();
            return;
        }
        func_8821E1E4();
        D_882347F0->unk_49C = 1;
        state = D_882347F0;
        switch (state->unk_00) {
            case 0:
            case 1:
            case 2:
            case 3:
                D_88234620 = state->unk_0C->unk_00[state->unk_10->unk_08];
                break;
            case 4:
            case 5:
                D_882345F4 = state->unk_0C->unk_00[state->unk_10->unk_08];
                break;
        }
    } else {
        func_880020CC();
    }
}
/* mkdraft:func_8821EE00 end */

void func_8821F01C(void) {

    u32 i;
    u32 count;
    u8 **entry;
    void *text;
    s32 text_id;
    register u8 type;
    void *title;
    u8 buffer[256];
    s16 left = D_882347F0->left;
    s16 top = D_882347F0->top;
    s16 pad1;
    s16 height = D_882347F0->y - D_882347F0->top + 246;
    u8 color[4];
    s16 x, y;
    s32 highlight;
    s16 row_top, row_bottom;

    s32 upper;
    gSPDisplayList(D_800D0510++,D_80094DE0);
    func_880008B0(D_882347F0->x+11,D_882347F0->y+37,317);
    x=D_882347F0->x+18;
    y=D_882347F0->y+263;
    gDPPipeSync(D_800D0510++); gDPSetFillColor(D_800D0510++, 0x6B5B6B5B);
    gDPFillRectangle(D_800D0510++,x,y,x+302,y+43);
    count = (*(s16 *)(((u8 *)D_882347F0->unk_10) + 34)) == 0 ? 7 : 8;
    y = D_882347F0->top-(*(s16 *)(((u8 *)D_882347F0->unk_10) + 34));
    for(i=0;i<count;i++,y+=23) {
        row_top=y; row_bottom=y+D_882347F0->row_height-1;
        if(i==0) { if(y<top) row_top=top; }
        else if(i==7) { if(row_bottom>top+height-1) row_bottom=top+height-1; }
        gDPPipeSync(D_800D0510++);
        if ((*(s16 *)(((u8 *)D_882347F0->unk_0C) + 4))==0 || i>=(*(u16 *)(((u8 *)D_882347F0->unk_10) + 12))) {
            gDPSetFillColor(D_800D0510++,0x39CF39CF);
            gDPFillRectangle(D_800D0510++,D_882347F0->left,row_top,D_882347F0->left+302,row_bottom);
        } else {
            highlight=0;
            if (i==(*(s16 *)(((u8 *)D_882347F0->unk_10) + 8))-(*(s16 *)(((u8 *)D_882347F0->unk_10) + 10))) {
                switch(D_882347F0->unk_04) { case 2: case 3: case 4: case 5: case 6: case 7: highlight=1; break; }
            }
            gDPSetFillColor(D_800D0510++,highlight ? 0x2AFF2AFF : D_882347F0->color1);
            gDPFillRectangle(D_800D0510++,D_882347F0->left,row_top,D_882347F0->left+D_882347F0->width-1,row_bottom);
            gDPPipeSync(D_800D0510++); gDPSetFillColor(D_800D0510++, highlight ? 0x332D332D : D_882347F0->color2);
            gDPFillRectangle(D_800D0510++,D_882347F0->x2,row_top,D_882347F0->x2+D_882347F0->width2-1,row_bottom);
            highlight=D_882347F0->unk_00;
            if(highlight==4 || highlight==5) {
                gDPPipeSync(D_800D0510++); gDPSetFillColor(D_800D0510++, D_882347F0->color3);
                gDPFillRectangle(D_800D0510++,D_882347F0->x3,row_top,D_882347F0->x3+D_882347F0->width3-1,row_bottom);
            }
        }
        row_bottom++;
        if(row_bottom<=top+height-1) {
            gDPPipeSync(D_800D0510++); gDPSetFillColor(D_800D0510++, 0x7D3F7D3F);
            gDPFillRectangle(D_800D0510++,D_882347F0->left,row_bottom,D_882347F0->left+302,row_bottom);
        }
    }
    gSPDisplayList(D_800D0510++,D_80094E38);
    func_88002BA0(255,255,255);
    Texture_LoadBlock(D_8800ECFC);
    Texture_LoadMultiBlock(D_8800ED04,32,1);
    Texture_LoadMultiBlock(D_8800ECC8,256,2);
    func_88002EC0(D_882347F0->x+15,D_882347F0->y+66,309,244,3);
    func_88002EC0(D_882347F0->x+18,D_882347F0->y+69,303,17,2);
    func_88002EC0(D_882347F0->x+18,D_882347F0->y+246,303,17,2);
    upper=((*(s16 *)(((u8 *)D_882347F0->unk_10) + 10))==0 && (*(s16 *)(((u8 *)D_882347F0->unk_10) + 34))==0)?0:1;
    highlight=((*(u16 *)(((u8 *)D_882347F0->unk_10) + 12))-(*(u8 *)(((u8 *)D_882347F0->unk_10)+14))==(*(s16 *)(((u8 *)D_882347F0->unk_10) + 10)))?0:1;
    func_88000C2C(upper,D_882347F0->x+143,D_882347F0->y+73,D_882347F0->x+161,D_882347F0->y+73,highlight,D_882347F0->x+161,D_882347F0->y+250,D_882347F0->x+181,D_882347F0->y+250);
    Font_ResetDrawState(); Font_SetLineHeight(20); func_880006BC(&D_88005FA0);
    if(count>=(*(s16 *)(((u8 *)D_882347F0->unk_0C) + 4))) count=(*(s16 *)(((u8 *)D_882347F0->unk_0C) + 4));
    Font_SetActive(8,1);
    x=D_882347F0->x+15;
    y=D_882347F0->y+11;
    switch(D_882347F0->unk_00) {
    case 0: case 1:
        switch(D_882347F0->unk_04) {case 1: text_id=90;break;case 2:text_id=91;break;case 3:text_id=93;break;case 4:text_id=92;break;case 5:case 6:case 7:text_id=94;break;}
        title=Text_GetString(37,text_id); break;
    case 2: title=Text_GetString(37,96);break;
    case 3: title=Text_GetString(35,26);break;
    case 4: title=Text_GetString(35,30);break;
    case 5: title=Text_GetString(35,28);break;
    }
    Font_DrawString(D_8800687C,x,y,title,1);
    Font_SetActive(4,1);
    x=D_882347F0->x+168;
    y=D_882347F0->y+46;
    switch(D_882347F0->unk_00) {
    case 0: title=Text_GetString(37,89);break;
    case 1:case 2:
        if(D_882347F0->unk_00==1)text_id=88;else text_id=95;
        func_8004C54C(25,D_882345F4+60);
        title=Text_FormatString(buffer,256,37,text_id);break;
    case 3:title=Text_GetString(35,27);break;
    case 4:title=Text_GetString(35,31);break;
    case 5:title=Text_GetString(35,29);break;
    }
    Font_DrawAlignedText(x,y,1,title);
    x=D_882347F0->x+26;
    y=D_882347F0->y+267;
    switch(D_882347F0->unk_00) {
    case 0:case 1:case 2:case 3:
        if((*(s16 *)(((u8 *)D_882347F0->unk_0C) + 4)))func_882027F0((*(u8 ***)((u8 *)D_882347F0->unk_0C))[(*(s16 *)(((u8 *)D_882347F0->unk_10) + 8))],y,D_882347F0->y+287,x,D_882347F0->x+146,D_882347F0->x+221,D_882347F0->x+161);
        break;
    case 5:
#ifdef VERSION_JP
        if((*(s16 *)(((u8 *)D_882347F0->unk_0C) + 4))) {Font_SetFlags(1);title=func_8820137C((*(u8 ***)((u8 *)D_882347F0->unk_0C))[(*(s16 *)(((u8 *)D_882347F0->unk_10) + 8))]);Font_DrawString(D_8800687C,x,y,title,1);func_80047650(1);}break;
#else
        if((*(s16 *)(((u8 *)D_882347F0->unk_0C) + 4))) {Font_SetFlags(1);title=func_8820137C((*(u8 ***)((u8 *)D_882347F0->unk_0C))[(*(s16 *)(((u8 *)D_882347F0->unk_10) + 8))]);Font_DrawAlignedText(D_882347F0->x+171,y,1,title);func_80047650(1);}break;
#endif
    case 4:
        func_8004C594(4,func_88203FB4());
        title=Text_FormatString(buffer,256,35,35);
        Font_DrawString(D_8800687C,x,y,title,1);break;
    }
    Gfx_SetScissorRect(&D_800D0510,left,top,303,height);
    switch(D_882347F0->unk_00) {
    case 0:case 1:case 2:case 3:
        entry=(*(s16 *)(((u8 *)D_882347F0->unk_10) + 10))+(*(u8 ***)((u8 *)D_882347F0->unk_0C));
        y=D_882347F0->text_y-(*(s16 *)(((u8 *)D_882347F0->unk_10) + 34));
        for(i=0;i<count;i++,y+=23,entry++) {
            highlight=D_882347F0->states[(*(s16 *)(((u8 *)D_882347F0->unk_10) + 10))+i];
            switch(highlight) {
            case 0:func_880006E0(&D_88005FA0);break;
            case 1:func_880006E0(Color_SetRGB(color,150,150,150));break;
            case 2:func_880006E0(Color_SetRGB(color,255,200,50));break;
            }
            Font_SetActive(4,2);
            text=func_88A00938(*entry);Font_DrawString(D_8800687C,D_882347F0->text_x,y,text,1);
            Font_SetActive(4,1);
            if((D_882347F0->unk_00!=0 && D_882347F0->unk_00!=1) || !func_88202158(*entry,1)) {
                text=Text_GetString(31,21);Font_PrintfAligned(D_882347F0->text_x2,y,0,"%s%02d",text,(*entry)[1]);
            }
            switch(func_88A0083C(*entry)) {
            case 0:if(func_8800005C())text_id=22;else text_id=23;break;
            case 1:text_id=24;break;case 2:text_id=25;break;case 3:text_id=26;break;
            }
            text=Text_GetString(31,text_id);Font_DrawString(D_8800687C,D_882347F0->text_x3,y,text,1);
        }break;
    case 4:case 5:
        entry=(*(s16 *)(((u8 *)D_882347F0->unk_10) + 10))+(*(u8 ***)((u8 *)D_882347F0->unk_0C));
        y=D_882347F0->text_y-(*(s16 *)(((u8 *)D_882347F0->unk_10) + 34));
        for(i=0;i<count;i++,y+=23,entry++) {
            Font_SetActive(4,2);Font_DrawString(D_8800687C,D_882347F0->text_x,y,*entry+60,1);
            Font_SetActive(4,1);
            type=(*(u8 **)(*(u8 **)*entry))[8];
            func_880006E0(&D_88233700[type]);
            if(type==0) {text=Text_GetString(35,type+32);Font_DrawString(D_8800687C,D_882347F0->text_x2,y,text,1);}
            else {text=Text_GetString(35,type+32);Font_PrintfAligned(D_882347F0->text_x2,y,0,"%s %d",text,(*(u8 **)*entry)[4]+1);}
            func_880006E0(&D_88005FA0);
            text=(void *)Item_GetName((*entry)[9]);Font_DrawString(D_8800687C,D_882347F0->text_x3,y,text,1);
        }break;
    }
    Gfx_SetScissorRect(&D_800D0510,0,0,640,480);
    Font_EndDraw();
    func_880009A8(*(s32 *)(((u8 *)D_882347F0->unk_08)+44),left,(*(s16 *)(((u8 *)D_882347F0->unk_10) + 16)),303,D_882347F0->row_height,3,3);
    if(D_882347F0->delay!=0) {
        D_882347F0->delay = D_882347F0->delay - 1;
        if(D_882347F0->delay==0) {
            *(s32 *)(((u8 *)D_882347F0->unk_08)+48)=0; *(s32 *)(((u8 *)D_882347F0->unk_08)+52)=0;
            D_880068B4=1;D_880068B8=1;D_889041B4=3;func_88216EFC(1);
        }
    }
}

// Comparator over byte keys: orders by the values unk_4A4 maps them to, then by address.
s32 func_8821FFB4(u8 *arg0, u8 *arg1) {
    s32 difference;

    difference = D_882347F0->unk_4A4(*arg0) -
                 D_882347F0->unk_4A4(*arg1);
    return (difference != 0) ? difference : (arg0 == arg1) ? 0 : (arg0 < arg1) ? -1 : 1;
}

/* mkdraft:func_88220050 begin */
extern u8 *func_88A00710(s32, s32);
extern u32 func_88A007BC(s32);
extern void func_88004B60(u8 *, s16, s32 (*)(u8 *, u8 *));


void func_88220050(s32 arg0, u8 *arg1) {
    u32 pass;
    s32 pad[4];
    volatile u16 sp42;
    s16 temp_a1;
    s32 ret;
    u8 **dst;
    s32 ok;
    u32 i;
    u8 *entry;
    u32 count;

    *(s16 *)(arg1 + 4) = 0;
    dst = *(u8 ***)arg1;
    pass = 0;
    ok = sp42;
    do {
        if (func_8800005C() != 0) {
            switch (arg0) {
            case 0:
            case 1:
                if (pass == 2) {
                    goto next;
                }
                break;
            case 2:
                if (pass != 2) {
                    goto next;
                }
                break;
            }
        } else if (pass == 3) {
            goto next;
        }
        entry = func_88A00710(pass, 0);
        i = 0;
        count = func_88A007BC(pass);
        if (count != 0) {
            do {
                switch (arg0) {
                case 0:
                case 1:
                    ret = func_88202158(entry, 0xFFFA);
                    ok = ret & 0xFFFF;
                    break;
                case 2:
                    ret = func_88202158(entry, 4);
                    ok = ret & 0xFFFF;
                    break;
                case 3:
                    ret = Item_IsMail((s32) *entry);
                    ok = ret & 0xFFFF;
                    break;
                }
                i += 1;
                if (ok != 0) {
                    *dst++ = entry;
                    *(s16 *)(arg1 + 4) = (s16) (*(s16 *)(arg1 + 4) + 1);
                }
                entry += 2;
            } while (i < count);
        }
next:
        pass += 1;
    } while (pass != 4);
    sp42 = ok;
    if ((func_8800005C() != 0) && ((arg0 == 0) || (arg0 == 1))) {
        D_882347F0->unk_4A4 = (u8 (*)(u8))Item_GetAlternateRank;
    } else {
        D_882347F0->unk_4A4 = (u8 (*)(u8))Item_GetNameRank;
    }
    temp_a1 = *(s16 *)(arg1 + 4);
    if (temp_a1 >= 2) {
        func_88004B60(*(u8 **)arg1, temp_a1, func_8821FFB4);
    }
}
/* mkdraft:func_88220050 end */

extern s32 func_88203FB4(void);
s32 func_88220248(u8 *arg0) {
    s32 result = 0;

    if ((arg0[0x26] & 1) == 0 &&
        arg0[8] != 0xFC &&
        ((func_8800005C() == 0 &&
          (*(u8 **)(*(u8 **)(arg0 + 0)))[8] == 0) ||
         ((*(u8 **)(*(u8 **)(arg0 + 0)))[8] == 2 &&
          (Item_IsMail(arg0[9]) != 0 || func_88203FB4() != 0)))) {
        result = 1;
    }
    return result;
}

s32 func_882202E8(u8 species, u8 item) {
    s32 result = 0;

    switch (species) {
    case 163:
        if (item == 0x19) {
            result = 1;
        }
        break;
    case 30:
        if (item == 0x71) {
            result = 1;
        }
        break;
    case 105:
        if (item == 0x53) {
            result = 1;
        }
        break;
    case 35:
        if (item == 0x84) {
            result = 1;
        }
        break;
    case 118:
        if (item == 0x68 || item == 0x69) {
            result = 1;
        }
        break;
    case 91:
    case 94:
    case 106:
        break;
    default:
        if (Item_GetEffect(species) != 0) {
            result = 1;
        }
        break;
    }
    return result;
}

extern u8 *D_88A01C38;
void func_88220400(s32 mode, u8 *list) {
    u8 *entry;
    u8 **dst;
    u32 i;
    u16 ok;

    *(s16 *)(list + 4) = 0;
    dst = *(u8 ***)list;
    entry = D_88A01C38;
    for (i = 0; i < D_882345F0; i++, entry += US_JP(0x60, 0x5C)) {
        switch (mode) {
            case 4:
                ok = func_88220248(entry);
                break;
            case 5:
                ok = Item_IsMail(entry[9]);
                break;
        }
        if (ok) {
            *dst++ = entry;
            (*(s16 *)(list + 4))++;
        }
    }
}

extern s32 func_88202FD4(void *, void *);

void func_882204F8(s32 mode, u8 *list) {
    s32 kind = mode;
    u32 i;
    u8 **entry;
    u8 *flags;
    s32 ok;

    switch (mode) {
    case 0:
    case 1:
    case 2:
    case 3:
        func_88220050(kind, list);
        break;
    case 4:
    case 5:
        func_88220400(kind, list);
        break;
    }
    _bzero(D_882347F0->states, *(s16 *)(list + 4));
    if (kind == 1 || kind == 2) {
        flags = D_882347F0->states;
        for (i = 0, entry = *(u8 ***)list; i < *(s16 *)(list + 4); i++, entry++, flags++) {
            if (mode == 1) {
                ok = func_88202FD4((void *)D_882345F4, *entry) == 0;
            } else {
                ok = Item_IsMail(**entry) && func_88220248((u8 *)D_882345F4) == 0;
            }
            if (ok) {
                *flags = 1;
            } else if (mode == 2 && func_882202E8(**entry, ((u8 *)D_882345F4)[8]) != 0) {
                *flags = 2;
            }
        }
    }
}

/* mkdraft:func_882206A0 begin */


void func_882206A0(s32 arg0) {
    LabPCState **global;
    s32 result;

    global = (LabPCState **)(u32)&D_882347F0;
    *global = Util_Malloc(0x4A8);
    if ((arg0 != 0) && (arg0 != 1)) {
        (*global)->unk_04 = 0;
    } else {
        (*global)->unk_04 = 1;
    }
    switch (arg0) {
    case 0:
    case 1:
    case 2:
        (*global)->x = 0xFD;
        (*global)->y = 0x7C;
        (*global)->left = 0x10F;
        (*global)->top = 0xD2;
        (*global)->width = 0xC4;
        (*global)->row_height = 0x16;
        (*global)->color1 = 0x9A909A9;
        (*global)->x2 = 0x1D3;
        (*global)->unk_7E = 0xD2;
        (*global)->width2 = 0x6B;
        (*global)->unk_82 = 0x16;
        (*global)->color2 = 0xDF00DF;
        (*global)->text_x = 0x117;
        (*global)->text_y = 0xD5;
        (*global)->text_x2 = 0x19D;
        (*global)->text_x3 = 0x1DB;
        break;
    case 3:
        (*global)->x = 0x97;
        (*global)->y = 0x71;
        (*global)->left = 0xA9;
        (*global)->top = 0xC7;
        (*global)->width = 0xC4;
        (*global)->row_height = 0x16;
        (*global)->color1 = 0x9A909A9;
        (*global)->x2 = 0x16D;
        (*global)->unk_7E = 0xC7;
        (*global)->width2 = 0x6B;
        (*global)->unk_82 = 0x16;
        (*global)->color2 = 0xDF00DF;
        (*global)->text_x = 0xB1;
        (*global)->text_y = 0xCA;
        (*global)->text_x2 = 0x137;
        (*global)->text_x3 = 0x175;
        break;
    case 4:
    case 5:
        (*global)->x = 0x97;
        (*global)->y = 0x71;
        (*global)->left = 0xA9;
        (*global)->top = 0xC7;
        (*global)->width = 0x5C;
        (*global)->row_height = 0x16;
        (*global)->color1 = 0x9A909A9;
        (*global)->x2 = 0x105;
        (*global)->unk_7E = 0xC7;
        (*global)->width2 = 0x4D;
        (*global)->unk_82 = 0x16;
        (*global)->color2 = 0xDF00DF;
        (*global)->x3 = 0x152;
        (*global)->unk_8A = 0xC7;
        (*global)->width3 = 0x86;
        (*global)->unk_8E = 0x16;
        (*global)->color3 = 0x9A909A9;
        (*global)->text_x = 0xB1;
        (*global)->text_y = 0xCA;
        (*global)->text_x2 = 0x10D;
        (*global)->text_x3 = 0x159;
        break;
    }
    (*global)->unk_0C = (LabPCStateList *)func_8821DA70(arg0);
    (*global)->unk_10 = (LabPCStateSelection *)((u8 *)(*global)->unk_0C + 8);
    func_882204F8(arg0, (u8 *)(*global)->unk_0C);
    func_88001C24((*global)->unk_10,
                  *(u16 *)((u8 *)(*global)->unk_0C + 4), 7);
    func_88001D0C((*global)->unk_10);
    result = func_88004804(0, 3, (*global)->x,
                           (*global)->y, 0, 1, 0xDC, 0xDC, 0xB4,
                           func_8821EE00, func_8821F01C,
                           func_8821EC10, func_8821EC34, 2, 0);
    (*global)->unk_08 = (LabPCStateChild *)((u8 *)D_8800ED50 + (result * 0x4C));
    (*global)->unk_08->unk_10 = 0x156;
    (*global)->unk_08->unk_12 = 0x146;
    (*global)->unk_00 = arg0;
    (*global)->unk_49C = 0;
    (*global)->delay = 0;
    D_880068B4 = 0;
}
/* mkdraft:func_882206A0 end */
