#ifndef _FRAGMENT79_H_
#define _FRAGMENT79_H_

#include "global.h"
#include "color_adjustment.h"

#ifdef VERSION_US

typedef struct Func8410056CParticleS8 {
    u8 pad[0x98];
    s8 active;
    u8 tail[3];
} Func8410056CParticleS8;

typedef struct {
    u8 pad_00[1];
    u8 mode;
    u8 divisor;
    u8 count;
    s16 *values;
} Func84100688Table;

typedef struct {
    Func84100688Table *table;
    u8 *frames;
} Anim84100B3C;

typedef struct ParticleVec3f {
    f32 x, y, z;
} ParticleVec3f;

typedef struct ParticleVec3s {
    s16 x, y, z;
} ParticleVec3s;

typedef struct unk_func_841027B4_vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} unk_func_841027B4_vec3f;

typedef struct unk_func_841027B4 {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ unk_func_841027B4_vec3f unk_20;
    /* 0x2C */ unk_func_841027B4_vec3f unk_2C;
    /* 0x38 */ unk_func_841027B4_vec3f unk_38;
    /* 0x44 */ unk_func_841027B4_vec3f unk_44;
    /* 0x50 */ unk_func_841027B4_vec3f unk_50;
} unk_func_841027B4;

typedef struct S1_Vec3s {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
    /* 0x4 */ s16 z;
} S1_Vec3s;

typedef struct GfxImage {
    u16 fmt;
    u16 size;
    u16 width;
    u16 height;
    u8 *img_p;
    void *depth_p;
} GfxImage;

typedef struct S1_arg1_func_80019420 {
    /* 0x00 */ s8 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ void* unk_04;
} S1_arg1_func_80019420;

typedef float S1_MtxF_t[4][4];

typedef union {
    S1_MtxF_t mf;
    struct {
        float xx, yx, zx, wx,
              xy, yy, zy, wy,
              xz, yz, zz, wz,
              xw, yw, zw, ww;
    };
} S1_MtxF;

typedef struct unk_D_84190074 {
    /* 0x0000 */ S1_MtxF unk_0000[0x16D];
} unk_D_84190074;

typedef struct unk_func_84104D28_Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} unk_func_84104D28_Vec3f;

typedef struct { f32 x; f32 y; f32 z; } Vec3f84105880;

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

typedef struct ParticleVec3s_ { s16 x; s16 y; s16 z; } ParticleVec3s_;

typedef struct { void (*callback)(void); s32 size; } ScriptCommand;

typedef struct { f32 x, y, z; } ParticleStubPosition;

typedef struct unk_D_841833E0 {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ u8 r;
    /* 0x09 */ u8 g;
    /* 0x0A */ u8 b;
    /* 0x0B */ u8 unk_0B;
} unk_D_841833E0; // size = 0xC

typedef struct unk_D_84190218_tint {
    /* 0x00 */ u8 r;
    /* 0x01 */ u8 g;
    /* 0x02 */ u8 b;
    /* 0x03 */ u8 a;
} unk_D_84190218_tint; // size = 0x4

typedef struct unk_D_84190218 {
    /* 0x00 */ unk_D_84190218_tint tints[2];
    /* 0x08 */ u8 r;
    /* 0x09 */ u8 g;
    /* 0x0A */ u8 b;
} unk_D_84190218;

typedef struct unk_D_80128C5C {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
} unk_D_80128C5C;

typedef union { s32 word; s8 bytes[4]; } Func80041FA0State;

typedef struct unk_D_841844D0 {
    s16 unk0;
    s16 unk2;
    f32 unk4;
    s16 unk8;
    s16 unkA;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
} unk_D_841844D0;

typedef struct { f32 x, y, z; } BattleAudioPoint;

typedef struct {
    s32 context;
    void (*update)(u8 *, s32);
} BattleCameraStage;

typedef union {
    s32 word;
    s8 bytes[4];
} F12State;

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
    /* 0x04 */ u8 unk_04[12];
} unk_D_84193DD0_entry; // size = 0x10

typedef struct SwayStep {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} SwayStep; // size = 0xC

typedef struct unk_func_841204BC {
    /* 0x000 */ u8 unk_000[0x20];
    /* 0x020 */ s16 rotationY;
    /* 0x024 */ SwayStep unk_024;
    /* 0x030 */ u8 unk_030[0x5C0];
    /* 0x5F0 */ SwayStep unk_5F0;
    /* 0x5FC */ u8 unk_5FC[0xC];
    /* 0x608 */ f32 launchSpeed;
    /* 0x60C */ f32 unk_60C;
    /* 0x610 */ f32 swayDamping;
} unk_func_841204BC;

typedef struct AttachedModelDistanceRatio { f32 x, y, z; } AttachedModelDistanceRatio;

typedef struct AttachedModelStepReduction { s16 x, y, z; } AttachedModelStepReduction;

typedef struct ActorOscillationOffset { f32 x, y, z; } ActorOscillationOffset;

typedef struct ActorOscillationStep {
    s16 unk_00;
    s16 unk_02;
    s16 unk_04;
} ActorOscillationStep;

typedef struct AfterimageRotation { s16 v[3]; } AfterimageRotation;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} BA_Vec3f;

typedef struct {
    f32 v[4];
} BA_Vec4;

typedef struct ActorMotionRotation { s16 x, y, z; } ActorMotionRotation;

typedef struct AccuracyStageRatio {
    u8 numerator;
    u8 denominator;
} AccuracyStageRatio;

typedef struct { u32 words[16]; unsigned int :4; unsigned int fixed_damage:1; unsigned int :27; } SpecialDamageBits;

struct BattleHeaderDisplayView {
    u8 unk_00[44];
    u16 unk_2C;
    u8 unk_2E[34];
    ColorAdjustment color;
};

struct BattleHeaderPartyView {
    u8 unk_00[36];
    u8 status;
    u8 unk_25;
    u16 hp;
};

struct BattleHeaderSide {
    u16 unk_00, hp, status, flags, dvs, unk_0A;
    ColorAdjustment color;
};

struct BattleHeaderView {
    u8 unk_00, unk_01, enabled, unk_03;
    u16 command;
    u8 unk_06[6];
    struct BattleHeaderSide sides[2];
};

typedef struct {
    u32 data[160];
} unk_D_84195280;

typedef struct { u32 mask; u32 other; u8 count; u8 entries[13][4]; } BattleTextRecord;

struct Change { s16 kindValue; u16 value, maximum, status, dvs, timer; f32 delta; u8 *name; u8 species, level, kind, pad; };

    struct Snapshot { u8 prefix[44]; struct Change changes[2]; };

struct BattleSnapshotDisplayState {
    u32 name;
    f32 value;
    u16 maximum, status, dvs;
    u8 level, species;
    u8 tail[8];
};

struct BattleSnapshotSideChange {
    s16 start;
    u16 value, maximum, status, dvs, timer;
    f32 delta;
    u32 name;
    u8 species, level, kind, pad;
};

struct BattleSnapshotStatusChange {
    s16 start;
    u16 timer, value;
};

struct BattleSnapshotState {
    u8 kind, flags;
    u16 enabled, command, duration;
    u8 prefix[36];
    struct BattleSnapshotSideChange changes[2];
    struct BattleSnapshotStatusChange statuses[2];
    u8 remainder[536];
};

struct unk_D_84195248 {
    u8 *inputs[2];
    u8 unk08, selected, input0, input1, active, phase, kind, unk0F;
    u8 unk10[8];
};

struct BattleSnapshotPartyMember {
    u8 bytes[88];
};

struct BattleSnapshotParty {
    u8 prefix[24];
    struct BattleSnapshotPartyMember members[6];
};

typedef struct { u32 words[0xA0]; } Copy84137BD4;

struct unk_D_8419A008 {
    s32 unk00, unk04;
    u32 elapsed;
    s16 fraction, unk0E, unk10;
    u8 flags;
};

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
    u8 unk_00[2];
    u8 moves[4];
    u8 unk_06[2];
    u32 experience;
    u8 unk_0C[12];
    u8 pps[4];
    u8 unk_1C;
    u8 level;
    u8 unk_1E[8];
    u16 hp;
    u16 max_hp;
    u8 unk_2A[46];
} Candidate84141D1CPokemon;

