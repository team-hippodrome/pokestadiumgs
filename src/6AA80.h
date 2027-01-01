#ifndef _6AA80_H_
#define _6AA80_H_

#include "global.h"

typedef struct NodeA1FC { s32 pad0; s32 next; s32 value; } NodeA1FC;

typedef struct InitA278 { u8 pad0[4]; s16 value4; s16 value6; s16 value8; } InitA278;

typedef struct CopyA4AC { s32 words[17]; } CopyA4AC;

typedef struct U4A { u8 bytes[4]; } U4A;

typedef struct unk_D_8009DF70_58 {
    s32 unk_00[US_JP(22, 21)];
} unk_D_8009DF70_58;

typedef struct unk_D_8009DF70_60 {
    unk_D_8009DF70_58 unk_00;
    u8 unk_58[8];
} unk_D_8009DF70_60;

typedef struct unk_D_8009DF70_0C {
    s32 unk_00[3];
} unk_D_8009DF70_0C;

typedef struct unk_D_8009DF70_1C_entry {
    /* 0x000 */ u8 pad_000[0x08];
    /* 0x008 */ u8 unk_008;
    /* 0x009 */ u8 pad_009[0x08];
    /* 0x011 */ u8 unk_011;
    /* 0x012 */ u8 pad_012[0x06];
    /* 0x018 */ unk_D_8009DF70_58 unk_018[12];
    /* 0x438 */ u8 pad_438[0x60];
    /* 0x498 */ U4A unk_498;
    /* 0x49C */ u8 pad_49C[0x44];
} unk_D_8009DF70_1C_entry; /* size = 0x4E0 */

typedef struct unk_D_8009DF70_1C {
    /* 0x000 */ unk_D_8009DF70_1C_entry unk_000[2]; // per side: +0x08 count, +0x11, +0x18 0x58-byte Pokemon, +0x498 U4A
    /* 0x9C0 */ u8 pad_9C0[0x02];
    /* 0x9C2 */ u8 unk_9C2; // 2: the rentals come from unk_9D8's 0x490 block (func_80073208)
    /* 0x9C3 */ u8 pad_9C3[0x03];
    /* 0x9C6 */ u8 unk_9C6;
    /* 0x9C7 */ u8 pad_9C7;
    /* 0x9C8 */ u8 unk_9C8[12];
    /* 0x9D4 */ s32 unk_9D4;
    /* 0x9D8 */ s32 unk_9D8; // the 0xD8-byte tail of the context's unk_20 block (+0x3B8)
} unk_D_8009DF70_1C; /* size = 0x9DC */

typedef struct unk_D_8009DF70_24 {
    /* 0x000 */ unk_D_8009DF70_60 unk_000[4][6];
    /* 0x900 */ s8 unk_900[4];
    /* 0x904 */ unk_D_8009DF70_0C unk_904[4];
    /* 0x934 */ u16 unk_934[4];
    /* 0x93C */ s8 unk_93C[4];
    /* 0x940 */ s32 unk_940;
    /* 0x944 */ u8 unk_944; // BattleSetup_GetTeamGroupForMode
    /* 0x945 */ u8 pad_945[3];
    /* 0x948 */ s32 unk_948; // the context's unk_20
    /* 0x94C */ s32 unk_94C;
    /* 0x950 */ u16 unk_950; // the context's mode
    /* 0x952 */ u16 unk_952;
    /* 0x954 */ u8 pad_954;
    /* 0x955 */ u8 unk_955; // bit per slot
    /* 0x956 */ u8 pad_956[2];
} unk_D_8009DF70_24; /* size = 0x958 */

typedef struct unk_D_8009DF70_28 {
    /* 0x000 */ unk_D_8009DF70_58 unk_000[4][6];
    /* 0x840 */ s32 unk_840;
    /* 0x844 */ s32 unk_844;
    /* 0x848 */ s32 unk_848;
    /* 0x84C */ s8 unk_84C[4];
    /* 0x850 */ unk_D_8009DF70_0C unk_850[4];
    /* 0x880 */ s16 unk_880[2][2];
    /* 0x888 */ s32 unk_888;
    /* 0x88C */ s32 unk_88C; // the context's unk_20
    /* 0x890 */ s32 unk_890;
    /* 0x894 */ u16 unk_894[4];
    /* 0x89C */ u16 unk_89C;
    /* 0x89E */ s16 unk_89E;
} unk_D_8009DF70_28; /* size = 0x8A0 */

