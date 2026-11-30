#ifndef _FRAGMENT67_H_
#define _FRAGMENT67_H_

#include "global.h"

#ifdef VERSION_US

typedef union { s32 word; s8 bytes[4]; } Func80041FA0State;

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

typedef struct Fragment67TextureHeader {
    u16 width, height;
    u8 format, size;
    u16 unk_06;
} Fragment67TextureHeader;

typedef struct Fragment67Rgba {
    u8 r, g, b, a;
} Fragment67Rgba;

typedef struct Rec28_82912DB8 {
    /* 0x00 */ char pad0[8];
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ char pad10[4];
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
} Rec28_82912DB8;

typedef struct {
    u8 unk_00[8];
    u8 unk_08[0x50];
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

typedef struct GfxImage {
    /* 0x00 */ u16 fmt;
    /* 0x02 */ u16 size;
    /* 0x04 */ u16 width;
    /* 0x06 */ u16 height;
    /* 0x08 */ u8 *img_p;
    /* 0x0C */ void *depth_p;
} GfxImage;

typedef struct S1_unk_D_86002F58_004_000_010_024 {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ char unk02[0x6];
    /* 0x08 */ struct S1_unk_D_86002F58_004_000_004* unk_08;
} S1_unk_D_86002F58_004_000_010_024;

typedef union S1_arg1_func_80010CA8 {
    struct {
        /* 0x00 */ s16 unk_00;
        /* 0x02 */ s8 unk_02;
        /* 0x03 */ s8 unk_03;
    };
    u32 raw;
} S1_arg1_func_80010CA8;

typedef struct S1_unk_D_86002F58_004_000_010 {
    /* 0x00 */ u8 configFlags; // PokeIcon_AllocFramebuffers's arg0: bit0=frame-load enabled, bit1=background-load enabled, bit2=double-buffered, bit3=quad-buffered
    /* 0x01 */ u8 pendingFlags; // bit0=frame load pending, bit1=background load pending (PokeIcon_RequestFrameLoad/RequestBackgroundLoad/ApplyLoadResult)
    /* 0x02 */ u8 activeVariant; // index into framebuffers[], flipped by configFlags bit2 in PokeIcon_RequestFrameLoad
    /* 0x04 */ s32 framebuffers[1]; // declared size undersells - up to 5 entries when configFlags bit3 is set (PokeIcon_AllocFramebuffers)
    /* 0x08 */ char pad8[0x10];
    /* 0x18 */ s32 backgroundBuffer; // PokeIcon_RequestBackgroundLoad's poolPtr
    /* 0x1C */ s32 frameResultSize; // PokeIcon_ApplyLoadResult's case 1: poolSize
    /* 0x20 */ s32 backgroundResultSize; // case 2: poolSize
    /* 0x24 */ S1_unk_D_86002F58_004_000_010_024* lastLoadedFragment; // case 1: result; PokeIcon_RequestFrameLoad reuses the load if this matches the requested species
    /* 0x28 */ s32 backgroundResult; // case 2: result
    /* 0x2C */ S1_arg1_func_80010CA8 colorAdjust; // cached alongside lastLoadedFragment for the reuse check
    /* 0x30 */ OSMesgQueue frameQueue;
    /* 0x48 */ OSMesg frameMsgBuf;
    /* 0x4C */ char pad4C[0x4];
    /* 0x50 */ OSMesgQueue backgroundQueue;
    /* 0x68 */ OSMesg backgroundMsgBuf;
    /* 0x6C */ char pad6C[0x4];
} S1_unk_D_86002F58_004_000_010;

typedef struct S1_unk_D_86002F58_004_000_004 {
    /* 0x00 */ struct S1_unk_D_86002F58_004_000_004* unk_00[4];
    /* 0x10 */ struct S1_unk_D_86002F58_004_000_00C* unk_10;
    /* 0x14 */ S1_unk_D_86002F58_004_000_010* unk_14;
} S1_unk_D_86002F58_004_000_004;

typedef struct S1_unk_D_86002F58_004_000_00C_028 {
    /* 0x00 */ char pad0[4];
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 unk_05;
    /* 0x06 */ char pad6[6];
    /* 0x0C */ s32* unk_0C;
    /* 0x10 */ s32* unk_10;
} S1_unk_D_86002F58_004_000_00C_028;

typedef S1_unk_D_86002F58_004_000_00C_028* (*S1_unk_D_86002F58_004_000_00C_028_func)(s32, s32);

typedef struct S1_unk_D_86002F58_004_000_00C {
    /* 0x00 */ S1_unk_D_86002F58_004_000_004 unk_00;
    /* 0x18 */ char unk_18[0x10];
    /* 0x28 */ S1_unk_D_86002F58_004_000_00C_028_func unk_28;
} S1_unk_D_86002F58_004_000_00C;

typedef struct S1_unk_D_86002F58_004_000_000 {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ struct S1_unk_D_86002F58_004_000_000* unk_04;
    /* 0x08 */ struct S1_unk_D_86002F58_004_000_000* unk_08;
    /* 0x0C */ S1_unk_D_86002F58_004_000_00C* unk_0C;
    /* 0x10 */ S1_unk_D_86002F58_004_000_010* unk_10;
    /* 0x14 */ s32 unk_14;
} S1_unk_D_86002F58_004_000_000;

typedef struct S1_Vec3s {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
    /* 0x4 */ s16 z;
} S1_Vec3s;

typedef struct S1_Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} S1_Vec3f;

