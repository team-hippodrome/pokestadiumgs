#ifndef _FRAGMENT31_H_
#define _FRAGMENT31_H_

#include "global.h"

/* Byte block of fragment 31 that the Lab PC code assigns to (D_882345F4 = obj) and then
 * reads/writes by byte offset. */
extern u8 *D_882345F4;
#include "fragment30_globals.h"

typedef struct unk_func_88200320_record {
    u16 halfwords[59];
} unk_func_88200320_record;

typedef struct BoxEntry58 {
    u8 unk_00[8];
    u8 data[0x58];
} BoxEntry58;

typedef struct Box {
    u8 unk_00[0xC];
    s32 changed;
    BoxEntry58 **entries;
    u8 unk_14;
    u8 count;
} Box;

typedef struct BoxGroup {
    s32 type;
    s32 port;
    u8 unk_08[4];
    Box **boxes;
    u8 count;
} BoxGroup;

typedef struct LabPCStorageList {
    u8 count;
    u8 capacity;
    void *entries;
    s32 changed;
} LabPCStorageList;

typedef struct unk_D_88A01C30_20_entry {
    /* 0x00 */ u8 *unk_00;
    /* 0x04 */ u8 unk_04;
} unk_D_88A01C30_20_entry;

typedef struct unk_D_88234634 {
    u8 *entries;
    u8 unk_04[8];
} unk_D_88234634;

typedef struct unk_88201420_rec {
    u16 unk_00[0x3B];
} unk_88201420_rec;

typedef struct {
    u8 pad[0xC];
    void **entries;
    u32 unused;
} EntryRow_88201ED0;


typedef struct {
    u8 unk_00;
    u8 unk_01;
} BagEntry;

typedef struct { u16 h[0x3B]; } Rec76;

struct Record0 { u8 bytes[0x74]; u16 tail; };

typedef struct {
    s16 slideX;
    s16 slideXStep;
    s16 slideY;
    s16 slideYStep;
    s16 selection;
    s16 unk_0A;
    struct {
        s32 enabled;
    } mask;
    u8 unk_10[0xA];
    s16 width;
    u8 unk_1C[8];
    s32 nextMode;
    s32 returnState;
    s32 state;
} LabPcMainMenu;

typedef struct { s32 a, b; } Pair8_882041F0;

typedef struct {
    u8 unk_00[0x10];
    s16 unk_10;
    s16 unk_12;
    u8 unk_14[0x18];
} unk_D_88234700_Record;

typedef struct {
    u8 index; // selects the entry of records read by func_88208FF0
    u8 unk_01[7];
    unk_D_88234700_Record records[2];
} unk_D_88234700;

typedef struct {
    s32 unk_00; // func_88207F18(1, index) result
    s8 delta;   // records[index].unk_10 - records[index].unk_12
    u8 index;
} unk_func_88208FF0;

typedef struct { u8 a; u8 b; } Pair9278;

typedef struct {
    s16 flags;
    u16 reserved;
    s32 state;
    s16 position;
    s16 start;
    u16 count;
    u8 visible;
    u8 stride;
    s16 scroll;
    s16 base;
    u8 tail[24];
} F31SelectionScroll;

typedef struct {
    u8 slot;
    u8 reserved[11];
    s32 list[2];
    F31SelectionScroll records[2];
    u8 reservedTail[0x44];
    s32 enabled[2];
    s32 position;
    u8* selectedRecord;
    s16 lower;
    s16 upper;
} F31SelectionState;

typedef struct {
    u8 reserved;
    u8 count[4];
    u8 lower[4];
} F31Limits;

typedef struct {
    u8* other;
    u8 deltas[2];
    u8 slot;
    u8 counts[2];
    u8 reserved[3];
} F31Transfer;

typedef struct {
    u8 type;
    u8 count;
} F31Item;

typedef struct unk_D_88A01C30_20 {
    /* 0x00 */ void **unk_00;
    /* 0x04 */ u8 unk_04[0x10];
} unk_D_88A01C30_20; // size = 0x14, array at D_88A01C30 + 0x20

typedef struct unk_D_88234720 {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ u8 unk_18[0x14];
} unk_D_88234720; // size = 0x2C

typedef struct unk_D_88234720_ctl {
    /* 0x00 */ u8 cur;
    /* 0x01 */ u8 unk_01[0xB];
    /* 0x0C */ unk_D_88234720 slots[2];
} unk_D_88234720_ctl;

typedef struct { u8 pad[8]; s16 position; s16 start; u16 count; u8 pad2[0x14]; s16 residual; u8 pad3[8]; } Scroll183700;

typedef struct { u8 slot; u8 reserved[0xB]; Scroll183700 records[2]; } State183700;

typedef struct {
    u8 *unk_00;
    u8 unk_04;
    u8 unk_05[0x10];
    u8 unk_15;
} unk_func_88212A94;

typedef struct { u8 *entries; u32 unk_04; u32 unk_08; } StorageListEntryPointerRecord;

typedef struct {
    u8 unk_00[8];
    s16 position;
    s16 start;
    u16 count;
    u8 visible;
    u8 step;
    s16 scroll;
    u8 unk_12[16];
    s16 residual;
    u8 unk_24[8];
} StorageListScrollRecord;

typedef struct unk_D_8823463C {
    u8 unk_00;
    u8 unk_01[11];
} unk_D_8823463C;

typedef struct {
    u8 *entry;
    u8 *other;
    s8 row;
    s8 otherRow;
    u8 column;
    u8 otherColumn;
} StorageListMessage;

typedef struct {
    u8 unk_00[0x15];
    s8 unk_15;
    u8 unk_16[0x16];
} LabPCScrollRec186690;

typedef struct {
    u8 pad[12];
    StorageListScrollRecord rec[2];
} LabPCScrollBlock186690;

typedef struct {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ StorageListScrollRecord rec[2];
} Storage882143EC;

typedef struct { u8 pad[8]; s16 position; s16 start; u8 pad2[0x20]; } Scroll18690;

typedef struct { u8 slot; u8 reserved[0xB]; Scroll18690 records[2]; u8 pad[0xC]; s32 position; } State18690;

typedef struct { s16 pad; s16 x; s16 y; } StE4;

typedef struct { u8 *p; s32 pad; u8 idx; } StD0;

typedef struct { u8 *p; u8 idx; } StC4;

typedef struct { s32 active; s8 m; u8 widths[4][7]; u8 pad21[3]; s32 vals[4][7]; u8 pad94[4]; s16 cur; s16 pad9A; s32 x9C; s16 *pA0; s16 *pA4; s16 *pA8; u8 envAC[12]; u8 envB8[12]; } Stage8821;

typedef struct unk_D_88234758 { u16 unk_00; u8 unk_02; u8 unk_03; u8 unk_04[3]; s8 unk_07[2]; u8 unk_09[4]; } unk_D_88234758;

typedef struct {
    u32 words[8];
} unk_func_8821C2F4_000;

