#ifndef _FRAGMENT19_H_
#define _FRAGMENT19_H_

#include "global.h"
#include "geo.h"

typedef struct F19WipeSetup {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02; // sCursorCup
    /* 0x04 */ s16 unk_04; // sConfirmedCup
    /* 0x06 */ s16 unk_06; // sCursorDivision
    /* 0x08 */ u8 unk_08[0x2C]; // sConfirmedDivision..sCupBgImage, written through their own symbols
    /* 0x34 */ s32 unk_34; // sUiLayoutScript
    /* 0x38 */ s32 unk_38; // sUiTreeRoot
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
} F19WipeSetup; // size = 0x48

typedef struct unk_D_82305EB0 {
    /* 0x00 */ u32 unk_00;
} unk_D_82305EB0; // size = 0x4

typedef struct F19TransitionHeader {
    unk_D_82305EB0 color;
    s16 state;
    s16 unk_06;
} F19TransitionHeader;

typedef struct F19TransitionRows {
    s16 unk_00;
    s16 x_offsets[4];
    s16 unk_0A[4];
    s16 unk_12[4];
    s16 unk_1A[4];
} F19TransitionRows;

typedef struct unk_D_82305A74 {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
    /* 0x10 */ s16 unk_10[4];
    /* 0x18 */ s16 unk_18;
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ s16 unk_1C[4];
} unk_D_82305A74; // size = 0x24

typedef struct F19State5EE4 {
    s16 state;
    s16 unk_02;
} F19State5EE4;

typedef struct unk_D_82305E68_entry {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ f32 unk_04;
} unk_D_82305E68_entry; // size = 0x8

typedef struct {
    s16 timer;
    s16 pad;
    f32 alpha;
} WipeCell_8230010C;

typedef struct {
    s16 state;
    s16 counter;
    s16 reverse;
    s16 pad;
    WipeCell_8230010C cells[15 * 20];
} Wipe_8230010C;

typedef struct unk_D_82305D88_entry {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ u16 state;
    /* 0x04 */ s16 x;
    /* 0x06 */ s16 y;
    /* 0x08 */ s16 size;
    /* 0x0A */ s16 phase;
    /* 0x0C */ s16 timer;
} unk_D_82305D88_entry;

typedef struct unk_func_82301B2C {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ u16 *unk_04;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s16 *unk_0C;
} unk_func_82301B2C;

typedef struct {
    u8 pad[0x28];
    Color_RGBA8 env;
    Color_RGBA8 prim;
} Node19;

typedef struct F19Node {
    s16 kind;
    s16 index;
    u8 *data;
    u8 unk_08[8];
} F19Node; // size = 0x10

typedef struct Rec_823053A8 {
    u8 obj[0x168];
    u8 obj2[0x168];
    void *unk_2D0;
    s16 unk_2D4;
    s16 unk_2D6;
    s16 unk_2D8;
    s16 unk_2DA;
    s16 unk_2DC;
    s16 unk_2DE;
    s16 unk_2E0;
    s16 unk_2E2;
    s16 unk_2E4;
    s16 unk_2E6;
    s16 unk_2E8;
    s16 unk_2EA;
    s16 unk_2EC;
    s16 unk_2EE;
} Rec_823053A8;

