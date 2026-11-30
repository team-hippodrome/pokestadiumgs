#ifndef _FRAGMENT16_H_
#define _FRAGMENT16_H_

#include "global.h"

#ifdef VERSION_US

typedef struct {
    u8 r;
    u8 g;
    u8 b;
} Fragment16Color;

typedef struct F16State1D58 {
    // State, adjacent control, current selection, target selection.
    s16 controls[4];
    s32 resources[3];
    s16 fill_counter;
    s8 cells[15][20];
} F16State1D58;

typedef struct { s32 a; s32 b; s32 c; s32 d; } Quad800548C4;

typedef struct {
    /* 0x00 */ s16 mode;
    /* 0x02 */ u16 flags;
    /* 0x04 */ s16 counter;
    /* 0x06 */ s16 alpha;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
} Fragment16FadeState;

typedef struct {
    s16 counter;
    s16 alpha;
} Fragment16Fade;

#endif


/* Function prototypes */
void func_82000DE0(void);
#ifdef VERSION_US
void func_82000DE8(void);
void Fragment16_DrawVersionStamp(void);
void Fragment16_DrawSelectionList(void);
void Fragment16_DrawSelectionPopup(void);
void func_82001304(void);
void func_82001344(void);
s32 Fragment16_HandleSelectionInput(void);
s32 func_82001688(void);
s32 Fragment16_HandleListInput(void);
s32 func_8200180C(void);
void func_820019EC(void);
s32 func_82001A78(void);
s32 fragment16_main(s32 arg0, s32 arg1);
void Fragment16_InitGridState(void);
s32 func_82000098(void);
void func_820001F0(s16 *arg0);
void func_820006B8(void);
s32 func_8200070C(void);
void Fragment16_DrawFadingOverlay(void);
void func_82000CB0(void);
void func_82000CE0(void);
s32 func_82000D10(s32 arg0, u8 *arg1);
s32 func_82000D24(s32 arg0, void *arg1);
s32 func_82000D64(s32 arg0, void *arg1);
s32 func_82000D80(s32 arg0, void *arg1);
#endif

#endif // _FRAGMENT16_H_
