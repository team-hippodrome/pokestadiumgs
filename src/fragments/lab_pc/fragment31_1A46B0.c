#include "global.h"
#include "fragment31.h"
#include "audio_cue_dispatch.h"
#include "fragments/pokemon_lab_support/fragment29.h"
#include "47580.h"
#include "fragment30_globals.h"




void func_88231430(void) { Audio_PlayCue(94); func_88001900(); D_882346F0 = 0; }

void LabPC_DrawInColumnSwapHighlights(void) {
    s32 i;
    s16 x;
    s16 y;
    LabPCPairMotion *motion = D_8800EF54;

    func_88230E38();
    for (i = 0; i != 2; i++) {
        if (motion->rows[i] != -1) {
            x = motion->column * 311 + 52;
            y = motion->rows[i] * 27 + 125;
            gDPFillRectangle(D_800D0510++, x, y, x + 223, y + 26);
        }
    }
}

void LabPC_DrawInColumnSwapEntries(void) {
    LabPCPairMotion *motion = (D_8800EF50.data);
    s32 i;
    s16 half;
    s16 alpha;
    s16 x;
    s16 y;
    LabPCBytePair saved;

    func_88230D80(&half, &alpha);
    if (half >= D_8800EF50.count) {
        alpha *= -1;
        if (half == D_8800EF50.count) {
            saved = *motion->entries[0];
            *motion->entries[0] = *motion->entries[1];
            *motion->entries[1] = saved;
        }
    }
    Font_SetEnvColor(255, 255, 255, alpha);
    for (i = 0; i != 2; i++) {
        if (motion->rows[i] != -1) {
            x = motion->column * 311 + 58;
            y = motion->rows[i] * 27 + 128;
            func_8820F74C(x, y, (u8 *)motion->entries[i], motion->entries[i]->second);
        }
    }
}

void func_88231698(void) {
    func_88005B60(3, LabPC_DrawInColumnSwapHighlights, LabPC_DrawInColumnSwapEntries, func_88231430);
}

void LabPC_DrawCrossColumnSwapHighlights(void) {
    s32 i;
    s16 x;
    s16 y;
    LabPCPairMotion *motion = D_8800EF54;

    func_88230E38();
    for (i = 0; i != 2; i++) {
        x = i * 311 + 52;
        y = motion->rows[i] * 27 + 125;
        gDPFillRectangle(D_800D0510++, x, y, x + 223, y + 26);
    }
}

void LabPC_DrawCrossColumnSwapEntries(void) {
    LabPCPairMotion *motion = (D_8800EF50.data);
    s32 i;
    s16 half;
    s16 alpha;
    s16 x;
    s16 y;
    LabPCBytePair saved;

    func_88230D80(&half, &alpha);
    if (half >= D_8800EF50.count) {
        alpha = -alpha;
        if (half == D_8800EF50.count) {
            saved = *motion->entries[0];
            *motion->entries[0] = *motion->entries[1];
            *motion->entries[1] = saved;
        }
    }
    Font_SetEnvColor(255, 255, 255, alpha);
    for (i = 0; i != 2; i++) {
        x = i * 311 + 58;
        y = motion->rows[i] * 27 + 128;
        func_8820F74C(x, y, (u8 *)motion->entries[i], motion->entries[i]->second);
    }
}

void func_882318B0(void) {
    func_88005B60(4, LabPC_DrawCrossColumnSwapHighlights, LabPC_DrawCrossColumnSwapEntries, func_8820CE2C);
}
