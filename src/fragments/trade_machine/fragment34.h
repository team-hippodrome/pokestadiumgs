#ifndef _FRAGMENT34_H_
#define _FRAGMENT34_H_

#include "global.h"
#include "geo.h"
#include "fragment30_globals.h"

typedef struct Item88500020 {
    s32 words[US_JP(0x16, 0x15)];
} Item88500020;

typedef union CopyRecord88500020 {
    s32 words[0x320];
    f64 align;
} CopyRecord88500020;

typedef struct unk_func_885011EC {
    u8 unk_00[44];
    s32 unk_2C;
    s32 unk_30;
    s32 unk_34;
} unk_func_885011EC;

typedef struct unk_D_8850D6D0 {
    void* unk_00;
    unk_func_885011EC* unk_04;
    u8 unk_08;
    u8 unk_09[91];
    s32 unk_64;
} unk_D_8850D6D0;

typedef struct {
    u32 pad00[7];
    u16 pad1C;
    u8 flags;
    u8 pad1F[7];
    u16 kind;
    u8 pad28[US_JP(0x30, 0x2C)];
} Record;

typedef struct {
    u8 unk_00;
    u8 type;
    u8 unk_02[18];
} Fragment34Entry;

typedef struct {
    u8 count;
    u8 pad01[3];
    u8 items[30][US_JP(0x58, 0x54)];
    u8 name[0x20];
} Fragment34BoxRow;

typedef struct {
    s8 id;
    u8 pad001[0xC8B];
    Fragment34BoxRow rows[1];
} Fragment34BoxGroup;

typedef struct { u8 pad00[0x30]; s8 cur; s8 sel[2]; } Fragment34SelView;

typedef struct { u8 pad00[0x2C]; u8 curRecord; } Fragment34RecordView;


typedef struct {
    /* 0x000 */ u8 unk_000[4];
    /* 0x004 */ s16 unk_004;
    /* 0x006 */ u8 unk_006[6];
    /* 0x00C */ s16 unk_00C;
    /* 0x00E */ s16 unk_00E;
    /* 0x010 */ s16 unk_010;
    /* 0x012 */ s16 unk_012;
    /* 0x014 */ s16 unk_014;
    /* 0x016 */ s16 unk_016;
    /* 0x018 */ s16 unk_018;
    /* 0x01A */ s16 unk_01A;
    /* 0x01C */ f32 unk_01C;
    /* 0x020 */ f32 unk_020;
    /* 0x024 */ f32 unk_024;
    /* 0x028 */ u8 unk_028[0x194 - 0x28];
} unk_D_885229B0;

typedef struct F34ConfirmMenu {
    void *windows[6];
    s32 mode;
    s8 selection;
    s16 timer;
    s32 transition;
    s16 values[5];
} F34ConfirmMenu;

typedef struct MenuResult {
    s32 state;
    s32 unk_04;
    s32 unk_08;
} MenuResult;

typedef struct { u8 b[20]; } Ent8850779C;

typedef struct { s32 unk_00; s16 unk_02; s16 unk_04; s16 unk_06; s16 unk_08; s16 unk_0A; s16 unk_0C; s16 unk_0E; s16 unk_10; s16 unk_12; f32 unk_14; f32 unk_18; f32 unk_1C; } unk_D_88523100;

typedef struct { s32 unk_00; s16 unk_04; s16 unk_06; s16 unk_08; s16 unk_0A; s16 unk_0C; u16 unk_0E; f32 unk_10; u16 unk_14; u16 unk_16; s16 unk_18; } unk_D_88523030;

typedef struct { s16 unk_00; s16 unk_02; s16 unk_04; } unk_func_88509418_012;

typedef struct {
    s32 unk_00;
    s16 unk_04;
    s16 unk_06;
    s16 unk_08;
    s16 unk_0A;
    s16 unk_0C;
    s16 unk_0E;
    s16 unk_10;
    unk_func_88509418_012 unk_12[10];
} unk_func_88509418;

typedef struct Fragment34EvolutionState {
    /* 0x0 */ u8 species;
    /* 0x4 */ u8 *pokemon;
    /* 0x8 */ u8 view;
} Fragment34EvolutionState;

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} unk_D_88523148;

