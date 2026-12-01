#ifndef _FRAGMENT45_H_
#define _FRAGMENT45_H_

#include "global.h"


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


/* Function prototypes */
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
void func_8AB0318C(void);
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
void func_8AB0FE08(void);


s16 func_8AB001D8(s16 arg0);
s32 func_8AB002F8(s16 arg0, s16 arg1);
void func_8AB00858(s32 arg0, s32 arg1);
void func_8AB009E0(s32 arg0, s32 arg1);
void func_8AB00B98(u8 *arg0, u32 arg1);
void func_8AB00BA4(s32 event, s32 parameter, s32 variant);
void func_8AB00BC4(s16 arg0, s16 arg1, s16 arg2, u8 arg3, u8 arg4, u8 arg5);
void func_8AB00FF8(s16 arg0, s16 arg1);
void func_8AB01140(s16 arg0, s16 arg1);
void func_8AB0130C(s16 arg0);
void func_8AB01414(s16 arg0);
void func_8AB01454(s16 arg0);
void func_8AB016E4(u8 arg0);
void func_8AB019B8(s16 arg0, s16 arg1, void *arg2);
s32 func_8AB01C88(s32 arg0, u8 *arg1);
void func_8AB0234C(void);
void TextReference_BuildShuffledPairs(u16 count, u16 start);
u8 * TextReference_GetText(u8 *references, u16 entry_index);
void TextRow_SetOrangeState(s16 row_index);
void func_8AB03DFC(s16 arg0, s16 arg1);
void func_8AB04EE8(s32 arg0);
s32 func_8AB05A6C(s32 arg0, u8 *arg1);
s32 func_8AB062C4(s32 arg0);
void func_8AB064C4(s32 arg0);
s32 func_8AB06650(s32 arg0);
s32 func_8AB066B4(s32 arg0);
s32 func_8AB06718(s32 arg0);
s32 func_8AB0683C(s32 arg0);
s32 func_8AB0699C(s32 arg0);
int func_8AB06AE8(s32 arg0);
s32 func_8AB06D78(s32 arg0);
s32 func_8AB07128(s32 arg0);
s32 func_8AB072EC(s32 arg0);
s32 func_8AB073F4(s32 arg0);
s32 func_8AB07538(s32 arg0);
s32 func_8AB07A34(s32 arg0);
s32 func_8AB07C34(s32 arg0);
s32 func_8AB07DC4(s32 arg0);
s32 func_8AB07E6C(s32 arg0);
s32 func_8AB07F80(s32 arg0);
s32 func_8AB0896C(s32 arg0);
void func_8AB08B14(s32 arg0);
s32 func_8AB08C6C(s32 arg0);
s32 func_8AB08CD0(s32 arg0);
s32 func_8AB08D3C(s32 arg0);
s32 func_8AB08DBC(s32 arg0);
s32 func_8AB08F58(s32 arg0);
s32 func_8AB090B8(s32 mode);
s32 func_8AB099BC(s32 arg0);
s32 func_8AB09A28(s32 arg0);
s32 func_8AB09BD8(s32 arg0);
s32 func_8AB09E28(s32 phase);
s32 func_8AB09FC4(s32 arg0);
s32 func_8AB0A074(s32 arg0);
s32 func_8AB0A2D8(s32 arg0);
s32 func_8AB0A720(s32 arg0);
s32 func_8AB0A8D4(s32 arg0);
s32 func_8AB0B24C(s32 arg0);
void func_8AB0B3F4(s32 arg0);
s32 func_8AB0B54C(s32 arg0);
s32 func_8AB0B5E0(s32 arg0);
s32 func_8AB0B67C(s32 arg0);
s32 func_8AB0B6E0(s32 arg0);
s32 func_8AB0B74C(s32 arg0);
s32 func_8AB0B7CC(s32 arg0);
s32 func_8AB0B96C(s32 arg0);
s32 func_8AB0BACC(s32 arg0);
s32 func_8AB0C414(s32 arg0);
s32 func_8AB0C5CC(s32 arg0);
s32 func_8AB0C7FC(s32 arg0);
s32 func_8AB0C9B8(s32 arg0);
s32 func_8AB0CA58(s32 arg0);
s32 func_8AB0CD00(s32 arg0);
s32 func_8AB0D08C(s32 arg0);
s32 func_8AB0D20C(s32 arg0);
s32 TextMode8_UpdateState(s32 state);
void TextMode8_DrawState(s32 state);
s32 func_8AB0E21C(s32 arg0);
s32 func_8AB0E280(s32 arg0);
s32 func_8AB0E2EC(s32 arg0);
s32 TextMode8_HandlePromptState(s32 phase);
s32 func_8AB0E4BC(s32 arg0);
s32 TextMode8_HandlePrePromptState(s32 phase);
s32 func_8AB0EF44(s32 arg0);
s32 func_8AB0F0A8(s32 arg0);
void func_8AB0F29C(u8 *arg0, s32 arg1);
s32 TextMode8_HandleRowCleanupState(s32 phase);
s32 func_8AB0F484(s32 arg0);
s32 func_8AB0F518(s32 arg0);
s32 func_8AB0F5F8(s32 arg0);
s32 func_8AB0FE10(s32 arg0);
void func_8AB0FF40(s32 state);
s32 func_8AB1007C(s32 arg0);
s32 func_8AB100E0(s32 arg0);
s32 func_8AB10144(s32 arg0);
s32 func_8AB10248(s32 arg0);
s32 func_8AB103B0(s32 arg0);
s32 func_8AB104FC(s32 mode);
s32 func_8AB1075C(s32 arg0);
s32 func_8AB10AD0(s32 arg0);
s32 func_8AB10D30(s32 arg0);
s32 func_8AB10DE4(s32 arg0);
s32 func_8AB10F14(s32 arg0);


extern s16 D_8AB12690;
extern s16 D_8AB12692;
extern s16 D_8AB1269C;
extern u8 D_8AB126A8[];
extern u8 D_8AB127A8[];
extern s32 D_8AB12D50;
extern s32 D_8AB12DE4;
extern s32 D_8AB12E78;
extern u8 D_8AB12F00[];
extern u8 D_8AB14268[];
extern u8 D_8AB14278[];
extern u8 D_8AB14458[];
extern s16 D_8AB14668;
extern s16 D_8AB1466A;
extern s16 D_8AB17238;
extern void *D_8AB1725C;

#endif // _FRAGMENT45_H_
