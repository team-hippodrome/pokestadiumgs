#ifndef _FRAGMENT79_H_
#define _FRAGMENT79_H_

#include "controller.h"
#include "global.h"
#include "geo.h"
#include "color_adjustment.h"
#include "status.h"

/* Types used by the prototypes below; the definitions follow them. */
typedef struct ActivePokemon ActivePokemon;
typedef struct ThumbnailState ThumbnailState;
typedef struct unk_func_8410A074 unk_func_8410A074;
typedef struct BattleCameraController BattleCameraController;
typedef struct Particle Particle;
typedef struct BattleTeam BattleTeam;
typedef struct BattleMon BattleMon;
typedef struct BattleMonRuntime BattleMonRuntime;
typedef struct BattlePanel BattlePanel;
typedef struct BattleSetupContext BattleSetupContext;
typedef struct unk_D_84193FA0 unk_D_84193FA0;
typedef struct unk_D_84191210 unk_D_84191210;
typedef struct unk_D_84193DF8 unk_D_84193DF8;
typedef struct unk_D_84193E38 unk_D_84193E38;
typedef struct unk_D_84193E98 unk_D_84193E98;
typedef struct unk_D_84193ED8 unk_D_84193ED8;
typedef struct unk_func_8415541C unk_func_8415541C;
typedef struct unk_func_84154C10 unk_func_84154C10;
typedef struct unk_D_8419E780 unk_D_8419E780;
typedef struct unk_func_84154B0C unk_func_84154B0C;
typedef struct BattleEffectShapeSet BattleEffectShapeSet;
typedef struct BattleEffectCount BattleEffectCount;
typedef struct BattleEffectPlacement BattleEffectPlacement;
typedef struct BattleEffectJitter BattleEffectJitter;
typedef struct BattleEffectEuler BattleEffectEuler;
typedef struct BattleEffectMotion BattleEffectMotion;
typedef struct BattleEffectDynamics BattleEffectDynamics;
typedef struct BattleEffectRamp BattleEffectRamp;
typedef struct BattleEffectSpeed BattleEffectSpeed;
typedef struct BattleEffectRise BattleEffectRise;
typedef struct BattleEffectFall BattleEffectFall;
typedef struct BattleEffectDrift BattleEffectDrift;
typedef struct BattleEffectAnchor BattleEffectAnchor;
typedef struct BattleEffectSpawnSet BattleEffectSpawnSet;
typedef struct BattleEffectLook BattleEffectLook;
typedef struct BattleEffectFade BattleEffectFade;
typedef struct BattleEffectFadeIn BattleEffectFadeIn;
typedef struct BattleEffectEmitter BattleEffectEmitter;
typedef struct unk_D_8418CA20_004 unk_D_8418CA20_004;
typedef struct unk_D_8418CA20 unk_D_8418CA20;
typedef struct BattleEffectShape BattleEffectShape;
typedef struct BattleEffectSpawn BattleEffectSpawn;
typedef struct BattleEffectSpin BattleEffectSpin;
typedef struct BattleEffectTrack BattleEffectTrack;
typedef struct BattleEffectColorTrack BattleEffectColorTrack;
typedef struct BattleEffectColorCue BattleEffectColorCue;
typedef struct BattleEffectLayerCue BattleEffectLayerCue;

/* Keyframe times read by Particle_FindKeyframeIndex. */
typedef struct {
    u8 unk_00; // 0: one sample per frame; 1: samples are interpolated between keyframes
    u8 mode;
    u8 divisor;
    u8 count;
    s16 *values;
} Func84100688Table;

/* First and last frame of the interval between two keyframes, read from two neighboring Func84100688Table.values. */
typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
} unk_Func84100688Table_04; // size = 0x4

typedef struct unk_D_84190074 {
    /* 0x0000 */ MtxF unk_0000[0x16D];
} unk_D_84190074;

typedef struct {
    u16 x;
    u16 y;
    u16 z;
} ParticleEulerRange;

typedef struct {
    u16 x;
    u16 y;
    u16 width;
} RectJitterRange;

typedef struct { void (*callback)(void); s32 size; } ScriptCommand;

typedef struct unk_D_841833E0 {
    /* 0x00 */ Color_RGBA8 unk_00[2];
    /* 0x08 */ u8 r;
    /* 0x09 */ u8 g;
    /* 0x0A */ u8 b;
    /* 0x0B */ u8 unk_0B;
} unk_D_841833E0; // size = 0xC

/* Geo node whose color BattleStage_AmbientLightCallback sets. */
struct unk_func_8410A074 {
    /* 0x00 */ S1_GraphNode unk_00;
    /* 0x18 */ Color_RGBA8 color;
}; // size = 0x1C

typedef struct unk_D_84190218 {
    /* 0x00 */ Color_RGBA8 tints[2];
    /* 0x08 */ u8 r;
    /* 0x09 */ u8 g;
    /* 0x0A */ u8 b;
} unk_D_84190218;

/* Camera preset entry in sArenaOverviewCamPresets / sBattleCameraPresets (size = 0x1C), read by func_8410B424,
   BattleCam_LoadOrbitPreset, and BattleCam_StepArenaOverviewOrbit (//@src/fragments/battle_engine/fragment79_37A6E0.c). */
typedef struct BattleCameraPreset {
    /* 0x00 */ s16 rotationX;
    /* 0x02 */ s16 rotationY;
    /* 0x04 */ f32 distance; // scales the species' camera distance
    /* 0x08 */ s16 orbitRotationX; // controller unk_3C (BattleCam_LoadOrbitPreset)
    /* 0x0A */ s16 orbitRotationY; // controller unk_3E
    /* 0x0C */ f32 orbitDistance; // controller unk_40
    /* 0x10 */ f32 verticalFieldOfView;
    /* 0x14 */ f32 unk_14; // controller unk_4C
    /* 0x18 */ f32 unk_18; // controller unk_48
} BattleCameraPreset; // size = 0x1C

/* Fixed camera for each arena number sBattleArenaId, read by BattleCam_SetArenaFixedCamera. */
typedef struct unk_D_84185258 {
    /* 0x00 */ Vec3s at;
    /* 0x06 */ Vec3s eye;
    /* 0x0C */ s16 fovy;
} unk_D_84185258; // size = 0xE

extern unk_D_84185258 sArenaFixedCameras[];

/* Camera presets (BattleAnim_SelectCameraPreset) of each move, indexed by move ID - 1. */
typedef struct unk_D_841849BC {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
} unk_D_841849BC; // size = 0x8

extern unk_D_841849BC sMoveCameraPresetTable[];

extern BattleCameraPreset sArenaOverviewCamPresets[];
extern BattleCameraPreset sBattleCameraPresets[];
extern BattleCameraPreset sBattleCameraPresetWide37; // sBattleCameraPresets[37]
extern BattleCameraPreset sBattleCameraPresetWide38; // sBattleCameraPresets[38]

typedef struct {
    s32 context;
    void (*update)(S1_unk_D_86002F34_00C *, s32);
} BattleCameraStage;

extern BattleCameraStage sEmptyCameraStage;
extern void (*sCameraStageSetTable[][7])(S1_unk_D_86002F34_00C *, s32); // camera stage update sets, copied by BattleAnim_SetMainCameraStageSet and BattleAnim_SetSubCameraStageSet
extern void (*sActorCallbackNoop)(ActivePokemon *); // value stored into a finished ActivePokemon.unk_5C8 slot
extern void (*sActorCallbackSetTable[][7])(ActivePokemon *); // actor callback sets, copied by BattleAnim_SetActorCallbackSet

typedef struct {
    s16 unk_00;
    s16 unk_02;
    f32 unk_04;
    s16 unk_08;
    s16 unk_0A;
    f32 unk_0C;
} unk_func_84113658;

typedef struct {
    s32 unk00;
    s16 unk04;
    s16 unk06;
    s16 unk08;
    s16 unk0A;
} UnkStruct8411F340;

typedef struct unk_D_84193DD0_entry {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u16 unk_02;
    /* 0x04 */ u16 unk_04;
    /* 0x06 */ u8 unk_06[10];
} unk_D_84193DD0_entry; // size = 0x10

typedef struct ActorOscillationStep {
    s16 unk_00;
    s16 unk_02;
    s16 unk_04;
} ActorOscillationStep;

typedef struct AfterimageRotation { s16 v[3]; } AfterimageRotation;

typedef struct {
    f32 v[4];
} BA_Vec4;

/* Stage multiplier/divisor pair indexed by sAccuracyStageMultipliers in Battle_ApplyAccuracyEvasionStages
   (//@src/fragments/battle_engine/fragment79_393CA0.c). */
typedef struct StatStageMultiplier {
    /* 0x00 */ u8 multiplier;
    /* 0x01 */ u8 divisor;
} StatStageMultiplier; // size = 0x02

typedef struct { u32 words[16]; unsigned int :4; unsigned int fixed_damage:1; unsigned int :27; } SpecialDamageBits;

/* Visual state flags stored in BattleHeaderSide.flags (BattleSnapshot.sides[side].flags,
   offsets +0x12 / +0x22). Populated by BattleSnapshot_BuildHeader from BattleMonRuntime
   and sBattleContext->weather (//@src/fragments/battle_engine/fragment79_3A4250.c) and
   modified by BattleSnapshot_SetSideFlags / BattleSnapshot_ClearSideFlags. */
typedef enum BattleSnapshotSideFlags {
    BATTLE_SNAPSHOT_SIDE_FLAG_SUBSTITUTE  = 0x01, // Active Substitute doll (model 0xFC; subStatus4 & SUBSTATUS4_SUBSTITUTE)
    BATTLE_SNAPSHOT_SIDE_FLAG_FLYING      = 0x02, // Airborne from Fly (subStatus3 & SUBSTATUS3_FLYING; +200.0f Y offset)
    BATTLE_SNAPSHOT_SIDE_FLAG_UNDERGROUND = 0x04, // Underground from Dig (subStatus3 & SUBSTATUS3_UNDERGROUND)
    BATTLE_SNAPSHOT_SIDE_FLAG_MINIMIZED   = 0x08, // Shrunk from Minimize (BattleMonRuntime.minimized != 0)
    BATTLE_SNAPSHOT_SIDE_FLAG_RAIN        = 0x10, // Weather == 1 (Rain Dance)
    BATTLE_SNAPSHOT_SIDE_FLAG_SUN         = 0x20, // Weather == 2 (Sunny Day)
    BATTLE_SNAPSHOT_SIDE_FLAG_SANDSTORM   = 0x40  // Weather == 3 (Sandstorm)
} BattleSnapshotSideFlags;

/* Frozen per-side visual state embedded in BattleSnapshot.sides[2] (size = 0x10). */
struct BattleHeaderSide {
    /* 0x00 */ u16 displaySpecies;
    /* 0x02 */ u16 hp;
    /* 0x04 */ u16 status;
    /* 0x06 */ u16 flags;
    /* 0x08 */ u16 dvs;
    /* 0x0A */ u16 unk_0A;
    /* 0x0C */ ColorAdjustment color;
}; // size = 0x10

typedef struct BattleTrainerDialogueState {
    /* 0x00 */ u32 availableMask;
    /* 0x04 */ u32 armedMask;
    /* 0x08 */ u8 count;
    /* 0x09 */ u8 entries[13][4];
    /* 0x3D */ u8 pad_3D[3];
} BattleTrainerDialogueState; // size = 0x40
extern BattleTrainerDialogueState sBattleTrainerDialogue[];

/* Per-side HUD display cache (sSideDisplayStates[2]; size = 0x18) updated from queued
   BattleSnapshot changes by BattleSnapshot_UpdateDisplay / BattleSnapshot_ApplySideChanges
   (//@src/fragments/battle_engine/fragment79_3A4250.c). Separate from the 3D scene actor
   (ActivePokemon) and live battle-thread mechanics state (BattleMonRuntime) so HUD HP bars
   and status icons stay synchronized with snapshot animation playback. */
typedef struct BattleSnapshotDisplayState {
    /* 0x00 */ u32 name;
    /* 0x04 */ f32 displayedHp;
    /* 0x08 */ u16 maxHp;
    /* 0x0A */ u16 status;
    /* 0x0C */ u16 dvs;
    /* 0x0E */ u8 level;
    /* 0x0F */ u8 species;
    /* 0x10 */ u8 hasIllegalMove;
    /* 0x11 */ u8 illegalMoveMasks[6];
    /* 0x17 */ u8 pad_17;
} BattleSnapshotDisplayState; // size = 0x18

struct BattleSnapshotSideChange {
    /* 0x00 */ s16 start;
    /* 0x02 */ u16 value;
    /* 0x04 */ u16 maximum;
    /* 0x06 */ u16 status;
    /* 0x08 */ u16 dvs;
    /* 0x0A */ u16 timer;
    /* 0x0C */ f32 delta;
    /* 0x10 */ u32 name;
    /* 0x14 */ u8 species;
    /* 0x15 */ u8 level;
    /* 0x16 */ u8 kind;
    /* 0x17 */ u8 pad;
}; // size = 0x18

struct BattleSnapshotStatusChange {
    /* 0x00 */ s16 start;
    /* 0x02 */ u16 timer;
    /* 0x04 */ u16 value;
}; // size = 0x06

typedef struct BattleSnapshotText {
    /* 0x000 */ char lines[3][0x80];
    /* 0x180 */ u8 side;
    /* 0x181 */ u8 colorSlot;
    /* 0x182 */ u8 entryCount;
    /* 0x183 */ u8 lineCount;
    /* 0x184 */ u16 textIds[3];
    /* 0x18A */ s16 startDelay;
    /* 0x18C */ u16 duration;
} BattleSnapshotText; // size = 0x18E

typedef struct BattleSnapshotDialogue {
    /* 0x00 */ char text[0x80];
    /* 0x80 */ u8 side;
    /* 0x81 */ u8 portraitSide;
    /* 0x82 */ u8 faceId;
    /* 0x83 */ u8 expression;
    /* 0x84 */ s16 startDelay;
    /* 0x86 */ u16 duration;
    /* 0x88 */ u8 pad_88[2];
} BattleSnapshotDialogue; // size = 0x8A

typedef struct BattleSnapshot {
    /* 0x000 */ u8 actorSide;
    /* 0x001 */ u8 flags;
    /* 0x002 */ u8 enabled;
    /* 0x003 */ u8 unk_03;
    /* 0x004 */ u16 command;
    /* 0x006 */ u16 duration;
    /* 0x008 */ u8 moveId;
    /* 0x009 */ u8 animFlags;
    /* 0x00A */ u8 animParam0;
    /* 0x00B */ u8 animParam1;
    /* 0x00C */ struct BattleHeaderSide sides[2];
    /* 0x02C */ struct BattleSnapshotSideChange changes[2];
    /* 0x05C */ struct BattleSnapshotStatusChange statuses[2];
    /* 0x068 */ BattleSnapshotText text;
    /* 0x1F6 */ BattleSnapshotDialogue dialogue;
} BattleSnapshot; // size = 0x280

typedef struct BattleSnapshotQueue {
    /* 0x0000 */ BattleSnapshot records[30];
    /* 0x4B00 */ BattleSnapshot active;
    /* 0x4D80 */ u8 readIndex;
    /* 0x4D81 */ u8 writeIndex;
    /* 0x4D82 */ u8 pad_4D82[2];
} BattleSnapshotQueue; // size = 0x4D84

typedef struct BattleSideSelectionState {
    /* 0x00 */ ControllerState *inputs[2];
    /* 0x08 */ u8 rosterRowLatch;
    /* 0x09 */ u8 activeTrainer;
    /* 0x0A */ u8 controllerPort0;
    /* 0x0B */ u8 controllerPort1;
    /* 0x0C */ u8 uiReady;
    /* 0x0D */ u8 menuPhase;
    /* 0x0E */ u8 rootMenuKind;
    /* 0x0F */ u8 comDelayTimer;
    /* 0x10 */ u8 pad_10[2];
    /* 0x12 */ u8 comStep1Cmd;
    /* 0x13 */ u8 comStep2Cmd;
    /* 0x14 */ u8 pad_14[4];
} BattleSideSelectionState; // size = 0x18

extern BattleSideSelectionState sSideSelectionStates[2];

typedef struct BattleTimerState {
    /* 0x00 */ s32 totalTimeLimit;
    /* 0x04 */ s32 turnTimeLimit;
    /* 0x08 */ u32 elapsed;
    /* 0x0C */ s16 turnElapsed;
    /* 0x0E */ s16 elapsedSeconds;
    /* 0x10 */ s16 totalTimeLimitSeconds;
    /* 0x12 */ u8 flags;
    /* 0x13 */ u8 pad_13;
} BattleTimerState; // size = 0x14

typedef struct unk_D_8419C0C0 {
    /* 0x00 */ u8 tag;
    /* 0x01 */ char name[0x79];
} unk_D_8419C0C0; // size = 0x7A

typedef struct unk_func_84140474 {
    /* 0x00 */ s16 unk_00[5];
    /* 0x0A */ s16 x;
    /* 0x0C */ s16 y;
    /* 0x0E */ s16 width;
    /* 0x10 */ s16 height;
} unk_func_84140474;

typedef struct {
    u8 kind;
    u8 pad01[7];
    u8 flags;
    u8 pad09;
    s16 x;
    s16 y;
    u8 pad0E[4];
    s16 x1;
    s16 y1;
    s16 x2;
    s16 y2;
    u8 pad1A[8];
    u8 r, g, b, a;
} Candidate84142B78Record;

typedef struct Unk8414327C {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 index;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ u8 unk8;
    /* 0x09 */ u8 unk9;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
} Unk8414327C;

typedef struct Fragment79DamageContext { u8 unk_00, unk_01; u8 effect, power, type, level; u8 unk_06, unk_07; u16 attack, defense; s32 damage; unk_func_84154C10 *attacker, *defender; unk_D_8419E780 *unk_18; unk_D_8419E780 *unk_1C; } Fragment79DamageContext;

// Prefix view of Fragment79DamageContext that BattleCom_EvalOpponentSwitchTarget keeps on its stack: it is 8 bytes
// shorter than the full struct, and the full struct does not fit that function's frame.
typedef struct { s64 unk_00; u8 unk_08[4]; s32 damage; u8 unk_10[4]; unk_func_84154C10 *defender; } F84148D54_Ctx;

/* Context of one accuracy roll, filled by BattleCom_InitAccuracyContext. */
typedef struct Fragment79AccuracyContext {
    /* 0x00 */ u8 move;
    /* 0x01 */ u8 effect;
    /* 0x02 */ u8 accuracy;
    /* 0x03 */ u8 weather;
    /* 0x04 */ unk_func_84154C10 *attacker; // attacker side record + 8
    /* 0x08 */ unk_func_84154C10 *defender; // defender side record + 8
} Fragment79AccuracyContext; // size = 0x0C

typedef struct unk_D_841951F0_9D4 {
    u8 unk_00[0x40];
    u32 unk_40_31 : 4;
    u32 unk_40_27 : 1; // Gates effect 41 in BattleCom_ComputeEffectDamage.
} unk_D_841951F0_9D4;

typedef struct {
    u8 unk0[0x3E];
    u16 hp;
    u16 hq;
    u8 unk42[US_JP(0x16, 0x12)];
} A59CMon;

typedef struct {
    /* 0x00 */ u8 flags;
    /* 0x01 */ u8 unk01;
    /* 0x02 */ u8 moves[2];
    /* 0x04 */ u8 unk04[2];
    /* 0x06 */ u8 unk06[2];
    /* 0x08 */ u8 unk08[2];
    /* 0x0A */ u16 unk0A[2];
    /* 0x0E */ u16 unk0E[2];
    /* 0x12 */ u16 unk12[2];
    /* 0x16 */ u16 unk16[2];
    /* 0x1A */ u16 unk1A[2];
    /* 0x1E */ u16 unk1E[2];
    /* 0x22 */ u16 unk22[2];
    /* 0x26 */ u16 unk26[2];
    /* 0x2A */ u8 unk2A[2];
    /* 0x2C */ s32 unk2C[2];
    /* 0x34 */ s32 unk34[2];
} Frag79Eval;

typedef struct {
    /* 0x00 */ u8 unk00;
    /* 0x01 */ u8 unk01;
    /* 0x02 */ u8 unk02[2];
    /* 0x04 */ Frag79Eval eval;
} Frag79Entry; // size 0x40

/* One of the 24 move records of sComCandidatePlans (BattleCom_GetCandidatePlan): four moves for each party slot. */
typedef struct unk_D_8419D7C0 {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u16 unk_02[2];
    /* 0x06 */ u16 unk_06;
    /* 0x08 */ u16 unk_08;
    /* 0x0A */ u16 unk_0A;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ Frag79Entry unk_28[2];
} unk_D_8419D7C0; // size = 0xA8

extern unk_D_8419D7C0 sComCandidatePlans[];

typedef struct { u8 unk00[US_JP(0x58, 0x54)]; } TeamRecord;

typedef struct unk_func_8414CB10 {
    /* 0x00 */ u8 *mon;
    /* 0x04 */ u8 unk_04[12];
} unk_func_8414CB10; // size = 0x10

typedef struct {
    u8 unk_00[13];
    u8 stages[7];
} BattlePlanStageRecord;

typedef struct F79Flags { u8 a, b, c, d; } F79Flags;

typedef struct {
    u8 flags;
    u8 moves[4];
    u8 unk_05[6];
    u8 unk_0B;
    u8 unk_0C[2];
    u16 attack, defense, speed, special_attack, special_defense;
} MoveStatRecord;

typedef struct {
    u8 flags, phase, unk_02, moves[4], unk_07;
    u16 attack, defense, speed, special_attack, special_defense;
    MoveStatRecord records[12];
} MoveStatSide;
extern MoveStatSide sComTrackedMoveMemory[];

/* MoveStatSide from unk_02 on, the selected moves and their stats (BattleCom_GetActiveTrackedMoves). */
typedef struct {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 moves[4];
    /* 0x05 */ u8 unk_05;
    /* 0x06 */ u16 attack, defense, speed, special_attack, special_defense;
} MoveStatSelected;

typedef struct {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    f32 field_0C;
    s16 value;
    u8 unknown_12[2];
} Fragment79TerrainPointView;

typedef struct {
    /* 0x00 */ f32 posX;
    /* 0x04 */ f32 rotation;
    /* 0x08 */ f32 RentalSlotAnimData_PosePhase;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s16 unk_10;
} WaterHeightNode;

typedef struct {
    /* 0x0000 */ f32 waveScale;
    /* 0x0004 */ s16 counter;
    /* 0x0006 */ u8 unk_06[0x2];
    /* 0x0008 */ s16 limit;
    /* 0x000A */ u8 unk_0A[0x1006];
    /* 0x1010 */ WaterHeightNode nodes[16][16];
} WaterHeightMap;

typedef struct Strip400Node_79 {
    f32 unk_00;
    f32 unk_04;
    f32 unk_08;
    f32 unk_0C;
} Strip400Node_79;

typedef struct Strip400State_79 {
    s16 unk_00;
    s16 unk_02;
    s16 unk_04;
    s16 unk_06;
    f32 unk_08;
    f32 unk_0C;
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
    f32 unk_20;
    f32 unk_24;
    s16 unk_28;
    s16 unk_2A;
    Vtx *vertices;
    Color_RGB8 color;
    Color_RGB8 environment_color;
    u8 unknown_36[2];
    Strip400Node_79 nodes[400];
} Strip400State_79;

typedef struct Radial20Node {
    /* 0x00 */ f32 ordinal;
    /* 0x04 */ u8 alpha;
    /* 0x05 */ u8 unk_05[3];
    /* 0x08 */ f32 scale;
    /* 0x0C */ f32 angle;
    /* 0x10 */ Vec3f position;
    /* 0x1C */ Vec3f velocity;
    /* 0x28 */ u8 unk_28[0x20];
} Radial20Node; // size = 0x48

typedef struct Radial20 {
    /* 0x000 */ s16 active;
    /* 0x002 */ s16 resource;
    /* 0x004 */ s16 age;
    /* 0x006 */ s16 duration;
    /* 0x008 */ s16 type;
    /* 0x00A */ Color_RGBA8 color;
    /* 0x00E */ Color_RGB8 environment_color;
    /* 0x011 */ u8 unk_011[3];
    /* 0x014 */ f32 field_14;
    /* 0x018 */ f32 field_18;
    /* 0x01C */ Vtx *vertices;
    /* 0x020 */ u8 unk_020[0x18];
    /* 0x038 */ s32 field_38[3];
    /* 0x044 */ u8 unk_044[4];
    /* 0x048 */ Radial20Node nodes[20];
} Radial20; // size = 0x5E8

typedef struct Trail40Node {
    /* 0x00 */ f32 x, y, z;
    /* 0x0C */ f32 nx, ny, nz;
    /* 0x18 */ s16 s, t;
} Trail40Node; // size = 0x1C

typedef struct Trail40 {
    /* 0x0000 */ s16 age, duration, alpha;
    /* 0x0006 */ u8 unk_0006[2];
    /* 0x0008 */ f32 amplitude;
    /* 0x000C */ Vtx *vertices;
    /* 0x0010 */ Mtx *matrix;
    /* 0x0014 */ Trail40Node nodes[16][16];
} Trail40; // size = 0x1C14

typedef struct {
    u8 unk_00[44];
    f32 fovy;
    u8 unk_30[120];
    Vec3f eye, at;
} Fragment79GridCamera;

typedef struct Trail40VariantNode {
    /* 0x00 */ f32 x, y, z;
    /* 0x0C */ f32 nx, ny, nz;
    /* 0x18 */ s16 s, t;
    /* 0x1C */ f32 phase;
} Trail40VariantNode; // size = 0x20

typedef struct Trail40Variant {
    /* 0x0000 */ s16 age, duration, alpha;
    /* 0x0006 */ u8 unk_0006[2];
    /* 0x0008 */ f32 amplitude;
    /* 0x000C */ Vtx *vertices;
    /* 0x0010 */ Mtx *matrix;
    /* 0x0014 */ Trail40VariantNode nodes[16][16];
} Trail40Variant; // size = 0x2014

typedef struct TexturedRibbonSheetNode {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ u8 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ Vec3f unk_0C;
    /* 0x18 */ Vec3f unk_18;
    /* 0x24 */ Vec3f unk_24;
    /* 0x30 */ Vtx unk_30[2];
} TexturedRibbonSheetNode; // size = 0x50

typedef struct TexturedRibbonSheet {
    /* 0x000 */ s16 unk_000;
    /* 0x002 */ s16 unk_002;
    /* 0x004 */ s16 unk_004;
    /* 0x006 */ s16 unk_006;
    /* 0x008 */ s16 unk_008;
    /* 0x00A */ Color_RGB8 unk_00A;
    /* 0x010 */ f32 unk_010;
    /* 0x014 */ f32 unk_014;
    /* 0x018 */ Vtx *unk_018;
    /* 0x01C */ char unk01C[0x1C];
    /* 0x038 */ TexturedRibbonSheetNode unk_038[10];
} TexturedRibbonSheet; // size = 0x358

