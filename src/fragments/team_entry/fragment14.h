#ifndef _FRAGMENT14_H_
#define _FRAGMENT14_H_

#include "global.h"

typedef struct unk_D_8130AEF4_entry {
    /* 0x000 */ u8 unk_000[US_JP(0x944, 0x8E4)];
    /* 0x944 */ s8 unk_944;
} unk_D_8130AEF4_entry;

typedef struct unk_D_8130AEF4 {
    /* 0x00000 */ u8 unk_00000[US_JP(0x1A148, 0x1A058)];
    /* 0x1A148 */ unk_D_8130AEF4_entry *unk_1A148;
} unk_D_8130AEF4;

typedef struct unk_D_8130B06C_node {
    /* 0x0000 */ u8 unk_0000[US_JP(0x4D94, 0x4D64)];
    /* 0x4D94 */ struct unk_D_8130B06C_node *unk_4D94;
    /* 0x4D98 */ struct unk_D_8130B06C_node *unk_4D98;
    /* 0x4D9C */ u8 unk_4D9C[4];
} unk_D_8130B06C_node; // size = 0x4DA0

typedef struct unk_func_8130B06C {
    /* 0x0000 */ s16 unk_0000[4];
    /* 0x0008 */ unk_D_8130B06C_node unk_0008[3];
    /* 0xE8E8 */ unk_D_8130B06C_node *unk_E8E8;
    /* 0xE8EC */ struct unk_D_8130AEF4 *unk_E8EC;
    /* 0xE8F0 */ f32 unk_E8F0;
    /* 0xE8F4 */ u8 unk_E8F4[US_JP(0xE8FC, 0xE86C) - US_JP(0xE8F4, 0xE864)];
    /* 0xE8FC */ f32 unk_E8FC;
    /* 0xE900 */ f32 unk_E900;
    /* 0xE904 */ f32 unk_E904;
    /* 0xE908 */ s32 unk_E908;
    /* 0xE90C */ s32 unk_E90C;
    /* 0xE910 */ u8 unk_E910;
    /* 0xE911 */ u8 unk_E911;
    /* 0xE912 */ u8 unk_E912;
    /* 0xE913 */ u8 unk_E913;
    /* 0xE914 */ u8 unk_E914;
    /* 0xE915 */ u8 unk_E915;
} unk_func_8130B06C;

typedef struct { u8 bytes[8]; } B220J4Bytes;

typedef struct unk_D_8131209C { u8 unk_00[3]; } unk_D_8131209C;

typedef struct { u8 pad[US_JP(0xE8EC, 0xE85C)]; void *owner; } B220J4Owner;

typedef struct { u8 pad[US_JP(0xE8F0, 0xE860)]; f32 f0, f1, f2, f3; } B220J4Floats;

typedef struct { u8 pad[US_JP(0xE908, 0xE878)]; s32 word0, word1; u8 mode, count, state, flag, enabled, last; } B220J4Tail;

typedef struct { u8 a, b, c, d, e, f, g, h; } B220J4Fields;

typedef struct { u8 bytes[4]; } B220J4Half;

typedef struct { B220J4Half first, second; } B220J4Nested;

typedef struct { u16 halves[4]; } B220J4Halves;

typedef struct { u8 first[2]; u16 middle; u8 last[4]; } B220J4Mixed;

typedef struct { u8 bytes[0x24]; } C14CEntry;

typedef struct {
    u8 pad0[US_JP(0xE8EC, 0xE85C)];
    u8 *object;
    u8 pad1[0x10];
    f32 value;
    u8 pad2[8];
    s32 counter;
    u8 selection;
    u8 pad3;
    u8 state;
    u8 mode;
    u8 index;
} C14CState;

typedef struct unk_func_8130D45C {
    s16 unk_00;
    s16 unk_02;
    s16 unk_04;
    s16 unk_06;
} unk_func_8130D45C;

