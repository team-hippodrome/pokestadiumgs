#ifndef _6E850_H_
#define _6E850_H_

#include "global.h"

#ifdef VERSION_US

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

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} ModelVec3f;

typedef struct {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ ModelVec3f base;
    /* 0x18 */ ModelVec3f offset;
    /* 0x24 */ ModelVec3f color;
    /* 0x30 */ u8 unk_30[0x8];
    /* 0x38 */ u16 drawGroup;
} VertexPosBlend;

typedef struct {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ VertexPosBlend position;
} ModelAnimVertex;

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

typedef struct ModelTransformCmd6E850 {
    /* 0x00 */ s16 targetIndex;
    /* 0x02 */ s16 sourceIndex;
    /* 0x04 */ s16 enableFrom;
    /* 0x06 */ s16 enableTo;
    /* 0x08 */ f32 blendWeight;
} ModelTransformCmd6E850;

typedef struct ModelVertex6E850 {
    /* 0x00 */ s16 jointIndex;
    /* 0x02 */ s16 parentIndex;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ ModelTransformCmd6E850 cmd;
    /* 0x14 */ f32 position[3];
    /* 0x20 */ u8 unk_20[0x30];
} ModelVertex6E850; // size = 0x50

typedef struct {
    /* 0x00 */ ModelVec3f base;
    /* 0x0C */ ModelVec3f offset;
    /* 0x18 */ ModelVec3f color;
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
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ u32 modelSegment;
    /* 0x08 */ u8 unk_08[0x38];
    /* 0x40 */ ModelVertex_8006FF80 mvtx;
} Model_8006FF80;

typedef struct S1_SomeStruct {
    u32 padding[0x0C];
} S1_SomeStruct;

typedef struct S1_Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} S1_Vec3f;

typedef struct S1_PosBlend {
    /* 0x00 */ S1_Vec3f base;
    /* 0x0C */ S1_Vec3f offset;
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
    /* 0x38 */ S1_MtxF* mtx;
} S1_StadiumTransform;

typedef struct S1_ModelTransformCmd {
    /* 0x00 */ s16 targetIndex;
    /* 0x02 */ s16 sourceIndex;
    /* 0x04 */ s16 enableFrom;
    /* 0x06 */ s16 enableTo;
    /* 0x08 */ f32 blendWeight;
} S1_ModelTransformCmd;

typedef struct S1_ModelVertex {
    /* 0x00 */ s16 jointIndex;      // bone / transform index
    /* 0x02 */ s16 parentIndex;     // parent bone index
    /* 0x04 */ s16 childIndex;      // child / next transform
    /* 0x06 */ u16  pad06;
    /* 0x08 */ S1_ModelTransformCmd cmd;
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
    /* 0x158 */ S1_Vec3f position;
    /* 0x164 */ s8 pad164[0xC];
    /* 0x170 */ S1_ModelVertex mvtx;
} S1_StadiumModel;

#endif


/* Function prototypes */
#ifdef VERSION_US
s32 func_8006DC50(s32 arg0);
s32 func_8006DC78(s32 arg0);
f32 Math_FAbs(f32 arg0);
void func_8006DCB8(void);
void func_8006DCB8_padding(void);
void func_8006DCB8_padding2(void);
s16 Model_GetVertexClass(s16 *arg0, s32 arg1);
s16 func_8006DDE8(s16 *arg0, s32 arg1);
s16 func_8006DE08(s16 *arg0, s32 arg1);
s16 func_8006DE34(s16 *arg0, s32 arg1);
#endif
void func_8006DE94(void);
#ifdef VERSION_US
void func_8006E2D0(void *arg0, void *arg1, void *arg2);
void func_8006EA18(u8 *model, u8 *transforms, u8 *out);
void Model_CopyPositionBuffer(void *arg0, void *arg1);
void func_8006EB14_padding(void);
f32 func_8006EF04(f32 *arg0, f32 *arg1);
void func_8006F23C(void *arg0);
void func_8006F658(u8 *arg0, u8 *arg1, f32 arg2);
void Model_OffsetVertexHeightsByClass(u8 *arg0, u8 *arg1, f32 arg2);
void func_8006F9B0(ModelSegmentAnimDesc *segment, ModelAnimVertex *vertices);
s16 ModelRenderer_GetObjectType(void);
void func_8007087C(void);
Gfx * func_80070974(Gfx *arg0);
Gfx * func_80070A4C(Gfx *gfx);
f32 Math_AbsF32(f32 arg0);
void func_80070C14(f32 *arg0, f32 *arg1, f32 *arg2);
void func_80070C68(Mtx *mtx, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6);
void func_80070DEC(f32 *arg0, f32 *arg1);
void func_80070F30(f32 *arg0, f32 *arg1);
void func_80070FDC(f32 arg0[4][4]);
void Gfx_SetCombineMode(Gfx* arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14, s32 arg15, s32 arg16);
#endif
void func_800711A8(void);
#ifdef VERSION_US
s32 func_800711B0(void);
void func_800711EC(s32 arg0);
#endif

#endif // _6E850_H_
