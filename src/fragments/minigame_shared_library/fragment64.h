#ifndef _FRAGMENT64_H_
#define _FRAGMENT64_H_

#include "global.h"

typedef union { u8 rgba[4]; u32 word; } unk_func_87F01110_color;

typedef struct F2340Node {
    u8 pad_00[4];
    struct F2340Node *prev;
    struct F2340Node *next;
} F2340Node;

typedef struct {
    u8 pad_00[0xC];
    F2340Node *child;
} F2340State;

typedef struct {
    s32 count;
    u8 pad_04[4];
    u8 *items;
} F2684State;

typedef struct unk_func_87F0277C {
    struct unk_func_87F0277C *unk_00;
    struct unk_func_87F0277C *unk_04;
    void (*unk_08)(void);
    u32 unk_0C;
    u8 unk_10[12];
    s32 unk_1C;
} unk_func_87F0277C;

typedef struct S1_GraphNode S1_GraphNode;

typedef struct {
    f32 mf[4][4];
} unk_87F02F00_matrix;

typedef struct unk_func_87F0328C {
    f32 unk_00;
    s32 unk_04;
    void *unk_08;
    u8 mode;
    u8 unk_0D;
    u16 unk_0E;
    u32 environment;
    u32 primitive;
    f32 unk_18;
    s16 unk_1C;
    u8 unk_1E[2];
    f32 unk_20;
    f32 unk_24;
    f32 unk_28;
    s32 unk_2C;
    f32 unk_30;
} unk_func_87F0328C;

typedef struct unk_func_87F0339C {
    u8 unk_00[16];
    Color_RGBA8 environment;
    Color_RGBA8 primitive;
} unk_func_87F0339C;

typedef struct unk_func_87F04018 {
    f32 unk_00;
    s32 unk_04;
    void *unk_08;
    u8 unk_0C;
    u8 unk_0D;
    u16 unk_0E;
    Color_RGBA8 environment;
    f32 unk_14;
    f32 unk_18;
    u16 unk_1C;
    u8 unk_1E[2];
} unk_func_87F04018;

typedef struct {
    s8 unk0;
    s8 unk1;
    u8 unk2[2];
    s32 unk4;
    s8 unk8;
    s8 unk9;
    s8 unkA;
    s8 unkB;
    s8 unkC;
    u8 unkD[3];
    s32 unk10;
    s32 unk14;
    s32 unk18;
} Entry;

typedef struct F64TextureExtent { u16 width, height; } F64TextureExtent;

typedef struct F64RectMetrics { s16 width; s16 height; s32 stepX; s32 stepY; } F64RectMetrics;

struct unk_func_87F06804 {
    u32 unk_0;
};

typedef struct {
    u8 bpp;
    u8 pad1;
    u16 count;
    u16 step;
} F64Rec;

typedef struct {
    u16 width;
    u16 height;
    u8 fmt;
    u8 siz;
} F64Image;

typedef struct unk_func_87F08A94 {
    u8 unk_00;
    u8 unk_01;
    u16 unk_02;
    u16 unk_04;
    u8 unk_06[2];
    f32 unk_08;
    f32 unk_0C;
} unk_func_87F08A94;

typedef struct {
    s8 record;
    u8 pad[7];
    f32 arg2;
    f32 arg3;
} Func87F08D6C_Local;

typedef struct {
    u16 first;
    u16 second;
    u8 third;
    u8 fourth;
} Func87F08E7C_Record;

typedef struct { u8 bytes[0x6C0]; } Fragment64ModelSpan;

typedef struct { u16 enabled:1; u16 other:15; } Fragment64CounterState;

typedef struct { u8 counts[18]; Fragment64CounterState state; u8 rest[4]; } Fragment64CounterRow;

typedef struct {
    s32 mode;
    f32 x, y, width, velocity;
    Color_RGBA8 color;
    s32 frame;
} Fragment64MotionState;

