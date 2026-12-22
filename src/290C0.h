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
    u32 words[US_JP(312, 300)];
} AudioBattleState;

typedef struct {
    unk_D_800D1B88 member;
    /* 0x2A */ u8 unk_2A[8];
    /* 0x32 */ u16 unk_32;
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u16 unk_36;
    /* 0x38 */ u16 unk_38;
    /* 0x3A */ u16 unk_3A;
    /* 0x3C */ u8 unk_3C[US_JP(28, 24)];
} AudioRosterMember;

typedef struct {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ u32 unk_08;
} unk_D_800D2650;

typedef struct {
    u8 unk_00[24];
    AudioRosterMember members[12];
    BattleMetadata84 metadata;
} AudioRoster;

typedef struct { u8 unk00[38]; u16 hp; u8 unk28[US_JP(48, 44)]; } PartyCountMember;


/* Function prototypes */
void Announcer_RecordRecentLine(u16 arg0);
void Audio_QueueSoundFromTieredPool(void *arg0);
void Announcer_CommentOnSituation(void);
void Announcer_AttachBattleState(AudioBattleState *arg0);
void Announcer_PlayBattleOpening(void);
void Announcer_CommentOnBattleEnd(void);
void Announcer_CommentOnSendOut(u8 arg0, u32 arg1);
void Announcer_CommentOnFaint(u8 arg0);
void Announcer_CommentOnTurnResult(u8 arg0);
void Announcer_HandleMoveEvent(u8 arg0, s32 arg1, u32 arg2, u32 arg3);
void Announcer_ClassifyMove(u8 arg0, u32 arg1, u32 arg2);
void Announcer_CommentOnMove(u8 arg0, u32 arg1, u32 arg2);
s32 Party_CountLivingGroupMembers(u8 *party);


void Announcer_SetEnabled(s32 arg0);
void Announcer_UpdateBattleState(s32 arg0);
void Announcer_CommentOnTimeUp(void);
void Announcer_SetBattleTimerProgress(s32 arg0, s32 arg1);
void Announcer_QueueTurnEvent(unsigned short arg0);
void Audio_UpdateCommandQueue(void);
void Announcer_SetSelectedMove(s32 arg0, s32 arg1);

#endif // _290C0_H_
