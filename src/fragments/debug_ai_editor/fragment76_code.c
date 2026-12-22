#include "global.h"
#include "controller.h"
#include "fragment76.h"
#include "4420.h"
#include "4AC10.h"
#include "65820.h"
#include "78D0.h"
#include "audio_cue_dispatch.h"
#include "3280.h"
#include "47580.h"
#include "4CC20.h"
#include "8470.h"

/* The title ends across the aligned data/rodata boundary. Preserve its
 * final eight bytes before this file's jump tables. */
const u32 D_8F7022E0[2] = { 0xA1C1A4EB, 0 };

void func_8F700020(void) {
}

extern u16 D_8F702288, D_8F70228C;
extern char D_8F7022A0[], D_8F7022A4[], D_8F7022AC[], D_8F7022B4[], D_8F7022BC[], D_8F7022C4[], D_8F7022CC[];
void func_8F700028(void* opaque) {
    F76MenuEntry* entry = opaque;
    if (D_8F7023B0 == entry->bank) {
        switch (entry->kind) {
        case 0:
            Font_PrintfAligned((entry->column - 1) * D_8F702288, entry->row * D_8F70228C, 2, entry->label);
            break;
        case 1: case 2: case 3: case 4:
            Font_PrintfAligned((entry->column - 1) * D_8F702288, entry->row * D_8F70228C, 2, entry->label);
            Font_Printf(entry->column * D_8F702288, entry->row * D_8F70228C, D_8F7022A0, *(u8*)entry->value);
            break;
        case 5:
            Font_PrintfAligned((entry->column - 1) * D_8F702288, entry->row * D_8F70228C, 2, entry->label);
            if ((*(s32*)entry->value & entry->maximum) != 0) {
                Font_Printf(entry->column * D_8F702288, entry->row * D_8F70228C, D_8F7022A4);
            } else {
                Font_Printf(entry->column * D_8F702288, entry->row * D_8F70228C, D_8F7022AC);
            }
            break;
        case 6:
            Font_PrintfAligned((entry->column - 1) * D_8F702288, entry->row * D_8F70228C, 2, entry->label);
            if ((*(s32*)entry->value & entry->maximum) != 0) {
                Font_Printf(entry->column * D_8F702288, entry->row * D_8F70228C, D_8F7022B4);
            } else {
                Font_Printf(entry->column * D_8F702288, entry->row * D_8F70228C, D_8F7022BC);
            }
            break;
        case 7:
            Font_PrintfAligned((entry->column - 1) * D_8F702288, entry->row * D_8F70228C, 2, entry->label);
            if ((*(s32*)entry->value & entry->maximum) == 0) {
                Font_Printf(entry->column * D_8F702288, entry->row * D_8F70228C, D_8F7022C4);
            } else {
                Font_Printf(entry->column * D_8F702288, entry->row * D_8F70228C, D_8F7022CC);
            }
            break;
        }
    }
}

extern F76MenuEntry D_8F701358[];
extern s32 D_8F701350, D_8F701354;
void func_8F700420(void) {
    s32 index;

    Ui_DrawGradientPanel(0, 0, 640, 480, (s32)&D_8F701350, (s32)&D_8F701354);
    Font_ResetDrawState();
    Font_SetActive(16, 0);
    Font_PrintfAligned(320, 40, 1, D_8F7022D4);
    Font_SetActive(4, 0);
    index = 0;
    if (D_8F701358->kind != 8) {
        do {
            if (index == D_8F7023B4) {
                Font_SetEnvColor(255, 255, 200, 255);
            } else {
                Font_SetEnvColor(128, 128, 100, 255);
            }
            func_8F700028(&D_8F701358[index]);
            index++;
        } while (D_8F701358[index].kind != 8);
    }
    Font_EndDraw();
}


void func_8F700538(u8 arg0) {
    u8 *temp_a2;

    if (!arg0) {
        return;
    }
    Dma_ReadRomChunks(&D_8F702368, (temp_a2 = D_15833A0 + arg0 * 0x44) - 0x44, temp_a2, 0);
}
void func_8F70058C(u8 arg0) {
    u8 *temp_a2;
    u8 temp_a3 = arg0;
    if (temp_a3 != 0) {
        temp_a2 = (u8 *)((u32)&D_15833A0 + (temp_a3 * 0x44));
        Dma_CopyChunks(&D_8F702368, temp_a2 - 0x44, temp_a2);
    }
}

void func_8F7005D8(void* opaque, s32* result) {
    F76MenuEntry* entry = opaque;
    switch (entry->kind) {
    case 1: case 2: case 3: case 4:
        *result = *(u8*)entry->value;
        return;
    case 5: case 6: case 7:
        *result = *(s32*)entry->value;
        return;
    }
}

