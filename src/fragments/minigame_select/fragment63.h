#ifndef _FRAGMENT63_H_
#define _FRAGMENT63_H_

#include "global.h"
#include "color_adjustment.h"
#include "72C30.h"

typedef struct unk_func_87E00D54_Record {
    /* 0x000 */ u8 unk_000[US_JP(0x6B8, 0x670)];
    /* 0x6B8 */ u32 unk_6B8_31 : 1;
                u32 unk_6B8_30 : 1;
                u32 unk_6B8_00 : 30;
    /* 0x6BC */ u8 unk_6BC[4];
} unk_func_87E00D54_Record;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Func87E01868Vec;

typedef struct { u8 pad_60[0x60]; u8 red; u8 green; u8 blue; } Func87E0375CColor;

typedef struct {
  s32 unk_0;
  s32 unk_4;
  s32 unk_8;
} unk_D_87E1973C;

typedef struct { u8 pad_00[US_JP(0x2180, 0x2018)]; u8 mode; } F1E24ObjB;

typedef struct { u8 pad_00[4]; s32 value; u8 pad_08[0x278]; F1E24ObjB *obj; s8 out_284; s8 out_285; } F1E24StateB;

typedef struct unk_func_87E03470 {
    s32 unk_00;
    s32 unk_04;
    u8 *unk_08;
    f32 unk_0C;
    f32 unk_10;
} unk_func_87E03470;

typedef struct {
    u32 unk_00_31 : 1;
    u32 unk_00_30 : 1;
    u32 unk_00_29 : 30;
} unk_func_87E04048;

typedef struct unk_func_87E04400 {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
} unk_func_87E04400;

typedef struct { s32 id; u8 pad[0x12]; u8 flags; u8 tail; } F98UnsignedRecord;

typedef struct {
    u8 high : 1;
    u8 second : 1;
    u8 third : 1;
    u8 low : 5;
} ResetRecordFlags;

typedef struct {
    u8 pad[0x16];
    u8 a : 2;
    u8 flag : 1;
    u8 rest : 5;
} F87E081A0Record;

typedef struct {
    u8 pad[0x14];
    u32 pad14: 16;
    u32 marked: 1;
    u32 tested: 1;
    u32 pad_rest: 14;
} F63_Record;

typedef struct {
    /* 0x00 */ s32 result; // func_87E0A620's return value
    /* 0x04 */ s32 state;
    /* 0x08 */ s32 substate;
    /* 0x0C */ s32 mode;
    /* 0x10 */ s32 nextMode;
    /* 0x14 */ s32 outcome; // 0..3 prize kinds, 4 no prize, 5 no pak player
    /* 0x18 */ u8 pad_18[4];
    /* 0x1C */ s32 game; // the face the die rolled, then the game played
    /* 0x20 */ unk_D_801291E0 *session;
    /* 0x24 */ u8 picker[0x60 - 0x24];
    /* 0x60 */ u8 cards[0x84 - 0x60];
    /* 0x84 */ s8 *unk_84;
    /* 0x88 */ u8 pad_88[4];
    /* 0x8C */ u8 panels[0x628 - 0x8C];
    /* 0x628 */ u8 icons[0x644 - 0x628];
    /* 0x644 */ u8 podium[0x7B8 - 0x644];
    /* 0x7B8 */ u32 frames;
    /* 0x7BC */ u8 dice[0x1998 - 0x7BC];
    /* 0x1998 */ s32 player;
} MinigameSelectMain;

typedef struct D6BCNode {
    u8 pad0[4];
    struct D6BCNode *next;
    u8 pad1[0x30];
    u8 *child;
    u8 pad2[0xC];
    f32 values[3];
} D6BCNode;

typedef struct { u8 unk_00[233]; s8 unk_E9; u8 unk_EA[2]; } SlotCycleEntry;

typedef u8 SlotCycleItem[396];