typedef struct {
    unk_func_8821C2F4_000 unk_00;
    s32 unk_20;
    s32 unk_24;
    s16 unk_28;
    s16 unk_2A;
    s16 unk_2C;
} unk_func_8821C2F4;

typedef struct S1_unk_func_88316128 {
    /* 0x00 */ char unk00[0x8];
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ char unk09[0xD];
    /* 0x16 */ u16 unk_16;
    /* 0x18 */ char unk18[0x14];
    /* 0x2C */ u8 unk_2C;
    /* 0x2E */ u16 unk_2E;
    /* 0x30 */ u16 unk_30;
    /* 0x32 */ u16 unk_32;
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u16 unk_36;
    /* 0x38 */ u8 unk_38;
    /* 0x39 */ char unk39[0xA];
    /* 0x43 */ u8 unk_43;
} S1_unk_func_88316128;

typedef struct {
    u8 pad_00[8];
    u8 unk_08;
} Func8821C924Leaf;

typedef struct {
    Func8821C924Leaf *unk_00;
    u8 unk_04;
} Func8821C924Inner;

typedef struct {
    Func8821C924Inner *unk_00;
    s8 unk_04;
} Func8821C924Item;

typedef struct { u16 unknown_00; u16 flags; u32 unknown_04[3]; } Quad8821CE40;

typedef struct {
    u8 unk_00[0x10];
    s16 unk_10;
    s16 unk_12;
    u8 unk_14[0x18];
    s32 unk_2C;
    s32 unk_30;
    s32 unk_34;
} LabPCStateChild;

typedef struct {
    LabPCStateChild *unk_00;
    u8 unk_04[0xC];
} LabPCStateRecord;

typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ u16 unk_0C;
    /* 0x0E */ u8 unk_0E;
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ u8 unk_12[0x10];
    /* 0x22 */ s16 unk_22;
} LabPCStateSelection;

typedef struct {
    /* 0x00 */ void **unk_00;
    /* 0x04 */ s16 unk_04;
} LabPCStateList;

/* Lab PC screen state, pointed to by D_882347F0. */
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ LabPCStateChild *unk_08;
    /* 0x0C */ LabPCStateList *unk_0C;
    /* 0x10 */ LabPCStateSelection *unk_10;
    /* 0x14 */ void *unk_14;
    /* 0x18 */ u8 unk_18[0x3C];
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ LabPCStateRecord unk_58;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ s16 x, y, left, top, width, row_height;
    /* 0x78 */ u32 color1;
    /* 0x7C */ s16 x2, unk_7E, width2, unk_82;
    /* 0x84 */ u32 color2;
    /* 0x88 */ s16 x3, unk_8A, width3, unk_8E;
    /* 0x90 */ u32 color3;
    /* 0x94 */ s16 text_x, text_y, text_x2, text_x3;
    /* 0x9C */ u8 states[0x400];
    /* 0x49C */ s32 unk_49C;
    /* 0x4A0 */ u8 delay;
    /* 0x4A4 */ u8 (*unk_4A4)(u8);
} LabPCState;

extern LabPCState *D_882347F0;

typedef struct {
    s32 enabled;
    u8 *flags;
} F31TextMask;

typedef struct {
    s32 unk0;
    u8 *unk4;
} F31Flags;

typedef struct unk_func_882226F0 {
    u8 *unk_00;
    s16 unk_04;
    s16 unk_06;
    u8 unk_08;
    u8 unk_09;
    s16 unk_0A;
    s16 unk_0C[3];
    s16 unk_12[3];
    s16 unk_18;
    s16 unk_1A;
    s16 unk_1C;
} unk_func_882226F0;

typedef struct F31SelectionTail {
    s16 current;
    s8 choices[2];
} F31SelectionTail;

typedef struct Func88224554StateV2 {
    u8 pad00[0xC];
    s16 cursor;
    u8 pad0E[0x26];
    s16 slot;
    u8 assigned[5];
    u8 choices[256];
} Func88224554StateV2;

typedef struct {
    /* 0x000 */ u8 unk_000[0xE];
    /* 0x00E */ s16 top;      // first list row shown
    /* 0x010 */ u16 count;
    /* 0x012 */ u8 visible;
    /* 0x013 */ u8 unk_013;
    /* 0x014 */ s16 cursorY;
    /* 0x016 */ u8 unk_016[0x10];
    /* 0x026 */ s16 scroll;   // pixel offset while the list scrolls
    /* 0x028 */ u8 unk_028[8];
    /* 0x030 */ s32 unk_030;  // nonzero highlights every slot box
    /* 0x034 */ s16 cursor;
    /* 0x036 */ u8 slots[4];
    /* 0x03A */ u8 unk_03A;
    /* 0x03B */ u8 list[0xFB];
    /* 0x136 */ u8 envelope[1];
} Menu8822497C;

typedef struct Func88227224Pair {
    s32 unk0;
    s32 unk4;
} Func88227224Pair;

typedef struct Func882277F8Data {
    u8 pad00[0x10];
    u16 countA;
    u8 pad12[6];
    s32 blockA;
    u8 pad1C[4];
    u16 countB;
    u8 pad22[6];
    s32 blockB;
    u8 pad2C[12];
    s32 *arrayA;
    s32 *arrayB;
} Func882277F8Data;

typedef struct {
    u8 unk[0x18];
} Unk88227A60Entry;

typedef struct List197640 {
    /* 0x0 */ void *entries;
    /* 0x4 */ u16 count;
    /* 0x6 */ s16 selected;
    /* 0x8 */ s32 anyDone;
    /* 0xC */ u8 *done;
} List197640;

typedef struct { u8 b[0x4C]; } T4C;

typedef struct {
    u8 unused[0x5C];
    u8 selected;
    u8 padding[3];
    void (*callback)(void);
} Cleanup_88228A48;

typedef struct {
    u8 unused[0x60];
    u8 selected;
    u8 padding[3];
    void (*callback)(void);
} Cleanup_88228DA8;

typedef struct {
    u8 unused[0x1AC];
    u8 selected;
    u8 padding[7];
    void (*callback)(void);
} Cleanup_88229138;

typedef struct {
    /* 0x000 */ void *window;
    /* 0x004 */ s16 unk_04;
    /* 0x006 */ s16 unk_06;
    /* 0x008 */ s32 unk_08;
    /* 0x00C */ s32 unk_0C;
    /* 0x010 */ s32 unk_10;
    /* 0x014 */ u8 unk_14[6];
    /* 0x01A */ s16 unk_1A;
    /* 0x01C */ u8 unk_1C[0x1AC - 0x1C];
    /* 0x1AC */ u8 result;
    /* 0x1AD */ u8 unk_1AD;
    /* 0x1AE */ u8 unk_1AE;
    /* 0x1AF */ s8 unk_1AF;
    /* 0x1B0 */ s8 unk_1B0;
    /* 0x1B1 */ s8 unk_1B1;
} unk_D_882348B0;

typedef struct unk_func_88002720 {
    s32 unk_00;
    u8 *unk_04;
} unk_func_88002720;

