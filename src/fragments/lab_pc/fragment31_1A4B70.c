#include "global.h"
#include "fragment31.h"
#include "47580.h"
#include "fragment30_globals.h"


// The midpoint transfers count between columns and updates the source item.

// Lists are exchanged at the midpoint; row -1 suppresses a column highlight.



extern u8 D_88234934;
extern void func_8820AAD0(s16, s16, void *);
extern void func_88201CF4(void *, void *);
void LabPC_DrawQuantityTransferHighlights(void) {
    s32 i;
    s16 x;
    s16 y;
    LabPCQuantityMotion *motion = D_8800EF54;

    func_88230E38();
    for (i = 0; i != 2; i++) {
        x = i * 311 + 52;
        y = motion->rows[i] * 27 + 125;
        gDPFillRectangle(D_800D0510++, x, y, x + 223, y + 26);
    }
}

void LabPC_DrawQuantityTransferEntries(void) {
    LabPCQuantityMotion *motion = (D_8800EF50.data);
    s32 i;
    s16 half;
    s16 alpha;
    s16 x;
    s16 y;

    func_88230D80(&half, &alpha);
    if (half >= D_8800EF50.count) {
        alpha = -alpha;
        if (half == D_8800EF50.count) {
            motion->counts[motion->source_column] -= D_88234934;
            motion->counts[1 - motion->source_column] += D_88234934;
            motion->item->count = motion->counts[motion->source_column];
        }
    }
    func_8004972C(255, 255, 255, alpha);
    for (i = 0; i != 2; i++) {
        if (motion->counts[i] != 0) {
            x = i * 311 + 58;
            y = motion->rows[i] * 27 + 128;
            func_8820F74C(x, y, (u8 *)motion->item, motion->counts[i]);
        }
    }
}

extern void func_88005B60(s32, void (*)(void), void (*)(void), void (*)(void));
void func_88231AE8(void) {
    func_88005B60(5, LabPC_DrawQuantityTransferHighlights, LabPC_DrawQuantityTransferEntries, func_8820CE2C);
}

void LabPC_DrawListSwapHighlights(void) {
    s32 i;
    s16 x;
    s16 y;
    LabPCListSwapMotion *motion = D_8800EF54;

    func_88230E38();
    for (i = 0; i != 2; i++) {
        if (motion->rows[i] != -1) {
            x = motion->column * 297 + 71;
            y = motion->rows[i] * 27 + 125;
            gDPFillRectangle(D_800D0510++, x, y, x + 197, y + 26);
        }
    }
}

void LabPC_DrawListSwapEntries(void) {
    s32 i;
    s16 half;
    s16 alpha;
    s16 x;
    s16 y;
    LabPCListSwapMotion *motion = (D_8800EF50.data);

    func_88230D80(&half, &alpha);
    if (half >= D_8800EF50.count) {
        alpha *= -1;
        if (half == D_8800EF50.count) {
            func_88201CF4(motion->lists[0], motion->lists[1]);
            func_8820030C((u32 *)&motion->lists[0], (u32 *)&motion->lists[1]);
        }
    }
    func_8004972C(255, 255, 255, alpha);
    for (i = 0; i != 2; i++) {
        if (motion->rows[i] != -1) {
            x = motion->column * 297 + 77;
            y = motion->rows[i] * 27 + 128;
            func_8820AAD0(x, y, (u8 *)motion->lists[i] + 8);
        }
    }
}

void func_88231D30(void) {
    func_88005B60(6, LabPC_DrawListSwapHighlights, LabPC_DrawListSwapEntries, func_8820908C);
}
