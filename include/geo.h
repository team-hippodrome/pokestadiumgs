#ifndef GEO_H
#define GEO_H

/*
 * Scene graph shared by the core renderer and the fragments: the 0x18-byte node header, the node
 * types handled through D_80094924 (one handler per type 0x00-0x1D, //@src/39C70.c), the camera
 * node, the display object drawn by Geo_NodeModelPart and the graph-building commands.
 * The S1_ structs share their layout with the Pokemon Stadium engine.
 */

#include "global.h"
#include "color_adjustment.h"

typedef Vec3s S1_Vec3s;
typedef Vec3f S1_Vec3f;
typedef union S1_Vec2s_s32 S1_Vec2s_s32;
union S1_Vec2s_s32 {
    struct {
        /* 0x0 */ s16 x;
        /* 0x2 */ s16 y;
    };
    s32 xy;
};
typedef Color_RGBA8_u32 S1_Color_RGBA8_u32;
typedef struct S1_GraphNode S1_GraphNode;
typedef struct S1_unk_D_86002F34_00C S1_unk_D_86002F34_00C;
typedef struct S1_unk_D_86002F34_00C_040 S1_unk_D_86002F34_00C_040;
typedef struct S1_unk_D_86002F34_00C_0CC S1_unk_D_86002F34_00C_0CC;
typedef struct S1_unk_D_86002F34_00C_060 S1_unk_D_86002F34_00C_060;
typedef struct S1_unk_D_86002F34_00C_024 S1_unk_D_86002F34_00C_024;
typedef struct S1_unk_D_86002F34_00C_018 S1_unk_D_86002F34_00C_018;
typedef s32 (*S1_func_D_86002F34_000_010)(s32, struct S1_GraphNode*);
struct S1_GraphNode {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ struct S1_GraphNode* unk_04;
    /* 0x08 */ struct S1_GraphNode* unk_08;
    /* 0x0C */ struct S1_GraphNode* unk_0C; // first child; children are linked through unk_04/unk_08
    /* 0x10 */ S1_func_D_86002F34_000_010 unk_10;
    /* 0x14 */ void* unk_14;
};
struct S1_unk_D_86002F34_00C_040 {
    /* 0x00 */ Mtx* mtx;
    /* 0x04 */ f32 l;
    /* 0x08 */ f32 r;
    /* 0x0C */ f32 b;
    /* 0x10 */ f32 t;
    /* 0x14 */ f32 n;
    /* 0x18 */ f32 f;
    /* 0x1C */ f32 scale;
};
struct S1_unk_D_86002F34_00C_0CC {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u16 unk_02;
    /* 0x04 */ S1_Color_RGBA8_u32 color;
    /* 0x08 */ u16 unk_08;
    /* 0x0A */ u16 unk_0A;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ s16 unk_18;
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ u8* texture;
};
struct S1_unk_D_86002F34_00C_024 {
    /* 0x00 */ Mtx* mtx;
    /* 0x04 */ u16 perspNorm;
    /* 0x08 */ f32 fovy;
    /* 0x0C */ f32 aspect;
    /* 0x10 */ f32 near;
    /* 0x14 */ f32 far;
    /* 0x18 */ f32 scale;
};
struct S1_unk_D_86002F34_00C_060 {
    /* 0x00 */ MtxF* p_mtxf;
    /* 0x04 */ MtxF mtxf;
    /* 0x44 */ LookAt* lookat;
    /* 0x48 */ S1_Vec3f eye;
    /* 0x54 */ S1_Vec3f at;
    /* 0x60 */ S1_Vec3f up;
};
struct S1_unk_D_86002F34_00C_018 {
    /* 0x00 */ Vp* vp;
    /* 0x04 */ s16 x;
    /* 0x06 */ s16 y;
    /* 0x08 */ s16 width;
    /* 0x0A */ s16 height;
};
struct S1_unk_D_86002F34_00C {
    /* 0x00 */ S1_GraphNode unk_00;
    /* 0x18 */ S1_unk_D_86002F34_00C_018 unk_18;	//	viewPort
    /* 0x24 */ S1_unk_D_86002F34_00C_024 unk_24;	//	projection
    /* 0x40 */ S1_unk_D_86002F34_00C_040 unk_40;
    /* 0x60 */ S1_unk_D_86002F34_00C_060 unk_60;	//	camera
    /* 0xCC */ S1_unk_D_86002F34_00C_0CC unk_CC;
    /* 0xEC */ char unkEC[0x4];
};
typedef struct S1_unk_D_86002F34_alt2 S1_unk_D_86002F34_alt2;
struct S1_unk_D_86002F34_alt2 {
    /* 0x00 */ S1_GraphNode unk_00;
    /* 0x18 */ S1_GraphNode* unk_18;
};
typedef struct S1_unk_D_86002F34_alt13 S1_unk_D_86002F34_alt13;
struct S1_unk_D_86002F34_alt13 {
    /* 0x00 */ S1_GraphNode unk_00;
    /* 0x18 */ s16 unk_18;
};
typedef struct S1_unk_D_86002F34_alt1 S1_unk_D_86002F34_alt1;
/* Node type 0x04 (GeoNode_CreateType4, drawn by Geo_NodeModelRoot); D_80094910 while its children draw. */
struct S1_unk_D_86002F34_alt1 {
    /* 0x00 */ S1_GraphNode unk_00;
    /* 0x18 */ s16 unk_18;
    /* 0x1A */ u16 unk_1A;
    /* 0x1C */ s8 lightCount;
    /* 0x1D */ s8 unk_1D;
    /* 0x1E */ s8 activeLights;
    /* 0x1F */ s8 extraGeometryMode;
    /* 0x20 */ u32 unk_20;
    /* 0x24 */ Lights7* lights;
};
typedef struct S1_unk_D_86002F34_alt14 S1_unk_D_86002F34_alt14;
struct S1_unk_D_86002F34_alt14 {
    /* 0x00 */ S1_GraphNode unk_00;
};
typedef struct S1_unk_D_86002F34_alt14 S1_unk_D_86002F34_alt15;
typedef struct S1_unk_D_86002F34_alt16 S1_unk_D_86002F34_alt16;
struct S1_unk_D_86002F34_alt16 {
    /* 0x00 */ S1_GraphNode unk_00;
    /* 0x18 */ u32 unk_18;
};
typedef struct S1_unk_D_8690A610 S1_unk_D_8690A610;
typedef struct S1_unk_D_8690A610_018 S1_unk_D_8690A610_018;
typedef union S1_arg1_func_80010CA8 S1_arg1_func_80010CA8;
struct S1_unk_D_8690A610_018 {
    /* 0x00 */ s16 fogNear; // GeoNode_CreateFog's arg2
    /* 0x02 */ s16 fogFar; // GeoNode_CreateFog's arg3
    /* 0x04 */ S1_Color_RGBA8_u32 fogColor;
};
struct S1_unk_D_8690A610 {
    /* 0x00 */ S1_GraphNode unk_00;
    /* 0x18 */ S1_unk_D_8690A610_018 unk_18;
};
typedef struct S1_unk_D_86002F34_alt19 S1_unk_D_86002F34_alt19;
struct S1_unk_D_86002F34_alt19 {
    /* 0x00 */ S1_GraphNode unk_00;
    /* 0x18 */ u8 r;
    /* 0x19 */ u8 g;
    /* 0x1A */ u8 b;
};
typedef struct S1_unk_D_86002F34_alt12 S1_unk_D_86002F34_alt12;
struct S1_unk_D_86002F34_alt12 {
    /* 0x00 */ S1_GraphNode unk_00;
    /* 0x18 */ s16 unk_18;
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ s16 unk_1C;
    /* 0x1E */ s16 unk_1E;
};
typedef struct S1_unk_D_86002F34_alt20 S1_unk_D_86002F34_alt20;
struct S1_unk_D_86002F34_alt20 {
    /* 0x00 */ S1_GraphNode unk_00;
    /* 0x18 */ s16 unk_18;
    /* 0x1A */ s16 unk_1A;
};
typedef struct S1_unk_D_86002F34_alt20 S1_unk_D_86002F34_alt21;
typedef struct S1_unk_D_86002F34_alt5 S1_unk_D_86002F34_alt5;
struct S1_unk_D_86002F34_alt5 {
    /* 0x00 */ S1_GraphNode unk_00;
    /* 0x18 */ S1_Vec3f unk_18;
    /* 0x24 */ S1_Vec3s unk_24;
};
typedef struct S1_unk_D_86002F34_alt22 S1_unk_D_86002F34_alt22;
struct S1_unk_D_86002F34_alt22 {
    /* 0x00 */ S1_GraphNode unk_00;
    /* 0x18 */ S1_Vec3f unk_18;
};
typedef struct S1_unk_D_86002F34_alt6 S1_unk_D_86002F34_alt6;
struct S1_unk_D_86002F34_alt6 {
    /* 0x00 */ S1_GraphNode unk_00;
    /* 0x18 */ S1_Vec3s unk_18;
    /* 0x1E */ S1_Vec3s unk_1E;
    /* 0x24 */ S1_Vec3f unk_24;
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ s16 unk_32;
};
typedef struct S1_unk_D_86002F34_alt7 S1_unk_D_86002F34_alt7;
struct S1_unk_D_86002F34_alt7 {
    /* 0x00 */ S1_GraphNode unk_00;
    /* 0x18 */ Gfx* unk_18;
    /* 0x1C */ s16 unk_1C;
};
typedef struct S1_unk_D_86002F34_alt8 S1_unk_D_86002F34_alt8;
struct S1_unk_D_86002F34_alt8 {
    /* 0x00 */ S1_GraphNode unk_00;
    /* 0x18 */ Gfx* unk_18;
    /* 0x1C */ MtxF unk_1C;
};
typedef struct S1_unk_D_86002F34_alt9 S1_unk_D_86002F34_alt9;
struct S1_unk_D_86002F34_alt9 {
    /* 0x00 */ S1_GraphNode unk_00;
    /* 0x18 */ Gfx* unk_18;
    /* 0x1C */ S1_Vec3f unk_1C;
    /* 0x28 */ f32 unk_28;
};
typedef struct S1_unk_func_80011B94 S1_unk_func_80011B94;
struct S1_unk_func_80011B94 {
    /* 0x00 */ S1_GraphNode unk_00;
    /* 0x18 */ Gfx* displayList; // GeoNode_CreateDisplayList's arg3
};
typedef struct S1_unk_D_86002F34_alt10 S1_unk_D_86002F34_alt10;
struct S1_unk_D_86002F34_alt10 {
    /* 0x00 */ S1_GraphNode unk_00;
    /* 0x18 */ Gfx* unk_18;
    /* 0x1C */ s16 unk_1C;
    /* 0x1E */ s16 unk_1E;
    /* 0x20 */ s16 unk_20;
    /* 0x22 */ u8 unk_22;
    /* 0x24 */ S1_Color_RGBA8_u32 unk_24;
};
typedef struct S1_unk_D_86002F34_alt13 S1_unk_D_86002F34_alt23;
typedef struct S1_unk_D_86002F34_alt24 S1_unk_D_86002F34_alt24;
struct S1_unk_D_86002F34_alt24 {
    /* 0x00 */ S1_GraphNode unk_00;
    /* 0x18 */ s16 unk_18;
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ s16 unk_1C;
    /* 0x1E */ s16 unk_1E;
    /* 0x20 */ s16 unk_20;
    /* 0x22 */ s16 unk_22;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ S1_Color_RGBA8_u32 unk_28;
};
typedef struct S1_unk_D_86002F34_alt3 S1_unk_D_86002F34_alt3;
struct S1_unk_D_86002F34_alt3 {
    /* 0x00 */ S1_GraphNode unk_00;
    /* 0x18 */ s16 unk_18;
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ s32 unk_1C;
};
typedef struct S1_unk_D_800ABCC0_008 S1_unk_D_800ABCC0_008;
typedef struct S1_unk_D_800ABCC0 S1_unk_D_800ABCC0;
struct S1_unk_D_800ABCC0_008 {
    /* 0x00 */ u8 translationKeyCount; // ModelAnim_EvaluateTranslationChannel: ==1 means a static (non-animated) value
    /* 0x01 */ u8 rotationKeyCount;
    /* 0x02 */ u8 scaleKeyCount;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u16 translationBaseIndex; // index into the context's translation value array
    /* 0x06 */ u16 rotationBaseIndex; // packed-bits index into the context's rotation value array
    /* 0x08 */ u16 scaleBaseIndex; // packed-bits index into the context's scale value array
};
struct S1_unk_D_800ABCC0 {
    /* 0x00 */ u8 isActive; // ModelAnim_BeginCurveContext: 1 when curveData != NULL, else 0
    /* 0x01 */ u8 flags; // mirrors curveData->unk_00; bit2 selects 16-bit vs 12-bit packed scale format
    /* 0x02 */ s16 currentFrame;
    /* 0x04 */ S1_unk_D_86002F58_004_000_040_004* curveData;
    /* 0x08 */ S1_unk_D_800ABCC0_008* channels; // per-joint-axis channel descriptors, indexed by ModelAnim_EvaluateJointTransform's arg3
    /* 0x0C */ s16* translationValues; // raw keyframe values, scaled by /1000.0f
    /* 0x10 */ s16* rotationValues; // PackedBits_ReadSigned source
    /* 0x14 */ s16* scaleValues; // PackedBits_ReadSigned source
};
typedef struct S1_unk_func_80016B30_arg0 S1_unk_func_80016B30_arg0;
struct S1_unk_func_80016B30_arg0 {
    /* 0x00 */ S1_Vec3s vec;
    /* 0x06 */ s16 unk_06;
};
typedef struct S1_unk_D_86002F58_004_000_040_raw S1_unk_D_86002F58_004_000_040_raw;
typedef union S1_unk_D_86002F58_004_000_040_raw_08 S1_unk_D_86002F58_004_000_040_raw_08;
union S1_unk_D_86002F58_004_000_040_raw_08 {
    struct {
        s16 unk_00;
        s16 unk_02;
    };
    s32 raw;
};
struct S1_unk_D_86002F58_004_000_040_raw {
    /* 0x00 */ s16 unk_00;
    /* 0x04 */ S1_unk_D_86002F58_004_000_040_004* unk_04;
    /* 0x08 */ S1_unk_D_86002F58_004_000_040_raw_08 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ char unk10[0x2];
    /* 0x12 */ u16 unk_12;
};
typedef struct S1_unk_D_86002F58_004_000_040 S1_unk_D_86002F58_004_000_040;
typedef struct S1_unk_D_86002F58_004_000 S1_unk_D_86002F58_004_000;
typedef struct S1_unk_D_86002F58_004_000_054 S1_unk_D_86002F58_004_000_054;
typedef struct S1_unk_D_86002F58_004_000_0A8 S1_unk_D_86002F58_004_000_0A8;
typedef struct S1_unk_D_86002F58_004_000_054_004 S1_unk_D_86002F58_004_000_054_004;
struct S1_unk_D_86002F58_004_000_040 {
    /* 0x00 */ s16 unk_00;
    /* 0x04 */ S1_unk_D_86002F58_004_000_040_004* unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C; // added to unk_08 per frame; ModelAnim_HasCrossedFrame tests its sign
    /* 0x10 */ char unk10[0x2];
    /* 0x12 */ u16 unk_12;
};
struct S1_unk_D_86002F58_004_000_054 {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ u16 unk_02; // bit 0 set/cleared by func_8003EF60/ModelAnim_ResumeEventTrack
    /* 0x04 */ S1_unk_D_86002F58_004_000_054_004* unk_04;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ u16 unk_0A;
};
struct S1_unk_D_86002F58_004_000_0A8 {
    /* 0x00 */ u16 id; // Geo_NodeAnchor's node->unk_18; GeoRender_FindAnchorPosition searches by it
    /* 0x02 */ u8 unk_02;
    /* 0x04 */ S1_Vec3f position; // translation of the transform on top of the stack at the anchor node
};
struct S1_unk_D_86002F58_004_000 {
    /* 0x000 */ S1_GraphNode unk_000;
    /* 0x018 */ s16 animType; // Model_InitDisplayObject's arg1
    /* 0x01A */ s16 modelId; // Model_InitDisplayObject's arg2; a species id in most battle-scene consumers
    /* 0x01C */ u8 textureMode; // Model_SetEnvMapMode
    /* 0x01D */ u8 materialAlpha; // Model_SetMaterialAlpha
    /* 0x01E */ S1_Vec3s unk_01E;			//	total Rotation
    /* 0x024 */ S1_Vec3f unk_024;			//	global Position
    /* 0x030 */ S1_Vec3f unk_030;			//	scale
    /* 0x03C */ S1_Color_RGBA8_u32 unk_03C;
    /* 0x040 */ S1_unk_D_86002F58_004_000_040 unk_040;
    /* 0x054 */ S1_unk_D_86002F58_004_000_054 unk_054;
    /* 0x060 */ MtxF unk_060;
    /* 0x0A0 */ S1_Color_RGBA8_u32 unk_0A0;    //  vertex color ?
    /* 0x0A4 */ char unk0A4[2];
    /* 0x0A6 */ u8 poolIndex; // stable index into the shared displayObjectPool; GeoRender_RecordAnchorPosition/etc.
    /* 0x0A7 */ u8 anchorCount; // GeoRender_RecordAnchorPosition/FindAnchorPosition; caps at 0xC (12)
    /* 0x0A8 */ S1_unk_D_86002F58_004_000_0A8 anchors[12]; // filled by GeoRender_RecordAnchorPosition, count in anchorCount
};
struct S1_unk_D_86002F58_004_000_054_004 {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ char unk_02[0x2];
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ u16 unk_08;
    /* 0x0A */ u16 unk_0A;
    /* 0x0C */ void* unk_0C;
    /* 0x10 */ void* unk_10;
};
typedef struct S1_unk_D_800ABE00_cmd8 S1_unk_D_800ABE00_cmd8;
typedef struct S1_unk_D_86002F34_000_014 S1_unk_D_86002F34_000_014;
struct S1_unk_D_800ABE00_cmd8 {
    /* 0x00 */ u8 cmd;
    /* 0x04 */ S1_func_D_86002F34_000_010 callback; // GeoNode_SetCallback's arg1
    /* 0x08 */ S1_unk_D_86002F34_000_014* callbackData; // GeoNode_SetCallback's arg2
};
struct S1_unk_D_86002F34_000_014 {
    /* 0x00 */ u8* unk_00;
    /* 0x04 */ u8* unk_04;
};
typedef struct S1_unk_D_800ABE00_cmd9 S1_unk_D_800ABE00_cmd9;
struct S1_unk_D_800ABE00_cmd9 {
    /* 0x00 */ u8 cmd;
    /* 0x01 */ char pad[3];
};
typedef struct S1_unk_D_800ABE00_cmdA S1_unk_D_800ABE00_cmdA;
struct S1_unk_D_800ABE00_cmdA {
    /* 0x00 */ u8 cmd;
    /* 0x04 */ S1_GraphNode* refNode; // GeoNode_CreateWithReference's arg1
};
typedef struct S1_unk_D_800ABE00_cmdB S1_unk_D_800ABE00_cmdB;
struct S1_unk_D_800ABE00_cmdB {
    /* 0x00 */ u8 cmd;
    /* 0x02 */ u16 fovy;
    /* 0x04 */ u16 viewportX;
    /* 0x06 */ u16 viewportY;
    /* 0x08 */ s16 viewportWidth;
    /* 0x0A */ s16 viewportHeight;
    /* 0x0C */ S1_Vec3s lookAt;
    /* 0x12 */ s16 yaw;
    /* 0x14 */ s16 pitch;
    /* 0x16 */ s16 eyeDistance;
};
typedef struct S1_unk_D_800ABE00_cmdC S1_unk_D_800ABE00_cmdC;
struct S1_unk_D_800ABE00_cmdC {
    /* 0x00 */ u8 cmd;
    /* 0x02 */ s16 unk_02;
};
typedef struct S1_unk_D_800ABE00_cmdC S1_unk_D_800ABE00_cmdD;
typedef struct S1_unk_D_800ABE00_cmdC S1_unk_D_800ABE00_cmdE;
typedef struct S1_unk_D_800ABE00_cmdC S1_unk_D_800ABE00_cmdF;
typedef struct S1_unk_D_800ABE00_cmd10 S1_unk_D_800ABE00_cmd10;
struct S1_unk_D_800ABE00_cmd10 {
    /* 0x00 */ u8 cmd;
    /* 0x01 */ u8 r;
    /* 0x02 */ u8 g;
    /* 0x03 */ u8 b;
};
typedef struct S1_unk_D_800ABE00_cmd13 S1_unk_D_800ABE00_cmd13;
struct S1_unk_D_800ABE00_cmd13 {
    /* 0x00 */ u8 cmd;
    /* 0x01 */ u8 r;
    /* 0x02 */ u8 g;
    /* 0x03 */ u8 b;
    /* 0x04 */ s16 fogNear;
    /* 0x06 */ s16 fogFar;
};
typedef struct S1_unk_D_800ABE00_cmd14 S1_unk_D_800ABE00_cmd14;
struct S1_unk_D_800ABE00_cmd14 {
    /* 0x00 */ u8 cmd;
    /* 0x01 */ char pad[0x3];
    /* 0x04 */ s16 pitch; // GeoNode_CreateLight's arg2, scaled (val<<0xF)/180
    /* 0x06 */ s16 yaw; // GeoNode_CreateLight's arg3, scaled (val<<0xF)/180
    /* 0x08 */ u8 r;
    /* 0x09 */ u8 g;
    /* 0x0A */ u8 b;
    /* 0x0B */ u8 a;
};
typedef struct S1_unk_D_800ABE00_cmd18 S1_unk_D_800ABE00_cmd18;
struct S1_unk_D_800ABE00_cmd18 {
    /* 0x00 */ u8 cmd;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
};
typedef struct S1_unk_D_800ABE00_cmd19 S1_unk_D_800ABE00_cmd19;
struct S1_unk_D_800ABE00_cmd19 {
    /* 0x00 */ u8 cmd;
    /* 0x01 */ char pad[0x3];
    /* 0x04 */ s16 nearDistance; // Distance-cull node: children render only when nearDistance <= depth < farDistance
    /* 0x06 */ s16 farDistance;
};
typedef struct S1_unk_D_800ABE00_cmd1A S1_unk_D_800ABE00_cmd1A;
struct S1_unk_D_800ABE00_cmd1A {
    /* 0x00 */ u8 cmd;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ s16 caseIndex; // Switch-case node: walks this many siblings from the first child before dispatching
};
typedef struct S1_unk_D_800ABE00_cmd1B S1_unk_D_800ABE00_cmd1B;
struct S1_unk_D_800ABE00_cmd1B {
    /* 0x00 */ u8 cmd;
    /* 0x01 */ char pad[0x3];
    /* 0x04 */ s16 rotX; // degrees, scaled (val<<0xF)/180
    /* 0x06 */ s16 rotY;
    /* 0x08 */ s16 rotZ;
    /* 0x0A */ S1_Vec3s translation;
};
typedef struct S1_unk_D_800ABE00_cmd1C S1_unk_D_800ABE00_cmd1C;
struct S1_unk_D_800ABE00_cmd1C {
    /* 0x00 */ u8 cmd;
    /* 0x01 */ char pad[0x3];
    /* 0x04 */ u32 scaleX; // Q16 fixed point, /65536.0f
    /* 0x08 */ u32 scaleY;
    /* 0x0C */ u32 scaleZ;
};
typedef struct S1_unk_D_800ABE00_cmd1D S1_unk_D_800ABE00_cmd1D;
struct S1_unk_D_800ABE00_cmd1D {
    /* 0x00 */ u8 cmd;
    /* 0x01 */ u8 partIndex; // GeoNode_CreateAnimatedPart's arg2
    /* 0x02 */ u8 flags; // bit0/bit1 remapped into GeoNode_CreateAnimatedPart's arg3
    /* 0x03 */ u8 animIndex; // GeoNode_CreateAnimatedPart's arg4
    /* 0x04 */ S1_Vec3s rotationA; // GeoNode_CreateAnimatedPart's arg5
    /* 0x0A */ S1_Vec3s rotationB; // GeoNode_CreateAnimatedPart's arg6
    /* 0x10 */ u32 translateX; // Q16 fixed point, /65536.0f
    /* 0x14 */ u32 translateY;
    /* 0x18 */ u32 translateZ;
};
typedef struct S1_unk_D_800ABE00_cmd1E S1_unk_D_800ABE00_cmd1E;
struct S1_unk_D_800ABE00_cmd1E {
    /* 0x00 */ u8 cmd;
    /* 0x01 */ u8 partIndex; // GeoNode_CreateDisplayListPart's arg2
    /* 0x02 */ s16 unk_02; // GeoNode_CreateDisplayListPart's arg4
    /* 0x04 */ Gfx* displayList;
};
typedef struct S1_unk_D_800ABE00_cmd1F S1_unk_D_800ABE00_cmd1F;
struct S1_unk_D_800ABE00_cmd1F {
    /* 0x00 */ u8 cmd;
    /* 0x02 */ s16 modelIndex; // GeoNode_CreateModelPart's arg2
    /* 0x04 */ s16 rotX; // degrees, scaled (val<<0xF)/180
    /* 0x06 */ s16 rotY;
    /* 0x08 */ s16 rotZ;
    /* 0x0A */ S1_Vec3s position;
    /* 0x10 */ s16 scaleX; // /100.0f
    /* 0x12 */ s16 scaleY;
    /* 0x14 */ s16 scaleZ;
    /* 0x16 */ char pad[0x2];
};
typedef struct S1_unk_D_800ABE00_cmd20 S1_unk_D_800ABE00_cmd20;
struct S1_unk_D_800ABE00_cmd20 {
    /* 0x00 */ u8 cmd;
    /* 0x01 */ u8 partIndex; // GeoNode_CreateDisplayListMatrixFromTransform's arg2
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 rotX; // degrees, scaled (val<<0xF)/180
    /* 0x06 */ s16 rotY;
    /* 0x08 */ s16 rotZ;
    /* 0x0A */ S1_Vec3s position;
    /* 0x10 */ Gfx* displayList;
};
typedef struct S1_unk_D_800ABE00_cmd21 S1_unk_D_800ABE00_cmd21;
struct S1_unk_D_800ABE00_cmd21 {
    /* 0x00 */ u8 cmd;
    /* 0x01 */ u8 partIndex; // GeoNode_CreateBillboard's arg2
    /* 0x02 */ S1_Vec3s position;
    /* 0x08 */ u32 scale; // Q16 fixed point, /65536.0f
    /* 0x0C */ Gfx* displayList;
};
typedef struct S1_unk_D_800ABE00_cmd22 S1_unk_D_800ABE00_cmd22;
struct S1_unk_D_800ABE00_cmd22 {
    /* 0x00 */ u8 cmd;
    /* 0x01 */ u8 partIndex; // GeoNode_CreateDisplayList's arg2
    /* 0x04 */ Gfx* displayList;
};
typedef struct S1_unk_D_800ABE00_cmd23 S1_unk_D_800ABE00_cmd23;
struct S1_unk_D_800ABE00_cmd23 {
    /* 0x00 */ u8 cmd;
    /* 0x01 */ u8 colorOverrideFlag; // Geo_NodeShadowTexture: ==1 forces the shadow color to opaque white
    /* 0x02 */ s16 eventFrame; // ModelAnim_GetEventAtFrame's frame arg
    /* 0x04 */ Gfx* displayList;
    /* 0x08 */ s16 textureIndex1; // indexes D_8006F0A0's first texture array when >= 0
    /* 0x0A */ s16 textureIndex2; // indexes D_8006F0A0's second texture array when >= 0
    /* 0x0C */ u8 r;
    /* 0x0D */ u8 g;
    /* 0x0E */ u8 b;
    /* 0x0F */ u8 a;
};
typedef struct S1_unk_D_800ABE00_cmd24 S1_unk_D_800ABE00_cmd24;
struct S1_unk_D_800ABE00_cmd24 {
    /* 0x00 */ u8 cmd;
    /* 0x02 */ s16 anchorId; // GeoNode_CreateAnchor's arg2
};
typedef struct S1_unk_D_800ABE00_cmd26 S1_unk_D_800ABE00_cmd26;
struct S1_unk_D_800ABE00_cmd26 {
    /* 0x00 */ u8 cmd;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ s8 unk_03;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ u8 r;
    /* 0x11 */ u8 g;
    /* 0x12 */ u8 b;
    /* 0x13 */ u8 a;
};

