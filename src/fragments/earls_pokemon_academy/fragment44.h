#ifndef _FRAGMENT44_H_
#define _FRAGMENT44_H_

#include "global.h"

/* Controller input state of fragment 44; D_8AF263C0 points to it. */
typedef struct MenuInputState {
    u8 header[6];
    /* 0x06 */ u16 held;
    /* 0x08 */ u16 pressed;
    /* 0x0A */ u16 released;
    /* 0x0C */ u16 repeat;
} MenuInputState;
extern MenuInputState *D_8AF263C0;

typedef struct unk_func_8AF0007C {
    u32 unk_00;
    s16 unk_04;
    u16 held;
    u16 pressed;
    u16 unk_0A;
    u16 repeat;
    u8 unk_0E[26];
} unk_func_8AF0007C;

typedef struct Lookup_8AF003A8 {
    s16 unused;
    s16 id;
    s32 state;
    s32 value;
} Lookup_8AF003A8;

typedef struct F44LoadInputs {
    u8 tag_key;
    s16 asset;
    s16 state;
} F44LoadInputs;

typedef struct F44LoadWork {
    u8 *found;
    s32 tag;
    u8 *entry;
    u8 *record;
    s32 stream;
    u8 *pool;
    F44LoadInputs inputs;
} F44LoadWork;

typedef struct F44LoadState {
    s32 tag;
    u8 flag;
} F44LoadState;

struct Fragment44RowJob {
    s32 tag;
    void *owner;
    u16 *pixels;
    s16 width;
    s16 rows;
    s16 position;
    s16 step;
    s32 active;
};

struct ScrollInput {
    u8 header[6];
    u16 held;
    u16 pressed;
    u16 unknown;
    u16 repeat;
};

struct UnkEntry8 {
    u16 id;
    u16 v[3];
};

typedef struct { s32 unk_0; } unk_D_8AF2BFB4;

typedef struct {
    u8 unk_000[0x4B0];
    s32 unk_4B0;
    s32 unk_4B4;
    u8 unk_4B8[4];
    s8 unk_4BC;
} unk_func_8AF05C10;

struct unk_D_8AF27E30 {
    u8 pad00[0x4];
    s32 unk_04;
    u8 pad08[0xC];
    s32 unk_14;
    u8 pad18[0x1C];
};

struct unk_D_8AF279F0 {
    u8 pad00[0x10];
    s32 unk_10;
    s32 unk_14;
    u8 pad1C[0x2C];
};

typedef struct {
    u32 words[0x52C / 4];
} Snapshot_8AF09B60;

typedef struct Payload_8AF09C34 {
    u32 words[0x504 / 4];
} Payload_8AF09C34;

typedef struct {
    s16 unk_00;
    s16 unk_02;
    s32 unk_04;
    s32 unk_08;
    s16 unk_0C;
    s16 unk_0E;
    s16 unk_10;
    s16 unk_12;
    s16 unk_14;
    u8 unk_16[0xE];
    s32 unk_24;
    s32 unk_28;
    s32 unk_2C;
    u8 unk_30[4];
    s32 unk_34;
    s32 unk_38;
    s16 unk_3C;
    s16 unk_3E;
    u8 unk_40[0xA];
    s16 unk_4A;
    u8 unk_4C[0x504 - 0x4C];
} ListConfig_8AF09CF4;

typedef struct { s32 w[5]; } Slot_8AF0CA00;

typedef struct R2Obj {
    /* 0x00 */ u8 pad0[2];
    /* 0x02 */ u16 flags;
    /* 0x04 */ u8 pad4[0x2C];
    /* 0x30 */ s16 x;
    /* 0x32 */ u16 y;
} R2Obj;

struct MenuGridEntry {
    u8 kind;
    u8 palette;
    u8 unknown;
    u8 blink;
};

struct MenuScrollState {
    s16 fields[7];
};

typedef struct {
    u32 w;
} F8AF13718_Word;

typedef struct {
    u32 unk_00[321];
} unk_func_8AF145B4;

typedef struct Unk8AF19CB0 {
    u8 unk0;
    u8 unk1;
    u8 pad[2];
    void *unk4;
    void *unk8;
} Unk8AF19CB0;

typedef struct {
    /* 0x0 */ s16 pos;
    /* 0x2 */ s16 top;
    /* 0x4 */ s16 dir;
    /* 0x6 */ s16 unk[4];
} ScrollState; // size = 0xE

typedef struct { u16 h[7]; } Blob14_8AF1DCD4;

typedef struct {
    s16 f00; u16 f02;
    u8 pad04[0x2C];
    s16 f30; s16 f32;
} Node8AF1DCD4;

typedef struct {
    s16 f6C, f6E;
    s32 f70, f74;
    s16 f78, f7A, f7C, f7E, f80;
    u8 pad82[0xE];
    s32 f90, f94, f98;
    u8 pad9C[4];
    s32 fA0, fA4;
    s16 fA8, fAA;
    u8 padAC[0xA];
    s16 fB6;
    u8 padB8[0x4B8];
} Buf8AF1DCD4;

typedef struct {
    u8 pad0[4];
    s32 type;
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} Func8AF1F130Arg;

typedef struct Fragment44ImageReference {
    s32 value;
} Fragment44ImageReference;

typedef struct unk_func_8AF21C58 {
    u8 unk_00[64];
    s16 unk_40;
    u8 unk_42[2];
} unk_func_8AF21C58;

typedef struct {
    u16 unused;
    u16 flags;
} Flags_8AF24A7C;

struct Panel44 {
    u8 pad00[0x40];
    f32 unk_40;
    f32 unk_44;
    f32 unk_48;
    f32 unk_4C;
    f32 unk_50;
    f32 unk_54;
};