typedef struct unk_D_8130EB04 {
    /* 0x00 */ s32 unk_00[8];
} unk_D_8130EB04; // size = 0x20

typedef struct unk_D_81312944 {
    /* 0x0 */ char unk_0;
} unk_D_81312944;

typedef struct unk_D_813120E0 {
    /* 0x00 */ void *unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ u8 unk_10[8];
    /* 0x18 */ s16 unk_18[4];
    /* 0x20 */ const s16 *unk_20;
} unk_D_813120E0; // size = 0x24

typedef struct unk_D_8130FD10 {
    /* 0x0 */ s16 unk_0[4];
} unk_D_8130FD10; // size = 0x8

typedef struct {
    f32 angles[4];
} Fragment14Angles;

typedef struct unk_func_81310800 {
    /* 0x00 */ u8 unk_00[0x38];
    /* 0x38 */ u8 unk_38; // phase byte (see func_8131109C)
    /* 0x39 */ u8 unk_39; // passed to func_81311C70 as its third argument
    /* 0x3A */ u8 unk_3A[0x48 - 0x3A];
    /* 0x48 */ s32 unk_48; // entry index (see func_8131109C)
    /* 0x4C */ u8 unk_4C[0x8C - 0x4C];
    /* 0x8C */ u8 unk_8C[6]; // per-entry byte indexed by unk_48; func_8130F970 tests it against 2
    /* 0x92 */ u8 unk_92[0xA8 - 0x92];
    /* 0xA8 */ s32 unk_A8; // any-selectable flag (set by func_8130FB58)
} unk_func_81310800;

typedef struct {
    // Second argument to the string lookups Text_GetString/Text_FormatString.
    u16 unk_00;
    u8 pad02[2];
    s16 value;
    u8 pad06[2];
} Frag14Entry;

typedef struct {
    u8 pad00[8];
    s16 anchor_x;
    s16 anchor_y;
    // -1 = box starts at the anchor, 0 = centered on it, 1 = ends at it.
    s16 align_x;
    s16 align_y;
    s8 unk_10;
    s8 unk_11;
    s8 unk_12;
    s8 unk_13;
    s8 font;
    s8 unk_15;
    s8 line_height;
    s8 unk_17;
    s16 fallback;
    u8 pad1A[2];
    u16 entry_count;
    u16 unk_1E;
    Frag14Entry *entries;
} Frag14Record;

typedef struct {
    Frag14Record *owner;
    f32 unk_04;
    f32 unk_08;
    s32 unk_0C;
    s16 box_x;
    s16 box_y;
    s16 box_width;
    s16 box_height;
    u8 status;
    s8 index;
    s8 unk_1A;
    u8 pad1B;
    // Set when any two consecutive entries have different values.
    s32 unk_1C;
} Frag14State;

typedef struct {
    u16 unk_00;
    u8 pad02[2];
    s16 value;
    s16 unk_06;
} Frag14EntryExt;

typedef struct {
    u8 pad00000[US_JP(0x1A138, 0x1A048)];
    s32 mode;
    u8 pad1A13C[4];
    u8 active;
    s8 requested;
    s8 slot;
    s8 selected;
    u8 pad1A144[4];
    u8 *data;
    u8 pad1A14C[0x18];
    char *title;
    s32 status;
    s32 pending;
} Fragment14SetupState;

typedef struct unk_D_81327800 {
    /* 0x0000 */ u8 unk_0000[US_JP(0xA170, 0xA080)];
    /* 0xA170 */ u8 *unk_A170;
    /* 0xA174 */ void *unk_A174;
    /* 0xA178 */ s32 unk_A178;
    /* 0xA17C */ u8 *unk_A17C;
    /* 0xA180 */ s32 unk_A180;
} unk_D_81327800;

typedef struct F14SelectionByte {
    u8 value;
} F14SelectionByte;

typedef struct unk_D_81303648_record {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ u32 unk_40_31 : 1;
} unk_D_81303648_record;

