#ifndef _FRAGMENT19_H_
#define _FRAGMENT19_H_

#include "global.h"
#include "geo.h"

/* Runtime setup and selection state block at 0x82305E68 (size = 0x48). */
typedef struct CupSelectSetup {
    /* 0x00 */ s16 delayFrames;
    /* 0x02 */ s16 cursorCup;           // 0 = Little, 1 = Poke, 2 = Prime, 3 = Challenge
    /* 0x04 */ s16 confirmedCup;        // 0..3 = confirmed, -1 = B cancel, -2 = R rules
    /* 0x06 */ s16 cursorDivision;      // 0 = Poke, 1 = Great, 2 = Ultra, 3 = Master Ball
    /* 0x08 */ u8 rawFields_08[0x2C];   // sConfirmedDivision..sCupBgImage, accessed via own symbols
    /* 0x34 */ s32 uiLayoutScript;      // Loaded UI script 0x72
    /* 0x38 */ s32 uiTreeRoot;          // Instantiated UI node tree
    /* 0x3C */ s32 infoWindowColorNode; // Cached 'wi_c' node pointer
    /* 0x40 */ s32 selectedRulesData;   // Battle rules record passed to fragment 83
    /* 0x44 */ s32 geoRootNode;         // 3D scene root for division banners
} CupSelectSetup; // size = 0x48

/* Packed RGBA8888 word used for struct-copied UI text colors. */
typedef struct CupSelectColorWord {
    /* 0x00 */ u32 rgba;
} CupSelectColorWord; // size = 0x4

/* Header at 0x82305EB0 controlling cup-label slide-in/out and yellow highlight color. */
typedef struct CupSelectCupLabelSlideHeader {
    /* 0x00 */ CupSelectColorWord highlightColor; // #FFFF00FF when selected
    /* 0x04 */ s16 state;                         // 0 = hidden, 1 = slide-in, 2 = shown, 3 = slide-out
    /* 0x06 */ s16 labelsStarted;                   // -1..4 staggered launch threshold
} CupSelectCupLabelSlideHeader; // size = 0x8

/* Per-label animation tracks at 0x82305EB8 for the four cup ribbons. */
typedef struct CupSelectCupLabelSlideTracks {
    /* 0x00 */ s16 frameCounter;
    /* 0x02 */ s16 xOffsets[4]; // horizontal offset added to each row's nodes
    /* 0x0A */ s16 slideTimers[4]; // -1 until the row starts
    /* 0x12 */ s16 alphas[4]; // 0..255, the row text's alpha
    /* 0x1A */ s16 fadeTimers[4];
} CupSelectCupLabelSlideTracks; // size = 0x22

/* Static metadata table entry for each of the four Stadium cups (size = 0x24). */
typedef struct CupSelectCupEntry {
    /* 0x00 */ s16 cupId;             // 0 = Little, 1 = Poke, 3 = Prime, 2 = Challenge
    /* 0x02 */ s16 maxDivisions;      // 1 (Little/Prime) or 4 (Poke/Challenge)
    /* 0x04 */ s16 descTextEntry;     // Text archive 0x2E entry (8..11)
    /* 0x06 */ s16 previewImageEntry; // Image archive 0x4A entry (0..3)
    /* 0x08 */ s16 bgWallpaperId;     // Cup embossed wallpaper file ID (8..11)
    /* 0x0A */ s16 useFadeExit;       // 0 = 15x20 tile wipe, 1 = black fade (Challenge Cup)
    /* 0x0C */ s16 slideOrder;        // 0..3 staggered slide-in order
    /* 0x0E */ s16 slideStartX;       // +640 (right) or -640 (left)
    /* 0x10 */ s16 neighbors[4];      // Up, Down, Left, Right neighbor cup index (-1 = none)
    /* 0x18 */ s16 glintOffsetX;      // Trophy sparkle X offset from trophy origin
    /* 0x1A */ s16 glintOffsetY;      // Trophy sparkle Y offset from trophy origin
    /* 0x1C */ s16 glintPhases[4];    // Starting 16-bit cosine phase per trophy bit
} CupSelectCupEntry; // size = 0x24

