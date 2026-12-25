#include "global.h"
#include "fragment31.h"
#include "audio_cue_dispatch.h"
#include "fragments/pokemon_lab_support/fragment29.h"
#include "3E40.h"
#include "fragment30_globals.h"


extern s32 func_8821C0B0(void);
extern void func_8822AF00(s8 *);
extern void func_88220AD0(s16, s16);


void func_88230EE0(void) {
    Audio_PlayCue(0x5E);
    if (func_8821C0B0() == 0) {
        func_8822AF00(D_882345F4 + 0x3C);
    } else if (D_88234660 != 0) {
        func_88220AD0(US_JP(0x17C, 0x178), 0x11F);
    } else {
        func_88001900();
        D_880068B4 = 1;
    }
}


extern unk_D_882349C0 *D_882349C0;
void func_88230F5C(void) {
    func_88230E38();
    gDPFillRectangle(D_800D0510++, D_882349C0->x, D_882349C0->y,
                     D_882349C0->x + D_882349C0->width, D_882349C0->y + 20);
}

void func_88230FF4(void) {
    s16 half;
    s16 alpha;

    // Same func_88230D80 outputs as LabPC_DrawMoveFieldValue.
    //@src/fragments/31/fragment31_1A60F0.c
    func_88230D80(&half, &alpha);
    Font_SetActive(4, 1);
    if (half < D_8800EF58) {
        StorageList_DrawCategoryLabel(D_882349C0->x, D_882349C0->y, D_882349C0->unk_00[0], D_882349C0->unk_00[1], alpha);
    } else {
        StorageList_DrawCategoryLabel(D_882349C0->x, D_882349C0->y, (**(u8 ***)D_882345F4)[8], (*(u8 **)D_882345F4)[4], -alpha);
    }
}


void func_882310A0(void) {
    func_88005B60(1, func_88230F5C, func_88230FF4, func_88230EE0);
    D_882349C0 = Util_Malloc(8);
    D_882349C0->unk_00[0] = ((u8 *)**(void ***)D_882345F4)[8];
    D_882349C0->unk_00[1] = ((u8 *)*(void **)D_882345F4)[4];
    D_882349C0->x = func_88216D98(0, 4);
    D_882349C0->y = D_88006890;
    D_882349C0->width = func_88216E28(0, 4);
    D_8800EF54 = D_882349C0;
}