typedef struct unk_D_81303648_entry {
    /* 0x000 */ u8 unk_000[US_JP(0x900, 0x8A0)];
    /* 0x900 */ s8 unk_900[0x40];
    /* 0x940 */ unk_D_81303648_record *unk_940;
} unk_D_81303648_entry;

typedef struct unk_D_81303648_owner {
    /* 0x00000 */ u8 unk_00000[0x74];
    /* 0x00074 */ u8 unk_00074[0x98 - 0x74];
    /* 0x00098 */ u8 unk_00098[0xD18 - 0x98];
    /* 0x00D18 */ u8 unk_00D18[0xDA8 - 0xD18];
    /* 0x00DA8 */ u8 unk_00DA8[US_JP(0x1A142, 0x1A052) - 0xDA8];
    /* 0x1A142 */ s8 unk_1A142;
    /* 0x1A143 */ u8 unk_1A143[US_JP(0x1A148, 0x1A058) - US_JP(0x1A143, 0x1A053)];
    /* 0x1A148 */ unk_D_81303648_entry *unk_1A148;
    /* 0x1A14C */ u8 unk_1A14C[4];
    /* 0x1A150 */ s32 unk_1A150;
} unk_D_81303648_owner;

typedef struct unk_D_81302EE4_mon {
    /* 0x00 */ u8 species;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02[2];
    /* 0x04 */ s32 unk_04[US_JP(0x15, 0x14)];
} unk_D_81302EE4_mon; // size = 0x58

typedef struct unk_D_81302EE4_party {
    /* 0x00 */ unk_D_81302EE4_mon mon;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ u8 unk_5C[4];
} unk_D_81302EE4_party; // size = 0x60

typedef struct unk_D_81303648_slot {
    /* 0x000 */ void *unk_000;
    /* 0x004 */ u8 unk_004[4];
    /* 0x008 */ s8 unk_008;
    /* 0x009 */ s8 unk_009;
    /* 0x00A */ u8 unk_00A;
    /* 0x00B */ u8 unk_00B[0x11 - 0xB];
    /* 0x011 */ char unk_011[0x20 - 0x11];
    /* 0x020 */ unk_D_81302EE4_mon mon;
    /* 0x078 */ s32 unk_078;
#ifndef VERSION_JP
    /* 0x07C */ u8 unk_07C[4];
#endif
    /* 0x080 */ u8 unk_080[US_JP(0xCE8 - 0x80, 0xCE0 - 0x78)];
} unk_D_81303648_slot; // size = 0xCE8

typedef struct unk_func_81303648 {
    /* 0x0000 */ unk_D_81303648_slot slots[6];
    /* 0x4D70 */ u8 unk_4D70[US_JP(0x4D90, 0x4D60) - US_JP(0x4D70, 0x4D40)];
    /* 0x4D90 */ s16 unk_4D90;
    /* 0x4D92 */ u8 unk_4D92[US_JP(0x4DA0, 0x4D70) - US_JP(0x4D92, 0x4D62)];
    /* 0x4DA0 */ unk_D_81303648_owner *unk_4DA0;
    /* 0x4DA4 */ f32 unk_4DA4;
    /* 0x4DA8 */ u8 unk_4DA8[US_JP(0x4DAC, 0x4D7C) - US_JP(0x4DA8, 0x4D78)];
    /* 0x4DAC */ s32 unk_4DAC;
    /* 0x4DB0 */ s32 unk_4DB0;
    /* 0x4DB4 */ s32 unk_4DB4;
    /* 0x4DB8 */ u8 unk_4DB8[US_JP(0x4DBC, 0x4D8C) - US_JP(0x4DB8, 0x4D88)];
    /* 0x4DBC */ s8 unk_4DBC;
    /* 0x4DBD */ u8 unk_4DBD;
    /* 0x4DBE */ u8 unk_4DBE[6];
} unk_func_81303648;

