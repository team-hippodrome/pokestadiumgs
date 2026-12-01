#ifndef _290C0_H_
#define _290C0_H_

#include "global.h"


typedef struct AudioHistorySelection {
    u8 active_slot[2];
    u8 unk_02;
    u8 unk_03;
} AudioHistorySelection;

typedef struct {
    u32 words[21];
} BattleMetadata84;

typedef struct {
    u32 words[312];
} AudioBattleState;

typedef struct {
    unk_D_800D1B88 member;
    u8 unk_2A[46];
} AudioRosterMember;

typedef struct {
    u8 unk_00[24];
    AudioRosterMember members[12];
    BattleMetadata84 metadata;
} AudioRoster;

typedef struct { u8 unk00[38]; u16 hp; u8 unk28[48]; } PartyCountMember;


/* Function prototypes */
void func_800289B0(u16 arg0);
void func_80028D9C(void *arg0);
void func_80028ECC(void);
void func_8002A830(AudioBattleState *arg0);
void func_8002B1CC(void);
void func_8002B2FC(void);
void func_8002B5B0(u8 arg0, u32 arg1);
void func_8002BE44(u8 arg0);
void func_8002C2E0(u8 arg0);
void func_80030420(u8 arg0, s32 arg1, u32 arg2, u32 arg3);
void func_80030AD4(u8 arg0, u32 arg1, u32 arg2);
void func_8003121C(u8 arg0, u32 arg1, u32 arg2);
s32 Party_CountLivingGroupMembers(u8 *party);


void func_8002A7E8(s32 arg0);
void func_8002AAFC(s32 arg0);
void func_8002B43C(void);
void func_8002B47C(s32 arg0, s32 arg1);
void func_8002C2A0(unsigned short arg0);
void Audio_UpdateCommandQueue(void);
void func_80031844(s32 arg0, s32 arg1);

#endif // _290C0_H_