typedef struct {
    u8 unk_00[24];
    SlotCycleItem *unk_18;
    u8 unk_1C[12];
    SlotCycleEntry unk_28[4];
    u8 unk_3D8[28];
    s32 unk_3F4;
    u8 unk_3F8[4];
    s32 unk_3FC;
    s32 unk_400;
    s32 unk_404;
    s8 unk_408;
} SlotCycleState;

typedef struct {
    u8 pad[0x88];
    s32 *val;
    u8 pad2[0x60];
} Fragment63_SubStruct;

typedef struct unk_func_87E0E2C8_2190 {
    s32 unk_00;
    u8 unk_04[20];
} unk_func_87E0E2C8_2190;

typedef struct unk_func_87E0E2C8 {
    u8 unk_0000[US_JP(8584, 8224)];
    s32 unk_2188;
    u8 unk_218C[4];
    unk_func_87E0E2C8_2190 unk_2190[4];
} unk_func_87E0E2C8;

typedef struct { s32 count; u32 pad_04[4]; u32 pad14:16; s32 marked:1; u32 rest:15; } SlotRecord;

typedef struct TreeNode_80050428 TreeNode_80050428;

typedef struct unk_func_87E11E48_record {
    s32 unk_00;
    u8 unk_04[136];
    s32 unk_8C;
    u8 *unk_90;
    s32 unk_94;
} unk_func_87E11E48_record;

typedef struct unk_func_87E11E48_item {
    u8 unk_00[56];
    unk_func_87E11E48_record *unk_38;
    u8 unk_3C[336];
} unk_func_87E11E48_item;

typedef struct unk_func_87E13558 {
    f32 unk_00;
    f32 unk_04;
    f32 unk_08;
} unk_func_87E13558;

typedef struct { s16 unk_00[3]; } unk_func_87E12D80_rotation;

typedef struct Func87E13268_State {
    u8 pad0[0x254];
    s32 field254;
    s32 field258;
    s32 field25C;
    s32 field260;
    s32 field264;
} Func87E13268_State;

typedef struct {
    u8 pad_1d[0x1D];
    u8 alpha;
    u8 pad_3c[0x1E];
    u8 red;
    u8 green;
    u8 blue;
} Func87E13D18Context;

typedef struct {
    u8 *mon;
    ColorAdjustment adjustment;
} Fragment63MonSlot;

typedef struct { u16 unk_0, unk_2, unk_4; } Unk6;

typedef struct { u32 unk_0; u32 unk_4; u32 unk_8; } Unk12;

typedef struct { u8 pad0[0x20]; u8 *unk20; u8 pad24[0x14]; u8 *unk38; u8 pad3C[0x18C - 0x3C]; } Unk87E14FF4Elem;

typedef struct { s32 x[2]; } Unk87E14FF4D;

typedef struct { s32 id; u8 *owner; s32 unk8; s32 unkC; } Unk87E14FF4E;

typedef struct { u8 pad0[0x24]; u8 anim[0x1D]; u8 alpha; u8 pad42[0xA]; f32 height; u8 pad50[4]; f32 scale[3]; u8 pad60[0x64]; s32 opacity; } F15334StackChild;

typedef struct { u8 high : 1; u8 next : 1; u8 rest : 6; } F155E8I7Flags;

typedef struct { u32 color; u32 data; F155E8I7Flags flags; u8 pad[3]; } F155E8I7Record;

typedef struct { void *head; u8 pad[0x84]; F155E8I7Record records[1]; } F155E8I7Owner;

typedef struct { void *head; u8 pad[0x84]; u32 color; u32 data; F155E8I7Flags flags; u8 tail[3]; } F155E8I7Overlay;

typedef struct {
    u8 pad0[6];
    u16 buttonsHeld;
    u8 pad1[0x10];
    f32 stickXNorm;
    f32 stickYNorm;
    u8 pad2[8];
} CtrlTemp;

