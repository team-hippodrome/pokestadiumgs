#ifndef _FRAGMENT54_H_
#define _FRAGMENT54_H_

#include "global.h"
#include "geo.h"

typedef u8 Fragment54Model[0x168];


typedef struct {
    /* 0x00 */ s32 unk00[3];
    /* 0x0C */ s32 xC;
    /* 0x10 */ s32 unk10[2];
    /* 0x18 */ s32 x18;
    /* 0x1C */ s32 unk1C[9];
    /* 0x40 */ s32 x40[7];
    /* 0x5C */ s32 x5C;
    /* 0x60 */ s32 x60[10];
    /* 0x88 */ s32 x88;
    /* 0x8C */ s32 unk8C[2];
    /* 0x94 */ s32 x94;
    /* 0x98 */ s32 x98;
} St54Game;

typedef struct {
    s32 x0; s32 x4; s32 x8; s32 xC; s32 x10; s32 x14; s32 x18; s32 x1C;
    s32 x20; s32 x24; s32 x28[6]; s32 x40; s32 x44; s32 x48; s32 x4C; s32 x50; s32 x54;
} Rec54;

typedef struct {
    s32 x0; s32 x4; s32 x8; s32 xC; s32 x10; s32 pad14[18]; s32 x5C; s32 pad60[12]; s32 x90;
} St54;

typedef struct F54Ret { s32 a; } F54Ret;

typedef struct {
    /* 0x00 */ s32 alpha;   // D_86607224
    /* 0x04 */ s16 scroll;  // D_86607228
    /* 0x06 */ s16 pad6;
    /* 0x08 */ s32 unk8;    // D_8660722C
    /* 0x0C */ void *panel; // D_86607230
    /* 0x10 */ s32 unk10;
    /* 0x14 */ u8 unk14;    // D_86607238
} Frag54Bss7224;


/* Function prototypes */
void func_86600020(s32 arg0, s32 arg1);
void func_86600160(s32 arg0, s32 arg1);
void func_86600678(void);
void func_86600E00(void);
void func_86600EEC(void);
void func_86602260(s32 arg0, S1_unk_D_86002F58_004_000 *arg1);
void func_866023F4(s32 mode, S1_unk_D_86002F58_004_000 *arg1);
s32 func_8660265C(s32 arg0, s32 arg1);
s32 func_866026B8(s32 arg0, SceneDirectionalLight *arg1);
s32 func_86602720(s32 arg0, SceneDirectionalLight *arg1);
void func_8660278C(void);
void func_86603100(void);
void func_86603108(void);
void func_86603604(void);
void func_86604084(void);
void func_866040B8(void);
void func_86604370(void);
void func_866044F0(void);
void func_8660484C(void);
void func_866048EC(void);
s32 func_86604954(void);
void func_866049D4(void);
void func_86605098(void);
void func_866055C8(void);
s32 func_866056B8(void);
void func_86605ABC(void);
void func_86605D5C(void);
void func_86605DCC(void);
s32 func_86605F04(s32 arg0);
s32 fragment54_main(s32 arg0, void *arg1);


void func_86600298(void);
void func_86600C70(s32 arg0);
void func_86600CC4(void);
void func_86601188(s32 arg0, s32 arg1);
void func_86601398(s32 arg0);
void func_86601408(s32 arg0);
void func_866016D0(s32 arg0);
void func_866017E0(s32 arg0);
void func_86601A04(void *arg0, s32 arg1);
s32 func_86601C98(void *arg0v, s32 arg1);
void func_86601F70(void *arg0, s32 arg1);
void func_86602828(void);
void func_866061E0(void);


extern s32 D_866066F0;
extern s32 D_866066F4[];
extern s32 D_8660670C;
extern s32 D_86606710;
extern s32 D_86606714;
extern s32 D_86606720;
extern s32 D_86606724;
extern s32 D_86606728;
extern s32 D_8660672C;
extern s32 D_86606738;
extern f32 D_8660673C;
extern s32 D_86606744;
extern s32 D_86606748;
extern s32 D_8660674C;
extern f32 D_86606750;
extern u8 D_86606788;
extern s32 D_8660678C;
extern s32 D_866067A0;
extern s32 D_866067FC;
extern u8 D_86606884[];

/* Accessed through D_86607230 in fragment pichu_game; fields are the offsets those accesses use. */
typedef struct unk_D_86607230 {
    /* 0x00 */ char unk_00[US_JP(0x2180, 0x2018)];
    /* 0x2180 */ u8 unk_2180;
    /* 0x2181 */ s8 unk_2181;
    /* 0x2182 */ u8 unk_2182;
} unk_D_86607230;
extern unk_D_86607230 *D_86607230;

#endif // _FRAGMENT54_H_