/* Node type 0x0B (GeoNode_CreateLight). */
typedef struct {
    S1_GraphNode node;
    S1_Color_RGBA8_u32 color;
    s16 pitch;
    s16 yaw;
    S1_Vec3s direction;
    u16 pad26;
    u8 red;
    u8 green;
    u8 blue;
    u8 overrideDirection;
} SceneDirectionalLight;

/* Node type 0x0E (GeoNode_CreateModelContext, drawn by Geo_NodeModelContext); D_80094920 while its children draw. */
typedef struct unk_func_800384C0 {
    /* 0x00 */ S1_GraphNode unk_00;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ void *unk_20;
    /* 0x24 */ u8 unk_24;
    /* 0x25 */ u8 unk_25;
    /* 0x26 */ s16 unk_26;
    /* 0x28 */ u16 unk_28;
    /* 0x2C */ void *(*unk_2C)(s32, s32); // cleared by GeoNode_CreateModelContext; fragment 26 callers call it with (0, 0)
} unk_func_800384C0;

typedef struct {
    u32 unknown00;
    u8 transformCount;
    u8 eventCount;
    u8 unknown06[2];
    void **unknown08; // [0] is the model that Model_InitDisplayObject takes
    void **transformTracks;
    void **eventTracks;
    void *unknown14;
    void *unknown18;
} SceneAnimationBank;