typedef struct unk_D_8009DF70_2C {
    /* 0x000 */ s8 unk_000[4];
    /* 0x004 */ s16 unk_004;
    /* 0x006 */ u8 unk_006;
    /* 0x007 */ u8 unk_007;
    /* 0x008 */ u16 unk_008;
    /* 0x00A */ s16 unk_00A;
    /* 0x00C */ s16 unk_00C;
    /* 0x00E */ u8 unk_00E;
    /* 0x00F */ u8 unk_00F;
    /* 0x010 */ u8 unk_010[12];
    /* 0x01C */ u8 unk_01C[4][0x16];
    /* 0x074 */ s8 unk_074[4];
    /* 0x078 */ s8 unk_078[4];
    /* 0x07C */ u8 unk_07C;
    /* 0x07D */ u8 unk_07D;
    /* 0x07E */ u8 unk_07E;
    /* 0x07F */ u8 pad_07F;
    /* 0x080 */ s16 unk_080[2][2];
    /* 0x088 */ s16 unk_088;
    /* 0x08A */ s16 unk_08A;
    /* 0x08C */ s16 unk_08C;
    /* 0x08E */ u8 pad_08E[2];
    /* 0x090 */ unk_D_8009DF70_58 unk_90[4][6];
    /* 0x8D0 */ unk_D_8009DF70_0C unk_8D0[4];
    /* 0x900 */ u16 unk_900[2];
} unk_D_8009DF70_2C; /* size = 0x904 */

typedef struct unk_8006C714_result {
    /* 0x000 */ u16 unk_00;
    /* 0x002 */ u16 unk_02;
    /* 0x004 */ u16 unk_04;
    /* 0x006 */ u16 unk_06;
    /* 0x008 */ unk_D_8009DF70_58 unk_08[6];
} unk_8006C714_result; /* size = 0x218 */

typedef struct unk_D_8009DF70 {
    /* 0x00 */ u16 mode; // the high byte is the battle family (0x200 Free Battle), the low byte the variant
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ u16 flags;
    /* 0x06 */ s16 rulesIndex; // BattleRules_GetPreset; 0xE: the custom rules in unk_3C
    /* 0x08 */ s8 unk_08[4];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ s16 unk_18;
    /* 0x1A */ u8 unk_1A;
    /* 0x1B */ u8 unk_1B;
    /* 0x1C */ unk_D_8009DF70_1C *unk_1C;
    /* 0x20 */ u8 *unk_20; // 0x490: two 0x1DC records and a 0xD8-byte tail
    /* 0x24 */ unk_D_8009DF70_24 *unk_24;
    /* 0x28 */ unk_D_8009DF70_28 *unk_28;
    /* 0x2C */ unk_D_8009DF70_2C *unk_2C;
    /* 0x30 */ NodeA1FC *unk_30;
    /* 0x34 */ InitA278 *unk_34;
    /* 0x38 */ unk_8006C714_result *unk_38;
    /* 0x3C */ CopyA4AC unk_3C;
} unk_D_8009DF70; /* size = 0x80 */

typedef struct unk_func_8006B428 {
    u8 unk_00;
    u8 unk_01;
    u16 unk_02;
    unk_D_8009DF70_0C unk_04;
    unk_D_8009DF70_58 unk_10[6];
} unk_func_8006B428;

typedef struct { u32 b[US_JP(22, 21)]; } Struct58b;

typedef struct { Struct58b e[6]; } S210b;

typedef struct { u8 b[US_JP(0x60, 0x5C)]; } S60b;

typedef struct SmallCA54 { s16 flag; s8 value; u8 pad3; } SmallCA54;

typedef struct InitCAE0 {
    s16 flag;
    s16 value4;
    u16 value5;
    u16 pad6;
    s16 value0;
    s16 value1;
    s16 value2;
    s16 value3;
} InitCAE0;

typedef struct PacketCC18B {
    u16 value0;
    s16 value2;
    u8 flag4;
    u8 value5;
    u8 value6;
    u8 value7;
    u16 value8;
    u8 copyA[12];
    u8 tail16;
} PacketCC18B;

