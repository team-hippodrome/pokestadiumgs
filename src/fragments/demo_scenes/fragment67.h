#ifndef _FRAGMENT67_H_
#define _FRAGMENT67_H_

#include "global.h"
#include "geo.h"

typedef struct {
    /* 0x00 */ s32 temp;
    /* 0x04 */ Func80041FA0State state;
} Func82900C40Frame;

typedef struct Fragment67CameraPreset {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ s16 pitch;
    /* 0x0E */ s16 yaw;
    /* 0x10 */ f32 dist;
    /* 0x14 */ u8 unk_14[8];
} Fragment67CameraPreset; // size = 0x1C

typedef struct unk_D_82911E50_Bytes {
    s8 bytes[4];
} unk_D_82911E50_Bytes;

typedef struct unk_D_82911E50_Pair {
    s32 unk_00;
    s32 unk_04;
} unk_D_82911E50_Pair;

typedef struct unk_D_82911E50 {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ unk_D_82911E50_Bytes unk_05;
    /* 0x09 */ unk_D_82911E50_Bytes unk_09;
    /* 0x0D */ s8 unk_0D[8];
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ unk_D_82911E50_Pair *unk_20;
} unk_D_82911E50; // size = 0x24

typedef struct Rec28_82912DB8 {
    /* 0x00 */ s16 startRotationX;
    /* 0x02 */ s16 startRotationYOffset; // subtracted from the Pokemon's yaw
    /* 0x04 */ f32 startDistanceScale; // times the species row's distance (D_82919CE0 + 4)
    /* 0x08 */ s16 rotationX;
    /* 0x0A */ s16 rotationYOffset;
    /* 0x0C */ f32 distanceScale;
    /* 0x10 */ f32 fovy;
    /* 0x14 */ f32 zoomTarget;
    /* 0x18 */ f32 zoomStep;
} Rec28_82912DB8;

typedef struct {
    u8 unk_00[8];
    u8 unk_08[US_JP(0x50, 0x4C)];
} unk_D_82919C14_000;

typedef struct unk_D_82919A88 {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u8 unk_1A;
    /* 0x1B */ u8 unk_1B;
} unk_D_82919A88;

typedef struct {
    f32 unk_00[4];
} Vec4;

typedef struct {
    /* 0x00 */ u8 state; // 0 = reset counter, 1 = advancing, 2 = finished after frame 61
    /* 0x01 */ u8 unk01;
    /* 0x02 */ u8 frame; // passed to the seven interpolation steps in func_82907188
    /* 0x03 */ u8 unk03;
    /* 0x04 */ f32 f04; // D_82919D4C
    /* 0x08 */ f32 f08; // D_82919D50
    /* 0x0C */ f32 f0C, f10, f14, f18; // prim color for the center text
    /* 0x1C */ f32 f1C, f20, f24;      // env color for the center text
    /* 0x28 */ f32 f28, f2C, f30, f34; // prim color for the vertical pair
    /* 0x38 */ f32 f38, f3C, f40;      // env color for the vertical pair
    /* 0x44 */ f32 f44, f48, f4C, f50; // prim color for the horizontal pair
    /* 0x54 */ f32 f54, f58, f5C;      // env color for the horizontal pair
    /* 0x60 */ f32 f60, f64, f68;
    /* 0x6C */ f32 f6C; // alpha of the top text
} F67TextBlock;