typedef struct {
    u8 *codes;
    u8 unk_04;
    volatile u8 count;
} F31RowSet;

typedef struct {
    u8 unk_00[4];
    u8 unk_04;
    u8 unk_05[0x1F];
    u16 unk_24;
    u8 unk_26[0x1A];
    s16 cursor;    // func_88002720 moves it; func_8822C4A0 switches on it
    u8 unk_42[0xA];
    u8 unk_4C[1];  // per-cursor byte; nonzero rejects A with sound 73
} unk_D_88234920;

typedef struct { u8 first, second; } LabPCBytePair;

typedef struct LabPCSortControl {
    s32 collection;
    u8 *selection;
    u8 (*rank)(u8);
} LabPCSortControl;

typedef struct {
    u8 **items;
    u16 count;
    s16 cursor;
    s32 blocked;
    u8 *flags;
} LabPCOwnedList;

typedef struct {
    u8 unk_00;
    u8 *unk_04;
    u8 *unk_08;
    s32 unk_0C;
    s16 unk_10;
    s32 unk_14;
    u8 *unk_18;
    u8 unk_1C[3];
    void *unk_20[3];
    u16 unk_2C;
    s16 unk_2E;
    s32 unk_30;
    LabPCOwnedList list1;
    LabPCOwnedList list2;
    s32 unk_54;
    s16 unk_58;
    s16 unk_5A;
    u8 unk_5C[4];
    u8 **unk_60;
    u8 **unk_64;
} LabPCListChoiceState;

typedef struct GridData {
    /* 0x00 */ u8 unk00[0x10];
    /* 0x10 */ s32 *unk10;
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 unk15;
} GridData;

typedef struct Grid {
    /* 0x00 */ u32 unk0;
    /* 0x04 */ s16 x;
    /* 0x06 */ s16 y;
    /* 0x08 */ GridData *unk8;
} Grid;

typedef struct {
    u8 unk_00[2];
    s16 x;
    s16 y;
    u16 width;
} unk_D_882349C0;

typedef struct {
    s8 unk_00;
    s8 unk_01;
    u16 unk_02;
} unk_func_882313A4;

typedef struct LabPCPairMotion {
    LabPCBytePair *entries[2];
    s8 rows[2];
    u8 column;
} LabPCPairMotion;

typedef struct LabPCQuantityMotion {
    F31Item *item;
    s8 rows[2];
    u8 source_column;
    u8 counts[2];
} LabPCQuantityMotion;

typedef struct LabPCListSwapMotion {
    void *lists[2];
    s8 rows[2];
    u8 column;
} LabPCListSwapMotion;

typedef struct LabPCCrossListSwap {
    void *lists[2];
    s8 rows[2];
} LabPCCrossListSwap;

typedef struct LabPCCrossListMove {
    void *list;
    s8 rows[2];
    u8 column;
} LabPCCrossListMove;

typedef struct LabPCListFadeMotion {
    void *list;
    s8 row;
    u8 column;
} LabPCListFadeMotion;

typedef struct LabPCExchangeEntries {
    void **entries;
    u8 metadata[4];
} LabPCExchangeEntries;

typedef struct LabPCFieldSwapMotion {
    u8 *entries[2];
    s8 rows[2];
} LabPCFieldSwapMotion;

typedef struct LabPCRecordTransferMotion {
    s8 *entries[2];
    s8 rows[2];
    u8 columns[2];
} LabPCRecordTransferMotion;

typedef struct LabPCMoveFieldMotion {
    u8 *entry;
    // Move-slot index chosen by func_88902B70, or the replacement-slot cursor.
    //@src/fragments/38/fragment38_1D8160.c
    s8 field;
} LabPCMoveFieldMotion;

typedef struct LabPCWindowCoordinates {
    u8 unk_00[16];
    s16 y;
} LabPCWindowCoordinates;

typedef struct LabPCStatFieldMotion {
    u8 *entry;
    s32 kind;
    s8 fields[2];
    u16 old_values[2];
    u16 new_values[2];
} LabPCStatFieldMotion;

