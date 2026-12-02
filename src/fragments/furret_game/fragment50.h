#ifndef _FRAGMENT50_H_
#define _FRAGMENT50_H_

#include "global.h"
#include "geo.h"

typedef struct F86200080Node {
    f32 r;
    f32 g;
    f32 b;
    u8 unk_C[4];
    u8 indices[3];
    u8 unk_13;
} F86200080Node;

typedef struct Candidate86200AD4Obj { u8 pad0[0x10]; Vec3f v; u8 pad1[0x2C]; Vec3f p; } Candidate86200AD4Obj;

typedef struct Candidate86200AD4Obj1 { u8 pad0[0x34]; f32 q34; u8 pad38[0x10]; f32 q48; } Candidate86200AD4Obj1;

typedef struct {
    /* 0x00000 */ u8 pad0[0x73BB4];
    /* 0x73BB4 */ u8 order[4];
    /* 0x73BB8 */ u8 unk73BB8;
} unk_func_8620169C;

typedef struct OrientedSideDelta { f32 z, x; } OrientedSideDelta;

typedef struct {
    u8 pad0[0xC];
    f32 vel[3];
    f32 pos[3];
    u8 pad24[0x10];
    f32 radius;
} Body8620218C;

typedef struct {
    u8 pad0[0x73BAC];
    s32 unk73BAC;
} unk_func_86202AC4;

typedef struct unk_func_86202E94 {
    u8 unk_00000[0x72254];
    void *unk_72254[4];
    u8 unk_72264[0x73CB8-0x72264];
    u8 unk_73CB8[4];
    s32 unk_73CBC;
} unk_func_86202E94;

typedef struct {
    u8 pad[0xC];
    s32 flags;
    u8 pad2[0x17C];
} Entry18C;

typedef union F86203B08AlignedDelta {
    f32 v[3];
    f64 alignment;
} F86203B08AlignedDelta;

typedef struct {
    /* 0x00000 */ u8 pad0[0x73BA8];
    /* 0x73BA8 */ s32 unk73BA8;
    /* 0x73BAC */ s32 unk73BAC;
    /* 0x73BB0 */ s32 unk73BB0;
} unk_func_86204A9C;

typedef struct ScenePlayerSelectionPrefix {
    s32 player_index;
    s32 choice;
    s32 pending_choice;
    f32 position[3];
} ScenePlayerSelectionPrefix;

typedef struct SceneDirectionChoice {
    f32 origin[3];
    f32 directions[4][3];
    s16 buttons;
} SceneDirectionChoice;

typedef void *SceneModelResources[4][2];

typedef u8 AuxTextureIds[4];

typedef s32 (*AuxGraphCallback)(s32, struct S1_GraphNode *);

