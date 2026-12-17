#ifndef _FRAGMENT17_H_
#define _FRAGMENT17_H_

#include "global.h"
#include "geo.h"

typedef struct Fragment17AnimKeys {
    /* 0x0 */ s16 unk_0;
    /* 0x2 */ s16 count;
    /* 0x4 */ s16 *keys;
} Fragment17AnimKeys; // size = 0x8

typedef struct Fragment17SlideState {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 *unk_08;
    /* 0x0C */ u8 *unk_0C;
    /* 0x10 */ u8 *unk_10;
    /* 0x14 */ u8 *unk_14;
    /* 0x18 */ u8 *unk_18;
    /* 0x1C */ void *unk_1C;
    /* 0x20 */ void *unk_20;
    /* 0x24 */ s16 unk_24;
} Fragment17SlideState;

typedef struct F822006CC_Particle {
    s16 unk0;
    s16 unk2;
    f32 unk4;
    s16 unk8;
    s16 unkA;
} F822006CC_Particle;

typedef struct Func82201460Record {
    s16 active;
    s16 unk02;
    u16 flags;
    s16 unk06;
    s16 unk08;
    s16 unk0A;
    s32 unk0C;
    f32 unk10;
    f32 unk14;
    s16 x;
    s16 y;
    s16 dx;
    s16 dy;
} Func82201460Record;

typedef struct Func822011ACSprite {
    u16 width;
    u16 height;
    u8 format;
    u8 size;
} Func822011ACSprite;

typedef struct F822015B4_Entry {
    /* 0x00 */ u8 unk_00; // func_8005D8CC(port)
    /* 0x01 */ u8 unk_01; // func_8005D92C(port)
    /* 0x02 */ u8 unk_02; // func_8005D948(port)
    /* 0x03 */ u8 unk_03; // func_8005DDD4(port)
    /* 0x04 */ u8 connected; // bit `port` of func_800060E8's controller bits
    /* 0x05 */ u8 status; // AreaSelect_GetGbPortStatus(entry)
    /* 0x06 */ u16 unk_06; // first halfword of func_8005D9E0's buffer
    /* 0x08 */ s8 name[12]; // string after it
} F822015B4_Entry;

typedef struct { u8 pad[4]; } F82201960_Blob;

typedef struct { s16 x; s16 y; s16 w; s16 h; } F82201C70_Rect;

typedef struct { s16 mode; s16 flags; F82201C70_Rect current; F82201C70_Rect saved; s16 k0; s16 k1; s16 k2; s16 k3; Vec2s currentPair; Vec2s savedPair; s16 z0; s16 z1; } F82201C70_State;

typedef struct { u8 pad00[8]; F82201C70_Rect rect; u8 pad10[0x18]; Vec2s pair; } F82201C70_Input;

typedef struct { Vec2s origin; s16 w; s16 h; } F82201C70_NestedRect;

typedef struct { s16 mode; s16 flags; F82201C70_NestedRect current; F82201C70_NestedRect saved; s16 k0; s16 k1; s16 k2; s16 k3; Vec2s currentPair; Vec2s savedPair; s16 z0; s16 z1; } F82201C70_NestedState;

typedef struct { u8 c[4]; } F17ColorWord2E0C;

typedef struct F82202FC8_Record { u8 pad0[5]; u8 type; u8 pad6[2]; u8 payload[12]; } F82202FC8_Record;

typedef struct { s16 f0; s16 f2; } E368;

typedef struct { u8 pad[0x36]; s16 f36; s16 f38; s16 f3A; } E378;

typedef struct F17TransitionState {
    s16 state;
    s16 unk_02;
} F17TransitionState;

typedef struct { s16 a; s16 b; } Pair16_b2;

typedef struct { s32 unk_0; } unk_func_82205E04_word;

typedef union unk_func_822061A8_color {
    u32 word;
    struct {
        u8 r;
        u8 g;
        u8 b;
        u8 a;
    } rgba;
} unk_func_822061A8_color;

typedef struct F17SceneHeader {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ u16 flags; // bit 0 is tested by AreaSelect_GateNodeCb and AreaSelect_DrawScene
    /* 0x04 */ s16 unk_04;
    /* 0x08 */ void *unk_08;
} F17SceneHeader; // size = 0xC

