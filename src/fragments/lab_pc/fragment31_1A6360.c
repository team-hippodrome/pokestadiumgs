#include "global.h"
#include "fragment31.h"
#include "47580.h"
#include "615D0.h"
#include "audio_cue_dispatch.h"
#include "fragments/pokemon_lab_support/fragment29.h"
#include "3E40.h"
#include "fragment30_globals.h"


// Coordinate prefix; func_8800225C updates y from the active row and row height.
//@src/fragments/29/fragment29_167940.c


extern void Gfx_SetScissorRect(Gfx **, s16, s16, s16, s16);

extern s32 LabPC_FindLevelUpEvolution(u8 *, s32);
extern s32 func_88902E4C(u32 *, u8 *, s8);
extern s32 func_8821C0B0(void);
extern void func_8822AF00(void *);



extern void func_882033B0(void *, void *);
void LabPC_FinishStatChangeAnimation(void) {
    LabPCStatFieldMotion *motion = D_8800EF54;
    u8 *data;
    u16 old_hp;
    u32 move_cursor;

    Audio_PlayCue(96);
    if (motion->kind == 8) {
        data = motion->entry + 8;
        old_hp = *(u16 *)(data + 40);
        Pokemon_RecalcStats(data);
        *(u16 *)(data + 38) += *(u16 *)(data + 40) - old_hp;
        if (LabPC_FindLevelUpEvolution(data, 0) != 0 || func_88902E4C(&move_cursor, data, D_88006868) != 0) {
            D_8823474E = 3;
            return;
        }
    }
    if (func_8821C0B0() == 0 && motion->kind == 8) {
        func_8822AF00(D_882345F4 + 60);
    } else {
        func_88001900();
        D_880068B4 = 1;
    }
}

void LabPC_DrawStatChangeHighlights(void) {
    s32 i;
    s8 field;
    s16 x;
    LabPCStatFieldMotion *motion = D_8800EF54;

    gDPPipeSync(D_800D0510++);
    gDPSetFillColor(D_800D0510++, 0x00010001);
    for (i = 0; i != 2; i++) {
        if (motion->fields[i] != -1) {
            field = motion->fields[i] + 2;
            x = func_88216D98(1, field);
            gDPFillRectangle(D_800D0510++, x, ((LabPCWindowCoordinates *)D_88006880)->y,
                x + func_88216E28(1, field) - 1, ((LabPCWindowCoordinates *)D_88006880)->y + 19);
        }
    }
}

void LabPC_DrawStatChangeValues(void) {
    s32 i;
    s8 delta;
    s8 field;
    s16 y;
    LabPCStatFieldMotion *motion;

    delta = D_8800EF50.limit - D_8800EF50.count;
    motion = (D_8800EF50.data);
    y = ((LabPCWindowCoordinates *)D_88006880)->y - delta;
    Font_SetActive(4, 1);
    Gfx_SetScissorRect(&D_800D0510, 0, ((LabPCWindowCoordinates *)D_88006880)->y, 640, 20);
    for (i = 0; i != 2; i++) {
        if (motion->fields[i] != -1) {
            field = motion->fields[i] + 2;
            func_88217C90(field, y, motion->old_values[i]);
            func_88217C90(field, y + 20, motion->new_values[i]);
        }
    }
    Gfx_SetScissorRect(&D_800D0510, 48, 147, 544, 280);
}

void LabPC_StartStatChangeAnimation(void) {
    LabPCStatFieldMotion *motion = Util_Malloc(sizeof(*motion));

    motion->entry = D_882345F4;
    motion->fields[1] = -1;
    if (func_88202158(D_88234620, 8)) {
        motion->kind = 8;
        motion->fields[0] = 0;
        motion->old_values[0] = motion->entry[37];
        motion->new_values[0] = motion->old_values[0] + 1;
    } else if (func_88202158(D_88234620, 16)) {
        motion->kind = 16;
        motion->fields[0] = 1;
        motion->old_values[0] = *(u16 *)(motion->entry + 48);
    } else if (func_88202158(D_88234620, 32)) {
        motion->kind = 32;
        motion->fields[0] = 2;
        motion->old_values[0] = *(u16 *)(motion->entry + 50);
    } else if (func_88202158(D_88234620, 64)) {
        motion->kind = 64;
        motion->fields[0] = 3;
        motion->old_values[0] = *(u16 *)(motion->entry + 52);
    } else if (func_88202158(D_88234620, 128)) {
        motion->kind = 128;
        motion->fields[0] = 6;
        motion->old_values[0] = *(u16 *)(motion->entry + 54);
    } else if (func_88202158(D_88234620, 256)) {
        motion->kind = 256;
        motion->fields[0] = 4;
        motion->fields[1] = 5;
        motion->old_values[0] = *(u16 *)(motion->entry + 56);
        motion->old_values[1] = *(u16 *)(motion->entry + 58);
    }
    func_882033B0(D_882345F4, D_88234620);
    if (motion->kind != 8) {
        Pokemon_RecalcStats(motion->entry + 8);
        switch (motion->kind) {
        case 16:
            motion->new_values[0] = *(u16 *)(motion->entry + 48);
            break;
        case 32:
            motion->new_values[0] = *(u16 *)(motion->entry + 50);
            break;
        case 64:
            motion->new_values[0] = *(u16 *)(motion->entry + 52);
            break;
        case 128:
            motion->new_values[0] = *(u16 *)(motion->entry + 54);
            break;
        case 256:
            motion->new_values[0] = *(u16 *)(motion->entry + 56);
            motion->new_values[1] = *(u16 *)(motion->entry + 58);
            break;
        }
    }
    Audio_PlayCue(99);
    func_88005B60(21, LabPC_DrawStatChangeHighlights, LabPC_DrawStatChangeValues, LabPC_FinishStatChangeAnimation);
    D_8800EF54 = motion;
    D_88234746 = 1;
}