typedef struct {
    s8 used;
    u8 pad1[0x1F];
    u8 level;
    u8 pad21[0x17];
    s8 name[10];
    u8 pad42[US_JP(0x1A, 0x16)];
} F87E1921C_Entry; /* size 0x5C */

typedef struct {
    u8 pad0[0x30];
    F87E1921C_Entry entries[18];
    u8 pad6A8[0x10];
    u32 active : 1;
    u32 rest : 31;
    u8 pad6BC[4];
} F87E1921C_Player; /* size 0x6C0 */

typedef struct {
    F87E1921C_Player *players;
    u32 enabled : 1;
    u32 rest : 31;
} F87E1921C_State;

/* Function prototypes */
void func_87E00020(void);
void func_87E00030(void);
void func_87E00044(void);
void func_87E0006C(void);
void func_87E000D4(void);
void func_87E00100(s32 arg0);
void func_87E00148(void);
void func_87E00184(void);
void func_87E001CC(void);
void func_87E00204(void);
void func_87E0027C(void);
void func_87E002E4(void);
void func_87E00320(s32 *arg0);
void func_87E00360(void);
void func_87E00394(void);
void func_87E00590(void);
void func_87E005C0(void);
void func_87E0072C(void);
void func_87E00BDC(s32 *arg0);
void func_87E00C70(s32 *arg0);
void func_87E00D54(void);
void func_87E00E04(s32 arg0);
void func_87E00ED4(s32 arg0);
void func_87E00F4C(s32 arg0);
void func_87E0101C(s32 *state);
void func_87E01128(s32 arg0);
void func_87E0123C(s32 *arg0);
void func_87E013AC(void);
s32 func_87E01424(s32 arg0, s32 arg1);
void func_87E015F4(s32 arg0, s32 arg1);
u8 * func_87E0167C(void);
u8 * func_87E016C8(void);
s32 func_87E01800(s32 arg0);
void func_87E01868(void);
void func_87E01A5C(s32 arg0, s32 arg1);
void func_87E01F04(u8 *arg0);
void func_87E01F44(void *arg0);
void func_87E02150(s32 *arg0);
void func_87E02538(u8 *arg0);
void func_87E0276C(u8 *arg0);
void func_87E028D8(void *arg0);
void func_87E02A28(void);
void func_87E02A70(void *arg0);
void func_87E02B60(void);
void func_87E02F40(s32 arg0, s32 arg1);
void D_87E03018(void);
void func_87E03020(void *arg0);
void func_87E030F0(s32 arg0, s32 arg1);
void func_87E031C0(void *arg0);
void func_87E03470(void *arg0);
void func_87E03518(void *arg0);
void func_87E035E4(void);
void func_87E0375C(s32 arg0, s32 arg1);
void func_87E03850(void *arg0);
void func_87E03A08(void *arg0);
void func_87E03B70(void *arg0);
void func_87E03CBC(void *arg0);
s32 func_87E03D48(s32 arg0);
void func_87E03D80(u8 *arg0);
void func_87E03E48(void *arg0);
s32 func_87E03FF0(void *arg0);
s32 func_87E04030(void *arg0);
void func_87E04048(void *arg0);
s32 func_87E04114(u8 *arg0);
s32 func_87E043F0(u8 *arg0);
void func_87E04400(void *arg0);
void func_87E044B8(void);
void func_87E0469C(s32 arg0, s32 arg1);
void func_87E04790(u8 *arg0);
void func_87E049A4(void * arg0);
void func_87E04A14(u8 *arg0);
s32 func_87E04AC4(u32 arg0);
void func_87E04AFC(void *arg0);
void func_87E04D2C(void *arg0);
s32 func_87E04ED4(u8 *arg0);
void func_87E05128(void);
void func_87E05148(void *arg0);
void func_87E05258(u8 *arg0);
void func_87E053D0(u8 *arg0);
void func_87E055B0(void);
void func_87E05874(s32 arg0, s32 arg1);
void func_87E059F4(s32 arg0, s32 arg1);
void func_87E05BF0(s32 arg0, s32 arg1);
void func_87E05CE4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void func_87E06068(s32 arg0);
void func_87E06100(void *arg0);
void func_87E06290(u8 *arg0);
u32 func_87E067F0(s32 arg0, s32 arg1);
void func_87E06908(s32 arg0);
void func_87E069A4(u8 *arg0);
void func_87E06B18(void *arg0);
void func_87E06B54(s32 arg0);
void func_87E06BCC(u8 *arg0);
void func_87E06CB4(void *arg0);
void func_87E06D84(u8 *arg0);
s32 func_87E06E48(void *arg0);
void func_87E07194(void *arg0);
s32 func_87E07278(u8 *arg0);
void func_87E07330(void *arg0);
void func_87E0736C(void *arg0);
u16 func_87E074BC(u8 *arg0);
void func_87E076E0(void *arg0);
s32 func_87E07A2C(u8 *state);
void func_87E07BD0(void);
void func_87E07CD0(void);
s32 func_87E07E08(void *arg0);
void func_87E07F18(s32 arg0);
s32 func_87E07F4C(void *arg0);
void func_87E07F98(void *arg0);
s32 func_87E0808C(void *arg0);
void func_87E08168(void *arg0);
void func_87E081A0(void *arg0);
s32 func_87E0835C(MinigameSelectMain *arg0, s32 arg1);
s32 func_87E08564(s32 arg0);
void func_87E087B0(void *arg0);
void func_87E088E0(MinigameSelectMain *p);
void func_87E08B90(s32 arg0);
void func_87E08CD8(s32 arg0);
void func_87E08D70(MinigameSelectMain *arg0);
void func_87E08EF0(void *arg0);
void func_87E094C0(void *arg0);
void func_87E09514(MinigameSelectMain *arg0);
void func_87E09654(MinigameSelectMain *arg0);
s32 func_87E09BDC(void *arg0, s32 arg1);
void func_87E09C20(s32 arg0);
void func_87E09F20(u8 *arg0);
void func_87E0A1B8(s32 arg0);
void func_87E0A2D4(void *arg0);
void func_87E0A5BC(void *arg0);
s32 func_87E0A620(void *arg0);
void func_87E0A724(s32 arg0);
void func_87E0A8E0(s32 arg0);
void func_87E0AA00(void *arg0);
void func_87E0AA8C(void);
void func_87E0AAE4(s32 arg0, s32 arg1);
void func_87E0AB9C(void);
void func_87E0ABBC(u8 *arg0);
void func_87E0AC0C(u8 *arg0);
void func_87E0AC8C(u8 *arg0);
void func_87E0AE64(void *arg0);
void func_87E0AF44(void *arg0);
void func_87E0B2CC(void *arg0);
void func_87E0B700(void);
void func_87E0B73C(s32 arg0, s32 arg1);
void func_87E0B834(void *arg0);
void func_87E0B884(void *arg0);
void func_87E0B9F0(void *arg0);
void func_87E0BE48(void *arg0);
void func_87E0C390(void *arg0);
void func_87E0C3F8(void *arg0);
s32 func_87E0C664(s32 *arg0);
int ListSlots_FindSelectedRecord(void *context);
void func_87E0C93C(void);
void func_87E0C974(s32 arg0, s32 arg1);
void func_87E0CA2C(void *arg0, s32 arg1);
void func_87E0CB88(void);
void func_87E0CBC8(void *arg0);
void func_87E0CC18(void *arg0);
void func_87E0CDAC(void *arg0);
void func_87E0D0A0(u8 *arg0);
void func_87E0D18C(u8 *arg0);
void ListSlots_StartAlternatingAnimations(u8 *state);
void func_87E0D500(u8 *arg0);
void ListSlots_UpdateAlternatingAnimations(u8 *state);
void func_87E0D6BC(void *arg0);
void func_87E0D73C(u8 *arg0);
void func_87E0DA4C(void *arg0);
void ListSlots_UpdateEntryCycling(u8 *context);
s32 func_87E0DC78(u8 *arg0);
void ListSlots_UpdateTransferAnimation(void);
s32 func_87E0E110(void *arg0);
void func_87E0E2C8(void *arg0);
void func_87E0E32C(void);
void func_87E0E3EC(u8 *arg0);
s32 func_87E0E714(u8 *arg0);
s32 ListSlots_UpdateState(u8 *state);
void ListSlots_DrawPanel(void *context);
void func_87E0F170(void);
void func_87E0F33C(void);
void func_87E0F664(s32 arg0, s32 arg1);
void func_87E0FBB4(s32 arg0, u8 *arg1, u32 arg2, u32 arg3);
void func_87E0FC90(s32 arg0, u8 *arg1, void *arg2, u32 arg3, u32 arg4);
void func_87E0FDB4(s32 arg0, u32 *arg1, u8 *arg2, s32 arg3, u32 arg4);
void func_87E0FFA0(void *arg0, s32 arg1);
void func_87E10094(s32 arg0, void *arg1);
void func_87E10154(s32 arg0, void *arg1);
void func_87E10214(s32 arg0, void *arg1);
s32 func_87E102D4(s32 arg0, u8 *arg1);
void func_87E10500(s32 arg0, u8 *arg1);
void func_87E105FC(void *arg0, u8 arg1);
void func_87E10628(void);
void func_87E10670(void);
void func_87E1078C(void);
void func_87E1097C(s32 *arg0, s32 arg1);
void func_87E109FC(s32 *arg0, s32 arg1);
void func_87E10B30(void);
void func_87E10F74(void *arg0, s32 arg1);
void func_87E10FD0(void *arg0, s32 arg1);
void func_87E1102C(void *arg0, s32 arg1);
void func_87E11088(void *arg0, s32 arg1);
void func_87E110E4(void *arg0, s32 arg1);
void func_87E11148(void *arg0, s32 arg1);
void func_87E11248(u8 *arg0);
void func_87E113C8(void);
void func_87E1142C(void);
void func_87E1144C(s32 arg0, s32 arg1);
void func_87E1162C(s32 *arg0, s32 *arg1, s32 *arg2);
void func_87E119DC(void);
void func_87E11AB8(void);
void func_87E11CC0(void);
void func_87E11D00(s32 arg0, s32 arg1);
void func_87E11E18(s32 arg0, s32 arg1);
void func_87E12120(void);
void func_87E121AC(s32 arg0, s32 arg1);
void func_87E126B4(s32 arg0);
void func_87E127B8(void *arg0, s32 arg1, void **arg2, void **arg3);
s32 func_87E12D48(u8 *arg0);
void func_87E12D80(void);
void func_87E130F0(s32 arg0, s32 arg1);
void func_87E131D8(void *arg0);
void func_87E13248(void);
void func_87E13268(Func87E13268_State *arg0);
void func_87E1331C(void *arg0);
void func_87E133F0(void);
void func_87E13458(void);
void func_87E134E8(void);
void func_87E13654(void);
void func_87E1366C(void);
s32 func_87E13688(void);
s32 func_87E1369C(void);
s32 func_87E136F0(s32 arg0, s32 arg1);
void func_87E1374C(void);
void func_87E13848(s32 arg0, s32 arg1);
void * func_87E13C94(u8 *arg0);
void func_87E13D18(s32 arg0, s32 arg1);
void func_87E13E04(void);
void func_87E14458(void);
void func_87E14480(u8 *resource, Fragment63MonSlot *slot, u8 *model, s32 arg3, s32 arg4);
void func_87E14898(void *arg0);
void func_87E14984(void *arg0);
void func_87E14A60(void);
void func_87E14BA8(void);
void func_87E14D24(void);
void func_87E14E08(u8 *arg0);
void func_87E15430(void *arg0);
void func_87E156A0(void *arg0);
void func_87E15874(f32 *arg0, f32 *arg1, f32 *arg2);
void func_87E15920(s32 arg0, s32 arg1);
void func_87E15920_padding(void);
void func_87E15A08(void *arg0);
void func_87E15A78(void *arg0);
void func_87E15AD0(f32 *arg0);
void func_87E16200(f32 *arg0, f32 *arg1, f32 *arg2);
void func_87E1643C(void *arg0, void *arg1, void *arg2, void *arg3);
void func_87E16488(void *arg0);
void func_87E16738(void *arg0);
void func_87E16894(void *arg0);
void func_87E16AA4(void *arg0);
void func_87E16B50(void *arg0);
void func_87E16DC0(void *a0);
void func_87E16FC4(void *arg0);
s32 func_87E172F0(f32 arg0, f32 arg1, s32 arg2);
s32 func_87E1733C(u8 *arg0);
s32 func_87E17484(void *arg0);
s32 func_87E176A0(s32 arg0, s32 arg1);
void func_87E176FC(s32 arg0, s32 arg1);
void func_87E176FC_padding(void);
void func_87E17928(u8 *arg0);
s32 func_87E17EA8(u8 *arg0);
s32 func_87E17EC8(u8 *arg0);
void func_87E17ED0(void *arg0);
void func_87E17F48(void);
void func_87E17F74(void *arg0, void *arg1);
void func_87E18034(u8 *arg0, s32 arg1);
s32 func_87E18054(u8 *arg0);
s32 func_87E18120(s32 arg0);
void func_87E181B4(u8 *arg0, s32 arg1);
s32 func_87E182A8(u8 *arg0);
void func_87E18410(u8 *arg0);
void func_87E18504(void);
void func_87E18738(s32 arg0, s32 arg1);
void func_87E18828(u8 *arg0);
void func_87E18B0C(void *arg0);
void func_87E18D20(void *arg0);
s32 func_87E18F08(u8 *arg0);
void func_87E191B0(u8 *arg0, s32 arg1);
void func_87E191C4(void *arg0);
void func_87E1921C(F87E1921C_State *state);