struct Cursor44 {
    u8 pad00[8];
    s16 unk_08;
    s16 unk_0A;
};

typedef struct {
    /* 0x0 */ u16 a : 16;
    /* 0x2 */ u8 b : 8;
    /* 0x3 */ u8 c : 8;
} unk_func_8AF25A84;

/* Function prototypes */
#ifdef VERSION_JP
// The languages other than Japanese can lock part of the content. JP has no such check.
#define func_8AF00020() 1
#else
s32 func_8AF00020(void);
#endif
u8 * func_8AF00240(s16 arg0);
void func_8AF00620(void);
void func_8AF00690(void);
void func_8AF00760(void);
void func_8AF00760_padding(void);
void func_8AF00770(s16 arg0);
void func_8AF00D90(void);
void func_8AF00E24(void);
void func_8AF0145C(void);
s32 func_8AF01618(u8 arg0, u8 arg1);
void func_8AF016BC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void func_8AF016BC_padding(void);
void func_8AF01750(void);
void Font_EndTexturedTextRendering_fragment44(void);
void func_8AF017A4(void);
void func_8AF01910(void);
void func_8AF01A0C(s16 x, s16 y, s16 width, s16 height, void *image, s16 stride);
void func_8AF01EAC(void);
void func_8AF01FFC(void);
s32 func_8AF02208(s32 arg0, s32 arg1);
void Fragment44_RenderScrollRecord(u8 *buffer, void *record, s16 code, s16 index, s16 x, s16 y);
s32 func_8AF02584(u8 *arg0, u8 *arg1, s16 arg2, s16 arg3, s16 arg4);
void Fragment44_CullScrollRecordsAbove(void *arg0);
void Fragment44_CullScrollRecordsBelow(void *arg0);
void func_8AF0299C(void *arg0);
void Fragment44_PrepareTrailingScrollRow(void *arg0);
void func_8AF02AE0(void *arg0, struct Fragment44RowJob *job, s32 tag);
void func_8AF02DD0(void *arg0);
void func_8AF02F18(void *arg0);
void Fragment44_StepScrollUp(void *arg0);
void Fragment44_StepScrollDown(void *arg0);
void Fragment44_AlignAndStepScrollUp(void *arg0);
void Fragment44_AlignAndStepScrollDown(void *arg0);
void func_8AF035E0(void *arg0);
void func_8AF03624(void *arg0);
void func_8AF03798(void);
void func_8AF037EC(void);
s32 func_8AF03B38(void);
void func_8AF03B74(void);
s32 func_8AF03D34(s32 arg0, void *arg1);
s32 func_8AF03DA8(s32 arg0, void *arg1);
s32 func_8AF03DF0(s32 arg0, void *arg1);
s32 func_8AF03F14(s32 arg0, s32 arg1);
s32 func_8AF03F4C(s32 arg0, void *arg1);
s32 func_8AF03FF8(s32 arg0, void *arg1);
s32 func_8AF04340(s32 arg0, void *arg1);
s32 func_8AF04404(s32 arg0, void *arg1);
s32 func_8AF044C4(s32 arg0, void *arg1);
void func_8AF04514(void *arg0);
void func_8AF04530(void *arg0);
void func_8AF0454C(u8 *arg0);
s32 func_8AF0455C(s32 arg0, u8 *arg1);
void func_8AF04894(s32 arg0, u8 *arg1);
s32 func_8AF04A14(s32 arg0, u8 *arg1);
s32 func_8AF04A54(s32 arg0, u8 *arg1);
void func_8AF04C50(void *arg0, s32 arg1, u8 *arg2);
void func_8AF04CC8(void *arg0, s32 arg1, u8 *arg2);
void func_8AF04E8C(s32 arg0);
void func_8AF04F38(s32 arg0);
void func_8AF0501C(void *arg0, s32 arg1, s32 arg2);
void func_8AF05C10(void *arg0);
void * func_8AF05DC8(void *arg0);
s32 func_8AF05E94(void *arg0);
void func_8AF05EE0(void *arg0);
s32 func_8AF06404(void *arg0);
void func_8AF06450(void *arg0, s32 arg1);
s32 func_8AF065DC(void *arg0);
void func_8AF06E74();
void func_8AF070B4(void);
void func_8AF07110(void);
void func_8AF07160(void);
s32 func_8AF07180(void);
void func_8AF071A8(void);
void func_8AF07210(void);
void func_8AF07300(void);
void func_8AF073B4(void);
s16 func_8AF0769C(void);
void func_8AF07954(void);
void func_8AF07960(s16 arg0, s16 arg1);
void func_8AF07A90(void);
s32 func_8AF07BC0(void);
void func_8AF07C84(void);
void func_8AF07CB0(u8 *arg0, s32 arg1, s32 arg2);
void func_8AF07CBC(void);
void func_8AF07EBC(void);
void func_8AF07FF0(void);
void func_8AF08000(void);
void func_8AF08390(void);
s16 func_8AF08538(s16 arg0);
s32 func_8AF08644(s16 arg0);
s16 func_8AF086C4(s16 arg0);
s16 func_8AF087D4(void);
void func_8AF0894C(void);
s32 func_8AF08980(s32 mode, void *record);
s32 func_8AF08A1C(s32 mode, void *record);
void func_8AF08AC0(void);
void func_8AF08B14(void);
void func_8AF08B68(u8 *arg0, s32 arg1, s32 arg2);
void func_8AF08B74(void);
void func_8AF08CB4(void);
s16 func_8AF09130(void);
void func_8AF09B2C(void);
void func_8AF09B60(void);
void func_8AF09BC4(void);
void func_8AF09CF4(void);
s16 func_8AF0A0B4(void);
void func_8AF0A244(void);
void func_8AF0A340(void);
void func_8AF0A4AC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
s32 func_8AF0A6E4(s32 phase, void *object);
s32 func_8AF0A800(void *arg0);
s32 func_8AF0A850(s32 arg0, void *arg1);
void func_8AF0A888(void);
void func_8AF0A900(s16 arg0);
void func_8AF0AB84(u8 arg0);
void func_8AF0ACDC(void);
void func_8AF0B724(s32 arg0, s32 arg1);
void func_8AF0B850(void);
void func_8AF0BB04(void);
s32 func_8AF0BB40(s16 move);
void func_8AF0BBF0(void *arg0);
void func_8AF0BD2C(void *arg0);
void func_8AF0C1D8(void *arg0);
s32 func_8AF0C5BC(s16 arg0, s16 arg1);
s16 func_8AF0C6F8(u8 *arg0);
s16 func_8AF0C758(void);
s32 func_8AF0C7C8(u8 *arg0, u8 *arg1);
u8 func_8AF0C96C(u8 *arg0);
s32 func_8AF0D29C(s16 id);
void func_8AF0D704(void);
void func_8AF0D7C8(void);
void func_8AF0E084(void);
void func_8AF0E0D8(void);
void func_8AF0E130(void);
s16 func_8AF0E190(void);
void func_8AF0E838(void);
s32 func_8AF0EFF0(void *arg0);
void func_8AF0F2EC(void);
s32 func_8AF1000C(void);
s32 func_8AF1025C(s16 code);
void func_8AF102AC(s16 x, s16 y, u8 *image);
void func_8AF1043C(void);
void func_8AF10540(void);
void func_8AF10840(void);
void func_8AF108BC(void);
void func_8AF10938(u8 *arg0, s32 arg1, s32 arg2);
void func_8AF10944(void);
void func_8AF10AB8(void);
void func_8AF10D08(void);
s16 func_8AF113D8(void);
void func_8AF12398(void);
void func_8AF123C0(void);
u8 * func_8AF1271C(u8 *output, s16 *table, u16 mask);
s32 func_8AF129F8(u8 arg0);
void func_8AF12A4C(u8 *record);
void func_8AF12E7C(void);
void func_8AF12EB8(void);
s32 func_8AF133C0(void);
void func_8AF13718(void);
void func_8AF13B30(void *arg0);
void func_8AF14648(void);
void func_8AF14D3C(void);
void func_8AF15080(void);
void func_8AF152A8(void);
void func_8AF15384(u8 arg0);
void func_8AF154EC(s32 arg0, s32 arg1);
s32 func_8AF15E80(s32 arg0, s32 arg1);
void func_8AF15EF0(void);
void func_8AF15F28(void);
s16 func_8AF16064(void);
void func_8AF1666C(void);
void func_8AF169A4(void);
s16 func_8AF16D2C(void);
void func_8AF16DC8(void);
void func_8AF16E60(void);
void func_8AF171D8(s32 arg0);
void func_8AF1722C(void);
void func_8AF17264(void);
s16 func_8AF174DC(void);
void func_8AF176C4(void);
s32 func_8AF179C0(s32 mode, void *record);
s32 func_8AF17A5C(s32 mode, void *record);
void func_8AF17AF8(void);
s32 func_8AF17BA8();
void func_8AF17F0C(u8 *arg0, s32 arg1, s32 arg2);
void func_8AF17F18(void);
void func_8AF1812C(void);
void func_8AF18190(void);
void func_8AF181F4(void);
void func_8AF18808(f32 *arg0, f32 arg1, f32 arg2);
void func_8AF18848(f32 *arg0, f32 arg1, f32 arg2);
s16 func_8AF18888(void);
void func_8AF19850(void);
u8 * func_8AF19908(u8 *arg0);
u8 * func_8AF19970(u8 *arg0);
s32 func_8AF19BA0(s32 arg0);
void func_8AF19CB0(s16 arg0, s16 arg1);
void func_8AF1A72C(void);
void func_8AF1A764(void);
s16 func_8AF1AE30(void);
void func_8AF1B23C(void);
void func_8AF1B4DC(void);
void func_8AF1B5E0(void);
s16 func_8AF1B770(void);
void func_8AF1B910(void);
s32 func_8AF1B960(s32 arg0, u8 *arg1);
s32 func_8AF1B9C0(s32 arg0, u8 *arg1);
s32 func_8AF1BA18(s32 arg0, u8 *arg1);
s32 func_8AF1BAE8(s32 arg0, void *arg1);
void func_8AF1BB9C(void);
s32 func_8AF1BED8(void);
s32 func_8AF1BF00(void);
s16 func_8AF1BF38(void);
void func_8AF1C31C(void);
s32 func_8AF1C3A0(s32 mode, void *record);
s32 func_8AF1C43C(s32 mode, void *record);
s32 func_8AF1C4D8(s32 mode, void *record);
void func_8AF1C574(void);
void func_8AF1C5F0(void);
void func_8AF1C66C(u8 *arg0, s32 arg1, s32 arg2);
void func_8AF1C678(void);
void func_8AF1C830(void);
void func_8AF1CDAC(f32 *arg0, f32 arg1, f32 arg2);
void func_8AF1CDEC(f32 *arg0, f32 arg1, f32 arg2);
s16 func_8AF1CE2C(void);
void func_8AF1DB30(void);
void func_8AF1DB40(void);
void func_8AF1DBA4(void);
void func_8AF1DCD4(void);
s16 func_8AF1E034(void);
void func_8AF1E1F4(void);
void func_8AF1E45C(void);
void func_8AF1E4B0(void);
void func_8AF1E54C(void);
s16 func_8AF1E840(void);
void func_8AF1E8E4(void);
void func_8AF1E980(void);
void func_8AF1E9D4(void);
void func_8AF1EAF4(void);
s16 func_8AF1EEA8(void);
void func_8AF1F038(void);
s32 func_8AF1F1F0(s32 arg0, u8 *arg1);
s32 func_8AF1F40C(u8 arg0, s16 arg1);
s32 func_8AF1F490(u8 arg0, s32 arg1);
s32 func_8AF1F514(s16 arg0);
s32 func_8AF1F590(s16 arg0);
void func_8AF1F5F0(void);
void func_8AF1F7B8(void);
void func_8AF1F898(void);
void func_8AF1FC80(void);
void func_8AF1FCA4(void);
s16 func_8AF2078C(void);
void func_8AF208D0(void);
s32 func_8AF20950(s32 arg0, u8 *arg1);
void func_8AF20A78(void *arg0, u8 *destination);
void func_8AF20B7C(void);
s16 func_8AF20DB0(void);
void func_8AF20E4C(void);
void func_8AF20FF8(s32 arg0, u8 *destination);
void func_8AF210FC(s16 arg0);
void func_8AF2123C(void);
s16 func_8AF21610(void);
void func_8AF21864(void);
void func_8AF21960(void *arg0, u16 *arg1);
s16 func_8AF21C04(void);
void func_8AF21C58(void);
void func_8AF21D14(void);
void func_8AF21EE0(void);
s32 func_8AF220E8(void);
void func_8AF221C4(void);
s32 func_8AF2228C(void);
s32 func_8AF22384(void);
void func_8AF22594(void);
void func_8AF233B4(void);
void func_8AF23B38(void);
void func_8AF2447C(void);
void func_8AF2458C(void);
void func_8AF24628(void);
void func_8AF24A7C(void);
void func_8AF24AE0(void);
void func_8AF25028(void);
void func_8AF25870(s16 arg0);
void func_8AF25908(void);
s16 func_8AF25974(void);
s16 func_8AF25A84(s16 arg0);
void func_8AF25DF0(void);
void func_8AF25EA0(void);
void func_8AF2610C(void);
void func_8AF26154(void);
void func_8AF261C0(void);
void func_8AF26234(void);
void func_8AF262AC(void);
void func_8AF26324(void);
void func_8AF263AC(void);