typedef struct unk_func_81304A08_20 {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01[3];
    /* 0x04 */ s32 unk_04[US_JP(0x15, 0x14)];
} unk_func_81304A08_20; // size = 0x58

typedef struct unk_func_81304A08 {
    /* 0x000 */ u8 unk_000[0x20];
    /* 0x020 */ unk_func_81304A08_20 unk_020;
    /* 0x078 */ u8 unk_078[US_JP(0xC70, 0xC6C)];
} unk_func_81304A08; // size = 0xCE8

typedef struct {
    u8 unk[8];
} UnkStruct8_81304C58;

typedef struct {
    s16 x;
    s16 y;
    s16 width;
    s16 height;
} Fragment14PanelRect;

struct Fragment14GridOrigin {
    u32 header;
    s16 x, y;
};

typedef struct unk_D_81306F74_owner {
    /* 0x00000 */ u8 unk_00000[US_JP(0x15370, 0x152B0)];
    /* 0x15370 */ u8 unk_15370[1];
} unk_D_81306F74_owner;

typedef struct unk_func_81306F74 {
    /* 0x00000 */ s16 unk_00000[4];
    /* 0x00008 */ u8 unk_00008[US_JP(0x137AC, 0x136EC) - 0x8];
    /* 0x137AC */ unk_D_81306F74_owner *unk_137AC;
    /* 0x137B0 */ u8 unk_137B0[US_JP(0x137D0, 0x13710) - US_JP(0x137B0, 0x136F0)];
    /* 0x137D0 */ f32 unk_137D0;
    /* 0x137D4 */ u8 unk_137D4[US_JP(0x137EC, 0x1372C) - US_JP(0x137D4, 0x13714)];
    /* 0x137EC */ s32 unk_137EC;
    /* 0x137F0 */ s32 unk_137F0;
    /* 0x137F4 */ u8 unk_137F4;
    /* 0x137F5 */ u8 unk_137F5;
} unk_func_81306F74;

typedef struct unk_func_81307128_entry {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09[0x18 - 0x9];
} unk_func_81307128_entry;

typedef struct unk_func_81307128 {
    /* 0x00000 */ unk_func_81307128_entry entries[US_JP(0x137B8, 0x136F8) / 0x18];
    /* 0x137B8 */ f32 unk_137B8;
    /* 0x137BC */ u8 unk_137BC[US_JP(0x137F4, 0x13734) - US_JP(0x137BC, 0x136FC)];
    /* 0x137F4 */ u8 unk_137F4;
    /* 0x137F5 */ u8 unk_137F5[US_JP(0x137F9, 0x13739) - US_JP(0x137F5, 0x13735)];
    /* 0x137F9 */ u8 unk_137F9;
} unk_func_81307128;

typedef struct F8130785C_Record {
    u8 count;
    u8 unk_01;
    u8 pad[2];
    u8 *items[5];
} F8130785C_Record;

typedef struct F8130785C_State {
    u8 unk_00000[8];
    F8130785C_Record records[16];
} F8130785C_State;

typedef struct F8130785C_Tail {
    u8 unk_0000[US_JP(0x37AC, 0x36EC)];
    u8 *unk_137AC;
    u8 *unk_137B0;
    u8 unk_137B4[US_JP(0x37F4, 0x3734) - US_JP(0x37B4, 0x36F4)];
    u8 unk_137F4;
    u8 unk_137F5[3];
    s8 unk_137F8;
    u8 unk_137F9[2];
    u8 unk_137FB;
} F8130785C_Tail;

typedef struct F8130785C_Flags { u32 pad:5; u32 bit26:1; u32 rest:26; } F8130785C_Flags;

typedef struct {
    u8 species;
    u8 item;
    u8 pad2[0x1B];
    u8 level;
    u8 pad1E[0x16];
    char name[US_JP(0x2C, 0x24)];
    u8 icon[US_JP(0xCE8 - 0x60, 0xCE0 - 0x58)];
} F14Mon;