/*
 * Model, animation and image buffers loaded for a display object by the scene worker
 * (//@src/41B60.c PokeIcon_AllocLoadContext). Each queue receives the worker's reply for one
 * request kind: queues[0] models (SceneLoader_RequestModelLoad), [1] backgrounds (SceneLoader_RequestResourceListLoad),
 * [2] animations (SceneLoader_RequestAnimationLoad), [3] images (SceneLoader_RequestImageLoad).
 */
typedef struct {
    OSMesgQueue queue;
    OSMesg messages[2];
} SceneLoadQueue;
typedef struct {
    u8 flags;
    u8 pending;
    u8 variant;
    u8 bufferCount;
    void *modelBuffers[2];
    void *backgroundBuffer;
    void *animationBuffers[2];
    void *imageBuffers[2];
    s32 modelBufferSize;
    s32 animationBufferSizes[2];
    s32 modelSize;
    s32 backgroundSize;
    s32 curveSize;
    SceneAnimationBank *loadedModel;
    void *loadedBackground;
    void *loadedCurve;
    u32 unknown44;
    S1_arg1_func_80010CA8 colorAdjust;
    s16 unk_4C; // written from SceneLoadResult.variant (PokeIcon_ApplyResourceLoadResult), compared with it in SceneLoader_RequestModelLoad
    u16 unknown4E;
    SceneLoadQueue queues[4];
} SceneLoadContext;