u8 * func_8AF0017C(s16 arg0);
s32 func_8AF00360(s32 arg0);
u8 * func_8AF00410(s16 arg0);
void func_8AF0118C(s16 arg0, s16 arg1, void *arg2);
s16 func_8AF01530(s16 arg0);
s16 Trade_GetSelectedBox(s16 arg0);
u8 func_8AF01654(u8 arg0);
void func_8AF01C84(s32 arg0, s32 arg1, u8 *arg2);
void Fragment44_ShiftActiveScrollRecords(void *arg0, s16 delta);
void Fragment44_InitializeScrollList(s32 arg0, s32 arg1, void *job, s32 tag);
void func_8AF03678(void *arg0, s32 arg1);
s32 func_8AF03878(s32 arg0, void *arg1);
s32 func_8AF03BC4(s32 mode, void *obj);
s32 func_8AF03E38(s32 arg0, void *arg1);
u8 * func_8AF04D68(void);
s32 func_8AF04DB8(s32 id);
s32 func_8AF05E14(void *arg0, s32 arg1);
void func_8AF079FC(s16 arg0, s16 arg1);
void func_8AF0A3A8(s32 x, s32 y, s16 index);
void func_8AF0CA00(s16 arg0);
void func_8AF0CE6C(s16 arg0, s16 arg1);
void func_8AF0D398(s16 arg0);
s32 func_8AF0F040(s32 mode, void *record);
void func_8AF0F1A0(s32 mode, void *record);
void func_8AF0F220(u8 code);
s32 func_8AF10570(s32 mode, void *record);
s32 func_8AF1060C(s32 mode, void *record);
s32 func_8AF106A8(s32 mode, void *record);
s32 func_8AF10784(s32 mode, void *record);
void func_8AF11358(f32 *arg0, f32 arg1, f32 arg2);
void func_8AF11398(f32 *arg0, f32 arg1, f32 arg2);
u8 * func_8AF12410(u8 *pixels, s16 count);
void func_8AF124A8(s16 category);
u8 * func_8AF125D0(s16 category);
void func_8AF127E8(s16 group, s16 selected);
s32 func_8AF12E30(s16 arg0);
void func_8AF14E40(s16 arg0, s16 arg1, s16 arg2, s16 arg3, u32 arg4);
void func_8AF15120(u8 arg0);
void func_8AF15584(s16 arg0, s16 arg1, s16 arg2);
void func_8AF15670(s32 arg0);
void func_8AF15954(s16 value, s16 x, s16 y);
void func_8AF15AD8(s32 arg0);
void func_8AF16774(u8 arg0);
void func_8AF16878(u8 arg0, u8 arg1);
s32 func_8AF16EB0(u8 arg0);
void func_8AF16EF0(s16 arg0);
s32 * func_8AF19880(s16 arg0);
s32 * func_8AF198C4(s16 arg0);
s32 * func_8AF199D8(s16 arg0);
s16 func_8AF19A1C(s16 arg0);
s32 func_8AF19AC4(u8 arg0);
s32 func_8AF19B40(u8 arg0);
s32 func_8AF19BDC(u8 arg0);
void func_8AF19E24(s16 arg0);
void func_8AF19E50(s16 arg0);
u8 * func_8AF19E7C(u8 *arg0, s32 arg1, u16 arg2, s16 arg3);
u8 * func_8AF19FAC(u8 *arg0, s32 arg1, u16 arg2, s16 arg3);
void func_8AF1A0DC(s16 arg0);
void func_8AF1A1B8(s16 arg0, s16 arg1);
void func_8AF1A2B8(void *arg0);
void func_8AF1B4D0(u8 *arg0, s32 arg1, s32 arg2);
s32 func_8AF1E2F0(u8 arg0, u8 arg1);
s32 func_8AF1F130(s32 arg0, Func8AF1F130Arg *arg1);
s32 func_8AF1F294(s32 arg0, Func8AF1F130Arg *arg1);
s32 func_8AF1F978(void);
s32 func_8AF20ED0(s32 arg0, u8 *arg1);
s32 func_8AF219B4(s32 arg0, u8 *arg1);
void func_8AF21FBC(s16 arg0);
s32 func_8AF223C8(void);
void func_8AF22608(s16 arg0);
void func_8AF24508(s16 arg0);
s32 func_8AF25F40(s16 mode);


