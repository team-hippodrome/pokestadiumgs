#ifndef _FRAGMENT69_H_
#define _FRAGMENT69_H_

#include "global.h"
#include "geo.h"

typedef struct {
    s16 id;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Frag69Entry;

typedef struct {
    s16 state;
    s16 pad2;
    s16 index;
} Fragment69MenuRecord;

typedef struct {
    s16 values[5];
} Fragment69LimitRecord;

typedef struct {
    s16 state;
    s16 timer;
    s16 selected;
} Fragment69MenuState;

typedef struct Unk8F101318_AnimRec {
    u8 unk00[0x20];
    s32 unk20;
    u8 unk24[8];
    s32 unk2C;
    u8 unk30[4];
    s32 unk34;
} Unk8F101318_AnimRec;

typedef struct {
    s16 unk00;
    s8 unk02;
    s8 unk03;
} Unk8F101318_Mode;

typedef struct {
    u8 unk0[4];
    u8 unk4;
} Unk8F103194_Res;

typedef struct {
    u8 unk0[0x2C];
    Unk8F103194_Res *(*unk2C)(s32, s32);
} Unk8F103194_Obj;

/* Function prototypes */
s32 func_8F100020(s32 arg0, S1_unk_D_86002F58_004_000 *arg1);
s32 func_8F10008C(s32 arg0, SceneDirectionalLight *arg1);
s32 func_8F1000F4(s32 arg0, SceneDirectionalLight *arg1);
void func_8F100160(void);
void func_8F100218(void);
void func_8F100290(void *arg0);
void func_8F1002C4(void *arg0);
void func_8F1002F0(void *arg0);
void func_8F10049C(Fragment69MenuState *arg0);
void func_8F100594(Fragment69MenuState *arg0);
void func_8F100740(Fragment69MenuState *arg0);
void func_8F1008EC(Fragment69MenuState *arg0);
void func_8F100B54(void);
void func_8F100C64(f32 arg0, void *arg1);
void func_8F100DCC(void *arg0, void *arg1);
void func_8F100E78(void);
void func_8F10128C(void);
void func_8F101318(void);
void func_8F101CDC(void);
void func_8F101DA0(void);
void func_8F101FF4(void);
void func_8F1020A4(void);
void func_8F102394(void);
void func_8F102488(void);
void func_8F102618(void);
void func_8F102708(void);
void func_8F1027F8(void);
void func_8F1029CC(void);
void func_8F102A20(void);
void func_8F102A98(void);
void func_8F102B48(void);
s32 func_8F102BC8(void);
s32 func_8F102D98(void);
s32 func_8F102F58(void);
s32 func_8F102F94(void);
void func_8F1036F4(void);
s32 func_8F1037C4(s32 arg0, s32 arg1);


s32 func_8F10018C(s32 arg0);
s32 func_8F1001D0(s32 arg0);
s32 func_8F100220(s32 arg0);
void func_8F100274(s32 arg0);
void func_8F1003EC(void);
void func_8F100D58(s32 arg0, void *arg1);
void func_8F102FB4(s32 arg0, s32 arg1);
s32 func_8F103194(void);
s32 func_8F103478(s32 arg0);


extern Unk8F101318_AnimRec *D_8F1DECA0;
extern Vec3s D_8F1DEE50;

#endif // _FRAGMENT69_H_