typedef struct CopyCC18Phase2B { s32 words[US_JP(22, 21)]; } CopyCC18Phase2B;

/* Function prototypes */
void MysteryGift_Run(void);
void * BattleScene_ResetParticipantModelFlags(s32 arg0);
void BattleSetup_ResetTeamEntry(void);
NodeA1FC * func_8006A1FC(s32 arg0);
InitA278 * BattleSetup_CreateEventBattleBlock(void);
s32 BattleSetup_TestFlags(u16 value);
s32 BattleSetup_IsRound2(void);
s32 BattleSetup_SetModeCode(u16 arg0);
s32 BattleSetup_GetModeCode(void);
s32 BattleSetup_SetRoom(s32 value);
s32 BattleSetup_GetRoom(void);
s32 BattleSetup_SetRules(s32 value);
s32 BattleSetup_GetRules(void);
s32 BattleSetup_SetCustomRules(void *arg0);
s32 func_8006A51C(s32 arg0);
s32 BattleSetup_GetRulesForRoom(u16 code, s32 arg1, s32 arg2);
void func_8006AB68(s32 arg0, s32 arg1, s32 arg2);
s32 BattleSetup_SetTrainerSet(u16 arg0, s32 arg1, s32 arg2);
s32 func_8006ABD8(void *arg0);
s32 func_8006AC28(s32 value);
s32 BattleSetup_SetBattleIndex(s32 value);
s32 BattleSetup_GetBattleIndex(void);
s32 BattleSetup_IsFinalBattle(void);
s32 BattleSetup_SetBattleCount(s32 value);
s32 BattleSetup_GetBattleCount(void);
s32 BattleSetup_GetStageForRoom(u16 code, s32 kind, s32 level);
s32 BattleSetup_SetStage(s32 value);
s32 BattleSetup_GetStage(void);
s32 BattleSetup_SetSideComHeader(s32 arg0, void *arg1);
s32 func_8006AF28(s32 arg0, void *arg1);
s32 func_8006AF84(void);
s32 BattleSetup_GetTrainerSet(void);
s32 BattleSetup_IsAcademyTrainerSet(s32 arg0);
void func_8006AFE4(s8 *arg0, s8 *arg1);
s32 func_8006B07C(s8 *arg0);
s32 BattleSetup_ApplyPrepTeams(void);
s32 BattleSetup_LoadTeamEntrySides(u8 *arg0, s32 arg1);
s32 func_8006B790(s32 value);
s32 func_8006B7B4(s32 value);
s32 func_8006B7D8(s32 value);
s32 BattleSetup_GetModeForTeamGroup(s32 arg0);
s32 BattleSetup_GetTeamGroupForMode(s32 arg0, s32 arg1);
u8 * BattleSetup_BuildTeamEntryArgs(void);
void func_8006BA74(u8 *arg0);
void * BattleSetup_BuildOrderSelectArgs(void);
void * BattleSetup_BuildPrepArgs(s32 arg0);
void * BattleSetup_BuildBattleArgs(void);
void * BattleSetup_CreateDemoSceneArgs(void);
void BattleSetup_FreeDemoSceneArgs(void);
void * BattleSetup_AllocEventBattleSides(void);
SmallCA54 * BattleSetup_CreateCupSelectArgs(s32 arg0);
InitCAE0 * BattleSetup_CreateGymLeaderCastleArgs(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u16 arg5);
s32 BattleSetup_GetCastleRegion(s32 arg0);
s32 BattleSetup_SaveSuspendData(s32 arg0, s32 arg1);
s32 BattleSetup_RestoreSuspendData(u8 *arg0,u8 *arg1);
s32 BattleSetup_GetModeNameTextId(u16 arg0);
s32 BattleSetup_GetRoomNameTextId(s16 arg0);
void BattleSetup_FormatSuspendLabel(s8 *arg0, s32 arg1, u16 arg2, s32 arg3, s32 arg4, s32 arg5);


s32 func_8006A5AC(s32 arg0);
s32 BattleSetup_GetTrainerSetForRoom(u16 arg0, s32 arg1, s32 arg2);
s32 BattleSetup_IsLastBattleIndex(s32 a,s32 b);

#endif // _6AA80_H_