typedef struct unk_D_8291A7C0_000_004 {
    /* 0x000 */ u8 unk_000;
    /* 0x001 */ u8 unk_001; // bit 0 set by Model_InitDisplayObject, cleared by ModelRenderer_AttachDisplayObjectTo and ModelRenderer_ClearDisplayObject
    /* 0x002 */ u8 unk_002; // flag bits written by Model_InitDisplayObject
    /* 0x003 */ char unk_003[0x17];
    /* 0x01A */ s16 modelId; // Model_InitDisplayObject's model argument
    /* 0x01C */ u8 unk_01C;
    /* 0x01D */ u8 alpha; // SceneObject_SetMaterialAlpha stores it; Model_InitDisplayObject resets it to 0xFF
    /* 0x01E */ char unk_01E[0x12];
    /* 0x030 */ f32 scale[3]; // func_8290A6F4 sets all three to the SpeciesModel_GetScale factor for the model
    /* 0x03C */ char unk_03C[4];
    /* 0x040 */ s16 animation; // index ModelAnim_SetResourceAnimation compares and rebinds
    /* 0x042 */ char unk_042[0x1E];
    /* 0x060 */ f32 mtx[4][4]; // Model_InitDisplayObject sets identity; Scene67_UpdateRecordTransform stores the record's transform
    /* 0x0A0 */ char unk_0A0[0xC8];
} unk_D_8291A7C0_000_004; // size = 0x168

typedef struct unk_D_8291A7C0_000 {
    /* 0x000 */ s32 loadContext; // PokeIcon_AllocLoadContext(5) result; ModelAnim_SetResourceAnimation's resource
    /* 0x004 */ unk_D_8291A7C0_000_004 model;
    /* 0x16C */ f32 position[3]; // translation Scene67_UpdateRecordTransform builds into model.mtx
    /* 0x178 */ char unk_178[0x18];
    /* 0x190 */ s16 rotation[3]; // angles Scene67_UpdateRecordTransform passes to func_8290A0D0 for the rotation matrix
    /* 0x196 */ char unk_196[2];
    /* 0x198 */ f32 unk_198; // subtracted from the model-dependent height offset in Scene67_UpdateRecordTransform
    /* 0x19C */ char unk_19C[4];
    /* 0x1A0 */ u16 unk_1A0; // frame counter; func_8290CFD8 increments it, func_8290B478 compares record 0's
    /* 0x1A2 */ u8 active; // set by func_8290A5B0/func_8290ABB0; per-frame updates skip records where it is 0
    /* 0x1A3 */ u8 unk_1A3; // unsigned direction-table index copied from D_82913820
} unk_D_8291A7C0_000; // size = 0x1A4

typedef struct unk_D_8291A7C0 {
    /* 0x0000 */ unk_D_8291A7C0_000 records[10];
    /* 0x1068 */ s16 unk_1068; // row of D_82913210 and entry of D_82916B80 used for this scene
    /* 0x106A */ s16 unk_106A;
    /* 0x106C */ char unk_106C[5];
    /* 0x1071 */ u8 unk_1071; // count of records activated by func_8290A5B0 and func_8290ABB0
} unk_D_8291A7C0; // size = 0x1074

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6[4];
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Fragment67Entry;

typedef struct unk_D_8291B880 {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ u8 unk_08[0x38];
} unk_D_8291B880; // size = 0x40

typedef struct {
    /* 0x000 */ f32 position[14][3];
    /* 0x0A8 */ s16 rotation[14][3];
    /* 0x0FC */ f32 unk_0FC[14];
} unk_D_829139C0; // size = 0x134

typedef struct {
    /* 0x00 */ f32 position[3];
    /* 0x0C */ s8 unk_0C;
} unk_D_82913820; // size = 0x10

typedef struct { u16 unk_0; u16 angle; } Scene67Direction;

typedef struct unk_D_8291BC50 {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ u8 unk_06[2];
    /* 0x08 */ u16 unk_08; // state index; func_8290E8D8 loads it with lhu for its switch
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
    /* 0x10 */ u16 unk_10;
    /* 0x12 */ u16 unk_12;
} unk_D_8291BC50;

typedef struct unk_D_8291BC68 {
    s16 unk_00;
    s16 unk_02;
    s16 index;
    u8 unk_06[2];
    s8 text[255];
    s8 revealed[255];
} unk_D_8291BC68;