void func_8F700624(void* opaque, s32* value, u8 action) {
    F76MenuEntry* entry = opaque;
    switch (entry->kind) {
    case 1: case 2: case 3: case 4: {
        u32 step = (entry->maximum - entry->minimum) / 10U;
        switch (action) {
        case 4: *value += 1; break;
        case 5: *value -= 1; break;
        case 6: *value += step; break;
        case 7: *value -= step; break;
        }
        return;
    }
    case 5: case 6: case 7:
        *value ^= entry->maximum;
        return;
    }
}

void func_8F7006F0(void* opaque, s32 value) {
    F76MenuEntry* entry = opaque;
    switch (entry->kind) {
    case 3:
        if (value < entry->minimum) value = entry->minimum;
        if (value > entry->maximum) value = entry->maximum;
        *(u8*)entry->value = value;
        D_8F702361 = value;
        func_8F700538((u8)value);
        return;
    case 2: case 4:
        if (value < entry->minimum) value = entry->minimum;
        if (value > entry->maximum) value = entry->maximum;
        *(u8*)entry->value = value;
        return;
    case 5: case 6: case 7:
        *(s32*)entry->value = value;
        return;
    }
}


void func_8F7007B8(u8 arg0) {
    s32 sp1C;

    Audio_PlayCue(1);
    func_8F7005D8((D_8F7023B4 * 0x30) + ((u8*)D_8F701358), &sp1C);
    func_8F700624((D_8F7023B4 * 0x30) + ((u8*)D_8F701358), &sp1C, arg0);
    func_8F7006F0((D_8F7023B4 * 0x30) + ((u8*)D_8F701358), sp1C);
}

s32 func_8F700858(void *arg0) {
    if (*(u16 *)((u8 *)arg0 + 8) & 0x200) {
        D_8F7023BC = 0xB;
        return 0x200;
    }
    if (*(u16 *)((u8 *)arg0 + 8) & 0x100) {
        D_8F7023BC = 0xB;
        return 0x100;
    }
    if (*(u16 *)((u8 *)arg0 + 8) & 0x800) {
        D_8F7023BC = 0xB;
        return 0x800;
    }
    if (*(u16 *)((u8 *)arg0 + 8) & 0x400) {
        D_8F7023BC = 0xB;
        return 0x400;
    }
    if (*(u16 *)((u8 *)arg0 + 8) & 8) {
        D_8F7023BC = 0xB;
        return 8;
    }
    if (*(u16 *)((u8 *)arg0 + 8) & 4) {
        D_8F7023BC = 0xB;
        return 4;
    }
    if (*(u16 *)((u8 *)arg0 + 8) & 2) {
        D_8F7023BC = 0xB;
        return 2;
    }
    if (*(u16 *)((u8 *)arg0 + 8) & 1) {
        D_8F7023BC = 0xB;
        return 1;
    }
    D_8F7023BC -= 1;
    if (D_8F7023BC <= 0) {
        D_8F7023BC = 1;
        if (*(u16 *)((u8 *)arg0 + 6) & 0x200) {
            D_8F7023BC = 2;
            return 0x200;
        }
        if (*(u16 *)((u8 *)arg0 + 6) & 0x100) {
            D_8F7023BC = 2;
            return 0x100;
        }
        if (*(u16 *)((u8 *)arg0 + 6) & 0x800) {
            D_8F7023BC = 2;
            return 0x800;
        }
        if (*(u16 *)((u8 *)arg0 + 6) & 0x400) {
            D_8F7023BC = 2;
            return 0x400;
        }
        if (*(u16 *)((u8 *)arg0 + 6) & 8) {
            D_8F7023BC = 2;
            return 8;
        }
        if (*(u16 *)((u8 *)arg0 + 6) & 4) {
            D_8F7023BC = 2;
            return 4;
        }
        if (*(u16 *)((u8 *)arg0 + 6) & 2) {
            D_8F7023BC = 2;
            return 2;
        }
        if (*(u16 *)((u8 *)arg0 + 6) & 1) {
            D_8F7023BC = 2;
            return 1;
        }
    }
    return 0;
}