/* Function prototypes */
u8 func_882002F8(u8 *arg0, u8 *arg1);
u32 func_8820030C(u32 *arg0, u32 *arg1);
void func_88200320(void *arg0, void *arg1);
u32 func_88200458(u32 *arg0, u32 *arg1);
s32 func_88200598(s32 arg0, s32 arg1, s32 arg2);
s32 func_882005F8(void);
s32 func_882007B0(void);
s32 func_882009D4(void);
s32 func_88200BC4(void);
void func_88200DCC(void);
void func_88200EDC(void);
s32 func_88201048(void);
s8 func_882012E4(void *arg0);
s8 func_88201330(void *arg0);
void func_8820172C(u8 *arg0, u8 **arg1, s8 arg2);
void func_88201B74(void *arg0, void *arg1);
void func_88201E28(void *arg0, void *arg1);
u8 func_88201FE0(u8 *arg0);
s32 func_88202104(u8 arg0);
void func_88202F0C(u8 *arg0);
void func_88202FA0(void *a0, u8 *a1);
s32 func_8820390C(u8 *arg0);
u8 func_88203A18(void *entry, LabPCStorageList *list);
void func_88203A58(u8 *arg0);
void func_882041B0(void);
void func_882041E0(void);
void func_882041F0(void);
void func_88204400(void);
void func_88205114(s32 arg0, s32 arg1);
void func_88205200(s32 arg0, s32 arg1);
void func_882052F8(void);
s32 func_88205D7C(void);
void func_88205DB0(void);
void func_88205DE8(void);
void func_88205E18(void);
void func_8820659C(s16 arg0, s16 arg1, s32 arg2, s32 arg3);
void func_88206668(void);
void func_88206C2C(u16 arg0);
void func_88207ED0(void);
void func_88208174(void);
void func_882089E4(u8 arg0, s32 arg1);
s32 func_88208B38(u8 *arg0);
void func_8820908C(void);
void func_88209278(void);
s32 func_8820A56C(u8 arg0, u8 arg1);
void func_8820ACD0(u8 slot, u8 limit);
void func_8820AF54(void);
void func_8820B020(void);
s32 func_8820B09C(void);
void func_8820B124(void);
void func_8820B6C8(void);
void func_8820C000(void);
u8* func_8820C040(s32 mode, u8 slot);
void func_8820C114(u8 slot, s32 list);
void func_8820C258(void);
void func_8820C65C(u8 slot, s32 enabled);
s32 func_8820C798(void);
s32 func_8820C800(u8 slot, u8 type);
u8 func_8820C8A0(u8 type, u8 slot);
s32 func_8820C94C(void);
void func_8820CA50(u8 slot, u8 type);
void func_8820CAE4(u8 slot, u8 type);
void func_8820CB74(void);
void func_8820CCA8(void);
void func_8820CE2C(void);
void func_8820CF8C(void);
s32 func_8820E450(u8 arg0, u8 arg1);
s32 func_8820E580(void);
void func_8820E6A4(void);
void func_8820E9BC(void);
void func_8820EB14(u8 selected, u8* record);
void func_8820ECE8(u8 arg0, u8 *arg1);
void func_8820F7EC(u8 slot, u8 limit);
void func_8820FC78(u8 slot);
void func_8820FD58(void);
void func_8820FD80(void);
void func_8820FDF8(void);
void func_88210480(void);
s32 func_88210D48(void *arg0);
s32 func_88210DC4(void *arg0);
s32 func_88210E40(void *arg0);
s32 func_88210ECC(void *arg0);
s32 func_88210FAC(void);
s32 func_88211018(void);
void * func_88211084(void *arg0, void *arg1);
s32 func_882110FC(void *arg0);
void func_882114EC(void);
void func_88211550(void);
s32 func_88212440(u8 arg0, u8 arg1);
void func_88212A94(u8 column, u8 limit);
void func_88212E00(void);
void func_88213410(void);
void func_88213E9C(void);
void func_882142DC(void);
void func_88214394(void);
void func_882143EC(void);
s32 func_882152F4(u8 arg0, u8 arg1);
s8 * Text_CopyCharacterPrefix(s8 *output, s8 *input, s32 limit);
void func_88215BCC(void);
void func_88215C4C(void);
s32 func_88215CE0(void);
void func_88215D4C(void);
void func_882160F8(void);
void func_882164E0(void);
void func_88216520(void);
void func_88216544(void);
void func_88216E80(void);
void func_88216F74(void);
void func_88217040(void);
void StorageList_DrawCategoryLabel(s16 x, s16 y, u8 category, u8 ordinal, u8 alpha);
s32 func_88218064(s32 arg0, s32 arg1, s32 *arg2, s32 *arg3);
void func_882180C4(s32 arg0, s32 arg1, s32 *arg2, s32 *arg3);
void func_8821811C(void);
void func_8821B3E0(void);
void func_8821B438(void);
s32 func_8821B81C(s8 arg0, s8 arg1);
void func_8821C2F4(void);
void func_8821C39C(void);
s32 LabPCList_CompareByPointer(S1_unk_func_88316128* arg0, S1_unk_func_88316128* arg1);
void func_8821C690(s32 arg0, s32 arg1);
void func_8821C6B0(s32 arg0, s32 arg1);
void func_8821C6D0(s32 arg0, s32 arg1);
void func_8821C6F0(s32 arg0, s32 arg1);
void func_8821C710(s32 arg0, s32 arg1);
void func_8821C730(s32 arg0, s32 arg1);
void func_8821C750(s32 arg0, s32 arg1);
s32 func_8821C770(S1_unk_func_88316128 *arg0, S1_unk_func_88316128 *arg1);
s32 func_8821C820(S1_unk_func_88316128 *arg0, S1_unk_func_88316128 *arg1);
s32 func_8821C924(Func8821C924Item *arg0, Func8821C924Item *arg1);
s32 func_8821C970(S1_unk_func_88316128 *arg0, S1_unk_func_88316128 *arg1);
s32 func_8821CA24(S1_unk_func_88316128 *arg0, S1_unk_func_88316128 *arg1);
void func_8821CADC(s32 arg0, s32 arg1);
s32 func_8821CAFC(S1_unk_func_88316128 *arg0, S1_unk_func_88316128 *arg1);
s32 func_8821CC0C(S1_unk_func_88316128 *arg0, S1_unk_func_88316128 *arg1);
void func_8821D308(void);
void func_8821D3FC(void);
void func_8821D550(void);
void func_8821D64C(void);
void func_8821D74C(void);
u8 * func_8821DA70(s32 arg0);
void func_8821DE04(void);
void func_8821DE58(void);
void func_8821E0BC(void);
void func_8821E1E4(void);
void func_8821E490(void);
void func_8821E5F8(void);
void func_8821E710(void);
void func_8821E8C8(void);
void func_8821E8EC(void);
void func_8821E964(void);
void func_8821EAD8(void);
void func_8821EB00(void);
void func_8821EC10(void);
void func_8821EC34(void);
void func_8821EE00(void);
void func_8821F01C(void);
s32 func_8821FFB4(u8 *arg0, u8 *arg1);
s32 func_88220248(u8 *arg0);
s32 func_882202E8(u8 species, u8 item);
void func_88220400(s32 mode, u8 *list);
void func_882204F8(s32 mode, u8 *list);
void func_88220B80(void);
void func_88220BB8(void);
void func_88220BDC(void);
void func_88220F40(void);
void func_88220F4C(void);
void func_88220FB8(void);
void func_8822100C(void);
void func_882211D0(void);
void func_882211F8(void);
void func_8822123C(s32 arg0);
void func_8822128C(void);
void func_8822157C(void);
void func_882219B0(void);
void func_882219D8(void);
void func_88221A8C(s32 arg0, s32 arg1);
void func_88221AF0(void);
void func_88221C54(void);
void func_88221F28(void);
void func_88222690(void);
void func_882226B4(void);
void func_882226F0(void);
void func_88222CBC(void);
void func_88223320(void);
void func_88223348(void);
void func_88223384(void);
void func_882233BC(s32 arg0);
void func_88223418(void);
s32 func_88223554(void);
void func_882235CC(void);
void func_88223850(void);
void func_882241B8(void);
void func_882243C0(void);
void func_882243E8(void);
void func_88224424(void);
s32 func_8822445C(void);
s32 func_882244B0(u8 arg0);
void func_88224554(void);
s32 func_88224688(void);
void func_882246FC(void);
void func_8822497C(void);
void func_88225B70(void);
void func_88225B7C(void);
void func_88225B98(void);
void func_88225C20(void);
void func_88225C48(void);
void func_88225D80(s32 direction);
s32 func_88225FA8(void);
void func_88226058(u8 *arg0, u8 arg1);
void func_88226080(void *arg0);
void func_88226100(void);
void func_882261CC(s16 arg0, s16 arg1, u16 arg2, u16 arg3, u8 arg4, s8 arg5);
void func_88226378(void);
void func_88226918(s32 arg0);
void func_882277D0(void);
void func_882278EC(void);
void func_88227974(void *arg0);
void func_88227A04(void *arg0);
void func_88227A60(void);
void func_88227EE8(s32 arg0);
void func_88228390(void);
void func_88228A20(void);
void func_88228A48(void);
void func_88228AB4(void);
void func_88228BA4(void);
void func_88228D80(void);
void func_88228DA8(void);
void func_88228E14(void);
void func_88228F08(void);
void func_88229110(void);
void func_88229138(void);
void func_882291A4(void);
void func_882295BC(void);
void func_88229AE0(void);
void func_88229B08(void);
void func_88229B44(void);
void func_88229C88(void);
void func_88229EE0(void);
void func_88229F08(void);
void func_88229F44(void);
void func_8822A2B4(void);
void func_8822AA20(void);
void func_8822AA50(void);
void func_8822AB28(void);
void func_8822ABE8(u8 *arg0);
void func_8822AD40(void);
void func_8822AD4C(void);
void func_8822ADB0(void);
void func_8822AE04(void);
void func_8822B240(void);
void func_8822B24C(void);
void func_8822B284(void);
void func_8822B2D8(void);
void func_8822B580(s32 arg0);
void func_8822B614(void);
void func_8822B63C(void);
void func_8822B6A4(void);
void func_8822B7E4(void);
void func_8822B80C(void);
void func_8822B8FC(void);
void func_8822B930(s32 arg0);
void func_8822B9C4(void);
void func_8822B9EC(void);
void func_8822BAF8(void);
void func_8822BC58(void);
void func_8822C2F0(void);
void func_8822C2FC(void);
void func_8822C30C(void);
void func_8822C4A0(void);
void func_8822C53C(void);
void func_8822C570(void);
void func_8822C5AC(void);
void func_8822C5EC(void);
void func_8822C6AC(void);
void func_8822C6D8(u8 arg0, s32 *arg1, u8 *arg2);
void func_8822C8E0(void);
void func_8822C904(void);
void func_8822CC50(void);
void LabPC_SwapBytePairContents(LabPCBytePair *arg0, LabPCBytePair *arg1);
s32 LabPC_CompareRankedBytePairs(LabPCBytePair *left, LabPCBytePair *right);
u8 LabPC_FindPrimaryByteOrderIndex(u8 value);
u8 LabPC_FindAlternateByteOrderIndex(u8 value);
void LabPC_ApplyBytePairSortOrder(u8 mode);
void func_8822D750(void);
void func_8822D778(void);
void LabPC_UpdateSortDialogInput(void);
void func_8822D874(void);
void func_8822DB00(void);
void LabPC_DestroyOwnedLists(void);
void func_8822DC34(void);
void LabPC_UpdateListChoiceDialogInput(void);
void LabPC_DrawListChoiceDialog(void);
void func_8822E870(void);
void func_8822E87C(void);
void func_8822E88C(void);
void func_8822EAB0(void);
void func_8822EAC4(void);
void func_8822EADC(void);
void func_8822EB10(s32 arg0);
void func_8822EB78(void);
void func_8822EDA8(void);
void func_8822FA0C(void);
void func_8822FA30(void);
void func_8822FA58(void *arg0);
void func_8822FF80(void);
void func_8822FFA8(void);
void func_88230010(void);
void func_88230048(void);
void func_882300E4(void);
void func_882302C0(void);
void func_882302F8(void);
void func_8823031C(void);
void func_88230384(void);
s32 func_882304B0(u8 *node, u8 index);
void func_882306E0(void);
void func_88230708(void);
void func_88230770(void);
void func_88230878(void);
void func_882309B0(void);
void func_882309D8(void);
void func_88230A38(void);
void func_88230A88(void);
void func_88230B2C(void);
void func_88230D80(s16 *half, s16 *alpha);
void func_88230E38(void);
void func_88230EE0(void);
void func_88230F5C(void);
void func_88230FF4(void);
void func_88231170(void);
void func_882311B8(void);
void func_88231430(void);
void LabPC_DrawInColumnSwapHighlights(void);
void LabPC_DrawInColumnSwapEntries(void);
void func_88231698(void);
void LabPC_DrawCrossColumnSwapHighlights(void);
void LabPC_DrawCrossColumnSwapEntries(void);
void func_882318B0(void);
void LabPC_DrawQuantityTransferHighlights(void);
void LabPC_DrawQuantityTransferEntries(void);
void func_88231AE8(void);
void LabPC_DrawListSwapHighlights(void);
void LabPC_DrawListSwapEntries(void);
void LabPC_DrawCrossColumnListSwapHighlights(void);
void LabPC_DrawCrossColumnListSwapEntries(void);
void LabPC_DrawCrossColumnListMoveHighlights(void);
void LabPC_DrawCrossColumnListMoveEntry(void);
void LabPC_DrawListFadeHighlights(void);
void LabPC_DrawListFadeEntry(void);
void func_882322B8(void);
void LabPC_MarkUnflaggedListEntries(u8 *state);
void LabPC_DrawListExchangeHighlights(void);
void LabPC_SetListExchangeAlphaCompare(u8 alpha);
void LabPC_DrawListExchangeEntries(void);
void func_88232860(void);
void LabPC_DrawFieldSwapHighlights(void);
void LabPC_DrawFieldSwapLabels(void);
void func_88232B50(void);
void LabPC_DrawRecordTransferHighlights(void);
void LabPC_DrawRecordTransferEntries(void);
void func_88232E70(void);
void LabPC_DrawMoveFieldHighlight(void);
void LabPC_DrawMoveFieldValue(void);
void LabPC_StartMoveFieldAnimation(void);
void LabPC_FinishStatChangeAnimation(void);
void LabPC_DrawStatChangeHighlights(void);
void LabPC_DrawStatChangeValues(void);
void LabPC_StartStatChangeAnimation(void);