typedef struct {
    u8 unk_00[10];
    s16 unk_0A;
} Fragment64ModelPosition;

typedef struct {
    s32 resource_ids[4];
    Fragment64ModelPosition * model_one;
    Fragment64ModelPosition * model_two;
    Fragment64ModelPosition * model_three;
    Fragment64ModelPosition * default_model;
    s32 unk_20;
    Fragment64ModelPosition * model;
    f32 y, velocity;
    s32 wait_frames, elapsed_frames, flags;
    Fragment64MotionState panel;
    u8 input[12];
} Fragment64PanelState;

typedef struct TreeNode_80050428 TreeNode_80050428;

typedef struct {
    /* 0x00 */ s32 orientation;
    /* 0x04 */ s16 x;
    /* 0x06 */ s16 y;
    /* 0x08 */ s16 *bounds;
} Fragment64BarLayout;

typedef struct {
    /* 0x00 */ u8 unk_00[2];
    /* 0x02 */ u16 flags;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ s16 x;
    /* 0x0A */ s16 y;
    /* 0x0C */ u8 unk_0C[0x14];
    /* 0x20 */ Fragment64BarLayout *layout;
    /* 0x24 */ u16 textureId;
    /* 0x26 */ u16 textureIndex;
    /* 0x28 */ u8 unk_28[4];
    /* 0x2C */ Color_RGBA8 prim;
    /* 0x30 */ Color_RGBA8 env;
} Fragment64BarNode;

typedef struct TargetGraphNode TargetGraphNode;

typedef s32 (*TargetGraphCallback)(s32, TargetGraphNode *);

typedef struct {
    u8 *entries[0x1B0];
} func_87F0AD98Row;

typedef union SlotPanelColor {
    struct {
        u8 r;
        u8 g;
        u8 b;
        u8 a;
    } channels;
    u32 packed;
} SlotPanelColor;

typedef struct SlotPanelBackground {
    u16 width;
    u16 height;
    SlotPanelColor color;
} SlotPanelBackground;

typedef struct unk_func_87F0C000 {
    f32 unk_00;
    f32 unk_04;
    f32 unk_08;
    f32 unk_0C;
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
    u16 unk_1C;
    u16 unk_1E;
} unk_func_87F0C000;

typedef struct unk_87F0C0FC {
    f32 unk_00;
    f32 unk_04;
    f32 unk_08;
    f32 unk_0C;
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
    s16 unk_1C;
    s16 unk_1E;
} unk_87F0C0FC;

typedef struct {
    u8 unk_00[12];
    Vec3f unk_0C;
    f32 unk_18;
    s16 unk_1C;
    s16 unk_1E;
    s32 unk_20;
    s32 unk_24;
    s32 unk_28;
    Vec3f unk_2C;
    f32 unk_38;
    f32 unk_3C;
    f32 unk_40;
    f32 unk_44;
    f32 unk_48;
    f32 unk_4C;
    f32 unk_50;
    f32 unk_54;
    f32 unk_58;
} unk_func_87F0C358;

typedef struct FadeTimer {
    /* 0x00 */ s32 elapsed;
    /* 0x04 */ s32 limit;
    /* 0x08:31 */
    u32 active : 1;
    /* 0x08:30 */
    u32 pending : 1;
    u32 reserved : 30;
} FadeTimer;

typedef struct { u8 *value; } Func87F0D44CArg;

typedef struct unk_func_87F0D48C {
    s32 unk_00;
    void *unk_04;
    u8 *unk_08;
} unk_func_87F0D48C;

typedef struct {
    f32 unk_00;
    f32 unk_04;
    f32 unk_08;
} unk_func_87F0D96C_024;

typedef struct {
    s16 unk_00;
    s16 unk_02;
    s16 unk_04;
} unk_func_87F0D96C_01E;