/* Adjacent-halfword wipe header pinned at 0x82305EE4. */
typedef struct CupSelectBgWipeHeader {
    /* 0x00 */ s16 state;
    /* 0x02 */ s16 counter;
} CupSelectBgWipeHeader; // size = 0x4

/* One cell of the 15x20 screen-wipe mosaic grid (32x32 px per cell). */
typedef struct CupSelectBgWipeCell {
    /* 0x00 */ s16 timer;
    /* 0x02 */ s16 pad;
    /* 0x04 */ f32 alpha;
} CupSelectBgWipeCell; // size = 0x8

/* Full 15x20 alternating-row tile background wipe state at 0x82305EE4. */
typedef struct CupSelectBgWipe {
    /* 0x00 */ s16 state;   // 0 = idle, 1 = active, 2 = covered
    /* 0x02 */ s16 counter;
    /* 0x04 */ s16 reverse; // 0 = forward to cup wallpaper, 1 = reverse to Stadium map
    /* 0x06 */ s16 pad;
    /* 0x08 */ CupSelectBgWipeCell cells[15 * 20];
} CupSelectBgWipe; // size = 0x968

/* One twinkling yellow star particle in the 16-slot cleared-trophy glint pool at 0x82305D88. */
typedef struct CupSelectTrophyGlint {
    /* 0x00 */ s16 visible;
    /* 0x02 */ u16 state; // 0 = free, 1 = pulsing, 2 = waiting
    /* 0x04 */ s16 x;
    /* 0x06 */ s16 y;
    /* 0x08 */ s16 size;
    /* 0x0A */ s16 phase;
    /* 0x0C */ s16 timer;
} CupSelectTrophyGlint; // size = 0xE

/* Per-trophy UI callback context for cleared cups ('b_cp', 'ni_0'..'ch_3'). */
typedef struct CupSelectTrophyContext {
    /* 0x00 */ s16 cupSlot; // row of sCupEntries
    /* 0x02 */ s16 trophyBit; // level bit tested in *clearMask
    /* 0x04 */ u16 *clearMask; // gCupSelect.clearedCupMasks[cupSlot]
    /* 0x08 */ s16 baseX; // the node's position when attached
    /* 0x0A */ s16 baseY;
    /* 0x0C */ s16 *glintVisible; // CupSelect_SpawnTrophyGlint's sTrophyGlints entry, or NULL
} CupSelectTrophyContext; // size = 0x10

/* Color-channel slice of the UI node 'wi_c' read by CupSelect_DescWindowFrameNodeCallback. */
typedef struct CupSelectColorNode {
    /* 0x00 */ u8 pad[0x28];
    /* 0x28 */ Color_RGBA8 env;
    /* 0x2C */ Color_RGBA8 prim;
} CupSelectColorNode; // size = 0x30

/* Header of the 3D ball-class division banner controller at 0x82306AF8. */
typedef struct CupSelectBannerHeader {
    /* 0x00 */ s16 unlockedCount;
    /* 0x02 */ s16 state; // 0 = hidden, 1 = slide-in, 2 = shown, 3 = cancel out, 4 = confirm split
    /* 0x04 */ s16 style; // 1 = Poke Cup, 2 = Challenge Cup
    /* 0x06 */ s16 timer;
} CupSelectBannerHeader; // size = 0x8

/* One 3D ball-class medallion banner (Poke/Great/Ultra/Master Ball) in sDivisionBanners[4]. */
typedef struct CupSelectBanner {
    /* 0x000 */ u8 plateObj[0x168]; // geo layout sBannerPlateGeoLayout, callback CupSelect_BannerPlateNodeCallback
    /* 0x168 */ u8 labelObj[0x168]; // geo layout sBannerLabelGeoLayout, callback CupSelect_BannerLabelNodeCallback
    /* 0x2D0 */ void *labelTexture; // ResourceManager_GetTexture(sBannerLabelTextureIds[i]): the level number drawn by CupSelect_DrawBannerLabelCallback
    /* 0x2D4 */ s16 state;   // 0 = hidden, 1 = slide-in, 2 = idle, 3 = cancel out, 4 = confirm split
    /* 0x2D6 */ s16 timer;
    /* 0x2D8 */ s16 unk_2D8; // Cleared in CupSelect_InitBanners; never read
    /* 0x2DA */ s16 rotZ; // copied to the models' z rotation
    /* 0x2DC */ s16 index;   // 0..3 (banner 0 skips landing SFX 0xB0, triggers split-exit SFX 0xB2)
    /* 0x2DE */ Vec2s offset; // current slide offset
    /* 0x2E2 */ Vec2s basePos; // sBannerBasePositions[i]
    /* 0x2E6 */ Vec2s slideFrom;
    /* 0x2EA */ Vec2s slideTo;
    /* 0x2EE */ s16 pad_2EE;
} CupSelectBanner; // size = 0x2F0