extern s32 D_8AF2BF10;
/* Row-job object passed by address to func_8AF0282C; the Fragment44_InitializeScrollList callers pass its
   address as the output buffer. */
extern s32 D_8AF2BE48;
extern u8 D_8AF2D5C8[];
extern u8 D_8AF2D758[];
extern u8 D_8AF2D8E8[];
extern s16 D_8AF2E898;
extern s16 D_8AF2E89A;
extern s16 D_8AF2ECF8;
extern s16 D_8AF2ECFA;
extern s16 D_8AF2ECFC;
extern s16 D_8AF2ECFE;
extern s16 D_8AF2F990;
extern struct MenuGridEntry D_8AF316C8[];
extern s16 D_8AF37798;
extern u8 D_8AF37799;
extern u8 D_8AF39A00[];
extern u8 D_8AF39C00[];
extern u8 D_8AF39E00;
extern u8 D_8AF39E78;
extern u8 D_8AF39EF0;
extern u8 D_8AF39F68;
extern u8 D_8AF39FE0;
extern u8 D_8AF39FF0;
extern u8 D_8AF3A010[];
extern u8 *D_8AF3A03C;
extern u8 *D_8AF3A040;
extern u8 *D_8AF3A044;
extern u8 *D_8AF3A048;
extern s16 D_8AF3A080;
extern s16 D_8AF3A082;
extern u8 *D_8AF3A124;
extern u8 *D_8AF3A198;
extern void *D_8AF3A664;