typedef struct unk_func_87F0D96C {
    u8 unk_00[20];
    struct unk_func_87F0D96C_014 *unk_14;
    u8 unk_18[6];
    unk_func_87F0D96C_01E unk_1E;
    unk_func_87F0D96C_024 unk_24;
    unk_func_87F0D96C_024 unk_30;
    unk_func_87F01110_color unk_3C;
} unk_func_87F0D96C;

typedef struct unk_func_87F0D96C_014 {
    s32 unk_00;
    unk_func_87F0D96C *unk_04;
    u8 *unk_08;
} unk_func_87F0D96C_014;

typedef struct State {
  s32 value;
  s32 unused;
  s32 count;
  s32 limit;
  u8 index;
  u8 mode;
  u8 active : 1;
  u8 other : 7;
} State;

typedef struct unk_func_87F0E660_00 {
    u8 unk_00[0x5C];
} unk_func_87F0E660_00;

typedef struct unk_func_87F0E660_678 {
    u8 unk_00[0x10];
} unk_func_87F0E660_678;

typedef struct unk_func_87F0E660 {
    /* 0x000 */ unk_func_87F0E660_00 unk_000[18];
    /* 0x678 */ unk_func_87F0E660_678 unk_678[3];
    /* 0x6A8 */ u8 unk_6A8[0x18];
} unk_func_87F0E660; // size = 0x6C0

typedef struct {
    void *unk_00[12];
    struct {
        u8 unk_00[0x5C];
    } unk_30[18];
    u8 unk_6A8[0x18];
} Elem;

typedef struct unk_func_87F0EE0C {
    u8 unk_000[1704];
    u8 unk_6A8[16];
    u8 unk_6B8_7 : 1;
    u8 unk_6B8_6 : 1;
    u8 unk_6B8_5 : 6;
    u8 unk_6B9[7];
} unk_func_87F0EE0C;

typedef struct unk_func_87F0EFA0 {
    /* 0x000 */ u8 unk_000[18][0x5C];
    /* 0x678 */ u8 unk_678[0x40];
    /* 0x6B8 */ u32 unk_6B8_7 : 1;
                u32 unk_6B8_6 : 1;
                u32 unk_6B8_29_0 : 30;
    /* 0x6BC */ u8 unk_6BC[4];
} unk_func_87F0EFA0; // size = 0x6C0

typedef struct unk_func_87F0F2B8_Item {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ s8 unk_30;
    /* 0x31 */ u8 unk_31[0x2B];
} unk_func_87F0F2B8_Item; // size = 0x5C

typedef struct unk_func_87F0F2B8 {
    /* 0x000 */ unk_func_87F0F2B8_Item items[18];
    /* 0x678 */ u8 unk_678[0x40];
    /* 0x6B8 */ u32 unk_6B8_flag : 1;
    /* 0x6BC */ u8 unk_6BC[4];
} unk_func_87F0F2B8; // size = 0x6C0

typedef struct {
    u8 pad_0000[0x2184]; s32 unk_2184; u8 pad_2188[0x1E]; u16 unk_21A6;
    u8 pad_21A8[0x16]; u16 unk_21BE; u8 pad_21C0[0x16]; u16 unk_21D6;
    u8 pad_21D8[0x16]; u16 unk_21EE;
} State_87F0F480;