typedef struct F67DisplayRecord {
    /* 0x00 */ s16 x, y;
    /* 0x04 */ s16 unused04, flags;
    /* 0x08 */ u8 unused08[4];
    /* 0x0C */ s16 selection;
    /* 0x0E */ u8 unused0E[4];
    /* 0x12 */ u8 foreground[3];
    /* 0x15 */ u8 background[3];
} F67DisplayRecord;

typedef struct F67Flow {
    /* 0x00 */ s16 timer;
    /* 0x02 */ s16 done;
    /* 0x04 */ s16 phase;
} F67Flow;

typedef struct F67UiRow {
    /* 0x00 */ s16 width, height;
    /* 0x04 */ s16 panelWidth, panelHeight, offsetX, offsetY;
    /* 0x0C */ s16 secondPanelWidth, secondPanelHeight, secondOffsetX, secondOffsetY;
    /* 0x14 */ s16 secondaryWidth, secondaryHeight;
    /* 0x18 */ s32 iconArchive, iconEntry;
    /* 0x20 */ u8 unused20[0x0C];
    /* 0x2C */ s32 archive, entry, alternateArchive, alternateEntry;
    /* 0x3C */ u8* foreground;
    /* 0x40 */ u8* background;
} F67UiRow;

typedef struct unk_func_8290FDB0 {
    u8 unk_00;
    u8 unk_01[3];
    s32 unk_04;
} unk_func_8290FDB0;

typedef struct F67ColorRow {
    u8* color;
    u8 unused[0x40];
} F67ColorRow;

typedef struct F67TextRow {
    s32 id;
    u8 padding[0x40];
} F67TextRow;

