#include "global.h"
#include "fragment31.h"
#include "47580.h"
#include "fragment30_globals.h"




extern void func_8820AAD0(s16, s16, void *);
extern void func_88201CF4(void *, void *);

void LabPC_DrawCrossColumnListSwapHighlights(void) {
    s32 i;
    s16 x;
    s16 y;
    LabPCCrossListSwap *motion = D_8800EF54;

    func_88230E38();
    for (i = 0; i != 2; i++) {
        x = i * 297 + 71;
        y = motion->rows[i] * 27 + 125;
        gDPFillRectangle(D_800D0510++, x, y, x + 197, y + 26);
    }
}

void LabPC_DrawCrossColumnListSwapEntries(void) {
    s32 i;
    s16 half;
    s16 alpha;
    s16 x;
    s16 y;
    LabPCCrossListSwap *motion = (D_8800EF50.data);

    func_88230D80(&half, &alpha);
    if (half >= D_8800EF50.count) {
        alpha = -alpha;
        if (half == D_8800EF50.count) {
            func_88201CF4(motion->lists[0], motion->lists[1]);
            func_8820030C((u32 *)&motion->lists[0], (u32 *)&motion->lists[1]);
        }
    }
    Font_SetEnvColor(255, 255, 255, alpha);
    for (i = 0; i != 2; i++) {
        x = i * 297 + 77;
        y = motion->rows[i] * 27 + 128;
        func_8820AAD0(x, y, (u8 *)motion->lists[i] + 8);
    }
}

extern void func_88005B60(s32, void (*)(void), void (*)(void), void (*)(void));
void func_88231F24(void) {
    func_88005B60(7, LabPC_DrawCrossColumnListSwapHighlights, LabPC_DrawCrossColumnListSwapEntries, func_8820908C);
}