typedef struct unk_tail { u8 pad[US_JP(0x137F5, 0x13735)]; u8 state; } unk_tail;

typedef struct unk_8130924C_entry {
    u8 pad0[8];
    u8 flag;
    u8 data;
    u8 pad1[0xE];
} unk_8130924C_entry;

typedef struct F8130A044_State { u8 pad[US_JP(0x137BC, 0x136FC)]; f32 unk_137BC; u8 pad2[US_JP(0x137E4, 0x13724) - US_JP(0x137C0, 0x13700)]; s32 unk_137E4; } F8130A044_State;

/* Function prototypes */
void func_8130A5D0(u8 *arg0);
s32 func_8130A708(u8 *arg0);
s32 func_8130A760(const u8 *arg0);
void func_8130A88C(u8 *arg0);
f32 func_8130A98C(unk_func_8130B06C *arg0);
s32 func_8130A9C8(u8 *arg0);
s32 func_8130A9DC(void *arg0);
s32 func_8130AA18(u8 *arg0);
s32 func_8130AA54(u8 *arg0, s32 arg1);
void func_8130AC40(unk_func_8130B06C *arg0, s32 arg1, s32 arg2, f32 arg3);
void func_8130AF94(unk_func_8130B06C *arg0);
void func_8130B06C(unk_func_8130B06C *arg0);
void func_8130B0E0(unk_func_8130B06C *arg0);
void func_8130B12C(void *arg0);
s32 func_8130B1F4(u8 *arg0);
f32 func_8130B4E8(unk_func_8130B06C *arg0, s16 *rect);
s32 func_8130B74C(void *arg0);
s32 func_8130B770(void *arg0);
s32 func_8130B7F8(void *arg0);
s32 func_8130B88C(void *arg0);
void func_8130B91C(void *arg0);
void func_8130B95C(void *arg0);
void func_8130B9A0(void *arg0);
void func_8130B9F4(void *arg0);
void func_8130BA48(void *arg0);
s32 func_8130BADC(void *arg0);
s32 func_8130BC44(void *arg0);
s32 func_8130BD2C(void *arg0);
s32 func_8130BDB8(unk_func_8130B06C *arg0);
s32 func_8130BF1C(unk_func_8130B06C *arg0);
s32 func_8130BFCC(void *arg0);
s32 func_8130BFF0(void *arg0);
s32 func_8130C0BC(void *arg0);
s32 func_8130C14C(void *arg0);
s32 func_8130C270(void *arg0);
void func_8130C570(void *arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4, void *arg5);
s32 func_8130CDD4(void *arg0);
s32 func_8130CE30(u8 *arg0);
s32 func_8130CE3C(u8 *arg0);
s32 func_8130CEAC(u8 *arg0);
f32 func_8130CEF0(u8 *arg0, u8 *arg1);
f32 func_8130D098(u8 *arg0, unk_func_8130D45C *arg1);
f32 func_8130D1FC(u8 *arg0, unk_func_8130D45C *arg1);
f32 func_8130D340(u8 *arg0, unk_func_8130D45C *arg1);
void func_8130D45C(u8* arg0, unk_func_8130D45C* arg1, unk_func_8130D45C* arg2);
void func_8130D4E0(u8 *arg0, s16 *pos);
void func_8130D6A4(u8 *arg0);
void func_8130DA04(u8 *arg0, void *arg1);
void func_8130EA8C(u8 *arg0, u8 *arg1);
void func_8130EC94(u8 *arg0);
void func_8130EC9C(u8 *arg0);
void func_8130EF88(u8 *arg0);
void func_8130F09C(u8 *arg0);
void func_8130F0FC(u8 *arg0);
void func_8130F184(u8 *arg0);
void func_8130F218(u8 *arg0);
void func_8130F270(u8 *arg0);
s32 func_8130F630(u8 *arg0);
void func_8130F69C(void);
f32 func_8130F6A4(u8 *arg0, s16 *arg1, u8 *arg2);
f32 func_8130F794(u8 *arg0, s16 *arg1);
void func_8130F8B4(u8 *arg0, s32 arg1);
s32 func_8130F970(void *arg0, s32 arg1);
void func_8130FA0C(u8 *arg0);
void func_8130FB58(u8 *arg0);
void func_8130FBC0(void *arg0);
void func_8130FE28(u8 *arg0);
s32 func_8130FE8C(u8 *arg0);
s32 func_8130FE9C(u8 *arg0);
void func_8130FEB8(void);
void func_8130FEC0(u8 *arg0, f32 arg1);
s32 func_8130FF18(u8 *arg0);
f32 func_8130FF70(f32 arg0);
f32 func_8130FFE0(f32 arg0, f32 arg1);
f64 MathUtil_Atan2d_fragment14(f64 arg0, f64 arg1);
s32 func_8131058C(u8 *arg0);
s32 func_813107A0(u8 *arg0);
s32 func_81310800(unk_func_81310800 *arg0);
void func_81310A14(u8 *arg0);
void func_81310BF8(s32 arg0);
s32 func_813110F0(Frag14State *arg0, Frag14Record *arg1, s32 arg2);
f32 func_81311368(u8 *arg0, s16 *arg1);
void func_813114B8(Frag14State *arg0, s16 arg1);
void func_81311894(u8 *arg0);
void func_813119E4(u8 *arg0);
void func_81311A3C(u8 *arg0);
void func_81311A90(u8 *arg0);
void func_81311A9C(u8 *arg0);
void func_81300020(s32 arg0);
s32 func_81300064(s32 arg0);
void func_813000DC(u8 *arg0);
s32 func_813000E4(void *arg0);
void func_81300244(s32 arg0, s32 arg1, s32 arg2);
s32 func_813002D0(void *arg0);
s32 func_81300314(void *arg0, s32 arg1, s32 arg2);
void func_81300350(void);
void func_81300570(Fragment14SetupState *arg0);
void func_81300B48(u8 *arg0);
s32 Fragment14_GetSelectionExitStatus(void *arg0);
void func_81300BA0(s32 arg0);
void func_81300E34(void *arg0);
void Fragment14_InitSelectionAdvance(void *arg0);
void Fragment14_InitSelectionPreview(void *arg0);
void func_813010B0(Fragment14SetupState *arg0);
void Fragment14_InitSelectedController(void *arg0);
s8 func_8130125C(void *arg0, s32 arg1);
void Fragment14_InitSelectionPanelMode0(void *arg0);
void Fragment14_InitSelectionPanelMode2(void *arg0);
void Fragment14_InitSelectionPanelMode1(void *arg0);
void func_813014D0(void *arg0);
void func_8130150C(void *arg0);
void Fragment14_UpdateSlotDialog(void *arg0, s32 arg1);
void Fragment14_UpdateSelectionPreview(void *arg0, s32 arg1);
void Fragment14_UpdateSelectionPage(void *arg0, s32 arg1);
void Fragment14_UpdateControllerDialog(void *arg0, s32 arg1);
void Fragment14_UpdateSelectionCommit(void *arg0, s32 arg1);
void func_81301BDC(s32 arg0, s32 arg1);
void func_81301C54(s32 arg0, s32 arg1);
void func_81301CCC(u8 *arg0, s32 arg1);
void func_81301CD8(u8 *arg0, s32 arg1);
void func_81301CE4(s32 arg0);
void func_81301D94(s32 arg0);
void func_81301DD8(s32 arg0, s32 arg1);
void func_81301E80(s32 arg0, s32 arg1);
void func_81301EC4(s32 arg0, s32 arg1);
void func_81301F08(s32 arg0, s32 arg1);
void func_81301F4C(u8 *arg0, s32 arg1);
void func_81301F58(u8 *arg0, s32 arg1);
void Fragment14_EnterSelectionState(void *arg0, s32 arg1);
s32 func_81302290(void *arg0);
s32 func_813022D8(void *arg0);
s32 func_813022F4(void *arg0, void *arg1);
void func_81302390(void *arg0);
void func_81302438(void *arg0);
s32 func_8130251C();
void func_81302634(void);
void func_8130267C(u8 *arg0);
void func_81302854(void);
void Fragment14_PreloadSelectionResource(u8 *arg0);
s32 func_813029F0(s32 arg0, s32 arg1);
s32 func_81302BC0(u8 *arg0);
s32 func_81302C40(const u8 *arg0);
s32 func_81302C64(u8 *arg0);
s32 func_81302CA4(u8 *arg0);
f32 func_81302CB4(u8 *arg0, s16 *arg1);
void func_813031D8(u8 *arg0);
void func_81303228(u8 *arg0);
void func_81303230(u8 *arg0);
void func_81303240(u8 *arg0);
void func_81303248(u8 *arg0);
void func_813032B0(u8 *arg0);
void func_813032D0(void *arg0);
void func_81303364(void *arg0);
void func_813033DC(u8 *arg0);
void func_8130345C(void *arg0);
void func_813034E8(u8 *arg0);
void * func_813035A0(void *arg0);
void func_81303648(unk_func_81303648 *arg0, s32 arg1);
void func_813037F0(u8 *arg0);
void func_813038D0(unk_func_81303648 *arg0);
s32 func_81303A38(void *arg0);
void func_81303A88(unk_func_81303648 *arg0);
void func_81303BF4(u8 *arg0);
void func_81303CA0(void *arg0);
void func_81303D04(void *arg0);
void func_81303D60(u8 *arg0);
void func_81303E20(u8 *arg0);
void func_81303EA8(void *arg0);
s32 func_81304248(u8 *arg0);
s32 func_81304678(u8 *arg0, u8 *arg1);
s32 func_81304884(u8 *arg0, s32 arg1);
void func_813049AC(u8 *arg0, s16 *arg1);
s32 func_81304A08(u8 *arg0, unk_func_81304A08_20 *out);
void func_81304BB0(u8 *arg0, s32 arg1);
void func_81304C58(u8 *arg0, u8 *arg1);
f32 Fragment14_InterpolatePanelRectangle(u8 *arg0, u8 *arg1);
s32 func_81304E14(u8 *arg0);
s32 func_81304E24(u8 *arg0);
s32 Fragment14_UpdatePanelInput(u8 *arg0);
s32 func_8130500C(u8 *arg0);
s32 func_81305068(void *arg0);
s32 func_813050C0(u8 *arg0);
void Fragment14_UpdatePanelState(u8 *arg0, void *arg1);
void Fragment14_DrawPanelContents(Fragment14PanelRect *rectangle, f32 arg1, s32 arg2, f32 *arg3, void *arg4);
void Fragment14_DrawSelectionPanel(u8 *arg0, void *arg1);
s32 Fragment14_GetPanelResult(u8 *arg0);
s32 func_813055E0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_8130560C(void *arg0, s32 arg1);
s32 func_81305634(void *arg0);
f32 func_813056A0(void *arg0);
f32 func_8130571C(void *arg0);
f32 Fragment14_ComputeGridRectangles(void *arg0, void *arg1, void *arg2, void *arg3);
void Fragment14_ComputeGridCursorPosition(u8 *arg0, s16 *arg1);
void func_81305BA8(void *arg0, s32 *arg1, s32 *arg2);
void Fragment14_ConfirmGridSelection(u8 *arg0);
void func_813061E8(u8 *arg0);
void func_81306208(u8 *arg0);
void func_81306264(u8 *arg0);
void func_813062C0(u8 *arg0);
void Fragment14_ScrollGridForward(u8 *arg0);
void func_813064E8(u8 *arg0);
void func_8130662C(u8 *grid);
void func_81306780(u8 *arg0);
void Fragment14_UpdateGridCursorStep(u8 *arg0);
void func_813068FC(void *arg0);
void func_81306954(void *arg0);
void func_813069B0(u8 *arg0);
void Fragment14_UpdateGridState(u8 *arg0, void *arg1);
void Fragment14_BeginGridClose(u8 *arg0);
s32 func_81306EE0(u8 *arg0, s32 arg1);
s32 func_81306F20(void *arg0);
void func_8130707C(void *arg0, s32 arg1);
void func_81307128(unk_func_81307128 *arg0, s32 arg1, s32 arg2);
void func_813071FC(void);
void * func_81307204(void *arg0, s32 arg1);
s32 func_81307228(unk_func_81306F74 *arg0);
void func_81307570(void *arg0, void *arg1, s32 arg2, s32 arg3);
void func_81307C94(void *arg0);
void func_81307D08(void *arg0);
s32 func_81308014(void);
void func_81308F54(void *arg0);
void func_8130911C(void *arg0);
void func_813091E0(void *arg0);
void func_8130924C(void *arg0);
void func_81309394(void *arg0);
void func_813094E0(void *arg0);
void func_81309550(void *arg0);
void func_813095C4(void *arg0, u16 arg1, s32 arg2);
void func_813096B4(void *arg0);
void func_81309820(void *arg0);
void func_813098B0(void *arg0);
void func_81309ACC(u8 *arg0);
void func_81309AE0(void *arg0);
void func_81309D34(void *arg0);
void func_81309DD8(void *arg0);
f32 func_81309E80(f32 arg0);
void func_81309EB0(void *arg0);