/* Accessed through D_8AF37718 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF37718 {
    /* 0x00 */ char unk_00[0x40];
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
} unk_D_8AF37718;
extern unk_D_8AF37718 *D_8AF37718;

/* Accessed through D_8AF2CAE4 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF2CAE4 {
    /* 0x00 */ char unk_00[0x40];
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
} unk_D_8AF2CAE4;
extern unk_D_8AF2CAE4 *D_8AF2CAE4;

/* Accessed through D_8AF300B8 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF300B8 {
    /* 0x00 */ char unk_00[0x40];
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
} unk_D_8AF300B8;
extern unk_D_8AF300B8 *D_8AF300B8;

/* Accessed through D_8AF31184 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF31184 {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
} unk_D_8AF31184;
extern unk_D_8AF31184 *D_8AF31184;

/* Accessed through D_8AF3118C in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF3118C {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
    /* 0x04 */ char unk_04[0x2C];
    /* 0x30 */ s16 unk_30;
    /* 0x32 */ s16 unk_32;
} unk_D_8AF3118C;
extern unk_D_8AF3118C *D_8AF3118C;

/* Accessed through D_8AF35198 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF35198 {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
    /* 0x04 */ char unk_04[0x2C];
    /* 0x30 */ s16 unk_30;
    /* 0x32 */ s16 unk_32;
} unk_D_8AF35198;
extern unk_D_8AF35198 *D_8AF35198;

/* Accessed through D_8AF2BF44 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF2BF44 {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ char unk_14[0x4];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ char unk_20[0x8];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
} unk_D_8AF2BF44;
extern unk_D_8AF2BF44 *D_8AF2BF44;

/* Accessed through D_8AF37244 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF37244 {
    /* 0x00 */ char unk_00[0xA];
    /* 0x0A */ s16 unk_0A;
} unk_D_8AF37244;
extern unk_D_8AF37244 *D_8AF37244;

/* Accessed through D_8AF31188 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF31188 {
    /* 0x00 */ char unk_00[0x30];
    /* 0x30 */ s16 unk_30;
    /* 0x32 */ s16 unk_32;
} unk_D_8AF31188;
extern unk_D_8AF31188 *D_8AF31188;

/* Accessed through D_8AF30134 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF30134 {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
} unk_D_8AF30134;
extern unk_D_8AF30134 *D_8AF30134;

/* Accessed through D_8AF3013C in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF3013C {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
} unk_D_8AF3013C;
extern unk_D_8AF3013C *D_8AF3013C;

/* Accessed through D_8AF30144 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF30144 {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
} unk_D_8AF30144;
extern unk_D_8AF30144 *D_8AF30144;

/* Accessed through D_8AF3014C in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF3014C {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
} unk_D_8AF3014C;
extern unk_D_8AF3014C *D_8AF3014C;

/* Accessed through D_8AF3771C in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF3771C {
    /* 0x00 */ char unk_00[0x40];
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
} unk_D_8AF3771C;
extern unk_D_8AF3771C *D_8AF3771C;

/* Accessed through D_8AF37720 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF37720 {
    /* 0x00 */ char unk_00[0x40];
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
} unk_D_8AF37720;
extern unk_D_8AF37720 *D_8AF37720;