/* Function prototypes */
void fragment64_main(s32 value);
void func_87F00030(void);
void func_87F00138(void);
void func_87F003F8(s32 arg0, s32 arg1);
void func_87F00534(f32 arg0, f32 arg1);
void func_87F00688(void);
u32 func_87F006AC(void);
s32 func_87F006BC(void);
void func_87F0085C(void);
u32 func_87F00930(void);
void func_87F012BC(s32 arg0, void *arg1);
void func_87F014C4(s32 arg0, s32 arg1);
void func_87F01870(void *arg0);
void func_87F01934(void);
void func_87F019A4(void);
void func_87F019F0(void);
s32 func_87F01A40(void);
void func_87F01D44(void);
void func_87F01F34(s32 arg0);
s32 func_87F02104(void);
void func_87F02340(F2340State *arg0);
void func_87F02388(void *arg0);
void func_87F023B0(void *arg0, F2684State *arg1);
void func_87F0242C(void *arg0);
void func_87F024CC(void);
void func_87F0277C(void *arg0);
s32 func_87F02800(s32 arg0, u8 *arg1);
s32 func_87F02878(s32 arg0, s32 arg1);
void func_87F029B8(s32 arg0, u8 arg1);
void func_87F02CB0(s32 arg0, s32 arg1);
void * func_87F0328C(u8 *arg0, s32 arg1, f32 x, f32 y, f32 z, f32 scale, s32 arg6);
void func_87F0339C(s32 arg0, void *arg1);
void func_87F034CC(void);
void func_87F03700(s32 arg0, s32 arg1);
s32 func_87F03730(s32 arg0, u8 *arg1);
void func_87F039F0(s32 arg0, s32 arg1);
void func_87F03B8C(void);
void func_87F03BB0(u8 *arg0, s32 arg1);
void func_87F03EDC(u8 *arg0, u8 *arg1);
u8 * func_87F03F38(u8 *arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, s32 arg6);
void func_87F04018(s32 arg0, s32 arg1);
s32 func_87F04260(s32 arg0, s32 arg1);
s32 func_87F042D0(s32 arg0, s32 arg1);
void func_87F0455C(void);
void func_87F04894(void);
void func_87F05204(Gfx **arg0);
void func_87F05930(Gfx **arg0);
void func_87F05BC8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_87F05C0C(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_87F05C50(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void func_87F05C98(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void func_87F06094(f32 *arg0, u16 *arg1);
void func_87F061D0(void);
void func_87F061F0(void);
void func_87F06240(s16 x, s16 y, f32 scaleX, f32 scaleY, s32 digit);
void func_87F06430(f32 *arg0, s32 arg1);
s32 func_87F064DC(s32 arg0, s32 arg1);
s32 func_87F064EC(s32 arg0);
s32 func_87F065B4(s32 move, s32 base, u8 *item);
void func_87F06804(u8 *node, struct unk_func_87F06804 color);
void func_87F0691C(s32 kind, u8 *node);
void func_87F06AA8(s32 kind, u8 *node);
void func_87F06D24(s32 kind, u8 *node);
void func_87F0785C(u8 *arg0);
void func_87F07FE8(u8 *arg0);
s32 func_87F08208(u8 *arg0);
s32 func_87F08280(F64Rec *arg0, s32 arg1, F64Image *arg2, u8 *arg3, Vtx *arg4, s32 arg5);
void func_87F088EC(Vtx *vtx, f32 s, f32 t, f32 x_offset, f32 y_offset, f32 scale, u16 *image_size);
s32 func_87F08A94(unk_func_87F08A94 *arg0, u16 *arg1);
void func_87F08C08(s8 *arg0, void *arg1);
s32 func_87F08DF8(void *arg0, f32 arg1, f32 arg2, s32 arg3);
void func_87F08EEC(u16 arg0, u16 arg1, u8 arg2, u8 arg3, f32 arg4, f32 arg5, s32 arg6);
s32 func_87F08F58(s32 arg0, s32 arg1);
void func_87F09040(void);
void Fragment64_IncrementMatchingCounters(u8 *root, s32 slot);
void func_87F09870(s32 *arg0);
void func_87F0989C(void *arg0);
void Fragment64_AdvancePanelAnimation(Fragment64MotionState *state);
void Fragment64_DrawExpandingPanel(Fragment64MotionState *state);
void func_87F09EBC(u8 *arg0, s32 arg1);
void Fragment64_StartPlayerPanel(Fragment64PanelState *state, u8 *root, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
s32 Fragment64_UpdateBounceAndConfirm(Fragment64PanelState *state);
void func_87F0A5BC(void *arg0);
void func_87F0A5F0(s32 arg0);
s32 func_87F0A61C(void);
void func_87F0A66C(u8 *arg0, u32 *arg1, u32 *arg2);
void func_87F0A91C(s32 arg0, u8 *arg1);
void func_87F0ACDC(void *arg0, s32 arg1, void *arg2, s32 arg3);
s32 func_87F0AD98(func_87F0AD98Row *arg0, s32 arg1, s32 arg2);
void func_87F0ADE0(u8 *arg0, u32 count);
u8 * func_87F0AEC0(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void func_87F0AF4C(u8 *arg0);
s32 func_87F0AFD0(u8 *arg0, f32 *arg1, f32 *arg2, s16 *rotation);
void func_87F0B0FC(void *arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4);
void func_87F0B154(void *arg0);
void func_87F0B18C(u8 *arg0);
void func_87F0B1A4(u8 *arg0, f32 *arg1, f32 arg2, f32 arg3, f32 arg4, s32 arg5, s32 arg6);
void func_87F0B24C(u8 *arg0, f32 *arg1, f32 arg2, f32 arg3, f32 arg4, s32 arg5, s32 arg6);
void func_87F0B2F4(u8 *arg0, f32 *arg1, f32 arg2, f32 arg3, f32 arg4, s32 arg5, s32 arg6);
u32 func_87F0B4AC(void *state, f32 *arg1, f32 *arg2, s16 *arg3);
void func_87F0BD10(void);
void func_87F0BD30(u8 *arg0, u16 arg1, u16 arg2, s32 arg3);
void func_87F0BD48(SlotPanelBackground *arg0);
void func_87F0C000(unk_func_87F0C000* arg0);
void func_87F0C094(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, s16 arg5, s16 arg6);
void func_87F0C0FC(unk_87F0C0FC *arg0);
void func_87F0C3EC(unk_func_87F0C358 *arg0);
void func_87F0C650(void *arg0);
void func_87F0C694(void *arg0, s32 arg1);
s32 func_87F0C6F4(FadeTimer* timer);
void func_87F0C7B0(FadeTimer* unused);
void func_87F0C88C(FadeTimer* timer);
void func_87F0C930(FadeTimer* timer);
void func_87F0C980(void);
void func_87F0C9D0(s32 arg0);
void func_87F0CA30(void);
void func_87F0CA58(void);
void func_87F0CA68(s32 arg0, void *arg1, u8 *arg2);
void func_87F0CB24(void);
void func_87F0CB58(void);
void func_87F0CB68(void);
u8 * func_87F0D1A0(u8 *arg0);
void func_87F0D1A8(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4);
void func_87F0D44C(u8 *arg0);
void func_87F0D48C(u8 *arg0, void *arg1, void *arg2);
void func_87F0D5B8(u8 *arg0);
void func_87F0D600(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4, f32 arg5);
s32 func_87F0D96C(s32 arg0, unk_func_87F0D96C *arg1);
void func_87F0DA08(s32 arg0, s32 arg1);
void func_87F0DB3C(u8 *arg0, s32 arg1, unk_func_87F0D96C *source);
void func_87F0DBE0(u8 *arg0, s32 arg1);
void func_87F0DBFC(u8 *arg0, s32 arg1, u8 arg2, s32 arg3);
void func_87F0DC3C(u8 *arg0);
void func_87F0DFB4(u8 *arg0);
u16 func_87F0E39C(u8 *arg0, s32 arg1, s32 arg2);
void func_87F0E504(u8* arg0, u8* arg1);
s32 func_87F0E524(u8 *arg0, u8 *arg1, s32 arg2);
s32 WidgetTree_RunMessagePanelSilent_fragment64(u8 *arg0, u8 *arg1);
s32 func_87F0E610(u8 *arg0, u8 *arg1);
s32 func_87F0E630(u8 *arg0, u8 *arg1);
s8 func_87F0E650(u8 *arg0);
void func_87F0E660(unk_func_87F0E660 *arg0);
void func_87F0EE0C(unk_func_87F0EE0C *arg0);
void func_87F0EECC(void);
void func_87F0EFA0(unk_func_87F0EFA0 *arg0, u8 arg1, s32 arg2);
void func_87F0F118(void);
void func_87F0F1C0(void *arg0, s32 arg1);
void func_87F0F234(s32 arg0, s8 *arg1);
s32 func_87F0F2B8(unk_func_87F0F2B8 *ports, s32 port);
void func_87F0F390(void *arg0);
void func_87F0F3E4(void *arg0);
void StageLoader_UpdateSegments(void);
u32 func_87F0F468(void);
s32 func_87F0F480(State_87F0F480 *arg0);


void func_87F005F0(f32 arg0, f32 arg1);
s32 func_87F01110(s32 arg0, u8 *arg1);
s32 func_87F01DA0(s32 arg0, void *arg1);
void func_87F01E8C(s32 arg0, u8 *arg1);
void func_87F029EC(void *arg0, u8 *arg1, u8 arg2);
void func_87F02CE0(void *arg0, u8 *arg1, s32 arg2);
s32 func_87F02F00(s32 arg0, S1_GraphNode *arg1);
void func_87F034F0(void *arg0, u8 *arg1, s32 arg2);
u8 * func_87F03884(u8 *arg0, s32 arg1, void *arg2, f32 arg3, f32 arg4, f32 arg5, s16 arg6, f32 arg7, s32 arg8);
s32 func_87F03D9C(s32 arg0, u8 *arg1);
s32 func_87F056E0(void *arg0, s32 arg1);
void func_87F057EC(void *arg0, s32 arg1, s32 arg2);
void func_87F05954(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_87F05B88(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_87F05FB0(f32 out[4][4], f32 basis[4][4], f32 *pos, u16 *angles, void *arg4);
void func_87F06EAC(register s32 arg0, u8 *arg1, u8 *arg2);
void func_87F08C68(s8 *arg0, void *arg1);
s32 func_87F08D6C(void *arg0, s32 arg1, f32 arg2, f32 arg3, s32 arg4, s32 arg5);
s32 func_87F08E7C(u16 arg0, u16 arg1, u8 arg2, u8 arg3, s32 arg4);
void func_87F08FA0(u8 arg0);
void func_87F09504(Gfx **displayList, u8 *image, s32 format, s32 size, u32 width, u32 height, u32 uls, u32 ult, u32 lrs, u32 lrt, s32 palette, s32 cms, s32 cmt, s32 masks, s32 maskt, s32 shifts, s32 shiftt);
ColorAdjustment func_87F0AD50(s32 arg0, s32 arg1, s32 arg2);
void func_87F0C358(unk_func_87F0C358 *arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7);
void func_87F0DC4C(State *state);
s32 func_87F0E420(u8 *arg0, u8 *arg1, s32 arg2);
s32 func_87F0E6B8(u8 *arg0, s8 arg1, u8 *arg2, s32 arg3, u8 arg4);
s32 func_87F0E790(void *arg0, void *arg1, u8 arg2);
s32 func_87F0E84C(void *arg0, void *arg1, u8 arg2);
void func_87F0E978(u8 *arg0, s32 arg1);
void func_87F0E9D8(void *arg0, void *arg1, s32 arg2);
void func_87F0EDDC(void *arg0, u8 arg1);
void func_87F0EEFC(void *arg0, s32 arg1);
void func_87F0F158(void *arg0, s32 arg1);


extern u8 *D_87F0F610;
extern u8 D_87F113D0[18];
extern u8 *D_87F11980;

#endif // _FRAGMENT64_H_
