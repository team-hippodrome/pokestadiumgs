#ifndef _4EE50_H_
#define _4EE50_H_

#include "global.h"


typedef struct unk_func_8004E250 {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u16 unk_02;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
    /* 0x10 */ struct unk_func_8004E250 *unk_10;
    /* 0x14 */ struct unk_func_8004E250 *unk_14;
    /* 0x18 */ struct unk_func_8004E250 *unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ void *unk_20;
} unk_func_8004E250; // size = 0x24

typedef struct unk_func_8004E438 {
    /* 0x00 */ unk_func_8004E250 unk_00;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ s16 unk_26;
    /* 0x28 */ s16 unk_28;
    /* 0x2A */ s16 unk_2A;
    /* 0x2C */ u16 unk_2C;
    /* 0x2E */ u16 unk_2E;
    /* 0x30 */ u16 unk_30;
    /* 0x32 */ u16 unk_32;
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u16 unk_36;
    /* 0x38 */ u16 unk_38;
    /* 0x3A */ u16 unk_3A;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
} unk_func_8004E438; // size = 0x48

typedef struct unk_func_8004E52C {
    /* 0x00 */ unk_func_8004E250 unk_00;
    /* 0x24 */ u16 unk_24;
    /* 0x26 */ u16 unk_26;
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 unk_29;
    /* 0x2A */ u8 unk_2A;
    /* 0x2B */ u8 unk_2B;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
} unk_func_8004E52C; // size = 0x38

typedef struct unk_func_8004E610 {
    /* 0x00 */ unk_func_8004E250 unk_00;
    /* 0x24 */ u16 unk_24;
    /* 0x26 */ s8 unk_26;
    /* 0x27 */ u8 unk_27;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u16 unk_30;
    /* 0x32 */ u16 unk_32;
} unk_func_8004E610; // size = 0x34

typedef struct unk_D_80097154 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
} unk_D_80097154;

/* Function prototypes */
void UiTree_AppendChild(void *arg0, void *arg1);
void UiScript_CmdOpenChildren(void);
void UiScript_CmdCloseChildren(void);
void UiScript_CmdRoot(void);
void UiScript_CmdGroup(void);
void UiScript_CmdPanel(void);
void UiScript_CmdImage(void);
void UiScript_CmdText(void);
u16 func_8004EB38(u16 *arg0);
s32 func_8004EB40(u16 *arg0);
s32 UiScript_Build(s32 arg0, s32 arg1);


void UiScript_AttachNode(s32 arg0);
s32 func_8004EB1C(s32 value);

#endif // _4EE50_H_
