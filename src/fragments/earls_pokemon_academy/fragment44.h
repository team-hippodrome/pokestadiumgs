#ifndef _FRAGMENT44_H_
#define _FRAGMENT44_H_

#include "global.h"

#ifdef VERSION_US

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

typedef struct { u8 r, g, b, a; } Func8AF04A54RGBA;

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

struct MenuRGBA {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
};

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
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} F8AF13718_Color;

typedef struct {
    u32 w;
} F8AF13718_Word;

typedef struct {
    u32 unk_00[321];
} unk_func_8AF145B4;

typedef struct {
    u8 r, g, b, a;
} Color;

typedef struct {
    u32 unk_00[321];
} unk_func_8AF166E0;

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

typedef struct { u32 words[0x52C / 4]; } Snapshot_8AF1DB40;

typedef struct {
    u32 unk_00[321];
} unk_func_8AF1DC14;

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

typedef struct Snapshot_8AF1E45C {
    u32 words[0x52C / 4];
} Snapshot_8AF1E45C;

typedef struct Payload_8AF1E4B8 {
    u32 words[0x504 / 4];
} Payload_8AF1E4B8;

typedef struct {
    u32 words[0x52C / 4];
} Snapshot_8AF1E9D4;

typedef struct Payload_8AF1EA34 {
    u32 words[0x504 / 4];
} Payload_8AF1EA34;

typedef struct { u16 h[7]; } Hdr14_8AF1EAC8;

typedef struct {
    u8 pad0[4];
    s32 type;
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} Func8AF1F130Arg;

typedef struct {
    u32 unk_00[321];
} unk_func_8AF1F378;

typedef struct {
    u32 unk_00[321];
} unk_func_8AF209E4;

#endif

typedef struct Fragment44ImageReference {
    s32 value;
} Fragment44ImageReference;

#ifdef VERSION_US

typedef struct {
    u32 unk_00[321];
} unk_func_8AF20F64;

typedef struct unk_func_8AF21C58 {
    u8 unk_00[64];
    s16 unk_40;
    u8 unk_42[2];
} unk_func_8AF21C58;

struct RGB { u8 r, g, b; };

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

#endif


/* Function prototypes */
#ifdef VERSION_US
s32 func_8AF00020(void);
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
#endif
void func_8AF1E4B0(void);
#ifdef VERSION_US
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
#endif

#endif // _FRAGMENT44_H_