void func_882000AC(u8 arg0, s16 arg1, s16 arg2, u16 arg3, u16 arg4, s32 arg5, s32 arg6, u8 arg7);
void func_88200180(u8 arg0);
void func_882001E8(void);
void func_88200470(s32 arg0, u8 arg1);
void func_88201420(s32 arg0, s32 arg1);
void func_88201608(s32 arg0);
void func_88201628(u8 *arg0, u8 *arg1);
s32 func_88201F0C(void);
s32 func_88201F7C(void *arg0);
s32 func_88202098(u8 arg0);
s32 func_88202158(u8 *arg0, s32 arg1);
void func_88203670(s32 type, u8 *entries, u8 count);
void func_88203ED8(u8 *entry, s32 list);
s32 func_88204050(void);
void func_88206430(void);
void func_88206460(void);
void func_88208010(u8 arg0, u8 arg1, u8 arg2);
void func_88208FF0(void);
void func_8820ED44(u8 slot, u8 arg1);
void func_8820F74C(s16 arg0, s16 arg1, u8 *arg2, u8 arg3);
void * func_882104DC(s32 mode, u8 slot);
void func_882105B0(void);
void func_882125C0(u8 arg0, u8 arg1);
void func_882129DC(s16 arg0, s16 arg1, s32 arg2);
void func_88212A3C(s16 arg0, s16 arg1, u8 arg2);
void func_88212EA0(void);
u8 * StorageList_GetEntry(s32 mode, u8 column);
void func_88213530(void);
u8 * func_88213A3C(s32 arg0);
void StorageList_UpdateScrollCount(u8 column, s32 enabled);
void func_88213BE4(s32 mode, s32 sound);
void func_88214330(void);
void func_88215420(u8 column, u8 count);
void func_882158E4(s16 arg0, s16 arg1, s8 *arg2);
void StorageList_DrawRows(u8 column, u8 limit);
void func_88215E54(void);
u8 * func_88216D54(s32 arg0);
s32 func_88216D98(s8 arg0, s8 arg1);
s32 func_88216E28(s8 arg0, s8 arg1);
void func_88217C90(s8 arg0, s16 arg1, s16 arg2);
void func_88217F70(s16 x, s16 y, u8 move, u8 alpha);
void StorageList_BuildPointers(s32 detect_marker);
void func_8821B980(u16 arg0, s32 arg1);
u32 func_8821B9EC(s32 arg0);
s32 func_8821BA34(u16 arg0, void *arg1);
u16 StorageList_FilterPointers(u16 filter, u16 count);
s32 func_8821C47C(S1_unk_func_88316128 *arg0, S1_unk_func_88316128 *arg1, s32 arg2);
s32 func_8821CB48(S1_unk_func_88316128 *arg0, S1_unk_func_88316128 *arg1);
void func_8821CE40(s32 arg0);
void func_8821E13C(s32 arg0);
void func_8821E21C(u8 arg0, s32 arg1);
void func_8821E4B4(void);
s32 func_8821E73C(s32 arg0);
void func_88220050(s32 arg0, u8 *arg1);
void func_882206A0(s32 arg0);
void func_88220E08(s32 arg0);
void func_88221034(s16 arg0, s16 arg1, s32 arg2, s32 arg3);
void func_88221A34(s32 (*arg0)());
void func_88221F54(s8 arg0, s8 arg1);
void func_882244F8(s32 arg0);
void func_882254B8(void);
void func_88225BC0(s32 arg0);
s32 func_88225EA0(void);
s32 func_88225EEC(void);
void func_882277F8(void);
void func_88227924(void);
s32 func_88229FB0(void);
char * func_8822AE2C(char *arg0, u8 arg1, u8 arg2);
void func_8822B43C(u8 arg0);
void func_8822C374(s32 arg0);
void LabPC_CreateSortDialog(s32 collection, void *selection, void *label_override);
void func_8822E8D8(s32 arg0, s32 arg1);
void func_8822EA80(void);
void func_8823010C(s32 arg0);
void func_882310A0(void);
void func_88231D30(void);
void func_88231F24(void);
void func_882320F0(void);
void func_88232820(s32 arg0);
void func_88232E30(s32 arg0);