extern u8 D_8F702295, D_8F702291;
void func_8F700A54(void) {
    s32 index;
    u8 column;
    u8 row;
    u8 bestIndex;
    u8 wrapIndex;
    u8 bestCoordinate;
    u8 wrapCoordinate;
    u8 coordinate;
    bestIndex = D_8F7023B4;
    wrapIndex = D_8F7023B4;
    column = ((F76MenuEntry*)D_8F701358)[(u32)D_8F7023B4].column;
    row = ((F76MenuEntry*)D_8F701358)[(u32)D_8F7023B4].row;
    bestCoordinate = 0;
    wrapCoordinate = row;
    Audio_PlayCue(1);
    index = 0;
    if (((u8*)D_8F701358)[0] != 8) {
        do {
            if (((F76MenuEntry*)D_8F701358)[index].bank == D_8F7023B0 &&
                ((F76MenuEntry*)D_8F701358)[index].column == column) {
                coordinate = ((F76MenuEntry*)D_8F701358)[index].row;
                if (coordinate < row && coordinate >= bestCoordinate) {
                    bestCoordinate = coordinate;
                    bestIndex = index;
                }
                if (coordinate > wrapCoordinate) {
                    wrapCoordinate = coordinate;
                    wrapIndex = index;
                }
            }
            index++;
        } while (((F76MenuEntry*)D_8F701358)[index].kind != 8);
    }
    if (D_8F7023B4 == bestIndex) {
        bestIndex = wrapIndex;
    }
    D_8F7023B4 = bestIndex;
}

void func_8F700B78(void) {
    s32 index;
    u8 column;
    u8 row;
    u8 bestIndex;
    u8 wrapIndex;
    u8 bestCoordinate;
    u8 wrapCoordinate;
    u8 coordinate;
    bestIndex = D_8F7023B4;
    wrapIndex = D_8F7023B4;
    column = ((F76MenuEntry*)D_8F701358)[(u32)D_8F7023B4].column;
    row = ((F76MenuEntry*)D_8F701358)[(u32)D_8F7023B4].row;
    bestCoordinate = D_8F702295;
    wrapCoordinate = row;
    Audio_PlayCue(1);
    index = 0;
    if (((u8*)D_8F701358)[0] != 8) {
        do {
            if (((F76MenuEntry*)D_8F701358)[index].bank == D_8F7023B0 &&
                ((F76MenuEntry*)D_8F701358)[index].column == column) {
                coordinate = ((F76MenuEntry*)D_8F701358)[index].row;
                if (coordinate > row && coordinate <= bestCoordinate) {
                    bestCoordinate = coordinate;
                    bestIndex = index;
                }
                if (coordinate < wrapCoordinate) {
                    wrapCoordinate = coordinate;
                    wrapIndex = index;
                }
            }
            index++;
        } while (((F76MenuEntry*)D_8F701358)[index].kind != 8);
    }
    if (D_8F7023B4 == bestIndex) {
        bestIndex = wrapIndex;
    }
    D_8F7023B4 = bestIndex;
}

void func_8F700CA4(void) {
    s32 index;
    u8 column;
    u8 row;
    u8 bestIndex;
    u8 wrapIndex;
    u8 bestCoordinate;
    u8 wrapCoordinate;
    u8 coordinate;
    bestIndex = D_8F7023B4;
    wrapIndex = D_8F7023B4;
    column = ((F76MenuEntry*)D_8F701358)[(u32)D_8F7023B4].column;
    row = ((F76MenuEntry*)D_8F701358)[(u32)D_8F7023B4].row;
    bestCoordinate = 0;
    wrapCoordinate = column;
    Audio_PlayCue(1);
    index = 0;
    if (((u8*)D_8F701358)[0] != 8) {
        do {
            if (((F76MenuEntry*)D_8F701358)[index].bank == D_8F7023B0 &&
                ((F76MenuEntry*)D_8F701358)[index].row == row) {
                coordinate = ((F76MenuEntry*)D_8F701358)[index].column;
                if (coordinate < column && coordinate >= bestCoordinate) {
                    bestCoordinate = coordinate;
                    bestIndex = index;
                }
                if (coordinate > wrapCoordinate) {
                    wrapCoordinate = coordinate;
                    wrapIndex = index;
                }
            }
            index++;
        } while (((F76MenuEntry*)D_8F701358)[index].kind != 8);
    }
    if (D_8F7023B4 == bestIndex) {
        bestIndex = wrapIndex;
    }
    D_8F7023B4 = bestIndex;
}

void func_8F700DC8(void) {
    s32 index;
    u8 column;
    u8 row;
    u8 bestIndex;
    u8 wrapIndex;
    u8 bestCoordinate;
    u8 wrapCoordinate;
    u8 coordinate;
    bestIndex = D_8F7023B4;
    wrapIndex = D_8F7023B4;
    column = ((F76MenuEntry*)D_8F701358)[(u32)D_8F7023B4].column;
    row = ((F76MenuEntry*)D_8F701358)[(u32)D_8F7023B4].row;
    bestCoordinate = D_8F702291;
    wrapCoordinate = column;
    Audio_PlayCue(1);
    index = 0;
    if (((u8*)D_8F701358)[0] != 8) {
        do {
            if (((F76MenuEntry*)D_8F701358)[index].bank == D_8F7023B0 &&
                ((F76MenuEntry*)D_8F701358)[index].row == row) {
                coordinate = ((F76MenuEntry*)D_8F701358)[index].column;
                if (coordinate > column && coordinate <= bestCoordinate) {
                    bestCoordinate = coordinate;
                    bestIndex = index;
                }
                if (coordinate < wrapCoordinate) {
                    wrapCoordinate = coordinate;
                    wrapIndex = index;
                }
            }
            index++;
        } while (((F76MenuEntry*)D_8F701358)[index].kind != 8);
    }
    if (D_8F7023B4 == bestIndex) {
        bestIndex = wrapIndex;
    }
    D_8F7023B4 = bestIndex;
}