/* Function prototypes */
void func_88500020(void);
void func_88500460(s32 arg0);
void func_88500494(void);
s32 func_8850052C(void);
s8 func_88500E4C(void);
void func_88500E80(void);
void func_88500EF4(void);
void func_88500F08(void);
void func_885010EC(void);
void func_885011EC(u8* arg0);
s32 func_88501380(void);
void func_88501570(void);
void func_88501AE8(void);
void func_88503644(void);
void func_885037EC(void);
s32 func_885045B0(s32 mode, S1_GraphNode *arg1);
void func_88504704(void);
s16 func_885047B4(u8 *arg0);
void func_88504828(void);
void func_88504D9C(void);
void func_88504EAC(void);
void func_88504EB8(void);
void func_88504EE8(void);
void func_88505264(unk_D_885229B0 *arg0);
void func_885053E8(void *arg0);
void func_88505440(unk_D_885229B0 *arg0);
void func_88505460(void *arg0);
void func_88505514(void *arg0);
void func_885055A0(void);
void func_88505718(void);
void func_885057BC(void);
void func_885057F4(void);
void func_885059B8(void);
void func_88505E9C(void);
void func_88506018(void);
void func_88506618(void);
void func_88506990(void);
void func_885069C0(void);
void func_88506A20(void);
void func_88507724(void);
void func_8850779C(void);
void func_88508780(u8 *arg0);
void func_885087D4(unk_D_88523100 *arg0);
void func_8850889C(unk_D_88523100 *arg0);
void TradeCable_UpdateLightWaitPulse(unk_D_88523100 *arg0);
void func_88508B98(unk_D_88523100 *arg0);
void func_88508BEC(u8 *arg0);
void TradeCable_UpdateLightFlashPulse(unk_D_88523100 *arg0);
void func_88508D34(unk_D_88523100 *arg0);
void func_88508E34(void);
void func_88509290(void);
void func_885093F0(void);
void func_88509538(u8 *arg0);
void func_885095EC(unk_func_88509418 *ball);
void TradeCable_SpawnBallTrailGhost(unk_func_88509418 *arg0);
void func_8850974C(u8 *arg0);
void func_88509870(u8 *arg0);
void func_8850998C(void);
void func_88509A38(void);
void func_88509E74(void);
void func_88509EC8(void);
void func_88509F40(void);
void func_88509F68(s16 arg0);
void func_8850A2F4(void);
void func_8850A3F0(void);
void func_8850A5CC(void);
void func_8850A614(void);
void func_8850A6C8(void);
void func_8850A710(void);
void func_8850A8BC(void);
void func_8850A958(void);
void func_8850A988(void);
void func_8850AAA8(void);
void func_8850ABCC(void);
void func_8850ACD8(void);
void func_8850B914(s16 arg0, s16 arg1, f32 arg2);
void func_8850B980(s16 arg0, s16 arg1, f32 arg2, s16 arg3, s16 arg4, s16 arg5);
void func_8850B9F4(s16 arg0, s16 arg1, f32 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6);
void func_8850BDE8(void);


void func_885002A0(s32 mode);
u8 * func_88500CF0(u8 arg0);
void func_88500D60(s8 arg0);
void func_88501274(s16 arg0);
s32 func_8850130C(u8 *arg0, s32 arg1, s32 arg2);
void func_88504AF0(s16 x, s16 y);
void func_88505038(void *arg0, s32 arg1);
void func_88505A7C(void);
void func_88505B58(void);
void func_88505EDC(void);
void func_88506AA8(void);
void func_8850716C(void);
void func_88507370(void);
void func_885075A8(void);
void func_88507FA8(s32 arg0);
void func_88508490(void);
void func_885084EC(u8 arg0, s32 arg1);
void func_88508F78(s16 x, s16 y, f32 scale, s16 idx);
void func_88509418(u8 arg0, s32 arg1);
void func_8850A0EC(s32 arg0);
void func_8850AFDC(u8 *arg0, s16 arg1, s16 arg2, f32 arg3, s16 arg4, s16 arg5, s16 arg6);
void func_8850B2DC(u8 *tex0, u8 *tex1, s16 x, s16 y, f32 scale, s16 arg5, s16 arg6, s16 arg7, u16 arg8, s16 arg9);
void func_8850BACC(s16 arg0, s16 arg1, f32 arg2, s16 arg3, s16 arg4, s16 arg5);
void func_8850C514(s16 arg0, s16 arg1, f32 arg2, s16 arg3, s16 arg4, s16 arg5);
s32 func_8850CED8(s32 arg0);


extern unk_D_885229B0 D_885229B0[];
extern F34ConfirmMenu *D_88523010;

/* Four 20-byte player-info records filled by func_88504704; byte offsets are used
   throughout (e.g. D_8850D67C + base->id * 20 for the sibling record), so the array
   is declared as bytes rather than Fragment34Entry. */
extern u8 D_8850D678[];
/* Trade menu state word plus the two result words; scalar users read/write .state. */
extern MenuResult D_88523018;

/* Accessed through D_885229A0 in fragment trade_machine; fields are the offsets those accesses use, size from its allocation. */
typedef struct unk_D_885229A0 {
    /* 0x00 */ void *unk_00;
    /* 0x04 */ void *unk_04;
    /* 0x08 */ void *unk_08;
    /* 0x0C */ void *unk_0C;
    /* 0x10 */ char unk_10[0xC];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ char unk_20[0x4];
} unk_D_885229A0;
extern unk_D_885229A0 *D_885229A0;

#endif // _FRAGMENT34_H_