/* Function prototypes */
void func_86200020(s32 arg0);
void func_86200020_padding(void);
void func_862002A4(void);
void func_86200344(s32 arg0, s32 arg1);
void SceneMotion_CreateThreeModels(void);
void func_862006C8(void);
s32 func_86200738(s32 arg0, s32 arg1);
s32 func_86200794(s32 a, SceneDirectionalLight *p);
s32 func_862007FC(s32 arg0, SceneDirectionalLight *arg1);
void func_862007FC_padding(void);
s32 func_86200870(void *arg0);
s32 SceneCollision_TestBoundedPlaneHit(u8 *node, f32 *plane, f32 limit, f32 *first, f32 *second, f32 *third);
void func_86200AD4(Candidate86200AD4Obj *arg0, Candidate86200AD4Obj1 *arg1, Vec3f *arg2, Vec3f *arg3, f32 arg4);
void func_862012F8(void);
void func_86201300(void *arg0, void *arg1);
void func_8620148C(void);
void func_862014B8(s32 arg0, s32 arg1);
void func_86201620(void);
void func_8620169C(void);
void func_862017F8(void *arg0);
void func_86201A58(void);
void func_86201DE4(s32 arg0, s32 arg1);
void func_8620218C(void *a0, void *a1);
void func_86202574(void);
void func_862025E0(void);
void func_862026C8(void);
void func_862028F0(void);
void func_86202AC4(void);
void func_86202C14(void);
void func_86202E94(void);
s32 func_8620392C(void);
void func_86203B08(void);
void SceneMotion_CopyNodePositionsToModels(void);
void func_86203BEC(void);
void SceneMotion_RunSubsteps(void);
void func_86203D50(void);
void SceneFlags_MarkWhenCountsMatch(void);
void func_86203ED8(void);
void func_86203F50(s32 n, s32 x, s32 y, u8 r1, u8 g1, u8 b1, u8 r2, u8 g2, u8 b2);
void func_862040AC(void);
void func_86204A00(void);
void func_86204A9C(void);
void func_86204EB8(void);
void func_86204F20(void);
void func_862052A0(void);
s32 func_86205308(s32 arg0, s32 arg1);
void SceneModel_InitPlayerAttachment(u8 *source, s32 player_index);
void func_862055E8(void);
void func_86205724(s32 index);
void func_8620572C(s32 index, f32 *origin, f32 *direction);
void func_8620573C(f32 *arg0, f32 *arg1);
void SceneMotion_RemoveInwardVelocity(u8 *object, f32 *normal);
void SceneMotion_ResolvePlayerContacts(void);
void SceneModel_StartPlayerAction(s32 player_index);
void SceneModel_SelectPlayerDirection(s32 player_index, s32 choice_index);
void SceneModel_UpdateAnimationState(u8 *metadata);
void SceneModel_UpdateAlternateAnimation(u8 *metadata);
void SceneModel_UpdateAnimatedPosition(void);
void func_86206304(void);
void SceneModel_InitPlayers(void);
void func_86206508(void);
void func_86206790(f32 *arg0, f32 *arg1, s32 *arg2, s32 *arg3);
s32 SceneMotion_ComputeNearbyDirection(f32 *origin, f32 *direction, u8 *object, f32 *output);
s16 SceneInput_SelectScoredDirection(s32 index, s32 rank, f32 threshold);
s16 SceneInput_AdvanceSelectionPhase(s32 index, s32 entry_delay, s32 rank, f32 threshold, s32 release_delay);
s16 SceneInput_UpdateCpuSelection(s32 index);
s16 func_86206EF8(void *arg0, void *arg1);
void SceneModels_SelectAlternateAnimation(void);
void func_8620736C(void);
void func_8620739C(void);
void SceneModels_CreatePairs(void);
void func_862075BC(void);
void SceneAux_UpdatePosition(s32 event, S1_unk_D_86002F58_004_000 *node);
void SceneAux_RenderModel(s32 event, void *node);
void SceneAux_CreateModels(void);
void SceneAux_LoadResources(void);
void Geometry_ComputeLineProjection(f32 *point, f32 *start, f32 *end, f32 *distance, f32 *parameter, Vec3f *closest);
f32 Geometry_ComputePlaneParameter(f32 *plane, f32 *point, f32 *direction);


void func_86200080(s32 arg0, u8 *arg1);
void func_862005B4(s32 arg0, s32 arg1, s32 arg2);
void func_86200C30(s32 baseAddr, void *objv, void *triv, s32 *count, f32 *arg4);
void func_86201418(s32 arg0, s32 arg1, void *arg2);
s32 func_8620157C(s32 arg0);
s32 SceneMotion_IsCrossXZNonnegative(f32 start_x, f32 start_z, f32 end_x, f32 end_z);
void func_86201E70(s32 arg0);
void func_862048B0(void);
void func_86204FEC(void);
void func_862055F0(u8 *arg0, s32 arg1, s32 arg2);
s32 func_8620581C(s32 arg0, u8 *arg1, u8 *arg2);
void func_862070B0(void);
s32 Geometry_IsPointInTriangleXZ(f32 point_x, f32 point_z, f32 first_x, f32 first_z, f32 second_x, f32 second_z, f32 third_x, f32 third_z);