/* Function prototypes */
void func_82900020(s32 arg0, s32 arg1);
void func_829000A0(void);
void func_829000CC(void);
void func_82900168(u8 arg0, u8 arg1, u8 arg2, u8 arg3);
s32 func_8290074C(f32 arg0);
void func_82900798(void);
s32 func_82900BA0(s32 arg0, void *arg1);
s32 func_82900BD0(s32 arg0, void *arg1);
void func_82900E54(void);
void func_82900F80(void);
void func_82900FDC(void);
void func_8290102C(void);
void func_829011D0(void);
void func_829013F8(void);
void func_829014F4(void);
void func_82901510(u8 *arg0);
void func_82901628_padding(void);
void func_829016B0(void);
void func_82901A6C(void);
void func_82901AE0(void);
void func_82901C98(void);
void func_82901DD4(void);
void func_82902024(void);
void func_82902260(void);
void func_82902268(void);
void func_829022E8(s32 arg0);
void func_82902554(void);
void func_8290260C(void);
void func_82902634(void);
void func_8290263C(void);
void func_82902694(void);
void func_82902714(void);
void func_8290298C(void);
void func_8290298C_padding(void);
void func_82903058(u8 *arg0, s32 arg1);
void func_829031F4(void *arg0);
void func_8290325C(void *arg0);
void func_82903298(void *arg0);
void func_829033DC(f32 *arg0, f32 arg1, f32 arg2);
void func_82903444(void);
void func_829034B0(void *arg0);
void func_8290351C(void);
void func_8290379C(void *arg0);
void func_82903BA4(void);
void func_82903CDC(void *arg0);
void func_82903DC0(void *arg0);
void func_82903E70(void *arg0);
void func_82903F54(void *arg0);
void func_82904070(void);
void func_82904160(void);
void func_82904208(void);
void func_829042A4(f32 *arg0, f32 arg1, f32 arg2);
void func_8290430C(u8 *arg0);
void func_829043B4(u8 *arg0);
void func_82904554(void);
s32 func_829045E4(void *arg0, s16 arg1, s16 arg2);
void func_829046A8(void);
void func_82904794(void);
void func_82904824(void *arg0);
void func_829048A0(void *arg0);
void func_82904C28(void *arg0);
void func_82904D78(s32 arg0);
void func_82904E9C(u8 *arg0);
void func_82904F78(u8 *arg0);
void func_82905078(u8 *arg0);
void func_829050C8(void *arg0);
void func_829051AC(void);
void func_829053F8(void);
void func_82905488(void);
void func_829054F8(void);
s32 func_829056A4(void *arg0, void *arg1);
s32 func_829057F0(s32 arg0, SceneDirectionalLight *arg1);
s32 func_82905830(s32 arg0, SceneDirectionalLight *arg1);
s32 func_82905A88(s32 arg0, SceneDirectionalLight *arg1);
s32 func_82905CE4(s32 arg0, u8 *arg1);
s32 func_82905EE4(s32 arg0, u8 *arg1);
s32 func_82905F00(s32 arg0, u8 *arg1);
void func_829060BC(void);
void func_82906164(f32 arg0);
void func_829062B0_padding(void);
u16 func_829063EC(s32 arg0);
void func_82906680(void *arg0);
void func_82906748(void *arg0);
void func_82906808(void);
void func_82906A10(f32 *arg0, f32 *arg1);
void func_82906A2C(f32 *arg0, const f32 *arg1);
void func_82906CC8(s32 arg0);
void func_82906D64(s32 arg0);
void func_82906DFC(s32 arg0);
void func_82906EC4(s32 arg0);
void func_82906F8C(s32 arg0);
void func_82907054(s32 arg0);
void func_8290711C(s32 arg0);
void func_82907188(void);
s32 func_82908270(s32 arg0, SceneDirectionalLight *arg1);
s32 func_82908370(s32 arg0, SceneDirectionalLight *arg1);
s32 func_82908470(s32 arg0, u8 *arg1);
void func_829084DC(void);
void func_82908594(void);
void func_82908608(void);
void func_82908638(void);
void func_8290867C(void);
void func_829086F0(void);
void func_829086F8(void);
void func_829087C0(void);
void func_829087E0(void);
void func_82908800(void);
void func_82908854(void);
void func_8290888C(void);
void func_829088EC(void);
s32 func_82908A54(s32 arg0, s32 arg1);
void func_82908B60(void);
void func_82908BD8(f32 *arg0, f32 *arg1, f32 *arg2, s16 arg3);
void func_82908CF4(f32 *arg0, f32 *arg1, f32 *arg2, s16 arg3);
void func_82908E50(f32 *arg0, f32 *arg1);
void func_82908E6C(f32 *arg0, const f32 *arg1);
void func_82908E90(s32 arg0, s32 arg1);
void func_82909170(s32 arg0, s32 arg1);
void func_8290954C(void);
void func_8290A0B0(s32 model_id, f32 *offset);
void func_8290A0D0(f32 *arg0, u16 *arg1);
void Scene67_DefaultCallback(void);
void func_8290A2FC(void);
void func_8290A358(s32 arg0, u16 arg1);
void func_8290A3C4(s32 arg0, s32 arg1);
void func_8290A6F4(s32 arg0, s32 arg1);
void func_8290ABB0(s32 arg0, s32 arg1);
void func_8290AC2C(s32 arg0, s32 arg1);
void func_8290ACA8(void);
void func_8290ADD0(void);
void func_8290AE3C(void);
void func_8290AEA8(void);
void func_8290AEEC(void);
void func_8290AF50(void);
void func_8290B004(void);
void func_8290B098(void);
void func_8290B184(void);
void func_8290B220(void);
void func_8290B264(void);
s32 func_8290B3BC(void);
s32 func_8290B3E4(void);
s32 func_8290B40C(void);
void func_8290B478(void);
void Scene67_UpdateSpinningMotionNegativeX(void);
void Scene67_UpdateSpinningMotionPositiveX(void);
void Scene67_UpdateModelMotionPositiveX(void);
void Scene67_UpdateModelMotionNegativeX(void);
void func_8290BC84(u8 *arg0, s32 arg1);
void func_8290BCF0(void);
void Scene67_UpdateAlternatingAnimationMotion(void);
void Scene67_UpdateSpinningMotionPositiveY(void);
void Scene67_UpdateSpinningMotionNegativeY(void);
void Scene67_UpdateDepthMotion(void);
void Scene67_UpdateHeadingMotion(void);
void Scene67_UpdateSpinningHeadingMotion(void);
void Scene67_UpdateCountdownFade(void);
void Scene67_UpdateStaggeredAnimations(void);
void func_8290CFD8(void);
void Scene67_UpdateFadeOutSequence(void);
void Scene67_UpdateDirectionalMotion(void);
void func_8290D72C(void);
void BattleAnim_Fragment67Dispatch_045(void);
void BattleAnim_Fragment67Dispatch_001(void);
void BattleAnim_Fragment67Dispatch_005(void);
void BattleAnim_Fragment67Dispatch_009(void);
void BattleAnim_Fragment67Dispatch_013(void);
void BattleAnim_Fragment67Dispatch_017(void);
void BattleAnim_Fragment67Dispatch_021(void);
void BattleAnim_Fragment67Dispatch_025(void);
void BattleAnim_Fragment67Dispatch_029(void);
void BattleAnim_Fragment67Dispatch_033(void);
void BattleAnim_Fragment67Dispatch_037(void);
void BattleAnim_Fragment67Dispatch_041(void);
void func_8290DED4(void);
void func_8290DED4_padding(void);
void func_8290DF6C(void);
void func_8290E014(void);
void func_8290E040(f32* arg0, f32 arg1);
void func_8290E0FC(f32* arg0, f32 arg1);
void func_8290E1D8(f32* arg0, f32 arg1);
void func_8290E2FC(f32 *arg0, Vec3f *arg1, s16 arg2, s32 arg3);
s32 func_8290E438(s32 arg0, s32 arg1);
void func_8290E5F0(void);
void func_8290E6D4(void);
void func_8290E76C(void);
s32 func_8290E81C(void);
void func_8290E8D8(void);
void func_8290EAC0(u8 *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4);
void func_8290EFA0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 *arg4, u8 *arg5, u8 arg6);
void func_8290F36C(void);
void func_8290F42C(void);
void func_8290FA00(void);
void func_8290FA30(void);
void func_8290FA9C(void);
void func_8290FACC(void);
void func_8290FB1C(void);
void func_8290FDB0(s16 arg0);
void func_8290FF14(F67DisplayRecord* state);
void func_82910510(F67DisplayRecord* state, s16 x, s16 y, s32 width, s32 height);
void func_82910740(F67DisplayRecord* state, s32 x, s32 y, s32 width, s32 height);
void func_82910B30(void);
void func_82910FC8(void);
void func_82911418(void);
void func_829115E0(void);
void func_82911850(void);
void func_82911880(void);
void func_829118D4(void);
void func_8291192C(void);
void func_82911974(s16 arg0);