void func_87E00648(s32 arg0);
void func_87E00A84(void);
void func_87E015C0(s32 arg0);
void func_87E01628(void);
s32 func_87E016D8(void *arg0);
s32 func_87E01720(s32 arg0, s32 arg1, s32 arg2, s32 arg3, void *arg4);
s32 func_87E01798(s32 arg0);
s32 func_87E017CC(s32 arg0);
s32 func_87E01834(s32 arg0);
void func_87E01B50(void *arg0);
void func_87E01DB4(void * arg0);
void func_87E01E24(F1E24StateB *arg0);
s32 func_87E01F0C(u32 arg0);
void func_87E02438(void);
void func_87E02470(u8 *arg0);
void func_87E02794(void *arg0, s32 arg1);
void func_87E027E0(void *arg0);
void func_87E03448(u8 *arg0);
void func_87E03594(void *arg0, s32 arg1);
void func_87E03D28(s32 arg0);
void func_87E0520C(void *arg0, s32 arg1);
s32 func_87E05400(u32 arg0);
void func_87E05458(void *arg0);
void func_87E05944(void);
void func_87E05AB0(void);
void func_87E05D74(void);
void func_87E0664C();
void func_87E06808(s32 arg0);
void func_87E06D8C(u8 *arg0, s32 arg1);
void func_87E07040(s32 arg0, void *arg1, s32 arg2);
void func_87E072FC(void *a, u16 b);
void func_87E07AC4(u8 *arg0, s32 arg1);
void func_87E07C20(s32 arg0);
void func_87E07C90(void);
void func_87E07CB0(void);
s32 func_87E07DD0(s32 arg0);
s32 func_87E07ED8(s32 arg0);
void func_87E080F8(s32 arg0);
void func_87E082E4(MinigameSelectMain *arg0, s32 arg1);
void func_87E085CC(MinigameSelectMain *arg0, s32 arg1);
void func_87E08810(s32 arg0);
void func_87E08844(s32 arg0, s32 arg1);
void func_87E08B14(s32 arg0);
s32 func_87E08E8C(MinigameSelectMain *state, s32 port, u32 threshold);
void func_87E0A7A0(s32 arg0);
void func_87E0A7C8(s32 arg0);
void func_87E0A800(s32 arg0);
void func_87E0A838(s32 arg0);
void func_87E0A870(s32 arg0);
void func_87E0A8A8(s32 arg0);
void func_87E0AC6C(s32 arg0);
void func_87E0ADA8(u8 *arg0, s32 arg1, s32 *arg2, s32 arg3, s32 arg4);
void func_87E0B6D4(s32 arg0);
void func_87E0B7F4(void);
void func_87E0BE28(s32 arg0);
s32 func_87E0BE78(void *arg0);
void func_87E0BEB4();
void func_87E0BFFC(s32 arg0, s32 sel, s32 mode);
void func_87E0C290(u8 *arg0, s32 selected);
void WidgetTree_RunMessagePanelSilent_fragment63(s32 arg0, s32 arg1);
void func_87E0C608(u8 *arg0, s32 arg1);
void func_87E0C6CC(void *arg0);
void func_87E0C8DC(s32 arg0);
void func_87E0CD84(s32 arg0);
void ListSlots_ResetEntryState(void *arg0, s32 arg1);
void func_87E0D41C(u8 *arg0);
void func_87E0DE34(void *arg0);
s32 func_87E0E850(void *arg0);
void func_87E0F124(s32 arg0);
void func_87E0F188(s32 arg0);
s32 func_87E0F1C4(void);
void func_87E0F288(void *arg0, s32 arg1);
void func_87E0F740(u8 *arg0, s32 arg1);
void func_87E0F74C(s32 arg0, void *arg1);
s32 func_87E10598(s32 arg0, void *arg1);
void func_87E1087C(s32 *arg0, s32 arg1);
void func_87E10F50(s32 arg0);
s32 func_87E11534(s32 count, s32 selected, u8 *entry, u8 inc, u8 dec);
void func_87E11850(s32 arg0);
void func_87E11924(s32 arg0);
void func_87E11A5C(s32 arg0, s32 arg1);
void func_87E11B30(s32 arg0);
void func_87E11BA4(s32 arg0);
void func_87E11C38(s32 arg0);
void * func_87E12070(void *arg0, s32 arg1, s32 arg2);
void func_87E123B8(s32 arg0);
void func_87E12568(s32 arg0);
void func_87E12674(s32 arg0, s32 arg1);
void func_87E126D4(s32 arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4);
void func_87E12B34(s32 arg0);
void func_87E12C1C(s32 arg0);
void func_87E12C50(s32 arg0);
void func_87E12C84(s32 arg0);
void func_87E12CB8(s32 arg0);
void func_87E12D28(s32 arg0);
void func_87E13924(void *arg0, s32 arg1);
void func_87E13F84(s32 arg0, s32 arg1);
void func_87E1425C(s32 arg0);
s32 func_87E14578(u8 *arg0, s32 *arg1, s32 *arg2);
s32 func_87E146DC(void *arg0, s32 arg1, s32 arg2);
void func_87E14F98(s32 arg0);
void func_87E154E4(s32 arg0);
void func_87E15E18(f32 *arg0, f32 *arg1, s32 *arg2, s32 arg3);
void func_87E1614C(f32 *arg0, f32 *arg1, s32 *arg2, s32 arg3, s32 *arg4, s32 arg5);
void func_87E177E0(void);
void func_87E17DAC(u8 *arg0, s32 arg1);
void func_87E17F14(s32 arg0);
s32 func_87E181D0(u8 *arg0);
s32 func_87E18ECC(void *arg0);
void func_87E1918C(s32 arg0);