/* Accessed through D_8620E198 in fragment furret_game; fields are the offsets those accesses use. */
typedef struct unk_D_8620E198 {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ u8 unk_60;
    /* 0x61 */ u8 unk_61;
    /* 0x62 */ u8 unk_62;
    /* 0x63 */ char unk_63[0x1];
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ char unk_70[0xC];
    /* 0x7C */ f32 unk_7C;
    /* 0x80 */ char unk_80[0x4];
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ char unk_88[0x6];
    /* 0x8E */ s16 unk_8E;
    /* 0x90 */ s32 unk_90;
    /* 0x94 */ char unk_94[0x38];
    /* 0xCC */ f32 unk_CC;
    /* 0xD0 */ f32 unk_D0;
    /* 0xD4 */ f32 unk_D4;
    /* 0xD8 */ f32 unk_D8;
    /* 0xDC */ f32 unk_DC;
    /* 0xE0 */ f32 unk_E0;
    /* 0xE4 */ u8 unk_E4;
    /* 0xE5 */ char unk_E5[0x3];
    /* 0xE8 */ s32 unk_E8;
    /* 0xEC */ s32 unk_EC;
    /* 0xF0 */ void *unk_F0;
    /* 0xF4 */ void *unk_F4;
    /* 0xF8 */ char unk_F8[0x34];
    /* 0x12C */ void *unk_12C;
    /* 0x130 */ void *unk_130;
    /* 0x134 */ void *unk_134;
    /* 0x138 */ void *unk_138;
    /* 0x13C */ void *unk_13C;
    /* 0x140 */ void *unk_140;
    /* 0x144 */ void *unk_144;
    /* 0x148 */ void *unk_148;
    /* 0x14C */ char unk_14C[0x20];
    /* 0x16C */ void *unk_16C;
    /* 0x170 */ void *unk_170;
    /* 0x174 */ char unk_174[0x4];
    /* 0x178 */ s32 unk_178;
    /* 0x17C */ char unk_17C[0x4];
    /* 0x180 */ void *unk_180;
    /* 0x184 */ char unk_184[0x72738];
    /* 0x728BC */ void *unk_728BC;
    /* 0x728C0 */ char unk_728C0[0x12C0];
    /* 0x73B80 */ void *unk_73B80;
    /* 0x73B84 */ char unk_73B84[0x28];
    /* 0x73BAC */ s32 unk_73BAC;
    /* 0x73BB0 */ s32 unk_73BB0;
    /* 0x73BB4 */ char unk_73BB4[0x8];
    /* 0x73BBC */ s32 unk_73BBC;
    /* 0x73BC0 */ s32 unk_73BC0;
    /* 0x73BC4 */ char unk_73BC4[0xE];
    /* 0x73BD2 */ u8 unk_73BD2;
    /* 0x73BD3 */ char unk_73BD3[0x1];
    /* 0x73BD4 */ s32 unk_73BD4;
    /* 0x73BD8 */ s32 unk_73BD8;
    /* 0x73BDC */ char unk_73BDC[0x10];
    /* 0x73BEC */ s32 unk_73BEC;
    /* 0x73BF0 */ s32 unk_73BF0;
    /* 0x73BF4 */ char unk_73BF4[0x10];
    /* 0x73C04 */ s32 unk_73C04;
    /* 0x73C08 */ s32 unk_73C08;
    /* 0x73C0C */ char unk_73C0C[0xE];
    /* 0x73C1A */ u8 unk_73C1A;
    /* 0x73C1B */ char unk_73C1B[0x9];
    /* 0x73C24 */ s32 unk_73C24;
    /* 0x73C28 */ char unk_73C28[0x94];
    /* 0x73CBC */ s32 unk_73CBC;
    /* 0x73CC0 */ s32 unk_73CC0;
} unk_D_8620E198;
extern unk_D_8620E198 *D_8620E198;
/* Five 0x40-byte direction choices; the byte at +0x3C of the base is read in
   fragment50_266A60.c. */
extern SceneDirectionChoice D_86208F28[5];

#endif // _FRAGMENT50_H_