/* Function prototypes */
void CupSelect_InitBgWipeState(void);
s32 CupSelect_IsBgWipeIdle(void);
s32 CupSelect_IsBgWipeComplete(void);
void CupSelect_StepBgWipeGrid(CupSelectBgWipe *w);
void CupSelect_UpdateBgWipe(void);
void CupSelect_DrawBgWipeGrid(s16 *arg0);
void CupSelect_StartCupLabelSlideIn(void);
void CupSelect_StartCupLabelSlideOut(void);
s32 CupSelect_AreCupLabelsHidden(void);
s32 CupSelect_AreCupLabelsShown(void);
void CupSelect_UpdateCupLabelSlide(void);
void CupSelect_ResetInfoWindow(void);
void CupSelect_OpenInfoWindow(void);
void CupSelect_CloseInfoWindow(void);
s32 CupSelect_IsInfoWindowClosed(void);
void CupSelect_UpdateInfoWindow(void);
void CupSelect_ClearTrophyGlints(void);
void * CupSelect_SpawnTrophyGlint(s32 arg0, s32 arg1, s16 arg2);
void CupSelect_DrawGlintSprite(s32 arg0, s32 arg1, s16 arg2);
s32 CupSelect_GetDivisionCursor(void);
s32 CupSelect_NodeIndexToCupSlot(s32 value);
s32 CupSelect_WindowColorNodeCallback(s32 arg0, s32 arg1);
void CupSelect_DrawWindowInteriorFill(s32 x, s32 y, s32 width, s32 height);
void CupSelect_CalcUnlockedDivisions(u8 *arg0);
void CupSelect_LoadClearedCupMasks(u8 *arg0);
void CupSelect_InitScreen(s32 arg0, s32 arg1);
void CupSelect_FlushQueuedText(void);
void CupSelect_DrawCupLabelBarStrip(s32 x, s32 y, s32 width, s32 height, Color_RGB8 *color, s32 flip);
void CupSelect_DrawNineSliceBorder(s32 x, s32 y, s32 width, s32 height);
void CupSelect_DrawFrame(void);
s32 CupSelect_IsEntryWipeFinished(void);
s32 CupSelect_HandleCupInput(void);
s32 CupSelect_WaitRulesExitReady(void);
s32 CupSelect_UpdateConfirmBgWipe(void);
s32 CupSelect_StepStateMachine(s32 arg0, s32 arg1);
s32 CupSelect_PackSelectionResult(void);
void CupSelect_Main(s32 arg0, s8 *arg1);
void CupSelect_UpdateBannerSlide(CupSelectBanner *banner);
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
void CupSelect_UpdateAndDrawTrophyGlints(void);
s32 CupSelect_StadiumDetailNodeCallback(s32 arg0, u8 *arg1);
s32 CupSelect_CupLabelBarNodeCallback(s32 arg0, u8 *arg1);
s32 CupSelect_RulesButtonNodeCallback(s32 arg0, u8 *arg1);
s32 CupSelect_CupDescTextNodeCallback(s32 arg0, u8 *arg1);
s32 CupSelect_CupNameTextNodeCallback(s32 arg0, u8 *arg1);
s32 CupSelect_CupLevelTextNodeCallback(s32 arg0, u8 *arg1);
s32 CupSelect_CupPreviewImageNodeCallback(s32 arg0, u8 *arg1);
s32 CupSelect_CursorHandNodeCallback(s32 arg0, u8 *arg1);
s32 CupSelect_ClearedTrophyNodeCallback(s32 arg0, u8 *arg1);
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
