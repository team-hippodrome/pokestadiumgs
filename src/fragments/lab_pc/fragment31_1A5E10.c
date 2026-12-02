#include "global.h"
#include "fragment31.h"
#include "47580.h"
#include "fragment30_globals.h"


// func_882009D4 uses these count/capacity/data/changed fields at a 12-byte stride.
//@src/fragments/31/fragment31_1736F0.c



extern u8 D_88234630[];

extern void *func_8820137C(void *);

void LabPC_DrawRecordTransferHighlights(void) {
    s32 i;
    s16 x;
    s16 y;
    LabPCRecordTransferMotion *motion = D_8800EF54;

    func_88230E38();
    for (i = 0; i != 2; i++) {
        if (motion->rows[i] != -1) {
            x = motion->columns[i] * 311 + 52;
            y = motion->rows[i] * 27 + 125;
            gDPFillRectangle(D_800D0510++, x, y, x + 223, y + 26);
        }
    }
}

void LabPC_DrawRecordTransferEntries(void) {
    s32 i;
    s16 half;
    s16 alpha;
    s16 x;
    s16 y;
    LabPCRecordTransferMotion *motion = (D_8800EF50.data);

    func_88230D80(&half, &alpha);
    if (half >= D_8800EF50.count) {
        if (D_8800EF50.mode == 18) {
            return;
        }
        alpha *= -1;
        if (half == D_8800EF50.count) {
            switch (D_8800EF50.mode) {
            case 15:
                func_88200458((u32 *)&motion->entries[0], (u32 *)&motion->entries[1]);
                break;
            case 16:
            case 17:
                func_88200320(motion->entries[0], motion->entries[1]);
                for (i = 0; i != 2; i++) {
                    ((LabPCStorageList *)D_88234630)[motion->columns[i] * 2 + 1].changed = 1;
                }
                break;
            case 19:
                motion->entries[0] = func_8820137C(D_882345F4);
                break;
            }
        }
    }
    func_8004972C(255, 255, 255, alpha);
    for (i = 0; i != 2; i++) {
        if (motion->rows[i] != -1 && motion->entries[i] != NULL) {
            x = motion->columns[i] * 311 + 58;
            y = motion->rows[i] * 27 + 128;
            func_882158E4(x, y, motion->entries[i]);
        }
    }
}

extern void func_88005B60(s32, void (*)(void), void (*)(void), void (*)(void));
void func_88232E30(s32 arg0) {
    func_88005B60(arg0, LabPC_DrawRecordTransferHighlights, LabPC_DrawRecordTransferEntries, func_88213E9C);
}