extern s32 D_8800ECD8;
extern s32 D_882345C8;
extern s32 D_882346F0;
extern s32 D_882346F4;
extern unk_D_88234700 *D_88234700;
extern u8 *D_88234730;
extern u16 D_88234744;
extern s32 D_88234778;
extern s32 D_8823477C;
extern u32 D_882347B4;
extern unk_func_882313A4 *D_882349D0;

/* Accessed through D_882346F8 in fragment lab_pc; fields are the offsets those accesses use, size from its allocation. */
typedef struct unk_D_882346F8 {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ s16 unk_18;
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ s16 unk_1C;
    /* 0x1E */ s16 unk_1E;
    /* 0x20 */ s16 unk_20;
    /* 0x22 */ s16 unk_22;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ s16 unk_26;
    /* 0x28 */ s16 unk_28;
    /* 0x2A */ s16 unk_2A;
    /* 0x2C */ s16 unk_2C;
    /* 0x2E */ s16 unk_2E;
    /* 0x30 */ s16 unk_30;
    /* 0x32 */ s16 unk_32;
    /* 0x34 */ s16 unk_34;
    /* 0x36 */ s16 unk_36;
    /* 0x38 */ s16 unk_38;
    /* 0x3A */ s16 unk_3A;
    /* 0x3C */ s16 unk_3C;
    /* 0x3E */ s16 unk_3E;
    /* 0x40 */ s16 unk_40;
    /* 0x42 */ s16 unk_42;
    /* 0x44 */ s16 unk_44;
    /* 0x46 */ s16 unk_46;
    /* 0x48 */ s16 unk_48;
    /* 0x4A */ s16 unk_4A;
    /* 0x4C */ s16 unk_4C;
    /* 0x4E */ s16 unk_4E;
    /* 0x50 */ s16 unk_50;
    /* 0x52 */ s16 unk_52;
    /* 0x54 */ s16 unk_54;
    /* 0x56 */ s16 unk_56;
    /* 0x58 */ s16 unk_58;
    /* 0x5A */ s16 unk_5A;
    /* 0x5C */ s16 unk_5C;
    /* 0x5E */ s16 unk_5E;
    /* 0x60 */ s16 unk_60;
    /* 0x62 */ s16 unk_62;
    /* 0x64 */ s16 unk_64;
    /* 0x66 */ s16 unk_66;
    /* 0x68 */ s16 unk_68;
    /* 0x6A */ s16 unk_6A;
    /* 0x6C */ s16 unk_6C;
    /* 0x6E */ s16 unk_6E;
    /* 0x70 */ s16 unk_70;
    /* 0x72 */ s16 unk_72;
    /* 0x74 */ s16 unk_74;
    /* 0x76 */ s16 unk_76;
    /* 0x78 */ s16 unk_78;
    /* 0x7A */ s16 unk_7A;
    /* 0x7C */ s16 unk_7C;
    /* 0x7E */ s16 unk_7E;
    /* 0x80 */ s16 unk_80;
    /* 0x82 */ s16 unk_82;
    /* 0x84 */ s16 unk_84;
    /* 0x86 */ s16 unk_86;
    /* 0x88 */ s16 unk_88;
    /* 0x8A */ s16 unk_8A;
    /* 0x8C */ s16 unk_8C;
    /* 0x8E */ s16 unk_8E;
    /* 0x90 */ s16 unk_90;
    /* 0x92 */ s16 unk_92;
    /* 0x94 */ s16 unk_94;
    /* 0x96 */ s16 unk_96;
    /* 0x98 */ s16 unk_98;
    /* 0x9A */ char unk_9A[0x2];
    /* 0x9C */ s32 unk_9C;
} unk_D_882346F8;
extern unk_D_882346F8 *D_882346F8;

/* Accessed through D_88234830 in fragment lab_pc; fields are the offsets those accesses use, size from its allocation. */
typedef struct LabPcColumnMenu {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ u16 unk_10;
    /* 0x12 */ char unk_12[0x1A];
    /* 0x2C */ s16 unk_2C;
    /* 0x2E */ char unk_2E[0xFE];
    /* 0x12C */ s8 mode;
    /* 0x12D */ s8 sub;
    /* 0x12E */ char unk_12E[0x2];
    /* 0x130 */ s32 reopenList; // handed to D_880068B4 when the menu closes
} LabPcColumnMenu;
extern LabPcColumnMenu *D_88234830;

/* Accessed through D_88234880 in fragment lab_pc; fields are the offsets those accesses use, size from its allocation. */
typedef struct unk_D_88234880 {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ void *unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ char unk_0C[0x4];
    /* 0x10 */ u16 unk_10;
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ char unk_14[0x4];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ char unk_1C[0x4];
    /* 0x20 */ u16 unk_20;
    /* 0x22 */ s16 unk_22;
    /* 0x24 */ char unk_24[0x4];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s16 unk_30;
    /* 0x32 */ s16 unk_32;
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u16 unk_36;
    /* 0x38 */ void *unk_38;
    /* 0x3C */ void *unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s16 unk_44;
    /* 0x46 */ char unk_46[0x2];
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ char unk_50[0x4];
    /* 0x54 */ void *unk_54;
    /* 0x58 */ char unk_58[0x8];
    /* 0x60 */ s16 unk_60;
    /* 0x62 */ char unk_62[0x2];
    /* 0x64 */ s32 unk_64;
} unk_D_88234880;
extern unk_D_88234880 *D_88234880;