typedef struct {
    u8 unk_00[8];
    u8 count;
    u8 unk_09;
    u8 active_slot;
    u8 unk_0B[13];
    Candidate84141D1CPokemon mons[6];
} Candidate84141D1CParty;

typedef struct { u8 pad0[0x26]; u16 cur; u16 hp; } Sub58;

typedef struct { u8 pad0[0x18]; Sub58 s; u8 pad[0x58 - 0x18 - 0x2A]; } Mon58;

typedef struct {
    u32 name;
    f32 value;
    u16 maximum;
    u8 unk_0A;
    u8 status;
    u16 dvs;
    u8 level;
    u8 species;
    u8 unk_10[8];
} BattleSnapshotDisplay;

typedef struct {
    u8 unk_00[0x24];
    u8 status;
    u8 unk_25;
    u16 hp;
    u8 unk_28[0x30];
} PartyMon;

typedef struct {
    u8 unk_00[8];
    u8 count;
    u8 unk_09[15];
    PartyMon mons[6];
} Party;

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

typedef struct {
    u8 unk_00[2];
    u8 moves[4];
    u8 unk_06[2];
    u32 experience;
    u8 unk_0C[12];
    u8 pps[4];
    u8 unk_1C;
    u8 level;
    u8 unk_1E[8];
    u16 hp;
    u16 max_hp;
    u8 unk_2A[46];
} BattlePanelPokemon;

typedef struct {
    u8 unk_00[8];
    u8 count;
    u8 unk_09;
    u8 active_slot;
    u8 unk_0B[13];
    BattlePanelPokemon mons[6];
} BattlePanelParty;

typedef struct {
    u8 unk_00[2];
    u8 effect;
    u8 unk_03;
    u8 unk_04[8];
    s32 amount;
    u8 unk_10[0x10];
} Calc_841487A8;

typedef struct { s64 unk0; u8 pad8[4]; s32 dmg; u8 pad10[4]; u8 *unk_14; } F84148D54_Ctx;

typedef struct { u8 b[0xCC]; } F84148D54_Rec;

typedef struct Fragment79DamageContext { u8 unk_00, unk_01; u8 effect, power, type, level; u8 unk_06, unk_07; u16 attack, defense; s32 damage; u8 *attacker, *defender; u8 *unk_18; u8 *unk_1C; } Fragment79DamageContext;

typedef struct unk_D_841951F0_9D4 {
    u8 unk_00[0x40];
    u32 unk_40_31 : 4;
    u32 unk_40_27 : 1; // Gates effect 41 in func_84149928.
} unk_D_841951F0_9D4;

typedef struct {
    u8 flags;
    u8 unk1;
    u8 b2[2];
    u8 c4[2];
    u8 c6[2];
    u8 unk8[2];
    u16 hA[2];
    u16 hE[2];
    u16 h12[2];
    u16 h16[2];
    u16 h1A[2];
    u16 h1E[2];
    u16 h22[2];
    u8 unk26[6];
    s32 w2C[2];
    s32 w34[2];
} A59CSub;

typedef struct {
    u8 unk0[0x3E];
    u16 hp;
    u16 hq;
    u8 unk42[0x16];
} A59CMon;

typedef struct {
    u8 b0;
    u8 flags;
    u8 idx[2];
    A59CSub sub;
} A59CEnt;

typedef struct {
    u8 flags;
    u8 count;
    u16 u2;
    u16 u4;
    u16 u6;
    u16 u8_;
    u8 padA[6];
    s32 w10;
    s32 w14;
    s32 w18;
    s32 w1C;
    s32 w20;
    s32 w24;
    A59CEnt ent[2];
} A59CRec;

typedef struct { u8 unk00[0x58]; } TeamRecord;

typedef struct unk_func_84154B0C {
    /* 0x00 */ u8 unk_00[0x42];
    /* 0x42 */ u16 unk_42;
    /* 0x44 */ u8 unk_44[0x88];
} unk_func_84154B0C; // size = 0xCC

typedef struct {
    u8 unk_00;
    u8 selected_side;
    u8 moves[2];
    u8 unk_04[6];
    u16 amount_0A[2];
    u16 amount_0E[2];
    u16 amount_12[2];
    u16 amount_16[2];
    u16 amount_1A[2];
    u8 unk_1E[4];
    u16 amount_22[2];
    u16 amount_26[2];
    u8 unk_2A[0x34 - 0x2A];
    u32 scale_34[2];
} Fragment79EffectView;

typedef struct {
    u8 unk_00[12];
    s32 amount;
    const u8 *mon;
    const u8 *opponent;
    const u8 *side_record;
    const u8 *other_record;
} Fragment79DamageCalculation;

typedef struct unk_func_8414CB10 {
    /* 0x00 */ u8 *mon;
    /* 0x04 */ u8 unk_04[12];
} unk_func_8414CB10; // size = 0x10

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
    /* 0x26 */ u8 unk26[6];
    /* 0x2C */ s32 unk2C[2];
    /* 0x34 */ s32 unk34[2];
} Frag79Eval;

typedef struct {
    /* 0x00 */ u8 unk00;
    /* 0x01 */ u8 unk01;
    /* 0x02 */ u8 unk02[2];
    /* 0x04 */ Frag79Eval eval;
} Frag79Entry; // size 0x40

typedef struct unk_func_8414FB24 {
    /* 0x00 */ u8 unk_00[0x2E];
    /* 0x2E */ u8 unk_2E[2];
} unk_func_8414FB24;

typedef struct {
    u8 flags;
    u8 unk_01[7];
    u8 selected[2];
    u8 unk_0A[42];
    u32 score[2];
} BattlePlanScoreHeader;

typedef struct {
    u8 unk_00[13];
    u8 stages[7];
} BattlePlanStageRecord;

typedef struct B0Ent841524B4 {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ u8 active;
    /* 0x25 */ u8 unk_25;
    /* 0x26 */ u16 hp;
    /* 0x28 */ u8 unk_28[0x30];
} B0Ent841524B4; // size = 0x58

typedef struct B0Side841524B4 {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ u8 count;
    /* 0x09 */ u8 unk_09[0xF];
    /* 0x18 */ B0Ent841524B4 ents[1];
} B0Side841524B4;

struct unk_D_8419E780 {
    u8 unk_00[0x15];
    u8 unk_15;
    u8 unk_16[0xCC - 0x16];
};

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

typedef struct { f32 x; f32 y; f32 z; } unk_func_841569E0;

typedef struct { f32 x; f32 y; f32 z; } unk_func_84156AB4;

typedef struct { f32 x, y, z; } EmitterPosition;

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

typedef struct { u8 r, g, b; } Fragment79StripRGB;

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
    Fragment79StripRGB color;
    Fragment79StripRGB environment_color;
    u8 unknown_36[2];
    Strip400Node_79 nodes[400];
} Strip400State_79;

typedef struct { f32 x; f32 y; f32 z; } Fragment79StripAnchor;

typedef struct Radial20Node_79 { f32 unk_00; u8 unk_04; u8 pad_05[3]; f32 unk_08; f32 unk_0C; f32 unk_10; f32 unk_14; f32 unk_18; f32 unk_1C; f32 unk_20; f32 unk_24; u8 pad_28[0x20]; } Radial20Node_79;

typedef struct Radial20_79 { s16 unk_000; s16 unk_002; s16 unk_004; s16 unk_006; u8 pad_008[0x40]; Radial20Node_79 unk_048[20]; } Radial20_79;

typedef struct { f32 x; f32 y; f32 z; } Fragment79RadialVector;

typedef struct {
    f32 ordinal;
    u8 alpha;
    u8 unknown_05[3];
    f32 scale;
    f32 angle;
    Fragment79RadialVector position;
    Fragment79RadialVector velocity;
    u8 unknown_28[0x20];
} Fragment79RadialNode;

typedef struct {
    s16 active;
    s16 resource;
    s16 age;
    s16 duration;
    s16 type;
    u8 r, g, b, a, er, eg, eb;
    u8 unknown_11[3];
    f32 field_14;
    f32 field_18;
    u8 unknown_1C[0x1C];
    s32 field_38[3];
    u8 unknown_44[4];
    Fragment79RadialNode nodes[20];
} Fragment79RadialState;