/* Function prototypes */
void CupSelect_InitBgWipeState(void);
s32 CupSelect_IsBgWipeIdle(void);
s32 CupSelect_IsBgWipeComplete(void);
void CupSelect_StepBgWipeGrid(Wipe_8230010C *w);
void CupSelect_UpdateBgWipe(void);
void CupSelect_DrawBgWipeGrid(s16 *arg0);
void CupSelect_StartRowSlideIn(void);
void CupSelect_StartRowSlideOut(void);
s32 CupSelect_AreRowsHidden(void);
s32 CupSelect_AreRowsShown(void);
void CupSelect_UpdateRowSlide(void);
void CupSelect_ResetInfoWindow(void);
void CupSelect_OpenInfoWindow(void);
void CupSelect_CloseInfoWindow(void);
s32 CupSelect_IsInfoWindowClosed(void);
void CupSelect_UpdateInfoWindow(void);
void CupSelect_ClearBadgeGlints(void);
void * CupSelect_SpawnBadgeGlint(s32 arg0, s32 arg1, s16 arg2);
void CupSelect_DrawGlintSprite(s32 arg0, s32 arg1, s16 arg2);
s32 CupSelect_GetDivisionCursor(void);
s32 CupSelect_NodeIndexToCupSlot(s32 value);
s32 CupSelect_WindowColorNodeCallback(s32 arg0, s32 arg1);
void CupSelect_DrawWindowInteriorFill(s32 x, s32 y, s32 width, s32 height);
void CupSelect_CalcUnlockedDivisions(u8 *arg0);
void CupSelect_LoadClearedCupMasks(u8 *arg0);
void CupSelect_InitScreen(s32 arg0, s32 arg1);
void CupSelect_FlushQueuedText(void);
void CupSelect_DrawRowBarStrip(s32 x, s32 y, s32 width, s32 height, Color_RGB8 *color, s32 flip);
void CupSelect_DrawNineSliceBorder(s32 x, s32 y, s32 width, s32 height);
void CupSelect_DrawFrame(void);
s32 CupSelect_IsEntryWipeFinished(void);
s32 CupSelect_HandleCupInput(void);
s32 CupSelect_WaitRulesExitReady(void);
s32 CupSelect_UpdateConfirmBgWipe(void);
s32 CupSelect_StepStateMachine(s32 arg0, s32 arg1);
s32 CupSelect_PackSelectionResult(void);
void CupSelect_Main(s32 arg0, s8 *arg1);
void CupSelect_UpdateBannerSlide(u8 *arg0);
s32 CupSelect_BannerPlateNodeCallback(s32 arg0, S1_unk_D_86002F58_004_000 *arg1);
s32 CupSelect_BannerLabelNodeCallback(s32 arg0, S1_unk_D_86002F58_004_000 *arg1);
s32 CupSelect_DrawBannerPlateCallback(s32 arg0, s32 arg1);
s32 CupSelect_DrawBannerLabelCallback(s32 arg0, s32 arg1);
s32 CupSelect_DrawBannerCursorCallback(s32 arg0, s32 arg1);
void CupSelect_InitBanners(void);
void CupSelect_StepBannersSlideIn(u8 *arg0);
void CupSelect_UpdateBanners(void);
void CupSelect_ConfigureBanners(u16 arg0, s32 arg1);
void CupSelect_StartBannersSlideIn(void);
void CupSelect_StartBannersSlideOut(void);
void CupSelect_StartBannersConfirmExit(void);
s32 CupSelect_AreBannersHidden(void);


void CupSelect_StartBgWipe(s32 arg0);
void CupSelect_UpdateAndDrawBadgeGlints(void);
s32 CupSelect_CupLogoNodeCallback(s32 arg0, u8 *arg1);
s32 CupSelect_RowBarNodeCallback(s32 arg0, u8 *arg1);
s32 CupSelect_RulesButtonNodeCallback(s32 arg0, u8 *arg1);
s32 CupSelect_CupDescTextNodeCallback(s32 arg0, u8 *arg1);
s32 CupSelect_CupNameTextNodeCallback(s32 arg0, u8 *arg1);
s32 CupSelect_CupLevelTextNodeCallback(s32 arg0, u8 *arg1);
s32 CupSelect_CupPreviewImageNodeCallback(s32 arg0, u8 *arg1);
s32 CupSelect_CursorHandNodeCallback(s32 arg0, u8 *arg1);
s32 CupSelect_ClearedBadgeNodeCallback(s32 arg0, u8 *arg1);
s32 CupSelect_ImageWindowFrameNodeCallback(s32 arg0, u8 *arg1);
s32 CupSelect_DescWindowFrameNodeCallback(s32 arg0, s16 *arg1);
s32 CupSelect_RunScreenLoop(s32 arg0, s32 arg1);
void CupSelect_AddVec2s(Vec2s *arg0, Vec2s *arg1, Vec2s *arg2);
s32 CupSelect_ComputeHighlightPulse(u32 arg0);
s32 CupSelect_BannerCursorNodeCallback(s32 arg0, S1_unk_D_86002F58_004_000 *arg1);
void CupSelect_DrawBannerSprite(s32 x, s32 y, void *texture, u8 *colorTop, u8 *colorBottom, s32 alpha);
void CupSelect_DrawCursorGlowSprite(s32 x, s32 y, void *texture, void *colorTop, void *colorBottom, s32 alpha);
void CupSelect_StepBannersConfirmExit(u8 *arg0);


extern s16 sCupSelectStateWords[];
extern s32 sSelectedRulesData;
extern Vec2s sSelectedBannerPos;

#endif // _FRAGMENT19_H_