/* Accessed through D_88234950 in fragment lab_pc; fields are the offsets those accesses use. */
typedef struct unk_D_88234950 {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ void *unk_04;
    /* 0x08 */ void *unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ char unk_12[0x1A];
    /* 0x2C */ s16 unk_2C;
    /* 0x2E */ s16 unk_2E;
    /* 0x30 */ char unk_30[0x8];
    /* 0x38 */ u16 unk_38;
    /* 0x3A */ s16 unk_3A;
    /* 0x3C */ char unk_3C[0x4];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ char unk_44[0x4];
    /* 0x48 */ u16 unk_48;
    /* 0x4A */ s16 unk_4A;
    /* 0x4C */ char unk_4C[0x4];
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ char unk_54[0x6];
    /* 0x5A */ s16 unk_5A;
    /* 0x5C */ u16 unk_5C;
    /* 0x5E */ u16 unk_5E;
    /* 0x60 */ void *unk_60;
    /* 0x64 */ void *unk_64;
} unk_D_88234950;
extern unk_D_88234950 *D_88234950;

/* Accessed through D_88234930 in fragment lab_pc; fields are the offsets those accesses use, size from its allocation. */
typedef struct LabPCCountDialog {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s16 count;
    /* 0x06 */ u8 max;
    /* 0x07 */ char unk_07[0x1];
    /* 0x08 */ s16 labelX;
    /* 0x0A */ char unk_0A[0x4];
    /* 0x0E */ s16 digitSelected; // 1: the ones digit steps by 1, 0: the tens digit steps by 10
    /* 0x10 */ s16 phase; // the pulse of the cursor under the digit (u16 counter)
    /* 0x12 */ char unk_12[0x6];
} LabPCCountDialog;
extern LabPCCountDialog *D_88234930;

/* Accessed through D_88234710 in fragment lab_pc; fields are the offsets those accesses use. */
typedef struct unk_D_88234710 {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ char unk_0A[0xA2];
    /* 0xAC */ u8 unk_AC;
    /* 0xAD */ char unk_AD[0xB];
    /* 0xB8 */ s16 unk_B8;
    /* 0xBA */ char unk_BA[0x2];
    /* 0xBC */ void *unk_BC;
    /* 0xC0 */ s16 unk_C0;
    /* 0xC2 */ s16 unk_C2;
    /* 0xC4 */ u16 unk_C4;
} unk_D_88234710;
extern unk_D_88234710 *D_88234710;

/* Accessed through D_88234860 in fragment lab_pc; fields are the offsets those accesses use, size from its allocation. */
typedef struct unk_D_88234860 {
    /* 0x00 */ void *unk_00;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ char unk_06[0x2];
    /* 0x08 */ void *unk_08;
    /* 0x0C */ char unk_0C[0x1A];
    /* 0x26 */ s16 unk_26;
    /* 0x28 */ char unk_28[0x8];
    /* 0x30 */ void *unk_30;
    /* 0x34 */ s16 unk_34;
    /* 0x36 */ char unk_36[0x4];
    /* 0x3A */ u8 unk_3A;
    /* 0x3B */ char unk_3B[0x109];
} unk_D_88234860;
extern unk_D_88234860 *D_88234860;

/* Accessed through D_88234740 in fragment lab_pc; fields are the offsets those accesses use. */
typedef struct LabPcStorageUi {
    /* 0x00 */ s32 active; // nonzero while the screen takes input (func_88216EFC)
    /* 0x04 */ s8 row;
    /* 0x05 */ s8 unk_05;
    /* 0x06 */ s8 unk_06;
    /* 0x07 */ s8 unk_07;
    /* 0x08 */ s8 unk_08;
    /* 0x09 */ s8 unk_09;
    /* 0x0A */ char unk_0A[0x2];
    /* 0x0C */ s8 unk_0C;
    /* 0x0D */ s8 unk_0D;
    /* 0x0E */ s8 unk_0E;
    /* 0x0F */ s8 unk_0F;
    /* 0x10 */ s8 unk_10;
    /* 0x11 */ s8 unk_11;
    /* 0x12 */ s8 unk_12;
    /* 0x13 */ s8 unk_13;
    /* 0x14 */ s8 unk_14;
    /* 0x15 */ s8 unk_15;
    /* 0x16 */ s8 unk_16;
    /* 0x17 */ char unk_17[0x3];
    /* 0x1A */ s8 unk_1A;
    /* 0x1B */ s8 unk_1B;
    /* 0x1C */ s8 unk_1C;
    /* 0x1D */ u8 unk_1D;
    /* 0x1E */ s8 unk_1E;
    /* 0x1F */ char unk_1F[0x5];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ char unk_38[0x8];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ char unk_5C[0x1C];
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ s32 unk_7C;
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ s32 unk_84;
    /* 0x88 */ s32 unk_88;
    /* 0x8C */ char unk_8C[0x8];
    /* 0x94 */ s8 unk_94;
    /* 0x95 */ s8 unk_95;
    /* 0x96 */ s8 unk_96;
    /* 0x97 */ char unk_97[0x1];
    /* 0x98 */ s16 unk_98;
    /* 0x9A */ char unk_9A[0x2];
    /* 0x9C */ s32 frame; // image 0xBF/1
    /* 0xA0 */ s32 imageA0; // images (0xC0/0, 0xBF/0, 0xF3/0): [0] width, [1] height
    /* 0xA4 */ s32 imageA4;
    /* 0xA8 */ s32 imageA8;
    /* 0xAC */ char unk_AC[0x80];
    /* 0x12C */ u8 unk_12C;
} LabPcStorageUi;
extern LabPcStorageUi *D_88234740;

/* Accessed through D_88234820 in fragment lab_pc; fields are the offsets those accesses use, size from its allocation. */
typedef struct unk_D_88234820 {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ u16 unk_10;
    /* 0x12 */ char unk_12[0x1A];
    /* 0x2C */ u16 unk_2C;
    /* 0x2E */ char unk_2E[0xA];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ char unk_40[0xE8];
    /* 0x128 */ s32 unk_128;
    /* 0x12C */ s32 unk_12C;
    /* 0x130 */ char unk_130[0x4];
} unk_D_88234820;
extern unk_D_88234820 *D_88234820;

/* Accessed through D_882348D0 in fragment lab_pc; fields are the offsets those accesses use, size from its allocation. */
typedef struct LabPcCupGroupMenu {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ void *listWindow; // frame of the custom-set list drawn by func_8822A2B4
    /* 0x08 */ char unk_08[0x48];
    /* 0x50 */ s16 unk_50;
    /* 0x52 */ char unk_52[0x46];
    /* 0x98 */ s32 inList; // the cursor is in the deck list
    /* 0x9C */ s16 listSelected;
    /* 0x9E */ char unk_9E[0x12];
} LabPcCupGroupMenu;
extern LabPcCupGroupMenu *D_882348D0;

