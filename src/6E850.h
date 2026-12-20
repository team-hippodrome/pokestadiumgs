#ifndef _6E850_H_
#define _6E850_H_

#include "global.h"

typedef struct {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ s16 count;
    /* 0x0E */ u8 unk_0E[0x2];
} VertexNormalCounter;

typedef struct unk_func_8006E1C8 {
    u32 unk_00[8];
} unk_func_8006E1C8;

typedef struct ModelTransformCmd6E850 {
    /* 0x00 */ s16 targetIndex;
    /* 0x02 */ s16 sourceIndex;
    /* 0x04 */ s16 enableFrom;
    /* 0x06 */ s16 enableTo;
    /* 0x08 */ f32 blendWeight;
} ModelTransformCmd6E850;

typedef struct {
    /* 0x00 */ Vec3f unk_00;
    /* 0x0C */ Vec3f base;
    /* 0x18 */ Vec3f offset;
    /* 0x24 */ Vec3f color;
    /* 0x30 */ s16 unk_30;
    /* 0x32 */ s16 unk_32;
    /* 0x34 */ u8 unk_34;
    /* 0x35 */ u8 pad_35;
    /* 0x36 */ u16 unk_36;
    /* 0x38 */ u16 drawGroup;
    /* 0x3A */ s16 unk_3A;
} VertexPosBlend; // size = 0x3C

typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ u8 pad_06[2];
    /* 0x08 */ ModelTransformCmd6E850 unk_08;
    /* 0x14 */ VertexPosBlend position;
} ModelAnimVertex; // size = 0x50

typedef struct {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s16 vertexCount;
    /* 0x06 */ u16 triangleCount;
    /* 0x08 */ u32 indexSegment;
    /* 0x0C */ u8 unk_0C[0x4];
    /* 0x10 */ u32 tableSegment; // vertex-class table read by Model_GetVertexClass
    /* 0x14 */ u32 remapSegment;
} ModelSegmentAnimDesc;

typedef struct BlendWeight1F { f32 t; } BlendWeight1F;

typedef struct Copy60 { s32 words[15]; } Copy60;

typedef struct ModelVertex6E850 {
    /* 0x00 */ s16 jointIndex;
    /* 0x02 */ s16 parentIndex;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ ModelTransformCmd6E850 cmd;
    /* 0x14 */ f32 position[3];
    /* 0x20 */ u8 unk_20[0x30];
} ModelVertex6E850; // size = 0x50

typedef struct {
    /* 0x00 */ Vec3f base;
    /* 0x0C */ Vec3f offset;
    /* 0x18 */ Vec3f color;
    /* 0x24 */ s16 texS;
    /* 0x26 */ s16 texT;
    /* 0x28 */ u8 alpha;
    /* 0x29 */ u8 pad29;
    /* 0x2A */ u16 disabled;
    /* 0x2C */ u16 drawGroup;
    /* 0x2E */ s16 nextIndex;
} VtxPosBlend_8006FF80;

typedef struct {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ VtxPosBlend_8006FF80 position;
} ModelVertex_8006FF80; // size = 0x50

typedef struct {
    /* 0x00 */ u16 type;
    /* 0x02 */ u16 nodeCount;
    /* 0x04 */ u16 vertexCount;
} ModelSegment_8006FF80;

typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ u32 modelSegment;
    /* 0x08 */ unk_func_8006E1C8 unk_08;
    /* 0x28 */ u8 pad_28[0x18];
    /* 0x40 */ ModelVertex_8006FF80 mvtx;
} Model_8006FF80;

typedef struct unk_func_8007074C_arg0 {
    /* 0x00 */ u8 pad_00[0x1A];
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ u8 pad_1C;
    /* 0x1D */ u8 unk_1D;
} unk_func_8007074C_arg0;

typedef struct unk_func_8007074C_state {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ u8 pad_08[4];
    /* 0x0C */ Model_8006FF80 *unk_0C[3];
} unk_func_8007074C_state;

typedef struct S1_SomeStruct {
    u32 padding[0x0C];
} S1_SomeStruct;

typedef struct S1_PosBlend {
    /* 0x00 */ Vec3f base;
    /* 0x0C */ Vec3f offset;
} S1_PosBlend;

typedef struct S1_ModelSegment {
    /* 0x00 */ u16 type;
    /* 0x02 */ u16 nodeCount;
    /* 0x04 */ u16 vertexCount;
    /* 0x06 */ u16 triangleCount;
    /* 0x08 */ u32 indexSegment;
    /* 0x0C */ u32 childIndexSegment; // Model_BuildVertexRuntimeData: -1-terminated per-vertex child-index lists
    /* 0x10 */ u32 tableSegment;
    /* 0x14 */ u32 remapSegment;
    /* 0x18 */ u32 vertexSegment;
    /* 0x1C */ Gfx* displayList;
} S1_ModelSegment;

typedef struct S1_StadiumTransform {
    /* 0x00 */ s32  unk_00;
    /* 0x04 */ f32  maxDist;
    /* 0x08 */ f32  x0;
    /* 0x0C */ f32  y0;
    /* 0x10 */ f32  z0;
    /* 0x14 */ f32  x1;
    /* 0x18 */ f32  y1;
    /* 0x1C */ f32  z1;
    /* 0x20 */ f32  x2;
    /* 0x24 */ f32  y2;
    /* 0x28 */ f32  z2;
    /* 0x2C */ f32  x3;
    /* 0x30 */ f32  y3;
    /* 0x34 */ f32  z3;
    /* 0x38 */ MtxF* mtx;
} S1_StadiumTransform;