typedef struct F17ScenePair {
    /* 0x00 */ s32 unk_00; // sMobileStadiumVisible, tested by AreaSelect_MobileIconNodeCb
    /* 0x04 */ s32 unk_04;
} F17ScenePair; // size = 0x8

typedef struct F17FadeClipRectangle {
    s16 x;
    s16 y;
    s16 width;
    s16 height;
} F17FadeClipRectangle;

typedef struct F17FadeClipBuffer {
    s16 count;
    F17FadeClipRectangle rectangles[100];
} F17FadeClipBuffer;

typedef struct F17FadeRenderState {
    s32 resource;
    s16 alpha;
    s16 timer;
    s16 countdown;
    s16 active_buffer;
    F17FadeClipBuffer buffers[2];
} F17FadeRenderState;

typedef struct Fragment17ChoiceEntry {
    s32 enabled;
    u8 unk_04[24];
} Fragment17ChoiceEntry;

typedef struct Fragment17TextureHeader {
    u16 width;
    u16 height;
    u8 format;
    u8 size;
    u8 unk_06[2];
} Fragment17TextureHeader;

typedef struct Fragment17TextureRecord {
    u8 model[360];
    void *layout;
    Fragment17TextureHeader *texture;
    s16 tile_count;
    s16 tile_height;
} Fragment17TextureRecord;

typedef s32 (*Fragment17NodeCallback)(s32, void *);

typedef struct unk_func_8220AC64_pair { s16 unk_00; s16 unk_02; } unk_func_8220AC64_pair;

typedef struct Fragment17TransitionModelRecord {
    u8 model[360];
    void *layout;
    u8 unk_16C[4];
} Fragment17TransitionModelRecord;

typedef struct {
    f32 unk00;
    f32 unk04;
    f32 unk08;
    f32 unk0C;
    f32 unk10;
    f32 unk14;
} Unk18;

typedef struct Fragment17SpriteSlot {
    f32 center_x;
    f32 center_y;
    f32 scale_x;
    f32 scale_y;
    u32 unk_10;
    u32 unk_14;
} Fragment17SpriteSlot;

typedef struct F17OverlayHeader {
    /* 0x00 */ s16 state;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 x;
    /* 0x06 */ s16 y;
} F17OverlayHeader; // size = 0x8

typedef struct F17State10C32 {
    s16 state;
    s16 unk_02;
    s16 unk_04;
} F17State10C32;

typedef struct Fragment17Slot {
    s16 state;
    s16 counter;
    s16 unk_04;
    s16 unk_06;
    s32 resource;
    s16 unk_0C;
    s16 unk_0E;
    f32 unk_10;
    f32 unk_14;
} Fragment17Slot;

typedef struct Fragment17SlotPool {
    u32 unk_00;
    Fragment17Slot slots[8];
} Fragment17SlotPool;

typedef struct Fragment17SlotFrame {
    s16 resource_id;
    s16 unk_02;
    f32 unk_04;
    f32 unk_08;
} Fragment17SlotFrame;

typedef struct Fragment17Panel {
    s16 mode;
    s16 state;
    s16 counter;
    Vec2s pair_06;
    Vec2s pair_0A;
    Vec2s pair_0E;
    Vec2s pair_12;
} Fragment17Panel;

typedef struct Fragment17MenuPrefix {
    s16 enabled;
    s16 state;
    s16 counter;
    s16 selected_panel;
    s16 result;
    s16 selection;
    s16 secondary_selection;
} Fragment17MenuPrefix;