typedef struct {
    SceneLoadContext *context;
    u8 flags;
    u8 unknown05[3];
    s32 source;
    s32 background;
} SceneBackgroundRequest;

/* Matrix stack of the graph walk (//@src/39C70.c GeoRender_PushMultipliedMatrix): float matrices, their
 * fixed-point copies on top of the stack, and per-level flags. */
typedef struct {
    MtxF matrices[64];
    Mtx *stack[32];
    s8 flags[32];
    s32 top;
} SceneTransformPool;

/* Scale vectors accumulated by the graph walk (GeoRender_PushScale pushes the product with the top). */
typedef struct {
    S1_Vec3f vectors[32];
    s32 top;
} SceneScaleStack;

/*
 * Render state of the graph walk (//@src/39C70.c). Each word is set by the node handler named
 * here while that node's children are drawn, and cleared afterwards.
 */
extern s32 D_80094900;
extern u16 D_80094904; // frame counter, advanced by GeoRender_AdvanceFrameCounter
extern S1_unk_D_86002F34_00C *D_80094908; // camera node: Geo_NodeCamera
extern s32 D_8009490C; // Geo_NodeType3Pass
extern S1_unk_D_86002F34_alt1 *D_80094910; // Geo_NodeModelRoot
extern S1_GraphNode *D_80094914; // Geo_NodeModelPartRoot
extern void *D_80094918;
extern S1_unk_D_86002F58_004_000 *D_8009491C; // display object: Geo_NodeModelPart
extern unk_func_800384C0 *D_80094920; // node of type 0x0E: Geo_NodeModelContext
extern void *D_80094924[]; // handler per node type 0x00-0x1D
extern SceneTransformPool D_80124F68; // its top is also labeled D_80126008
extern SceneScaleStack D_80126010; // its top is also labeled D_80126190


#endif // GEO_H