extern u8 D_87E1EBC0;
extern u8 *D_87E1EBD8;

/* Accessed through D_87E1EC88 in fragment minigame_select; fields are the offsets those accesses use. */
typedef struct MinigameDice {
    /* 0x00 */ s8 result; // the face rolled, -1 none
    /* 0x01 */ u8 phase; // 1 spin, 2 thrown, 3 rolling, 4 landed, 5 done
    /* 0x02 */ s8 port;
    /* 0x03 */ u8 thrown; // set for the frame the die is thrown
    /* 0x04 */ s32 frames;
    /* 0x08 */ void *session;
    /* 0x0C */ void *geo; // its root's +0xC field is the camera (func_87C037C0)
    /* 0x10 */ char unk_10[0x1AD];
    /* 0x1BD */ u8 unk_1BD;
} MinigameDice;
extern MinigameDice *D_87E1EC88;

/* Accessed through D_87E1BA20 in fragment minigame_select; fields are the offsets those accesses use. */
typedef struct unk_D_87E1BA20 {
    /* 0x00 */ void *session;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 bgMode;
    /* 0x14 */ s32 prevBgMode;
    /* 0x18 */ s32 bgFade; // 0..9
    /* 0x1C */ s32 result; // fragment63_main's return value
    /* 0x20 */ void *geoRoot; // process_geo_layout(D_87E19670)
    /* 0x24 */ s32 phase; // which sub-screen runs (func_87E00A84)
    /* 0x28 */ char unk_28[0x275C];
    /* 0x2784 */ s32 unk_2784;
    /* 0x2788 */ char unk_2788[0x67C];
    /* 0x2E04 */ s32 unk_2E04;
    /* 0x2E08 */ char unk_2E08[0x30C];
    /* 0x3114 */ s32 unk_3114;
} unk_D_87E1BA20;
extern unk_D_87E1BA20 *D_87E1BA20;