typedef struct FourStreamTrailNode {
    /* 0x00 */ u8 alpha;
    /* 0x04 */ f32 scale;
    /* 0x08 */ f32 angle;
    /* 0x0C */ Vec3f position;
    /* 0x18 */ Vec3f velocity;
    /* 0x24 */ f32 previous_scale;
    /* 0x28 */ f32 previous_angle;
    /* 0x2C */ Vec3f previous_position;
    /* 0x38 */ Vec3f previous_velocity;
} FourStreamTrailNode; // size = 0x44

typedef struct FourStreamTrail {
    /* 0x000 */ s16 active;
    /* 0x002 */ s16 age;
    /* 0x004 */ s16 lifetime;
    /* 0x006 */ s16 direction;
    /* 0x008 */ u8 color[3];
    /* 0x00C */ f32 scale;
    /* 0x010 */ f32 scale_limit;
    /* 0x014 */ f32 angle_step;
    /* 0x018 */ Vtx *vertices;
    /* 0x01C */ Vec3f anchor;
    /* 0x028 */ u8 unk28[12];
    /* 0x034 */ FourStreamTrailNode samples[15];
} FourStreamTrail; // size = 0x430

typedef struct OwnerLinkedFourStream {
    /* 0x000 */ s16 active;
    /* 0x002 */ s16 age;
    /* 0x004 */ s16 lifetime;
    /* 0x006 */ s16 direction;
    /* 0x008 */ u8 color[3];
    /* 0x00C */ f32 scale_limit;
    /* 0x010 */ f32 angle_step;
    /* 0x014 */ f32 marker_rotation_z;
    /* 0x018 */ Vtx *vertices;
    /* 0x01C */ Vec3f anchor;
    /* 0x028 */ u8 unk28[12];
    /* 0x034 */ u8 *particle;
    /* 0x038 */ FourStreamTrailNode samples[15];
} OwnerLinkedFourStream; // size = 0x434

typedef struct OwnerAnchoredFourStream {
    /* 0x000 */ s16 active, age, lifetime, direction;
    /* 0x008 */ u8 color[3];
    /* 0x00C */ f32 scale_limit;
    /* 0x010 */ f32 angle_step;
    /* 0x014 */ Vtx *vertices;
    /* 0x018 */ u8 *particle;
    /* 0x01C */ FourStreamTrailNode samples[15];
    /* 0x418 */ f32 marker_scale;
} OwnerAnchoredFourStream; // size = 0x41C

typedef struct Trail50EffectNode {
    /* 0x00 */ u8 alpha;
    /* 0x04 */ f32 scale;
    /* 0x08 */ f32 angle;
    /* 0x0C */ f32 unk0C;
    /* 0x10 */ Vec3f position;
    /* 0x1C */ Vec3f velocity;
    /* 0x28 */ Vec3f acceleration;
    /* 0x34 */ f32 previous_scale;
    /* 0x38 */ Vec3f previous_position;
    /* 0x44 */ Vec3f previous_velocity;
} Trail50EffectNode; // size = 0x50

typedef struct Trail50Effect {
    /* 0x000 */ s16 active, age, unk004, unk006, unk008;
    /* 0x00A */ u8 color[3];
    /* 0x010 */ f32 unk010, unk014, unk018;
    /* 0x01C */ u8 unk01C[4];
    /* 0x020 */ Vtx *vertices;
    /* 0x024 */ Vec3f unk024;
    /* 0x030 */ u8 unk030[16];
    /* 0x040 */ Trail50EffectNode samples[10];
} Trail50Effect; // size = 0x360

typedef struct S1_unk_D_843C2C00_064 {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
} S1_unk_D_843C2C00_064; // size = 0x0C

typedef struct S1_unk_D_843C2C00_024 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
} S1_unk_D_843C2C00_024; // size = 0x20

typedef struct S1_unk_D_84389CE0 {
    /* 0x00 */ Color_RGBA8 unk_00;
    /* 0x04 */ u8 unk_04;
} S1_unk_D_84389CE0; // size = 0x08

typedef struct DoubleTextureTrailNode {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ S1_Vec3f unk_10;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
} DoubleTextureTrailNode; // size = 0x28

typedef struct DoubleTextureTrail {
    /* 0x000 */ s16 unk_000;
    /* 0x002 */ s16 unk_002;
    /* 0x004 */ s16 unk_004;
    /* 0x006 */ s16 unk_006;
    /* 0x008 */ f32 unk_008;
    /* 0x00C */ f32 unk_00C;
    /* 0x010 */ f32 unk_010;
    /* 0x014 */ f32 unk_014;
    /* 0x018 */ Vtx *unk_018;
    /* 0x01C */ s32 unk_01C;
    /* 0x020 */ s32 unk_020;
    /* 0x024 */ S1_unk_D_843C2C00_024 unk_024;
    /* 0x044 */ S1_unk_D_843C2C00_024 unk_044;
    /* 0x064 */ S1_unk_D_843C2C00_064 unk_064;
    /* 0x070 */ S1_unk_D_843C2C00_064 unk_070;
    /* 0x07C */ S1_unk_D_84389CE0 unk_07C;
    /* 0x081 */ S1_unk_D_84389CE0 unk_081;
    /* 0x086 */ Color_RGBA8 unk_086;
    /* 0x08C */ f32 unk_08C;
    /* 0x090 */ f32 unk_090;
    /* 0x094 */ s16 unk_094;
    /* 0x096 */ char unk096[0x1A];
    /* 0x0B0 */ DoubleTextureTrailNode unk_0B0[10];
} DoubleTextureTrail; // size = 0x240

typedef struct { u8 pad_00[0xA8]; f32 eye[3]; } unk_func_84168B00;

typedef struct {
    u8 pad[0x88];
    Vtx *vertices;
} Func84169214State;

typedef struct {
    s16 unk_00, unk_02, unk_04, unk_06;
    f32 unk_08;
    Vec3f unk_0C;
} AuxiliaryEffectNode;

typedef struct {
    s16 unk_000;
    u8 unk002[2];
    AuxiliaryEffectNode unk_004[20];
} AuxiliaryEffect;

/* Function prototypes */
S1_Vec3f *GeoRender_FindAnchorPosition(S1_unk_D_86002F58_004_000 *object, s16 id, S1_Vec3f *out);
s32 ModelAnim_SetResourceAnimation(SceneLoadContext *resource, S1_unk_D_86002F58_004_000 *object, s32 animation);

void GeoCamera_SetViewport(S1_unk_D_86002F34_00C *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4);
void GeoCamera_SetPerspective(S1_unk_D_86002F34_00C *arg0, f32 arg1, f32 arg2, f32 arg3);

/* fragment27 (battle_engine_support) */
void fragment27_main(u32 *arg0, u32 arg1);
s32 ParticleMath_HasBits(u32 *arg0, s32 arg1);
s32 ParticleMath_LacksBits(u32 *arg0, u32 arg1);
s32 ParticleMath_RandomRange(s32 arg0);
s32 ParticleMath_RandomSigned(s32 arg0);