/* Function prototypes */
s32 AreaSelect_MaikoSlideNodeCb(s32 arg0, void *arg1);
s32 AreaSelect_MaikoFaceAnimNodeCb(s32 arg0, void *arg1);
s32 AreaSelect_GetExitCode(void);
void AreaSelect_Main(u32 arg0, s32 arg1);
s32 AreaSelect_GetGen1GlowColor(u8 *arg0, u16 arg1);
s32 AreaSelect_FindFreeGbParticleSlot(void *arg0);
void AreaSelect_InitGbParticle(F822006CC_Particle *arg0, s32 arg1, s32 arg2);
void AreaSelect_UpdateGbParticles(u8 *arg0);
void AreaSelect_ClearGbParticles(u8* arg0);
s32 AreaSelect_AreGbParticlesFinished(void);
void AreaSelect_InitGbGlowSystem(void);
s32 AreaSelect_IsGen1GameId(s32 a0);
void AreaSelect_StartGbBurstGlow(u8 *arg0, u8 arg1);
void AreaSelect_DrawGbGlowHalo(s32 arg0, s32 arg1, f32 arg2, s32 arg3, s32 arg4);
void AreaSelect_DrawGbGlowEffect(Func82201460Record *arg0);
void AreaSelect_SetBgClipRect(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 AreaSelect_GetGbPortStatus(u8 *arg0);
s32 AreaSelect_IsGbPortVisible(void *arg0);
s32 AreaSelect_ScanGbPorts(void);
void AreaSelect_UpdatePortAnimIdle(u8* arg0);
s32 AreaSelect_StartCartArcAnim(s16 *arg0);
void AreaSelect_UpdateCartArcAnim(u8 *arg0);
void AreaSelect_UpdatePortAnimBob(u8 *arg0);
s32 AreaSelect_AreAllPortAnimsDone(void);
void AreaSelect_InitWindowMorph(F82201C70_State *arg0, F82201C70_Input *arg1);
s32 AreaSelect_StartWindowMorph(void *arg0);
s32 AreaSelect_UpdateWindowMorph(u8 *arg0);
s32 AreaSelect_GetLeftCartSpriteIdx(s32 arg0);
s32 AreaSelect_GetCartSpriteIdx(s32 arg0, s32 arg1);
s32 AreaSelect_MessageWindowNodeCb(s32 arg0, F82201C70_Input *arg1);
void AreaSelect_DrawPortErrorTexts(void);
void AreaSelect_InitGbCheckIntro(void);
s32 AreaSelect_UpdateGbCheckIntro(void);
s32 AreaSelect_PollGbCheckInput(void);
void AreaSelect_StartGbCheckExit(void);
void AreaSelect_StartGbCheckCancel(void);
void AreaSelect_RunGbCheckLoop(void);
void AreaSelect_InitMessageWindowAnim(s16 *arg0);
void AreaSelect_UpdateMessageWindowAnim(void);
void AreaSelect_DrawMessageAndSubmenu(void);
void AreaSelect_ResetMobileFlashState(s16 *arg0);
void AreaSelect_StartMobileFlash(void);
s32 AreaSelect_CalcStripHeight(s32 arg0, s32 arg1);
s32 AreaSelect_DivCeil(s32 arg0, s32 arg1);
void AreaSelect_RenderGateTexture(s32 arg0);
s32 AreaSelect_OptionTextColorCb(s32 mode, void *node);
s32 AreaSelect_GateNodeCb(s32 arg0, u8 *arg1);
s32 AreaSelect_SubmenuPageNodeCb(s32 arg0, void *arg1);
s32 AreaSelect_PlayerModeIconNodeCb(s32 arg0, void *arg1);
void AreaSelect_MobileIconNodeCb(s32 arg0, void *arg1);
void AreaSelect_MobileFlashNodeCb(s32 arg0);
void AreaSelect_InitFadeState(void);
s32 AreaSelect_StepBackdropFade(void);
s32 AreaSelect_CalcTextureStripHeight(s32 arg0);
s32 AreaSelect_SlowkingPartGeoCb(s32 mode, S1_unk_D_86002F58_004_000 *node);
s32 AreaSelect_MarillPartDrawCb(s32 mode, S1_GraphNode *node);
s32 AreaSelect_SentretPartGeoCb(s32 mode, S1_unk_D_86002F58_004_000 *node);
s32 AreaSelect_SentretPartDrawCb(s32 mode, S1_GraphNode *node);
void AreaSelect_DrawScene(void);
s32 AreaSelect_UpdateFadeIn(void);
s32 AreaSelect_UpdateBattleNowSubMenu(void);
s32 AreaSelect_PollSuspendPromptResult(void);
s32 AreaSelect_UpdateExitDelay(void);
s32 AreaSelect_StepStateMachine(s32 arg0);
void AreaSelect_RunMainLoop(void);
s32 AreaSelect_InitCursorModel(void *arg0);
void AreaSelect_MoveCursorSelection(s32 arg0);
f32 AreaSelect_CalcComplementScale(f32 arg0);
void AreaSelect_UpdateCursorDropIn(void);
void AreaSelect_UpdateCursorBounceRecover(void);
void AreaSelect_UpdateCursorIdle(void);
void AreaSelect_UpdateCursorMove(void);
void AreaSelect_UpdateCursorConfirmWindUp(void);
void AreaSelect_UpdateCursorConfirmEnter(void);
void AreaSelect_UpdateCursorHidden(void);
s32 AreaSelect_StepCursorState(void);
s32 AreaSelect_UpdateCursorShadowTransform(void *arg0);
s32 AreaSelect_UpdateCursorSpriteTransform(void *arg0);
s32 AreaSelect_CursorGeoCb(s32 arg0, S1_unk_D_86002F58_004_000 *arg1);
s32 AreaSelect_CursorShadowDrawCb(s32 arg0, s32 arg1);
s32 AreaSelect_CursorSpriteDrawCb(s32 arg0, s32 arg1);
s32 AreaSelect_StartCursorDropIn(void);
s32 AreaSelect_StartCursorConfirm(void);
void AreaSelect_ClearCursorResult(void);
s32 AreaSelect_GetCursorResult(void);
s32 AreaSelect_GetSelectedArea(void);
void AreaSelect_GetCursorPosition(s16 *arg0);
s32 AreaSelect_IsCursorIdle(void);
void AreaSelect_InitConfirmBurstParticles(s16 *arg0);
void AreaSelect_InitConfirmBurst(void);
void AreaSelect_StepLandingEffectSlot(Fragment17Slot *slot);
void AreaSelect_InitLandingEffectPool(void);
void AreaSelect_UpdateLandingEffects(void);
s32 AreaSelect_AllocLandingEffectSlot(void);
void AreaSelect_InitSuspendPanel(void *arg0, s32 mode);
void AreaSelect_OpenSuspendPanel(s16 *arg0);
void AreaSelect_UpdateSuspendPanelSlideIn(void *arg0);
void AreaSelect_CloseSuspendPanel(s16 *arg0);
void AreaSelect_UpdateSuspendPanelSlideOut(void *arg0);
void AreaSelect_UpdateSuspendPromptOpen(void *arg0);
void AreaSelect_UpdateSuspendPromptMenu(void *arg0);
void AreaSelect_UpdateSuspendDeleteConfirm(void *arg0);
void AreaSelect_UpdateSuspendPrompt(void);
void AreaSelect_GetSuspendPanelColors(u8 *arg0, u8 *arg1, s16 *arg2);
void AreaSelect_DrawSuspendPanelBackground(Fragment17Panel *panel);
void AreaSelect_DrawSuspendInnerFrame(s32 x, s32 y, s32 width, s32 height);
void AreaSelect_DrawSuspendPanelInnerFrames(Fragment17Panel *panel);
s32 AreaSelect_OpenSuspendPrompt(void);
s32 AreaSelect_GetSuspendPromptResult(void);
s32 AreaSelect_IsSuspendPromptActive(void);
s32 AreaSelect_IsSuspendPromptInteractive(void);


void AreaSelect_InitContext(s32 *arg0, s32 arg1);
void AreaSelect_DrawGbParticles(void *arg0, u16 arg1);
void AreaSelect_StartGbIdleGlow(void *arg0, s32 arg1);
s32 AreaSelect_UpdateGbGlow(struct Func82201460Record *arg0, s32 x, s32 y, u8 kind, s32 arg4);
void AreaSelect_ResetBgClipRect(void);
void AreaSelect_ResetPortAnims(s32 inactive);
void AreaSelect_UpdateAllPortAnims(void);
s32 AreaSelect_N64ConsoleNodeCb(s32 arg0, u8 *arg1);
void AreaSelect_DrawControllerCord(s32 x0, s32 y0, s32 x1, s32 y1);
s32 AreaSelect_ControllerNodeCb(s32 arg0, u8 *arg1);
s32 AreaSelect_ControllerShadowNodeCb(s32 arg0, u8 *arg1);
s32 AreaSelect_GbCartridgeNodeCb(s32 arg0, u8 *arg1);
s32 AreaSelect_ControllerPlugNodeCb(s32 arg0, u8 *arg1);
s32 AreaSelect_AButtonPromptNodeCb(s32 arg0, u8 *arg1);
s32 AreaSelect_MessageTextNodeCb(s32 arg0, u8 *arg1);
s32 AreaSelect_TrainerNameNodeCb(s32 arg0, u8 *arg1);
s32 AreaSelect_TrainerIdNodeCb(s32 arg0, u8 *arg1);
s32 AreaSelect_PortErrorNodeCb(s32 arg0, u8 *arg1);
s32 AreaSelect_Gen1WarpLabelNodeCb(s32 arg0, u8 *arg1);
s32 AreaSelect_SetFontGroupYellowEnv(s32 arg0, s32 arg1);
void AreaSelect_DrawGbCheckFrame(void);
void AreaSelect_SetMessageWindowAnimMode(s32 arg0);
s32 AreaSelect_TitleTextNodeCb(s32 arg0, void *arg1);
s32 AreaSelect_RoundToggleIconNodeCb(s32 arg0, void *arg1);
s32 AreaSelect_RoundToggleTextNodeCb(s32 arg0, void *arg1);
s32 AreaSelect_MessageWindowPanelCb(s32 arg0, void *arg1);
s32 AreaSelect_MessageTextCb(s32 arg0, void *arg1);
s32 AreaSelect_OptionPanelColorCb(s32 mode, void *state);
s32 AreaSelect_PlayerModeTextNodeCb(s32 arg0, void *arg1);
s32 AreaSelect_DifficultyTextNodeCb(s32 arg0, u8 *arg1);
s32 AreaSelect_DifficultyIconNodeCb(s32 arg0, void *arg1);
void AreaSelect_InitSceneState(s32 arg0, s32 arg1, s32 arg2);
void AreaSelect_DrawBackdropFadeOverlay(void);
void AreaSelect_DrawBackdrop(void);
void AreaSelect_DrawStrippedTextureQuad(s32 x, s32 y, s32 width, s32 remaining_height, u8 *image, s32 format, s32 size, s32 rows_per_strip, s32 strip_count, s32 swapped);
void AreaSelect_InitMascotSpriteGroups(s32 arg0);
void AreaSelect_DrawPromptTextNode(void);
void AreaSelect_TriggerConfirmBurst(s32 arg0);
void AreaSelect_DrawCursorShadowSprite(s32 texture);
void AreaSelect_DrawCursorSprite(s32 texture);
void AreaSelect_InitCursor(s32 arg0, s32 arg1);
void AreaSelect_SetAreaCursorPosition(s32 arg0, void *arg1);
void AreaSelect_GetAreaCursorPosition(s32 arg0, void *arg1);
void AreaSelect_SetAreaCursorOffset(s32 arg0, void *arg1);
s32 AreaSelect_GetAreaGateFlag(s32 arg0);
void AreaSelect_UpdateConfirmBurst(s16 *arg0);
void AreaSelect_DrawConfirmBurst(void);
void AreaSelect_DrawLandingEffects(void);
void AreaSelect_InitSuspendPrompt(s32 arg0);
s32 AreaSelect_DrawSuspendPanelBorder(Fragment17Panel *panel);
s32 AreaSelect_DrawSuspendPromptContents(Fragment17Panel *panel, s32 arg1);
s32 AreaSelect_DrawSuspendDeleteConfirmContents(Fragment17Panel *panel, s32 arg1);
void AreaSelect_DrawSuspendPrompt(void);


extern s32 sGbBurstTriggered;
extern s32 sInitialRound2Toggle;
extern Fragment17ChoiceEntry sAreaCursorEntries[];
extern u8 sOptionsSaveData[];
extern Fragment17TextureRecord sSlowkingPartRecords[];
extern Fragment17TextureRecord sMarillPartRecords[];
extern Fragment17TextureRecord sSentretPartRecords[];
extern s16 sCursorLerpStart;

/* Accessed through sSceneContext in fragment area_select; fields are the offsets those accesses use. */
typedef struct unk_D_8220DA08 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ char unk_04[0xC];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ char unk_1C[0x4];
    /* 0x20 */ void *unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ s16 unk_26;
} unk_D_8220DA08;
extern unk_D_8220DA08 *sSceneContext;

/* Accessed through sGbCheckContext in fragment area_select; fields are the offsets those accesses use. */
typedef struct unk_D_8220E360 {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ char unk_10[0xC];
    /* 0x1C */ void *unk_1C;
} unk_D_8220E360;
extern unk_D_8220E360 *sGbCheckContext;

#endif // _FRAGMENT17_H_