typedef struct Radial20Complete_79 { s16 unk_000; s16 unk_002; s16 unk_004; s16 unk_006; s16 unk_008; u8 pad_00A[0x3E]; Radial20Node_79 unk_048[20]; } Radial20Complete_79;

typedef struct { u8 r, g, b, a; } Fragment79RadialRenderRGBA;

typedef struct {
    s16 active, resource, age, duration, type;
    Fragment79RadialRenderRGBA color;
    Fragment79StripRGB environment_color;
    u8 unknown_11[3];
    f32 field_14, field_18;
    Vtx *vertices;
    u8 unknown_20[40];
    Fragment79RadialNode nodes[20];
} Fragment79RadialRenderState;

typedef struct {
    f32 x, y, z;
    f32 nx, ny, nz;
    s16 s, t;
} Fragment79GridNode;

typedef struct {
    s16 age, duration, alpha;
    u8 unknown_06[2];
    f32 amplitude;
    Vtx *vertices;
    Mtx *matrix;
    Fragment79GridNode nodes[16][16];
} Fragment79GridState;

typedef struct { f32 x, y, z; } Fragment79GridVector;

typedef struct {
    u8 unknown_00[44];
    f32 fovy;
    u8 unknown_30[120];
    Fragment79GridVector eye, at;
} Fragment79GridCamera;

typedef struct {
    f32 x, y, z;
    f32 nx, ny, nz;
    s16 s, t;
    f32 phase;
} Fragment79PhaseGridNode;

typedef struct {
    s16 age, duration, alpha;
    u8 unk_06[2];
    f32 amplitude;
    Vtx *vertices;
    Mtx *matrix;
    Fragment79PhaseGridNode nodes[16][16];
} Fragment79PhaseGridState;

typedef struct { f32 x, y, z; } Fragment79PhaseGridVector;

typedef struct {
    u8 unk_00[44];
    f32 fovy;
    u8 unk_30[120];
    Fragment79PhaseGridVector eye, at;
} Fragment79PhaseGridCamera;

typedef struct {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
} S1_Color_RGB8;

typedef struct {
    f32 x, y, z;
    f32 nx, ny, nz;
    s16 s, t;
} Fragment79FlatGridNode;

typedef struct {
    s16 age, duration, alpha;
    u8 unk_06[2];
    f32 amplitude;
    Vtx *vertices;
    Mtx *matrix;
    Fragment79FlatGridNode nodes[16][16];
} Fragment79FlatGridState;

typedef struct { f32 x, y, z; } Fragment79FlatGridVector;

typedef struct {
    u8 unk_00[44];
    f32 fovy;
    u8 unk_30[120];
    Fragment79FlatGridVector eye, at;
} Fragment79FlatGridCamera;

typedef struct { f32 x; f32 y; f32 z; } Func841Vec3f;

typedef struct { f32 x, y, z; } TrailVec3f;

typedef struct {
    u8 alpha;
    f32 scale;
    f32 angle;
    TrailVec3f position;
    TrailVec3f velocity;
    f32 previous_scale;
    f32 previous_angle;
    TrailVec3f previous_position;
    TrailVec3f previous_velocity;
} TrailSample;

typedef struct {
    s16 active;
    s16 age;
    s16 lifetime;
    s16 direction;
    u8 color[3];
    f32 scale;
    f32 scale_limit;
    f32 angle_step;
    Vtx *vertices;
    TrailVec3f anchor;
    u8 unk28[12];
    TrailSample samples[15];
} TrailStream;

typedef struct { f32 x, y, z; } OwnerTrailVec3f;

typedef struct {
    u8 alpha;
    f32 scale;
    f32 angle;
    OwnerTrailVec3f position;
    OwnerTrailVec3f velocity;
    f32 previous_scale;
    f32 previous_angle;
    OwnerTrailVec3f previous_position;
    OwnerTrailVec3f previous_velocity;
} OwnerTrailSample;

typedef struct {
    s16 active;
    s16 age;
    s16 lifetime;
    s16 direction;
    u8 color[3];
    f32 scale_limit;
    f32 angle_step;
    f32 marker_rotation_z;
    Vtx *vertices;
    OwnerTrailVec3f anchor;
    u8 unk28[12];
    u8 *particle;
    OwnerTrailSample samples[15];
} OwnerTrailStream;

typedef struct {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
} S1_Color_RGBA8;

typedef struct { f32 x, y, z; } AnchorTrailVec3f;

typedef struct {
    u8 alpha;
    f32 scale;
    f32 angle;
    AnchorTrailVec3f position;
    AnchorTrailVec3f velocity;
    f32 previous_scale;
    f32 previous_angle;
    AnchorTrailVec3f previous_position;
    AnchorTrailVec3f previous_velocity;
} AnchorTrailSample;

typedef struct {
    s16 active, age, lifetime, direction;
    u8 color[3];
    f32 scale_limit;
    f32 angle_step;
    Vtx *vertices;
    u8 *particle;
    AnchorTrailSample samples[15];
    f32 marker_scale;
} AnchorTrailStream;

typedef struct {
    u8 alpha;
    f32 scale;
    f32 angle;
    f32 unk0C;
    AnchorTrailVec3f position;
    AnchorTrailVec3f velocity;
    AnchorTrailVec3f acceleration;
    f32 previous_scale;
    AnchorTrailVec3f previous_position;
    AnchorTrailVec3f previous_velocity;
} TrailPoolSample;

typedef struct {
    s16 active, age, unk004, unk006, unk008;
    u8 color[3];
    f32 unk010, unk014, unk018;
    u8 unk01C[4];
    Vtx *vertices;
    AnchorTrailVec3f unk024;
    u8 unk030[16];
    TrailPoolSample samples[10];
} TrailPoolRecord;

typedef struct { u8 pad_00[0xA8]; f32 eye[3]; } unk_func_84168B00;

typedef struct {
    u8 pad[0x88];
    Vtx *vertices;
} Func84169214State;

typedef struct { f32 x, y, z; } AuxiliaryVec3f;

typedef struct {
    s16 unk_00, unk_02, unk_04, unk_06;
    f32 unk_08;
    AuxiliaryVec3f unk_0C;
} AuxiliaryEffectNode;

typedef struct {
    s16 unk_000;
    u8 unk002[2];
    AuxiliaryEffectNode unk_004[20];
} AuxiliaryEffect;

#endif


