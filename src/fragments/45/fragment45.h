#ifndef _FRAGMENT45_H_
#define _FRAGMENT45_H_

#include "global.h"

#ifdef VERSION_US

typedef struct Copy34 { s32 words[13]; } Copy34;

typedef struct Fragment45Color {
    /* 0x0 */ u8 unk_0;
    /* 0x1 */ u8 r;
    /* 0x2 */ u8 g;
    /* 0x3 */ u8 b;
} Fragment45Color;

typedef struct TextCallbackColorBytes { u8 bytes[4]; } TextCallbackColorBytes;

typedef struct TextChoiceNodeCopy { s32 unk_words[12]; u16 archive; u16 entry; } TextChoiceNodeCopy;

typedef struct { u16 a; u16 b; } P2;

typedef struct { u8 pad0[4]; s16 a; s16 b; u8 pad8[0x8C]; } F45Row;

typedef struct { void *obj[4]; u8 panel[4][0x78]; } PanelSet;

typedef struct {
    u8 pad[8];
    s16 x;
    s16 y;
} Fragment45B96CState;

typedef struct TextMode8AnswerRow {
    u8 unk_00[144];
    s16 delay_frames;
    s16 correct_chance;
} TextMode8AnswerRow;

#endif


/* Function prototypes */
#ifdef VERSION_US
void func_8AB00020(void);
void func_8AB00084(void);
s32 func_8AB0019C(void);
void func_8AB0026C(s16 arg0, s16 arg1);
void func_8AB003A4(s32 archive);
void func_8AB003C4(s32 entry);
void func_8AB00478(void);
void func_8AB004E0(void);
void func_8AB005B0(void);
void func_8AB01288(void);
void func_8AB012A4(void);
s32 func_8AB01340(s16 arg0);
void func_8AB01728(void);
void func_8AB01ECC_padding(void);
void TextPreview_InitializeModel(s16 species);
void func_8AB01F80(s16 arg0);
void func_8AB01FBC(void);
void TextPreview_DrawRgba16Rect(s16 x, s16 y, s16 width, s16 height, void *image, s16 stride);
void TextPreview_DrawImage80(s32 x, s32 y, u8 *image, s16 lod_fraction);
void TextChoice_ShuffleAndRefresh(void);
void func_8AB029BC(u16 count, u16 start);
void TextReference_BuildShuffledRange(u16 count, u16 start);
s32 func_8AB02BA8(void);
s32 func_8AB02C20(void);
s32 func_8AB02CB4(void);
void TextReference_BuildModeSelection(void);
void * func_8AB02EF8(void);
void func_8AB02FE0(u16 arg0, u8 *arg1, u16 arg2);
void func_8AB03064(u8 *arg0, u16 arg1, u16 arg2);
void func_8AB030BC(u8 *arg0, u16 arg1, u16 arg2, u16 arg3);
#endif
void func_8AB0318C(void);
#ifdef VERSION_US
s32 func_8AB03194(void);
void func_8AB0322C(void);
void func_8AB03394(void);
void TextHighlight_AnimateScales(void);
void func_8AB04038(void);
void func_8AB04210(void);
void func_8AB04AE4(void);
void TextPanels_UpdateVisibility(void);
void TextInterface_DrawMarkers(void);
void func_8AB04ED8(void);
void func_8AB04ED8_padding(void);
s32 func_8AB051AC(s32 arg0);
void func_8AB05254(void);
void TextInterface_RunMainLoop(void);
s32 TextInterface_Run(s32 arg0, u8 *configuration);
void func_8AB05A00(void);
void * func_8AB05B88(void);
void func_8AB06270(void *arg0, u16 arg1);
void * func_8AB080A0(void);
s32 func_8AB092F4(void);
void func_8AB09418(u8 *arg0);
void func_8AB09428(void);
void func_8AB09DCC(void *arg0, s32 arg1);
void func_8AB0A1A4(void);
void * func_8AB0A950(void);
s32 func_8AB0BE4C(void);
void func_8AB0BF70(u8 *arg0);
void func_8AB0BF80(void);
void func_8AB0C7C0(void *arg0, s32 arg1);
void func_8AB0CBCC(void);
void TextMode8_InitCpuAnswerSettings(void);
s32 TextMode8_ChooseCpuAnswerMask(TextMode8AnswerRow *row);
void * func_8AB0D5F4(void);
s32 TextMode8_RevealPromptText(void);
void func_8AB0E9D8(u8 *arg0);
void TextMode8_HandleAnswerInput(void);
s32 func_8AB0EED8(s32 arg0);
s32 func_8AB0F760(s32 arg0, u8 *arg1);
void * func_8AB0F87C(void);
#endif
void func_8AB0FE08(void);

#endif // _FRAGMENT45_H_