/* Accessed through D_8AF34FC8 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF34FC8 {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
} unk_D_8AF34FC8;
extern unk_D_8AF34FC8 *D_8AF34FC8;

/* Accessed through D_8AF34FCC in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF34FCC {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
} unk_D_8AF34FCC;
extern unk_D_8AF34FCC *D_8AF34FCC;

/* Accessed through D_8AF34FC0 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF34FC0 {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
} unk_D_8AF34FC0;
extern unk_D_8AF34FC0 *D_8AF34FC0;

/* Accessed through D_8AF34FC4 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF34FC4 {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
} unk_D_8AF34FC4;
extern unk_D_8AF34FC4 *D_8AF34FC4;

/* Accessed through D_8AF35194 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF35194 {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
    /* 0x04 */ char unk_04[0x2C];
    /* 0x30 */ s16 unk_30;
    /* 0x32 */ s16 unk_32;
} unk_D_8AF35194;
extern unk_D_8AF35194 *D_8AF35194;

/* Accessed through D_8AF35184 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF35184 {
    /* 0x00 */ char unk_00[0x30];
    /* 0x30 */ s16 unk_30;
    /* 0x32 */ s16 unk_32;
} unk_D_8AF35184;
extern unk_D_8AF35184 *D_8AF35184;

/* Accessed through D_8AF2CAE8 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF2CAE8 {
    /* 0x00 */ char unk_00[0x40];
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
} unk_D_8AF2CAE8;
extern unk_D_8AF2CAE8 *D_8AF2CAE8;

/* Accessed through D_8AF300BC in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF300BC {
    /* 0x00 */ char unk_00[0x40];
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
} unk_D_8AF300BC;
extern unk_D_8AF300BC *D_8AF300BC;

/* Accessed through D_8AF300C0 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF300C0 {
    /* 0x00 */ char unk_00[0x40];
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
} unk_D_8AF300C0;
extern unk_D_8AF300C0 *D_8AF300C0;

/* Accessed through D_8AF32E14 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF32E14 {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
    /* 0x04 */ char unk_04[0x2C];
    /* 0x30 */ u16 unk_30;
    /* 0x32 */ s16 unk_32;
} unk_D_8AF32E14;
extern unk_D_8AF32E14 *D_8AF32E14;

/* Accessed through D_8AF2BF50 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF2BF50 {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
} unk_D_8AF2BF50;
extern unk_D_8AF2BF50 *D_8AF2BF50;

/* Accessed through D_8AF2BF54 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF2BF54 {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
} unk_D_8AF2BF54;
extern unk_D_8AF2BF54 *D_8AF2BF54;

/* Accessed through D_8AF27150 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF27150 {
    /* 0x00 */ char unk_00[0x40];
    /* 0x40 */ s16 unk_40;
} unk_D_8AF27150;
extern unk_D_8AF27150 *D_8AF27150;

/* Accessed through D_8AF351A0 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF351A0 {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
} unk_D_8AF351A0;
extern unk_D_8AF351A0 *D_8AF351A0;

/* Accessed through D_8AF2CB48 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF2CB48 {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
} unk_D_8AF2CB48;
extern unk_D_8AF2CB48 *D_8AF2CB48;

/* Accessed through D_8AF2CB50 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF2CB50 {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
} unk_D_8AF2CB50;
extern unk_D_8AF2CB50 *D_8AF2CB50;

/* Accessed through D_8AF31190 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF31190 {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
} unk_D_8AF31190;
extern unk_D_8AF31190 *D_8AF31190;

/* Accessed through D_8AF2E8A4 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF2E8A4 {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
} unk_D_8AF2E8A4;
extern unk_D_8AF2E8A4 *D_8AF2E8A4;

/* Accessed through D_8AF2D3C4 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF2D3C4 {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
} unk_D_8AF2D3C4;
extern unk_D_8AF2D3C4 *D_8AF2D3C4;

/* Accessed through D_8AF2D3C8 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF2D3C8 {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
} unk_D_8AF2D3C8;
extern unk_D_8AF2D3C8 *D_8AF2D3C8;

/* Accessed through D_8AF35020 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF35020 {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
} unk_D_8AF35020;
extern unk_D_8AF35020 *D_8AF35020;

/* Accessed through D_8AF35028 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF35028 {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
} unk_D_8AF35028;
extern unk_D_8AF35028 *D_8AF35028;

/* Accessed through D_8AF3518C in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF3518C {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
} unk_D_8AF3518C;
extern unk_D_8AF3518C *D_8AF3518C;

/* Accessed through D_8AF35190 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF35190 {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
} unk_D_8AF35190;
extern unk_D_8AF35190 *D_8AF35190;

/* Accessed through D_8AF3519C in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF3519C {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
} unk_D_8AF3519C;
extern unk_D_8AF3519C *D_8AF3519C;

/* Accessed through D_8AF31180 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF31180 {
    /* 0x00 */ char unk_00[0x30];
    /* 0x30 */ s16 unk_30;
    /* 0x32 */ s16 unk_32;
} unk_D_8AF31180;
extern unk_D_8AF31180 *D_8AF31180;

/* Accessed through D_8AF32E10 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF32E10 {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
    /* 0x04 */ char unk_04[0x2C];
    /* 0x30 */ u16 unk_30;
    /* 0x32 */ s16 unk_32;
} unk_D_8AF32E10;
extern unk_D_8AF32E10 *D_8AF32E10;

/* Accessed through D_8AF3375C in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF3375C {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
    /* 0x04 */ char unk_04[0x20];
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ s16 unk_26;
} unk_D_8AF3375C;
extern unk_D_8AF3375C *D_8AF3375C;

/* Accessed through D_8AF2BF68 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF2BF68 {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
} unk_D_8AF2BF68;
extern unk_D_8AF2BF68 *D_8AF2BF68;

/* Accessed through D_8AF2E8C4 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF2E8C4 {
    /* 0x00 */ char unk_00[0x30];
    /* 0x30 */ s16 unk_30;
    /* 0x32 */ s16 unk_32;
} unk_D_8AF2E8C4;
extern unk_D_8AF2E8C4 *D_8AF2E8C4;

