#ifndef _FRAGMENT79_H_
#define _FRAGMENT79_H_

#include "controller.h"
#include "global.h"
#include "geo.h"
#include "color_adjustment.h"

/* Types used by the prototypes below; the definitions follow them. */
typedef struct ActivePokemon ActivePokemon;
typedef struct ThumbnailState ThumbnailState;
typedef struct unk_func_8410A074 unk_func_8410A074;
typedef struct BattleCameraController BattleCameraController;
typedef struct Particle Particle;
typedef struct BattleTeam BattleTeam;
typedef struct BattleMon BattleMon;
typedef struct BattleMonRuntime BattleMonRuntime;
typedef struct unk_3ADCA0 unk_3ADCA0;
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
typedef struct unk_Particle_10_00C unk_Particle_10_00C;
typedef struct unk_Particle_10_010_000 unk_Particle_10_010_000;
typedef struct unk_Particle_10_010_004 unk_Particle_10_010_004;
typedef struct unk_Particle_10_010_004_004 unk_Particle_10_010_004_004;
typedef struct unk_Particle_10_010_004_008 unk_Particle_10_010_004_008;
typedef struct unk_Particle_10_010_00C unk_Particle_10_010_00C;
typedef struct unk_Particle_10_010_00C_000 unk_Particle_10_010_00C_000;
typedef struct unk_Particle_10_010_00C_000_000_004 unk_Particle_10_010_00C_000_000_004;
typedef struct unk_Particle_10_010_00C_000_000 unk_Particle_10_010_00C_000_000;
typedef struct unk_Particle_10_010_00C_000_004 unk_Particle_10_010_00C_000_004;
typedef struct unk_Particle_10_010_00C_000_008 unk_Particle_10_010_00C_000_008;
typedef struct unk_Particle_10_010_00C_008 unk_Particle_10_010_00C_008;
typedef struct unk_Particle_10_010_010 unk_Particle_10_010_010;
typedef struct unk_Particle_10_010 unk_Particle_10_010;
typedef struct unk_Particle_10_014 unk_Particle_10_014;
typedef struct unk_Particle_10_014_00C unk_Particle_10_014_00C;
typedef struct unk_Particle_10_014_00C_004 unk_Particle_10_014_00C_004;
typedef struct unk_Particle_10 unk_Particle_10;
typedef struct unk_D_8418CA20_004 unk_D_8418CA20_004;
typedef struct unk_D_8418CA20 unk_D_8418CA20;
typedef struct unk_D_8418D2A0 unk_D_8418D2A0;
typedef struct unk_D_84190150 unk_D_84190150;
typedef struct unk_func_84101888 unk_func_84101888;
typedef struct unk_func_84100688 unk_func_84100688;
typedef struct unk_func_84100710 unk_func_84100710;
typedef struct unk_func_84100B3C unk_func_84100B3C;
typedef struct unk_func_84100DE4 unk_func_84100DE4;

/* Keyframe times read by func_84100688. */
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

/* Geo node whose color func_8410A074 sets. */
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

/* Camera preset entry in D_841844D0 / D_8418455C (size = 0x1C), read by func_8410B424,
   func_8410B884, and func_8410EB50 (//@src/fragments/battle_engine/fragment79_37A6E0.c). */
typedef struct BattleCameraPreset {
    /* 0x00 */ s16 rotationX;
    /* 0x02 */ s16 rotationY;
    /* 0x04 */ f32 distance;
    /* 0x08 */ s16 orbitRotationX;
    /* 0x0A */ s16 orbitRotationY;
    /* 0x0C */ f32 orbitDistance;
    /* 0x10 */ f32 verticalFieldOfView;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
} BattleCameraPreset; // size = 0x1C

/* Fixed camera for each arena number D_841910D8, read by func_84110118. */
typedef struct unk_D_84185258 {
    /* 0x00 */ Vec3s at;
    /* 0x06 */ Vec3s eye;
    /* 0x0C */ s16 fovy;
} unk_D_84185258; // size = 0xE

extern unk_D_84185258 D_84185258[];

/* Camera presets (BattleAnim_SelectCameraPreset) of each move, indexed by move ID - 1. */
typedef struct unk_D_841849BC {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
} unk_D_841849BC; // size = 0x8

extern unk_D_841849BC D_841849BC[];

extern BattleCameraPreset D_841844D0[];
extern BattleCameraPreset D_8418455C[];
extern BattleCameraPreset D_84184968; // D_8418455C[37]
extern BattleCameraPreset D_84184984; // D_8418455C[38]

typedef struct {
    s32 context;
    void (*update)(S1_unk_D_86002F34_00C *, s32);
} BattleCameraStage;

extern BattleCameraStage D_84184144;
extern void (*D_8418414C[][7])(S1_unk_D_86002F34_00C *, s32); // camera stage update sets, copied by func_84111348 and func_841113F8
extern void (*D_84183D50)(ActivePokemon *); // value stored into a finished ActivePokemon.unk_5C8 slot
extern void (*D_84183D54[][7])(ActivePokemon *); // actor callback sets, copied by func_841125F4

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

/* Stage multiplier/divisor pair indexed by D_8418542C in Battle_ApplyAccuracyEvasionStages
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
    BATTLE_SNAPSHOT_SIDE_FLAG_SUBSTITUTE  = 0x01, // Active Substitute doll (model 0xFC; BattleMonRuntime +0x10 & 0x10)
    BATTLE_SNAPSHOT_SIDE_FLAG_FLYING      = 0x02, // Airborne from Fly (BattleMonRuntime +0x0F & 0x40; +200.0f Y offset)
    BATTLE_SNAPSHOT_SIDE_FLAG_UNDERGROUND = 0x04, // Underground from Dig (BattleMonRuntime +0x0F & 0x20)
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

// Prefix view of Fragment79DamageContext that func_84148D54 keeps on its stack: it is 8 bytes
// shorter than the full struct, and the full struct does not fit that function's frame.
typedef struct { s64 unk_00; u8 unk_08[4]; s32 damage; u8 unk_10[4]; unk_func_84154C10 *defender; } F84148D54_Ctx;

/* Context of one accuracy roll, filled by func_8414A180. */
typedef struct unk_func_8414A180 {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 effect;
    /* 0x02 */ u8 accuracy;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ unk_func_84154C10 *attacker;
    /* 0x08 */ unk_func_84154C10 *defender;
} unk_func_8414A180; // size = 0x0C