typedef union S1_Color_RGBA8_u32 {
        u8 r, g, b, a;
    u32 rgba;
} S1_Color_RGBA8_u32;

typedef struct S1_unk_D_86002F58_004_000_040_004 {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ char unk02[0x2];
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ u16 unk_08;
    /* 0x0A */ u16 unk_0A;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ u32 unk_14;
    /* 0x18 */ u32 unk_18;
} S1_unk_D_86002F58_004_000_040_004;

typedef struct S1_unk_D_86002F58_004_000_040 {
    /* 0x04 */ S1_unk_D_86002F58_004_000_040_004* unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x10 */ char unk10[0x2];
    /* 0x12 */ u16 unk_12;
} S1_unk_D_86002F58_004_000_040;

typedef struct S1_unk_D_86002F58_004_000_054_004 {
    /* 0x02 */ char unk_02[0x2];
    /* 0x0C */ void* unk_0C;
    /* 0x10 */ void* unk_10;
} S1_unk_D_86002F58_004_000_054_004;

typedef struct S1_unk_D_86002F58_004_000_054 {
    /* 0x04 */ S1_unk_D_86002F58_004_000_054_004* unk_04;
    /* 0x08 */ s16 unk_08;
} S1_unk_D_86002F58_004_000_054;

typedef float S1_MtxF_t[4][4];

typedef struct S1_unk_D_86002F58_004_000_0A8 {
    /* 0x04 */ S1_Vec3f unk_04;
} S1_unk_D_86002F58_004_000_0A8;

typedef struct {
    f32 unk_00[4];
} Vec4;

typedef struct {
    u8 r, g, b, a;
} Fragment67Color;

typedef float MtxF_t[4][4];

typedef struct { f32 x, y, z; } Vec3f;

typedef struct { s16 x, y, z; } Vec3s;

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

#endif

typedef struct unk_D_8291A7C0_000_004 {
    /* 0x000 */ u8 unk_000;
    /* 0x001 */ u8 unk_001; // bit 0 set by func_8003F114, cleared by func_8003F03C and func_8003F1DC
    /* 0x002 */ u8 unk_002; // flag bits written by func_8003F114
    /* 0x003 */ char unk_003[0x17];
    /* 0x01A */ s16 modelId; // func_8003F114's model argument
    /* 0x01C */ u8 unk_01C;
    /* 0x01D */ u8 alpha; // func_8003F4DC stores it; func_8003F114 resets it to 0xFF
    /* 0x01E */ char unk_01E[0x12];
    /* 0x030 */ f32 scale[3]; // func_8290A6F4 sets all three to the func_8004B888 factor for the model
    /* 0x03C */ char unk_03C[4];
    /* 0x040 */ s16 animation; // index ModelAnim_SetResourceAnimation compares and rebinds
    /* 0x042 */ char unk_042[0x1E];
    /* 0x060 */ f32 mtx[4][4]; // func_8003F114 sets identity; Scene67_UpdateRecordTransform stores the record's transform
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

#ifdef VERSION_US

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

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} SplineControlPoint;

#endif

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

#ifdef VERSION_US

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

#endif


/* Function prototypes */
#ifdef VERSION_US
void func_82900020(s32 arg0, s32 arg1);
void func_829000A0(void);
void func_829000CC(void);
void func_82900168(u8 arg0, u8 arg1, u8 arg2, u8 arg3);
s32 func_8290074C(f32 arg0);
#endif
void func_82900798(void);
#ifdef VERSION_US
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
#endif
void func_82902260(void);
#ifdef VERSION_US
void func_82902268(void);
void func_829022E8(s32 arg0);
void func_82902554(void);
void func_8290260C(void);
#endif
void func_82902634(void);
#ifdef VERSION_US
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
#endif
void func_82904554(void);
#ifdef VERSION_US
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
s32 func_829057F0(s32 arg0, u8 *arg1);
s32 func_82905830(s32 arg0, u8 *arg1);
s32 func_82905A88(s32 arg0, u8 *arg1);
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
s32 func_82908270(s32 arg0, u8 *arg1);
s32 func_82908370(s32 arg0, u8 *arg1);
s32 func_82908470(s32 arg0, u8 *arg1);
#endif
void func_829084DC(void);
#ifdef VERSION_US
void func_82908594(void);
void func_82908608(void);
#endif
void func_82908638(void);
#ifdef VERSION_US
void func_8290867C(void);
#endif
void func_829086F0(void);
#ifdef VERSION_US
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
void func_8290E2FC(f32 *arg0, SplineControlPoint *arg1, s16 arg2, s32 arg3);
s32 func_8290E438(s32 arg0, s32 arg1);
void func_8290E5F0(void);
void func_8290E6D4(void);
void func_8290E76C(void);
s32 func_8290E81C(void);
void func_8290E8D8(void);
void func_8290EAC0(u8 *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4);
void func_8290EFA0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 *arg4, u8 *arg5, u8 arg6);
#endif
void func_8290F36C(void);
#ifdef VERSION_US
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
#endif

#endif // _FRAGMENT67_H_