/* Accessed through D_8AF342E8 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF342E8 {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
} unk_D_8AF342E8;
extern unk_D_8AF342E8 *D_8AF342E8;

/* Accessed through D_8AF337E4 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF337E4 {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
} unk_D_8AF337E4;
extern unk_D_8AF337E4 *D_8AF337E4;

/* Accessed through D_8AF32E0C in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF32E0C {
    /* 0x00 */ char unk_00[0x30];
    /* 0x30 */ u16 unk_30;
    /* 0x32 */ s16 unk_32;
} unk_D_8AF32E0C;
extern unk_D_8AF32E0C *D_8AF32E0C;

/* Accessed through D_8AF33754 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF33754 {
    /* 0x00 */ char unk_00[0x24];
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ s16 unk_26;
} unk_D_8AF33754;
extern unk_D_8AF33754 *D_8AF33754;

/* Accessed through D_8AF33758 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF33758 {
    /* 0x00 */ char unk_00[0x24];
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ s16 unk_26;
} unk_D_8AF33758;
extern unk_D_8AF33758 *D_8AF33758;

/* Accessed through D_8AF32E08 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF32E08 {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
} unk_D_8AF32E08;
extern unk_D_8AF32E08 *D_8AF32E08;

/* Accessed through D_8AF2E88C in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF2E88C {
    /* 0x00 */ char unk_00[0x30];
    /* 0x30 */ s16 unk_30;
    /* 0x32 */ s16 unk_32;
} unk_D_8AF2E88C;
extern unk_D_8AF2E88C *D_8AF2E88C;

/* Accessed through D_8AF2E890 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF2E890 {
    /* 0x00 */ char unk_00[0x30];
    /* 0x30 */ s16 unk_30;
    /* 0x32 */ s16 unk_32;
} unk_D_8AF2E890;
extern unk_D_8AF2E890 *D_8AF2E890;

/* Accessed through D_8AF2E8CC in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF2E8CC {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
} unk_D_8AF2E8CC;
extern unk_D_8AF2E8CC *D_8AF2E8CC;

/* Accessed through D_8AF2E8A8 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF2E8A8 {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
} unk_D_8AF2E8A8;
extern unk_D_8AF2E8A8 *D_8AF2E8A8;

/* Accessed through D_8AF2E8AC in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF2E8AC {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
} unk_D_8AF2E8AC;
extern unk_D_8AF2E8AC *D_8AF2E8AC;

/* Accessed through D_8AF377BC in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF377BC {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
} unk_D_8AF377BC;
extern unk_D_8AF377BC *D_8AF377BC;

/* Accessed through D_8AF377C4 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF377C4 {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
} unk_D_8AF377C4;
extern unk_D_8AF377C4 *D_8AF377C4;

/* Accessed through D_8AF377CC in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF377CC {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
} unk_D_8AF377CC;
extern unk_D_8AF377CC *D_8AF377CC;

/* Accessed through D_8AF37790 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF37790 {
    /* 0x00 */ char unk_00[0x30];
    /* 0x30 */ s16 unk_30;
    /* 0x32 */ s16 unk_32;
} unk_D_8AF37790;
extern unk_D_8AF37790 *D_8AF37790;

/* Accessed through D_8AF37708 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF37708 {
    /* 0x00 */ char unk_00[0x48];
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
} unk_D_8AF37708;
extern unk_D_8AF37708 *D_8AF37708;

/* Accessed through D_8AF3770C in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF3770C {
    /* 0x00 */ char unk_00[0x48];
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
} unk_D_8AF3770C;
extern unk_D_8AF3770C *D_8AF3770C;

/* Accessed through D_8AF37710 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF37710 {
    /* 0x00 */ char unk_00[0x48];
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
} unk_D_8AF37710;
extern unk_D_8AF37710 *D_8AF37710;

/* Accessed through D_8AF37714 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF37714 {
    /* 0x00 */ char unk_00[0x40];
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
} unk_D_8AF37714;
extern unk_D_8AF37714 *D_8AF37714;

/* Accessed through D_8AF34FE0 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF34FE0 {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
} unk_D_8AF34FE0;
extern unk_D_8AF34FE0 *D_8AF34FE0;

/* Accessed through D_8AF34FD0 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF34FD0 {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
} unk_D_8AF34FD0;
extern unk_D_8AF34FD0 *D_8AF34FD0;

/* Accessed through D_8AF34FE4 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF34FE4 {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
} unk_D_8AF34FE4;
extern unk_D_8AF34FE4 *D_8AF34FE4;

/* Accessed through D_8AF34FD4 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF34FD4 {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
} unk_D_8AF34FD4;
extern unk_D_8AF34FD4 *D_8AF34FD4;

/* Accessed through D_8AF34FE8 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF34FE8 {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
} unk_D_8AF34FE8;
extern unk_D_8AF34FE8 *D_8AF34FE8;

/* Accessed through D_8AF34FD8 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF34FD8 {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
} unk_D_8AF34FD8;
extern unk_D_8AF34FD8 *D_8AF34FD8;

/* Accessed through D_8AF34FEC in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF34FEC {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
} unk_D_8AF34FEC;
extern unk_D_8AF34FEC *D_8AF34FEC;

/* Accessed through D_8AF34FDC in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF34FDC {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
} unk_D_8AF34FDC;
extern unk_D_8AF34FDC *D_8AF34FDC;

/* Accessed through D_8AF34FF0 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF34FF0 {
    /* 0x00 */ char unk_00[0x30];
    /* 0x30 */ s16 unk_30;
    /* 0x32 */ s16 unk_32;
} unk_D_8AF34FF0;
extern unk_D_8AF34FF0 *D_8AF34FF0;