void Particle_SetFlags(Particle *arg0, s32 arg1);
void Particle_ClearFlags(Particle *arg0, u32 arg1);
void Particle_ToggleFlags(Particle *arg0, s32 arg1);
s32 Particle_HasFlags(Particle *arg0, s32 arg1);
s32 Particle_LacksFlags(Particle *arg0, s32 arg1);
void Particle_MarkInactive(Particle *arg0);
s32 Particle_ShouldDestroy(Particle *arg0);
void Particle_InitPool(void);
void Particle_Reset(Particle *arg0);
Particle *Particle_Alloc(void);
Particle *Particle_New(void);
void Particle_Deactivate(Particle *arg0);
void Particle_Free(Particle *arg0);
Vec3f *Vec3f_SetComponentsDuplicate(Vec3f *arg0, f32 x, f32 y, f32 z);
void Vec3f_CalculateDistanceAngles(Vec3f *arg0, Vec3f *arg1, f32 *arg2, s16 *arg3, s16 *arg4);
void Camera_ComputeEyeFromAngles(Vec3f *from, Vec3f *to, f32 dist, s16 pitch, s16 yaw);
void Particle_ClearActiveForMoveEnd(s32 arg0);
s32 Particle_CountActive(void);
s16 Particle_FindKeyframeIndex(Func84100688Table *arg0, u32 arg1);
u8 * Particle_SampleColorTrack(u8 *out, BattleEffectColorTrack *anim, s32 time);
u8 * Particle_SamplePrimColorTrack(u8 *out, BattleEffectColorTrack *anim, s32 time);
u8 * Particle_SampleEnvColorTrack(u8 *out, BattleEffectColorTrack *anim, s32 time);
void Particle_UpdateColorOverlay(Particle *arg0);
void Particle_UpdateOwnerModelTint(Particle *arg0);
void Particle_UpdateStageLightTints(Particle *arg0);
void Particle_UpdateRadialOffset(BattleEffectTrack *arg0, Particle *arg1);
void Particle_UpdateSpeed(Particle *arg0, BattleEffectSpeed *arg1);
void Particle_ApplyDirectionalVelocity(Particle *arg0, s16 arg1);
void Particle_StepRotationAxis(s16 *arg0, BattleEffectSpin *arg1, u8 arg2, s16 *arg3);
void Particle_StepTranslationAxis(f32 *arg0, BattleEffectDrift *arg1, u8 arg2);
void Particle_UpdateWorldScale(Particle *arg0, BattleEffectEmitter *arg1);
void Particle_SampleScaleTrack(Particle *arg0, BattleEffectTrack *arg1, BattleEffectEmitter *arg2);
void Particle_UpdateStandard(Particle *arg0);
void Particle_RecordAnchorPosition(S1_unk_D_86002F58_004_000 *arg0, BattleEffectEmitter *arg1);
void Particle_UpdateTransformAndModel(Particle *arg0);
void Particle_CheckModelAnimEnd(Particle *arg0);
void Particle_UpdatePool(void);
void Particle_PushDrawMatrix(Particle *record, S1_unk_D_86002F34_00C *matrix, s32 type);
Gfx * Particle_LoadOpponentPortraitTex(Gfx *arg0, Particle *arg1);
void BattleAnim_RegisterAssetTable(S1_arg1_func_80019420* arg0);
void BattleAnim_ResetAssetTable(void);
void BattleAnim_RequestMoveResourcesAlt(s32 arg0, s16 arg1);
void ParticleGfx_PushMatrix(MtxF* arg0);
void BattleAnim_AttachEffectDisplayObject(S1_unk_D_86002F58_004_000 *arg0);
void BattleAnim_InitEffectDisplayPool(void);
Particle *BattleAnim_GetEffectDisplayParticle(S1_unk_D_86002F58_004_000 *arg0);
S1_unk_D_86002F58_004_000 *BattleAnim_AllocEffectDisplayObject(void);
void BattleAnim_FreeEffectDisplayObject(S1_unk_D_86002F58_004_000 *arg0);
void BattleAnim_ReleaseParticleDisplayObject(Particle *arg0);
void BattleAnim_SetModelAnimFrame(S1_unk_D_86002F58_004_000 *arg0, s16 arg1);
void BattleAnim_BindModelAnim(S1_unk_D_86002F58_004_000 *arg0, s16 arg1);
void BattleAnim_BindModelAnimReversed(S1_unk_D_86002F58_004_000 *arg0, s16 arg1);
void BattleAnim_SetModelAnimEndFrame(S1_unk_D_86002F58_004_000 *arg0);
s32 BattleAnim_IsModelAnimComplete(S1_unk_D_86002F58_004_000 *arg0);
void BattleAnim_UpdateParticleAnchor(Particle *arg0);
S1_unk_D_86002F58_004_000 *BattleAnim_CreateParticleModel(BattleEffectSpawn *arg0, Particle *arg1, s32 arg2);
S1_unk_D_86002F58_004_000 *BattleAnim_CreateCameraOverlayModel(Particle *arg0);
Particle *BattleAnim_GetDisplayObjectParticle(S1_unk_D_86002F58_004_000 *arg0);
void BattleAnim_OwnerPortraitGeoCallback(s32 arg0, S1_GraphNode *arg1);
void BattleAnim_Initialize(void);
void BattleAnim_ProcessPrimaryQueue(void);
void BattleAnim_ProcessSecondaryQueue(void);
void Particle_TickFrameCounters(void);
void BattleAnim_UpdateFrame(S1_unk_D_86002F34_00C *arg0);
Vec3f * ParticleMath_NormalizedDirection(Vec3f *arg0, Vec3f arg1, Vec3f arg2);
void BattleAnim_GetCameraEyeAngles(s16 *arg0, s16 *arg1);
void BattleAnim_GetCameraEyeRotationY(s16 *arg0);
void BattleAnim_GetCameraLookAngles(s16 *arg0, s16 *arg1);
void BattleAnim_GetCameraLookRotationY(s16 *arg0);
void BattleAnim_GetCachedEyeAngles(s16 *arg0, s16 *arg1);
void BattleAnim_GetCachedEyeRotationY(s16 *arg0);
void BattleAnim_GetCachedLookAngles(s16 *arg0, s16 *arg1);
void BattleAnim_GetCachedLookRotationY(s16 *arg0);
void BattleAnim_UpdateCamera(S1_unk_D_86002F34_00C *arg0);
void func_84105CA0(u8 *arg0);
void func_84105CA8(void);
void func_84105CB0(u8 *arg0);
void func_84105CB8(u8 *arg0);
void func_84105CC0(u8 *arg0);
void func_84105CC8(void);
void func_84105CC8_padding(void);
void func_84105CC8_padding2(void);
void func_84105CC8_padding3(void);
void func_84105CE8(void);
void func_84105CF0(void);
void func_84105CF8(u8 *arg0);
void ParticleEmitter_InitPool(void);
BattleEffectSpawn *ParticleEmitter_AllocSlot(void);
BattleEffectSpawn *ParticleEmitter_Create(void);
s16 ParticleEmitter_RandomOffsetS16(s16 sign, u16 range);
void ParticleEmitter_AddOwnerRotatedOffset(Vec3f *pos, Vec3f velocity, f32 scale);
void ParticleEmitter_CalcRandomOffsetVec(f32 *arg0, s16 arg1, ParticleEulerRange range, Particle *arg4);
void ParticleEmitter_ApplyRotationJitter(s16 *rect, s16 mode, RectJitterRange range, s16 keep);
s16 ParticleEmitter_ResolveTableIndex(BattleEffectSpawn *arg0, BattleEffectEmitter *arg1, u16 arg2, unsigned long arg3);
void ParticleEmitter_ApplyAxisSpawnOffset(f32 *arg0, BattleEffectDrift *arg1, s16 *arg2, s16 arg3, f32 arg4);
void ParticleEmitter_InheritTaggedPosition(Particle *arg0);
void ParticleEmitter_ApplyIndexedParams(Particle *arg0, BattleEffectSpawn *arg1, u32 arg2, f32 arg3);
void ParticleEmitter_ApplyMotionConfig(Particle *arg0, BattleEffectEmitter *arg1, s32 arg2, f32 arg3);
void ParticleEmitter_ApplyColorConfig(Particle *arg0, BattleEffectEmitter *arg1);
void ParticleEmitter_CopyDescriptorFlags(BattleEffectSpawn *arg0, Particle *arg1);
void ParticleEmitter_SpawnOrthoBurst(BattleEffectSpawn *arg0);
s32 ParticleEmitter_SpawnBackdropBlend(BattleEffectSpawn *arg0);
s32 ParticleEmitter_SpawnCameraOverlay(BattleEffectSpawn *arg0);
s32 ParticleEmitter_SpawnScreenColorQuad(BattleEffectSpawn *arg0);
s32 ParticleEmitter_SpawnTintEffect(BattleEffectSpawn *arg0);
s32 ParticleEmitter_EmitAtOwnerAnchors(BattleEffectSpawn *arg0);
void ParticleEmitter_TickAll(void);
void BattleAnimScript_CmdEnd(void);
void BattleAnimScript_CmdClearAnchorMode(void);
void BattleAnimScript_CmdNop(void);
void BattleAnimScript_CmdEndBlock(void);
void BattleAnimScript_CmdCallFunc(void);
void BattleAnimScript_CmdSwitchBranch(void);
void BattleAnimScript_CmdBranchCase(void);
void BattleAnimScript_CmdBreakBranch(void);
void BattleAnimScript_CmdSpawnModel(void);
void BattleAnimScript_CmdSpawnBillboard(void);
void BattleAnimScript_CmdSpawnOrtho(void);
void BattleAnimScript_CmdSpawnBackdropBlend(void);
void BattleAnimScript_CmdSpawnCameraOverlay(void);
void BattleAnimScript_CmdSpawnScreenQuad(void);
void BattleAnimScript_CmdSpawnModelTint(void);
void BattleAnimScript_CmdSpawnStageLightTint(void);
void BattleAnimScript_SelectShinyBranch(void);
void BattleAnimScript_CmdSelectVariant(void);
void BattleAnimScript_CmdSetSingleAnchorMode(void);
void BattleAnim_TriggerDigMoundEvent(s32 arg0);
void BattleAnim_ReleaseOwnerPersistentEffects(ActivePokemon *arg0);
void BattleAnim_PruneOwnerPersistentEffects(ActivePokemon *arg0);
void BattleAnim_ReleaseOwnerEffectsExceptDig(ActivePokemon *arg0);
void BattleAnim_HideOwnerStatusEffect(ActivePokemon *arg0, s32 arg1);
void BattleAnim_ShowOwnerStatusEffect(ActivePokemon *arg0, s32 arg1);
void BattleAnim_InitEffectCallbackSlots(void);
void BattleAnim_QueueMoveBase(s32 arg0, ActivePokemon *arg1, ActivePokemon *arg2);
void BattleAnim_QueueMoveAttack(s32 arg0, ActivePokemon *arg1, ActivePokemon *arg2);
void BattleAnim_QueueMoveImpact(s32 arg0, ActivePokemon *arg1, ActivePokemon *arg2);
void BattleAnim_SetImpactPhaseOnly(s32 arg0, ActivePokemon *arg1, ActivePokemon *arg2);
void BattleAnim_QueueMoveImpactChecked(s32 arg0, ActivePokemon *arg1, ActivePokemon *arg2);
void BattleAnim_QueueMoveCharge(s32 arg0, ActivePokemon *arg1, ActivePokemon *arg2);
void BattleAnim_UpdateEffectCallbacks(S1_unk_D_86002F34_00C *arg0);
void BattleAnim_DrawEffectCallbacks(S1_unk_D_86002F34_00C *arg0);
void BattleAnim_CleanupEffectCallbacks(s32 arg0);
S1_unk_D_86002F34_00C *BattleAnim_GetCameraContext(void);
s32 BattleAnim_GetSecondaryOwnerSpecies(void);
void BattleAnim_SetEffectStateFlag(u32 arg0);
u32 BattleAnim_GetEffectStateFlag(void);
u32 BattleAnim_GetImpactPhaseFlag(void);
f32 BattleAnim_GetCurrentOwnerScale(void);
f32 BattleAnim_GetSecondaryOwnerScale(void);
f32 BattleAnim_GetTertiaryOwnerScale(void);
f32 BattleAnim_GetCurrentOwnerEventScale(void);
void BattleAnim_AddOwnerMoveAnchorOffset(ActivePokemon *arg0, Vec3f *pos);
void BattleAnim_GetSecondaryOwnerAnchorPos(Vec3f *arg0);
s32 BattleAnim_GetTertiaryOwnerHitAnchorPos(Vec3f *arg0);
void BattleAnim_AddOwnerEventAnchorOffset(ActivePokemon *arg0, Vec3f *pos);
void func_84109B9C(u8 *arg0);
s32 BattleStage_PrimaryLightCallback(s32 arg0, SceneDirectionalLight *arg1);
s32 BattleStage_SecondaryLightCallback(s32 arg0, SceneDirectionalLight *arg1);
s32 BattleStage_AmbientLightCallback(s32 arg0, unk_func_8410A074 *node);
s32 BattleStage_GeoNoopCallback(u8 *arg0, s32 arg1);
s32 BattleStage_BeginSecondaryPassCallback(s32 arg0, s32 arg1);
s32 BattleStage_EndSecondaryPassCallback(s32 arg0, s32 arg1);
void BattleStage_DrawBackdrop(void);
void func_8410A600(void);
void BattleScene_UpdateDebugStepFrame(void);
s32 BattleScene_GeoEffectRenderCallback(s32 arg0, S1_GraphNode *arg1);
void func_8410A9D4_tail_void(void);
s32 func_8410AE34(s32 arg0, s32 arg1);
void BattleCam_EnableHorizontalSplit(void);
void BattleCam_EnableVerticalSplit(void);
void BattleCam_RefreshSplitViewports(void);
void BattleCam_ActivateSecondaryCamera(void);
void BattleCam_ActivatePrimaryCamera(void);
void BattleCam_AllocControllers(S1_unk_D_86002F34_00C *arg0, S1_unk_D_86002F34_00C *arg1);
void BattleCam_ResetCameraPlanes(S1_unk_D_86002F34_00C *arg0, S1_unk_D_86002F34_00C *arg1);
BattleCameraController *BattleCam_GetController(S1_unk_D_86002F34_00C *arg0);
void BattleCam_SetAnchorFromActorBone(ActivePokemon *arg0);
void BattleCam_ApproachWideOrbitEye(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, BattleCameraController *arg2, Vec3f *arg3);
void BattleCam_ApproachPresetOrbitEye(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, BattleCameraController *arg2, Vec3f *arg3);
void BattleCam_InitSendOutTrack(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, s32 arg2);
void BattleCam_StepOrBlendSendOutTrack(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, f32 arg2, f32 arg3, f32 arg4, s16 arg5);
void BattleCam_InitSideOriginPreset(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, s32 arg2);
void BattleCam_ApproachElevatedOrbit(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, BattleCameraController *arg2, Vec3f *arg3);
void BattleCam_ApplyLiveAnchorPreset(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, s32 arg2);
void BattleAnim_UpdateCameraHeightTarget(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleCam_RaiseEyeToTargetHeight(S1_unk_D_86002F34_00C *arg0, s32 arg1);
void BattleCam_DampenTargetHeight(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleCam_TrackActorWithDeadzone(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_AdjustCameraDistanceMild(BattleCameraController *arg0, f32 distance, s16 angle_x, s16 angle_y, Vec3f *origin, Vec3f *target);
void BattleAnim_AdjustCameraDistanceLowerBands(BattleCameraController *arg0, f32 distance, s16 angle_x, s16 angle_y, Vec3f *origin, Vec3f *target);
void BattleAnim_AdjustCameraDistanceStrong(BattleCameraController *arg0, f32 distance, s16 angle_x, s16 angle_y, Vec3f *origin, Vec3f *target);
void BattleAnim_AdjustCameraDistance(BattleCameraController *arg0, f32 distance, s16 pitch, s16 angle, Vec3f *from, Vec3f *to);
void BattleCam_UpdateOrbitAroundTarget(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleCam_UpdateOrbitUnlessCommand17(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleCam_SetSpeciesCloseUpShot(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleCam_UpdateArenaOverviewOrbit(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleCam_UpdateOverShoulderPan(S1_unk_D_86002F34_00C *arg0, u8 *arg1);
void BattleCam_InitTurnStartFocus(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleCam_UpdateTurnStartFocus(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleCam_CaptureEyeToTargetAngles(S1_unk_D_86002F34_00C *arg0, s32 arg1);
void BattleCam_PanTargetToNegativePi(S1_unk_D_86002F34_00C *arg0, s32 arg1);
void BattleCam_CaptureAndOffsetRotationY(S1_unk_D_86002F34_00C *arg0, s32 arg1);
void BattleCam_PanTargetToQuarterTurn(S1_unk_D_86002F34_00C *arg0, s32 arg1);
void BattleCam_InitHorizontalSplitView(S1_unk_D_86002F34_00C *arg0, s32 arg1);
void BattleCam_SetSplitSideEyePreset(S1_unk_D_86002F34_00C *arg0, f32 arg1);
void BattleAnim_ModelDispatch_162(u8 *arg0, s32 arg1);
void BattleAnim_ModelDispatch_163(u8 *arg0, s32 arg1);
void BattleCam_InitBattleEndWideShot(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleCam_UpdateBattleEndZoomOut(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleCam_SetFixedArenaWideShot(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleCam_InitLowArenaOrbit(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleCam_UpdateLowArenaOrbit(S1_unk_D_86002F34_00C *arg0, s32 arg1);
void BattleCam_InitHighArenaOrbit(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleCam_UpdateHighArenaOrbit(S1_unk_D_86002F34_00C *arg0, s32 arg1);
void BattleCam_InitEllipticArenaOrbit(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleCam_UpdateEllipticArenaOrbit(S1_unk_D_86002F34_00C *arg0, s32 arg1);
void BattleCam_SetArenaFixedCamera(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleCam_InitHalfDistanceLevelShot(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleCam_InitRecallHold(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleCam_InitSingleActorPreset(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleCam_InitFaintPreset(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleCam_InitOverShoulderShot(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleCam_InitBothActorsPreset(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleCam_InitLiveAnchorPreset(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleCam_InitFlyAscentHold(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleCam_InitDigEmergeHold(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleCam_InitRawOffsetPreset(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleCam_UpdateStandardTracking(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleCam_UpdateFaintTracking(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleCam_UpdateRecallTracking(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleCam_UpdateRevealOrbit(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleCam_UpdateSurfTracking(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleCam_InitVerticalSplitPreset(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleCam_InitSplitSidePreset(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_UpdateCameraFromInput(S1_unk_D_86002F34_00C *arg0, u8 *arg1);
void BattleCam_UpdateHitReaction(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleCam_SyncTargetToEffect(S1_unk_D_86002F34_00C *arg0, s32 arg1);
void BattleCam_InitResetPositionPreset(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleCam_UpdateHeightFollow(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleCam_InitDigBurrowPreset(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_UpdateBurrowCamera(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_UpdateDigEmergeCamera(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_InitArenaPresetCamera(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void func_8411123C(u8 *arg0, s32 arg1);
void BattleAnim_SetSubCameraStageSet(ActivePokemon *arg0, s32 arg1);
void BattleAnim_UpdateAudioProjections(S1_unk_D_86002F34_00C *arg0, u8 *arg1);
void BattleAnim_RunCameraStageCallbacks(S1_unk_D_86002F34_00C *arg0, u8 *arg1);
s32 BattleAnim_DispatchCameraLifecycle(s32 arg0, S1_unk_D_86002F34_00C *arg1, u8 *arg2);
void BattleAnim_AllocateSideObjects(void);
void BattleAnim_FinishActorAction(ActivePokemon *arg0);
void BattleAnim_ClearActiveEffects(void);
void func_84111C1C_padding(void);
void BattleAnim_ClearEffectsAndFadeSfx(void);
void BattleAnim_ClearTransientEffects(void);
void BattleAnim_SetActorFrameWithVoice(ActivePokemon *arg0, s32 arg1);
void BattleAnim_SetActorEventTrack(ActivePokemon *arg0, s32 arg1);
void BattleAnim_SetActorEventFrame(ActivePokemon *arg0, s32 arg1);
void BattleAnim_ClearFinishedEventTrack(ActivePokemon *arg0);
s32 BattleAnim_IsEventTrackComplete(ActivePokemon *arg0);
void BattleAnim_PlaySleepingHitAnim(ActivePokemon *arg0);
void func_841120A4(ActivePokemon *arg0);
void BattleAnim_PlayRecordAlignedFrame(ActivePokemon *arg0, s32 arg1, s32 arg2);
void BattleAnim_ResumeActorAnimation(ActivePokemon *arg0);
void BattleAnim_StartSleepAnimation(ActivePokemon *arg0);
void BattleAnim_ApplySleepPose(ActivePokemon *arg0);
s32 BattleAnim_LoopFullSleepAnim(ActivePokemon *arg0);
void BattleAnim_ApplyFreezePose(ActivePokemon *arg0);
void func_8411259C(void);
void BattleAnim_RunObjectCallbacks(ActivePokemon *arg0);
void BattleAnim_ResetOpponentToIdle(ActivePokemon *arg0);
void BattleAnim_CopySpeciesMetrics(ActivePokemon *arg0);
void BattleAnim_LoadModelResource(ActivePokemon *arg0);
void BattleAnim_LoadInitialCueTable(ActivePokemon *arg0);
void BattleAnim_InitActorAfterimages(ActivePokemon *arg0);
void BattleAnim_AttachActorModel(ActivePokemon *arg0, ActivePokemon *arg1, s16 arg2);
void BattleAnim_InitActorDisplayModel(ActivePokemon *arg0, s16 arg1, void *arg2);
void BattleAnim_RefreshActorAfterimages(ActivePokemon *arg0);
void BattleAnim_ReloadModelCueTable(ActivePokemon *arg0);
void BattleAnim_LoadSpecialModel(ActivePokemon *arg0);
void BattleAnim_SyncBothSubstituteModels(void);
void BattleAnim_RestoreFromSubstitute(ActivePokemon *arg0);
void BattleAnim_RebuildSpeciesModel(ActivePokemon *arg0);
void BattleAnim_RequestSpeciesModelLoad(SceneLoadContext *arg0, u16 arg1, Func80041FA0State arg2, s32 arg3);
void BattleAnim_LoadSpeciesTableRecords(ActivePokemon *arg0);
s32 BattleAnim_PollResourceListLoad(ActivePokemon *arg0);
s32 BattleAnim_TryCommitLoadedResources(ActivePokemon *arg0);
void BattleAnim_RequestBaseResourceList(ActivePokemon *arg0);
void BattleAnim_RequestMoveResourceList(ActivePokemon *arg0);
void BattleAnim_RequestHitResourceList(ActivePokemon *arg0);
void BattleAnim_LoadSpeciesCameraPreset(u8 *arg0);
void BattleAnim_ClearStaleStatusEffects(ActivePokemon *arg0);
void func_841137F0(u8 *arg0);
void BattleAnim_LoopIdleAnimation(ActivePokemon *arg0);
void BattleAnim_LoopFlyingIdleAnimation(ActivePokemon *arg0);
void BattleAnim_HoldDiglettBurrowPose(ActivePokemon *arg0);
s32 BattleAnim_ApplyStatusOrStatePose(ActivePokemon *arg0);
void BattleAnim_EnterIdleState(ActivePokemon *arg0);
void BattleAnim_EnterMinimizedIdleState(ActivePokemon *arg0);
void BattleAnim_UpdateIdleLoop(ActivePokemon *arg0);
void BattleAnim_ResetActorToIdlePose(ActivePokemon *arg0);
void BattleAnim_RequestWeatherVfxResources(ActivePokemon *arg0);
void BattleAnim_ConfigureGuardedCategoryCamera(ActivePokemon *arg0);
void BattleAnim_TriggerMoveEffectAndSfx(ActivePokemon *arg0);
void BattleAnim_PlayMoveSfxOnly(ActivePokemon *arg0);
void BattleAnim_ConfigureMoveTransform(ActivePokemon *arg0);
void BattleAnim_StartMoveResourceLoad(ActivePokemon *arg0);
void BattleAnim_BeginMoveExecution(ActivePokemon *a);
void BattleAnim_UpdateMoveTimeline(ActivePokemon *arg0);
void BattleAnim_UpdateMoveExecution(ActivePokemon *arg0);
void BattleAnim_StartFlyCharge(ActivePokemon *arg0);
void BattleAnim_ConfigureFlyAscentRecord(ActivePokemon *arg0);
void BattleAnim_BeginFlyAscent(ActivePokemon *arg0);
void BattleAnim_UpdateFlyCharge(ActivePokemon *arg0);
void BattleAnim_StartDigCharge(ActivePokemon *arg0);
void BattleAnim_ConfigureDigBurrowRecord(ActivePokemon *arg0);
void BattleAnim_UpdateDigSinkDepth(ActivePokemon *arg0);
void BattleAnim_BeginDigBurrow(ActivePokemon *arg0);
void BattleAnim_UpdateBurrowTransition(ActivePokemon *arg0);
void BattleAnim_StartDigEmerge(ActivePokemon *arg0);
void BattleAnim_ConfigureDigEmergeRecord(ActivePokemon *arg0);
void BattleAnim_UpdateDigEmergeFinish(ActivePokemon *arg0);
void BattleAnim_BeginDigEmerge(ActivePokemon *arg0);
void BattleAnim_UpdateDigEmerge(ActivePokemon *arg0);
void BattleAnim_StartChargeMove(ActivePokemon *arg0);
void BattleAnim_ConfigureChargeMoveRecord(ActivePokemon *arg0);
void BattleAnim_BeginChargeMove(ActivePokemon *arg0);
void BattleAnim_UpdateChargeMove(ActivePokemon *arg0);
void BattleAnim_ConfigureBeatUpRecord(ActivePokemon *arg0);
void BattleAnim_StartBeatUpAllyLoad(ActivePokemon *arg0);
void BattleAnim_SwapBeatUpAllyModel(ActivePokemon *arg0);
void BattleAnim_BeginBeatUpAllyAnim(ActivePokemon *arg0);
void BattleAnim_UpdateBeatUpAllyAttack(ActivePokemon *arg0);
void BattleAnim_UpdateBeatUpSequence(ActivePokemon *arg0);
void BattleAnim_ConfigureConfusionHitRecord(ActivePokemon *arg0);
void BattleAnim_StartConfusionSelfHit(ActivePokemon *arg0);
void BattleAnim_BeginConfusionSelfHit(ActivePokemon *arg0);
void BattleAnim_UpdateConfusionHitFinish(ActivePokemon *arg0);
void BattleAnim_UpdateConfusionSelfHit(ActivePokemon *arg0);
void BattleAnim_ConfigureAnimationCamera(ActivePokemon *arg0);
void BattleAnim_ComputeHitReactionDuration(ActivePokemon *arg0);
void BattleAnim_BeginMoveAnimation(ActivePokemon *arg0);
void BattleAnim_InitializeCategoryAction(ActivePokemon *arg0);
void BattleAnim_ShortenDurationOnKo(ActivePokemon *arg0);
void BattleAnim_CheckHitReactionEnd(ActivePokemon *arg0);
void BattleAnim_TriggerCriticalHitVfx(ActivePokemon *arg0);
void BattleAnim_UpdateMoveFramesAndCamera(ActivePokemon *arg0);
void BattleAnim_ApplyHitCameraShake(ActivePokemon *arg0);
void BattleAnim_PlayTargetHitCue(ActivePokemon *arg0);
void BattleAnim_PlayTargetHitAnimOnly(ActivePokemon *arg0);
void BattleAnim_TriggerLockOnHitCamera(ActivePokemon *arg0);
void BattleAnim_DispatchActionFeedback(ActivePokemon *arg0);
s32 BattleAnim_ShouldTriggerHitEffect(ActivePokemon *arg0);
void BattleAnim_UpdateUndergroundHitReaction(ActivePokemon *arg0);
void BattleAnim_UpdateFlyingHitReaction(ActivePokemon *arg0);
void BattleAnim_UpdateTimedMoveEvents(ActivePokemon *arg0);
void BattleAnim_UpdateFreezeHitReaction(ActivePokemon *arg0);
void BattleAnim_UpdateFreezeAfterSubBreak(ActivePokemon *a);
void BattleAnim_UpdateFrozenTargetHit(ActivePokemon *arg0);
void BattleAnim_UpdateThawOnHit(ActivePokemon *arg0);
void BattleAnim_UpdateSleepInflictHit(ActivePokemon *arg0);
void BattleAnim_UpdateMissedMoveTarget(ActivePokemon *arg0);
void BattleAnim_UpdateMissedMoveFrozenTarget(ActivePokemon *arg0);
void BattleAnim_UpdateMissedMoveSleepingTarget(ActivePokemon *arg0);
void BattleAnim_DispatchAnimationStart(ActivePokemon *arg0);
void BattleAnim_InitResidualEffectRow(ActivePokemon *arg0);
void BattleAnim_DispatchCategoryRecord(ActivePokemon *arg0);
void BattleAnim_RefreshCategoryCamera(ActivePokemon *arg0);
void BattleAnim_UpdateCategoryActionTimeline(ActivePokemon *arg0);
void BattleAnim_InitWeatherOrParalysisRow(ActivePokemon *arg0);
void BattleAnim_DispatchDelayedCategory(ActivePokemon *arg0);
void BattleAnim_WaitWeatherOrParalysisLoad(ActivePokemon *arg0);
void BattleAnim_UpdateWeatherOrParalysis(ActivePokemon *arg0);
void BattleAnim_InitWakeUpSequence(ActivePokemon *arg0);
void BattleAnim_UpdateModelEventSequence(ActivePokemon *arg0);
void BattleAnim_InitStatusCheckRow(ActivePokemon *arg0);
void BattleAnim_InitializeCategorySequence(ActivePokemon *arg0);
void BattleAnim_UpdateStatusCheckSequence(ActivePokemon *arg0);
void BattleAnim_InitConfusionCheckRow(ActivePokemon *arg0);
void BattleAnim_SetupConfusionCheckCamera(ActivePokemon *arg0);
void BattleAnim_UpdateConfusionCheck(ActivePokemon *arg0);
void BattleAnim_ClampFaintFinalFrame(ActivePokemon *arg0);
void BattleAnim_InitFaintTimingAndCamera(ActivePokemon *arg0);
void BattleAnim_InitFaintRow(ActivePokemon *arg0);
void BattleAnim_LoadFaintEffectResources(ActivePokemon *arg0);
void BattleAnim_StartFaintAnimation(ActivePokemon *arg0);
void BattleAnim_UpdateFaintSequence(ActivePokemon *arg0);
void BattleAnim_InitFaintedRecallRow(ActivePokemon *arg0);
void BattleAnim_UpdateFaintedRecall(ActivePokemon *arg0);
void BattleAnim_ResetPackedModelState(ActivePokemon *arg0);
void BattleAnim_PollModelReload(ActivePokemon *arg0);
void BattleAnim_FinishModelReload(ActivePokemon *arg0);
void BattleAnim_InitBeatUpModelRestore(ActivePokemon *arg0);
void BattleAnim_PollBeatUpModelRestore(ActivePokemon *arg0);
void BattleAnim_FinishBeatUpModelRestore(ActivePokemon *arg0);
void BattleAnim_InitSwitchOutRecallRow(ActivePokemon *arg0);
void BattleAnim_StartSwitchOutRecall(ActivePokemon *arg0);
void BattleAnim_FinishSwitchOutRecall(ActivePokemon *arg0);
void BattleAnim_UpdateModelSwapRoar(ActivePokemon *arg0);
void BattleAnim_RequestTransformModelLoad(ActivePokemon *arg0);
void BattleAnim_PollTransformModelLoad(ActivePokemon *arg0);
void BattleAnim_LoadTransformMoveParams(ActivePokemon *arg0);
void BattleAnim_InitTransformMoveRow(ActivePokemon *arg0);
void BattleAnim_StartTransformMove(ActivePokemon *arg0);
void BattleAnim_UpdateTransformCast(ActivePokemon *arg0);
void BattleAnim_UpdateTransformSequence(ActivePokemon *arg0);
void BattleAnim_InitSubstituteCreateRow(ActivePokemon *arg0);
void BattleAnim_StartSubstituteCreate(ActivePokemon *arg0);
void BattleAnim_UpdateSubstituteCreate(ActivePokemon *arg0);
void BattleAnim_InitSubstituteBreakRow(ActivePokemon *arg0);
void BattleAnim_StartSubstituteBreak(ActivePokemon *arg0);
void BattleAnim_UpdateSubstituteBreak(ActivePokemon *arg0);
void BattleAnim_SyncForcedSwitchSpecies(ActivePokemon *arg0);
void BattleAnim_InitForcedSwitchInRow(ActivePokemon *arg0);
void BattleAnim_PollForcedSwitchInLoad(ActivePokemon *arg0);
void BattleAnim_UpdateForcedSwitchIn(ActivePokemon *arg0);
void BattleAnim_SyncSendOutSpecies(ActivePokemon *arg0);
void BattleAnim_InitializePackedModelState(ActivePokemon *arg0);
void BattleAnim_PollSendOutModelLoad(ActivePokemon *arg0);
void BattleAnim_UpdateCategoryCameraSequence(ActivePokemon *arg0);
void BattleAnim_InitIntroSendOutRow(ActivePokemon *arg0);
void BattleAnim_StartIntroFirstMonReveal(ActivePokemon *arg0);
void BattleAnim_UpdateSideTrackViewportTransition(ActivePokemon *arg0);
void BattleAnim_InitIntroDualBallRow(ActivePokemon *arg0);
void BattleAnim_StartIntroDualBallThrow(ActivePokemon *arg0);
void BattleAnim_UpdateIntroDualBallThrow(ActivePokemon *arg0);
void BattleAnim_InitTrack5SendOutRow(ActivePokemon *arg0);
void BattleAnim_StartTrack5FirstMonReveal(ActivePokemon *arg0);
void BattleAnim_UpdateSideViewportTransition(ActivePokemon *arg0);
void BattleAnim_InitTrack5IntroBallRow(ActivePokemon *arg0);
void BattleAnim_WaitTrack5IntroBallLoad(ActivePokemon *arg0);
void BattleAnim_UpdateTimedEffectSequence(ActivePokemon *arg0);
void BattleAnim_Dispatch_204(ActivePokemon *arg0);
void BattleAnim_Dispatch_205(ActivePokemon *arg0);
void BattleAnim_Dispatch_211(ActivePokemon *arg0);
void BattleAnim_UpdateVictoryCamera(ActivePokemon *arg0);
void BattleAnim_InitIdleRoarRow(ActivePokemon *arg0);
void BattleAnim_UpdateIdleRoar(ActivePokemon *arg0);
void BattleAnim_InitDebugAnimPlaybackRow(ActivePokemon *arg0);
void BattleAnim_UpdateDebugAnimPlayback(ActivePokemon *arg0);
void BattleAnim_SelectIntroCameraTrack(void);
void BattleAnim_InitializeActorFromSide(ActivePokemon *arg0);
void BattleAnim_InitializeBattleActors(void);
void BattleAnim_UpdateActorsNormal(void);
void BattleAnim_UpdateBothSideCallbacks(void);
s32 BattleAnim_DispatchLifecycle(s32 arg0);
void BattleThumbnail_AllocateContexts(void);
void func_8411F688(S1_unk_D_86002F34_00C *arg0, S1_unk_D_86002F34_00C *arg1);
s32 BattleThumbnail_DispatchLifecycle(s32 arg0, S1_unk_D_86002F34_00C *arg1, S1_unk_D_86002F34_00C *arg2);
void func_8411F710(void);
void func_8411F718(void);
s32 BattleAnim_DispatchDebugDraw(void);
s32 BattleDispatch_GetSideByActor(ActivePokemon *arg0);
s32 BattleDispatch_IsSideFlying(s32 arg0);
s32 BattleDispatch_IsSideUnderground(s32 arg0);
s32 BattleDispatch_IsSideFrozen(s32 arg0);
s32 BattleDispatch_IsSideSleeping(s32 arg0);
s32 BattleDispatch_IsSideFainted(s32 arg0);
void BattleDispatch_StartIdleCameraShot(s32 arg0, s32 arg1);
void BattleDispatch_StartArenaOverview(s32 arg0, s32 arg1);
void BattleDispatch_StartTurnFocus(s32 arg0, s32 arg1);
void BattleDispatch_StartDigEmerge(s32 arg0, s32 arg1);
void func_8411FB2C_padding(void);
void BattleDispatch_StartConfusionHit(s32 arg0, s32 arg1);
void BattleDispatch_StartStatusFocus(s32 arg0, s32 arg1);
void BattleDispatch_StartHitReaction(s32 arg0, s32 arg1);
void BattleDispatch_StartFaintSequence(s32 arg0, s32 arg1);
void BattleDispatch_StartWakeUpSequence(s32 arg0, s32 arg1);
void BattleDispatch_StartModelRestore(s32 arg0, s32 arg1);
void BattleDispatch_StartModelReload(s32 arg0, s32 arg1);
void BattleDispatch_StartDualSendOut(s32 arg0, s32 arg1);
void BattleDispatch_StartSwitchIn(s32 arg0, s32 arg1);
void BattleDispatch_StartForcedSwitchIn(s32 arg0, s32 arg1);
void BattleDispatch_StartRecallSwitchOut(s32 arg0, s32 arg1);
void BattleDispatch_StartConfusionAnim(s32 arg0, s32 arg1);
void BattleDispatch_StartResidualEffect(s32 arg0, s32 arg1);
void BattleDispatch_StartSubstituteMove(s32 arg0, s32 arg1);
void BattleDispatch_StartTransformMove(s32 arg0, s32 arg1);
void BattleDispatch_StartSubstituteBreak(s32 arg0, s32 arg1);
void BattleDispatch_StartWeatherOrParalysis(s32 arg0, s32 arg1);
s32 BattleSnapshot_ConsumeTrigger(void);
void BattleSnapshot_SetCommand(u8 arg0, u16 arg1, u8 arg2);
void BattleSnapshot_SetDuration(u16 arg0);
void BattleSnapshot_TickDuration(void);
void BattleDispatch_ProcessSnapshotCommand(void);
f32 * BattleAnim_Vec3fCopy(f32 *arg0, f32 *arg1);
s16 * BattleAnim_Vec3sCopy(s16 *arg0, s16 *arg1);
void BattleAnim_ResetActorAndCameraUp(ActivePokemon *arg0);
void BattleAnim_ClearActorTransformState(ActivePokemon *arg0);
void BattleAnim_InitActorFromActionFlags(ActivePokemon *arg0);
void BattleAnim_PrepareBothActorsForCamera(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_PrepareOpponentForCamera(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_PrepareArenaActorsForCamera(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_ShowActorAfterimages(ActivePokemon *arg0);
void BattleAnim_InitFlyAscentMotion(ActivePokemon *arg0);
void BattleAnim_UpdateFlyAscentMotion(ActivePokemon *arg0);
void BattleAnim_InitSubmissionSpin(ActivePokemon *arg0);
void BattleAnim_UpdateStagedTurn(ActivePokemon *arg0);
void BattleAnim_InitRapidSpinMotion(ActivePokemon *arg0);
void BattleAnim_UpdateRapidSpinMotion(ActivePokemon *arg0);
void BattleAnim_InitFaceAwayTurn(ActivePokemon *arg0);
void BattleAnim_UpdateFaceAwayTurn(ActivePokemon *arg0);
void BattleAnim_InitDigSpinMotion(ActivePokemon *arg0);
void BattleAnim_UpdateDigSpinMotion(ActivePokemon *arg0);
void BattleAnim_InitAgilityOscillation(ActivePokemon *arg0);
void BattleAnim_UpdateWideOscillation(ActivePokemon *arg0);
void BattleAnim_InitSeismicTossFlip(ActivePokemon *arg0);
void BattleAnim_UpdateSeismicTossFlip(ActivePokemon *arg0);
void BattleAnim_InitDoubleTeamClones(ActivePokemon *arg0);
void BattleAnim_UpdateDoubleTeamClones(ActivePokemon *arg0);
void BattleAnim_InitFaintAttackClones(ActivePokemon *arg0);
void BattleAnim_UpdateFaintAttackClones(ActivePokemon *arg0);
void func_84122990(ActivePokemon *arg0);
void BattleAnim_UpdateMinimizeShrink(ActivePokemon *arg0);
void BattleAnim_InitSurfTerrainRide(ActivePokemon *arg0);
void BattleAnim_UpdateTerrainPose(ActivePokemon *arg0);
void BattleAnim_InitMeditateStretch(ActivePokemon *arg0);
void BattleAnim_UpdateMeditateStretch(ActivePokemon *arg0);
void BattleAnim_InitBellyDrumBounce(ActivePokemon *arg0);
void BattleAnim_UpdateBellyDrumBounce(ActivePokemon *arg0);
void BattleAnim_InitWaterfallClimb(ActivePokemon *arg0);
void BattleAnim_UpdateWaterfallClimb(ActivePokemon *arg0);
void GalleryCamera_RotateVecByMatrix(S1_Vec3f* arg0, MtxF* arg1);
void BattleAnim_InitSignedRotatedMotion(ActivePokemon *arg0);
void BattleAnim_UpdateSignedRotatedMotion(ActivePokemon *arg0);
void BattleAnim_InitRotatedMotion(ActivePokemon *arg0);
void BattleAnim_UpdateRotatedMotion(ActivePokemon *arg0);
void BattleAnim_InitAuxiliaryGravityMotion(ActivePokemon *arg0);
void BattleAnim_UpdateAuxiliaryGravityMotion(ActivePokemon *arg0);
void BattleAnim_InitSquishHitReaction(ActivePokemon *arg0);
void BattleAnim_UpdateSquishHitReaction(ActivePokemon *arg0);
void func_84123914(ActivePokemon *arg0);
void BattleAnim_UpdateWithdrawShrink(ActivePokemon *arg0);
void func_841239E0(ActivePokemon *arg0);
void BattleAnim_UpdateLassoHitSqueeze(ActivePokemon *arg0);
void BattleAnim_InitRolloutHitReaction(ActivePokemon *arg0);
void BattleAnim_UpdateRolloutHitReaction(ActivePokemon *arg0);
void BattleAnim_InitParalysisShiver(ActivePokemon *arg0);
void BattleAnim_UpdateTimedOscillation(ActivePokemon *arg0);
void BattleAnim_InitDestinyBondStretch(ActivePokemon *arg0);
void BattleAnim_UpdateDestinyBondStretch(ActivePokemon *arg0);
void BattleAnim_InitMovementByType(ActivePokemon *arg0, s32 arg1);
void BattleAnim_UpdateMovementByType(ActivePokemon *arg0, s32 arg1);
void func_841242C0(void);
void func_841242C8(ActivePokemon *arg0);
void func_841242D0(ActivePokemon *arg0);
void BattleDebug_DispatchActorMode(void);
void Battle_ApplyAccuracyEvasionStages(u8 *accuracy, u8 accuracy_stage, u8 evasion_stage);
u8 BattleDamage_ComputeFlailReversalPower(u16 numerator, u16 denominator);
void BattleSnapshot_BuildUserActionFailHeader(u8 arg0);
void BattleSnapshot_BuildDestinyBondKoHeader(u8 arg0);
void BattleSnapshot_AppendEffectivenessMessage(u8 arg0);
void BattleSnapshot_AppendEndureOrBandMessage(u8 arg0);
void BattleSnapshot_AppendSubstituteHitMessage(u8 arg0);
void BattleSnapshot_QueueSubstituteBreak(u8 arg0);
void BattleSnapshot_UpdateCurrentHitResult(void);
void BattleSnapshot_BuildTurnStartHeader(u8 arg0);
void BattleSnapshot_BuildSwitchOutHeader(u8 arg0);
void BattleSnapshot_BuildSwitchInHeader(u8 arg0, s32 arg1, s32 arg2);
void Battle_SeedRandomByteBuffer(u32 seed);
u8 BattleRng_NextByte(void);
u8 BattleRng_GetBufferByte(u8 arg0);
u8 BattleRng_GetBufferIndex(void);
s32 BattleItem_IsConsumableHeldItem(u8 arg0);
u8 BattleUtil_SwapByteNibbles(u8 arg0);
s32 BattleDamage_ShouldUseModifiedStats(u8 arg0);
void BattleCommand_RestartForCalledMove(void);
void BattleCommand_SeekBackwardToOpcode(u8 arg0);
void BattleCommand_TerminateStream(void);
void BattleStats_ApplyInverseStageMultiplier(u16 *arg0, u16 arg1, u8 arg2);
void BattleStats_RecalculateSingleStat(u8 arg0, u8 arg1);
void BattleItem_TryCureConfusion(u8 arg0);
s32 BattleStats_IsBlockedByMist(u8 arg0);
s32 BattleStats_CanApplyTargetStageChange(u8 arg0, u8 arg1);
void BattleStats_ApplyGuardedStageChange(u8 side, u8 stat, u8 amount, u8 lower);
void BattleStats_ApplyUnguardedStageChange(u8 arg0, u8 arg1, u8 arg2, u8 arg3);
s32 BattleParty_CountAliveInRange(u8 arg0, u8 arg1, u8 arg2);
void BattleParty_CountActiveTrainerAlive(u8 arg0);
s32 BattleTurn_IsActingFirst(void);
s32 BattleMon_FindMoveSlotOneBased(u8 arg0, u8 arg1);
s32 BattleMove_IsSleepTalkEffectExcluded(u8 move);
void BattleMove_ClearMultiTurnState(u8 arg0);
s32 BattleMove_IsLockedInMultiTurn(u8 arg0);
void BattleTurn_AbortMoveExecution(void);
void BattleDamage_PrepareConfusionSelfHit(void);
void BattleMove_PrepareActiveMoveStream(void);
void BattleTurn_ApplyConfusionSelfDamage(void);
void BattleMon_ClearBothInfatuation(void);
void BattleSnapshot_QueueMoveNoEffect(u8 arg0, u8 arg1, u8 arg2);
void BattleSnapshot_QueueMoveMissed(u8 arg0, u8 arg1, u8 arg2);
void BattleMove_ResolveSelectedMoves(void);
s32 BattleDamage_CalcHiddenPowerPower(u16 dvs);
s32 BattleDamage_CalcHiddenPowerType(u16 arg0);
s32 BattleParty_HasAliveMonWithStatus(u8 arg0, u16 arg1);
s32 BattleDialogue_CanComSpeak(u8 a);
void BattleTurn_CheckMoveStatus(void);
void BattleMove_AnnounceUse(void);
void BattleMove_DeductActiveMovePp(void);
void BattleDamage_RollCriticalHit(void);
void BattleDamage_PrepareAttackDefense(void);
void BattleDamage_ApplyTypeAndWeather(void);
void BattleMove_MarkMissed(void);
s32 BattleMove_IsBlockedBySemiInvulnerable(void);
s32 BattleMove_IsThunderInRain(void);
void BattleMove_ApplyAccuracyModifiers(void);
void BattleMove_CheckHitAccuracy(void);
void BattleEffect_HandleMoveFailure(void);
void BattleEffect_AccumulateBideDamage(void);
void BattleDamage_ApplyDamageToTarget(void);
void BattleDamage_ResetCritFlag(void);
void BattleEffect_CheckTargetFaintAndDestinyBond(void);
void BattleEffect_BuildTargetRage(void);
void BattleEffect_ApplySecondaryPoison(void);
void BattleEffect_ApplySleep(void);
void BattleEffect_ApplyHpDrain(void);
void BattleEffect_ApplyDreamEaterDrain(void);
void BattleEffect_ApplySecondaryBurn(void);
void BattleEffect_ApplySecondaryFreeze(void);
void BattleEffect_ApplySecondaryParalyze(void);
void BattleEffect_ApplyBoomSelfKo(void);
void BattleEffect_ApplyMirrorMove(void);
void func_84129B60_padding1(void);
s32 BattleEffect_HasValidConversionMove(void);
void BattleEffect_ApplyConversion(void);
void BattleEffect_ApplyHaze(void);
void BattleEffect_UpdateOrUnleashBide(void);
void BattleEffect_StartBide(void);
s32 BattleEffect_CanForceSwitchOut(u8 arg0);
void BattleEffect_ForceSwitchOut(void);
void BattleEffect_AdvanceMultiHitLoop(void);
void BattleEffect_ApplyFlinch(void);
void BattleEffect_ApplyOneHitKo(void);
void BattleEffect_ApplyRecoilDamage(void);
void BattleEffect_ApplyMist(void);
void BattleEffect_ApplyFocusEnergy(void);
void BattleEffect_ApplyConfusion(void);
void BattleEffect_ApplySecondaryConfusion(void);
void BattleEffect_ApplyRecoveryOrRest(void);
void BattleEffect_ApplyTransform(void);
void BattleEffect_ApplyScreen(void);
void BattleEffect_ApplyPoisonOrToxic(void);
void BattleEffect_ApplyParalyze(void);
void BattleEffect_ApplySubstitute(void);
s32 BattleEffect_CanMimicTargetMove(void);
void BattleEffect_ApplyMimic(void);
s32 BattleEffect_IsMetronomeMoveExcluded(u8 arg0);
void BattleEffect_ApplyMetronome(void);
void BattleEffect_ApplyLeechSeed(void);
void BattleEffect_ApplySplash(void);
void BattleEffect_ApplyDisable(void);
void BattleEffect_ApplyTwoTurnCharge(void);
void BattleCommand_CheckChargeTurn(void);
void BattleCommand_ApplyTrapTarget(void);
void BattleCommand_StartRampage(void);
void BattleCommand_CheckRampage(void);
void BattleDamage_ApplySpecialFormula(void);
void BattleCommand_Counter(void);
void BattleEffect_ApplyEncore(void);
void BattleEffect_ApplyPainSplit(void);
void BattleCommand_CheckSnoreSleep(void);
s32 BattleEffect_IsConversion2TypeValid(u8 arg0, u8 arg1);
void BattleCommand_Conversion2(void);
void BattleCommand_LockOn(void);
void BattleCommand_Sketch(void);
void BattleCommand_DefrostOpponent(void);
s32 BattleMove_HasSleepTalkChoice(void);
s32 BattleMove_IsSleepTalkSlotEligible(u8 slot);
void BattleCommand_SleepTalk(void);
void BattleCommand_DestinyBond(void);
void BattleCommand_Spite(void);
void BattleCommand_FalseSwipe(void);
void BattleEffect_ClearPartyStatus(void);
void BattleCommand_ApplyHeldFlinch(void);
void BattleCommand_ScaleTripleKickDamage(void);
void BattleCommand_IncrementKickCounter(void);
void BattleCommand_Thief(void);
void BattleCommand_ApplyMeanLook(void);
void BattleCommand_Nightmare(void);
void BattleCommand_NoOp074(void);
void BattleCommand_Curse(void);
s32 BattleEffect_RollProtectChance(void);
void BattleCommand_Protect(void);
void BattleCommand_Spikes(void);
void BattleCommand_Foresight(void);
void BattleCommand_PerishSong(void);
void BattleCommand_StartSandstorm(void);
void BattleCommand_Endure(void);
void BattleCommand_CheckRollout(void);
void BattleCommand_RolloutPower(void);
void BattleCommand_NoOp084(void);
void BattleAnim_Table_84186004_000(void);
s32 BattleEffect_CanApplyAttract(void);
void BattleCommand_Attract(void);
void BattleCommand_ReturnPower(void);
void BattleEffect_ApplyPresent(void);
void BattleDamage_AccumulateBaseDamage(void);
void BattleCommand_FrustrationPower(void);
void BattleCommand_Safeguard(void);
void BattleCommand_CheckSafeguard(void);
void BattleCommand_MagnitudePower(void);
void BattleCommand_BatonPass(void);
void BattleCommand_PursuitDouble(void);
void BattleCommand_ClearHazards(void);
void BattleEffect_HealByWeather(void);
void BattleCommand_MorningSun(void);
void BattleCommand_Synthesis(void);
void BattleCommand_Moonlight(void);
void BattleCommand_HiddenPower(void);
void BattleCommand_StartRain(void);
void BattleCommand_StartSun(void);
void BattleCommand_EmitStatUpMessage(void);
void BattleCommand_EmitStatDownMessage(void);
void BattleCommand_ReportStatUpFailure(void);
void BattleCommand_ReportStatDownFailure(void);
void BattleCommand_RollEffectChance(void);
void BattleCommand_SwapAttackerDefender(void);
void BattleCommand_ApplyGuaranteedFlinch(void);
void BattleCommand_BellyDrum(void);
void BattleCommand_PsychUp(void);
void BattleCommand_DoubleFlyingDamage(void);
void BattleCommand_DoubleUndergroundDamage(void);
void BattleCommand_MirrorCoat(void);
void BattleCommand_CheckFutureSight(void);
void BattleCommand_FutureSight(void);
void BattleCommand_DoubleMinimizeDamage(void);
void BattleCommand_SkipSunCharge(void);
void BattleCommand_ThunderAccuracy(void);
void BattleCommand_Teleport(void);
void BattleCommand_BeatUp(void);
void BattleCommand_ScaleRageDamage(void);
void BattleCommand_CheckFixedDmgImmunity(void);
void BattleCommand_AllStatsUp(void);
void BattleCommand_EmitBideImpact(void);
void BattleCommand_BeatUpFailText(void);
void BattleCommand_ZeroDamageOnMiss(void);
void BattleCommand_ApplyTriAttackStatus(void);
void BattleCommand_SyncFirstHitEff(void);
void BattleCommand_SetDefenseCurlFlag(void);
void BattleCommand_EmitMoveUseAnim(void);
void BattleCommand_EmitTripleKickAnim(void);
void BattleCommand_EmitMultiHitImpact(void);
void BattleCommand_EmitTrappingImpact(void);
void BattleCommand_EmitSelfStatUpAnim(void);
void BattleCommand_EmitSecondaryStatDown(void);
void BattleCommand_RunSequence(void);
void Battle_ProcessBerserkGene(void);
s32 Battle_ApplyResidualStatusDamage(u8 side);
s32 Battle_CompareMovePriority(void);
s32 Battle_CompareSpeedOrder(void);
s32 Battle_SelectTurnOrder(void);
void Battle_CheckActiveFaints(void);
void Battle_ResolveFutureSight(void);
void Battle_StepWeatherEffects(void);
void Battle_ApplyTrappingDamage(void);
void Battle_StepPerishSongCounters(void);
void Battle_ProcessLeftoversHealing(void);
void Battle_ProcessPpRestoringHeldItems(void);
void Battle_RollFreezeThaw(void);
void Battle_StepSafeguardTimers(void);
void Battle_StepScreenTimers(void);
void func_841330B4(void);
void Battle_ProcessLowHpHeldItems(void);
void Battle_StepEncoreTimers(void);
s32 Battle_TriggerPursuitOnSwitch(u8 arg0);
void Battle_ProcessEndOfTurnEffects(void);
void Battle_ApplyForcedSwitchIn(u8 arg0, u8 arg1);
void Battle_ExecuteManualSwitch(u8 arg0);
s32 Battle_CanSelectTurnAction(u8 arg0);
u8 Battle_GetTurnChoicePromptMode(u8 arg0);
void Battle_ResetTeamTurnState(u8 arg0);
void Battle_InitPartnerSplitFlags(void);
void Battle_InitializeBattleState(void);
void Battle_ExecuteTurnActions(void);
void BattleThread_MainLoop(void *arg0);
void BattleThread_Create(void);
void BattleThread_Start(void);
void BattleThread_Destroy(void);
s32 BattleThread_WaitSyncMessage(void);
void BattleThread_SendSyncMessage(OSMesg arg0);
s32 Battle_RoundFloatHalfUp(f32 arg0);
s32 BattleSnapshot_StepDelayTimer(u16 arg0, s16 *arg1, u16 *arg2);
s32 BattleSnapshot_GetCurrentCommand(void);
void BattleSnapshot_BuildPrevHeader(u8 arg0, u8 arg1);
void BattleSnapshot_SetBookmarkedHitResult(u8 arg0, u8 arg1);
void BattleSnapshot_OrPrevAnimFlags(u8 arg0);
void BattleSnapshot_OrBookmarkedAnimFlags(u8 arg0, u8 arg1);
void BattleSnapshot_SetSideFlags(BattleSnapshot *arg0, u8 arg1, u8 arg2);
void BattleSnapshot_ClearSideFlags(BattleSnapshot *arg0, u8 arg1, u8 arg2);
void BattleSnapshot_SetPrevAnimParams(u8 arg0, u8 arg1);
void BattleSnapshot_SetBookmarkedAnimParams(u8 arg0, u8 arg1, u8 arg2);
void BattleSnapshot_SetPrevPartyMember(u8 arg0, u8 arg1);
void BattleSnapshot_SetPrevSideAppearance(u8 arg0);
void func_841352DC_padding1(void);
void func_841352DC_padding2(void);
void BattleHud_SlideOutSidePanels(u8 arg0);
s32 BattleSnapshot_AreSideChangesDone(void);
s32 BattleSnapshot_IsDialogueWaitDone(void);
void BattleSnapshot_CheckSwitchInReset(BattleSnapshot *arg0);
void Battle_StartExitFadeOut(u8 arg0);
void BattleSnapshot_TryDequeueNext(void);
void BattleSnapshot_UpdatePump(void);
void BattleSnapshot_AppendBookmarkedText(u8 arg0, u16 arg1);
void BattleSnapshot_SetCurrentDialogue(u8 arg0, s16 arg1, u16 arg2, u16 arg3);
void BattleSnapshot_SetPrevDialogue(u8 arg0, s16 arg1, u16 arg2, u16 arg3);
s32 BattleDialogue_CompareEntries(u8 *arg0, u8 *arg1);
s32 BattleDialogue_MatchSubParam(u8 arg0, u8 arg1, u8 arg2);
u8 * BattleDialogue_SelectEntry(u8 arg0, u8 arg1, u8 arg2);
s32 BattleDialogue_RollFrequency(u8 *arg0);
s32 BattleSnapshot_TryQueueBookmarkedDialogue(u8 arg0, u8 arg1, s16 arg2, u16 arg3, u8 arg4, u8 arg5);
s32 BattleDialogue_HasEventRule(u8 arg0, u8 arg1);
void BattleDialogue_ClearArmedEvents(u8 arg0);
void BattleDialogue_RegisterDefaultEntries(u8 arg0);
void BattleDialogue_InitAllSides(void);
void BattleSnapshot_SetBookmarkedTextMeta(u8 arg0, u8 arg1, s16 arg2);
void BattleSnapshot_SetBookmarkedSideStatus(u8 arg0, u8 arg1, s32 arg2, u16 arg3);
void BattleSnapshot_AdvanceWriteSlot(void);
void BattleSnapshot_ClearBookmarks(void);
void BattleSnapshot_AdvanceSideChanges(void);
void BattleAnnouncer_DispatchTextId(u8 arg0, u16 arg1);
void BattleAnnouncer_FlushTextBlock(BattleSnapshotText *arg0);
void BattleHud_ShowTrainerDialogue(BattleSnapshotDialogue *arg0);
void BattleHud_HideTrainerDialogue(void);
void BattleHud_ShowBattleText(BattleSnapshotText *arg0);
s32 BattleHud_HideBattleText(void);
void BattleSnapshot_UpdateDisplay(void);
void BattleSnapshot_ApplySideChanges(BattleSnapshot *arg0);
void BattleSnapshot_FlushAllImmediate(void);
void BattleSnapshot_ClearFrameFlags(void);
void BattleHud_RestoreBattleHpBox(u8 arg0);
void BattleSnapshot_FlushAndWait(void);
void BattleHud_ShowSelectionMenu(u8 arg0);
void BattleHud_SlideOutBattleHpBox(u8 arg0);
void BattleReplay_RecordChoice(u8 arg0, u8 arg1);
void Battle_ScanIllegalPartyMoves(void);
s32 BattleSelection_IsAllowedPartnerSlot(u8 arg0, u8 arg1);
void BattleSelection_CloseMoveInspect(u8 arg0);
void BattleSelection_ShowDualRosterOverlay(u8 arg0);
void BattleSelection_ShowPartyMonDetail(u8 arg0, u8 arg1, s8 arg2, u8 arg3);
void BattleSelection_ShowCoopMonDetail(u8 arg0, u8 arg1, u8 arg2);
void BattleSelection_CloseRosterInspect(u8 arg0, u8 arg1);
void BattleSelection_CloseDualRosterInspect(u8 arg0);
void BattleSelection_HandleRosterInput(s32 arg0);
void BattleSelection_HandleConfirmedInput(u8 arg0);
void BattleSelection_UpdateHumanInput(s32 arg0);
void BattleSelection_UpdateComDriver(s32 arg0);
void BattleSelection_AutoResolveTimeout(u8 arg0);
void BattleSelection_UpdateReplayDriver(u8 arg0);
void BattleSelection_UpdateAllSides(void);
void Battle_JudgeTimeUpWinner(void);
void Battle_RenderBlankFallback(void);
void Battle_UpdatePhase(void);
u8 * BattleSnapshot_GetActiveTextBlock(void);
BattleSnapshotDialogue *BattleSnapshot_GetActiveDialogue(void);
void Battle_MainLoop(void);
void Battle_InitActiveMonFromParty(BattleMonRuntime *arg0, BattleMon *arg1);
void BattleSelection_InitSideStates(void);
void BattleSnapshot_InitializeBuffer(void);
u8 Battle_Entry(s32 arg0, s32 arg1);
void BattleUi_SetFillColor(u16 arg0, u16 arg1, u16 arg2, u16 arg3);
void BattleUi_SetEnvColor(u8 arg0, u8 arg1, u8 arg2, u8 arg3);
void BattleUi_LoadHudTextures(u8 arg0);
void BattleUi_LoadHudTextBanks(u8 arg0);
void func_8413E8DC(void);
void BattleUi_LoadBorderTexture(void);
void BattleUi_DrawTexturedBorder(s16 x, s16 y, u16 width, u16 height);
void BattleUi_LoadPanelBgTexture(void);
void BattleUi_DrawPanelBackground(s16 arg0, s16 arg1, u16 arg2, u16 arg3);
void BattleUi_LoadCommandButtonTexture(void);
void BattleUi_DrawCommandButton(s16 arg0, s16 arg1);
void BattleUi_LoadMoveButtonTexture(void);
void BattleUi_DrawMoveButton(s16 arg0, s16 arg1);
void BattleUi_LoadDigitSheetTexture(void);
void BattleUi_DrawControllerButtonIcon(s16 arg0, s16 arg1, u16 arg3);
void BattleUi_DrawHoldRHintIcon(s16 arg0, s16 arg1);
void BattleUi_DrawMoveHintIcon(s16 arg0, s16 arg1);
void BattleUi_DrawRosterHintIcon(s16 arg0, s16 arg1);
void BattleUi_DrawTimerLabelIcon(s16 arg0, s16 arg1);
void BattleUi_DrawTimerColonIcon(s16 arg0, s16 arg1);
void BattleUi_LoadHpBarTexture(void);
void BattleUi_SetHpBarPrimColor(u16 arg0, u16 arg1);
void BattleUi_LoadHpLabelTexture(void);
void BattleUi_DrawHpLabel(s16 arg0, s16 arg1);
void BattleUi_LoadHandCursorTexture(void);
void BattleUi_DrawHandCursor(s16 arg0, s16 arg1);
void BattleUi_DrawHealthyPokeBallIcon(s16 arg0, s16 arg1);
void BattleUi_DrawFaintedPokeBallIcon(s16 arg0, s16 arg1);
void BattleUi_DrawWipeMaskBorder(void *arg0);
void BattleUi_DrawIrisWipe(BattlePanel *arg0);
void BattleUi_DrawHorizontalCurtainWipe(BattlePanel *arg0);
void BattleUi_DrawVerticalCurtainWipe(BattlePanel *arg0);
void BattleUi_DrawScreenWipeWidget(BattlePanel *arg0);
void BattleUi_DrawEndBannerLoop(BattlePanel *arg0);
void BattleUi_DrawEndBannerWidget(BattlePanel *arg0);
void BattleUi_DrawPortraitWidget(BattlePanel *arg0);
void BattleUi_DrawPokeBallRowWidget(BattlePanel *arg0);
void BattleUi_DrawFaintedStaticWidget(BattlePanel *arg0);
void BattleUi_DrawPanelBgWidget(BattlePanel *arg0);
void BattleUi_DrawBorderWidget(BattlePanel *arg0);
void BattleUi_DrawCommandButtonWidget(void *arg0);
void BattleUi_DrawSmallRosterButtons(BattlePanel *arg0);
void BattleUi_DrawFullRosterButtons(BattlePanel *arg0);
void BattleUi_DrawMonDetailButtonIcon(BattlePanel *arg0);
void BattleUi_DrawButtonIconsWidget(void *arg0);
void BattleUi_DrawHpLabelWidget(BattlePanel *arg0);
void BattleUi_DrawHpBarWidget(BattlePanel *arg0);
void BattleUi_DrawStatusBadgeWidget(BattlePanel *state);
void BattleUi_DrawQuitCursorWidget(BattlePanel *arg0);
void BattleUi_DrawReplayBadgeWidget(BattlePanel *arg0);
void BattleUi_DrawDemoLogoWidget(BattlePanel *arg0);
void BattleUi_DrawActiveHpBoxNumbers(BattlePanel *arg0);
void BattleUi_DrawMoveMenuPpNumbers(BattlePanel *arg0);
void BattleUi_DrawMoveDetailNumbers(Unk8414327C *arg0);
void BattlePanel_DrawPartyLevelHpColumns(BattlePanel *state);
void BattlePanel_DrawSelectedLevelHpAndPp(BattlePanel *state);
void BattleUi_DrawMatchTimerNumbers(BattlePanel *arg0);
void BattleUi_DrawTurnTimerNumbers(BattlePanel *arg0);
void BattleUi_DrawNumbersWidget(BattlePanel *arg0);
void BattleUi_DrawNameLabel(u16 x, u16 y, u8 kind, u16 id, char *name);
void BattleUi_DrawTrainerNameText(BattlePanel *arg0);
void BattleUi_DrawActiveMonNameText(BattlePanel *arg0);
void BattleUi_DrawNameRow(BattlePanel *row);
void BattleUi_DrawChoiceErrorText(BattlePanel *arg0);
void BattleUi_DrawBattleText(BattlePanel *arg0);
void BattleUi_DrawTrainerDialogueText(BattlePanel *arg0);
void BattleUi_DrawDemoNoControllerMarquee(BattlePanel *arg0);
void BattleUi_DrawTextWidget(BattlePanel *arg0);
void BattlePanel_DrawVerticalBorders(BattlePanel *state);
void BattlePanel_DrawColumnAndRowBorders(BattlePanel *state);
void BattlePanel_DrawGridBorders(BattlePanel *state);
void BattleUi_DrawPanelDividersWidget(BattlePanel *arg0);
void BattleUi_DrawTrainerPortraitWidget(BattlePanel *arg0);
void func_84145B24(void);
void BattleUi_DrawWidgetClearRects(BattlePanel *arg0);
void BattleUi_InitNameplateLayout(BattlePanel *arg0);
void BattleUi_InitHpBoxLayout(BattlePanel *arg0);
void BattleUi_InitPortraitLayout(BattlePanel *arg0);
void BattleUi_InitPokeBallRowLayout(BattlePanel *arg0);
void BattleUi_InitCommandButtonLayout(BattlePanel *arg0, u8 arg1);
void BattleUi_InitMoveMenuLayout(BattlePanel *arg0);
void BattleUi_InitMoveDetailLayout(BattlePanel *arg0);
void BattleUi_InitSmallRosterLayout(BattlePanel *arg0);
void BattleUi_InitFullRosterLayout(BattlePanel *arg0);
void BattleUi_InitMonDetailLayout(BattlePanel *arg0);
void BattleUi_InitDialogLayout(BattlePanel *arg0);
void BattleUi_InitMessageBoxLayout(BattlePanel *arg0);
void BattleUi_InitMoveHintLayout(BattlePanel *arg0);
void BattleUi_InitRosterHintLayout(BattlePanel *arg0);
void BattleUi_InitTurnTimerLayout(BattlePanel *arg0);
void BattleUi_InitMatchTimerLayout(BattlePanel *arg0);
void BattleUi_InitTrainerPortraitLayout(BattlePanel *arg0);
void BattleUi_InitAuxBackdropLayout(BattlePanel *arg0);
void BattleUi_InitReplayBadgeLayout(BattlePanel *arg0);
void BattleUi_InitDemoLogoLayout(BattlePanel *arg0);
void BattleUi_InitDemoMarqueeLayout(BattlePanel *arg0);
void BattleUi_InitBattleHpBoxLayout(BattlePanel *arg0);
void BattleUi_InitBattlePhaseLayout(BattlePanel *arg0);
void BattleUi_SetWidgetColor(BattlePanel *arg0, u8 *arg1);
void BattleUi_StepMoveMenuSpread(BattlePanel *arg0, s16 arg1, u8 arg2, s16 arg3);
void BattleUi_StepWipeClose(BattlePanel *arg0);
void BattleUi_StepWipeOpen(BattlePanel *arg0);
void BattleUi_StepEndBannerReveal(BattlePanel *arg0);
void BattleUi_StepShowAnimation(BattlePanel *arg0);
void BattleUi_StepHideAnimation(BattlePanel *arg0);
void BattleUi_StepSubMenuOutAnimation(BattlePanel *arg0);
void BattleUi_StepSubMenuInAnimation(BattlePanel *arg0);
void BattleUi_StepHpBoxShake(BattlePanel *arg0);
void BattleUi_StepHpBoxFlash(BattlePanel *arg0);
void BattleUi_UpdateWidget(void *arg0);
void BattleHud_SwapToEndBannerTextures(void);
void BattleCom_ExecuteTurnPipeline(void);
void BattleCom_InitBattleState(void);
s32 BattleCom_ShouldAvoidCounterMove(u8 arg0, u8 arg1);
void BattleCom_EvalThreatMoveCandidate(u8 *arg0);
void BattleCom_ScanLegalThreatMoves(u8 *arg0);
void BattleCom_ScanActiveThreatMoves(u8 *arg0);
void BattleCom_ScanKnownThreatMoves(u8 *arg0);
u8 BattleCom_GetForcedLockedMove(u8 arg0);
u8 * BattleCom_GetPredictedSwitchPair(void);
u8 BattleCom_GetPredictedSwitchSlot(void);
void BattleCom_RollTurnRandomByte(void);
u8 BattleCom_GetTurnRandomByte(void);
void BattleCom_LoadDamageCalcStats(Fragment79DamageContext *arg0);
void MoveDamage_ComputeBase_fragment79(void *arg0);
void BattleCom_ApplyStabWeatherAndType(Fragment79DamageContext *arg0);
void BattleCom_ApplyFixedMoveImmunity(Fragment79DamageContext *arg0);
void BattleCom_ResolveDynamicMovePower(Fragment79DamageContext *arg0);
void BattleCom_ComputeEffectDamage(void *arg0);
void BattleCom_ApplyDamageTypeModifiers(Fragment79DamageContext *arg0);
void BattleCom_ApplyPostDamageEffects(Fragment79DamageContext *arg0);
void BattleCom_ApplyAverageDamageRoll(void *arg0);
void BattleCom_EstimateMoveDamage(void *arg0);
u8 BattleCom_CheckAutoMissCondition(Fragment79AccuracyContext *arg0);
s32 BattleCom_CheckLockOnAutoHit(Fragment79AccuracyContext *arg0);
void func_84149EC8_padding(void);
u8 BattleCom_ApplyThunderWeatherAcc(Fragment79AccuracyContext *arg0);
void BattleCom_ApplyAccuracyStages(Fragment79AccuracyContext *arg0);
void BattleCom_ComputeEffectiveAccuracy(Fragment79AccuracyContext *arg0);
void BattleCom_CalcOhkoMoveAccuracy(u8 *arg0);
void BattleCom_EvaluateMoveAccuracy(u8 *arg0);
u8 BattleCom_GetOffenseScoreWeight(void);
u8 BattleCom_GetDefenseScoreWeight(void);
u8 BattleCom_GetMajorStatusWeight(void);
u8 BattleCom_GetFlinchScoreWeight(void);
u8 func_8414A294(void);
u8 BattleCom_GetVolatileStatusWeight(void);
u8 BattleCom_GetUtilityEffectWeight(void);
u8 BattleCom_GetWeatherScoreWeight(void);
u8 BattleCom_GetMoveComboWeight(void);
u8 BattleCom_GetDelayedMoveWeight(void);
void BattleCom_LoadTrainerProfile(u8 arg0, u8 arg1);
void BattleCom_LoadBothTrainerProfiles(void);
void BattleCom_ApplyAllEffectAdjustments(void);
s32 BattleCom_CalcStatusStayBias(u8 side);
s32 BattleCom_CalcPerishSongStayBias(u8 side);
s32 BattleCom_CalcEvasionStayBonus(u8 arg0);
void BattleCom_ScoreSwitchAndStayBiases(void);
void BattleCom_FinalizeCandidateScores(void);
void BattleCom_EvaluateAllCandidates(void);
void BattleCom_ClearCandidatePlans(void);
u8 BattleCom_PickRandomActiveMove(void);
void BattleCom_CommitBestCommand(void);
s32 BattleCom_GetMovePriorityTier(u8 arg0);
s32 BattleCom_DoesComActFirst(u8 *arg0);
u8 *BattleCom_AllocPlanBranch(unk_D_8419D7C0 *record);
void BattleCom_PlanStandardDamage(s32 arg0, u8 arg1, u8 arg2);
void BattleEffects_PlanCalculatedRecovery(void *state, u8 side, u8 move);
void BattleCom_PlanBoomSelfKo(void *arg0, u8 arg1, u8 arg2);
void BattleCom_PlanMultiHitDamage(u8 *arg0, u8 arg1, u8 arg2);
void BattleCom_PlanTripleKickDamage(void *state, u8 side, u8 move);
void BattleCom_PlanFractionRecovery(u8 *arg0, u8 arg1, u8 arg2);
void BattleEffects_PlanSharedHP(void *state, u8 side);
void BattleCom_PlanCrashRecoilDamage(s32 arg0, u8 arg1, u8 arg2);
void BattleCom_PlanRecoilMoveDamage(s32 arg0, u8 arg1, u8 arg2);
void BattleCom_PlanBeatUpDamage(void *state, u8 side, u8 move);
s32 BattleCom_IsChargingIntoDestinyBond(u8 arg0, u8 arg1);
void BattleEffects_CopyOpposingMove(void *state);
void BattleCom_PenalizeTwoTurnCharge(void *state);
void BattleCom_PenalizeHyperBeamRecharge(void *state);
void BattleCom_AdjustFlyDigTurnDamage(void *state);
void BattleEffects_SetOpposingAmountFromHP(void *state);
void BattleCom_PredictCounterRetaliation(u8 *arg0, u8 arg1, s32 arg2);
void BattleEffects_ClearInsufficientAmount(void *state);
void BattleEffects_DoubleConditionalScale(void *state);
void BattleCom_ZeroAccAgainstProtect(s32 arg0);
void BattleEffects_DoubleScaleForIncomingAmount(void *state);
void BattleEffects_HalveAmountsForStatus(void *state);
void BattleCom_EvalSideTurnStep(u8 *arg0, u8 arg1);
void BattleCom_SimulateStayBranches(unk_D_8419D7C0 *arg0);
void BattleCom_SimulateStayCandidate(unk_D_8419D7C0 *arg0);
void BattleCom_SimulateSwitchCandidate(unk_D_8419D7C0 *arg0);
void func_8414F260(void);
void BattleCom_PenalizeEffectIfOppKos(unk_D_8419D7C0 *arg0);
void BattleCom_PenalizeEffectIfComKos(unk_D_8419D7C0 *arg0);
void BattleCom_DeprioritizeNonKoMove(unk_D_8419D7C0 *arg0);
void BattleCom_PenalizeEffectOnEitherKo(unk_D_8419D7C0 *arg0);
void BattleCom_AdjustBurnMoveVsFrozen(unk_D_8419D7C0 *arg0);
void BattleCom_AdjustEvasionBoostPlan(unk_D_8419D7C0 *arg0);
void BattleCom_AdjustAccuracyDropPlan(unk_D_8419D7C0 *arg0);
void BattleCom_ScoreSleepTalkAverage(unk_D_8419D7C0 *arg0);
void BattleCom_AdjustPerishSongPlan(unk_D_8419D7C0 *arg0);
void BattleCom_AdjustEndurePlan(unk_D_8419D7C0 *arg0);
void BattleCom_AdjustAttractPlan(unk_D_8419D7C0 *arg0);
void BattleCom_AdjustHazePlan(unk_D_8419D7C0 *arg0);
void BattleCom_AdjustCandidateByEffect(unk_D_8419D7C0 *arg0);
void BattlePlan_UpdateMoveAccuracy(u8 *plan, u8 side);
void BattlePlan_ScoreSleep(Frag79Entry *plan, u8 side, u8 chance);
void BattlePlan_ScorePoison(Frag79Entry *plan, u8 side, u8 move, u8 chance);
void BattlePlan_ScoreBurn(Frag79Entry *plan, u8 side, u8 move, u8 chance);
void BattlePlan_ScoreFreeze(Frag79Entry *plan, u8 side, u8 move, u8 chance);
void BattlePlan_ScoreParalysis(Frag79Entry *plan, u8 side, u8 move, u8 chance);
void BattlePlan_ScoreHaze(Frag79Entry *plan, u8 side);
void BattlePlan_AddRampageBonus(Frag79Entry *plan, u8 side);
void BattleCom_ScorePhazeMove(Frag79Entry *arg0, u8 arg1);
s32 BattleCom_HasValidConversionMove(unk_func_84154C10 *arg0);
u8 BattlePlan_CountResistingMoveSlots(u8 side, u8 target_type);
void BattlePlan_AddConversionBonus(Frag79Entry *plan, u8 side);
void BattlePlan_AddFlinchBonus(u8 *plan, u8 side, u8 chance);
void BattleCom_ScoreRecoveryBonus(void *arg0, u8 arg1, u8 arg2);
void BattleCom_ScoreLightScreen(Frag79Entry *arg0, u8 arg1);
void BattleCom_ScoreTriAttack(void *arg0, u8 arg1, u8 arg2);
void BattleCom_ScorePartialTrap(Frag79Entry *arg0, u8 arg1);
void BattleCom_ScoreMist(Frag79Entry *arg0, u8 arg1);
void BattleCom_ScoreFocusEnergy(Frag79Entry *arg0, u8 arg1);
void BattleCom_ScoreTransform(Frag79Entry *arg0, u8 arg1);
void BattleCom_ScoreReflect(Frag79Entry *arg0, u8 arg1);
void BattleCom_ScoreSubstitute(Frag79Entry *arg0, u8 arg1);
void BattlePlan_AddMimicBonus(Frag79Entry *plan, u8 side);
void BattleCom_ScoreMetronome(Frag79Entry *arg0, u8 arg1);
void BattlePlan_AddLeechSeedBonus(Frag79Entry *plan, u8 side);
void BattleCom_ScoreDisable(Frag79Entry *arg0, u8 arg1);
void BattleCom_ScoreEncore(Frag79Entry *arg0, u8 arg1);
void BattleCom_ScoreConversion2(Frag79Entry *arg0, u8 arg1);
void BattleCom_ScoreLockOn(Frag79Entry *arg0, u8 arg1);
void BattleCom_ScoreDestinyBond(Frag79Entry *arg0, u8 arg1);
void BattleCom_ScoreSpite(void *arg0, u8 arg1);
void BattlePlan_AddHealBellBonus(Frag79Entry *plan, u8 side);
void BattlePlan_AddStealableItemBonus(Frag79Entry *plan, u8 side);
void BattleCom_ScoreSleepTalk(Frag79Entry *arg0, u8 arg1);
void BattleCom_ScoreNightmare(Frag79Entry *arg0, u8 arg1);
void BattlePlan_ScoreCurse(Frag79Entry *plan, u8 side);
void BattleCom_ScoreSpikes(Frag79Entry *arg0, u8 arg1);
s32 BattlePlan_HasOnlyNormalOrFightingMoves(unk_func_84154C10 *state);
u8 BattlePlan_CountHitObstacles(u8 side);
void BattlePlan_AddHitObstacleBonus(Frag79Entry *plan, u8 side);
void BattlePlan_AddPerishSongBonus(Frag79Entry *plan, u8 side);
void BattlePlan_AddSandstormBonus(Frag79Entry *plan, u8 side);
void BattlePlan_ScoreEndure(Frag79Entry *plan, u8 side);
void BattleCom_ScoreSwagger(s32 arg0, u8 arg1, u8 arg2);
void BattleCom_ScoreAttract(Frag79Entry *arg0, u8 arg1);
void BattleCom_ScoreSafeguard(Frag79Entry *arg0, u8 arg1);
void BattlePlan_AddBatonPassBonus(Frag79Entry *plan, u8 side);
u8 BattleCom_CountRapidSpinHazards(u8 arg0);
void BattlePlan_AddConditionCountBonus(u8 *state, u8 side);
void BattlePlan_AddRainDanceBonus(u8 *plan, u8 side);
void BattlePlan_AddSunnyDayBonus(u8 *plan, u8 side);
s32 BattlePlan_HasUnfavorableStages(u8 *plan, u8 side);
void BattlePlan_AddPsychUpBonus(Frag79Entry *plan, u8 side);
void BattleCom_CopySimSideHeader(u8 arg0);
void BattleCom_ClearSimStateAndStack(void);
unk_func_84154B0C *BattleCom_GetSimBattleState(void);
u8 BattleCom_GetSimWeather(void);
void BattleCom_LoadSimPartyMonDirect(unk_func_84154C10 *arg0, u8 arg1, u8 arg2);
void BattleState_PushSnapshot(void);
void BattleCom_RefreshAllTrackedStats(void);
void BattleMoveState_RecordMoveAgainstSlot(u8 side, u8 selected, u8 opposing, u8 move);
void BattleMoveState_ApplySelectedMoveEffects(u8 side, u8 move);
u8 BattleCom_GetRecordedMatchupMove(u8 arg0, u8 arg1, u8 arg2);
void BattleMoveState_RefreshSelectedMoves(u8 side);
void BattleMoveState_CopyPartyStatToRecord(u8 side, u8 slot, u8 stat);
void BattleCom_InitAllTrackedMemory(void);
u8 * BattleCom_GetSideTrackedMemory(u8 arg0);
void func_8415680C(void);
void func_84156814(void);
void BattleAnim_ResetAuxAndTrailEffects(void);
void func_84156820_padding(void);
void func_84156820_padding2(void);
s32 BattleAnim_DefaultStartEffect_CompleteImmediately(void);
s32 BattleAnim_DefaultEndEffect_CompleteImmediately(void);
void func_84156870(void);
void func_84156870_padding(void);
void BattleAnim_EffectTertiaryOwnerBonePosUnused(void);
void BattleAnim_EffectTertiaryOwnerBonePosition();
void BattleAnim_EffectSecondaryOwnerBonePosition(s32 arg0);
f32 BattleAnim_EffectTertiaryOwnerModelScale(void);
f32 BattleAnim_EffectSecondaryOwnerModelScale(void);
f32 BattleAnim_EffectPrimaryOwnerModelScale(void);
void BattleAnim_EffectPrimaryOwnerAnchorPosition(void);
void BattleAnim_EffectPrimaryOwnerBonePosition(s32 arg0);
f32 BattleAnim_EffectPrimaryOwnerAnimScale(void);
void BattleAnim_EffectPrimaryOwnerAnimAnchorPos(s32 arg0);
void BattleAnim_CalcVectorAtToDm(f32* arg0, f32* arg1, f32* arg2, f32* arg3, f32* arg4, f32* arg5);
void BattleAnim_CalcVectorAtToDm2(f32* arg0, f32* arg1, f32* arg2, f32* arg3, f32* arg4, f32* arg5);
void BattleAnim_ResetSharedEffectMatrix(void);
void BattleAnim_StartEffect34TerrainGrid_Init(void);
void BattleAnim_StartEffect34TerrainGrid_Update(void);
void BattleAnim_StartEffect34TerrainGrid_Draw(void);
void func_84156CB4(void);
s32 BattleAnim_SurfCompleteImmediately(void);
void func_84156CC4(void);
void BattleAnim_StartEffect19Radial20_EmitVariantD(void);
void BattleAnim_StartEffect19Radial20_Init(void);
s32 BattleAnim_StartEffect19Radial20_Update(void);
void BattleAnim_StartEffect19Radial20_Draw(void);
void BattleAnim_EndEffectLassoStrip400_Init(void);
void BattleAnim_EndEffectLassoStrip400_Update(void);
void BattleAnim_EndEffectLassoStrip400_Draw(void);
void BattleAnim_TrapResidualStrip400_Init(void);
void BattleAnim_TrapResidualStrip400_Update(void);
void BattleAnim_TrapResidualStrip400_Draw(void);
void BattleAnim_StartEffect7TexturedRibbonSheet_Emit(void);
void BattleAnim_StartEffect7TexturedRibbonSheet_Init(void);
s32 BattleAnim_StartEffect7TexturedRibbonSheet_Update(void);
void BattleAnim_StartEffect7TexturedRibbonSheet_Draw(void);
void BattleAnim_StartEffect33Radial20_Emit(void);
void BattleAnim_StartEffect33Radial20_Init(void);
s32 BattleAnim_StartEffect33Radial20_Update(void);
void BattleAnim_StartEffect33Radial20_Draw(void);
void BattleAnim_EndEffect32Radial20_Init(void);
void BattleAnim_EndEffect32Radial20_Update(void);
void BattleAnim_EndEffect32Radial20_Draw(void);
void BattleAnim_EndEffect33Radial20_Init(void);
void BattleAnim_EndEffect33Radial20_Update(void);
void BattleAnim_EndEffect33Radial20_Draw(void);
void BattleAnim_StartEffect98Radial20_EmitVariantD(void);
void BattleAnim_StartEffect98Radial20_Init(void);
s32 BattleAnim_StartEffect98Radial20_Update(void);
void BattleAnim_StartEffect98Radial20_Draw(void);
void BattleAnim_StartEffect11Trail50Alt_Init(void);
s32 BattleAnim_StartEffect11Trail50Alt_Update(void);
void BattleAnim_StartEffect11Trail50Alt_Draw(void);
void BattleAnim_StartEffect57Trail50_Init(void);
s32 BattleAnim_StartEffect57Trail50_Update(void);
void BattleAnim_StartEffect57Trail50_Draw(void);
void BattleAnim_StartEffect42Trail40_Init(void);
void BattleAnim_StartEffect42Trail40_Update(void);
void BattleAnim_StartEffect42Trail40_Draw(void);
void BattleAnim_StartEffect43Trail40Variant_Init(void);
void BattleAnim_StartEffect43Trail40Variant_Update(void);
void BattleAnim_StartEffect43Trail40Variant_Draw(void);
void BattleAnim_StartEffect44Trail40GridAlt_Init(void);
void BattleAnim_StartEffect44Trail40GridAlt_Update(void);
void BattleAnim_StartEffect44Trail40GridAlt_Draw(void);
void BattleAnim_StartEffect45FourStreamTrail_Init(void);
s32 BattleAnim_StartEffect45FourStreamTrail_Update(void);
void BattleAnim_StartEffect45FourStreamTrail_Draw(void);
void BattleAnim_StartEffect62OwnerLinkedFourStream_Init(void);
s32 BattleAnim_StartEffect62OwnerLinkedFourStream_Upda(void);
void BattleAnim_StartEffect62OwnerLinkedFourStream_Draw(void);
void BattleAnim_StartEffect67OwnerAnchoredFourStream_In(void);
s32 BattleAnim_StartEffect67OwnerAnchoredFourStream_Up(void);
void BattleAnim_StartEffect67OwnerAnchoredFourStream_Dr(void);
void BattleAnim_StartEffect78Radial20_EmitVariantA(void);
void BattleAnim_StartEffect78Radial20_Init(void);
s32 BattleAnim_StartEffect78Radial20_Update(void);
void BattleAnim_StartEffect78Radial20_Draw(void);
void BattleAnim_StartEffect26DoubleTextureTrail_Emit(void);
void BattleAnim_StartEffect26DoubleTextureTrail_Init(void);
void BattleAnim_StartEffect26DoubleTextureTrail_Update(void);
void BattleAnim_StartEffect26DoubleTextureTrail_Draw(void);
void BattleAnim_StartEffect47SixSlotTrail_Emit(void);
void BattleAnim_StartEffect47SixSlotTrail_Init(void);
s32 BattleAnim_StartEffect47SixSlotTrail_Update(void);
void BattleAnim_StartEffect47SixSlotTrail_Draw(void);
void BattleAnim_StartEffect4DoubleTextureTrail_Emit(void);
void BattleAnim_StartEffect4DoubleTextureTrail_Init(void);
void BattleAnim_StartEffect4DoubleTextureTrail_Update(void);
void BattleAnim_StartEffect4DoubleTextureTrail_Draw(void);
void BattleAnim_StartEffect77DoubleTextureTrail_Emit(void);
void BattleAnim_StartEffect77DoubleTextureTrail_Init(void);
void BattleAnim_StartEffect77DoubleTextureTrail_Update(void);
void BattleAnim_StartEffect77DoubleTextureTrail_Draw(void);
void BattleAnim_StartEffect70DoubleTextureTrail_Emit(void);
void BattleAnim_StartEffect70DoubleTextureTrail_Init(void);
void BattleAnim_StartEffect70DoubleTextureTrail_Update(void);
void BattleAnim_StartEffect70DoubleTextureTrail_Draw(void);
void BattleAnim_StartEffect39CombinedTrail_EmitDoubleTe(void);
void BattleAnim_StartEffect39CombinedTrail_EmitSixSlot(void);
void BattleAnim_StartEffect39CombinedTrail_Init(void);
void BattleAnim_StartEffect39CombinedTrail_Update(void);
void BattleAnim_StartEffect39CombinedTrail_Draw(void);
void BattleAnim_BuildTerrainCameraBounds(void *output);
s32 BattleAnim_UpdateTerrainGridWaves(void);
void BattleAnim_SetTerrainGridPointValue(u8 value);
void BattleAnim_UpdateTerrainGrid(void);
Gfx * BattleAnim_DrawTerrainGrid(Gfx *gfx);
void Strip400_Initialize(f32 x, f32 y, f32 z, f32 scale, u8 r, u8 g, u8 b, u8 er, u8 eg, u8 eb);
f32 Strip400_GetTailFadeRatio(void);
s32 Strip400_Update(s32 alternate_anchor);
Gfx * Strip400_Draw(Gfx *display_list);
void Radial20_ResetPool(void);
void Radial20_StartStraight(f32 x, f32 y, f32 z, f32 vx, f32 vy, f32 vz, s16 type, u8 r, u8 g, u8 b, u8 alpha, f32 field_18, f32 scale, f32 field_14, s16 duration);
void Radial20_RotateVertexOffset(f32 arg0, f32 *arg1, f32 *arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6);
void Radial20_UpdateNodes(Radial20 *state);
s32 Radial20_IsComplete(void);
Gfx * Radial20_Draw(Gfx *display_list);
void RippleGrid16_Initialize(s16 duration);
void RippleGrid16_RecomputeNormal(s32 row, s32 column);
void RippleGrid16_FillVertex(Trail40Node* node, Vtx* vertex);
s32 RippleGrid16_Update(void);
void RippleGrid16_BuildViewMatrix(void);
Gfx* RippleGrid16_Draw(Gfx* display_list);
void PhaseGrid16_Initialize(s16 duration);
void PhaseGrid16_FillVertex(Trail40VariantNode* node, Vtx* vertex);
s32 PhaseGrid16_Update(void);
void PhaseGrid16_BuildViewMatrix(void);
Gfx* PhaseGrid16_Draw(Gfx* display_list);
void FlatGrid16_Initialize(s16 duration);
void FlatGrid16_FillVertex(Trail40Node* node, Vtx* vertex);
s32 FlatGrid16_Update(void);
void FlatGrid16_BuildViewMatrix(void);
Gfx* FlatGrid16_Draw(Gfx* display_list);
void TexturedRibbonSheet_Init(void);
void TexturedRibbonSheet_Update(f32 arg0, f32 *arg1, f32 arg2);
s32 TexturedRibbonSheet_IsComplete(void);
Gfx* TexturedRibbonSheet_Draw(Gfx* display_list);
void FourStreamTrail_Init(void);
void FourStreamTrail_Update(f32 arg0, f32 *arg1, f32 arg2, f32 arg3);
void FourStreamTrail_UpdateNodeChain(FourStreamTrail *arg0);
s32 FourStreamTrail_IsComplete(void);
Gfx* FourStreamTrail_Draw(Gfx* arg0);
void OwnerLinkedFourStream_Init(void);
void OwnerLinkedFourStream_Update(f32 arg0, f32 *arg1, f32 arg2);
void OwnerLinkedFourStream_UpdateNodeChain(OwnerLinkedFourStream *arg0);
s32 OwnerLinkedFourStream_IsComplete(void);
void OwnerAnchoredFourStream_Init(void);
void OwnerAnchoredFourStream_Update(f32 arg0, f32 *arg1, f32 arg2);
void OwnerAnchoredFourStream_UpdateNodeChain(u8 *data);
s32 OwnerAnchoredFourStream_IsComplete(void);
void TrailEffectPool_Init(void);
void TrailEffectPool_RotateVertexOffset(f32 arg0, f32 *arg1, f32 arg2);
void TrailEffectPool_AdvanceNodes(Trail50Effect *arg0);
s32 TrailEffectPool_IsComplete(void);
void DoubleTextureTrail_InitPool(void);
void DoubleTextureTrail_RotateVertexOffset(f32 arg0, f32 *arg1, f32 arg2);
s32 DoubleTextureTrail_UpdateAll(void);
Gfx* DoubleTextureTrail_DrawAll(Gfx* gfx);
void BattleAnim_SixSlotTrail_ResetPool(void);
void BattleAnim_SixSlotTrail_ComputeRotatedOffset(f32 arg0, f32* arg1, f32* arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6);
s32 BattleAnim_SixSlotTrail_UpdateAll(void);
Gfx * BattleAnim_SixSlotTrail_DrawSegments(Gfx *arg0, Func84169214State *arg1);
void AuxiliaryEffect_Init(void);
s16 AuxiliaryEffect_Alloc(void);
void AuxiliaryEffect_Update(s16 arg0);
Gfx* AuxiliaryEffect_DrawOne(Gfx* gfx, AuxiliaryEffectNode* node, Mtx* billboard_matrix);
void func_8416A140(void);
void func_8416A140_padding(void);
void * func_8416A150(void *arg0);
void func_8416A160(void);


s16 Particle_LerpKeyframeS16(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4);
void Particle_SetRenderMode(u16 arg0, Particle *arg1);
void Particle_DrawModel(Particle *record, BattleEffectEmitter *arg1, S1_unk_D_86002F34_00C *matrix);
void Particle_DrawScreenOverlayQuad(Particle *record, S1_unk_D_86002F34_00C *matrix);
void Particle_RenderWorld(S1_unk_D_86002F34_00C *arg0);
void Particle_RenderOrtho(S1_unk_D_86002F34_00C *arg0);
void BattleAnim_BuildResourceListForMove(s16 arg0);
void BattleAnim_RequestMoveResourcesDefault(s32 arg0, s16 arg1);
void BattleAnim_RequestMoveResources(s32 arg0, s16 arg1);
void ParticleGfx_Build2DTransformMatrix(MtxF* arg0, s16 arg1, s16 arg2, s16 arg3, f32 arg4);
void ParticleGfx_Build2DTransformMatrixYScaled(MtxF* arg0, s16 arg1, s16 arg2, s16 arg3, f32 arg4);
void ParticleGfx_Push2DTransform(s16 arg0, s16 arg1, s16 arg2, f32 arg3);
void ParticleGfx_Push2DTransformYScaled(s16 arg0, s16 arg1, s16 arg2, f32 arg3);
void ParticleGfx_BuildTransformMatrix(MtxF* arg0, Vec3f arg1, Vec3s arg2, f32 arg3);
void ParticleGfx_BuildTransformMatrixYScaled(MtxF* arg0, Vec3f arg1, Vec3s arg2, f32 arg3);
void ParticleGfx_BuildTransformMatrixXYScaled(MtxF* arg0, Vec3f arg1, Vec3s arg2, f32 arg3, f32 arg4);
void ParticleGfx_BuildBillboardMatrix(MtxF* arg0, MtxF* arg1, Vec3f arg2, f32 arg3);
void ParticleGfx_BuildBillboardMatrixYScaled(MtxF* arg0, MtxF* arg1, Vec3f arg2, f32 arg3);
void ParticleGfx_BuildBillboardRotatedMatrix(MtxF* arg0, MtxF* arg1, Vec3f arg2, f32 arg3, s16 arg4);
void ParticleGfx_BuildBillboardRotatedMatrixYScaled(MtxF* arg0, MtxF* arg1, Vec3f arg2, f32 arg3, s16 arg4);
void ParticleGfx_BuildDirectionMatrix(MtxF* arg0, Vec3f arg1, Vec3f arg2, s16 arg3, f32 arg4);
void ParticleGfx_PushTransformMatrix(Vec3f arg0, Vec3s arg1, f32 arg2);
void ParticleGfx_PushTransformMatrixYScaled(Vec3f arg0, Vec3s arg1, f32 arg2);
void ParticleGfx_PushTransformMatrixXYScaled(Vec3f arg0, Vec3s arg1, f32 arg2, f32 arg3);
void ParticleGfx_PushBillboardMatrix(S1_unk_D_86002F34_00C *arg0, Vec3f arg1, f32 arg2);
void ParticleGfx_PushBillboardRotatedMatrix(S1_unk_D_86002F34_00C *arg0, Vec3f arg1, f32 arg2, s16 arg3);
void ParticleGfx_PushBillboardMatrixYScaled(S1_unk_D_86002F34_00C *arg0, Vec3f arg1, f32 arg2);
void ParticleGfx_PushBillboardRotatedMatrixYScaled(S1_unk_D_86002F34_00C *arg0, Vec3f arg1, f32 arg2, s16 arg3);
void BattleAnim_InitModel(S1_unk_D_86002F58_004_000 *arg0, s16 arg1);
Gfx * BattleAnim_LoadOwnerPortraitTexture(Gfx *gfx, s32 frame);
s32 BattleAnim_DispatchAnimWord(u16 arg0, u16 arg1);
void BattleAnim_DispatchAnimWordList(u16 *arg0, u16 arg1);
void BattleAnim_RenderPass(S1_unk_D_86002F34_00C *arg0, s32 arg1);
s32 BattleAnim_DispatchPresentation(s32 arg0, S1_unk_D_86002F34_00C *arg1, s32 arg2);
void BattleAnim_GetPointAlongCameraRay(Vec3f *arg0, f32 arg1);
void ParticleEmitter_Free(BattleEffectSpawn *arg0);
void ParticleEmitter_SpawnWorldBurst(BattleEffectSpawn *arg0, s32 mode, s32 updateFlag);
void BattleAnim_QueueEventAnim(s32 arg0, ActivePokemon *arg1);
void BattleAnim_GetSharedAnchorPosition(Vec3f *arg0, s32 arg1);
void BattleAnim_StopWeatherEffect(s32 arg0);
void BattleAnim_ClearEffectCallbackSlots(void);
void BattleAnim_ResetAllProceduralEffects(void);
void BattleAnim_GetCurrentOwnerCenterPos(Vec3f *arg0);
void BattleAnim_GetSecondaryOwnerCenterPos(Vec3f *arg0);
void BattleAnim_GetTertiaryOwnerTargetPos(Vec3f *arg0);
void BattleAnim_GetCurrentOwnerEventAnchorPos(Vec3f *arg0);
u8 * func_84109B88(Vec3f position, u8 kind);
void func_84109BA4(u8 *particle, Vec3f position);
s32 BattleStage_BlendBackdropColor16(u16 arg0);
void BattleStage_SetStageScale(f32 arg0);
void BattleStage_SetBackdropBlendColor(u8 arg0, u8 arg1, u8 arg2, u8 arg3);
void BattleStage_InitMainSceneGraph(s32 arg0, s32 arg1, s32 (*arg2)(s32, s32));
void BattleStage_InitSecondarySceneGraph(s32 arg0, s32 arg1, s32 arg2);
void BattleCam_SetViewportRect(BattleCameraController *arg0, s16 a1, s16 a2, s16 a3, s16 a4);
void BattleCam_ApplyViewportAndView(S1_unk_D_86002F34_00C *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4);
void BattleCam_RestoreFullscreenViewport(void);
void BattleCam_LoadActorBaseMetrics(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, s16 arg2);
void BattleCam_ApplyRawOffsetPreset(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, s32 arg2);
void BattleCam_SetShakeAmplitude(f32 arg0);
void BattleCam_LoadOrbitPreset(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, BattleCameraController *arg2, s16 arg3);
void BattleCam_RotateVec3fXZ(Vec3f *arg0, Vec3f *arg1, s16 arg2);
void BattleCam_ComputeActorTargetPoint(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, s16 arg2, s32 arg3, s32 arg4);
void BattleCam_StepSendOutTrack(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleCam_ApproachSwitchInOrbit(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, f32 arg2, f32 arg3, f32 arg4, s32 arg5);
void BattleCam_ApplyPresetWithFaintHeight(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, s32 arg2);
void BattleCam_ApplyPresetDirect(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, s32 arg2);
void BattleCam_HoldCurrentEye(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, s16 arg2);
void BattleCam_TrackActorTarget(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleCam_UpdateOrbitAroundAnchor(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleCam_UpdateOrbitFromSideFacing(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleCam_InitArenaOverviewPreset(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, s32 arg2);
f32 BattleCam_StepArenaOverviewOrbit(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleCam_SetupOverShoulderShot(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, s32 arg2);
void BattleAnim_UpdateCameraWave(S1_unk_D_86002F34_00C *arg0, s32 arg1);
void BattleAnim_ResetMainCameraStages(void);
void BattleAnim_ResetSubCameraStages(void);
void BattleAnim_SetMainCameraStageSet(ActivePokemon *arg0, s32 arg1);
void BattleAnim_SelectCameraPreset(BattleCameraController *arg0, u16 arg1);
s32 BattleAnim_UsesFullSleepAnim(ActivePokemon *arg0);
s32 BattleAnim_ShouldSkipEventTrack(ActivePokemon *arg0);
void BattleAnim_SetActorAnimation(ActivePokemon *arg0, s32 arg1);
void BattleAnim_PauseActorEventTrack(ActivePokemon *arg0);
void BattleAnim_PlayActorCueRecord(ActivePokemon *arg0, s32 arg1);
void BattleAnim_SetAnimationAndFrame(ActivePokemon *arg0, s32 animation, s32 event, s32 frame);
void BattleAnim_PlayActorCueAtFrame(ActivePokemon *arg0, s32 arg1, s32 arg2);
void BattleAnim_SignalPrimaryEventFlag(ActivePokemon *arg0);
void BattleAnim_SignalSecondaryEventFlag(ActivePokemon *arg0);
void BattleAnim_ResetActorCallbacks(ActivePokemon *arg0);
void BattleAnim_SetActorCallbackSet(ActivePokemon *arg0, s32 arg1);
void BattleAnim_RefreshSpeciesModel(ActivePokemon *arg0);
void BattleAnim_SyncActiveSubstituteModel(ActivePokemon *arg0);
void BattleAnim_SetActorCameraDataPtr(ActivePokemon *arg0, unk_D_84193DF8 *arg1);
void BattleAnim_SetActorMetricsDataPtr(ActivePokemon *arg0, unk_D_84193E38 *arg1);
void BattleAnim_SetActorAuxDataPtr(ActivePokemon *arg0, unk_D_84193E98 *arg1);
s32 BattleAnim_IsResourceLoadBusy(ActivePokemon *arg0);
void BattleAnim_RequestResourceListById(s32 arg0);
void BattleAnim_LoadCameraTrackResource(u8 arg0);
void BattleAnim_ApplyAnimationRecord(ActivePokemon *arg0, s32 index);
void BattleAnim_UpdateTimedFinishPhase(ActivePokemon *arg0);
void BattleAnim_UpdateAscentPhase(ActivePokemon *arg0);
void BattleAnim_UpdateFlyHoldPhase(ActivePokemon *arg0);
void BattleAnim_UpdateDiglettBurrowFinish(ActivePokemon *arg0);
void BattleAnim_UpdateChargeTimeline(ActivePokemon *arg0);
void BattleAnim_SetHitReactionDuration(ActivePokemon *arg0, s16 arg1);
void BattleAnim_SignalHitCompletionTiming(ActivePokemon *arg0);
void BattleAnim_UpdateIntroRevealCamera(ActivePokemon *arg0, BattleCameraController *arg1, s32 arg2);
void BattleAnim_UpdateIntroOrbitCamera(ActivePokemon *arg0, BattleCameraController *arg1, s32 arg2);
void BattleAnim_StepActorCallbacks(ActivePokemon *arg0);
s32 BattleScene_U16ArrayContains(u16 arg0, u16 *arg1, s32 arg2);
void BattleActor_GetDefaultAnchorPosition(ActivePokemon *arg0, Vec3f *arg1);
void BattleActor_GetOffsetBoneAnchor(ActivePokemon *arg0, Vec3f *arg1, BattleCameraController *arg2);
s32 BattleActor_GetDefaultFacingAngle(ActivePokemon *arg0);
ActivePokemon *BattleActor_GetOpponent(ActivePokemon *arg0);
s32 BattleActor_GetSideSign(ActivePokemon *arg0);
s32 BattleActor_GetSideIndex(ActivePokemon *arg0);
ActivePokemon *BattleActor_GetBySideIndex(s8 arg0);
f32 BattleActor_GetModelHeight(ActivePokemon *arg0);
f32 BattleActor_GetHeightAboveBase(ActivePokemon *arg0);
f32 BattleActor_GetCameraBaseDistance(ActivePokemon *arg0);
s32 BattleActor_GetMoveAnchorBoneId(ActivePokemon *arg0);
s32 BattleActor_GetAltMoveAnchorBoneId(ActivePokemon *arg0);
s32 BattleActor_GetHitAnchorBoneId(ActivePokemon *arg0);
s32 BattleActor_GetAltHitAnchorBoneId(ActivePokemon *arg0);
u8 BattleActor_GetSpecialCueBoneId(ActivePokemon *arg0, s32 arg1);
u8 BattleActor_GetSpecialCueScale(ActivePokemon *arg0, s32 arg1);
u8 BattleActor_GetSpecialCueOffsetX(ActivePokemon *arg0, s32 arg1);
u8 BattleActor_GetSpecialCueOffsetY(ActivePokemon *arg0, s32 arg1);
u8 BattleActor_GetSpecialCueOffsetZ(ActivePokemon *arg0, s32 arg1);
u32 BattleActor_GetEffectScale(ActivePokemon *arg0);
s32 BattleActor_GetEffectOffsetX(ActivePokemon *arg0);
s32 BattleActor_GetEffectOffsetY(ActivePokemon *arg0);
s32 BattleActor_GetEffectOffsetZ(ActivePokemon *arg0);
void BattleActor_HideAndPauseStatusVfx(ActivePokemon *arg0);
void BattleActor_ShowModel(ActivePokemon *arg0);
void BattleActor_ClearAnimType(ActivePokemon *arg0);
void BattleActor_SetSplitAnimType(ActivePokemon *arg0);
void BattleActor_ShowSelfHideOpponent(ActivePokemon *arg0);
s32 BattleActor_GetSpecies(ActivePokemon *arg0);
GfxImage *BattleActor_GetThumbnailImage(ActivePokemon *arg0);
f32 BattleActor_GetGroundClearanceY(ActivePokemon *arg0);
void BattleActor_ResetStagePosition(ActivePokemon *arg0);
void BattleActor_GetDefaultStagePosition(ActivePokemon *arg0, f32 *arg1);
void BattleThumbnail_InitActorModel(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleThumbnail_UpdateCameraAngles(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleThumbnail_RefreshActor(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleThumbnail_SetupBothSides(S1_unk_D_86002F34_00C *arg0, S1_unk_D_86002F34_00C *arg1);
ActivePokemon *BattleDispatch_GetActorBySide(s32 arg0);
s32 BattleAnim_StepToS16(s16* arg0, s16 arg1, s16 arg2);
void BattleAnim_Vec3fSetPolarXZ(Vec3f *arg0, f32 arg1, s16 arg2);
void BattleAnim_InitSwayOffset(ActivePokemon *arg0, f32 arg1, s16 arg2);
void BattleAnim_UpdateSwayPhysics(ActivePokemon *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4);
void BattleAnim_HideActorAfterimages(ActivePokemon *arg0);
void BattleAnim_PrepareSoloActorForCamera(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_ResetSoloActorForCamera(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_PrepareFlyCameraActors(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_PrepareDigEmergeCameraActors(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_ApproachF(f32 *arg0, f32 arg1, f32 arg2);
void BattleAnim_HideActorAndShowOpponent(ActivePokemon *arg0);
void BattleAnim_UpdateAfterimageTrails(ActivePokemon *arg0, s16 step);
s32 BattleAnim_StepRotationYAndCheckTarget(ActivePokemon *arg0, s16 arg1, s16 arg2);
void BattleDamage_ApplyWeatherModifier(s32 *arg0, u8 arg1, u8 arg2);
void BattleSnapshot_BuildTargetHitHeader(u8 arg0, u8 arg1);
void BattleSnapshot_BuildTargetMissHeader(u8 arg0, u8 arg1);
void BattleSnapshot_AppendCritOrOhkoMessage(u8 arg0);
void BattleSnapshot_BuildStatChangeHeader(u8 arg0);
void BattleText_BindActiveMonNames(u8 arg0);
s32 BattleUtil_IsByteInTerminatedList(u8 arg0, u8 *arg1);
s32 BattleMove_IsSpecialCategory(u8 arg0);
void Battle_LoadMoveCommandStream(u8 move_id);
void BattleCommand_SeekForwardToOpcode(u8 arg0);
void BattleStats_ApplyStageMultiplier(u16 *arg0, u16 arg1, u8 arg2);
void BattleStats_RecalculateAllModified(BattleMonRuntime *arg0, u8 arg1);
void BattleStats_RecalculateSideStats(u8 arg0);
s32 BattleItem_TryCureMajorStatus(u8 arg0);
s32 BattleStats_CanModifyStage(u8 arg0, u8 arg1, u8 arg2);
s32 BattleParty_CountAliveMons(u8 arg0);
s32 BattleParty_CountPartnerTrainerAlive(u8 arg0);
s32 BattleParty_HasSwitchableMon(u8 arg0);
s32 BattleParty_CountActiveSideAlive(u8 arg0);
s32 BattleMon_HasType(u8 arg0, u8 arg1);
s32 BattleMove_IsMultiTurnOrBideEffect(u8 arg0);
s32 BattleMon_CalcClampedHpFractionLoss(u8 arg0, u8 arg1);
s32 BattleMon_CalcClampedHpFractionHeal(u8 arg0, u8 arg1);
u16 BattleMon_DeductHp(u8 arg0, u16 arg1);
u16 BattleMon_RestoreHp(u8 arg0, u16 arg1);
void BattleStats_ResetSideStages(u8 arg0);
void BattleMon_ClearVolatileState(u8 arg0);
void BattleSnapshot_QueueTargetMoveFailed(u8 arg0);
void BattleSnapshot_QueueUserMoveFailed(u8 arg0);
void BattleSnapshot_QueueMoveFailedOrProtected(u8 arg0);
void BattleText_BindStatName(u8 arg0);
void BattleContext_RecordFaintOrder(u8 arg0, u8 arg1);
void BattleDamage_CacheEffectiveness(void);
s32 BattleEffect_IsValidConversionMoveSlot(u8 arg0);
s32 BattleEffect_IsInvalidForceSwitchSlot(u8 arg0,u8 arg1);
void BattleCommand_EmitStandardImpact(void);
void Battle_RunSideCommandSequence(u8 arg0);
void Battle_InitializeActivePokemon(u8 arg0, u8 arg1);
void Battle_SwitchToSelectedPokemon(u8 arg0);
void Battle_ApplySpikesDamage(u8 arg0);
u8 BattleMove_GetCurrentPriority(u8 side);
void Battle_QueueHpLossFeedback(u8 side);
void Battle_QueueSwitchInHpMessage(u8 arg0, s32 arg1, s32 arg2);
void Battle_ClearForcedSwitchMoveState(u8 arg0);
void Battle_RefreshSideAfterSwitch(u8 side);
void Battle_ApplySwitchInState(u8 arg0);
void Battle_ResolveOpponentFaint(u8 side);
s32 Battle_ResolveSideAfterCommands(u8 side);
void BattleSnapshot_BuildHeader(BattleSnapshot *data, u8 arg1, u8 command);
void BattleSnapshot_BuildCurrentHeader(u8 arg0, u8 arg1);
void BattleSnapshot_BuildBookmarkedHeader(u8 arg0, u8 arg1, u8 arg2);
void BattleSnapshot_SetCurrentMoveId(u8 arg0);
void BattleSnapshot_OrCurrentAnimFlags(u8 arg0);
void BattleSnapshot_SetCurrentHitResult(s32 arg0);
void BattleSnapshot_SetCurrentSideFlags(u8 arg0, u8 arg1);
void BattleSnapshot_ClearCurrentSideFlags(u8 arg0, u8 arg1);
void BattleSnapshot_SetPartyMember(BattleSnapshot *snapshot, u8 side, u8 index);
void BattleSnapshot_SetSideAppearance(BattleSnapshot *arg0, u8 arg1);
void BattleSnapshot_SetCurrentPartyMember(u8 arg0, u8 arg1);
void BattleSnapshot_QueueIdleCamera(void);
void BattleSnapshot_DequeueNext(void);
void BattleSnapshot_AppendText(BattleSnapshot *snapshot, u16 text_id);
void BattleSnapshot_AppendCurrentText(u16 arg0);
void BattleSnapshot_AppendPrevText(u16 arg0);
void BattleSnapshot_SetTrainerDialogue(BattleSnapshot *arg0, u8 arg1, s16 arg2, u16 arg3, u16 arg4);
s32 BattleSnapshot_TryQueueDialogue(void *arg0, u8 arg1, s16 arg2, u16 arg3, s32 arg4, s32 arg5);
s32 BattleSnapshot_TryQueueCurrentDialogue(u8 arg0, s16 arg1, u16 arg2, u8 arg3, u8 arg4);
s32 BattleSnapshot_TryQueuePrevDialogue(u8 arg0, s16 arg1, u16 arg2, u8 arg3, u8 arg4);
void BattleDialogue_ArmEvent(u8 arg0, u8 arg1);
void BattleDialogue_AddEntry(u8 arg0, u8 arg1, u8 arg2, u8 arg3, s32 arg4);
void BattleDialogue_CollectEntriesForSide(u8 side);
void BattleSnapshot_SetTextMetadata(BattleSnapshot *arg0, u8 arg1, s16 arg2);
void BattleSnapshot_SetCurrentTextMeta(u8 arg0, s16 arg1);
void BattleSnapshot_SetPrevTextMeta(u8 arg0, s16 arg1);
void BattleSnapshot_SetSideChange(BattleSnapshot *arg0, u8 arg1, s16 arg2, s16 arg3, u8 arg4);
void BattleSnapshot_SetCurrentSideChange(u8 arg0, s16 arg1, s16 arg2, u8 arg3);
void BattleSnapshot_SetPrevSideChange(u8 arg0, s16 arg1, s16 arg2, u8 arg3);
void BattleSnapshot_SetSideStatus(BattleSnapshot *arg0, u8 arg1, s16 arg2, u16 arg3);
void BattleSnapshot_SetCurrentSideStatus(u8 arg0, s16 arg1, u16 arg2);
void BattleSnapshot_SetPrevSideStatus(u8 arg0, u16 arg1, u16 arg2);
void BattleSnapshot_BookmarkWriteSlot(u8 arg0);
void BattleThread_RequestTurnChoices(u8 arg0, u8 arg1, u8 arg2);
void BattleHud_InitSideDisplayState(u8 arg0, BattleMon *arg1);
s32 BattleReplay_ReadChoice(u8 arg0);
s32 Battle_HasMoveWithPp(u8 arg0);
s32 Battle_HasUsableMove(u8 arg0);
void BattleSelection_ShowChoiceError(u8 arg0, u8 arg1);
void BattleSelection_DismissChoiceError(u8 arg0);
void BattleSelection_ConfirmChoice(u8 side, u8 selection);
void BattleSelection_ConfirmStruggle(u8 arg0);
void BattleSelection_ConfirmFirstUsableMove(u8 arg0);
void BattleSelection_CancelConfirmedChoice(u8 arg0);
void BattleSelection_HandleMoveChoice(u8 arg0, u8 arg1);
void BattleSelection_HandlePartyChoice(u8 arg0, u8 arg1);
void BattleSelection_ConfirmFirstHealthyMon(u8 arg0);
void BattleSelection_EnterSubMenu(u8 arg0, u8 arg1);
void BattleSelection_ReturnToMainMenu(u8 arg0, u8 arg1);
void BattleSelection_OpenQuitDialog(u8 arg0);
void BattleSelection_CloseQuitDialog(u8 arg0);
void BattleSelection_HandleMainMenuInput(s32 arg0);
void BattleSelection_ShowMoveOverlay(u8 arg0);
void BattleSelection_ShowMoveDetail(u8 arg0, u8 arg1);
void BattleSelection_HandleMoveInput(u8 arg0);
void BattleSelection_ShowRosterOverlay(u8 side, u8 partition, u8 element);
void BattleSelection_HandleSmallRosterInput(u8 side);
void BattleSelection_HandleLargeRosterInput(u8 side);
void BattleSelection_HandleCoopRosterInput(u8 arg0);
void BattleSelection_HandleQuitDialogInput(u8 arg0);
void BattleSelection_HandleErrorInput(u8 arg0);
void BattleSelection_UpdateDemoDriver(u8 arg0);
void Battle_StartEndSequence(u8 arg0, u16 arg1);
u8 BattleHud_GetSideControllerPort(u8 arg0, u8 arg1);
BattleSnapshotDisplayState *BattleHud_GetSideDisplayState(u8 arg0);
void BattleSelection_SetSideUiReady(u8 arg0, s32 arg1);
void Battle_SignalBattleEnd(u8 arg0);
void BattleParty_InitializeFallbackTeam(u8 arg0);
void Battle_LoadPlayerDeck(u8 arg0);
void BattleUi_CacheMoveDescription(u8 arg0);
s32 BattleUi_GetCachedMoveDescription(u8 arg0);
void BattleUi_PreloadTeamMoveDescriptions(void);
void BattleUi_SetPrimColor(u8 r, u8 g, u8 b, u8 a);
s32 BattleUi_RoundFloatToInt(f32 arg0);
s32 BattleUi_FloatToTexStep(f32 arg0);
void BattleUi_DrawScaledTexture(s16 arg0, s16 arg1, u16 arg2, u16 arg3, void *arg4);
void BattleUi_DrawTrainerPortrait(s16 arg0, s16 arg1, u16 arg2, u16 arg3);
void BattleUi_DrawStaticNoiseFill(s16 arg0, s16 arg1, u16 arg2, u16 arg3);
void BattleUi_DrawDigitGlyph(s16 arg0, s16 arg1, u8 arg2);
void BattleUi_DrawNumberLeftAligned(s16 arg0, s16 arg1, s16 arg2, u16 arg3);
void BattleUi_DrawNumberRightAligned(s16 arg0, s16 arg1, s16 arg2, u16 arg3);
void BattleUi_DrawArchiveTexture(s16 arg0, s16 arg1, u16 arg2, u16 arg3);
void BattleUi_DrawStatusBadge(s16 arg0, s16 arg1, s32 arg2);
void BattleUi_DrawTypeBadge(s16 arg0, s16 arg1, s32 arg2);
void BattleUi_DrawHpBarMeter(s16 arg0, s16 arg1, u16 arg2, u16 arg3);
void BattleUi_DrawMonPortraitThumb(s16 arg0, s16 arg1, u8 arg2);
u8 BattleUi_ResolvePartySlotIndex(u8 arg0, u8 arg1, u8 arg2);
void BattleUi_DrawEndBannerReveal(BattlePanel *arg0);
void BattleUi_DrawMonDetailTypeBadges(BattlePanel *state);
void BattleUi_DrawTypeBadgesWidget(BattlePanel *arg0);
void BattleUi_DrawAuxIconsWidget(void *arg0);
void BattlePanel_DrawPartyLevelHpGrid(BattlePanel *state);
void BattleUi_DrawNicknameWithGender(u16 arg0, u16 arg1, s32 arg2, u16 arg3, s32 arg4);
void BattleUi_DrawMoveMenuNamesText(BattlePanel *arg0);
void BattleUi_DrawFullRosterNamesText(BattlePanel *arg0);
void BattleUi_DrawMonDetailText(BattlePanel *state);
u8 * BattleUi_GetWidget(u8 arg0, u8 arg1, u8 arg2);
void BattleUi_InitWidgetLayout(BattlePanel *arg0, s32 arg1);
void BattleUi_UpdateElementColor(BattlePanel *element, s32 palette_index);
void BattleUi_StartWidgetAnim(BattlePanel *arg0, s32 arg1, u8 arg2);
void BattleUi_OffsetWidgetOffscreen(BattlePanel *arg0, u8 arg1);
void BattleUi_ApplyWidgetCommand(BattlePanel *arg0, u8 arg1, u32 arg2);
void BattleHud_SendWidgetCommand(u8 arg0, u8 arg1, u8 arg2, u8 arg3, s32 arg4);
void BattleUi_StepWidgetAlpha(BattlePanel *arg0, u8 arg1, s16 arg2);
void BattleUi_StepVerticalSlide(BattlePanel *arg0, s16 arg1, s16 arg2, u8 arg3, s16 arg4);
void BattleUi_StepPanelZoom(BattlePanel *arg0, s16 arg1, u8 arg2, u8 arg3, s32 arg4);
void BattleUi_StepIrisWipe(BattlePanel *arg0, s16 arg1, f32 arg2);
void BattleUi_StepHorizontalWipe(BattlePanel *arg0, s16 arg1);
void BattleUi_StepVerticalWipe(BattlePanel *arg0, s16 arg1);
u8 BattleHud_GetDetailPartnerSlot(u8 arg0);
s32 BattleHud_GetWidgetValue(u8 arg0, u8 arg1, u8 arg2);
s32 BattleHud_TestWidgetFlags(u8 arg0, u8 arg1, u8 arg2, u8 arg3);
u16 BattleCom_CalcClampedHpFraction(u16 arg0, u16 arg1, u8 arg2);
u16 BattleCom_CalcClampedHealAmount(u16 arg0, u16 arg1, u8 arg2);
void BattleCom_CalcScaledRatioByte(u8 *arg0, u16 arg1, u16 arg2);
void BattleCom_DecideSideTurn(u8 arg0);
void BattleCom_EvalOpponentSwitchTarget(u8 arg0);
void BattleCom_PredictOpponentSwitch(u8 arg0);
void BattleCom_InitDamageContext(Fragment79DamageContext *arg0, u8 arg1, u8 arg2);
u8 BattleCom_GetStatStageWeight(u8 arg0);
void BattleCom_ResetStayPlanRecord(unk_D_8419D7C0 *arg0, u8 arg1, u8 arg2);
void BattleCom_ResetSwitchPlanRecord(unk_D_8419D7C0 *arg0, u8 arg1, u8 arg2, u8 arg3);
void BattleCom_AggregatePlanBranches(unk_D_8419D7C0 *recp, u8 side);
void BattleCom_SimulateAllCandidates(void);
s32 BattleCom_IsMoveAllowedOnLastMon(u8 arg0, u8 arg1);
s32 BattleCom_IsActiveMoveSelectable(u8 side, u8 slot);
s32 BattleCom_IsSwitchCandidateSelectable(u8 arg0, u8 arg1, u8 arg2);
void BattleCom_MarkValidCandidates(void);
s32 BattleCom_HasCandidateFlag(u8 arg0, u8 arg1);
unk_D_8419D7C0 *BattleCom_GetCandidatePlan(u8 arg0);
void BattleCom_InitPlanBranchHeader(u8 *arg0, u8 arg1);
void BattleCom_ApplyTurnOrderKoEffects(Frag79Entry *arg0, u8 arg1);
void BattleEffects_AddMoveTypeResponse(Frag79Eval *view, u8 side);
void BattleCom_EvalCounterMirrorCoat(s32 arg0, u8 arg1);
void BattleCom_ApplyComTurnInteractions(s32 arg0);
void BattleCom_ApplyOppFlyDigImmunity(s32 arg0);
void BattleEffects_ApplyOpposingByteWeight(s32 state);
void BattleCom_ApplyOppTurnInteractions(s32 arg0);
void BattleCom_CancelBonusIfOppHasEffect(unk_D_8419D7C0 *arg0, u8 arg1);
void BattleCom_CancelBonusIfCanDealDmg(unk_D_8419D7C0 *arg0, s32 arg1);
void BattlePlan_ApplyPursuitMultiplier(u8 *state, u8 side);
void BattlePlan_ScoreStatIncrease(Frag79Entry *plan, u8 side, u8 move, u8 chance, u8 stage, u8 gain);
void BattlePlan_ScoreStatReduction(u8 *plan, u8 side, u8 move, u8 chance, u8 stage, u8 drop);
s32 BattleCom_IsValidConversionSlot(unk_func_84154C10 *arg0, u8 arg1);
void BattleCom_ScoreConfusion(s32 arg0, u8 arg1, u8 arg2);
void BattleCom_ScoreProtect(Frag79Entry *arg0, u8 arg1);
void BattleCom_SimSwitchSideActiveMon(u8 arg0, u8 arg1);
void BattleCom_InitSimStateForSide(u8 arg0);
u8 BattleCom_GetDecidingSide(void);
unk_D_8419E780 *BattleCom_GetSimSideState(u8 arg0);
unk_func_84154C10 *BattleCom_GetSimActiveMon(u8 arg0);
s32 BattleCom_TeamHasAliveStatusMask(u8 arg0, u16 arg1);
void BattleCom_LoadSimOwnActiveMon(unk_func_84154C10 *arg0, u8 arg1);
void BattleCom_LoadSimOppActiveMon(unk_func_84154C10 *arg0, u8 arg1, u8 arg2);
void BattleCom_CacheOwnPartySlot(unk_func_8415541C *arg0, u8 arg1, u8 arg2);
void BattleCom_CacheOppPartySlot(unk_func_8415541C *arg0, u8 arg1, u8 arg2);
s32 BattleCom_SimMonHasType(unk_func_84154C10 *arg0, u8 arg1);
s32 BattleRecord_HasPoweredMoveOfType(unk_func_84154C10 *record, u8 type);
s32 BattleRecord_HasMove(unk_func_84154C10 *record, u8 move);
s32 BattleCom_SimMonHasMoveEffect(unk_func_84154C10 *arg0, u8 arg1);
void BattleCom_PopSimSnapshot(void);
void BattleMoveState_RefreshSelectedStats(u8 side);
void BattleMoveState_CopySelectedMoves(u8 side);
void BattleMoveState_UpdateMoveSlot(u8 side, u8 slot);
u8 BattleMoveState_FindStrongestMove(u8 side, u8 category);
void BattleCom_InitTrackedMonRecord(u8 arg0, u8 arg1);
void BattleCom_InitSideTrackedMemory(u8 arg0);
void BattleCom_ClearMonTrackedFlag(u8 arg0, u8 arg1, u8 arg2);
void BattleCom_SetSideTrackedFlag(u8 arg0, u8 arg1);
s32 BattleCom_HasSideTrackedFlag(u8 arg0, u8 arg1);
void BattleCom_ClearSideTrackedFlag(u8 arg0, u8 arg1);
void BattleAnim_EffectSecondaryOwnerAnchorPosition(f32 *position);
f32 BattleAnim_SampleTerrainHeightAndSlope(f32 x, f32 z, f32 *slope);
void BattleAnim_InitializeTerrainGrid(s32 orientation, s16 warmup, s32 duration);
void PhaseGrid16_AddRipple(s16 origin_column, s16 origin_row);
void PhaseGrid16_RecomputeNormal(s32 row, s32 column);
void FlatGrid16_RecomputeNormal(s32 row, s32 column);
Gfx* Gfx_DrawThickLine(Gfx* arg0, Vec3f* arg1, Vec3f* arg2, Vec3f* arg3, f32 arg4, u8 arg5, u8 arg6, u8 arg7, u8 arg8);
void FourStreamTrail_Start(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, u8 arg6, u8 arg7, u8 arg8, u8 arg9, f32 argA, f32 argB, f32 argC, s16 argD);
void OwnerLinkedFourStream_Start(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, u8 arg6, u8 arg7, u8 arg8, u8 arg9, f32 arg10, f32 arg11, f32 arg12, s16 arg13);
void OwnerAnchoredFourStream_Start(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, u8 arg6, u8 arg7, u8 arg8, u8 arg9, f32 argA, f32 argB, f32 argC, s16 argD);
void TrailEffectPool_Start(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, u8 arg6, u8 arg7, u8 arg8, u8 arg9, f32 argA, f32 argB, f32 argC, s16 argD);
void AuxiliaryEffect_Spawn(s16 arg0, f32 arg1, f32 arg2, f32 arg3, s16 arg4, f32 arg5);
Gfx* AuxiliaryEffect_Draw(s16 slot, Gfx* gfx);


extern s32 sBattleAnimScriptBranchIndex;
extern ScriptCommand sBattleAnimScriptCmdTable[];
extern u16 sCamLockedFacingTransforms[];
extern u16 sCamPresetPoolStandard[6];
extern void (*sCameraStageNoop)(S1_unk_D_86002F34_00C *, ActivePokemon *);
extern u8 *sRadial20PoolBasePtr;
extern u8 sBattleDebugPaused;
extern u8 sBattleDebugStepFrame;
extern S1_unk_D_86002F34_00C sMainBattleCamera;
extern S1_unk_D_86002F34_00C sSide0ThumbnailCamera;
extern S1_unk_D_86002F34_00C sSide1ThumbnailCamera;
extern SceneLoadContext *sSubstituteModelContext;
extern SceneLoadContext *sMoveVfxLoadContext;
extern S1_unk_D_86002F34_00C sSubBattleCamera;
extern BattleCameraController *sMainCamController;
extern BattleCameraController *sActiveCamController;
extern s32 sActiveCamStageIndex;
extern u8 sHitKoShortenedFlag;
extern u8 sIdleWeatherSpawned;
extern u8 sMoveResourceRequestFlags;
extern u8 sBattleAttackerSide;
extern u8 sBattleDefenderSide;
extern s8 sBattleCurrentMoveType;
extern s8 sBattleCurrentMovePower;
extern u8 sBattleCurrentMoveEffect;
extern u8 sBattleMoveFailed;
extern u8 sBattleDisplayCritResult;
extern u8 sBattleDisplayEffectiveness;
extern BattleSnapshotDisplayState sSideDisplayStates[2];
extern BattleSnapshot sActiveSnapshot;
/* sActiveSnapshot.sides[0].color under its own label, stepped by whole sides (4 words) in BattleSnapshot_InitializeBuffer. */
extern ColorAdjustment sActiveSnapshotSide0Color[];
extern BattleSnapshotQueue sBattleSnapshotQueue;
extern u8 sActiveSnapshotFlags;
extern u8 sIdleCameraStep;
extern BattleTimerState sBattleTimerState[];

/* Afterimage display entry embedded in ActivePokemon.afterimages[2] (size = 0x170). */
typedef struct PokemonAfterimage {
    /* 0x000 */ S1_unk_D_86002F58_004_000 displayObject;
    /* 0x168 */ u8 unk_168;
    /* 0x169 */ u8 minimized;
    /* 0x16A */ s16 unk_16A;
    /* 0x16C */ s16 unk_16C;
    /* 0x16E */ u8 unk_16E[2];
} PokemonAfterimage; // size = 0x170

/* Animation cue record. Each side has 280 of them in sSpeciesCueTableBuffer, indexed by moveId - 1 and then by
   fixed cues such as 254 (size = 0x14). */
struct unk_D_84191210 {
    /* 0x00 */ u8 unk_00; // resource animation index, passed to BattleAnim_SetActorAnimation
    /* 0x01 */ s8 unk_01; // passed to BattleAnim_SetActorEventTrack
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[0x3];
    /* 0x07 */ u8 unk_07;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B[0x4];
    /* 0x0F */ u8 unk_0F;
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ u8 unk_11;
    /* 0x12 */ u8 unk_12;
    /* 0x13 */ u8 unk_13;
}; // size = 0x14

/* Per-side record read from ROM into sSpeciesThumbnailFraming by BattleAnim_LoadSpeciesTableRecords (size = 0x20). unk_12, when not 0x200, is the
   1-based index of the row that replaces the record. */
struct unk_D_84193E98 {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ u8 unk_14[0xC];
}; // size = 0x20
extern unk_D_84193E98 sSpeciesThumbnailFraming[];

/* Per-side species record read from ROM into sSpeciesMetricsData by BattleAnim_LoadSpeciesTableRecords (size = 0x30). */
struct unk_D_84193E38 {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 unk_24[0xC];
}; // size = 0x30
extern unk_D_84193E38 sSpeciesMetricsData[];

/* Per-side species record copied from ROM into sSpeciesCloseUpCamData by BattleAnim_LoadSpeciesTableRecords (size = 0x20). */
struct unk_D_84193DF8 {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ u8 unk_14[0xC];
}; // size = 0x20
extern unk_D_84193DF8 sSpeciesCloseUpCamData[];

/* Entry of the 16-entry per-side species record copied from ROM into sSpeciesSpecialCueAnchors by BattleAnim_LoadSpeciesTableRecords
   (record size = 0x50). */
struct unk_D_84193ED8 {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04;
}; // size = 0x05
extern unk_D_84193ED8 sSpeciesSpecialCueAnchors[][16];

/* Per-side 3D battle scene actor allocated via main_pool_alloc(0x7F8) into
   sBattleActors[0..1] (sSide0BattleActor = side 0, sSide1BattleActor = side 1, sBattleAnimCurrentOwner = active
   effect owner). Holds the Pokémon model, afterimages, Poké Ball display object, and
   motion/animation state; battle mechanics live in BattleTeam/BattleMonRuntime. */
struct ActivePokemon {
    /* 0x000 */ S1_unk_D_86002F58_004_000 displayObject;
    /* 0x168 */ S1_unk_D_86002F58_004_000 unk_168;
    /* 0x2D0 */ u8 unk_2D0[0x4];
    /* 0x2D4 */ unk_D_84191210 *animationRecords;
    /* 0x2D8 */ PokemonAfterimage afterimages[2];
    /* 0x5B8 */ u8 unk_5B8[0x4];
    /* 0x5BC */ Func80041FA0State unk_5BC;
    /* 0x5C0 */ SceneLoadContext *unk_5C0;
    /* 0x5C4 */ u8 unk_5C4[0x4];
    /* 0x5C8 */ void (*unk_5C8[7])(ActivePokemon *); // run in order by BattleAnim_RunObjectCallbacks
    /* 0x5E4 */ Vec3f unk_5E4;
    /* 0x5F0 */ Vec3f unk_5F0;
    /* 0x5FC */ s16 unk_5FC;
    /* 0x5FE */ s16 unk_5FE;
    /* 0x600 */ s16 unk_600;
    /* 0x602 */ s16 unk_602;
    /* 0x604 */ s16 unk_604;
    /* 0x606 */ s16 unk_606;
    /* 0x608 */ f32 launchSpeed;
    /* 0x60C */ f32 unk_60C;
    /* 0x610 */ f32 swayDamping;
    /* 0x614 */ u8 unk_614[0x2];
    /* 0x616 */ s8 unk_616;
    /* 0x617 */ s8 unk_617;
    /* 0x618 */ u8 unk_618; // the move being shown
    /* 0x619 */ s8 unk_619;
    /* 0x61A */ u8 unk_61A;
    /* 0x61B */ u8 unk_61B;
    /* 0x61C */ u8 unk_61C;
    /* 0x61D */ u8 unk_61D;
    /* 0x61E */ u8 unk_61E;
    /* 0x61F */ u8 unk_61F;
    /* 0x620 */ u8 unk_620;
    /* 0x621 */ u8 unk_621;
    /* 0x622 */ u8 unk_622;
    /* 0x623 */ s8 unk_623;
    /* 0x624 */ s8 unk_624;
    /* 0x625 */ u8 unk_625;
    /* 0x626 */ u8 unk_626;
    /* 0x627 */ u8 unk_627;
    /* 0x628 */ s16 unk_628;
    /* 0x62A */ s16 unk_62A;
    /* 0x62C */ s16 unk_62C;
    /* 0x62E */ u8 unk_62E[0x6];
    /* 0x634 */ Vec3f unk_634;
    /* 0x640 */ f32 unk_640;
    /* 0x644 */ f32 unk_644;
    /* 0x648 */ f32 unk_648;
    /* 0x64C */ f32 unk_64C;
    /* 0x650 */ f32 unk_650;
    /* 0x654 */ f32 unk_654;
    /* 0x658 */ s16 unk_658;
    /* 0x65A */ u8 unk_65A[0x2];
    /* 0x65C */ s16 unk_65C;
    /* 0x65E */ u8 unk_65E[0x3];
    /* 0x661 */ u8 unk_661;
    /* 0x662 */ u8 unk_662[0x2];
    /* 0x664 */ unk_D_84193E38 *metricsData; // BattleAnim_SetActorMetricsDataPtr
    /* 0x668 */ unk_D_84193E98 *auxData; // BattleAnim_SetActorAuxDataPtr
    /* 0x66C */ BattleMonRuntime *unk_66C;
    /* 0x670 */ BattleTeam *teamRoster;
    /* 0x674 */ BattleMon *unk_674;
    /* 0x678 */ unk_D_84193DF8 *cameraData; // BattleAnim_SetActorCameraDataPtr
    /* 0x67C */ unk_D_84193ED8 *unk_67C;
    /* 0x680 */ S1_unk_D_86002F58_004_000 pokeBall;
    /* 0x7E8 */ s16 unk_7E8;
    /* 0x7EA */ s16 unk_7EA;
    /* 0x7EC */ u16 unk_7EC;
    /* 0x7EE */ u8 unk_7EE[0x6];
    /* 0x7F4 */ u16 unk_7F4;
    /* 0x7F6 */ s8 unk_7F6;
    /* 0x7F7 */ u8 unk_7F7;
}; // size = 0x7F8

extern ActivePokemon *sBattleActors[];
extern ThumbnailState *sThumbnailStates[2];
extern ThumbnailState *sSide0ThumbnailState;
extern ThumbnailState *sSide1ThumbnailState;
extern unk_D_84193FA0 *sBattleSceneDebugState;
extern ActivePokemon *sBattleAnimCurrentOwner;
extern ActivePokemon *sBattleAnimTertiaryOwner;
extern ActivePokemon *sBattleAnimSecondaryOwner;
extern ActivePokemon *sSide0BattleActor;
extern ActivePokemon *sSide1BattleActor;

/* Battle scene state allocated via main_pool_alloc(0x94) into sBattleSceneDebugState. */
struct unk_D_84193FA0 {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ u8 unk_34;
    /* 0x35 */ u8 unk_35[0xC];
    /* 0x41 */ u8 unk_41;
    /* 0x42 */ u8 unk_42[0x32];
    /* 0x74 */ s16 unk_74;
    /* 0x76 */ s16 unk_76;
    /* 0x78 */ u8 unk_78[0x4];
    /* 0x7C */ s8 unk_7C;
    /* 0x7D */ u8 unk_7D[0x3];
    /* 0x80 */ s16 unk_80;
    /* 0x82 */ s16 unk_82;
    /* 0x84 */ u8 unk_84[0x2];
    /* 0x86 */ s16 unk_86;
    /* 0x88 */ s16 unk_88;
    /* 0x8A */ u8 unk_8A[0x6];
    /* 0x90 */ s16 unk_90;
    /* 0x92 */ u8 unk_92[0x2];
}; // size = 0x94

/* Per-side 32x32 portrait thumbnail renderer state allocated via main_pool_alloc(0x19C)
   into sThumbnailStates[0..1] / sSide0ThumbnailState / sSide1ThumbnailState (//@src/fragments/battle_engine/fragment79_38EBD0.c). */
struct ThumbnailState {
    /* 0x000 */ S1_unk_D_86002F58_004_000 displayObject;
    /* 0x168 */ S1_unk_D_86002F34_00C *camera;
    /* 0x16C */ u8 unk_16C[0x30];
}; // size = 0x19C

/* Accessed through sSurfTerrainGridPtr in fragment battle_engine; fields are the offsets those accesses use. */
typedef struct unk_D_84187330 {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ char unk_0A[0x2];
    /* 0x0C */ void *unk_0C;
} unk_D_84187330;
extern unk_D_84187330 *sSurfTerrainGridPtr;

extern BattleSnapshot *sActiveSnapshotPtr;
extern u8 *sBattleAnimAssetPointers[];
extern BattleCameraController *sSubCamController;
/* Trail pool zeroed with 0x5C90 bytes in fragment79_3C60B0.c. */
extern Trail50Effect sBattleVfxSharedArena[];
/* Pointer table indexed as words in fragment79_3BFC40.c/393CA0.c. */
/* 32x32 GfxImage handles from GfxImage_Allocate (depth buffers attached in
   fragment79_379E90.c). */
extern GfxImage *sSide0ThumbnailImage;
extern GfxImage *sSide1ThumbnailImage;
extern unk_D_84190218 sBattleStageLightTints;
/* Anchor-position table with 0xC-byte entries (three f32 offsets), read as
   ((f32 (*)[3])sParticleSharedAnchors)[idx] in fragment79_373F70.c. */
extern Vec3f sParticleSharedAnchors[];

/* Party Pokémon record stored in BattleTeam.party[6] and pointed to by sBattleActivePartyMons[side]
   (size = 0x58). Unpacked by GbMon_UnpackGen2Party / Pokemon_UnpackSaveRecord (//@src/615D0.c)
   and populated by BattleParty_InitializeFallbackTeam (//@src/fragments/battle_engine/fragment79_3A4250.c). */
struct BattleMon {
    /* 0x00 */ u8 species;
    /* 0x01 */ u8 heldItem;
    /* 0x02 */ u8 moves[4];
    /* 0x06 */ u16 otId;
    /* 0x08 */ u32 experience;
    /* 0x0C */ u16 hpStatExp;
    /* 0x0E */ u16 attackStatExp;
    /* 0x10 */ u16 defenseStatExp;
    /* 0x12 */ u16 speedStatExp;
    /* 0x14 */ u16 specialStatExp;
    /* 0x16 */ u16 dvs;
    /* 0x18 */ u8 pp[4];
    /* 0x1C */ u8 friendship;
    /* 0x1D */ u8 level;
    /* 0x1E */ u8 flags; // bit 0: Egg, bit 1: alternate display variant (Pokemon_GetDisplaySpecies)
    /* 0x1F */ u8 pad_1F;
    /* 0x20 */ u8 pokerus;
    /* 0x21 */ u8 caughtData[2];
    /* 0x23 */ u8 pad_23;
    /* 0x24 */ u8 statusCondition;
    /* 0x25 */ u8 unk_25;
    /* 0x26 */ u16 hp;
    /* 0x28 */ u16 maxHp;
    /* 0x2A */ u16 attack;
    /* 0x2C */ u16 defense;
    /* 0x2E */ u16 speed;
    /* 0x30 */ u16 specialAttack;
    /* 0x32 */ u16 specialDefense;
    /* 0x34 */ char nickname[12];
    /* 0x40 */ char otName[US_JP(12, 8)];
    /* 0x4C */ u8 rawOtName[11];
    /* 0x57 */ u8 unk_57;
}; // size = 0x58

/* Active in-battle Pokémon runtime state embedded at BattleTeam.activeMon (+0x438) and
   pointed to by sBattleActiveMons[side] (size = 0x54). Initialized by Battle_InitActiveMonFromParty
   (//@src/fragments/battle_engine/fragment79_3A4250.c) and Battle_InitializeActivePokemon
   (//@src/fragments/battle_engine/fragment79_393CA0.c). */
struct BattleMonRuntime {
    /* 0x00 */ u8 species;
    /* 0x01 */ u8 type1;
    /* 0x02 */ u8 type2;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 selectedMoveSlot;
    /* 0x05 */ u8 moves[4];
    /* 0x09 */ u8 pp[4];
    /* 0x0D */ u8 subStatus1; // SUBSTATUS1_* flags (//@include/status.h)
    /* 0x0E */ u8 subStatus2; // SUBSTATUS2_* flags (//@include/status.h)
    /* 0x0F */ u8 subStatus3; // SUBSTATUS3_* flags (//@include/status.h)
    /* 0x10 */ u8 subStatus4; // SUBSTATUS4_* flags (//@include/status.h)
    /* 0x11 */ u8 subStatus5; // SUBSTATUS5_* flags (//@include/status.h)
    /* 0x12 */ u8 unk_12;
    /* 0x13 */ u8 unk_13[0x8];
    /* 0x1B */ u8 unk_1B;
    /* 0x1C */ u8 unk_1C;
    /* 0x1D */ u8 unk_1D;
    /* 0x1E */ u8 statStages[7]; // 7 = neutral (Atk, Def, Spd, SpA, SpD, Acc, Eva)
    /* 0x25 */ u8 disabledMove;
    /* 0x26 */ u8 unk_26[0x4];
    /* 0x2A */ u8 minimized;
    /* 0x2B */ u8 unk_2B;
    /* 0x2C */ u16 displaySpecies;
    /* 0x2E */ u16 dvs;
    /* 0x30 */ u16 unk_30;
    /* 0x32 */ u16 unmodifiedAttack;
    /* 0x34 */ u16 unmodifiedDefense;
    /* 0x36 */ u16 unmodifiedSpeed;
    /* 0x38 */ u16 unmodifiedSpecialAttack;
    /* 0x3A */ u16 unmodifiedSpecialDefense;
    /* 0x3C */ u16 modifiedAttack;
    /* 0x3E */ u16 modifiedDefense;
    /* 0x40 */ u16 modifiedSpeed;
    /* 0x42 */ u16 modifiedSpecialAttack;
    /* 0x44 */ u16 modifiedSpecialDefense;
    /* 0x46 */ u16 substituteHp;
    /* 0x48 */ u16 hpAtLastSwitchIn; // HP when this Pokemon came in; refreshed when the opponent sends one in (Battle_QueueSwitchInHpMessage), not each turn
    /* 0x4A */ u16 unk_4A;
    /* 0x4C */ s32 effectCounter; // Bide damage accumulator / multi-hit count
    /* 0x50 */ ColorAdjustment colorAdjustment;
}; // size = 0x54

/* The two stat blocks of BattleMonRuntime as arrays, for code that indexes them by stat (same order as statStages). */
typedef struct BattleMonRuntimeStats {
    /* 0x00 */ u8 unk_00[0x32];
    /* 0x32 */ u16 unmodified[5];
    /* 0x3C */ u16 modified[5];
} BattleMonRuntimeStats; // size = 0x46

/* Per-side battle team block pointed to by sBattleTeams[side] (size = 0x4E0 / 1248 bytes).
   Two contiguous BattleTeam blocks form the first 0x9C0 bytes of BattleSetupContext. */
/* Recorded battle: the RNG seed and one choice nibble per side for each selection phase (turns, faint replacements and Baton Pass). */
typedef struct unk_BattleContext_9D8 {
    /* 0x00 */ u32 unk_00; // osGetCount() at battle start, passed to Battle_SeedRandomByteBuffer
    /* 0x04 */ u8 unk_04[0x67]; // per selection phase; high nibble side 0, low nibble side 1
    /* 0x6B */ u8 unk_6B; // sBattleSelectionCount at the end of the recording
} unk_BattleContext_9D8; // size = 0x6C

/* AI weights of one side, copied to BattleTeam (BattleCom_GetTrainerProfile returns them). */
typedef struct unk_BattleTeam_49C {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 unk_05;
    /* 0x06 */ u8 unk_06;
    /* 0x07 */ u8 unk_07;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 unk_0C;
    /* 0x0D */ u8 unk_0D;
    /* 0x0E */ u8 unk_0E;
    /* 0x0F */ u8 unk_0F;
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ u8 unk_11;
    /* 0x12 */ u8 unk_12;
    /* 0x13 */ u8 unk_13;
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15;
    /* 0x16 */ u8 unk_16;
    /* 0x17 */ u8 unk_17;
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u8 unk_1A;
    /* 0x1B */ u8 unk_1B;
    /* 0x1C */ u8 unk_1C;
    /* 0x1D */ u8 unk_1D;
    /* 0x1E */ u8 unk_1E;
    /* 0x1F */ u8 unk_1F;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21;
    /* 0x22 */ u8 unk_22;
    /* 0x23 */ u8 unk_23;
    /* 0x24 */ u8 unk_24;
    /* 0x25 */ u8 unk_25;
    /* 0x26 */ u8 unk_26;
    /* 0x27 */ u8 unk_27;
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 unk_29;
    /* 0x2A */ u8 unk_2A;
    /* 0x2B */ u8 unk_2B;
    /* 0x2C */ u8 unk_2C;
    /* 0x2D */ u8 unk_2D;
    /* 0x2E */ u8 unk_2E;
    /* 0x2F */ u8 unk_2F;
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u8 unk_32;
    /* 0x33 */ u8 unk_33;
    /* 0x34 */ u8 unk_34;
    /* 0x35 */ u8 unk_35;
    /* 0x36 */ u8 unk_36;
    /* 0x37 */ u8 unk_37;
    /* 0x38 */ u8 unk_38;
    /* 0x39 */ u8 unk_39;
    /* 0x3A */ u8 unk_3A;
    /* 0x3B */ u8 unk_3B;
    /* 0x3C */ u8 unk_3C;
    /* 0x3D */ u8 unk_3D;
    /* 0x3E */ u8 unk_3E;
    /* 0x3F */ u8 unk_3F;
    /* 0x40 */ u8 unk_40;
    /* 0x41 */ u8 unk_41;
    /* 0x42 */ u8 unk_42;
    /* 0x43 */ u8 unk_43;
} unk_BattleTeam_49C; // size = 0x44

unk_BattleTeam_49C *BattleCom_GetTrainerProfile(u8 arg0);

struct BattleTeam {
    /* 0x000 */ u8 selectedCommand;
    /* 0x001 */ u8 unk_001;
    /* 0x002 */ u8 trainerType; // 0 = uninitialized, 1 = single trainer, 2 = tag team
    /* 0x003 */ u8 partnerSplitIndex;
    /* 0x004 */ u8 controllerPort0;
    /* 0x005 */ u8 controllerPort1;
    /* 0x006 */ u8 unk_006;
    /* 0x007 */ u8 broughtCount;
    /* 0x008 */ u8 pickedCount;
    /* 0x009 */ u8 unk_009;
    /* 0x00A */ u8 activePartyIndex;
    /* 0x00B */ u8 sideScreens; // SIDE_SCREEN_* flags (//@include/status.h)
    /* 0x00C */ u8 safeguardTurns;
    /* 0x00D */ u8 lightScreenTurns;
    /* 0x00E */ u8 reflectTurns;
    /* 0x00F */ u8 unk_00F;
    /* 0x010 */ u8 unk_010; // Set to 1 during manual switch for Pursuit check
    /* 0x011 */ u8 unk_011; // Nonzero suppresses COM trainer dialogue
    /* 0x012 */ u8 unk_012; // Nonzero enables tag-team partner split in alive-count checks
    /* 0x013 */ u8 unk_013[0x5];
    /* 0x018 */ BattleMon party[6];
    /* 0x228 */ u8 unk_228[US_JP(0x210, 0x1F8)];
    /* 0x438 */ BattleMonRuntime activeMon;
    /* 0x48C */ char trainerName[14];
    /* 0x49A */ u8 comProfileId; // 0 = human, 1.. = 1-based record of the COM profile table D_15833A0, 0xFF = profile not loaded and no trainer dialogue
    /* 0x49B */ u8 unk_49B;
    /* 0x49C */ unk_BattleTeam_49C unk_49C;
}; // size = 0x4E0 (JP 0x4B0)
extern BattleTeam *sBattleTeams[];
extern BattleMonRuntime *sBattleActiveMons[];
extern BattleMon *sBattleActivePartyMons[];

/* Top-level battle session block pointed to by sBattleContext (size = 0x9DC). */
struct BattleSetupContext {
    /* 0x000 */ BattleTeam teams[2];
    /* 0x9C0 */ u8 battleTimerMinutes;
    /* 0x9C1 */ u8 turnTimerSeconds;
    /* 0x9C2 */ u8 replayMode;
    /* 0x9C3 */ u8 demoMode;
    /* 0x9C4 */ u8 weather;
    /* 0x9C5 */ u8 weatherTurns;
    /* 0x9C6 */ u8 winnerSide;
    /* 0x9C7 */ u8 isIntroTurn;
    /* 0x9C8 */ u8 faintOrder[12];
    /* 0x9D4 */ void *rules;
    /* 0x9D8 */ unk_BattleContext_9D8 *replayBuffer;
}; // size = 0x9DC
extern BattleSetupContext *sBattleContext;

/* Per-side camera controller allocated via main_pool_alloc(0xA4) into sMainCamController / sSubCamController
   (active pointer in sActiveCamController; //@src/fragments/battle_engine/fragment79_37A6E0.c). */
struct BattleCameraController {
    /* 0x00 */ S1_unk_D_86002F34_00C *camera;
    /* 0x04 */ BattleCameraStage stages[7]; // run by BattleAnim_RunCameraStageCallbacks
    /* 0x3C */ s16 unk_3C;
    /* 0x3E */ s16 unk_3E;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ Vec3f unk_50;
    /* 0x5C */ Vec3f unk_5C;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ f32 unk_7C;
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ f32 unk_88;
    /* 0x8C */ f32 unk_8C;
    /* 0x90 */ s16 unk_90;
    /* 0x92 */ s16 unk_92;
    /* 0x94 */ s16 unk_94;
    /* 0x96 */ s16 unk_96;
    /* 0x98 */ s16 unk_98;
    /* 0x9A */ s16 unk_9A;
    /* 0x9C */ s16 unk_9C;
    /* 0x9E */ s16 unk_9E;
    /* 0xA0 */ s16 unk_A0;
    /* 0xA2 */ s16 unk_A2;
}; // size = 0xA4

/* Partial header view of the active BattleSnapshot (sActiveSnapshotPtr points to sBattleSnapshotQueue.active). */
typedef struct unk_D_84193DD0 {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u16 unk_04;
    /* 0x06 */ u16 unk_06;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ unk_D_84193DD0_entry unk_10[2];
} unk_D_84193DD0; // size = 0x30

/* Battle state of one Pokemon inside unk_D_8419E780, filled by BattleCom_LoadSimOwnActiveMon from
   sBattleActiveMons / sBattleActivePartyMons. */
struct unk_func_84154C10 {
    /* 0x00 */ u8 species;
    /* 0x01 */ u8 heldItem;
    /* 0x02 */ u8 type1;
    /* 0x03 */ u8 type2;
    /* 0x04 */ u8 moves[4];
    /* 0x08 */ u8 pp[4];
    /* 0x0C */ u8 level;
    /* 0x0D */ u8 statStages[7];
    /* 0x14 */ u8 friendship;
    /* 0x15 */ u8 subStatus1; // Mirror of BattleMonRuntime.subStatus1 (SUBSTATUS1_*)
    /* 0x16 */ u8 subStatus2; // Mirror of BattleMonRuntime.subStatus2 (SUBSTATUS2_*)
    /* 0x17 */ u8 subStatus3; // Mirror of BattleMonRuntime.subStatus3 (SUBSTATUS3_*)
    /* 0x18 */ u8 subStatus4; // Mirror of BattleMonRuntime.subStatus4 (SUBSTATUS4_*)
    /* 0x19 */ u8 subStatus5; // Mirror of BattleMonRuntime.subStatus5 (SUBSTATUS5_*)
    /* 0x1A */ u8 unk_1A;
    /* 0x1B */ u8 unk_1B;
    /* 0x1C */ u8 unk_1C;
    /* 0x1D */ u8 unk_1D;
    /* 0x1E */ u8 unk_1E;
    /* 0x1F */ u8 unk_1F;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21;
    /* 0x22 */ u8 unk_22;
    /* 0x23 */ u8 unk_23;
    /* 0x24 */ u8 unk_24;
    /* 0x25 */ u8 unk_25;
    /* 0x26 */ u16 statusCondition;
    /* 0x28 */ u16 hp;
    /* 0x2A */ u16 maxHp;
    /* 0x2C */ u16 unmodifiedAttack;
    /* 0x2E */ u16 unmodifiedDefense;
    /* 0x30 */ u16 unmodifiedSpeed;
    /* 0x32 */ u16 unmodifiedSpecialAttack;
    /* 0x34 */ u16 unmodifiedSpecialDefense;
    /* 0x36 */ u16 modifiedAttack;
    /* 0x38 */ u16 modifiedDefense;
    /* 0x3A */ u16 modifiedSpeed;
    /* 0x3C */ u16 modifiedSpecialAttack;
    /* 0x3E */ u16 modifiedSpecialDefense;
    /* 0x40 */ u16 dvs;
    /* 0x42 */ u16 substituteHp;
    /* 0x44 */ u16 unk_44;
    /* 0x46 */ u16 unk_46;
    /* 0x48 */ u32 minimized;
}; // size = 0x4C

/* Per-party-slot entry of unk_D_8419E780. */
struct unk_func_8415541C {
    /* 0x00 */ u8 moves[4];
    /* 0x04 */ u8 pp[4];
    /* 0x08 */ u8 heldItem;
    /* 0x09 */ u8 friendship;
    /* 0x0A */ u16 attack;
    /* 0x0C */ u16 defense;
    /* 0x0E */ u16 speed;
    /* 0x10 */ u16 specialAttack;
    /* 0x12 */ u16 specialDefense;
}; // size = 0x14

/* One of the two 0xCC-byte records in sComSimBattleState (BattleCom_GetSimSideState). */
struct unk_D_8419E780 {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ unk_func_84154C10 mon;
    /* 0x54 */ unk_func_8415541C party[6];
}; // size = 0xCC

/* The whole of sComSimBattleState (BattleCom_GetSimBattleState). */
struct unk_func_84154B0C {
    /* 0x000 */ unk_D_8419E780 sides[2];
    /* 0x198 */ u8 unk_198;
    /* 0x199 */ u8 unk_199;
    /* 0x19A */ u8 unk_19A;
    /* 0x19B */ u8 unk_19B;
}; // size = 0x19C

/* Widget/state struct used across fragment79_3ADCA0.c (size = 0x30). */
struct BattlePanel {
    /* 0x00 */ u8 kind;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02[2];
    /* 0x04 */ s32 value;
    /* 0x08 */ u8 flags; // bit 0: hidden
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ s16 x;
    /* 0x0C */ s16 y;
    /* 0x0E */ u16 width;
    /* 0x10 */ u16 height;
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ u16 unk_16;
    /* 0x18 */ u16 unk_18;
    /* 0x1A */ u16 unk_1A;
    /* 0x1C */ u16 unk_1C;
    /* 0x1E */ u16 unk_1E;
    /* 0x20 */ u16 unk_20;
    /* 0x22 */ u8 r;
    /* 0x23 */ u8 g;
    /* 0x24 */ u8 b;
    /* 0x25 */ u8 a;
    /* 0x26 */ u8 unk_26[0x2];
}; // size = 0x28

extern BattlePanel sBattleHudWidgets[];
extern BattlePanel sSide0PortraitWidget[];
extern BattlePanel sSide1PortraitWidget[];
extern BattlePanel sSide0PokeBallRowWidget[];
extern BattlePanel sSide1PokeBallRowWidget[];
extern BattlePanel sTrainerPortraitWidget[];
extern BattlePanel sScreenWipeWidget[];
extern BattlePanel sEndBannerWidget[];
extern BattlePanel sReplayBadgeWidget[];
extern BattlePanel sDemoLogoWidget[];
extern BattlePanel sDemoMarqueeWidget[];

/* Keyframed s16 samples, read by Particle_UpdateRadialOffset, Particle_SampleScaleTrack and Particle_UpdateSpeed. */
struct BattleEffectTrack {
    /* 0x00 */ Func84100688Table *table;
    /* 0x04 */ s16 *values;
    /* 0x08 */ s16 range; // random range added to base
    /* 0x0A */ s16 base;
}; // size = 0xC

/* Keyframed RGBA samples, read by Particle_SampleColorTrack, Particle_SamplePrimColorTrack and Particle_SampleEnvColorTrack. */
struct BattleEffectColorTrack {
    /* 0x00 */ Func84100688Table *table;
    /* 0x04 */ Color_RGBA8 *prim; // RGBA per keyframe
    /* 0x08 */ Color_RGBA8 *env; // RGBA per keyframe
}; // size = 0xC

/* Change of one s16 angle over time, run by Particle_StepRotationAxis. */
struct BattleEffectSpin {
    /* 0x00 */ u16 flags; // 0: stop at target; the high byte selects how the step is drawn
    /* 0x02 */ s16 startFrame;
    /* 0x04 */ s16 endFrame; // end frame, 0 for none
    /* 0x06 */ s16 target;
    /* 0x08 */ s16 range; // random range of the step, 0 for none
    /* 0x0A */ s16 step;
}; // size = 0xC

/* Change of Particle.speed over time in hundredths, run by Particle_UpdateSpeed. */
struct BattleEffectRamp {
    /* 0x00 */ s16 mode; // 0: set at startFrame
    /* 0x02 */ s16 startFrame;
    /* 0x04 */ s16 base; // start value
    /* 0x06 */ s16 target;
    /* 0x08 */ s16 step; // step toward the target
    /* 0x0A */ s16 range; // random range added to base
}; // size = 0xC

/* Initial size, rotation, position and alpha of a new particle, read by ParticleEmitter_ApplyIndexedParams. */
struct BattleEffectShapeSet {
    /* 0x00 */ u16 selectors; // four 4-bit index modes for ParticleEmitter_ResolveTableIndex, one per table below
    /* 0x04 */ s16 (*scales)[4];
    /* 0x08 */ Vec3s *rotations;
    /* 0x0C */ Vec3s *offsets;
    /* 0x10 */ s16 *alphas;
}; // size = 0x14

struct BattleEffectCount {
    /* 0x00 */ s16 mode; // 1: value * index + 1, 2: index % value + 1, 3: random, else value (ParticleEmitter_ApplyMotionConfig)
    /* 0x02 */ s16 value;
}; // size = 0x4

struct BattleEffectJitter {
    /* 0x00 */ s16 mode; // mode passed to ParticleEmitter_ApplyRotationJitter
    /* 0x02 */ RectJitterRange range;
}; // size = 0x8

struct BattleEffectEuler {
    /* 0x00 */ s16 mode; // mode passed to ParticleEmitter_CalcRandomOffsetVec
    /* 0x02 */ ParticleEulerRange range;
}; // size = 0x8

struct BattleEffectPlacement {
    /* 0x00 */ s32 unk_00; // not read
    /* 0x04 */ BattleEffectJitter *jitter; // added to the rotation (ParticleEmitter_ApplyRotationJitter)
    /* 0x08 */ BattleEffectEuler *euler; // a start offset along random angles (ParticleEmitter_CalcRandomOffsetVec)
}; // size = 0xC

struct BattleEffectSpeed {
    /* 0x00 */ s16 direction; // direction mode passed to Particle_ApplyDirectionalVelocity
    /* 0x04 */ BattleEffectRamp *ramp;
    /* 0x08 */ BattleEffectTrack *track;
}; // size = 0xC

struct BattleEffectRise {
    /* 0x00 */ u8 startFrame;
    /* 0x01 */ s8 step; // step of Particle.rise
    /* 0x02 */ u8 heightRange;
    /* 0x03 */ u8 heightBase; // base of the height percentage
    /* 0x04 */ s16 target; // target of Particle.rise
}; // size = 0x6

struct BattleEffectFall {
    /* 0x00 */ s16 startFrame;
    /* 0x02 */ s16 step; // fall per frame, hundredths
}; // size = 0x4

struct BattleEffectDynamics {
    /* 0x00 */ BattleEffectSpeed *speed;
    /* 0x04 */ BattleEffectRise *rise;
    /* 0x08 */ BattleEffectFall *fall;
}; // size = 0xC

/* Start offset and later movement of one axis of Particle.offset, read by ParticleEmitter_ApplyAxisSpawnOffset and Particle_StepTranslationAxis. */
struct BattleEffectDrift {
    /* 0x00 */ s16 mode; // 1: the random part is drawn for the first particle only
    /* 0x02 */ s16 startFrame;
    /* 0x04 */ s16 endFrame; // end frame, 0 for none
    /* 0x06 */ s16 start;
    /* 0x08 */ s16 target;
    /* 0x0A */ s16 step;
    /* 0x0C */ u16 range; // random range
}; // size = 0xE

struct BattleEffectMotion {
    /* 0x00 */ BattleEffectDynamics *dynamics;
    /* 0x04 */ BattleEffectSpin **spin; // x, y and z of Particle.rotation
    /* 0x08 */ BattleEffectDrift **drift; // x, y and z of Particle.offset
    /* 0x0C */ BattleEffectTrack *velocity;
}; // size = 0x10

/* Which entry of sParticleSharedAnchors a particle writes (Particle_RecordAnchorPosition) or starts from (BattleAnim_UpdateParticleAnchor). */
struct BattleEffectAnchor {
    /* 0x00 */ s16 kind; // 0: write, 1: start from
    /* 0x02 */ s16 index;
}; // size = 0x4

/* Movement of a particle, read by ParticleEmitter_ApplyMotionConfig when it starts and by Particle_UpdateStandard every frame. */
struct BattleEffectSpawnSet {
    /* 0x00 */ BattleEffectCount *count;
    /* 0x04 */ BattleEffectPlacement *placement;
    /* 0x08 */ BattleEffectTrack **size; // points at the size track's pointer (Particle_SampleScaleTrack, ParticleEmitter_ApplyMotionConfig)
    /* 0x0C */ BattleEffectMotion *motion;
    /* 0x10 */ BattleEffectAnchor *anchor;
}; // size = 0x14

struct BattleEffectFadeIn {
    /* 0x00 */ u8 target; // target alpha
    /* 0x01 */ u8 step;
    /* 0x02 */ s16 frame; // first frame
}; // size = 0x4

struct BattleEffectFade {
    /* 0x00 */ u8 *fadeOut; // start alpha, target alpha, step, first frame
    /* 0x04 */ BattleEffectFadeIn *fadeIn;
}; // size = 0x8

/* Model, duration and color of a particle. */
struct BattleEffectLook {
    /* 0x00 */ s16 modelId; // index into sBattleAnimAssetPointers, 0 for none
    /* 0x02 */ s16 animId; // sBattleAnimAssetPointers index of a transform animation
    /* 0x04 */ s16 endFrame; // last frame
    /* 0x06 */ s16 rayDistance; // distance passed to BattleAnim_GetPointAlongCameraRay
    /* 0x08 */ BattleEffectColorTrack *colors;
    /* 0x0C */ BattleEffectFade *fade;
}; // size = 0x10

/* Particle description that Particle.descriptor points to. */
struct BattleEffectEmitter {
    /* 0x00 */ u8 delay; // copied to BattleEffectSpawn.delay
    /* 0x01 */ u8 period; // copied to BattleEffectSpawn.period
    /* 0x02 */ u8 repeat; // copied to BattleEffectSpawn.repeat
    /* 0x03 */ u8 count; // number of particles started by ParticleEmitter_SpawnWorldBurst and ParticleEmitter_SpawnOrthoBurst
    /* 0x04 */ u32 flags; // flags
    /* 0x08 */ u32 flags2; // flags
    /* 0x0C */ BattleEffectShapeSet *shape;
    /* 0x10 */ BattleEffectSpawnSet *spawn;
    /* 0x14 */ BattleEffectLook *look;
}; // size = 0x18

/* What Particle.descriptor points to in update modes 2, 4 and 8 (Particle_UpdateColorOverlay). */
struct BattleEffectColorCue {
    /* 0x00 */ u32 delay; // copied to BattleEffectSpawn.delay
    /* 0x04 */ BattleEffectColorTrack *colors;
}; // size = 0x8

/* What Particle.descriptor points to in update modes 5 and 6 (Particle_UpdateOwnerModelTint, Particle_UpdateStageLightTints). */
struct BattleEffectLayerCue {
    /* 0x00 */ u16 delay; // copied to BattleEffectSpawn.delay
    /* 0x02 */ u16 endFrame; // frame that sets flags 0x280, 0 for none
    /* 0x04 */ BattleEffectColorTrack *layers[3]; // only the first is used in mode 5
}; // size = 0x10

/* One of the 64 particle sources in sParticleEmitterPool, run by ParticleEmitter_TickAll. */
struct BattleEffectSpawn {
    /* 0x00 */ BattleEffectEmitter *source;
    /* 0x04 */ u8 delay; // frames until the next start
    /* 0x05 */ u8 period; // value delay restarts from
    /* 0x06 */ s8 done; // starts so far
    /* 0x07 */ s8 repeat; // number of starts
    /* 0x08 */ u8 flags; // bit 0: in use
    /* 0x09 */ u8 kind; // copied to Particle.mode
    /* 0x0A */ u16 moveId; // copied to Particle.moveId
}; // size = 0xC

extern BattleEffectSpawn *sParticleEmitterPool;
extern BattleEffectSpawn *sBattleAnimScriptEmitter; // last source started by func_84107E64 and the functions after it

/* Camera copy that BattleAnim_UpdateCamera makes each frame. */
typedef struct unk_D_84190098 {
    /* 0x00 */ MtxF unk_00;
    /* 0x40 */ Vec3f unk_40; // eye
    /* 0x4C */ Vec3f unk_4C; // at
    /* 0x58 */ Vec3f unk_58; // direction from eye to at
    /* 0x64 */ Vec3f unk_64; // direction from at to eye
    /* 0x70 */ s16 unk_70; // angles of unk_58
    /* 0x72 */ s16 unk_72;
    /* 0x74 */ u8 unk_74[2];
    /* 0x76 */ s16 unk_76; // angles of unk_64
    /* 0x78 */ s16 unk_78;
    /* 0x7A */ u8 unk_7A[2];
} unk_D_84190098; // size = 0x7C

extern S1_unk_D_86002F34_00C *sBattleAnimCameraContext;
extern Vec3f sBattleAnimDefaultScale;
extern unk_D_84190098 sBattleAnimCameraSnapshot;
extern unk_D_84190098 *sBattleAnimCameraSnapshotPtr;

/* Battle effect/particle node used across fragment79_36F8B0.c and fragment79_375530.c (size = 0xA0). */
/*
 * Particle record. Particle_InitPool allocates PARTICLE_COUNT of them in one pool
 * (sParticlePool, a pointer to the pool); Particle_Alloc claims a free one
 * (inUse == 0) round-robin from sParticlePoolCursor and resets it with Particle_Reset, and
 * Particle_Free unlinks and frees it. Particle_UpdatePool updates every record in use
 * according to unk_7C.
 */
//@src/fragments/battle_engine/fragment79_36F8B0.c
struct Particle {
    /* 0x00 */ Particle *prev; // Particle_Free links prev->next = next and next->prev = prev
    /* 0x04 */ Particle *next;
    /* 0x08 */ ActivePokemon *owner;
    /* 0x0C */ S1_unk_D_86002F58_004_000 *model; // freed with BattleAnim_FreeEffectDisplayObject by Particle_ClearActiveForMoveEnd
    /* 0x10 */ BattleEffectEmitter *descriptor; // the spawn entry's source
    /* 0x14 */ u32 flags; // flags; Particle_HasFlags/Particle_ClearFlags/Particle_LacksFlags test and set bits
    /* 0x18 */ f32 scale; // Particle_Reset sets 1.0f
    /* 0x1C */ f32 size; // Particle_Reset sets 1.0f
    /* 0x20 */ Vec3f position; // the sum of the four vectors below
    /* 0x2C */ Vec3f origin;
    /* 0x38 */ Vec3f anchor;
    /* 0x44 */ Vec3f offset;
    /* 0x50 */ Vec3f travel;
    /* 0x5C */ f32 speed;
    /* 0x60 */ s16 rise;
    /* 0x62 */ s16 sizeScale; // percent
    /* 0x64 */ s16 speedScale; // percent
    /* 0x66 */ s16 velocity;
    /* 0x68 */ u16 moveId;
    /* 0x6A */ Vec3s rotation;
    /* 0x70 */ Vec3s rotationStep;
    /* 0x76 */ u8 unk_76[6];
    /* 0x7C */ u8 mode; // update mode switched on by Particle_UpdatePool; 2 routes frames to BattleStage_SetBackdropBlendColor
    /* 0x7D */ u8 shapeIndex;
    /* 0x7E */ u8 side;
    /* 0x7F */ u8 frame; // animation frame index used by Particle_FindKeyframeIndex; 0xFF tested by Particle_ShouldDestroy
    /* 0x80 */ u8 unk_80;
    /* 0x81 */ u8 unk_81;
    /* 0x82 */ u8 unk_82;
    /* 0x83 */ u8 unk_83; // Particle_Reset sets 0x83-0x88 to 0xFF
    /* 0x84 */ u8 primR;
    /* 0x85 */ u8 primG;
    /* 0x86 */ u8 primB;
    /* 0x87 */ u8 primA;
    /* 0x88 */ u8 unk_88;
    /* 0x89 */ u8 unk_89;
    /* 0x8A */ u8 unk_8A;
    /* 0x8B */ u8 envR; // Particle_Reset sets 0x8B-0x8F to 0xFF; animation frames write 0x8B-0x8E
    /* 0x8C */ u8 envG;
    /* 0x8D */ u8 envB;
    /* 0x8E */ u8 envA;
    /* 0x8F */ u8 unk_8F;
    /* 0x90 */ u8 unk_90;
    /* 0x91 */ u8 unk_91;
    /* 0x92 */ u8 alive; // Particle_Reset sets, Particle_MarkInactive clears, Particle_ShouldDestroy tests
    /* 0x93 */ u8 unk_93[2];
    /* 0x95 */ u8 unk_95;
    /* 0x96 */ u8 unk_96;
    /* 0x97 */ u8 heightPercent; // scales the rise step; set from BattleEffectRise.heightBase and heightRange
    /* 0x98 */ s8 inUse; // set by Particle_Alloc when claimed, cleared by Particle_Free
    /* 0x99 */ u8 unk_99[3];
}; // size = 0x9C
extern Particle *sParticlePool;

/* One display list of a particle model. */
struct unk_D_8418CA20_004 {
    /* 0x00 */ s32 unk_00; // passed to func_8100348C
    /* 0x04 */ u8 unk_04[2];
    /* 0x06 */ u16 unk_06; // render mode flags for Particle_SetRenderMode
    /* 0x08 */ Gfx *unk_08;
    /* 0x0C */ u8 unk_0C[4];
}; // size = 0x10

/* Particle model, one of the resources in sBattleAnimAssetPointers. */
struct unk_D_8418CA20 {
    /* 0x00 */ u16 unk_00; // draw type passed to Particle_PushDrawMatrix
    /* 0x02 */ u16 unk_02; // number of entries at unk_04
    /* 0x04 */ unk_D_8418CA20_004 *unk_04;
}; // size = 0x8

extern unk_D_8418CA20 *sBattleAnimScreenQuadAsset;

/* Pooled display object for particles, claimed by BattleAnim_AllocEffectDisplayObject. */
struct BattleEffectShape {
    /* 0x000 */ S1_unk_D_86002F58_004_000 shape;
    /* 0x168 */ s32 inUse; // in use
}; // size = 0x16C

extern BattleEffectShape sEffectDisplayPool[32];
extern Vec3f sParticleCachedAnchorPos;

#define PARTICLE_COUNT 300

/*
 * Move animation words. BattleAnim_ProcessPrimaryQueue reads one 16-bit word per animation and
 * BattleAnim_DispatchAnimWord decodes it:
 *   word & MOVE_ANIM_WORD_LIST: run the zero-terminated word list
 *       sMoveAnimWordLists[word - MOVE_ANIM_WORD_LIST] (BattleAnim_DispatchAnimWordList).
 *   word & MOVE_ANIM_WORD_INDIRECT (mode 0 only): replace the word with
 *       sMoveAnimIndirectWords[word - MOVE_ANIM_WORD_INDIRECT].mode0Word.
 *   word < MOVE_ANIM_WORD_EFFECT: run script sBattleAnimScriptTable[word] (BattleAnimScript_Run).
 *   otherwise: start effect word - MOVE_ANIM_WORD_EFFECT (BattleAnim_StartProceduralEffect), or
 *       word - (MOVE_ANIM_WORD_EFFECT | MOVE_ANIM_WORD_EFFECT_PERSIST) with
 *       sProceduralEffectPersist set, which stops BattleAnim_CleanupEffectCallbacks(0) from clearing the slots.
 */
#define MOVE_ANIM_WORD_EFFECT_PERSIST 0x1000
#define MOVE_ANIM_WORD_EFFECT 0x2000
#define MOVE_ANIM_WORD_INDIRECT 0x4000
#define MOVE_ANIM_WORD_LIST 0x8000

// Ends each resource list that MoveAnimRecord.resources points to (BattleAnim_BuildResourceListForMove).
#define MOVE_ANIM_RESOURCE_LIST_END 131

/*
 * One record per animation ID, 304 in all: IDs 0-251 are move IDs (moves.h),
 * IDs 252-303 are animations queued by BattleAnim_QueueEventAnim (for example 252-254,
 * 256, 284-287 and 300-301 from fragment79_381170.c and fragment79_377F80.c).
 */
//@src/fragments/battle_engine/fragment79_3749B0.c
typedef struct MoveAnimRecord {
    /* 0x00 */ u16 animWord;      // read by BattleAnim_ProcessPrimaryQueue modes 0 and 1 and by BattleAnim_ProcessSecondaryQueue
    /* 0x02 */ u16 mode2Word;     // read by BattleAnim_ProcessPrimaryQueue mode 2
    /* 0x04 */ u8 *resources;     // resource IDs ended by MOVE_ANIM_RESOURCE_LIST_END
} MoveAnimRecord; // size = 0x8

#define MOVE_ANIM_RECORD_COUNT 304

// Target of an animWord with MOVE_ANIM_WORD_INDIRECT set.
typedef struct MoveAnimIndirectWords {
    /* 0x00 */ u16 mode0Word; // used by BattleAnim_ProcessPrimaryQueue mode 0
    /* 0x02 */ u16 mode1Word; // used by BattleAnim_ProcessPrimaryQueue mode 1
} MoveAnimIndirectWords; // size = 0x4

// Effect callbacks, indexed by effect number. BattleAnim_StartProceduralEffect calls the start
// callback once and puts the update and draw callbacks in one of 8 slots
// (sEffectUpdateCallbacks, sEffectDrawCallbacks). BattleAnim_UpdateEffectCallbacks runs the updates and frees a slot
// when its update returns nonzero; BattleAnim_DrawEffectCallbacks runs the draws.
typedef void (*MoveAnimEffectStart)(s32 effect);
typedef s32 (*MoveAnimEffectUpdate)(void);
typedef void (*MoveAnimEffectDraw)(void);

#define MOVE_ANIM_EFFECT_COUNT 30
#define MOVE_ANIM_EFFECT_SLOT_COUNT 8

// Move animation scripts: byte streams of commands, each starting with an opcode
// byte that indexes the command table sBattleAnimScriptCmdTable (handler and command size).
// BattleAnimScript_Run runs script sBattleAnimScriptTable[n] through the cursor sBattleAnimScriptCursor until a
// handler sets the cursor to NULL.
extern u8 *sBattleAnimScriptTable[];
// Commands are 4, 8 or 16 bytes long (sBattleAnimScriptCmdTable[].size), so not every field exists in each of them.
typedef struct unk_D_84190170 {
    /* 0x00 */ u8 unk_00; // index into sBattleAnimScriptCmdTable
    /* 0x01 */ u8 unk_01[3];
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
} unk_D_84190170;

extern u8 *sBattleAnimScriptCursor;
extern MoveAnimIndirectWords sMoveAnimIndirectWords[6];
extern u16 *sMoveAnimWordLists[11];
extern MoveAnimRecord sMoveAnimRecords[MOVE_ANIM_RECORD_COUNT];
extern MoveAnimEffectStart sProceduralEffectStartTable[MOVE_ANIM_EFFECT_COUNT];
extern MoveAnimEffectUpdate sProceduralEffectUpdateTable[MOVE_ANIM_EFFECT_COUNT];
extern MoveAnimEffectDraw sProceduralEffectDrawTable[MOVE_ANIM_EFFECT_COUNT];
extern s8 sEffectCallbackSlotCursor; // next effect slot
extern MoveAnimEffectUpdate sEffectUpdateCallbacks[MOVE_ANIM_EFFECT_SLOT_COUNT];
extern MoveAnimEffectDraw sEffectDrawCallbacks[MOVE_ANIM_EFFECT_SLOT_COUNT];

#endif // _FRAGMENT79_H_