typedef struct unk_D_841951F0_9D4 {
    u8 unk_00[0x40];
    u32 unk_40_31 : 4;
    u32 unk_40_27 : 1; // Gates effect 41 in func_84149928.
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

/* One of the 24 move records of D_8419D7C0 (func_8414C960): four moves for each party slot. */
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

extern unk_D_8419D7C0 D_8419D7C0[];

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
extern MoveStatSide D_8419EE00[];

/* MoveStatSide from unk_02 on, the selected moves and their stats (func_841565E0). */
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

void func_84100020(Particle *arg0, s32 arg1);
void func_84100030(Particle *arg0, u32 arg1);
void func_84100044(Particle *arg0, s32 arg1);
s32 func_84100054(Particle *arg0, s32 arg1);
s32 func_84100074(Particle *arg0, s32 arg1);
void func_84100094(Particle *arg0);
s32 func_8410009C(Particle *arg0);
void func_84100134(void);
void func_84100174(Particle *arg0);
Particle *func_84100260(void);
Particle *func_84100328(void);
void func_84100348(Particle *arg0);
void func_84100350(Particle *arg0);
Vec3f *Vec3f_SetComponentsDuplicate(Vec3f *arg0, f32 x, f32 y, f32 z);
void Vec3f_CalculateDistanceAngles(Vec3f *arg0, Vec3f *arg1, f32 *arg2, s16 *arg3, s16 *arg4);
void Camera_ComputeEyeFromAngles(Vec3f *from, Vec3f *to, f32 dist, s16 pitch, s16 yaw);
void func_841003AC(s32 arg0);
s32 Particle_CountActive(void);
s16 func_84100688(Func84100688Table *arg0, u32 arg1);
u8 * func_84100710(u8 *out, unk_func_84100710 *anim, s32 time);
u8 * func_84100874(u8 *out, unk_func_84100710 *anim, s32 time);
u8 * func_841009D8(u8 *out, unk_func_84100710 *anim, s32 time);
void func_84100B3C(Particle *arg0);
void func_84100C68(Particle *arg0);
void func_84100DE4(Particle *arg0);
void func_84101084(unk_func_84100688 *arg0, Particle *arg1);
void func_8410119C(Particle *arg0, unk_Particle_10_010_00C_000_000 *arg1);
void func_841013F4(Particle *arg0, s16 arg1);
void func_84101888(s16 *arg0, unk_func_84101888 *arg1, u8 arg2, s16 *arg3);
void func_84101A08(f32 *arg0, unk_Particle_10_010_00C_008 *arg1, u8 arg2);
void func_84101AF4(Particle *arg0, unk_Particle_10 *arg1);
void func_84101C00(Particle *arg0, unk_func_84100688 *arg1, unk_Particle_10 *arg2);
void func_84101D54(Particle *arg0);
void func_84102750(S1_unk_D_86002F58_004_000 *arg0, unk_Particle_10 *arg1);
void func_841027B4(Particle *arg0);
void func_8410291C(Particle *arg0);
void func_841029DC(void);
void func_84102B3C(Particle *record, S1_unk_D_86002F34_00C *matrix, s32 type);
Gfx * func_84102D38(Gfx *arg0, Particle *arg1);
void BattleAnim_RegisterAssetTable(S1_arg1_func_80019420* arg0);
void func_8410358C(void);
void func_841036E8(s32 arg0, s16 arg1);
void func_841037A0(MtxF* arg0);
void func_841046E0(S1_unk_D_86002F58_004_000 *arg0);
void func_8410474C(void);
Particle *func_841047A4(S1_unk_D_86002F58_004_000 *arg0);
S1_unk_D_86002F58_004_000 *func_841047AC(void);
void func_84104818(S1_unk_D_86002F58_004_000 *arg0);
void func_8410488C(Particle *arg0);
void BattleAnim_SetModelAnimFrame(S1_unk_D_86002F58_004_000 *arg0, s16 arg1);
void BattleAnim_BindModelAnim(S1_unk_D_86002F58_004_000 *arg0, s16 arg1);
void BattleAnim_BindModelAnimReversed(S1_unk_D_86002F58_004_000 *arg0, s16 arg1);
void func_841049B4(S1_unk_D_86002F58_004_000 *arg0);
s32 BattleAnim_IsModelAnimComplete(S1_unk_D_86002F58_004_000 *arg0);
void func_84104A00(Particle *arg0);
S1_unk_D_86002F58_004_000 *func_84104D28(unk_D_84190150 *arg0, Particle *arg1, s32 arg2);
S1_unk_D_86002F58_004_000 *func_84104F54(Particle *arg0);
Particle *func_84104FB0(S1_unk_D_86002F58_004_000 *arg0);
void func_841050E4(s32 arg0, S1_GraphNode *arg1);
void func_84105120(void);
void func_841052AC(void);
void func_8410545C(void);
void func_841054D4(void);
void func_841055D8(S1_unk_D_86002F34_00C *arg0);
Vec3f * func_84105880(Vec3f *arg0, Vec3f arg1, Vec3f arg2);
void func_84105988(s16 *arg0, s16 *arg1);
void func_84105A0C(s16 *arg0);
void func_84105A54(s16 *arg0, s16 *arg1);
void func_84105AD8(s16 *arg0);
void func_84105B20(s16 *arg0, s16 *arg1);
void func_84105B44(s16 *arg0);
void func_84105B58(s16 *arg0, s16 *arg1);
void func_84105B7C(s16 *arg0);
void func_84105B90(S1_unk_D_86002F34_00C *arg0);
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
void func_84105D00(void);
unk_D_84190150 *func_84105D40(void);
unk_D_84190150 *func_84105DD0(void);
s16 func_84105E9C(s16 sign, u16 range);
void func_84105F10(Vec3f *pos, Vec3f velocity, f32 scale);
void func_84105FC8(f32 *arg0, s16 arg1, ParticleEulerRange range, Particle *arg4);
void func_841063D8(s16 *rect, s16 mode, RectJitterRange range, s16 keep);
s16 func_84106540(unk_D_84190150 *arg0, unk_Particle_10 *arg1, u16 arg2, unsigned long arg3);
void func_841065E0(f32 *arg0, unk_Particle_10_010_00C_008 *arg1, s16 *arg2, s16 arg3, f32 arg4);
void func_8410668C(Particle *arg0);
void func_8410679C(Particle *arg0, unk_D_84190150 *arg1, u32 arg2, f32 arg3);
void func_84106AC4(Particle *arg0, unk_Particle_10 *arg1, s32 arg2, f32 arg3);
void func_84106F34(Particle *arg0, unk_Particle_10 *arg1);
void func_84107170(unk_D_84190150 *arg0, Particle *arg1);
void func_841076B8(unk_D_84190150 *arg0);
s32 func_841077E8(unk_D_84190150 *arg0);
s32 func_84107838(unk_D_84190150 *arg0);
s32 func_841078B8(unk_D_84190150 *arg0);
s32 func_84107948(unk_D_84190150 *arg0);
s32 func_84107998(unk_D_84190150 *arg0);
void func_84107B68(void);
void func_84107CE0(void);
void func_84107CEC(void);
void func_84107D0C(void);
void func_84107D24(void);
void func_84107D4C(void);
void func_84107D90(void);
void func_84107E08(void);
void func_84107E20(void);
void func_84107E70(void);
void func_84107F18(void);
void func_84107FC4(void);
void func_84108060(void);
void func_841080F8(void);
void func_84108190(void);
void func_84108228(void);
void func_841082C0(void);
void func_84108358(void);
void func_841083B0(void);
void func_84108630(void);
void func_84108974(s32 arg0);
void func_84108A10(ActivePokemon *arg0);
void func_84108AF8(ActivePokemon *arg0);
void func_84108CE8(ActivePokemon *arg0);
void func_84108E00(ActivePokemon *arg0, s32 arg1);
void func_84108F88(ActivePokemon *arg0, s32 arg1);
void func_841091CC(void);
void func_841086F0(s32 arg0, ActivePokemon *arg1, ActivePokemon *arg2);
void func_84108728(s32 arg0, ActivePokemon *arg1, ActivePokemon *arg2);
void func_8410874C(s32 arg0, ActivePokemon *arg1, ActivePokemon *arg2);
void func_8410878C(s32 arg0, ActivePokemon *arg1, ActivePokemon *arg2);
void func_841087B8(s32 arg0, ActivePokemon *arg1, ActivePokemon *arg2);
void func_841088CC(s32 arg0, ActivePokemon *arg1, ActivePokemon *arg2);
void func_841092B8(S1_unk_D_86002F34_00C *arg0);
void func_8410933C(S1_unk_D_86002F34_00C *arg0);
void func_84109460(s32 arg0);
S1_unk_D_86002F34_00C *func_841094A4(void);
s32 BattleAnim_GetSecondaryOwnerSpecies(void);
void func_841094D4(u32 arg0);
u32 func_841094E0(void);
u32 func_841094EC(void);
f32 func_841094F8(void);
f32 func_84109544(void);
f32 func_84109590(void);
f32 func_841095DC(void);
void func_84109630(ActivePokemon *arg0, Vec3f *pos);
void func_84109780(Vec3f *arg0);
s32 func_841097E4(Vec3f *arg0);
void func_84109A18(ActivePokemon *arg0, Vec3f *pos);
void func_84109B9C(u8 *arg0);
s32 func_84109BC0(s32 arg0, SceneDirectionalLight *arg1);
s32 func_84109E18(s32 arg0, SceneDirectionalLight *arg1);
s32 func_8410A074(s32 arg0, unk_func_8410A074 *node);
s32 func_8410A274(u8 *arg0, s32 arg1);
s32 func_8410A284(s32 arg0, s32 arg1);
s32 func_8410A2A8(s32 arg0, s32 arg1);
void func_8410A444(void);
void func_8410A600(void);
void func_8410A6A4(void);
s32 func_8410A9D4(s32 arg0, S1_GraphNode *arg1);
void func_8410A9D4_tail_void(void);
s32 func_8410AE34(s32 arg0, s32 arg1);
void func_8410AF1C(void);
void func_8410AFD4(void);
void func_8410B08C(void);
void func_8410B1CC(void);
void func_8410B224(void);
void func_8410B27C(S1_unk_D_86002F34_00C *arg0, S1_unk_D_86002F34_00C *arg1);
void func_8410B2DC(S1_unk_D_86002F34_00C *arg0, S1_unk_D_86002F34_00C *arg1);
BattleCameraController *func_8410B330(S1_unk_D_86002F34_00C *arg0);
void func_8410B594(ActivePokemon *arg0);
void func_8410B60C(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, BattleCameraController *arg2, Vec3f *arg3);
void func_8410B704(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, BattleCameraController *arg2, Vec3f *arg3);
void func_8410C304(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, s32 arg2);
void func_8410C400(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, f32 arg2, f32 arg3, f32 arg4, s16 arg5);
void func_8410C544(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, s32 arg2);
void func_8410C840(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, BattleCameraController *arg2, Vec3f *arg3);
void func_8410CD3C(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, s32 arg2);
void BattleAnim_UpdateCameraHeightTarget(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_024(S1_unk_D_86002F34_00C *arg0, s32 arg1);
void func_8410D088(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void func_8410D174(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_AdjustCameraDistanceMild(BattleCameraController *arg0, f32 distance, s16 angle_x, s16 angle_y, Vec3f *origin, Vec3f *target);
void BattleAnim_AdjustCameraDistanceLowerBands(BattleCameraController *arg0, f32 distance, s16 angle_x, s16 angle_y, Vec3f *origin, Vec3f *target);
void BattleAnim_AdjustCameraDistanceStrong(BattleCameraController *arg0, f32 distance, s16 angle_x, s16 angle_y, Vec3f *origin, Vec3f *target);
void BattleAnim_AdjustCameraDistance(BattleCameraController *arg0, f32 distance, s16 pitch, s16 angle, Vec3f *from, Vec3f *to);
void func_8410E688(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void func_8410E7D0(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void func_8410E8E4(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_072(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void func_8410F0D0(S1_unk_D_86002F34_00C *arg0, u8 *arg1);
void BattleAnim_ModelDispatch_127(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void func_8410F3E8(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_148(S1_unk_D_86002F34_00C *arg0, s32 arg1);
void BattleAnim_ModelDispatch_149(S1_unk_D_86002F34_00C *arg0, s32 arg1);
void func_8410F78C(S1_unk_D_86002F34_00C *arg0, s32 arg1);
void BattleAnim_ModelDispatch_156(S1_unk_D_86002F34_00C *arg0, s32 arg1);
void BattleAnim_ModelDispatch_134(S1_unk_D_86002F34_00C *arg0, s32 arg1);
void func_8410F92C(S1_unk_D_86002F34_00C *arg0, f32 arg1);
void BattleAnim_ModelDispatch_162(u8 *arg0, s32 arg1);
void BattleAnim_ModelDispatch_163(u8 *arg0, s32 arg1);
void func_8410F9FC(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_170(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_204(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_029(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_030(S1_unk_D_86002F34_00C *arg0, s32 arg1);
void BattleAnim_ModelDispatch_057(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_058(S1_unk_D_86002F34_00C *arg0, s32 arg1);
void BattleAnim_ModelDispatch_064(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_065(S1_unk_D_86002F34_00C *arg0, s32 arg1);
void func_84110118(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void func_84110264(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_190(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_001(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_078(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_099(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_085(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_106(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_036(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_043(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_218(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void func_84110718(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_079(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_191(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_184(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_093(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_113(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_141(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_UpdateCameraFromInput(S1_unk_D_86002F34_00C *arg0, u8 *arg1);
void BattleAnim_ModelDispatch_009(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_176(S1_unk_D_86002F34_00C *arg0, s32 arg1);
void BattleAnim_ModelDispatch_022(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_023(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_015(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_016(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_044(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_071(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void func_8411123C(u8 *arg0, s32 arg1);
void func_841113F8(ActivePokemon *arg0, s32 arg1);
void BattleAnim_UpdateAudioProjections(S1_unk_D_86002F34_00C *arg0, u8 *arg1);
void BattleAnim_RunCameraStageCallbacks(S1_unk_D_86002F34_00C *arg0, u8 *arg1);
s32 func_84111868(s32 arg0, S1_unk_D_86002F34_00C *arg1, u8 *arg2);
void BattleAnim_AllocateSideObjects(void);
void func_84111BEC(ActivePokemon *arg0);
void func_84111C1C(void);
void func_84111C1C_padding(void);
void func_84111C44(void);
void func_84111C6C(void);
void func_84111DB4(ActivePokemon *arg0, s32 arg1);
void func_84111E50(ActivePokemon *arg0, s32 arg1);
void func_84111E80(ActivePokemon *arg0, s32 arg1);
void BattleAnim_ClearFinishedEventTrack(ActivePokemon *arg0);
s32 func_84111FA4(ActivePokemon *arg0);
void func_8411200C(ActivePokemon *arg0);
void func_841120A4(ActivePokemon *arg0);
void func_841120AC(ActivePokemon *arg0, s32 arg1, s32 arg2);
void func_84112290(ActivePokemon *arg0);
void func_841122D4(ActivePokemon *arg0);
void func_84112324(ActivePokemon *arg0);
s32 func_84112418(ActivePokemon *arg0);
void func_84112464(ActivePokemon *arg0);
void func_8411259C(void);
void BattleAnim_RunObjectCallbacks(ActivePokemon *arg0);
void func_841126C8(ActivePokemon *arg0);
void func_84112704(ActivePokemon *arg0);
void BattleAnim_LoadModelResource(ActivePokemon *arg0);
void func_8411281C(ActivePokemon *arg0);
void func_8411283C(ActivePokemon *arg0);
void func_8411293C(ActivePokemon *arg0, ActivePokemon *arg1, s16 arg2);
void func_841129E8(ActivePokemon *arg0, s16 arg1, void *arg2);
void func_84112A40(ActivePokemon *arg0);
void func_84112B44(ActivePokemon *arg0);
void BattleAnim_LoadSpecialModel(ActivePokemon *arg0);
void func_84112DB8(void);
void func_84112EAC(ActivePokemon *arg0);
void func_84112EDC(ActivePokemon *arg0);
void func_84112FD0(SceneLoadContext *arg0, u16 arg1, Func80041FA0State arg2, s32 arg3);
void func_84113014(ActivePokemon *arg0);
s32 func_84113400(ActivePokemon *arg0);
s32 func_84113430(ActivePokemon *arg0);
void func_8411346C(ActivePokemon *arg0);
void func_841134A0(ActivePokemon *arg0);
void func_841134D8(ActivePokemon *arg0);
void BattleAnim_LoadSpeciesCameraPreset(u8 *arg0);
void func_841136E8(ActivePokemon *arg0);
void func_841137F0(u8 *arg0);
void func_841137F8(ActivePokemon *arg0);
void func_8411388C(ActivePokemon *arg0);
void func_84113920(ActivePokemon *arg0);
s32 func_841139D0(ActivePokemon *arg0);
void BattleAnim_Dispatch_001(ActivePokemon *arg0);
void BattleAnim_Dispatch_190(ActivePokemon *arg0);
void BattleAnim_Dispatch_002(ActivePokemon *arg0);
void func_84113D38(ActivePokemon *arg0);
void BattleAnim_Dispatch_218(ActivePokemon *arg0);
void BattleAnim_ConfigureGuardedCategoryCamera(ActivePokemon *arg0);
void func_84114600(ActivePokemon *arg0);
void func_84114678(ActivePokemon *arg0);
void func_84114804(ActivePokemon *arg0);
void BattleAnim_Dispatch_015(ActivePokemon *arg0);
void func_84114A04(ActivePokemon *a);
void BattleAnim_UpdateMoveTimeline(ActivePokemon *arg0);
void BattleAnim_Dispatch_017(ActivePokemon *arg0);
void BattleAnim_Dispatch_043(ActivePokemon *arg0);
void func_841155B0(ActivePokemon *arg0);
void BattleAnim_Dispatch_044(ActivePokemon *arg0);
void BattleAnim_Dispatch_045(ActivePokemon *arg0);
void BattleAnim_Dispatch_050(ActivePokemon *arg0);
void func_84115940(ActivePokemon *arg0);
void func_84115988(ActivePokemon *arg0);
void BattleAnim_Dispatch_051(ActivePokemon *arg0);
void BattleAnim_UpdateBurrowTransition(ActivePokemon *arg0);
void BattleAnim_Dispatch_106(ActivePokemon *arg0);
void func_84115D4C(ActivePokemon *arg0);
void func_84115D98(ActivePokemon *arg0);
void BattleAnim_Dispatch_107(ActivePokemon *arg0);
void BattleAnim_Dispatch_108(ActivePokemon *arg0);
void BattleAnim_Dispatch_057(ActivePokemon *arg0);
void func_84116010(ActivePokemon *arg0);
void BattleAnim_Dispatch_058(ActivePokemon *arg0);
void BattleAnim_Dispatch_059(ActivePokemon *arg0);
void func_84116410(ActivePokemon *arg0);
void func_84116460(ActivePokemon *arg0);
void BattleAnim_Dispatch_156(ActivePokemon *arg0);
void func_84116604(ActivePokemon *arg0);
void func_841166C4(ActivePokemon *arg0);
void func_84116808(ActivePokemon *arg0);
void func_841168A0(ActivePokemon *arg0);
void BattleAnim_Dispatch_113(ActivePokemon *arg0);
void BattleAnim_Dispatch_114(ActivePokemon *arg0);
void func_84116A3C(ActivePokemon *arg0);
void func_84116AC4(ActivePokemon *arg0);
void BattleAnim_ConfigureAnimationCamera(ActivePokemon *arg0);
void func_84116EB4(ActivePokemon *arg0);
void BattleAnim_BeginMoveAnimation(ActivePokemon *arg0);
void BattleAnim_InitializeCategoryAction(ActivePokemon *arg0);
void func_841175D4(ActivePokemon *arg0);
void func_84117648(ActivePokemon *arg0);
void func_841176E0(ActivePokemon *arg0);
void BattleAnim_UpdateMoveFramesAndCamera(ActivePokemon *arg0);
void func_84117880(ActivePokemon *arg0);
void func_84117948(ActivePokemon *arg0);
void func_841179C4(ActivePokemon *arg0);
void func_84117A24(ActivePokemon *arg0);
void BattleAnim_DispatchActionFeedback(ActivePokemon *arg0);
s32 func_84117CAC(ActivePokemon *arg0);
void func_84117CEC(ActivePokemon *arg0);
void func_84117DC4(ActivePokemon *arg0);
void BattleAnim_UpdateTimedMoveEvents(ActivePokemon *arg0);
void func_84118138(ActivePokemon *arg0);
void func_841182E0(ActivePokemon *a);
void func_8411845C(ActivePokemon *arg0);
void func_8411854C(ActivePokemon *arg0);
void func_8411862C(ActivePokemon *arg0);
void func_84118704(ActivePokemon *arg0);
void func_84118754(ActivePokemon *arg0);
void func_84118794(ActivePokemon *arg0);
void BattleAnim_DispatchAnimationStart(ActivePokemon *arg0);
void BattleAnim_Dispatch_064(ActivePokemon *arg0);
void BattleAnim_DispatchCategoryRecord(ActivePokemon *arg0);
void BattleAnim_RefreshCategoryCamera(ActivePokemon *arg0);
void BattleAnim_UpdateCategoryActionTimeline(ActivePokemon *arg0);
void BattleAnim_Dispatch_197(ActivePokemon *arg0);
void BattleAnim_DispatchDelayedCategory(ActivePokemon *arg0);
void BattleAnim_Dispatch_199(ActivePokemon *arg0);
void func_84119630(ActivePokemon *arg0);
void func_84119908(ActivePokemon *arg0);
void BattleAnim_UpdateModelEventSequence(ActivePokemon *arg0);
void BattleAnim_Dispatch_120(ActivePokemon *arg0);
void BattleAnim_InitializeCategorySequence(ActivePokemon *arg0);
void func_84119F24(ActivePokemon *arg0);
void BattleAnim_Dispatch_141(ActivePokemon *arg0);
void BattleAnim_Dispatch_142(ActivePokemon *arg0);
void BattleAnim_Dispatch_143(ActivePokemon *arg0);
void func_8411A310(ActivePokemon *arg0);
void func_8411A3D4(ActivePokemon *arg0);
void BattleAnim_Dispatch_036(ActivePokemon *arg0);
void BattleAnim_Dispatch_037(ActivePokemon *arg0);
void func_8411A544(ActivePokemon *arg0);
void func_8411A620(ActivePokemon *arg0);
void BattleAnim_Dispatch_225(ActivePokemon *arg0);
void BattleAnim_Dispatch_226(ActivePokemon *arg0);
void BattleAnim_ResetPackedModelState(ActivePokemon *arg0);
void BattleAnim_Dispatch_023(ActivePokemon *arg0);
void BattleAnim_Dispatch_024(ActivePokemon *arg0);
void func_8411A964(ActivePokemon *arg0);
void BattleAnim_Dispatch_163(ActivePokemon *arg0);
void BattleAnim_Dispatch_164(ActivePokemon *arg0);
void BattleAnim_Dispatch_127(ActivePokemon *arg0);
void func_8411ABAC(ActivePokemon *arg0);
void BattleAnim_Dispatch_129(ActivePokemon *arg0);
void BattleAnim_Dispatch_101(ActivePokemon *arg0);
void BattleAnim_Dispatch_099(ActivePokemon *arg0);
void func_8411AEA8(ActivePokemon *arg0);
void func_8411AF6C(ActivePokemon *arg0);
void BattleAnim_Dispatch_092(ActivePokemon *arg0);
void func_8411B070(ActivePokemon *arg0);
void func_8411B160(ActivePokemon *arg0);
void func_8411B1F4(ActivePokemon *arg0);
void BattleAnim_Dispatch_078(ActivePokemon *arg0);
void BattleAnim_Dispatch_079(ActivePokemon *arg0);
void BattleAnim_Dispatch_080(ActivePokemon *arg0);
void BattleAnim_Dispatch_148(ActivePokemon *arg0);
void BattleAnim_Dispatch_149(ActivePokemon *arg0);
void func_8411B5A8(ActivePokemon *arg0);
void func_8411B710(ActivePokemon *arg0);
void func_8411B75C(ActivePokemon *arg0);
void BattleAnim_Dispatch_177(ActivePokemon *arg0);
void func_8411B898(ActivePokemon *arg0);
void func_8411BAB8(ActivePokemon *arg0);
void BattleAnim_InitializePackedModelState(ActivePokemon *arg0);
void BattleAnim_Dispatch_086(ActivePokemon *arg0);
void BattleAnim_UpdateCategoryCameraSequence(ActivePokemon *arg0);
void BattleAnim_Dispatch_169(ActivePokemon *arg0);
void func_8411C310(ActivePokemon *arg0);
void BattleAnim_UpdateSideTrackViewportTransition(ActivePokemon *arg0);
void func_8411C8A0(ActivePokemon *arg0);
void BattleAnim_Dispatch_184(ActivePokemon *arg0);
void func_8411C9DC(ActivePokemon *arg0);
void BattleAnim_Dispatch_239(ActivePokemon *arg0);
void func_8411CC2C(ActivePokemon *arg0);
void BattleAnim_UpdateSideViewportTransition(ActivePokemon *arg0);
void BattleAnim_Dispatch_232(ActivePokemon *arg0);
void BattleAnim_Dispatch_233(ActivePokemon *arg0);
void BattleAnim_UpdateTimedEffectSequence(ActivePokemon *arg0);
void BattleAnim_Dispatch_204(ActivePokemon *arg0);
void BattleAnim_Dispatch_205(ActivePokemon *arg0);
void BattleAnim_Dispatch_211(ActivePokemon *arg0);
void func_8411D388(ActivePokemon *arg0);
void BattleAnim_Dispatch_008(ActivePokemon *arg0);
void BattleAnim_Dispatch_009(ActivePokemon *arg0);
void BattleAnim_Dispatch_246(ActivePokemon *arg0);
void BattleAnim_Dispatch_247(ActivePokemon *arg0);
void func_8411D65C(void);
void BattleAnim_InitializeActorFromSide(ActivePokemon *arg0);
void func_8411D9B4(void);
void func_8411DA4C(void);
void BattleAnim_UpdateBothSideCallbacks(void);
s32 func_8411DBF4(s32 arg0);
void func_8411F598(void);
void func_8411F688(S1_unk_D_86002F34_00C *arg0, S1_unk_D_86002F34_00C *arg1);
s32 func_8411F694(s32 arg0, S1_unk_D_86002F34_00C *arg1, S1_unk_D_86002F34_00C *arg2);
void func_8411F710(void);
void func_8411F718(void);
s32 n_alResampleParam(void);
s32 func_8411F770(ActivePokemon *arg0);
s32 func_8411F794(s32 arg0);
s32 func_8411F7E0(s32 arg0);
s32 func_8411F82C(s32 arg0);
s32 func_8411F878(s32 arg0);
s32 func_8411F8C4(s32 arg0);
void func_8411F90C(s32 arg0, s32 arg1);
void func_8411F94C(s32 arg0, s32 arg1);
void func_8411F9D8(s32 arg0, s32 arg1);
void func_8411FB2C(s32 arg0, s32 arg1);
void func_8411FB2C_padding(void);
void func_8411FB60(s32 arg0, s32 arg1);
void func_8411FB8C(s32 arg0, s32 arg1);
void func_8411FBB8(s32 arg0, s32 arg1);
void func_8411FBE4(s32 arg0, s32 arg1);
void func_8411FC10(s32 arg0, s32 arg1);
void func_8411FC3C(s32 arg0, s32 arg1);
void func_8411FC68(s32 arg0, s32 arg1);
void func_8411FC94(s32 arg0, s32 arg1);
void func_8411FCF4(s32 arg0, s32 arg1);
void func_8411FD20(s32 arg0, s32 arg1);
void func_8411FD4C(s32 arg0, s32 arg1);
void func_8411FD78(s32 arg0, s32 arg1);
void func_8411FDA4(s32 arg0, s32 arg1);
void func_8411FDD0(s32 arg0, s32 arg1);
void func_8411FDFC(s32 arg0, s32 arg1);
void func_8411FE28(s32 arg0, s32 arg1);
void func_8411FE54(s32 arg0, s32 arg1);
s32 func_8411FE80(void);
void func_8411FEAC(u8 arg0, u16 arg1, u8 arg2);
void func_8411FEE8(u16 arg0);
void func_8411FEFC(void);
void func_8411FF1C(void);
f32 * func_841202D0(f32 *arg0, f32 *arg1);
s16 * func_841202F0(s16 *arg0, s16 *arg1);
void func_8412063C(ActivePokemon *arg0);
void func_841206D0(ActivePokemon *arg0);
void BattleAnim_InitActorFromActionFlags(ActivePokemon *arg0);
void func_84120960(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void func_84120A50(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void func_84120AC4(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void func_84120E7C(ActivePokemon *arg0);
void func_841210CC(ActivePokemon *arg0);
void func_84121130(ActivePokemon *arg0);
void func_84121260(ActivePokemon *arg0);
void BattleAnim_UpdateStagedTurn(ActivePokemon *arg0);
void func_8412142C(ActivePokemon *arg0);
void func_841214C0(ActivePokemon *arg0);
void func_84121708(ActivePokemon *arg0);
void func_84121724(ActivePokemon *arg0);
void func_841217C8(ActivePokemon *arg0);
void func_841217E4(ActivePokemon *arg0);
void func_841218EC(ActivePokemon *arg0);
void BattleAnim_UpdateWideOscillation(ActivePokemon *arg0);
void func_84121AB8(ActivePokemon *arg0);
void func_84121B18(ActivePokemon *arg0);
void func_84121CAC(ActivePokemon *arg0);
void func_84121DE8(ActivePokemon *arg0);
void func_8412230C(ActivePokemon *arg0);
void func_84122448(ActivePokemon *arg0);
void func_84122990(ActivePokemon *arg0);
void func_84122998(ActivePokemon *arg0);
void func_84122A04(ActivePokemon *arg0);
void BattleAnim_UpdateTerrainPose(ActivePokemon *arg0);
void func_84122A78(ActivePokemon *arg0);
void func_84122AB8(ActivePokemon *arg0);
void func_84122C94(ActivePokemon *arg0);
void func_84122CCC(ActivePokemon *arg0);
void func_84122D74(ActivePokemon *arg0);
void func_84122DD8(ActivePokemon *arg0);
void GalleryCamera_RotateVecByMatrix(S1_Vec3f* arg0, MtxF* arg1);
void BattleAnim_InitSignedRotatedMotion(ActivePokemon *arg0);
void func_84123034(ActivePokemon *arg0);
void BattleAnim_InitRotatedMotion(ActivePokemon *arg0);
void BattleAnim_UpdateRotatedMotion(ActivePokemon *arg0);
void BattleAnim_InitAuxiliaryGravityMotion(ActivePokemon *arg0);
void BattleAnim_UpdateAuxiliaryGravityMotion(ActivePokemon *arg0);
void func_84123828(ActivePokemon *arg0);
void func_84123858(ActivePokemon *arg0);
void func_84123914(ActivePokemon *arg0);
void func_8412391C(ActivePokemon *arg0);
void func_841239E0(ActivePokemon *arg0);
void func_841239E8(ActivePokemon *arg0);
void func_84123A90(ActivePokemon *arg0);
void func_84123B08(ActivePokemon *arg0);
void func_84123CD8(ActivePokemon *arg0);
void BattleAnim_UpdateTimedOscillation(ActivePokemon *arg0);
void func_84123E74(ActivePokemon *arg0);
void func_84123EB0(ActivePokemon *arg0);
void BattleAnim_InitMovementByType(ActivePokemon *arg0, s32 arg1);
void BattleAnim_UpdateMovementByType(ActivePokemon *arg0, s32 arg1);
void func_841242C0(void);
void func_841242C8(ActivePokemon *arg0);
void func_841242D0(ActivePokemon *arg0);
void func_841242D8(void);
void Battle_ApplyAccuracyEvasionStages(u8 *accuracy, u8 accuracy_stage, u8 evasion_stage);
u8 Audio_LookupScaledRatio_fragment79(u16 numerator, u16 denominator);
void func_84124594(u8 arg0);
void func_84124768(u8 arg0);
void func_841248DC(u8 arg0);
void func_84124954(u8 arg0);
void func_841249D8(u8 arg0);
void func_84124A14(u8 arg0);
void func_84124A7C(void);
void func_84124BA0(u8 arg0);
void func_84124C10(u8 arg0);
void func_84124CC4(u8 arg0, s32 arg1, s32 arg2);
void Battle_SeedRandomByteBuffer(u32 seed);
u8 func_84125080(void);
u8 func_84125158(u8 arg0);
u8 func_84125170(void);
s32 func_8412517C(u8 arg0);
u8 func_841251B0(u8 arg0);
s32 func_84125200(u8 arg0);
void func_841253F4(void);
void func_84125484(u8 arg0);
void func_841254E0(void);
void func_841255AC(u16 *arg0, u16 arg1, u8 arg2);
void func_841256E0(u8 arg0, u8 arg1);
void func_841259D4(u8 arg0);
s32 func_84125AB8(u8 arg0);
s32 func_84125C68(u8 arg0, u8 arg1);
void BattleStats_ApplyGuardedStageChange(u8 side, u8 stat, u8 amount, u8 lower);
void func_84125EC0(u8 arg0, u8 arg1, u8 arg2, u8 arg3);
s32 func_841260D4(u8 arg0, u8 arg1, u8 arg2);
void func_84126200(u8 arg0);
s32 func_84126374(void);
s32 func_841263D8(u8 arg0, u8 arg1);
s32 BattleMove_IsSleepTalkEffectExcluded(u8 move);
void func_841264F0(u8 arg0);
s32 func_84126568(u8 arg0);
void func_841265D4(void);
void func_841265EC(void);
void func_841266C4(void);
void func_841268A0(void);
void func_84126A64(void);
void func_84126A90(u8 arg0, u8 arg1, u8 arg2);
void func_84126B1C(u8 arg0, u8 arg1, u8 arg2);
void BattleMove_ResolveSelectedMoves(void);
s32 func_84126E88(u16 dvs);
s32 func_84126EDC(u16 arg0);
s32 func_84126F2C(u8 arg0, u16 arg1);
s32 func_84127140(u8 a);
void BattleTurn_CheckMoveStatus(void);
void BattleMove_AnnounceUse(void);
void func_84127B00(void);
void BattleDamage_RollCriticalHit(void);
void BattleDamage_PrepareAttackDefense(void);
void BattleDamage_ApplyTypeAndWeather(void);
void func_84128298(void);
s32 func_84128354(void);
s32 func_841283FC(void);
void func_84128438(void);
void func_841284A4(void);
void BattleCommand_008(void);
void func_841288DC(void);
void func_84128954(void);
void func_84128B04(void);
void func_84128B4C(void);
void func_84128CB8(void);
void BattleCommand_014(void);
void BattleEffect_ApplySleep(void);
void func_84129180(void);
void func_841292C4(void);
void BattleCommand_018(void);
void BattleCommand_019(void);
void BattleCommand_020(void);
void func_84129A80(void);
void func_84129B60(void);
void func_84129B60_padding1(void);
s32 func_84129D3C(void);
void BattleAnim_Table_84185F10_000(void);
void func_84129E84(void);
void func_8412A028(void);
void BattleAnim_Table_84185F10_003(void);
s32 func_8412A200(u8 arg0);
void BattleAnim_Table_84185F10_004(void);
void func_8412A454(void);
void BattleAnim_Table_84185F10_006(void);
void BattleCommand_031(void);
void BattleAnim_Table_84185F10_008(void);
void BattleAnim_Table_84185F10_009(void);
void BattleAnim_Table_84185F10_010(void);
void BattleCommand_035(void);
void BattleEffect_ApplySecondaryConfusion(void);
void func_8412AFE0(void);
void func_8412B1D4(void);
void BattleAnim_Table_84185F10_015(void);
void BattleCommand_040(void);
void BattleCommand_041(void);
void func_8412BB9C(void);
s32 func_8412BD3C(void);
void func_8412BDF0(void);
s32 func_8412BF4C(u8 arg0);
void BattleAnim_Table_84185F10_021(void);
void func_8412C0AC(void);
void BattleAnim_Table_84185F10_023(void);
void BattleCommand_048(void);
void func_8412C47C(void);
void BattleAnim_Table_84185F10_026(void);
void BattleAnim_Table_84185F10_027(void);
void BattleAnim_Table_84185F10_028(void);
void BattleAnim_Table_84185F10_029(void);
void BattleDamage_ApplySpecialFormula(void);
void BattleAnim_Table_84185F10_031(void);
void BattleEffect_ApplyEncore(void);
void BattleEffect_ApplyPainSplit(void);
void BattleAnim_Table_84185F10_034(void);
s32 func_8412CFE4(u8 arg0, u8 arg1);
void BattleAnim_Table_84185F10_035(void);
void BattleAnim_Table_84185F10_036(void);
void BattleAnim_Table_84185F10_037(void);
void BattleAnim_Table_84185F10_038(void);
s32 BattleMove_HasSleepTalkChoice(void);
s32 BattleMove_IsSleepTalkSlotEligible(u8 slot);
void func_8412D53C(void);
void BattleAnim_Table_84185F10_040(void);
void func_8412D6C0(void);
void BattleAnim_Table_84185F10_042(void);
void BattleEffect_ClearPartyStatus(void);
void BattleAnim_Table_84185F10_044(void);
void BattleAnim_Table_84185F10_045(void);
void BattleAnim_Table_84185F10_046(void);
void func_8412DC20(void);
void BattleAnim_Table_84185F10_048(void);
void BattleCommand_073(void);
void BattleCommand_NoOp074(void);
void BattleCommand_075(void);
s32 func_8412E220(void);
void BattleAnim_Table_84185FDC_001(void);
void BattleAnim_Table_84185FDC_002(void);
void func_8412E420(void);
void BattleCommand_079(void);
void BattleCommand_080(void);
void BattleAnim_Table_84185FDC_006(void);
void BattleAnim_Table_84185FDC_007(void);
void BattleCommand_083(void);
void BattleCommand_NoOp084(void);
void BattleAnim_Table_84186004_000(void);
s32 func_8412EA28(void);
void func_8412EB10(void);
void BattleAnim_Table_84186004_002(void);
void BattleEffect_ApplyPresent(void);
void BattleDamage_AccumulateBaseDamage(void);
void BattleAnim_Table_84186004_005(void);
void BattleAnim_Table_84186004_006(void);
void BattleAnim_Table_84186004_007(void);
void func_8412F170(void);
void BattleAnim_Table_84186004_009(void);
void BattleAnim_Table_84186004_010(void);
void func_8412F39C(void);
void BattleEffect_HealByWeather(void);
void BattleAnim_Table_84186004_012(void);
void BattleAnim_Table_84186004_013(void);
void BattleAnim_Table_84186004_014(void);
void BattleAnim_Table_84186004_015(void);
void BattleAnim_Table_84186004_016(void);
void BattleAnim_Table_84186004_017(void);
void BattleAnim_Table_84186004_046(void);
void func_8412FD24(void);
void BattleAnim_Table_84186004_048(void);
void func_8412FF80(void);
void BattleAnim_Table_84186004_050(void);
void func_841300D0(void);
void BattleAnim_Table_84186004_052(void);
void BattleAnim_Table_84186004_053(void);
void func_84130380(void);
void BattleAnim_Table_84186004_056(void);
void BattleAnim_Table_84186004_057(void);
void BattleAnim_Table_84186004_058(void);
void BattleAnim_Table_84186004_059(void);
void func_841306AC(void);
void BattleAnim_Table_84186004_061(void);
void BattleAnim_Table_84186004_062(void);
void BattleAnim_Table_84186004_063(void);
void BattleAnim_Table_84186004_064(void);
void BattleCommand_150(void);
void func_84130A74(void);
void BattleAnim_Table_84186004_067(void);
void BattleAnim_Table_84186004_068(void);
void BattleAnim_Table_84186004_069(void);
void BattleAnim_Table_84186004_070(void);
void BattleAnim_Table_84186004_071(void);
void BattleAnim_Table_84186004_072(void);
void BattleAnim_Table_84186004_073(void);
void BattleAnim_Table_84186004_075(void);
void BattleAnim_Table_84186004_076(void);
void BattleAnim_Table_84186004_078(void);
void func_84131174(void);
void BattleAnim_Table_84186004_080(void);
void BattleAnim_Table_84186004_081(void);
void BattleAnim_Table_84186004_082(void);
void BattleCommand_RunSequence(void);
void func_84131760(void);
s32 Battle_ApplyResidualStatusDamage(u8 side);
s32 func_8413202C(void);
s32 func_8413207C(void);
s32 Battle_SelectTurnOrder(void);
void func_84132300(void);
void Battle_ResolveFutureSight(void);
void func_841324EC(void);
void Battle_ApplyTrappingDamage(void);
void func_8413293C(void);
void func_84132A94(void);
void Battle_ProcessPpRestoringHeldItems(void);
void func_84132D44(void);
void func_84132E40(void);
void func_84132F34(void);
void func_841330B4(void);
void Battle_ProcessLowHpHeldItems(void);
void func_841331F8(void);
s32 func_84133304(u8 arg0);
void func_84133440(void);
void func_84133984(u8 arg0, u8 arg1);
void func_84133ACC(u8 arg0);
s32 func_84134018(u8 arg0);
u8 func_84134098(u8 arg0);
void func_84134170(u8 arg0);
void func_841341D8(void);
void func_8413425C(void);
void func_841343FC(void);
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
void func_8413E63C(u16 arg0, u16 arg1, u16 arg2, u16 arg3);
void func_8413E6B8(u8 arg0, u8 arg1, u8 arg2, u8 arg3);
void func_8413E728(u8 arg0);
void func_8413E7A8(u8 arg0);
void func_8413E8DC(void);
void func_8413EDCC(void);
void BattleUi_DrawTexturedBorder(s16 x, s16 y, u16 width, u16 height);
void func_8413F034(void);
void func_8413F060(s16 arg0, s16 arg1, u16 arg2, u16 arg3);
void func_8413F1F8(void);
void func_8413F224(s16 arg0, s16 arg1);
void func_8413F27C(void);
void func_8413F2A8(s16 arg0, s16 arg1);
void func_8413F300(void);
void func_8413F6C0(s16 arg0, s16 arg1, u16 arg3);
void func_8413F700(s16 arg0, s16 arg1);
void func_8413F73C(s16 arg0, s16 arg1);
void func_8413F778(s16 arg0, s16 arg1);
void func_8413F7B4(s16 arg0, s16 arg1);
void func_8413F7F0(s16 arg0, s16 arg1);
void func_8413F82C(void);
void func_8413F988(u16 arg0, u16 arg1);
void func_8413FA34(void);
void func_8413FA60(s16 arg0, s16 arg1);
void func_8413FAB8(void);
void func_8413FAE4(s16 arg0, s16 arg1);
void func_8413FB3C(s16 arg0, s16 arg1);
void func_8413FB80(s16 arg0, s16 arg1);
void func_8413FDB0(void *arg0);
void func_84140270(unk_3ADCA0 *arg0);
void func_841402FC(unk_3ADCA0 *arg0);
void func_84140474(unk_3ADCA0 *arg0);
void func_84140690(unk_3ADCA0 *arg0);
void func_84140B64(unk_3ADCA0 *arg0);
void func_84140C8C(unk_3ADCA0 *arg0);
void func_84140CFC(unk_3ADCA0 *arg0);
void func_84140D68(unk_3ADCA0 *arg0);
void func_84140F1C(unk_3ADCA0 *arg0);
void func_84140F98(unk_3ADCA0 *arg0);
void func_84141020(unk_3ADCA0 *arg0);
void func_841410A0(void *arg0);
void func_8414111C(unk_3ADCA0 *arg0);
void func_84141278(unk_3ADCA0 *arg0);
void func_84141538(unk_3ADCA0 *arg0);
void func_84141768(void *arg0);
void func_841420A4(unk_3ADCA0 *arg0);
void func_8414216C(unk_3ADCA0 *arg0);
void func_841427DC(unk_3ADCA0 *state);
void func_84142DCC(unk_3ADCA0 *arg0);
void func_84142E44(unk_3ADCA0 *arg0);
void func_84142EB0(unk_3ADCA0 *arg0);
void func_84142F0C(unk_3ADCA0 *arg0);
void func_841430D0(unk_3ADCA0 *arg0);
void func_8414327C(Unk8414327C *arg0);
void BattlePanel_DrawPartyLevelHpColumns(unk_3ADCA0 *state);
void BattlePanel_DrawSelectedLevelHpAndPp(unk_3ADCA0 *state);
void func_84143BF4(unk_3ADCA0 *arg0);
void func_84143CF0(unk_3ADCA0 *arg0);
void func_84143D8C(unk_3ADCA0 *arg0);
void BattleUi_DrawNameLabel(u16 x, u16 y, u8 kind, u16 id, char *name);
void func_84143FF4(unk_3ADCA0 *arg0);
void func_841440B4(unk_3ADCA0 *arg0);
void BattleUi_DrawNameRow(unk_3ADCA0 *row);
void func_84144A00(unk_3ADCA0 *arg0);
void func_84144A90(unk_3ADCA0 *arg0);
void func_84144B98(unk_3ADCA0 *arg0);
void func_84144BF4(unk_3ADCA0 *arg0);
void func_84144C88(unk_3ADCA0 *arg0);
void BattlePanel_DrawVerticalBorders(unk_3ADCA0 *state);
void BattlePanel_DrawColumnAndRowBorders(unk_3ADCA0 *state);
void BattlePanel_DrawGridBorders(unk_3ADCA0 *state);
void func_84145744(unk_3ADCA0 *arg0);
void func_841457C4(unk_3ADCA0 *arg0);
void func_84145B24(void);
void func_84145B2C(unk_3ADCA0 *arg0);
void func_8414640C(unk_3ADCA0 *arg0);
void func_84146450(unk_3ADCA0 *arg0);
void func_84146494(unk_3ADCA0 *arg0);
void func_841464D8(unk_3ADCA0 *arg0);
void func_84146504(unk_3ADCA0 *arg0, u8 arg1);
void func_84146540(unk_3ADCA0 *arg0);
void func_841465CC(unk_3ADCA0 *arg0);
void func_84146610(unk_3ADCA0 *arg0);
void func_841466B0(unk_3ADCA0 *arg0);
void func_84146704(unk_3ADCA0 *arg0);
void func_84146748(unk_3ADCA0 *arg0);
void func_841467D4(unk_3ADCA0 *arg0);
void func_84146808(unk_3ADCA0 *arg0);
void func_84146884(unk_3ADCA0 *arg0);
void func_841469BC(unk_3ADCA0 *arg0);
void func_84146A00(unk_3ADCA0 *arg0);
void func_84146A34(unk_3ADCA0 *arg0);
void func_84146A74(unk_3ADCA0 *arg0);
void func_84146AB8(unk_3ADCA0 *arg0);
void func_84146AD4(unk_3ADCA0 *arg0);
void func_84146AF0(unk_3ADCA0 *arg0);
void func_84146CF8(unk_3ADCA0 *arg0);
void func_84146D38(unk_3ADCA0 *arg0);
void func_84146D98(unk_3ADCA0 *arg0, u8 *arg1);
void func_8414760C(unk_3ADCA0 *arg0, s16 arg1, u8 arg2, s16 arg3);
void func_84147A9C(unk_3ADCA0 *arg0);
void func_84147B20(unk_3ADCA0 *arg0);
void func_84147BA4(unk_3ADCA0 *arg0);
void func_84147C9C(unk_3ADCA0 *arg0);
void func_84147E50(unk_3ADCA0 *arg0);
void func_84147FF4(unk_3ADCA0 *arg0);
void func_84148054(unk_3ADCA0 *arg0);
void func_841480C0(unk_3ADCA0 *arg0);
void func_84148128(unk_3ADCA0 *arg0);
void func_841481BC(void *arg0);
void func_84148410(void);
void func_84148610(void);
void func_84148680(void);
s32 func_841486B0(u8 arg0, u8 arg1);
void func_841487A8(u8 *arg0);
void func_84148A4C(u8 *arg0);
void func_84148AC8(u8 *arg0);
void func_84148B40(u8 *arg0);
u8 func_84148BB4(u8 arg0);
u8 * func_841493DC(void);
u8 func_841493E8(void);
void func_84149400(void);
u8 func_84149424(void);
void func_84149430(Fragment79DamageContext *arg0);
void MoveDamage_ComputeBase_fragment79(void *arg0);
void func_841496C0(Fragment79DamageContext *arg0);
void func_8414978C(Fragment79DamageContext *arg0);
void func_841497E8(Fragment79DamageContext *arg0);
void func_84149928(void *arg0);
void func_84149A50(Fragment79DamageContext *arg0);
void func_84149AC8(Fragment79DamageContext *arg0);
void func_84149C70(void *arg0);
void func_84149D0C(void *arg0);
u8 func_84149E58(unk_func_8414A180 *arg0);
s32 func_84149EC8(unk_func_8414A180 *arg0);
void func_84149EC8_padding(void);
u8 func_84149F30(unk_func_8414A180 *arg0);
void func_84149F74(unk_func_8414A180 *arg0);
void func_84149FB8(unk_func_8414A180 *arg0);
void func_8414A0C8(u8 *arg0);
void func_8414A144(u8 *arg0);
u8 func_8414A240(void);
u8 func_8414A24C(void);
u8 func_8414A264(void);
u8 func_8414A288(void);
u8 func_8414A294(void);
u8 func_8414A2A0(void);
u8 func_8414A2AC(void);
u8 func_8414A2B8(void);
u8 func_8414A2C4(void);
u8 func_8414A2D0(void);
void func_8414A2F0(u8 arg0, u8 arg1);
void func_8414A3E8(void);
void func_8414B73C(void);
s32 func_8414B7BC(u8 side);
s32 func_8414B878(u8 side);
s32 func_8414B958(u8 arg0);
void func_8414B9D0(void);
void func_8414BDA0(void);
void func_8414BEB0(void);
void func_8414BEE8(void);
u8 func_8414C3BC(void);
void func_8414C4AC(void);
s32 func_8414C7D4(u8 arg0);
s32 func_8414C858(u8 *arg0);
u8 *func_8414C98C(unk_D_8419D7C0 *record);
void func_8414CA00(s32 arg0, u8 arg1, u8 arg2);
void BattleEffects_PlanCalculatedRecovery(void *state, u8 side, u8 move);
void func_8414CB10(void *arg0, u8 arg1, u8 arg2);
void func_8414CB74(u8 *arg0, u8 arg1, u8 arg2);
void func_8414CD18(void *state, u8 side, u8 move);
void func_8414CDB8(u8 *arg0, u8 arg1, u8 arg2);
void BattleEffects_PlanSharedHP(void *state, u8 side);
void func_8414CEE0(s32 arg0, u8 arg1, u8 arg2);
void func_8414CF74(s32 arg0, u8 arg1, u8 arg2);
void func_8414D008(void *state, u8 side, u8 move);
s32 func_8414D680(u8 arg0, u8 arg1);
void BattleEffects_CopyOpposingMove(void *state);
void func_8414D9B8(void *state);
void func_8414DA70(void *state);
void func_8414DD94(void *state);
void BattleEffects_SetOpposingAmountFromHP(void *state);
void func_8414E2A8(u8 *arg0, u8 arg1, s32 arg2);
void BattleEffects_ClearInsufficientAmount(void *state);
void BattleEffects_DoubleConditionalScale(void *state);
void func_8414E760(s32 arg0);
void BattleEffects_DoubleScaleForIncomingAmount(void *state);
void BattleEffects_HalveAmountsForStatus(void *state);
void func_8414EE20(u8 *arg0, u8 arg1);
void func_8414EE88(unk_D_8419D7C0 *arg0);
void func_8414EFD0(unk_D_8419D7C0 *arg0);
void func_8414EFF0(unk_D_8419D7C0 *arg0);
void func_8414F260(void);
void func_8414F268(unk_D_8419D7C0 *arg0);
void func_8414F2F4(unk_D_8419D7C0 *arg0);
void func_8414F3FC(unk_D_8419D7C0 *arg0);
void func_8414F5F0(unk_D_8419D7C0 *arg0);
void func_8414F618(unk_D_8419D7C0 *arg0);
void func_8414F668(unk_D_8419D7C0 *arg0);
void func_8414F6D0(unk_D_8419D7C0 *arg0);
void func_8414F748(unk_D_8419D7C0 *arg0);
void func_8414F894(unk_D_8419D7C0 *arg0);
void func_8414F8B4(unk_D_8419D7C0 *arg0);
void func_8414F93C(unk_D_8419D7C0 *arg0);
void func_8414FA3C(unk_D_8419D7C0 *arg0);
void func_8414FB24(unk_D_8419D7C0 *arg0);
void BattlePlan_UpdateMoveAccuracy(u8 *plan, u8 side);
void BattlePlan_ScoreSleep(Frag79Entry *plan, u8 side, u8 chance);
void BattlePlan_ScorePoison(Frag79Entry *plan, u8 side, u8 move, u8 chance);
void BattlePlan_ScoreBurn(Frag79Entry *plan, u8 side, u8 move, u8 chance);
void BattlePlan_ScoreFreeze(Frag79Entry *plan, u8 side, u8 move, u8 chance);
void BattlePlan_ScoreParalysis(Frag79Entry *plan, u8 side, u8 move, u8 chance);
void BattlePlan_ScoreHaze(Frag79Entry *plan, u8 side);
void BattlePlan_AddRampageBonus(Frag79Entry *plan, u8 side);
void func_8415132C(Frag79Entry *arg0, u8 arg1);
s32 func_84151498(unk_func_84154C10 *arg0);
u8 BattlePlan_CountResistingMoveSlots(u8 side, u8 target_type);
void BattlePlan_AddConversionBonus(Frag79Entry *plan, u8 side);
void BattlePlan_AddFlinchBonus(u8 *plan, u8 side, u8 chance);
void func_8415178C(void *arg0, u8 arg1, u8 arg2);
void func_84151838(Frag79Entry *arg0, u8 arg1);
void func_841518D0(void *arg0, u8 arg1, u8 arg2);
void func_84151940(Frag79Entry *arg0, u8 arg1);
void func_84151A5C(Frag79Entry *arg0, u8 arg1);
void func_84151AF4(Frag79Entry *arg0, u8 arg1);
void func_84151CD8(Frag79Entry *arg0, u8 arg1);
void func_84151D3C(Frag79Entry *arg0, u8 arg1);
void func_84151DD4(Frag79Entry *arg0, u8 arg1);
void BattlePlan_AddMimicBonus(Frag79Entry *plan, u8 side);
void func_84151F20(Frag79Entry *arg0, u8 arg1);
void BattlePlan_AddLeechSeedBonus(Frag79Entry *plan, u8 side);
void func_84152088(Frag79Entry *arg0, u8 arg1);
void func_84152140(Frag79Entry *arg0, u8 arg1);
void func_8415220C(Frag79Entry *arg0, u8 arg1);
void func_84152308(Frag79Entry *arg0, u8 arg1);
void func_841523BC(Frag79Entry *arg0, u8 arg1);
void func_84152408(void *arg0, u8 arg1);
void BattlePlan_AddHealBellBonus(Frag79Entry *plan, u8 side);
void BattlePlan_AddStealableItemBonus(Frag79Entry *plan, u8 side);
void func_841526CC(Frag79Entry *arg0, u8 arg1);
void func_841528C4(Frag79Entry *arg0, u8 arg1);
void BattlePlan_ScoreCurse(Frag79Entry *plan, u8 side);
void func_84152C34(Frag79Entry *arg0, u8 arg1);
s32 BattlePlan_HasOnlyNormalOrFightingMoves(unk_func_84154C10 *state);
u8 BattlePlan_CountHitObstacles(u8 side);
void BattlePlan_AddHitObstacleBonus(Frag79Entry *plan, u8 side);
void BattlePlan_AddPerishSongBonus(Frag79Entry *plan, u8 side);
void BattlePlan_AddSandstormBonus(Frag79Entry *plan, u8 side);
void BattlePlan_ScoreEndure(Frag79Entry *plan, u8 side);
void func_84153304(s32 arg0, u8 arg1, u8 arg2);
void func_8415335C(Frag79Entry *arg0, u8 arg1);
void func_84153454(Frag79Entry *arg0, u8 arg1);
void BattlePlan_AddBatonPassBonus(Frag79Entry *plan, u8 side);
u8 func_84153718(u8 arg0);
void BattlePlan_AddConditionCountBonus(u8 *state, u8 side);
void BattlePlan_AddRainDanceBonus(u8 *plan, u8 side);
void BattlePlan_AddSunnyDayBonus(u8 *plan, u8 side);
s32 BattlePlan_HasUnfavorableStages(u8 *plan, u8 side);
void BattlePlan_AddPsychUpBonus(Frag79Entry *plan, u8 side);
void func_841548CC(u8 arg0);
void func_84154AD4(void);
unk_func_84154B0C *func_84154B0C(void);
u8 func_84154B18(void);
void func_84154DF8(unk_func_84154C10 *arg0, u8 arg1, u8 arg2);
void BattleState_PushSnapshot(void);
void func_84155A1C(void);
void BattleMoveState_RecordMoveAgainstSlot(u8 side, u8 selected, u8 opposing, u8 move);
void BattleMoveState_ApplySelectedMoveEffects(u8 side, u8 move);
u8 func_84155D5C(u8 arg0, u8 arg1, u8 arg2);
void BattleMoveState_RefreshSelectedMoves(u8 side);
void BattleMoveState_CopyPartyStatToRecord(u8 side, u8 slot, u8 stat);
void func_84156510(void);
u8 * func_8415655C(u8 arg0);
void func_8415680C(void);
void func_84156814(void);
void func_84156820(void);
void func_84156820_padding(void);
void func_84156820_padding2(void);
s32 func_84156860(void);
s32 func_84156868(void);
void func_84156870(void);
void func_84156870_padding(void);
void func_84156880(void);
void BattleAnim_EffectTertiaryOwnerBonePosition();
void BattleAnim_EffectSecondaryOwnerBonePosition(s32 arg0);
f32 BattleAnim_EffectTertiaryOwnerModelScale(void);
f32 BattleAnim_EffectSecondaryOwnerModelScale(void);
f32 func_84156940(void);
void func_84156960(void);
void func_84156980(s32 arg0);
f32 func_841569A0(void);
void func_841569C0(s32 arg0);
void BattleAnim_CalcVectorAtToDm(f32* arg0, f32* arg1, f32* arg2, f32* arg3, f32* arg4, f32* arg5);
void BattleAnim_CalcVectorAtToDm2(f32* arg0, f32* arg1, f32* arg2, f32* arg3, f32* arg4, f32* arg5);
void BattleAnim_ResetSharedEffectMatrix(void);
void BattleAnim_StartEffect34TerrainGrid_Init(void);
void func_84156C40(void);
void func_84156C60(void);
void func_84156CB4(void);
s32 func_84156CBC(void);
void func_84156CC4(void);
void BattleAnim_StartEffect19Radial20_EmitVariantD(void);
void func_84156E58(void);
s32 func_84156E8C(void);
void func_84156EFC(void);
void func_84156F50(void);
void func_84156FC8(void);
void func_84156FE8(void);
void func_8415703C(void);
void func_841570B4(void);
void func_841570D4(void);
void BattleAnim_StartEffect7TexturedRibbonSheet_Emit(void);
void BattleAnim_StartEffect7TexturedRibbonSheet_Init(void);
s32 BattleAnim_StartEffect7TexturedRibbonSheet_Update(void);
void BattleAnim_StartEffect7TexturedRibbonSheet_Draw(void);
void BattleAnim_StartEffect33Radial20_Emit(void);
void BattleAnim_StartEffect33Radial20_Init(void);
s32 BattleAnim_StartEffect33Radial20_Update(void);
void BattleAnim_StartEffect33Radial20_Draw(void);
void BattleAnim_EndEffect32Radial20_Init(void);
void func_841576CC(void);
void BattleAnim_EndEffect32Radial20_Draw(void);
void BattleAnim_EndEffect33Radial20_Init(void);
void func_841577B8(void);
void BattleAnim_EndEffect33Radial20_Draw(void);
void BattleAnim_StartEffect98Radial20_EmitVariantD(void);
void BattleAnim_StartEffect98Radial20_Init(void);
s32 BattleAnim_StartEffect98Radial20_Update(void);
void BattleAnim_StartEffect98Radial20_Draw(void);
void BattleAnim_StartEffect11Trail50Alt_Init(void);
s32 BattleAnim_StartEffect11Trail50Alt_Update(void);
void func_84157C58(void);
void BattleAnim_StartEffect57Trail50_Init(void);
s32 BattleAnim_StartEffect57Trail50_Update(void);
void func_84157E58(void);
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
s32 func_841580C8(void);
void BattleAnim_StartEffect45FourStreamTrail_Draw(void);
void BattleAnim_StartEffect62OwnerLinkedFourStream_Init(void);
s32 BattleAnim_StartEffect62OwnerLinkedFourStream_Update(void);
void BattleAnim_StartEffect62OwnerLinkedFourStream_Draw(void);
void BattleAnim_StartEffect67OwnerAnchoredFourStream_Init(void);
s32 BattleAnim_StartEffect67OwnerAnchoredFourStream_Update(void);
void BattleAnim_StartEffect67OwnerAnchoredFourStream_Draw(void);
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
void BattleAnim_StartEffect39CombinedTrail_EmitDoubleTexture(void);
void BattleAnim_StartEffect39CombinedTrail_EmitSixSlot(void);
void BattleAnim_StartEffect39CombinedTrail_Init(void);
void BattleAnim_StartEffect39CombinedTrail_Update(void);
void BattleAnim_StartEffect39CombinedTrail_Draw(void);
void BattleAnim_BuildTerrainCameraBounds(void *output);
s32 func_8415A364(void);
void BattleAnim_SetTerrainGridPointValue(u8 value);
void BattleAnim_UpdateTerrainGrid(void);
Gfx * func_8415ADE0(Gfx *gfx);
void Strip400_Initialize(f32 x, f32 y, f32 z, f32 scale, u8 r, u8 g, u8 b, u8 er, u8 eg, u8 eb);
f32 func_8415BCD8(void);
s32 Strip400_Update(s32 alternate_anchor);
Gfx * Strip400_Draw(Gfx *display_list);
void func_8415C530(void);
void Radial20_StartStraight(f32 x, f32 y, f32 z, f32 vx, f32 vy, f32 vz, s16 type, u8 r, u8 g, u8 b, u8 alpha, f32 field_18, f32 scale, f32 field_14, s16 duration);
void Radial20_RotateVertexOffset(f32 arg0, f32 *arg1, f32 *arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6);
void Radial20_UpdateNodes(Radial20 *state);
s32 func_8415DAE4(void);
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
s32 func_84165C2C(void);
void TrailEffectPool_Init(void);
void func_8416654C(f32 arg0, f32 *arg1, f32 arg2);
void func_841665D4(Trail50Effect *arg0);
s32 TrailEffectPool_IsComplete(void);
void DoubleTextureTrail_InitPool(void);
void DoubleTextureTrail_RotateVertexOffset(f32 arg0, f32 *arg1, f32 arg2);
s32 DoubleTextureTrail_UpdateAll(void);
Gfx* DoubleTextureTrail_DrawAll(Gfx* gfx);
void BattleAnim_SixSlotTrail_ResetPool(void);
void BattleAnim_SixSlotTrail_ComputeRotatedOffset(f32 arg0, f32* arg1, f32* arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6);
s32 BattleAnim_SixSlotTrail_UpdateAll(void);
Gfx * BattleAnim_SixSlotTrail_DrawSegments(Gfx *arg0, Func84169214State *arg1);
void func_84169B80(void);
s16 AuxiliaryEffect_Alloc(void);
void AuxiliaryEffect_Update(s16 arg0);
Gfx* AuxiliaryEffect_DrawOne(Gfx* gfx, AuxiliaryEffectNode* node, Mtx* billboard_matrix);
void func_8416A140(void);
void func_8416A140_padding(void);
void * func_8416A150(void *arg0);
void func_8416A160(void);


s16 func_841005E0(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4);
void func_84102E84(u16 arg0, Particle *arg1);
void func_841031F4(Particle *record, unk_Particle_10 *arg1, S1_unk_D_86002F34_00C *matrix);
void func_841032F0(Particle *record, S1_unk_D_86002F34_00C *matrix);
void func_84103394(S1_unk_D_86002F34_00C *arg0);
void func_84103478(S1_unk_D_86002F34_00C *arg0);
void func_841035DC(s16 arg0);
void func_84103640(s32 arg0, s16 arg1);
void func_84103694(s32 arg0, s16 arg1);
void func_8410383C(MtxF* arg0, s16 arg1, s16 arg2, s16 arg3, f32 arg4);
void func_841038F4(MtxF* arg0, s16 arg1, s16 arg2, s16 arg3, f32 arg4);
void func_841039AC(s16 arg0, s16 arg1, s16 arg2, f32 arg3);
void func_841039F4(s16 arg0, s16 arg1, s16 arg2, f32 arg3);
void func_84103A3C(MtxF* arg0, Vec3f arg1, Vec3s arg2, f32 arg3);
void func_84103BCC(MtxF* arg0, Vec3f arg1, Vec3s arg2, f32 arg3);
void func_84103D2C(MtxF* arg0, Vec3f arg1, Vec3s arg2, f32 arg3, f32 arg4);
void ParticleGfx_BuildBillboardMatrix(MtxF* arg0, MtxF* arg1, Vec3f arg2, f32 arg3);
void ParticleGfx_BuildBillboardMatrixYScaled(MtxF* arg0, MtxF* arg1, Vec3f arg2, f32 arg3);
void ParticleGfx_BuildBillboardRotatedMatrix(MtxF* arg0, MtxF* arg1, Vec3f arg2, f32 arg3, s16 arg4);
void ParticleGfx_BuildBillboardRotatedMatrixYScaled(MtxF* arg0, MtxF* arg1, Vec3f arg2, f32 arg3, s16 arg4);
void func_84104270(MtxF* arg0, Vec3f arg1, Vec3f arg2, s16 arg3, f32 arg4);
void func_841043AC(Vec3f arg0, Vec3s arg1, f32 arg2);
void func_84104428(Vec3f arg0, Vec3s arg1, f32 arg2);
void ParticleGfx_PushTransformMatrixXYScaled(Vec3f arg0, Vec3s arg1, f32 arg2, f32 arg3);
void func_84104528(S1_unk_D_86002F34_00C *arg0, Vec3f arg1, f32 arg2);
void func_84104590(S1_unk_D_86002F34_00C *arg0, Vec3f arg1, f32 arg2, s16 arg3);
void func_84104600(S1_unk_D_86002F34_00C *arg0, Vec3f arg1, f32 arg2);
void func_84104668(S1_unk_D_86002F34_00C *arg0, Vec3f arg1, f32 arg2, s16 arg3);
void func_841048E0(S1_unk_D_86002F58_004_000 *arg0, s16 arg1);
Gfx * func_84104FB8(Gfx *gfx, s32 frame);
s32 func_841051D8(u16 arg0, u16 arg1);
void func_84105250(u16 *arg0, u16 arg1);
void func_84105630(S1_unk_D_86002F34_00C *arg0, s32 arg1);
s32 func_8410580C(s32 arg0, S1_unk_D_86002F34_00C *arg1, s32 arg2);
void BattleAnim_GetPointAlongCameraRay(Vec3f *arg0, f32 arg1);
void func_84105E20(unk_D_84190150 *arg0);
void func_841072BC(unk_D_84190150 *arg0, s32 mode, s32 updateFlag);
void func_8410890C(s32 arg0, ActivePokemon *arg1);
void func_84108940(Vec3f *arg0, s32 arg1);
void func_84109118(s32 arg0);
void func_84109394(void);
void func_841093E8(void);
void func_84109848(Vec3f *arg0);
void func_84109884(Vec3f *arg0);
void func_841098FC(Vec3f *arg0);
void func_84109B1C(Vec3f *arg0);
u8 * func_84109B88(Vec3f position, u8 kind);
void func_84109BA4(u8 *particle, Vec3f position);
s32 func_8410A2C8(u16 arg0);
void func_8410A4EC(f32 arg0);
void Audio_SetChannelGroupCounts(u8 arg0, u8 arg1, u8 arg2, u8 arg3);
void func_8410A524(s32 arg0, s32 arg1, s32 (*arg2)(s32, s32));
void func_8410A5BC(s32 arg0, s32 arg1, s32 arg2);
void func_8410AE50(BattleCameraController *arg0, s16 a1, s16 a2, s16 a3, s16 a4);
void func_8410AE8C(S1_unk_D_86002F34_00C *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4);
void func_8410B104(void);
void func_8410B35C(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, s16 arg2);
void func_8410B420(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, s32 arg2);
void func_8410B578(f32 arg0);
void func_8410B884(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, BattleCameraController *arg2, s16 arg3);
void func_8410B8FC(Vec3f *arg0, Vec3f *arg1, s16 arg2);
void func_8410B974(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, s16 arg2, s32 arg3, s32 arg4);
void func_8410BDA0(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void func_8410C720(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, f32 arg2, f32 arg3, f32 arg4, s32 arg5);
void func_8410C934(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, s32 arg2);
void func_8410CAE4(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, s32 arg2);
void func_8410CC90(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, s16 arg2);
void func_8410DFC4(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void func_8410E73C(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void func_8410E878(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void func_8410EA58(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, s32 arg2);
f32 func_8410EB50(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void func_8410ED98(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, s32 arg2);
void BattleAnim_UpdateCameraWave(S1_unk_D_86002F34_00C *arg0, s32 arg1);
void func_84111248(void);
void func_841112C8(void);
void func_84111348(ActivePokemon *arg0, s32 arg1);
void BattleAnim_SelectCameraPreset(BattleCameraController *arg0, u16 arg1);
s32 func_84111C8C(ActivePokemon *arg0);
s32 func_84111CF8(ActivePokemon *arg0);
void func_84111D64(ActivePokemon *arg0, s32 arg1);
void func_84111FEC(ActivePokemon *arg0);
void func_84112158(ActivePokemon *arg0, s32 arg1);
void BattleAnim_SetAnimationAndFrame(ActivePokemon *arg0, s32 animation, s32 event, s32 frame);
void func_84112218(ActivePokemon *arg0, s32 arg1, s32 arg2);
void func_84112564(ActivePokemon *arg0);
void func_84112580(ActivePokemon *arg0);
void func_841125A4(ActivePokemon *arg0);
void func_841125F4(ActivePokemon *arg0, s32 arg1);
void BattleAnim_RefreshSpeciesModel(ActivePokemon *arg0);
void func_84112E40(ActivePokemon *arg0);
void func_84112FFC(ActivePokemon *arg0, unk_D_84193DF8 *arg1);
void func_84113004(ActivePokemon *arg0, unk_D_84193E38 *arg1);
void func_8411300C(ActivePokemon *arg0, unk_D_84193E98 *arg1);
s32 func_841133EC(ActivePokemon *arg0);
void func_84113560(s32 arg0);
void BattleAnim_LoadCameraTrackResource(u8 arg0);
void BattleAnim_ApplyAnimationRecord(ActivePokemon *arg0, s32 index);
void BattleAnim_UpdateTimedFinishPhase(ActivePokemon *arg0);
void BattleAnim_UpdateAscentPhase(ActivePokemon *arg0);
void func_841157D8(ActivePokemon *arg0);
void func_84115A24(ActivePokemon *arg0);
void func_84116248(ActivePokemon *arg0);
void func_84116B40(ActivePokemon *arg0, s16 arg1);
void func_84117C18(ActivePokemon *arg0);
void func_8411C1D4(ActivePokemon *arg0, BattleCameraController *arg1, s32 arg2);
void func_8411C7B8(ActivePokemon *arg0, BattleCameraController *arg1, s32 arg2);
void func_8411DA2C(ActivePokemon *arg0);
s32 func_8411DC80(u16 arg0, u16 *arg1, s32 arg2);
void func_8411DCCC(ActivePokemon *arg0, Vec3f *arg1);
void func_8411E0A4(ActivePokemon *arg0, Vec3f *arg1, BattleCameraController *arg2);
s32 func_8411E140(ActivePokemon *arg0);
ActivePokemon *func_8411E164(ActivePokemon *arg0);
s32 func_8411E1D4(ActivePokemon *arg0);
s32 func_8411E1F8(ActivePokemon *arg0);
ActivePokemon *func_8411E188(s8 arg0);
f32 func_8411E1B4(ActivePokemon *arg0);
f32 func_8411E1BC(ActivePokemon *arg0);
f32 func_8411E1CC(ActivePokemon *arg0);
s32 func_8411E21C(ActivePokemon *arg0);
s32 func_8411E224(ActivePokemon *arg0);
s32 func_8411E22C(ActivePokemon *arg0);
s32 func_8411E238(ActivePokemon *arg0);
u8 func_8411E244(ActivePokemon *arg0, s32 arg1);
u8 func_8411E358(ActivePokemon *arg0, s32 arg1);
u8 func_8411E46C(ActivePokemon *arg0, s32 arg1);
u8 func_8411E580(ActivePokemon *arg0, s32 arg1);
u8 func_8411ED40(ActivePokemon *arg0, s32 arg1);
u32 func_8411EE54(ActivePokemon *arg0);
s32 func_8411EE5C(ActivePokemon *arg0);
s32 func_8411EE64(ActivePokemon *arg0);
s32 func_8411EE6C(ActivePokemon *arg0);
void func_8411EE74(ActivePokemon *arg0);
void func_8411EF08(ActivePokemon *arg0);
void func_8411EF18(ActivePokemon *arg0);
void func_8411EF20(ActivePokemon *arg0);
void func_8411EF2C(ActivePokemon *arg0);
s32 func_8411EF5C(ActivePokemon *arg0);
GfxImage *func_8411EF64(ActivePokemon *arg0);
f32 func_8411EF90(ActivePokemon *arg0);
void func_8411EFE4(ActivePokemon *arg0);
void func_8411F1AC(ActivePokemon *arg0, f32 *arg1);
void func_8411F400(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void func_8411F4F4(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void func_8411F558(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void func_8411F5F4(S1_unk_D_86002F34_00C *arg0, S1_unk_D_86002F34_00C *arg1);
ActivePokemon *func_8411F750(s32 arg0);
s32 BattleAnim_StepToS16(s16* arg0, s16 arg1, s16 arg2);
void BattleAnim_Vec3fSetPolarXZ(Vec3f *arg0, f32 arg1, s16 arg2);
void BattleAnim_InitSwayOffset(ActivePokemon *arg0, f32 arg1, s16 arg2);
void func_841204BC(ActivePokemon *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4);
void func_8412060C(ActivePokemon *arg0);
void func_84120BB4(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void func_84120C20(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void func_84120CA4(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void func_84120D34(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void func_841203B4(f32 *arg0, f32 arg1, f32 arg2);
void func_84120E14(ActivePokemon *arg0);
void func_84120F5C(ActivePokemon *arg0, s16 step);
s32 func_841211CC(ActivePokemon *arg0, s16 arg1, s16 arg2);
void func_84124360(s32 *arg0, u8 arg1, u8 arg2);
void func_84124604(u8 arg0, u8 arg1);
void func_841246AC(u8 arg0, u8 arg1);
void func_84124798(u8 arg0);
void func_84124DEC(u8 arg0);
void func_84124E44(u8 arg0);
s32 func_84124EFC(u8 arg0, u8 *arg1);
s32 func_841251CC(u8 arg0);
void Battle_LoadMoveCommandStream(u8 move_id);
void func_84125424(u8 arg0);
void func_84125508(u16 *arg0, u16 arg1, u8 arg2);
void func_84125650(BattleMonRuntime *arg0, u8 arg1);
void func_84125734(u8 arg0);
s32 func_84125778(u8 arg0);
s32 func_84125B88(u8 arg0, u8 arg1, u8 arg2);
s32 func_84126064(u8 arg0);
s32 func_84126260(u8 arg0);
s32 func_841262C4(u8 arg0);
s32 func_84126320(u8 arg0);
s32 func_84126390(u8 arg0, u8 arg1);
s32 func_84126440(u8 arg0);
s32 func_8412676C(u8 arg0, u8 arg1);
s32 func_841267B4(u8 arg0, u8 arg1);
u16 func_84126804(u8 arg0, u16 arg1);
u16 func_84126850(u8 arg0, u16 arg1);
void func_8412693C(u8 arg0);
void func_84126994(u8 arg0);
void func_84126BA8(u8 arg0);
void func_84126BFC(u8 arg0);
void func_84126C3C(u8 arg0);
void func_84126FA0(u8 arg0);
void func_841270D8(u8 arg0, u8 arg1);
void func_84128B30(void);
s32 func_84129C8C(u8 arg0);
s32 func_8412A23C(u8 arg0,u8 arg1);
void func_84130EA8(void);
void Battle_RunSideCommandSequence(u8 arg0);
void Battle_InitializeActivePokemon(u8 arg0, u8 arg1);
void func_84131AB8(u8 arg0);
void func_84131EAC(u8 arg0);
u8 BattleMove_GetCurrentPriority(u8 side);
void Battle_QueueHpLossFeedback(u8 side);
void Battle_QueueSwitchInHpMessage(u8 arg0, s32 arg1, s32 arg2);
void func_84133924(u8 arg0);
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
void func_8413E410(u8 arg0);
s32 func_8413E490(u8 arg0);
void func_8413E514(void);
void ParticleGfx_SetPrimColor_fragment79(u8 r, u8 g, u8 b, u8 a);
s32 func_8413E840(f32 arg0);
s32 func_8413E890(f32 arg0);
void func_8413EC88(s16 arg0, s16 arg1, u16 arg2, u16 arg3, void *arg4);
void func_8413ED28(s16 arg0, s16 arg1, u16 arg2, u16 arg3);
void func_8413F12C(s16 arg0, s16 arg1, u16 arg2, u16 arg3);
void func_8413F32C(s16 arg0, s16 arg1, u8 arg2);
void func_8413F390(s16 arg0, s16 arg1, s16 arg2, u16 arg3);
void func_8413F498(s16 arg0, s16 arg1, s16 arg2, u16 arg3);
void func_8413F5A8(s16 arg0, s16 arg1, u16 arg2, u16 arg3);
void func_8413F5F4(s16 arg0, s16 arg1, s32 arg2);
void func_8413F640(s16 arg0, s16 arg1, s32 arg2);
void func_8413F858(s16 arg0, s16 arg1, u16 arg2, u16 arg3);
void func_8413FBC4(s16 arg0, s16 arg1, u8 arg2);
u8 func_8413FD04(u8 arg0, u8 arg1, u8 arg2);
void func_84140718(unk_3ADCA0 *arg0);
void func_84141D1C(unk_3ADCA0 *state);
void func_84141F20(unk_3ADCA0 *arg0);
void func_84142B78(void *arg0);
void BattlePanel_DrawPartyLevelHpGrid(unk_3ADCA0 *state);
void func_84143E64(u16 arg0, u16 arg1, s32 arg2, u16 arg3, s32 arg4);
void func_84144118(unk_3ADCA0 *arg0);
void func_84144514(unk_3ADCA0 *arg0);
void func_84144634(unk_3ADCA0 *state);
u8 * func_841460C0(u8 arg0, u8 arg1, u8 arg2);
void func_84146B0C(unk_3ADCA0 *arg0, s32 arg1);
void BattleUi_UpdateElementColor(unk_3ADCA0 *element, s32 palette_index);
void func_84146F24(unk_3ADCA0 *arg0, s32 arg1, u8 arg2);
void func_84147008(unk_3ADCA0 *arg0, u8 arg1);
void func_841470C4(unk_3ADCA0 *arg0, u8 arg1, u32 arg2);
void func_84147228(u8 arg0, u8 arg1, u8 arg2, u8 arg3, s32 arg4);
void func_84147270(unk_3ADCA0 *arg0, u8 arg1, s16 arg2);
void func_841474B4(unk_3ADCA0 *arg0, s16 arg1, s16 arg2, u8 arg3, s16 arg4);
void func_841476E0(unk_3ADCA0 *arg0, s16 arg1, u8 arg2, u8 arg3, s32 arg4);
void func_8414782C(unk_3ADCA0 *arg0, s16 arg1, f32 arg2);
void func_84147968(unk_3ADCA0 *arg0, s16 arg1);
void func_84147A04(unk_3ADCA0 *arg0, s16 arg1);
u8 func_84148470(u8 arg0);
s32 func_84148494(u8 arg0, u8 arg1, u8 arg2);
s32 func_841484CC(u8 arg0, u8 arg1, u8 arg2, u8 arg3);
u16 func_84148520(u16 arg0, u16 arg1, u8 arg2);
u16 func_84148560(u16 arg0, u16 arg1, u8 arg2);
void func_841485A4(u8 *arg0, u16 arg1, u16 arg2);
void func_84148650(u8 arg0);
void func_84148D54(u8 arg0);
void func_84149294(u8 arg0);
void func_84149D54(Fragment79DamageContext *arg0, u8 arg1, u8 arg2);
u8 func_8414A270(u8 arg0);
void func_8414A440(unk_D_8419D7C0 *arg0, u8 arg1, u8 arg2);
void func_8414A4E4(unk_D_8419D7C0 *arg0, u8 arg1, u8 arg2, u8 arg3);
void func_8414A59C(unk_D_8419D7C0 *recp, u8 side);
void func_8414B574(void);
s32 func_8414BF10(u8 arg0, u8 arg1);
s32 func_8414BF94(u8 side, u8 slot);
s32 func_8414C048(u8 arg0, u8 arg1, u8 arg2);
void func_8414C18C(void);
s32 func_8414C924(u8 arg0, u8 arg1);
unk_D_8419D7C0 *func_8414C960(u8 arg0);
void func_8414C9AC(u8 *arg0, u8 arg1);
void func_8414D720(Frag79Entry *arg0, u8 arg1);
void BattleEffects_AddMoveTypeResponse(Frag79Eval *view, u8 side);
void func_8414DC58(s32 arg0, u8 arg1);
void func_8414E880(s32 arg0);
void func_8414EA4C(s32 arg0);
void BattleEffects_ApplyOpposingByteWeight(s32 state);
void func_8414EC18(s32 arg0);
void func_8414F444(unk_D_8419D7C0 *arg0, u8 arg1);
void func_8414F4A0(unk_D_8419D7C0 *arg0, s32 arg1);
void BattlePlan_ApplyPursuitMultiplier(u8 *state, u8 side);
void BattlePlan_ScoreStatIncrease(Frag79Entry *plan, u8 side, u8 move, u8 chance, u8 stage, u8 gain);
void BattlePlan_ScoreStatReduction(u8 *plan, u8 side, u8 move, u8 chance, u8 stage, u8 drop);
s32 func_84151420(unk_func_84154C10 *arg0, u8 arg1);
void func_84151B8C(s32 arg0, u8 arg1, u8 arg2);
void func_84152AC0(Frag79Entry *arg0, u8 arg1);
void func_84154820(u8 arg0, u8 arg1);
void func_84154948(u8 arg0);
u8 func_84154B24(void);
unk_D_8419E780 *func_84154B30(u8 arg0);
unk_func_84154C10 *func_84154B64(u8 arg0);
s32 func_84154B9C(u8 arg0, u16 arg1);
void func_84154C10(unk_func_84154C10 *arg0, u8 arg1);
void func_841551D4(unk_func_84154C10 *arg0, u8 arg1, u8 arg2);
void func_8415541C(unk_func_8415541C *arg0, u8 arg1, u8 arg2);
void func_841554B4(unk_func_8415541C *arg0, u8 arg1, u8 arg2);
s32 func_84155544(unk_func_84154C10 *arg0, u8 arg1);
s32 BattleRecord_HasPoweredMoveOfType(unk_func_84154C10 *record, u8 type);
s32 BattleRecord_HasMove(unk_func_84154C10 *record, u8 move);
s32 func_841556C4(unk_func_84154C10 *arg0, u8 arg1);
void func_841557B0(void);
void BattleMoveState_RefreshSelectedStats(u8 side);
void BattleMoveState_CopySelectedMoves(u8 side);
void BattleMoveState_UpdateMoveSlot(u8 side, u8 slot);
u8 BattleMoveState_FindStrongestMove(u8 side, u8 category);
void func_84155F28(u8 arg0, u8 arg1);
void func_84156464(u8 arg0);
void func_841566D0(u8 arg0, u8 arg1, u8 arg2);
void func_84156730(u8 arg0, u8 arg1);
s32 func_84156774(u8 arg0, u8 arg1);
void func_841567B8(u8 arg0, u8 arg1);
void BattleAnim_EffectSecondaryOwnerAnchorPosition(f32 *position);
f32 BattleAnim_SampleTerrainHeightAndSlope(f32 x, f32 z, f32 *slope);
void BattleAnim_InitializeTerrainGrid(s32 orientation, s16 warmup, s32 duration);
void PhaseGrid16_AddRipple(s16 origin_column, s16 origin_row);
void PhaseGrid16_RecomputeNormal(s32 row, s32 column);
void FlatGrid16_RecomputeNormal(s32 row, s32 column);
Gfx* func_84163380(Gfx* arg0, Vec3f* arg1, Vec3f* arg2, Vec3f* arg3, f32 arg4, u8 arg5, u8 arg6, u8 arg7, u8 arg8);
void FourStreamTrail_Start(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, u8 arg6, u8 arg7, u8 arg8, u8 arg9, f32 argA, f32 argB, f32 argC, s16 argD);
void OwnerLinkedFourStream_Start(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, u8 arg6, u8 arg7, u8 arg8, u8 arg9, f32 arg10, f32 arg11, f32 arg12, s16 arg13);
void OwnerAnchoredFourStream_Start(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, u8 arg6, u8 arg7, u8 arg8, u8 arg9, f32 argA, f32 argB, f32 argC, s16 argD);
void TrailEffectPool_Start(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, u8 arg6, u8 arg7, u8 arg8, u8 arg9, f32 argA, f32 argB, f32 argC, s16 argD);
void AuxiliaryEffect_Spawn(s16 arg0, f32 arg1, f32 arg2, f32 arg3, s16 arg4, f32 arg5);
Gfx* AuxiliaryEffect_Draw(s16 slot, Gfx* gfx);


extern s32 D_8416A210;
extern ScriptCommand D_8416A218[];
extern u16 D_8418393C[];
extern u16 D_84183BDC[6];
extern void (*D_84184148)(S1_unk_D_86002F34_00C *, ActivePokemon *);
extern u8 *D_84187530;
extern u8 D_84190410;
extern u8 D_84190411;
extern S1_unk_D_86002F34_00C D_84190428;
extern S1_unk_D_86002F34_00C D_84190230;
extern S1_unk_D_86002F34_00C D_84190320;
extern SceneLoadContext *D_84190518;
extern SceneLoadContext *D_8419051C;
extern S1_unk_D_86002F34_00C D_841910E0;
extern BattleCameraController *D_841911E0;
extern BattleCameraController *D_841911E8;
extern s32 D_841911EC;
extern u8 D_841911F8;
extern u8 D_841911FA;
extern u8 D_84193DDC;
extern u8 D_841951BC;
extern u8 D_841951BD;
extern s8 D_841951C1;
extern s8 D_841951C2;
extern u8 D_841951C3;
extern u8 D_841951D2;
extern u8 D_841951E4;
extern u8 D_841951E5;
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

/* Animation cue record. Each side has 280 of them in D_84191210, indexed by moveId - 1 and then by
   fixed cues such as 254 (size = 0x14). */
struct unk_D_84191210 {
    /* 0x00 */ u8 unk_00; // resource animation index, passed to func_84111D64
    /* 0x01 */ s8 unk_01; // passed to func_84111E50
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

/* Per-side record read from ROM into D_84193E98 by func_84113014 (size = 0x20). unk_12, when not 0x200, is the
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
extern unk_D_84193E98 D_84193E98[];

/* Per-side species record read from ROM into D_84193E38 by func_84113014 (size = 0x30). */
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
extern unk_D_84193E38 D_84193E38[];

/* Per-side species record copied from ROM into D_84193DF8 by func_84113014 (size = 0x20). */
struct unk_D_84193DF8 {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ u8 unk_14[0xC];
}; // size = 0x20
extern unk_D_84193DF8 D_84193DF8[];

/* Entry of the 16-entry per-side species record copied from ROM into D_84193ED8 by func_84113014
   (record size = 0x50). */
struct unk_D_84193ED8 {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04;
}; // size = 0x05
extern unk_D_84193ED8 D_84193ED8[][16];

/* Per-side 3D battle scene actor allocated via main_pool_alloc(0x7F8) into
   D_84191200[0..1] (D_84191208 = side 0, D_8419120C = side 1, D_84190194 = active
   effect owner). Holds the Pokémon model, afterimages, Poké Ball display object, and
   motion/animation state; battle mechanics live in BattleTeam/BattleMonRuntime. */
struct ActivePokemon {
    /* 0x000 */ S1_unk_D_86002F58_004_000 displayObject;
    /* 0x168 */ S1_unk_D_86002F58_004_000 unk_168;
    /* 0x2D0 */ u8 unk_2D0[0x4];
    /* 0x2D4 */ unk_D_84191210 *unk_2D4;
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
    /* 0x618 */ u8 unk_618;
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
    /* 0x664 */ unk_D_84193E38 *unk_664;
    /* 0x668 */ unk_D_84193E98 *unk_668;
    /* 0x66C */ BattleMonRuntime *unk_66C;
    /* 0x670 */ BattleTeam *unk_670;
    /* 0x674 */ BattleMon *unk_674;
    /* 0x678 */ unk_D_84193DF8 *unk_678;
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

extern ActivePokemon *D_84191200[];
extern ThumbnailState *D_84193F80[2];
extern ThumbnailState *D_84193F88;
extern ThumbnailState *D_84193F8C;
extern unk_D_84193FA0 *D_84193FA0;
extern ActivePokemon *D_84190194;
extern ActivePokemon *D_8419019C;
extern ActivePokemon *D_84190198;
extern ActivePokemon *D_84191208;
extern ActivePokemon *D_8419120C;

/* Battle scene state allocated via main_pool_alloc(0x94) into D_84193FA0. */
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
   into D_84193F80[0..1] / D_84193F88 / D_84193F8C (//@src/fragments/battle_engine/fragment79_38EBD0.c). */
struct ThumbnailState {
    /* 0x000 */ S1_unk_D_86002F58_004_000 displayObject;
    /* 0x168 */ S1_unk_D_86002F34_00C *camera;
    /* 0x16C */ u8 unk_16C[0x30];
}; // size = 0x19C

/* Accessed through D_84187330 in fragment battle_engine; fields are the offsets those accesses use. */
typedef struct unk_D_84187330 {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ char unk_0A[0x2];
    /* 0x0C */ void *unk_0C;
} unk_D_84187330;
extern unk_D_84187330 *D_84187330;

extern BattleSnapshot *D_84193DD0;
extern u8 *D_8418CA20[];
extern BattleCameraController *D_841911E4;
/* Trail pool zeroed with 0x5C90 bytes in fragment79_3C60B0.c. */
extern Trail50Effect D_8419F070[];
/* Pointer table indexed as words in fragment79_3BFC40.c/393CA0.c. */
/* 32x32 GfxImage handles from GfxImage_Allocate (depth buffers attached in
   fragment79_379E90.c). */
extern GfxImage *D_84190414;
extern GfxImage *D_84190418;
extern unk_D_84190218 D_84190218;
/* Anchor-position table with 0xC-byte entries (three f32 offsets), read as
   ((f32 (*)[3])D_8418C958)[idx] in fragment79_373F70.c. */
extern Vec3f D_8418C958[];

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
    /* 0x0D */ u8 unk_0D;
    /* 0x0E */ u8 unk_0E;
    /* 0x0F */ u8 unk_0F;
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ u8 unk_11;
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
    /* 0x48 */ u16 turnStartHp;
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
/* Recorded battle: the RNG seed and one choice nibble per side for each turn. */
typedef struct unk_BattleContext_9D8 {
    /* 0x00 */ u32 unk_00; // osGetCount() at battle start, passed to Battle_SeedRandomByteBuffer
    /* 0x04 */ u8 unk_04[0x67]; // per turn; high nibble side 0, low nibble side 1
    /* 0x6B */ u8 unk_6B; // sBattleTurnNumber at the end of the recording
} unk_BattleContext_9D8; // size = 0x6C

/* AI weights of one side, copied to BattleTeam (func_8414A3A0 returns them). */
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

unk_BattleTeam_49C *func_8414A3A0(u8 arg0);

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
    /* 0x00B */ u8 unk_00B[0xD];
    /* 0x018 */ BattleMon party[6];
    /* 0x228 */ u8 unk_228[US_JP(0x210, 0x1F8)];
    /* 0x438 */ BattleMonRuntime activeMon;
    /* 0x48C */ char trainerName[14];
    /* 0x49A */ u8 comActive;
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

/* Per-side camera controller allocated via main_pool_alloc(0xA4) into D_841911E0 / D_841911E4
   (active pointer in D_841911E8; //@src/fragments/battle_engine/fragment79_37A6E0.c). */
struct BattleCameraController {
    /* 0x00 */ S1_unk_D_86002F34_00C *camera;
    /* 0x04 */ BattleCameraStage stages[7];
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

/* Partial header view of the active BattleSnapshot (D_84193DD0 points to sBattleSnapshotQueue.active). */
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

/* Battle state of one Pokemon inside unk_D_8419E780, filled by func_84154C10 from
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

/* One of the two 0xCC-byte records in D_8419E780 (func_84154B30). */
struct unk_D_8419E780 {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ unk_func_84154C10 mon;
    /* 0x54 */ unk_func_8415541C party[6];
}; // size = 0xCC

/* The whole of D_8419E780 (func_84154B0C). */
struct unk_func_84154B0C {
    /* 0x000 */ unk_D_8419E780 sides[2];
    /* 0x198 */ u8 unk_198;
    /* 0x199 */ u8 unk_199;
    /* 0x19A */ u8 unk_19A;
    /* 0x19B */ u8 unk_19B;
}; // size = 0x19C

/* Widget/state struct used across fragment79_3ADCA0.c (size = 0x30). */
struct unk_3ADCA0 {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02[2];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ u16 unk_0E;
    /* 0x10 */ u16 unk_10;
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ u16 unk_16;
    /* 0x18 */ u16 unk_18;
    /* 0x1A */ u16 unk_1A;
    /* 0x1C */ u16 unk_1C;
    /* 0x1E */ u16 unk_1E;
    /* 0x20 */ u16 unk_20;
    /* 0x22 */ u8 unk_22;
    /* 0x23 */ u8 unk_23;
    /* 0x24 */ u8 unk_24;
    /* 0x25 */ u8 unk_25;
    /* 0x26 */ u8 unk_26[0x2];
}; // size = 0x28

extern unk_3ADCA0 D_84186188[];
extern unk_3ADCA0 D_841861D8[];
extern unk_3ADCA0 D_84186200[];
extern unk_3ADCA0 D_84186278[];
extern unk_3ADCA0 D_841862A0[];
extern unk_3ADCA0 D_84186728[];
extern unk_3ADCA0 D_84186868[];
extern unk_3ADCA0 D_84186890[];
extern unk_3ADCA0 D_841868B8[];
extern unk_3ADCA0 D_841868E0[];
extern unk_3ADCA0 D_84186908[];

/* Keyframed s16 samples, read by func_84101084, func_84101C00 and func_8410119C. */
struct unk_func_84100688 {
    /* 0x00 */ Func84100688Table *unk_00;
    /* 0x04 */ s16 *unk_04;
    /* 0x08 */ s16 unk_08; // random range added to unk_0A
    /* 0x0A */ s16 unk_0A;
}; // size = 0xC

/* Keyframed RGBA samples, read by func_84100710, func_84100874 and func_841009D8. */
struct unk_func_84100710 {
    /* 0x00 */ Func84100688Table *unk_00;
    /* 0x04 */ Color_RGBA8 *unk_04;
    /* 0x08 */ Color_RGBA8 *unk_08;
}; // size = 0xC

/* Change of one s16 angle over time, run by func_84101888. */
struct unk_func_84101888 {
    /* 0x00 */ u16 unk_00; // 0: stop at unk_06; the high byte selects how the step is drawn
    /* 0x02 */ s16 unk_02; // first frame
    /* 0x04 */ s16 unk_04; // end frame, 0 for none
    /* 0x06 */ s16 unk_06; // target
    /* 0x08 */ s16 unk_08; // random range of the step, 0 for none
    /* 0x0A */ s16 unk_0A; // step
}; // size = 0xC

/* Change of Particle.unk_5C over time in hundredths, run by func_8410119C. */
struct unk_Particle_10_010_00C_000_000_004 {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02; // first frame
    /* 0x04 */ s16 unk_04; // start value
    /* 0x06 */ s16 unk_06; // target
    /* 0x08 */ s16 unk_08; // step
    /* 0x0A */ s16 unk_0A; // random range added to unk_04
}; // size = 0xC

/* Initial size, rotation, position and alpha of a new particle, read by func_8410679C. */
struct unk_Particle_10_00C {
    /* 0x00 */ u16 unk_00; // four 4-bit index modes for func_84106540, one per table below
    /* 0x04 */ s16 (*unk_04)[4];
    /* 0x08 */ Vec3s *unk_08;
    /* 0x0C */ Vec3s *unk_0C;
    /* 0x10 */ s16 *unk_10;
}; // size = 0x14

struct unk_Particle_10_010_000 {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
}; // size = 0x4

struct unk_Particle_10_010_004_004 {
    /* 0x00 */ s16 unk_00; // mode passed to func_841063D8
    /* 0x02 */ RectJitterRange unk_02;
}; // size = 0x8

struct unk_Particle_10_010_004_008 {
    /* 0x00 */ s16 unk_00; // mode passed to func_84105FC8
    /* 0x02 */ ParticleEulerRange unk_02;
}; // size = 0x8

struct unk_Particle_10_010_004 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ unk_Particle_10_010_004_004 *unk_04;
    /* 0x08 */ unk_Particle_10_010_004_008 *unk_08;
}; // size = 0xC

struct unk_Particle_10_010_00C_000_000 {
    /* 0x00 */ s16 unk_00; // direction mode passed to func_841013F4
    /* 0x04 */ unk_Particle_10_010_00C_000_000_004 *unk_04;
    /* 0x08 */ unk_func_84100688 *unk_08;
}; // size = 0xC

struct unk_Particle_10_010_00C_000_004 {
    /* 0x00 */ u8 unk_00; // first frame
    /* 0x01 */ s8 unk_01; // step of Particle.unk_60
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ s16 unk_04; // target of Particle.unk_60
}; // size = 0x6

struct unk_Particle_10_010_00C_000_008 {
    /* 0x00 */ s16 unk_00; // first frame
    /* 0x02 */ s16 unk_02;
}; // size = 0x4

struct unk_Particle_10_010_00C_000 {
    /* 0x00 */ unk_Particle_10_010_00C_000_000 *unk_00;
    /* 0x04 */ unk_Particle_10_010_00C_000_004 *unk_04;
    /* 0x08 */ unk_Particle_10_010_00C_000_008 *unk_08;
}; // size = 0xC

/* Start offset and later movement of one axis of Particle.unk_44, read by func_841065E0 and func_84101A08. */
struct unk_Particle_10_010_00C_008 {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02; // first frame
    /* 0x04 */ s16 unk_04; // end frame, 0 for none
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08; // target
    /* 0x0A */ s16 unk_0A; // step
    /* 0x0C */ u16 unk_0C; // random range
}; // size = 0xE

struct unk_Particle_10_010_00C {
    /* 0x00 */ unk_Particle_10_010_00C_000 *unk_00;
    /* 0x04 */ unk_func_84101888 **unk_04; // x, y and z of Particle.unk_6A
    /* 0x08 */ unk_Particle_10_010_00C_008 **unk_08; // x, y and z of Particle.unk_44
    /* 0x0C */ unk_func_84100688 *unk_0C;
}; // size = 0x10

/* Which entry of D_8418C958 a particle writes (func_84102750) or starts from (func_84104A00). */
struct unk_Particle_10_010_010 {
    /* 0x00 */ s16 unk_00; // 0: write, 1: start from
    /* 0x02 */ s16 unk_02;
}; // size = 0x4

/* Movement of a particle, read by func_84106AC4 when it starts and by func_84101D54 every frame. */
struct unk_Particle_10_010 {
    /* 0x00 */ unk_Particle_10_010_000 *unk_00;
    /* 0x04 */ unk_Particle_10_010_004 *unk_04;
    /* 0x08 */ unk_func_84100688 **unk_08;
    /* 0x0C */ unk_Particle_10_010_00C *unk_0C;
    /* 0x10 */ unk_Particle_10_010_010 *unk_10;
}; // size = 0x14

struct unk_Particle_10_014_00C_004 {
    /* 0x00 */ u8 unk_00; // target alpha
    /* 0x01 */ u8 unk_01; // step
    /* 0x02 */ s16 unk_02; // first frame
}; // size = 0x4

struct unk_Particle_10_014_00C {
    /* 0x00 */ u8 *unk_00; // start alpha, target alpha, step, first frame
    /* 0x04 */ unk_Particle_10_014_00C_004 *unk_04;
}; // size = 0x8

/* Model, duration and color of a particle. */
struct unk_Particle_10_014 {
    /* 0x00 */ s16 unk_00; // index into D_8418CA20, 0 for none
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04; // last frame
    /* 0x06 */ s16 unk_06; // distance passed to BattleAnim_GetPointAlongCameraRay
    /* 0x08 */ unk_func_84100710 *unk_08;
    /* 0x0C */ unk_Particle_10_014_00C *unk_0C;
}; // size = 0x10

/* Particle description that Particle.unk_10 points to. */
struct unk_Particle_10 {
    /* 0x00 */ u8 unk_00; // copied to unk_D_84190150.unk_04
    /* 0x01 */ u8 unk_01; // copied to unk_D_84190150.unk_05
    /* 0x02 */ u8 unk_02; // copied to unk_D_84190150.unk_07
    /* 0x03 */ u8 unk_03; // number of particles started by func_841072BC and func_841076B8
    /* 0x04 */ u32 unk_04; // flags
    /* 0x08 */ u32 unk_08; // flags
    /* 0x0C */ unk_Particle_10_00C *unk_0C;
    /* 0x10 */ unk_Particle_10_010 *unk_10;
    /* 0x14 */ unk_Particle_10_014 *unk_14;
}; // size = 0x18

/* What Particle.unk_10 points to in update modes 2, 4 and 8 (func_84100B3C). */
struct unk_func_84100B3C {
    /* 0x00 */ u32 unk_00; // copied to unk_D_84190150.unk_04
    /* 0x04 */ unk_func_84100710 *unk_04;
}; // size = 0x8

/* What Particle.unk_10 points to in update modes 5 and 6 (func_84100C68, func_84100DE4). */
struct unk_func_84100DE4 {
    /* 0x00 */ u16 unk_00; // copied to unk_D_84190150.unk_04
    /* 0x02 */ u16 unk_02; // frame that sets flags 0x280, 0 for none
    /* 0x04 */ unk_func_84100710 *unk_04[3]; // only the first is used in mode 5
}; // size = 0x10

/* One of the 64 particle sources in D_84190150, run by func_84107B68. */
struct unk_D_84190150 {
    /* 0x00 */ unk_Particle_10 *unk_00;
    /* 0x04 */ u8 unk_04; // frames until the next start
    /* 0x05 */ u8 unk_05; // value unk_04 restarts from
    /* 0x06 */ s8 unk_06; // starts so far
    /* 0x07 */ s8 unk_07; // number of starts
    /* 0x08 */ u8 unk_08; // bit 0: in use
    /* 0x09 */ u8 unk_09; // copied to Particle.unk_7C
    /* 0x0A */ u16 unk_0A; // copied to Particle.unk_68
}; // size = 0xC

extern unk_D_84190150 *D_84190150;
extern unk_D_84190150 *D_84190174; // last source started by func_84107E64 and the functions after it

/* Camera copy that func_84105B90 makes each frame. */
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

extern S1_unk_D_86002F34_00C *D_84190090;
extern Vec3f D_84190078;
extern unk_D_84190098 D_84190098;
extern unk_D_84190098 *D_84190114;

/* Battle effect/particle node used across fragment79_36F8B0.c and fragment79_375530.c (size = 0xA0). */
/*
 * Particle record. func_84100134 allocates PARTICLE_COUNT of them in one pool
 * (D_8418C950, a pointer to the pool); func_84100260 claims a free one
 * (inUse == 0) round-robin from D_8418C954 and resets it with func_84100174, and
 * func_84100350 unlinks and frees it. func_841029DC updates every record in use
 * according to unk_7C.
 */
//@src/fragments/battle_engine/fragment79_36F8B0.c
struct Particle {
    /* 0x00 */ Particle *prev; // func_84100350 links prev->next = next and next->prev = prev
    /* 0x04 */ Particle *next;
    /* 0x08 */ ActivePokemon *unk_08;
    /* 0x0C */ S1_unk_D_86002F58_004_000 *unk_0C; // freed with func_84104818 by func_841003AC
    /* 0x10 */ unk_Particle_10 *unk_10;
    /* 0x14 */ u32 unk_14; // flags; func_84100054/func_84100030/func_84100074 test and set bits
    /* 0x18 */ f32 unk_18; // func_84100174 sets 1.0f
    /* 0x1C */ f32 unk_1C; // func_84100174 sets 1.0f
    /* 0x20 */ Vec3f unk_20;
    /* 0x2C */ Vec3f unk_2C;
    /* 0x38 */ Vec3f unk_38;
    /* 0x44 */ Vec3f unk_44;
    /* 0x50 */ Vec3f unk_50;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ s16 unk_60;
    /* 0x62 */ s16 unk_62;
    /* 0x64 */ s16 unk_64;
    /* 0x66 */ s16 unk_66;
    /* 0x68 */ u16 unk_68;
    /* 0x6A */ Vec3s unk_6A;
    /* 0x70 */ Vec3s unk_70;
    /* 0x76 */ u8 unk_76[6];
    /* 0x7C */ u8 unk_7C; // update mode switched on by func_841029DC; 2 routes frames to Audio_SetChannelGroupCounts
    /* 0x7D */ u8 unk_7D;
    /* 0x7E */ u8 unk_7E;
    /* 0x7F */ u8 unk_7F; // animation frame index used by func_84100688; 0xFF tested by func_8410009C
    /* 0x80 */ u8 unk_80;
    /* 0x81 */ u8 unk_81;
    /* 0x82 */ u8 unk_82;
    /* 0x83 */ u8 unk_83; // func_84100174 sets 0x83-0x88 to 0xFF
    /* 0x84 */ u8 unk_84;
    /* 0x85 */ u8 unk_85;
    /* 0x86 */ u8 unk_86;
    /* 0x87 */ u8 unk_87;
    /* 0x88 */ u8 unk_88;
    /* 0x89 */ u8 unk_89;
    /* 0x8A */ u8 unk_8A;
    /* 0x8B */ u8 unk_8B; // func_84100174 sets 0x8B-0x8F to 0xFF; animation frames write 0x8B-0x8E
    /* 0x8C */ u8 unk_8C;
    /* 0x8D */ u8 unk_8D;
    /* 0x8E */ u8 unk_8E;
    /* 0x8F */ u8 unk_8F;
    /* 0x90 */ u8 unk_90;
    /* 0x91 */ u8 unk_91;
    /* 0x92 */ u8 unk_92; // func_84100174 sets, func_84100094 clears, func_8410009C tests
    /* 0x93 */ u8 unk_93[2];
    /* 0x95 */ u8 unk_95;
    /* 0x96 */ u8 unk_96[2];
    /* 0x98 */ s8 inUse; // set by func_84100260 when claimed, cleared by func_84100350
    /* 0x99 */ u8 unk_99[3];
}; // size = 0x9C
extern Particle *D_8418C950;

/* One display list of a particle model. */
struct unk_D_8418CA20_004 {
    /* 0x00 */ s32 unk_00; // passed to func_8100348C
    /* 0x04 */ u8 unk_04[2];
    /* 0x06 */ u16 unk_06; // render mode flags for func_84102E84
    /* 0x08 */ Gfx *unk_08;
    /* 0x0C */ u8 unk_0C[4];
}; // size = 0x10

/* Particle model, one of the resources in D_8418CA20. */
struct unk_D_8418CA20 {
    /* 0x00 */ u16 unk_00; // draw type passed to func_84102B3C
    /* 0x02 */ u16 unk_02; // number of entries at unk_04
    /* 0x04 */ unk_D_8418CA20_004 *unk_04;
}; // size = 0x8

extern unk_D_8418CA20 *D_8418CB88;

/* Pooled display object for particles, claimed by func_841047AC. */
struct unk_D_8418D2A0 {
    /* 0x000 */ S1_unk_D_86002F58_004_000 unk_000;
    /* 0x168 */ s32 unk_168; // in use
}; // size = 0x16C

extern unk_D_8418D2A0 D_8418D2A0[32];
extern Vec3f D_84190020;

#define PARTICLE_COUNT 300

/*
 * Move animation words. func_841052AC reads one 16-bit word per animation and
 * func_841051D8 decodes it:
 *   word & MOVE_ANIM_WORD_LIST: run the zero-terminated word list
 *       D_84182A30[word - MOVE_ANIM_WORD_LIST] (func_84105250).
 *   word & MOVE_ANIM_WORD_INDIRECT (mode 0 only): replace the word with
 *       D_84182A18[word - MOVE_ANIM_WORD_INDIRECT].mode0Word.
 *   word < MOVE_ANIM_WORD_EFFECT: run script D_84182154[word] (func_84108654).
 *   otherwise: start effect word - MOVE_ANIM_WORD_EFFECT (func_8410922C), or
 *       word - (MOVE_ANIM_WORD_EFFECT | MOVE_ANIM_WORD_EFFECT_PERSIST) with
 *       D_841901AC set, which stops func_84109460(0) from clearing the slots.
 */
#define MOVE_ANIM_WORD_EFFECT_PERSIST 0x1000
#define MOVE_ANIM_WORD_EFFECT 0x2000
#define MOVE_ANIM_WORD_INDIRECT 0x4000
#define MOVE_ANIM_WORD_LIST 0x8000

// Ends each resource list that MoveAnimRecord.resources points to (func_841035DC).
#define MOVE_ANIM_RESOURCE_LIST_END 131

/*
 * One record per animation ID, 304 in all: IDs 0-251 are move IDs (moves.h),
 * IDs 252-303 are animations queued by func_8410890C (for example 252-254,
 * 256, 284-287 and 300-301 from fragment79_381170.c and fragment79_377F80.c).
 */
//@src/fragments/battle_engine/fragment79_3749B0.c
typedef struct MoveAnimRecord {
    /* 0x00 */ u16 animWord;      // read by func_841052AC modes 0 and 1 and by func_8410545C
    /* 0x02 */ u16 mode2Word;     // read by func_841052AC mode 2
    /* 0x04 */ u8 *resources;     // resource IDs ended by MOVE_ANIM_RESOURCE_LIST_END
} MoveAnimRecord; // size = 0x8

#define MOVE_ANIM_RECORD_COUNT 304

// Target of an animWord with MOVE_ANIM_WORD_INDIRECT set.
typedef struct MoveAnimIndirectWords {
    /* 0x00 */ u16 mode0Word; // used by func_841052AC mode 0
    /* 0x02 */ u16 mode1Word; // used by func_841052AC mode 1
} MoveAnimIndirectWords; // size = 0x4

// Effect callbacks, indexed by effect number. func_8410922C calls the start
// callback once and puts the update and draw callbacks in one of 8 slots
// (D_841901C0, D_841901E0). func_841092B8 runs the updates and frees a slot
// when its update returns nonzero; func_8410933C runs the draws.
typedef void (*MoveAnimEffectStart)(s32 effect);
typedef s32 (*MoveAnimEffectUpdate)(void);
typedef void (*MoveAnimEffectDraw)(void);

#define MOVE_ANIM_EFFECT_COUNT 30
#define MOVE_ANIM_EFFECT_SLOT_COUNT 8

// Move animation scripts: byte streams of commands, each starting with an opcode
// byte that indexes the command table D_8416A218 (handler and command size).
// func_84108654 runs script D_84182154[n] through the cursor D_84190170 until a
// handler sets the cursor to NULL.
extern u8 *D_84182154[];
// Commands are 4, 8 or 16 bytes long (D_8416A218[].size), so not every field exists in each of them.
typedef struct unk_D_84190170 {
    /* 0x00 */ u8 unk_00; // index into D_8416A218
    /* 0x01 */ u8 unk_01[3];
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
} unk_D_84190170;

extern u8 *D_84190170;
extern MoveAnimIndirectWords D_84182A18[6];
extern u16 *D_84182A30[11];
extern MoveAnimRecord D_84182A5C[MOVE_ANIM_RECORD_COUNT];
extern MoveAnimEffectStart D_84183700[MOVE_ANIM_EFFECT_COUNT];
extern MoveAnimEffectUpdate D_84183778[MOVE_ANIM_EFFECT_COUNT];
extern MoveAnimEffectDraw D_841837F0[MOVE_ANIM_EFFECT_COUNT];
extern s8 D_841901B4; // next effect slot
extern MoveAnimEffectUpdate D_841901C0[MOVE_ANIM_EFFECT_SLOT_COUNT];
extern MoveAnimEffectDraw D_841901E0[MOVE_ANIM_EFFECT_SLOT_COUNT];

#endif // _FRAGMENT79_H_