/* Accessed through D_8AF340B4 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF340B4 {
    /* 0x00 */ char unk_00[0x30];
    /* 0x30 */ s16 unk_30;
    /* 0x32 */ s16 unk_32;
} unk_D_8AF340B4;
extern unk_D_8AF340B4 *D_8AF340B4;

/* Accessed through D_8AF340B8 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF340B8 {
    /* 0x00 */ char unk_00[0x30];
    /* 0x30 */ s16 unk_30;
    /* 0x32 */ s16 unk_32;
} unk_D_8AF340B8;
extern unk_D_8AF340B8 *D_8AF340B8;

/* Accessed through D_8AF342EC in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF342EC {
    /* 0x00 */ char unk_00[0x30];
    /* 0x30 */ s16 unk_30;
    /* 0x32 */ s16 unk_32;
} unk_D_8AF342EC;
extern unk_D_8AF342EC *D_8AF342EC;

/* Accessed through D_8AF342E4 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF342E4 {
    /* 0x00 */ char unk_00[0x30];
    /* 0x30 */ s16 unk_30;
    /* 0x32 */ s16 unk_32;
} unk_D_8AF342E4;
extern unk_D_8AF342E4 *D_8AF342E4;

/* Accessed through D_8AF3517C in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF3517C {
    /* 0x00 */ char unk_00[0x30];
    /* 0x30 */ s16 unk_30;
    /* 0x32 */ s16 unk_32;
} unk_D_8AF3517C;
extern unk_D_8AF3517C *D_8AF3517C;

/* Accessed through D_8AF37274 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF37274 {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
} unk_D_8AF37274;
extern unk_D_8AF37274 *D_8AF37274;

/* Accessed through D_8AF2CB58 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF2CB58 {
    /* 0x00 */ char unk_00[0x30];
    /* 0x30 */ s16 unk_30;
    /* 0x32 */ s16 unk_32;
} unk_D_8AF2CB58;
extern unk_D_8AF2CB58 *D_8AF2CB58;

/* Accessed through D_8AF2CAD8 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF2CAD8 {
    /* 0x00 */ char unk_00[0x48];
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
} unk_D_8AF2CAD8;
extern unk_D_8AF2CAD8 *D_8AF2CAD8;

/* Accessed through D_8AF2CADC in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF2CADC {
    /* 0x00 */ char unk_00[0x48];
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
} unk_D_8AF2CADC;
extern unk_D_8AF2CADC *D_8AF2CADC;

/* Accessed through D_8AF2CAE0 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF2CAE0 {
    /* 0x00 */ char unk_00[0x40];
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
} unk_D_8AF2CAE0;
extern unk_D_8AF2CAE0 *D_8AF2CAE0;

/* Accessed through D_8AF300C8 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF300C8 {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
} unk_D_8AF300C8;
extern unk_D_8AF300C8 *D_8AF300C8;

/* Accessed through D_8AF300CC in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF300CC {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
} unk_D_8AF300CC;
extern unk_D_8AF300CC *D_8AF300CC;

/* Accessed through D_8AF300D0 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF300D0 {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
} unk_D_8AF300D0;
extern unk_D_8AF300D0 *D_8AF300D0;

/* Accessed through D_8AF30114 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF30114 {
    /* 0x00 */ char unk_00[0x30];
    /* 0x30 */ s16 unk_30;
    /* 0x32 */ s16 unk_32;
} unk_D_8AF30114;
extern unk_D_8AF30114 *D_8AF30114;

/* Accessed through D_8AF300A8 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF300A8 {
    /* 0x00 */ char unk_00[0x48];
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
} unk_D_8AF300A8;
extern unk_D_8AF300A8 *D_8AF300A8;

/* Accessed through D_8AF300AC in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF300AC {
    /* 0x00 */ char unk_00[0x48];
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
} unk_D_8AF300AC;
extern unk_D_8AF300AC *D_8AF300AC;

/* Accessed through D_8AF300B0 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF300B0 {
    /* 0x00 */ char unk_00[0x48];
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
} unk_D_8AF300B0;
extern unk_D_8AF300B0 *D_8AF300B0;

/* Accessed through D_8AF300B4 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF300B4 {
    /* 0x00 */ char unk_00[0x40];
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
} unk_D_8AF300B4;
extern unk_D_8AF300B4 *D_8AF300B4;

/* Accessed through D_8AF31178 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF31178 {
    /* 0x00 */ char unk_00[0x30];
    /* 0x30 */ s16 unk_30;
    /* 0x32 */ s16 unk_32;
} unk_D_8AF31178;
extern unk_D_8AF31178 *D_8AF31178;

/* Accessed through D_8AF3117C in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF3117C {
    /* 0x00 */ char unk_00[0x30];
    /* 0x30 */ s16 unk_30;
    /* 0x32 */ s16 unk_32;
} unk_D_8AF3117C;
extern unk_D_8AF3117C *D_8AF3117C;

/* Accessed through D_8AF31194 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF31194 {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
} unk_D_8AF31194;
extern unk_D_8AF31194 *D_8AF31194;

/* Accessed through D_8AF3A154 in fragment earls_pokemon_academy; fields are the offsets those accesses use. */
typedef struct unk_D_8AF3A154 {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u16 unk_02;
} unk_D_8AF3A154;
extern unk_D_8AF3A154 *D_8AF3A154;

extern u8 *D_8AF2BDD8;
extern u32 D_8AF2BDC4;
extern s16 *D_8AF2BA90[];
extern s32 D_8AF2BE28;
#endif // _FRAGMENT44_H_