void func_829000F8(u8 arg0, u8 arg1, u8 arg2, u8 arg3);
void func_829001E4(u8 arg0, u8 arg1, u8 arg2, u8 arg3);
void func_82900254(s16 arg0, s16 arg1, u16 arg2, u16 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7);
void func_829007A0(s32 arg0, s16 arg1, u16 arg2, u16 arg3, u16 arg4, u16 arg5, u8 *arg6, s32 arg7, s32 arg8, s32 arg9);
void func_82900C04(s32 arg0);
void func_82900C40(s32 arg0);
void func_82900D78(void);
void func_82900E98(void);
void func_82900EFC(void);
void func_82901554(s16 arg0, s16 arg1, u16 arg2, u16 arg3);
void func_82901628(s16 arg0, s16 arg1, s16 arg2, s16 arg3);
void func_82901BA8(void);
void func_8290299C(u8 arg0);
void func_82902AC0(u8 arg0);
void func_82902FE0(f32 *arg0, f32 *arg1, s16 arg2);
void func_829034D8(void);
void func_829035C4(u8 *arg0);
void func_8290367C(void);
void func_82903808(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4);
void func_82904AC8(u8 *arg0, u16 *arg1, u16 arg2, u16 arg3, u16 arg4, u16 arg5, u16 arg6, u16 arg7, s16 step);
s32 func_82905F40(s32 arg0);
void func_82906170(u8 arg0, u8 arg1, u8 arg2, u8 arg3);
void func_829061CC(s32 arg0, void *arg1, s32 (*arg2)(s32, s32));
void func_829062B0(s32 arg0);
void func_829064D0(s32 arg0, void *arg1);
void func_82906A50(f32 *arg0, f32 *arg1, f32 *arg2, s16 arg3);
void func_82906B6C(f32 *arg0, f32 *arg1, f32 *arg2, s16 arg3);
void func_829084E4(s32 arg0);
void func_82908520(void);
void func_82908640(s32 arg0);
void func_8290894C(void);
void func_82908F60(s32 arg0, s32 arg1);
void func_829090A0(s32 arg0, s32 arg1);
void Scene67_UpdateRecordTransform(s32 index);
void func_8290A5B0(s32 arg0);
void func_8290A81C(s32 arg0);
void func_8290A920(s32 arg0, s32 arg1);
void func_8290AB10(s32 arg0);
void func_8290E2A8(void);
void func_8290FE04(s16 arg0);
void func_82910258(void);