typedef struct S1_ModelVertex {
    /* 0x00 */ s16 jointIndex;      // bone / transform index
    /* 0x02 */ s16 parentIndex;     // parent bone index
    /* 0x04 */ s16 childIndex;      // child / next transform
    /* 0x06 */ u16  pad06;
    /* 0x08 */ ModelTransformCmd6E850 cmd;
    /* 0x14 */ u8   pad14[0xC];
    /* 0x20 */ f32 linkDistance; // Model_LinkNearestVertices: compared against a distance threshold to find nextIndex
    /* 0x24 */ u8  pad24[0x40];
    /* 0x64 */ S1_PosBlend position;   // base + animated offset
    /* 0x7C */ f32 colorR;          // vertex color (float)
    /* 0x80 */ f32 colorG;
    /* 0x84 */ f32 colorB;
    /* 0x88 */ s16 texS;            // texture coordinate S
    /* 0x8A */ s16 texT;            // texture coordinate T
    /* 0x8C */ u8  alpha;           // vertex alpha
    /* 0x8D */ u8  pad8D;
    /* 0x8E */ u16 disabled;      // enable / visibility / animation flags
    /* 0x90 */ s16 drawGroup;       // render group / material group
    /* 0x92 */ s16 nextIndex;       // linked-list / chain index
} S1_ModelVertex;

typedef struct S1_StadiumModel {
    /* 0x00 */  s16 unk_00;
    /* 0x02 */  s16 transformCount; // Model_ApplyVertexTransforms/LinkNearestVertices loop bound
    /* 0x04 */  S1_StadiumTransform transforms[5];
    /* 0x130 */ u32 modelSegment;
    /* 0x134 */ s8 pad134[0x24];
    /* 0x158 */ Vec3f position;
    /* 0x164 */ s8 pad164[0xC];
    /* 0x170 */ S1_ModelVertex mvtx;
} S1_StadiumModel;

/* Function prototypes */
s32 Model_GetAnimVertexOffset(s32 arg0);
s32 func_8006DC78(s32 arg0);
f32 Math_FAbs(f32 arg0);
void func_8006DCB8(void);
void func_8006DCB8_padding(void);
void func_8006DCB8_padding2(void);
s16 Model_GetVertexClass(s16 *arg0, s32 arg1);
s16 Model_GetVertexJoint(s16 *arg0, s32 arg1);
s16 Model_GetVertexMergeClass(s16 *arg0, s32 arg1);
s16 Model_GetVertexTargetClass(s16 *arg0, s32 arg1);
void func_8006DE94(void);
void Model_RebuildVertexData(void *arg0, void *arg1, void *arg2);
void Model_InitializeVertexPositions(u8 *model, u8 *transforms, u8 *out);
void Model_CopyPositionBuffer(void *arg0, void *arg1);
void func_8006EB14_padding(void);
f32 Model_GetVertexBaseDistance(f32 *arg0, f32 *arg1);
void Model_BuildTransformCommands(void *arg0);
void Model_OffsetVertexHeights(u8 *arg0, u8 *arg1, f32 arg2);
void Model_OffsetVertexHeightsByClass(ModelSegmentAnimDesc *segment, ModelAnimVertex *vertices, f32 yOffset);
void Model_ApplyVertexOffsets(ModelSegmentAnimDesc *segment, ModelAnimVertex *vertices);
s16 ModelRenderer_GetObjectType(void);
void ModelRenderer_UpdateModel(void);
Gfx * ModelRenderer_Draw(Gfx *arg0);
Gfx * ModelRenderer_SetupSlotColors(Gfx *gfx);
f32 Math_AbsF32(f32 arg0);
void Math_NormalizeXYZ(f32 *arg0, f32 *arg1, f32 *arg2);
void Mtx_BuildTranslatedDirectionRotation(Mtx *mtx, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6);
void MtxF_TransposeRotation(f32 *arg0, f32 *arg1);
void MtxF_GetScale(f32 *arg0, f32 *arg1);
void Model_StripMatrixRotation(f32 arg0[4][4]);
void Gfx_SetCombineMode(Gfx* arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14, s32 arg15, s32 arg16);
void func_800711A8(void);
s32 func_800711B0(void);
void func_800711EC(s32 arg0);


s16 Model_GetVertexMatrixClass(s16 *arg0, s32 arg1);
void Model_Initialize(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4);
void Model_ExtrapolateVertexPosition(f32 *src, f32 *dst, f32 totalTime, f32 elapsed, f32 stiffness);
void Model_ApplyLinkSpringWithOffset(f32 *src, f32 *dst, f32 totalTime, f32 elapsed, f32 stiffness);
void Model_UpdateVertexPositions(void *arg0, f32 (*arg1)[4]);
void Model_WriteVtxBuffer(Model_8006FF80 *model, Vtx *vtxBuf);
Gfx * Model_Draw(Gfx *arg0, void *arg1, s32 arg2);
void Vec3f_CrossProductComponents(f32 a0, f32 a1, f32 a2, f32 a3, f32 a4, f32 a5, f32 *o0, f32 *o1, f32 *o2);

#endif // _6E850_H_