/* Accessed through D_87E1EB78 in fragment minigame_select; fields are the offsets those accesses use. */
typedef struct MinigameSelectPlayerMenu {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s32 selected;
    /* 0x08 */ char unk_08[0x1FC];
    /* 0x204 */ void *session;
} MinigameSelectPlayerMenu;
extern MinigameSelectPlayerMenu *D_87E1EB78;

/* Accessed through D_87E1EB80 in fragment minigame_select; fields are the offsets those accesses use. */
typedef struct MinigameSelectLevelMenu {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s32 selected;
} MinigameSelectLevelMenu;
extern MinigameSelectLevelMenu *D_87E1EB80;

/* Accessed through D_87E1EB50 in fragment minigame_select; fields are the offsets those accesses use. */
typedef struct MinigameSelectCardMenu {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s32 selected;
} MinigameSelectCardMenu;
extern MinigameSelectCardMenu *D_87E1EB50;

/* Accessed through D_87E1EBB8 in fragment minigame_select; fields are the offsets those accesses use. */
typedef struct MinigameSelectView {
    /* 0x00 */ char unk_00[0x2C4];
    /* 0x2C4 */ void *session;
    /* 0x2C8 */ char unk_2C8[0x644];
    /* 0x90C */ s32 modelData; // process_geo_layout, passed to Model_InitDisplayObject
    /* 0x910 */ char unk_910[0x28];
    /* 0x938 */ s8 cursor;
} MinigameSelectView;
extern MinigameSelectView *D_87E1EBB8;

/* Accessed through D_87E1EB90 in fragment minigame_select; fields are the offsets those accesses use. */
typedef struct MinigameSelectGameMenu {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s32 phase;
    /* 0x08 */ s32 selected;
    /* 0x0C */ char unk_0C[0x14C];
    /* 0x158 */ void *cursors;
    /* 0x15C */ char unk_15C[0x18];
    /* 0x174 */ s32 mode; // 0 a roulette picks the game, 1 a player (or the computer) chooses
} MinigameSelectGameMenu;
extern MinigameSelectGameMenu *D_87E1EB90;

#endif // _FRAGMENT63_H_