/* Accessed through D_88234840 in fragment lab_pc; fields are the offsets those accesses use, size from its allocation. */
typedef struct unk_D_88234840 {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ char unk_09[0x1];
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ char unk_0C[0xC];
    /* 0x18 */ s16 unk_18;
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ u16 unk_1C;
    /* 0x1E */ char unk_1E[0x2];
} unk_D_88234840;
extern unk_D_88234840 *D_88234840;

/* Accessed through D_88234890 in fragment lab_pc; fields are the offsets those accesses use, size from its allocation. */
typedef struct unk_D_88234890 {
    /* 0x00 */ void *unk_00;
    /* 0x04 */ char unk_04[0x4];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ char unk_18[0x3C];
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ char unk_5C[0x4];
    /* 0x60 */ s32 unk_60;
} unk_D_88234890;
extern unk_D_88234890 *D_88234890;

/* Accessed through D_882348C0 in fragment lab_pc; fields are the offsets those accesses use, size from its allocation. */
typedef struct LabPcGroupKindMenu {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ char unk_18[0x4C];
    /* 0x64 */ u8 unk_64;
    /* 0x65 */ u8 unk_65;
    /* 0x66 */ u8 unk_66;
    /* 0x67 */ u8 unk_67;
} LabPcGroupKindMenu;
extern LabPcGroupKindMenu *D_882348C0;

/* Accessed through D_882348A0 in fragment lab_pc; fields are the offsets those accesses use, size from its allocation. */
typedef struct unk_D_882348A0 {
    /* 0x00 */ void *unk_00;
    /* 0x04 */ char unk_04[0x4];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ char unk_18[0x4C];
    /* 0x64 */ s32 unk_64;
} unk_D_882348A0;
extern unk_D_882348A0 *D_882348A0;

/* Accessed through D_88234910 in fragment lab_pc; fields are the offsets those accesses use, size from its allocation. */
typedef struct unk_D_88234910 {
    /* 0x00 */ void *unk_00;
    /* 0x04 */ void *unk_04;
    /* 0x08 */ char unk_08[0x4];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s16 unk_18;
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ char unk_1C[0x2C];
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s16 unk_4C;
    /* 0x4E */ char unk_4E[0xE];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ s16 unk_68;
    /* 0x6A */ s16 unk_6A;
    /* 0x6C */ char unk_6C[0x11D];
    /* 0x189 */ u8 unk_189;
    /* 0x18A */ char unk_18A[0x2];
    /* 0x18C */ s32 unk_18C;
    /* 0x190 */ s32 unk_190;
    /* 0x194 */ s32 unk_194;
} unk_D_88234910;
extern unk_D_88234910 *D_88234910;

/* Accessed through D_882345D0 in fragment lab_pc; fields are the offsets those accesses use. */
typedef struct unk_D_882345D0 {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ u16 unk_02;
} unk_D_882345D0;
extern unk_D_882345D0 *D_882345D0;

/* Accessed through D_88234940 in fragment lab_pc; fields are the offsets those accesses use, size from its allocation. */
typedef struct unk_D_88234940 {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ void *unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ char unk_18[0xC4];
    /* 0xDC */ s32 unk_DC;
    /* 0xE0 */ void *unk_E0;
    /* 0xE4 */ char unk_E4[0x4];
} unk_D_88234940;
extern unk_D_88234940 *D_88234940;

/* Accessed through D_88234900 in fragment lab_pc; fields are the offsets those accesses use, size from its allocation. */
typedef struct unk_D_88234900 {
    /* 0x00 */ void *unk_00;
    /* 0x04 */ void *unk_04;
    /* 0x08 */ char unk_08[0x40];
} unk_D_88234900;
extern unk_D_88234900 *D_88234900;

/* Accessed through D_882349A0 in fragment lab_pc; fields are the offsets those accesses use, size from its allocation. */
typedef struct LabPCItemActionDialog {
    /* 0x00 */ char unk_00[0xE4];
    /* 0xE4 */ s32 canceled;
} LabPCItemActionDialog;
extern LabPCItemActionDialog *D_882349A0;

/* Accessed through D_882349B0 in fragment lab_pc; fields are the offsets those accesses use, size from its allocation. */
typedef struct LabPCItemSwapDialog {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ void *unk_04;
    /* 0x08 */ char unk_08[0xE0];
    /* 0xE8 */ s32 canceled;
    /* 0xEC */ char unk_EC[0x34];
    /* 0x120 */ void *unk_120;
    /* 0x124 */ char unk_124[0x100];
} LabPCItemSwapDialog;
extern LabPCItemSwapDialog *D_882349B0;

/* Accessed through D_88234810 in fragment lab_pc; fields are the offsets those accesses use, size from its allocation. */
typedef struct unk_D_88234810 {
    /* 0x00 */ char unk_00[0x38];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ char unk_3C[0x200];
    /* 0x23C */ s16 unk_23C;
    /* 0x23E */ s16 unk_23E;
} unk_D_88234810;
extern unk_D_88234810 *D_88234810;

/* Accessed through D_88234980 in fragment lab_pc; fields are the offsets those accesses use, size from its allocation. */
typedef struct unk_D_88234980 {
    /* 0x00 */ char unk_00[0x5C];
    /* 0x5C */ s32 unk_5C;
} unk_D_88234980;
extern unk_D_88234980 *D_88234980;

extern u8 *D_88234564;
extern LabPCStorageList D_88234630[];
extern s32 D_88234660;
extern u8 *D_88234620;
extern s8 D_88234746;
/* Two name tables filled by func_88204080 (mem_pool_alloc results): D_88234670[0] holds
   9-byte and [1] 18-byte names, indexed one-based via the unk_00[8] byte. */
extern s8 **D_88234670[];
/* Count stored from the s16 at D_88234930 + 4; read as unsigned in the column-count
   arithmetic (zero-extended), stored as a byte in fragment31_19F570.c. */
extern u8 D_88234934;
/* Entry count returned by func_88A00248; bounds the record loops in fragment31. */
extern u16 D_882345F0;
/* mem_pool_alloc'd array of u8 *entry pointers (D_882345F0 of them), sorted by
   func_88004B60 and indexed by the selected row. */
extern u8 **D_88234750;
/* RGB text colors pushed as <COL1,PUSH,r,g,b,255> / passed to func_880006E0. */
extern Color_RGB8 D_88233700[];
/* Accessed through D_88234850 in fragment lab_pc; fields are the offsets those accesses use, size from its allocation. */
typedef struct unk_D_88234850 {
    /* 0x00 */ void *unk_00;
    /* 0x04 */ char unk_04[0x2C];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s16 unk_34;
    /* 0x36 */ char unk_36[0x2];
} unk_D_88234850;
extern unk_D_88234850 *D_88234850;

#endif // _FRAGMENT31_H_