extern Rec28_82912DB8 D_82912DB8[];
extern s32 D_829188A4;
extern s32 D_8291A380;
extern unk_D_8291A7C0_000_004 D_8291A388[3];
extern s16 D_8291B85C;
extern s16 D_8291B85E;
extern s16 D_8291B860;

/* Accessed through D_82919C14 in fragment demo_scenes; fields are the offsets those accesses use. */
typedef struct unk_D_82919C14 {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
} unk_D_82919C14;
extern unk_D_82919C14 *D_82919C14;

/* Accessed through D_829188A0 in fragment demo_scenes; fields are the offsets those accesses use. */
typedef struct unk_D_829188A0 {
    /* 0x00 */ char unk_00[0x1C];
    /* 0x1C */ s16 unk_1C;
    /* 0x1E */ s16 unk_1E;
    /* 0x20 */ s16 unk_20;
    /* 0x22 */ s16 unk_22;
    /* 0x24 */ char unk_24[0x8];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ char unk_30[0x4];
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ char unk_3C[0x6C];
    /* 0xA8 */ s32 unk_A8;
    /* 0xAC */ s32 unk_AC;
    /* 0xB0 */ s32 unk_B0;
    /* 0xB4 */ f32 unk_B4;
    /* 0xB8 */ f32 unk_B8;
    /* 0xBC */ f32 unk_BC;
} unk_D_829188A0;
extern unk_D_829188A0 *D_829188A0;

/* Accessed through D_82919C38 in fragment demo_scenes; fields are the offsets those accesses use. */
typedef struct unk_D_82919C38 {
    /* 0x00 */ char unk_00[0x2C];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ char unk_30[0x78];
    /* 0xA8 */ f32 unk_A8;
    /* 0xAC */ f32 unk_AC;
    /* 0xB0 */ f32 unk_B0;
    /* 0xB4 */ char unk_B4[0x4];
    /* 0xB8 */ f32 unk_B8;
} unk_D_82919C38;
extern unk_D_82919C38 *D_82919C38;

/* Accessed through D_82919A08 in fragment demo_scenes; fields are the offsets those accesses use. */
typedef struct unk_D_82919A08 {
    /* 0x00 */ char unk_00[0x1];
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ char unk_02[0x26];
    /* 0x28 */ f32 unk_28;
} unk_D_82919A08;
extern unk_D_82919A08 *D_82919A08;

#endif // _FRAGMENT67_H_