s32 func_8130A460(void *arg0, s32 arg1, s32 arg2, void *arg3);
void func_8130A778(u8 *arg0, s32 arg1, u8 (*callback)(u8));
u8 func_8130A880(u8 arg0);
void func_8130A8E0(void *arg0, s32 arg1);
f32 func_8130AAA8(unk_func_8130B06C *arg0, f32 arg1, f32 arg2);
void func_8130AEF4(void *arg0, void *arg1, s32 arg2);
void func_8130B220(void *arg0, void *arg1, s32 arg2, s32 arg3);
void func_8130B320(void *arg0, void *arg1, s32 arg2, s32 arg3);
s32 func_8130B620(void *arg0, s32 arg1);
void func_8130E99C(u8 *arg0, s32 arg1, s32 arg2, u8 *arg3);
s32 func_813102A4(u8 *arg0, s32 arg1, s32 arg2);
void func_813000BC(void *arg0, s32 arg1);
void Fragment14_UpdateTitleText(void *arg0, s32 arg1);
void Fragment14_ConfigureControllerSelection(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void Fragment14_AdvanceSelectionSlot(void *arg0, s32 arg1);
void func_81300BE8(void *arg0, void *arg1, s32 arg2);
void func_81301648(Fragment14SetupState *arg0, s32 arg1);
s32 func_813026D0(s32 arg0);
void func_81302E58(void *arg0, s32 arg1);
s32 func_81304178(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_81304788(u8 *arg0, s32 *arg1, s32 arg2);
void func_81304C3C(u8 *arg0, s32 arg1, s32 arg2);
void func_81305A10(void *arg0, void *arg1, f32 arg2);
void func_81305C54(void *arg0, void *arg1, f32 arg2);
void func_81305FB4(void *arg0, void *arg1, f32 arg2);
void Fragment14_ResetGrid(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, void *arg4);
s32 func_81307600(void *arg0p, s32 arg1);
s32 func_8130785C(void *arg0, void *arg1, s32 arg2);
void func_81307DC0(void *arg0, s32 arg1, s32 arg2, s32 arg3, void *arg4);
void func_81308078(u8 *arg0, s16 x0, s16 y, s16 x1, s16 y1, F14Mon *arg5);
void func_81309740(void *arg0, s32 arg1, s32 arg2);

#endif // _FRAGMENT14_H_