/* Function prototypes */
#ifdef VERSION_US
void func_84100044(u8 *arg0, s32 arg1);
s32 func_84100054(u8 *arg0, s32 arg1);
s32 func_84100074(u8 *arg0, s32 arg1);
void func_84100094(u8 *arg0);
s32 func_8410009C(u8 *arg0);
void func_84100134(void);
void func_84100174(u8 *arg0);
u8 * func_84100260(void);
u8 * func_84100328(void);
void func_84100348(u8 *arg0);
void func_84100350(u8 *arg0);
void func_841003AC(s32 arg0);
s32 Particle_CountActive(void);
s16 func_84100688(Func84100688Table *arg0, u32 arg1);
u8 * func_84100710(u8 *out, Func84100688Table **anim, s32 time);
u8 * func_84100874(u8 *out, Func84100688Table **anim, s32 time);
u8 * func_841009D8(u8 *out, Func84100688Table **anim, s32 time);
void func_84100B3C(u8 *arg0);
void func_84100C68(u8 *arg0);
void func_84100DE4(u8 *arg0);
void func_84101084(Func84100688Table **arg0, u8 *arg1);
void func_8410119C(u8 *arg0, u8 *arg1);
void func_841013F4(u8 *arg0, s16 arg1);
void func_84101888(s16 *arg0, void *arg1, u8 arg2, s16 *arg3);
void func_84101A08(f32 *arg0, u8 *arg1, u8 arg2);
void func_84101AF4(u8 *arg0, u8 *arg1);
void func_84101C00(u8 *arg0, Func84100688Table **arg1, u8 *arg2);
void func_84101D54(u8 *arg0);
void func_841027B4(u8 *arg0);
void func_8410291C(u8 *arg0);
void func_841029DC(void);
void func_84102B3C(u8 *record, void *matrix, s32 type);
Gfx * func_84102D38(Gfx *arg0, Gfx **arg1);
void BattleAnim_RegisterAssetTable(S1_arg1_func_80019420* arg0);
void func_8410358C(void);
void func_841036E8(s32 arg0, s16 arg1);
void func_841037A0(S1_MtxF* arg0);
void func_841046E0(u8 *arg0);
void func_8410474C(void);
s32 func_841047A4(u8 *arg0);
u8 * func_841047AC(void);
void func_8410488C(u8 *arg0);
void BattleAnim_SetModelAnimFrame(u8 *arg0, s16 arg1);
void BattleAnim_BindModelAnim(u8 *arg0, s16 arg1);
void BattleAnim_BindModelAnimReversed(u8 *arg0, s16 arg1);
void func_841049B4(u8* arg0);
s32 BattleAnim_IsModelAnimComplete(u8 *arg0);
void func_84104A00(u8 *arg0);
u8 * func_84104F54(u8 *arg0);
s32 func_84104FB0(u8 *arg0);
void func_841050E4(s32 arg0, u8 *arg1);
void func_84105120(void);
void func_841052AC(void);
void func_8410545C(void);
void func_841054D4(void);
void func_841055D8(u8 *arg0);
Vec3f84105880 * func_84105880(Vec3f84105880 *arg0, Vec3f84105880 arg1, Vec3f84105880 arg2);
void func_84105988(u8 *arg0, u8 *arg1);
void func_84105A0C(u8 *arg0);
void func_84105A54(u8 *arg0, u8 *arg1);
void func_84105AD8(u8 *arg0);
void func_84105B20(u8 *arg0, u8 *arg1);
void func_84105B44(u8 *arg0);
void func_84105B58(u8 *arg0, u8 *arg1);
void func_84105B7C(u8 *arg0);
void func_84105B90(u8 *arg0);
void func_84105CA0(u8 *arg0);
#endif
void func_84105CA8(void);
#ifdef VERSION_US
void func_84105CB0(u8 *arg0);
void func_84105CB8(u8 *arg0);
void func_84105CC0(u8 *arg0);
void func_84105CC8(void);
void func_84105CC8_padding(void);
void func_84105CC8_padding2(void);
void func_84105CC8_padding3(void);
#endif
void func_84105CE8(void);
void func_84105CF0(void);
#ifdef VERSION_US
void func_84105CF8(u8 *arg0);
void func_84105D00(void);
u8 * func_84105D40(void);
s16 func_84105E9C(s16 sign, u16 range);
void func_84105F10(ParticleVec3f *pos, ParticleVec3f velocity, f32 scale);
void func_84105FC8(f32 *arg0, s16 arg1, ParticleEulerRange range, u8 *arg4);
void func_841063D8(s16 *rect, s16 mode, RectJitterRange range, s16 keep);
s16 func_84106540(void *arg0, void *arg1, u16 arg2, unsigned long arg3);
void func_841065E0(void *arg0, void *arg1, void *arg2, s16 arg3, f32 arg4);
void func_8410668C(u8 *arg0);
void func_84106AC4(u8 *arg0, u8 *arg1, s32 arg2, f32 arg3);
void func_84106F34(u8 *arg0, u8 *arg1);
void func_84107170(u8 *arg0, u8 *arg1);
void func_841076B8(u8 *root);
s32 func_841077E8(u8 *arg0);
s32 func_84107838(u8 *arg0);
s32 func_841078B8(u8 *arg0);
s32 func_84107948(u8 *arg0);
s32 func_84107998(u8 *arg0);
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
void func_8410878C(s32 arg0, s32 arg1, s32 arg2);
void func_84108974(s32 arg0);
void func_84108AF8(u8 *arg0);
void func_84108CE8(s32 arg0);
void func_841091CC(void);
void func_84109460(s32 arg0);
u32 func_841094A4(void);
s32 BattleAnim_GetSecondaryOwnerSpecies(void);
void func_841094D4(u32 arg0);
u32 func_841094E0(void);
u32 func_841094EC(void);
f32 func_841094F8(void);
f32 func_84109544(void);
f32 func_84109590(void);
f32 func_841095DC(void);
void func_84109630(u8 *arg0, ParticleVec3f *pos);
void func_84109780(void *position);
s32 func_841097E4(s32 arg0);
void func_84109A18(u8 *arg0, ParticleVec3f *pos);
void func_84109B9C(u8 *arg0);
s32 func_84109BC0(s32 arg0, u8 *arg1);
s32 func_84109E18(s32 arg0, u8 *arg1);
s32 func_8410A074(s32 arg0, u8 *node);
s32 func_8410A274(u8 *arg0, s32 arg1);
s32 func_8410A284(s32 arg0, s32 arg1);
s32 func_8410A2A8(s32 arg0, s32 arg1);
void func_8410A444(void);
#endif
void func_8410A600(void);
#ifdef VERSION_US
void func_8410A6A4(void);
s32 func_8410A9D4(s32 arg0, u8 *arg1);
void func_8410A9D4_tail_void(void);
s32 func_8410AE34(s32 arg0, s32 arg1);
void func_8410AF1C(void);
void func_8410AFD4(void);
void func_8410B08C(void);
void func_8410B1CC(void);
void func_8410B224(void);
void func_8410B27C(u8 *arg0, u8 *arg1);
void func_8410B2DC(u8 *arg0, u8 *arg1);
u8 * func_8410B330(u8 *arg0);
void func_8410B594(u8 *arg0);
void func_8410B60C(u8 *arg0, void *arg1, u8 *arg2, u8 *arg3);
void func_8410B704(u8 *arg0, void *arg1, u8 *arg2, u8 *arg3);
void func_8410C304(u8 *arg0, s32 arg1, s32 arg2);
void func_8410C840(u8 *arg0, void *arg1, u8 *arg2, u8 *arg3);
void func_8410CD3C(u8 *arg0, s32 arg1, s32 arg2);
void BattleAnim_UpdateCameraHeightTarget(u8 *arg0, u8 *arg1);
void BattleAnim_ModelDispatch_024(u8 *arg0, s32 arg1);
void func_8410D174(u8 *arg0, void *arg1);
void BattleAnim_AdjustCameraDistanceMild(u8 *arg0, f32 distance, s16 angle_x, s16 angle_y, u8 *origin, u8 *target);
void BattleAnim_AdjustCameraDistanceLowerBands(u8 *arg0, f32 distance, s16 angle_x, s16 angle_y, u8 *origin, u8 *target);
void BattleAnim_AdjustCameraDistanceStrong(u8 *arg0, f32 distance, s16 angle_x, s16 angle_y, u8 *origin, u8 *target);
void BattleAnim_AdjustCameraDistance(u8 *arg0, f32 distance, s16 pitch, s16 angle, u8 *from, u8 *to);
void func_8410E688(u8 *arg0, void *arg1);
void func_8410E7D0(u8 *arg0, void *arg1);
void func_8410E8E4(u8 *arg0, u8 *arg1);
void BattleAnim_ModelDispatch_072(void);
void func_8410F0D0(u8 *arg0, u8 *arg1);
void BattleAnim_ModelDispatch_127(u8 *arg0, u8 *arg1);
void func_8410F3E8(u8 *arg0, void *arg1);
void BattleAnim_ModelDispatch_148(u8 *arg0, s32 arg1);
void BattleAnim_ModelDispatch_149(u8 *arg0, s32 arg1);
void func_8410F78C(u8 *arg0, s32 arg1);
void BattleAnim_ModelDispatch_156(u8 *arg0, s32 arg1);
void BattleAnim_ModelDispatch_134(u8 *arg0, s32 arg1);
void func_8410F92C(u8 *arg0, f32 arg1);
void BattleAnim_ModelDispatch_162(u8 *arg0, s32 arg1);
void BattleAnim_ModelDispatch_163(u8 *arg0, s32 arg1);
void func_8410F9FC(u8 *arg0, s32 arg1);
void BattleAnim_ModelDispatch_170(u8 *arg0, s32 arg1);
void BattleAnim_ModelDispatch_204(u8 *arg0, s32 arg1);
void BattleAnim_ModelDispatch_029(u8 *arg0, s32 arg1);
void BattleAnim_ModelDispatch_030(u8 *arg0, s32 arg1);
void BattleAnim_ModelDispatch_057(u8 *arg0, s32 arg1);
void BattleAnim_ModelDispatch_058(u8 *arg0, s32 arg1);
void BattleAnim_ModelDispatch_064(u8 *arg0, s32 arg1);
void BattleAnim_ModelDispatch_065(u8 *arg0, s32 arg1);
void func_84110118(u8 *arg0, s32 arg1);
void BattleAnim_ModelDispatch_190(u8 *arg0, s32 arg1);
void BattleAnim_ModelDispatch_001(u8 *arg0, s32 arg1);
void BattleAnim_ModelDispatch_078(u8 *arg0, s32 arg1);
void BattleAnim_ModelDispatch_099(u8 *arg0, s32 arg1);
void BattleAnim_ModelDispatch_085(u8 *arg0, s32 arg1);
void BattleAnim_ModelDispatch_106(u8 *arg0, s32 arg1);
void BattleAnim_ModelDispatch_036(u8 *arg0, s32 arg1);
void BattleAnim_ModelDispatch_043(u8 *arg0, s32 arg1);
void BattleAnim_ModelDispatch_218(u8 *arg0, void *arg1);
void func_84110718(u8 *arg0, u8 *arg1);
void BattleAnim_ModelDispatch_079(u8 *arg0, void *arg1);
void BattleAnim_ModelDispatch_191(u8 *arg0, void *arg1);
void BattleAnim_ModelDispatch_184(u8 *arg0, void *arg1);
void BattleAnim_ModelDispatch_093(u8 *arg0, void *arg1);
void BattleAnim_ModelDispatch_113(u8 *arg0, u8 *arg1);
void BattleAnim_ModelDispatch_141(u8 *arg0, s32 arg1);
void BattleAnim_UpdateCameraFromInput(u8 *arg0, u8 *arg1);
void BattleAnim_ModelDispatch_009(u8 *arg0, s32 arg1);
void BattleAnim_ModelDispatch_176(u8 *arg0, s32 arg1);
void BattleAnim_ModelDispatch_022(u8 *arg0, s32 arg1);
void BattleAnim_ModelDispatch_023(u8 *arg0, u8 *arg1);
void BattleAnim_ModelDispatch_015(u8 *arg0, s32 arg1);
void BattleAnim_ModelDispatch_016(u8 *arg0, s32 arg1);
void BattleAnim_ModelDispatch_044(u8 *arg0, void *arg1);
void BattleAnim_ModelDispatch_071(u8 *arg0, void *arg1);
void func_8411123C(u8 *arg0, s32 arg1);
void func_841113F8(s32 arg0, s32 arg1);
void BattleAnim_UpdateAudioProjections(u8 *arg0, u8 *arg1);
void BattleAnim_RunCameraStageCallbacks(u8 *arg0, u8 *arg1);
void BattleAnim_AllocateSideObjects(void);
void func_84111BEC(u8 *arg0);
void func_84111C1C(void);
void func_84111C1C_padding(void);
void func_84111C44(void);
void func_84111C6C(void);
void func_84111DB4(u8 *arg0, s32 arg1);
void func_84111E80(void *arg0, s32 arg1);
void BattleAnim_ClearFinishedEventTrack(u8 *arg0);
s32 func_84111FA4(void *arg0);
void func_8411200C(u8 *arg0);
void func_841120A4(u8 *arg0);
void func_841120AC(u8 *arg0, s32 arg1, s32 arg2);
void func_84112290(u8 *arg0);
void func_841122D4(u8 *arg0);
void func_84112324(u8 *arg0);
s32 func_84112418(u8 *arg0);
void func_84112464(u8 *arg0);
#endif
void func_8411259C(void);
#ifdef VERSION_US
void BattleAnim_RunObjectCallbacks(u8 *arg0);
void func_841126C8(s32 arg0);
void func_84112704(void *arg0);
void BattleAnim_LoadModelResource(u8 *arg0);
void func_8411281C(u8 *arg0);
void func_8411283C(u8 *arg0);
void func_8411293C(u8 *arg0, u8 *arg1, s16 arg2);
void func_841129E8(u8 *arg0, s16 arg1, s32 arg2);
void func_84112A40(u8 *arg0);
void func_84112B44(u8 *arg0);
void BattleAnim_LoadSpecialModel(u8 *arg0);
void func_84112DB8(void);
void func_84112EAC(void *arg0);
void func_84112EDC(u8 *arg0);
void func_84112FD0(u8 *arg0, u16 arg1, F12State arg2, s32 arg3);
void func_84113014(u8 *arg0);
s32 func_84113400(s32 arg0);
s32 func_84113430(s32 arg0);
void func_8411346C(s32 arg0);
void func_841134A0(u8 *arg0);
void func_841134D8(u8 *arg0);
void BattleAnim_LoadSpeciesCameraPreset(u8 *arg0);
void func_841136E8(u8 *arg0);
void func_841137F0(u8 *arg0);
void func_841137F8(u8 *arg0);
void func_8411388C(u8 *arg0);
void func_84113920(u8 *arg0);
s32 func_841139D0(u8 *arg0);
void BattleAnim_Dispatch_001(u8 *arg0);
void BattleAnim_Dispatch_190(u8 *arg0);
void BattleAnim_Dispatch_002(u8 *arg0);
void func_84113D38(u8 *arg0);
void BattleAnim_Dispatch_218(u8 *arg0);
void BattleAnim_ConfigureGuardedCategoryCamera(u8 *arg0);
void func_84114600(void *arg0);
void func_84114678(void *arg0);
void func_84114804(u8 *arg0);
void BattleAnim_Dispatch_015(u8 *arg0);
void func_84114A04(u8 *a);
void BattleAnim_UpdateMoveTimeline(u8 *arg0);
void BattleAnim_Dispatch_017(s32 arg0);
void BattleAnim_Dispatch_043(u8 *arg0);
void func_841155B0(u8 *arg0);
void BattleAnim_Dispatch_044(u8 *arg0);
void BattleAnim_Dispatch_045(s32 arg0);
void BattleAnim_Dispatch_050(u8 *arg0);
void func_84115940(u8 *arg0);
void func_84115988(u8 *arg0);
void BattleAnim_Dispatch_051(u8 *arg0);
void BattleAnim_UpdateBurrowTransition(u8 *arg0);
void BattleAnim_Dispatch_106(u8 *arg0);
void func_84115D4C(u8 *arg0);
void func_84115D98(u8 *arg0);
void BattleAnim_Dispatch_107(u8 *arg0);
void BattleAnim_Dispatch_108(u8 *arg0);
void BattleAnim_Dispatch_057(u8 *arg0);
void func_84116010(u8 *arg0);
void BattleAnim_Dispatch_058(u8 *arg0);
void BattleAnim_Dispatch_059(s32 arg0);
void func_84116410(u8 *arg0);
void func_84116460(u8 *arg0);
void BattleAnim_Dispatch_156(u8 *arg0);
void func_84116604(u8 *arg0);
void func_841166C4(u8 *arg0);
void func_84116808(u8 *arg0);
void func_841168A0(u8 *arg0);
void BattleAnim_Dispatch_113(u8 *arg0);
void BattleAnim_Dispatch_114(u8 *arg0);
void func_84116A3C(u8 *arg0);
void BattleAnim_ConfigureAnimationCamera(u8 *arg0);
void func_84116EB4(u8 *arg0);
void BattleAnim_BeginMoveAnimation(u8 *arg0);
void BattleAnim_InitializeCategoryAction(u8 *arg0);
void func_841175D4(s32 arg0);
void func_84117648(u8 *arg0);
void func_841176E0(void *arg0);
void BattleAnim_UpdateMoveFramesAndCamera(u8 *arg0);
void func_84117880(u8 *arg0);
void func_84117948(s32 arg0);
void func_841179C4(u8 *arg0);
void func_84117A24(u8 *arg0);
void BattleAnim_DispatchActionFeedback(u8 *arg0);
s32 func_84117CAC(void *arg0);
void func_84117CEC(u8 *arg0);
void func_84117DC4(u8 *arg0);
void BattleAnim_UpdateTimedMoveEvents(u8 *arg0);
void func_84118138(u8 *arg0);
void func_841182E0(u8 *a);
void func_8411845C(u8 *arg0);
void func_8411854C(u8 *arg0);
void func_8411862C(u8 *arg0);
void func_84118704(u8 *arg0);
void func_84118754(u8 *arg0);
void func_84118794(u8 *arg0);
void BattleAnim_DispatchAnimationStart(u8 *arg0);
void BattleAnim_Dispatch_064(s32 arg0);
void BattleAnim_DispatchCategoryRecord(u8 *arg0);
void BattleAnim_RefreshCategoryCamera(u8 *arg0);
void BattleAnim_UpdateCategoryActionTimeline(u8 *arg0);
void BattleAnim_Dispatch_197(s32 arg0);
void BattleAnim_DispatchDelayedCategory(u8 *arg0);
void BattleAnim_Dispatch_199(u8 *arg0);
void func_84119630(u8 *arg0);
void func_84119908(u8 *arg0);
void BattleAnim_UpdateModelEventSequence(u8 *arg0);
void BattleAnim_Dispatch_120(s32 arg0);
void BattleAnim_InitializeCategorySequence(u8 *arg0);
void func_84119F24(u8 *arg0);
void BattleAnim_Dispatch_141(s32 arg0);
void BattleAnim_Dispatch_142(u8 *arg0);
void BattleAnim_Dispatch_143(s32 arg0);
void func_8411A310(u8 *arg0);
void func_8411A3D4(void *arg0);
void BattleAnim_Dispatch_036(u8 *arg0);
void BattleAnim_Dispatch_037(u8 *arg0);
void func_8411A544(u8 *arg0);
void func_8411A620(u8 *arg0);
void BattleAnim_Dispatch_225(s32 arg0);
void BattleAnim_Dispatch_226(u8 *arg0);
void BattleAnim_ResetPackedModelState(u8 *arg0);
void BattleAnim_Dispatch_023(u8 *arg0);
void BattleAnim_Dispatch_024(u8 *arg0);
void func_8411A964(u8 *arg0);
void BattleAnim_Dispatch_163(u8 *arg0);
void BattleAnim_Dispatch_164(u8 *arg0);
void BattleAnim_Dispatch_127(s32 arg0);
void func_8411ABAC(u8 *arg0);
void BattleAnim_Dispatch_129(s32 arg0);
void BattleAnim_Dispatch_101(u8 *arg0);
void BattleAnim_Dispatch_099(u8 *arg0);
void func_8411AEA8(u8 *arg0);
void func_8411AF6C(u8 *arg0);
void BattleAnim_Dispatch_092(u8 *arg0);
void func_8411B070(u8 *arg0);
void func_8411B160(u8 *arg0);
void func_8411B1F4(u8 *arg0);
void BattleAnim_Dispatch_079(u8 *arg0);
void BattleAnim_Dispatch_080(u8 *arg0);
void BattleAnim_Dispatch_148(u8 *arg0);
void BattleAnim_Dispatch_149(u8 *arg0);
void func_8411B5A8(u8 *arg0);
void func_8411B710(u8 *arg0);
void func_8411B75C(u8 *arg0);
void BattleAnim_Dispatch_177(u8 *arg0);
void func_8411B898(u8 *arg0);
void func_8411BAB8(u8 *arg0);
void BattleAnim_InitializePackedModelState(u8 *arg0);
void BattleAnim_Dispatch_086(u8 *arg0);
void BattleAnim_UpdateCategoryCameraSequence(u8 *arg0);
void BattleAnim_Dispatch_169(s32 arg0);
void func_8411C310(s32 arg0);
void BattleAnim_UpdateSideTrackViewportTransition(u8 *arg0);
void func_8411C8A0(s32 arg0);
void BattleAnim_Dispatch_184(s32 arg0);
void func_8411C9DC(u8 *arg0);
void BattleAnim_Dispatch_239(s32 arg0);
void func_8411CC2C(s32 arg0);
void BattleAnim_UpdateSideViewportTransition(u8 *arg0);
void BattleAnim_Dispatch_232(s32 arg0);
void BattleAnim_Dispatch_233(s32 arg0);
void BattleAnim_UpdateTimedEffectSequence(u8 *arg0);
void BattleAnim_Dispatch_204(u8 *arg0);
void BattleAnim_Dispatch_205(u8 *arg0);
void BattleAnim_Dispatch_211(u8 *arg0);
void func_8411D388(u8 *arg0);
void BattleAnim_Dispatch_008(u8 *arg0);
void BattleAnim_Dispatch_009(u8 *arg0);
void BattleAnim_Dispatch_246(u8 *arg0);
void BattleAnim_Dispatch_247(s32 arg0);
void func_8411D65C(void);
void BattleAnim_InitializeActorFromSide(u8 *arg0);
void func_8411D9B4(void);
void func_8411DA4C(void);
void BattleAnim_UpdateBothSideCallbacks(void);
void func_8411F598(void);
void func_8411F688(u8 *arg0, s32 arg1);
#endif
void func_8411F710(void);
void func_8411F718(void);
#ifdef VERSION_US
s32 n_alResampleParam(void);
s32 func_8411F770(s32 arg0);
s32 func_8411F794(s32 arg0);
s32 func_8411F7E0(s32 arg0);
s32 func_8411F82C(s32 arg0);
s32 func_8411F878(s32 arg0);
s32 func_8411F8C4(s32 arg0);
void func_8411F90C(s32 arg0, s32 arg1);
void func_8411F94C(void *arg0, void *arg1);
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
void func_8411FEFC(void);
void func_8411FF1C(void);
f32 * func_841202D0(f32 *arg0, f32 *arg1);
s16 * func_841202F0(s16 *arg0, s16 *arg1);
void func_8412063C(void *arg0);
void BattleAnim_InitActorFromActionFlags(u8 *arg0);
void func_84120AC4(void *arg0, void *arg1);
void func_84120E7C(u8 *arg0);
void func_841210CC(s32 arg0);
void func_84121130(void *arg0);
void func_84121260(void *arg0);
void BattleAnim_UpdateStagedTurn(u8 *arg0);
void func_8412142C(u8 *arg0);
void func_841214C0(u8 *arg0);
void func_84121708(u8 *arg0);
void func_84121724(void *arg0);
void func_841217C8(u8 *arg0);
void func_841217E4(u8 *arg0);
void func_841218EC(u8 *arg0);
void BattleAnim_UpdateWideOscillation(u8 *arg0);
void func_84121AB8(void *arg0);
void func_84121B18(u8 *arg0);
void func_84121CAC(u8 *arg0);
void func_84121DE8(u8 *arg0);
void func_8412230C(u8 *arg0);
void func_84122448(u8 *arg0);
void func_84122990(u8 *arg0);
void func_84122998(void *arg0);
void func_84122A04(u8 *arg0);
void BattleAnim_UpdateTerrainPose(u8 *arg0);
void func_84122A78(void *arg0);
void func_84122AB8(u8 *arg0);
void func_84122C94(void *arg0);
void func_84122D74(s32 arg0);
void func_84122DD8(void *arg0);
void BattleAnim_InitSignedRotatedMotion(u8 *arg0);
void func_84123034(u8 *arg0);
void BattleAnim_InitRotatedMotion(u8 *arg0);
void BattleAnim_UpdateRotatedMotion(u8 *arg0);
void BattleAnim_InitAuxiliaryGravityMotion(u8 *arg0);
void BattleAnim_UpdateAuxiliaryGravityMotion(u8 *arg0);
void func_84123828(void *arg0);
void func_84123858(void *arg0);
void func_84123914(u8 *arg0);
void func_8412391C(void *arg0);
void func_841239E0(u8 *arg0);
void func_84123A90(void *arg0);
void func_84123B08(u8 *arg0);
void func_84123CD8(u8 *arg0);
void BattleAnim_UpdateTimedOscillation(u8 *arg0);
void func_84123E74(u8 *arg0);
void func_84123EB0(u8 *arg0);
void BattleAnim_InitMovementByType(u8 *arg0, s32 arg1);
void BattleAnim_UpdateMovementByType(u8 *arg0, s32 arg1);
#endif
void func_841242C0(void);
#ifdef VERSION_US
void func_841242C8(u8 *arg0);
void func_841242D0(u8 *arg0);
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
void func_841255AC(u8 *arg0, u16 arg1, u8 arg2);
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
#endif
void func_841330B4(void);
#ifdef VERSION_US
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
void func_841347A0(void *arg0);
void func_841348C0(void);
void func_84134920(void);
void func_84134944(void);
s32 func_84134968(void);
void Display_QueueFramebufferRequest_fragment79(OSMesg arg0);
s32 func_841349C0(f32 arg0);
s32 func_84134A10(u16 arg0, s16 *arg1, u16 *arg2);
s32 func_84134D04(void);
void func_84134D28(u8 arg0, u8 arg1);
void func_84134E7C(u8 arg0, u8 arg1);
void func_84134EC8(u8 arg0);
void func_84134F0C(u8 arg0, u8 arg1);
void func_84134F50(u8 *arg0, u8 arg1, u8 arg2);
void func_84134FC0(u8 *arg0, u8 arg1, u8 arg2);
void func_84135068(u8 arg0, u8 arg1);
void func_841350AC(u8 arg0, u8 arg1, u8 arg2);
void func_84135284(u8 arg0, u8 arg1);
void func_841352DC(u8 arg0);
void func_841352DC_padding1(void);
void func_841352DC_padding2(void);
void func_84135338(u8 arg0);
s32 func_84135700(void);
s32 func_8413573C(void);
void func_84135808(u8 *arg0);
void func_8413584C(u8 arg0);
void func_84135998(void);
void func_841359D0(void);
void func_84135B8C(u8 arg0, u16 arg1);
void func_84135C78(u8 arg0, s16 arg1, u16 arg2, u16 arg3);
void func_84135CD4(u8 arg0, s16 arg1, u16 arg2, u16 arg3);
s32 func_84135D3C(u8 *arg0, u8 *arg1);
s32 func_84135DD8(u8 arg0, u8 arg1, u8 arg2);
u8 * func_84135E4C(u8 arg0, u8 arg1, u8 arg2);
s32 func_84135F94(u8 *arg0);
s32 func_84136194(u8 arg0, u8 arg1, s16 arg2, u16 arg3, u8 arg4, u8 arg5);
s32 func_84136294(u8 arg0, u8 arg1);
void func_841362C8(u8 arg0);
void func_84136354(u8 arg0);
void func_84136564(void);
void func_84136720(u8 arg0, u8 arg1, s16 arg2);
void func_84136C48(u8 arg0, u8 arg1, s32 arg2, u16 arg3);
void BattleRecord_AdvanceWriteSlot(void);
void func_84136D84(void);
void BattleSnapshot_AdvanceSideChanges(void);
void func_84137404(u8 arg0, u16 arg1);
void func_841374D0(void *arg0);
void func_8413753C(void *arg0);
void func_84137648(void);
void func_841376B0(void *arg0);
s32 func_8413771C(void);
void BattleSnapshot_UpdateDisplay(void);
void BattleSnapshot_ApplySideChanges(u8 *arg0);
void func_84137BD4(void);
void func_84137CA4(void);
void func_84137D04(u8 arg0);
void func_84137DB8(void);
void func_84137ED4(u8 arg0);
void func_84138364(u8 arg0);
void func_841385A8(u8 arg0, u8 arg1);
void func_84138658(void);
s32 func_8413882C(u8 arg0, u8 arg1);
void func_8413A340(u8 arg0);
void func_8413A8C4(u8 arg0);
void func_8413AB2C(u8 arg0, u8 arg1, s8 arg2, u8 arg3);
void func_8413AD98(u8 arg0, u8 arg1, u8 arg2);
void func_8413B08C(u8 arg0, volatile u8 arg1);
void func_8413B254(u8 arg0);
void func_8413BBEC(s32 arg0);
void func_8413BD94(u8 arg0);
void func_8413BE84(s32 arg0);
void func_8413BF58(s32 arg0);
void func_8413C0A4(u8 arg0);
void func_8413C18C(u8 arg0);
void func_8413C3A8(void);
void func_8413C500(void);
void func_8413C7C0(void);
void Battle_UpdatePhase(void);
u8 * func_8413D254(void);
u8 * func_8413D260(void);
void func_8413D37C(void);
void func_8413D6D4(u8 *arg0, u8 *arg1);
void Battle_InitializeSideDisplayStates(void);
void BattleSnapshot_InitializeBuffer(void);
u8 func_8413E2EC(s32 arg0, s32 arg1);
void func_8413E63C(u16 arg0, u16 arg1, u16 arg2, u16 arg3);
void func_8413E6B8(u8 arg0, u8 arg1, u8 arg2, u8 arg3);
void func_8413E728(u8 arg0);
void func_8413E7A8(u8 arg0);
#endif
void func_8413E8DC(void);
#ifdef VERSION_US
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
void func_84140270(void *arg0);
void func_841402FC(void *arg0);
void func_84140474(void *arg0);
void func_84140690(void *arg0);
void func_84140B64(void *arg0);
void func_84140C8C(void *arg0);
void func_84140CFC(void *arg0);
void func_84140D68(u8 *arg0);
void func_84140F1C(void *arg0);
void func_84140F98(void *arg0);
void func_84141020(void *arg0);
void func_841410A0(void *arg0);
void func_8414111C(u8 *arg0);
void func_84141278(void *arg0);
void func_84141538(u8 *arg0);
void func_84141768(void *arg0);
void func_841420A4(void *arg0);
void func_8414216C(u8 *arg0);
void func_841427DC(u8 *state);
void func_84142DCC(void *arg0);
void func_84142E44(void *arg0);
void func_84142EB0(void *arg0);
void func_84142F0C(u8 *arg0);
void func_841430D0(u8 *arg0);
void func_8414327C(u8 *arg0);
void BattlePanel_DrawPartyLevelHpColumns(u8 *state);
void BattlePanel_DrawSelectedLevelHpAndPp(u8 *state);
void func_84143BF4(void *arg0);
void func_84143CF0(void *arg0);
void func_84143D8C(u8 *arg0);
void BattleUi_DrawNameLabel(u16 x, u16 y, u8 kind, u16 id, char *name);
void func_84143FF4(void *arg0);
void func_841440B4(void *arg0);
void BattleUi_DrawNameRow(void *row);
void func_84144A00(void *arg0);
void func_84144A90(void *arg0);
void func_84144B98(void *arg0);
void func_84144BF4(void *arg0);
void func_84144C88(void *arg0);
void BattlePanel_DrawVerticalBorders(u8 *state);
void BattlePanel_DrawColumnAndRowBorders(u8 *state);
void BattlePanel_DrawGridBorders(u8 *state);
void func_84145744(void *arg0);
void func_841457C4(void *arg0);
#endif
void func_84145B24(void);
#ifdef VERSION_US
void func_84145B2C(void *arg0);
void func_8414640C(u8 *arg0);
void func_84146450(u8 *arg0);
void func_84146494(u8 *arg0);
void func_841464D8(u8 *arg0);
void func_84146504(u8 *arg0, u8 arg1);
void func_84146540(u8 *arg0);
void func_841465CC(u8 *arg0);
void func_84146610(u8 *arg0);
void func_841466B0(void *arg0);
void func_84146704(u8 *arg0);
void func_84146748(u8 *arg0);
void func_841467D4(u8 *arg0);
void func_84146808(u8 *arg0);
void func_84146884(u8 *arg0);
void func_841469BC(u8 *arg0);
void func_84146A00(u8 *arg0);
void func_84146A34(u8 *arg0);
void func_84146A74(u8 *arg0);
void func_84146AB8(u8 *arg0);
void func_84146AD4(u8 *arg0);
void func_84146AF0(u8 *arg0);
void func_84146CF8(u8 *arg0);
void func_84146D38(u8 *arg0);
void func_84146D98(u8 *arg0, u8 *arg1);
void func_8414760C(void *arg0, s16 arg1, u8 arg2, s16 arg3);
void func_84147A9C(void *arg0);
void func_84147B20(void *arg0);
void func_84147BA4(u8 *arg0);
void func_84147C9C(u8 *arg0);
void func_84147E50(u8 *arg0);
void func_84147FF4(u8 *arg0);
void func_84148054(void *arg0);
void func_841480C0(u8 *arg0);
void func_84148128(u8 *arg0);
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
void func_841496C0(u8 *arg0);
void func_8414978C(u8 *arg0);
void func_841497E8(void *arg0);
void func_84149928(void *arg0);
void func_84149A50(void *arg0);
void func_84149AC8(void *arg0);
void func_84149C70(void *arg0);
void func_84149D0C(void *arg0);
u8 func_84149E58(u8 *arg0);
s32 func_84149EC8(u8 *arg0);
void func_84149EC8_padding(void);
u8 func_84149F30(u8 *arg0);
void func_84149F74(u8 *arg0);
void func_84149FB8(u8 *arg0);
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
void func_8414A2F0(u8 arg0, volatile u8 arg1);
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
u8 * func_8414C98C(u8 *record);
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
void func_8414EE88(u8 *arg0);
void func_8414EFD0(u8 *arg0);
void func_8414EFF0(u8 *arg0);
#endif
void func_8414F260(void);
#ifdef VERSION_US
void func_8414F268(void *arg0);
void func_8414F2F4(void *arg0);
void func_8414F3FC(void *arg0);
void func_8414F5F0(void *arg0);
void func_8414F618(void *arg0);
void func_8414F668(u8 *arg0);
void func_8414F6D0(void *arg0);
void func_8414F748(void *arg0);
void func_8414F894(s32 arg0);
void func_8414F8B4(s32 arg0);
void func_8414F93C(void *arg0);
void func_8414FA3C(void *arg0);
void func_8414FB24(u8 *arg0);
void BattlePlan_UpdateMoveAccuracy(u8 *plan, u8 side);
void BattlePlan_ScoreSleep(void *plan, u8 side, u8 chance);
void BattlePlan_ScorePoison(u8 *plan, u8 side, u8 move, u8 chance);
void BattlePlan_ScoreBurn(void *plan, u8 side, u8 move, u8 chance);
void BattlePlan_ScoreFreeze(void *plan, u8 side, u8 move, u8 chance);
void BattlePlan_ScoreParalysis(void *plan, u8 side, u8 move, u8 chance);
void BattlePlan_ScoreHaze(u8 *plan, u8 side);
void BattlePlan_AddRampageBonus(u8 *plan, u8 side);
void func_8415132C(void *arg0, u8 arg1);
s32 func_84151498(u8 *arg0);
u8 BattlePlan_CountResistingMoveSlots(u8 side, u8 target_type);
void BattlePlan_AddConversionBonus(u8 *plan, u8 side);
void BattlePlan_AddFlinchBonus(u8 *plan, u8 side, u8 chance);
void func_8415178C(void *arg0, u8 arg1, u8 arg2);
void func_84151838(void *arg0, u8 arg1);
void func_841518D0(void *arg0, u8 arg1, u8 arg2);
void func_84151940(void *arg0, u8 arg1);
void func_84151A5C(void *arg0, u8 arg1);
void func_84151AF4(void *arg0, u8 arg1);
void func_84151CD8(void *arg0, u8 arg1);
void func_84151D3C(void *arg0, u8 arg1);
void func_84151DD4(void *arg0, u8 arg1);
void BattlePlan_AddMimicBonus(u8 *plan, u8 side);
void func_84151F20(void *arg0, u8 arg1);
void BattlePlan_AddLeechSeedBonus(u8 *plan, u8 side);
void func_84152088(void *arg0, u8 arg1);
void func_84152140(void *arg0, u8 arg1);
void func_8415220C(void *arg0, u8 arg1);
void func_84152308(void *arg0, u8 arg1);
void func_841523BC(void *arg0, u8 arg1);
void func_84152408(void *arg0, u8 arg1);
void BattlePlan_AddHealBellBonus(u8 *plan, u8 side);
void BattlePlan_AddStealableItemBonus(u8 *plan, u8 side);
void func_841526CC(void *arg0, u8 arg1);
void func_841528C4(void *arg0, u8 arg1);
void BattlePlan_ScoreCurse(u8 *plan, u8 side);
void func_84152C34(void *arg0, u8 arg1);
s32 BattlePlan_HasOnlyNormalOrFightingMoves(u8 *state);
u8 BattlePlan_CountHitObstacles(u8 side);
void BattlePlan_AddHitObstacleBonus(u8 *plan, u8 side);
void BattlePlan_AddPerishSongBonus(u8 *plan, u8 side);
void BattlePlan_AddSandstormBonus(u8 *plan, u8 side);
void BattlePlan_ScoreEndure(u8 *plan, u8 side);
void func_84153304(s32 arg0, u8 arg1, u8 arg2);
void func_8415335C(void *arg0, u8 arg1);
void func_84153454(void *arg0, u8 arg1);
void BattlePlan_AddBatonPassBonus(u8 *plan, u8 side);
u8 func_84153718(u8 arg0);
void BattlePlan_AddConditionCountBonus(u8 *state, u8 side);
void BattlePlan_AddRainDanceBonus(u8 *plan, u8 side);
void BattlePlan_AddSunnyDayBonus(u8 *plan, u8 side);
s32 BattlePlan_HasUnfavorableStages(u8 *plan, u8 side);
void BattlePlan_AddPsychUpBonus(u8 *plan, u8 side);
void func_841548CC(u8 arg0);
void func_84154AD4(void);
u8 * func_84154B0C(void);
u8 func_84154B18(void);
void func_84154DF8(u8 *arg0, u8 arg1, u8 arg2);
void BattleState_PushSnapshot(void);
void func_84155A1C(void);
void BattleMoveState_RecordMoveAgainstSlot(u8 side, u8 selected, u8 opposing, u8 move);
void BattleMoveState_ApplySelectedMoveEffects(u8 side, u8 move);
u8 func_84155D5C(u8 arg0, u8 arg1, u8 arg2);
void BattleMoveState_RefreshSelectedMoves(u8 side);
void BattleMoveState_CopyPartyStatToRecord(u8 side, u8 slot, u8 stat);
void func_84156510(void);
u8 * func_8415655C(u8 arg0);
#endif
void func_8415680C(void);
#ifdef VERSION_US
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
#endif
void func_84156CB4(void);
#ifdef VERSION_US
s32 func_84156CBC(void);
#endif
void func_84156CC4(void);
#ifdef VERSION_US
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
void Radial20_UpdateNodes(Fragment79RadialState *state);
s32 func_8415DAE4(void);
Gfx * Radial20_Draw(Gfx *display_list);
void RippleGrid16_Initialize(s16 duration);
void RippleGrid16_RecomputeNormal(s32 row, s32 column);
void RippleGrid16_FillVertex(Fragment79GridNode* node, Vtx* vertex);
s32 RippleGrid16_Update(void);
void RippleGrid16_BuildViewMatrix(void);
Gfx* RippleGrid16_Draw(Gfx* display_list);
void PhaseGrid16_Initialize(s16 duration);
void PhaseGrid16_FillVertex(Fragment79PhaseGridNode* node, Vtx* vertex);
s32 PhaseGrid16_Update(void);
void PhaseGrid16_BuildViewMatrix(void);
Gfx* PhaseGrid16_Draw(Gfx* display_list);
void FlatGrid16_Initialize(s16 duration);
void FlatGrid16_FillVertex(Fragment79FlatGridNode* node, Vtx* vertex);
s32 FlatGrid16_Update(void);
void FlatGrid16_BuildViewMatrix(void);
Gfx* FlatGrid16_Draw(Gfx* display_list);
void TexturedRibbonSheet_Init(void);
void TexturedRibbonSheet_Update(f32 arg0, f32 *arg1, f32 arg2);
s32 TexturedRibbonSheet_IsComplete(void);
Gfx* TexturedRibbonSheet_Draw(Gfx* display_list);
void FourStreamTrail_Init(void);
void FourStreamTrail_Update(f32 arg0, f32 *arg1, f32 arg2, f32 arg3);
void FourStreamTrail_UpdateNodeChain(TrailStream *arg0);
s32 FourStreamTrail_IsComplete(void);
Gfx* FourStreamTrail_Draw(Gfx* arg0);
void OwnerLinkedFourStream_Init(void);
void OwnerLinkedFourStream_Update(f32 arg0, f32 *arg1, f32 arg2);
void OwnerLinkedFourStream_UpdateNodeChain(OwnerTrailStream *arg0);
s32 OwnerLinkedFourStream_IsComplete(void);
void OwnerAnchoredFourStream_Init(void);
void OwnerAnchoredFourStream_Update(f32 arg0, f32 *arg1, f32 arg2);
void OwnerAnchoredFourStream_UpdateNodeChain(u8 *data);
s32 func_84165C2C(void);
void TrailEffectPool_Init(void);
void func_8416654C(f32 arg0, f32 *arg1, f32 arg2);
void func_841665D4(TrailPoolRecord *arg0);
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
#endif

#endif // _FRAGMENT79_H_