void func_8F700EF4(void) {
    s32 index = 0;
    if (((u8*)D_8F701358)[0] != 8) {
        do {
            if (((u8*)D_8F701358)[index * 0x30 + 1] == D_8F7023B0) {
                D_8F7023B4 = index;
                return;
            }
            index++;
        } while (((u8*)D_8F701358)[index * 0x30] != 8);
    }
}

void func_8F700F48(void) {
    Audio_PlayCue(1);
    D_8F7023B0 = D_8F7023B0 + 1;
    if (D_8F7023B0 >= 3) {
        D_8F7023B0 = 0;
    }
    func_8F700EF4();
}

void func_8F700F90(void) {
    Audio_PlayCue(1);
    D_8F7023B0 = D_8F7023B0 - 1;
    if (D_8F7023B0 < 0) {
        D_8F7023B0 = 2;
    }
    func_8F700EF4();
}

void func_8F700FD8(void) {
    s32 temp_v0;
    temp_v0 = ((u8*)D_8F701358)[D_8F7023B4 * 0x30];
    switch (temp_v0) {
    case 0:
        D_8F7023B8 = 0;
        break;
    case 2:
        Audio_PlayCue(2);
        func_8F70058C(D_8F702361);
        break;
    }
}


void func_8F70104C(void) {
    Audio_PlayCue(3);
    D_8F7023B0 = 0;
    D_8F7023B4 = 2;
}

void func_8F70107C(void) {
    s32 temp_v0;

    temp_v0 = func_8F700858(D_80087200);
    if (temp_v0 == 0) {
        goto common_tail;
    }
    if (temp_v0 == 1) {
        goto result_1;
    }
    if (temp_v0 == 2) {
        goto result_2;
    }
    if (temp_v0 == 4) {
        goto result_4;
    }
    if (temp_v0 == 8) {
        goto result_8;
    }
    if (temp_v0 == 0x100) {
        goto result_100;
    }
    if (temp_v0 == 0x200) {
        goto result_200;
    }
    if (temp_v0 == 0x400) {
        goto result_400;
    }
    if (temp_v0 != 0x800) {
        goto common_tail;
    }
result_800:
    func_8F700A54();
    goto common_tail;
result_400:
    func_8F700B78();
    goto common_tail;
result_200:
    func_8F700CA4();
    goto common_tail;
result_100:
    func_8F700DC8();
    goto common_tail;
result_8:
    func_8F7007B8(4);
    goto common_tail;
result_4:
    func_8F7007B8(5);
    goto common_tail;
result_2:
    func_8F7007B8(7);
    goto common_tail;
result_1:
    func_8F7007B8(6);
common_tail:
    if (D_80087200->buttonsPressed & 0x8000) {
        func_8F700FD8();
    } else if (D_80087200->buttonsPressed & 0x4000) {
        func_8F70104C();
    } else if (D_80087200->buttonsPressed & 0x20) {
        func_8F700F90();
    } else if (D_80087200->buttonsPressed & 0x10) {
        func_8F700F48();
    }
}

void func_8F7011C8(void) {
    do {
        Game_ReadInputs();
        BgStage_DrawFrame();
        func_8F70107C();
        func_8F700420();
        BgStage_AdvanceFrame();
    } while (D_8F7023B8 != 0);
}

void func_8F701224(void) {
    u8 value;
    D_8F7023B0 = 0;
    D_8F7023B4 = 0;
    value = 1;
    D_8F702360 = value;
    D_8F7023AC = value;
    D_8F702361 = value;
    D_8F7023B8 = 1;
    func_8F700538(D_8F702360);
}

extern void func_80047610(void);
s32 fragment76_main(s32 arg0, s32 arg1) {
    s32 sp24;
    main_pool_push_state(0x41494544);
    Gfx_InitDisplayListBuffers(0x10000, 0);
    sp24 = StageContext_Allocate(1, 1, 2, 0, 2, 1);
    Font_Init(0x1C, 0);
    ResourceManager_Init(3);
    func_8F701224();
    StageContext_Activate(sp24);
    StageLoader_RunFrames(2);
    StageFade_StartFromOpaque(0x10);
    func_8F7011C8();
    StageContext_Deactivate();
    func_80047610();
    Gfx_FreeDisplayListBuffers();
    main_pool_pop_state(0x41494544);
    return 0;
}
