#ifndef _69650_H_
#define _69650_H_

#include "global.h"
#include "68F90.h"


#pragma pack(1)
typedef struct { s32 a; s32 b; u8 c; } Copy9Layout;
#pragma pack(0)

typedef struct unk_func_80068A50 {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 pad_01[3];
    /* 0x04 */ Copy9Layout unk_04;
    /* 0x0D */ u8 pad_0D[0x4B];
    /* 0x58 */ u8 unk_58;
} unk_func_80068A50;

typedef struct SceneConfig69650 {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
} SceneConfig69650;

typedef struct Unk68B78 {
    u8 unk_00[0x10];
    u8 unk_10[0x34];
    s16 unk_44;
    u8 unk_46[0xE];
    s8 unk_54;
    s8 unk_55;
    s8 unk_56;
    s8 unk_57;
    u32 bf_00 : 5;
    u32 bf_05 : 2;
    u32 bf_07 : 1;
    u32 bf_08 : 1;
} Unk68B78;

typedef struct SceneContext69650 {
    u8 unk_00[0x2C];
    unk_func_800684F0_2C *unk_2C;
} SceneContext69650;


/* Function prototypes */
void func_80068A50(void *arg0, void *arg1);
void func_80068AB0(u32 arg0);
void func_80068B78(Unk68B78 *arg0);
s32 FreeBattle_RunRules(void *arg0);
void Game_State16_FreeBattle(void);

#endif // _69650_H_
