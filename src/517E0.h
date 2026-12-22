#ifndef _517E0_H_
#define _517E0_H_

#include "global.h"

typedef struct Func80051780Entry {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Func80051780Entry;

typedef struct {
    u8 unk_0;
    u8 unk_1;
} unk_func_80051028_Entry;

struct pair { u8 a; u8 b; };

typedef struct { s32 a, b; } Pair80054210;

typedef struct { u8 bytes[0x20]; } Header54B7C;

typedef struct {
    u8 leading[3];
    u8 value;
    u8 padding[8];
} Temp80055DC4;

typedef struct unk_D_801281C4 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 pad_04[2];
} unk_D_801281C4; /* size = 0x0C */

typedef struct unk_func_80051830 {
    /* 0x00 */ u8 pad_00[0x26];
    /* 0x26 */ u16 unk_26;
    /* 0x28 */ u16 unk_28;
} unk_func_80051830;

typedef struct unk_func_80051890_arg0 {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ u8 unk_14[0x20];
    /* 0x34 */ s16 unk_34;
    /* 0x36 */ u8 unk_36;
    /* 0x37 */ u8 unk_37;
    /* 0x38 */ u16 unk_38;
    /* 0x3A */ s16 unk_3A;
    /* 0x3C */ s16 unk_3C;
    /* 0x3E */ s16 unk_3E;
    /* 0x40 */ u32 unk_40;
} unk_func_80051890_arg0; /* size = 0x44 */

typedef struct unk_func_80051890_arg1 {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u16 unk_02;
    /* 0x04 */ s8 unk_04;
    /* 0x05 */ s8 unk_05;
    /* 0x06 */ s8 unk_06;
    /* 0x07 */ s8 unk_07;
    /* 0x08 */ s8 unk_08;
    /* 0x09 */ s8 unk_09;
    /* 0x0A */ u8 pad_0A;
    /* 0x0B */ s8 unk_0B;
    /* 0x0C */ u8 pad_0C[0x08];
    /* 0x14 */ u8 unk_14[0x20];
    /* 0x34 */ u8 unk_34[0x14];
} unk_func_80051890_arg1; /* size = 0x48 */

typedef struct unk_func_800510CC {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02[0x2D];
    /* 0x2F */ u8 unk_2F[0x10];
    /* 0x3F */ u8 unk_3F[0x09];
    /* 0x48 */ u8 unk_48[0x03];
    /* 0x4B */ u8 unk_4B;
    /* 0x4C */ u8 pad_4C[0x08];
} unk_func_800510CC; /* size = 0x54 */

typedef struct unk_func_80055EF0 {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u16 unk_02;
    /* 0x04 */ u8 pad_04[0x02];
    /* 0x06 */ u8 unk_06;
    /* 0x07 */ u8 unk_07;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 pad_0B;
    /* 0x0C */ s32 unk_0C[3];
} unk_func_80055EF0; /* size = 0x18 */

typedef struct unk_func_80051138 {
    /* 0x00 */ u8 unk_00[0x0C];
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ u8 pad_10[0x0C];
    /* 0x1C */ unk_func_80055EF0 unk_1C[2];
    /* 0x4C */ Pair80054210 unk_4C;
    /* 0x54 */ u8 unk_54[2];
} unk_func_80051138;

typedef struct unk_func_800511A4 {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 pad_01;
    /* 0x02 */ Header54B7C unk_02;
    /* 0x22 */ u16 unk_22;
    /* 0x24 */ u8 unk_24[0x17C];
} unk_func_800511A4; /* size = 0x1A0 */

typedef struct unk_func_800535D4 {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u16 unk_02;
    /* 0x04 */ u8 unk_04[1];
} unk_func_800535D4;

typedef struct unk_func_80053A50 {
    /* 0x00 */ u8 unk_00[0x0C];
    /* 0x0C */ u16 unk_0C;
    /* 0x0E */ u8 pad_0E[0x02];
    /* 0x10 */ u8 unk_10[1];
} unk_func_80053A50;

typedef struct unk_func_80053E8C {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u16 unk_02;
    /* 0x04 */ u16 unk_04;
    /* 0x06 */ u8 pad_06[0x02];
    /* 0x08 */ u8 unk_08[1];
} unk_func_80053E8C;

typedef struct unk_func_80053ECC {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u16 unk_02;
    /* 0x04 */ u8 unk_04[1];
} unk_func_80053ECC;

/* Function prototypes */
void Save_InitAtBoot(void);
s32 Save_GetBankBuffer(s32 arg0, s32 arg1);
s32 Save_GetRecordSize(s32 arg0);
s32 Save_GetTeamRecord(s32 arg0, s32 arg1, s32 arg2);
void * Save_GetItemStorageRecord(s32 arg0, s32 arg1);
void * Save_GetAcademyRecord(s32 arg0);
s32 Save_GetSuspendRecord(s32 arg0);
void * Save_GetMailListRecord(s32 arg0);
void * Save_GetMailSlotsRecord(s32 arg0);
void * Save_GetCustomRulesRecord(s32 arg0);
void * Save_GetRecordType19(s32 arg0);
void * Save_GetRecordType1A(s32 arg0);
void * Save_GetRecordType1B(s32 arg0);
void * Save_GetGiftRecipientRecord(s32 arg0);
void * Save_GetGiftHistoryRecord(s32 arg0);
void * Save_GetGiftGivenFlagsRecord(s32 arg0);
u16 Save_Checksum(u8* arg0, s32 arg1);
void Save_WriteRecord(void *arg0, void *arg1, s32 arg2, s32 arg3);
void Save_CommitRecord(u8 *arg0, s32 arg1, s32 arg2);
void Save_InvalidateRecord(u8 *arg0, s32 arg1, s32 arg2);
void Save_RestoreRecord(s32 arg0, s32 arg1, s32 arg2);
void Save_ClearRecord(u8 *arg0, s32 arg1, s32 arg2);
void func_80051830(void *arg0, void *arg1);
void func_80051890(u8 *arg0, u8 *arg1);
void func_800519AC(u8 *arg0, u8 *arg1);
s32 Save_IsTypedRecordFlagSet(u32 arg0, s32 arg1, s16 arg2);
void func_80051D5C(void);
void Save_InvalidateTypedRecord(s32 arg0, s32 arg1);
void Save_RestoreTypedRecord(s32 arg0, s32 arg1);
void Save_ResetTypedRecord(s32 arg0, s32 arg1);
void func_800530DC(void);
void Save_ResetLoadedBanks(void);
s32 Save_GetRecordCapacity(s32 arg0);
s32 Save_GetRecordListCount(s32 arg0);
s32 Save_GetRecordEntrySize(s32 arg0);
s32 Deck_IsSaveEntryPresent(void *arg0, void *arg1);
s32 Save_GetEntryTrainerId(s32 arg0, s32 arg1);
s32 Save_GetEntryTrainerName(s32 arg0, s32 arg1, u8 *arg2);
s32 Save_GetBoxName(s32 arg0, u8 *arg1);
void Save_SetBoxName(void *arg0, s32 arg1);
s32 Save_SetEntryTrainerInfo(s32 arg0, s32 arg1, void *arg2, u8 *arg3, u16 arg4);
u8 Save_GetRecordEntryCount(s32 arg0, s32 arg1);
void Save_SetRecordEntryCount(s32 arg0, s32 arg1, s32 arg2);
void Save_IncrementRecordEntryCount(s32 arg0, s32 arg1);
void func_80053A30(void);
void func_80053A50(u8 *arg0, u8 *arg1);
void func_80053AC8(u16 *a0,u16 *a1);
void func_80053B04(u16 *a0,u16 *a1);
void func_80053E08(u8 *arg0, u8 *arg1);
void func_80053E8C(u8 *arg0, u8 *arg1);
void func_80053ECC(u8 *arg0, u8 *arg1);
void Save_GetGbTowerSettings(Pair80054210 *arg0);
void Save_SetGbTowerSettings(Pair80054210 *arg0);
u8 Save_GetAcademyEntry(s32 arg0);
void func_800542E4(s32 arg0, u8 arg1);
u8 Save_GetAcademyItemFlags(void);
s32 Save_SetAcademyItemFlags(u8 arg0);
u8 func_80054410(s32 arg0);
s32 func_80054488(s32 arg0, u8 arg1);
u8 Save_GetAcademySectionClearFlag(s32 arg0);
s32 Save_SetAcademySectionClearFlag(s32 arg0, u8 arg1);
u8 Save_GetQuizBestScore(s32 arg0);
s32 Save_SetQuizBestScore(s32 arg0, u8 arg1);
u8 func_80054794(void);
u8 func_800547F4(u8 arg0);
void Save_SetOptions(Quad800548C4 *arg0);
void func_8005493C(Pair80054210 *arg0);
void func_80054974(Pair80054210 *arg0);
u8 Save_GetPrizePokemonFlag(s32 arg0);
void Save_SetPrizePokemonFlag(s32 arg0, u8 arg1);
s32 Save_IsStageUnlocked(s32 arg0);
void Save_UnlockStage(s32 arg0);
void Save_WriteSuspendData(u8 *arg0, u8 *arg1, s32 arg2);
s32 Save_LoadSuspendRecord(u8 *arg0, u8 *arg1);
s32 Save_FlushDirtyBanks(void);
void Save_ResetBank(s32 arg0, u32 arg1);
s32 Save_AllocateBank(s32 arg0);
s32 Save_IsRecordFooterValid(u8 *arg0, s32 arg1);
void func_8005577C(s32 arg0);
void func_800557E4(s32 arg0);
void Save_LoadAllBanks(void);
s32 Save_SelectTeamGroup(s32 arg0);
s32 Deck_FindFirstFreeTeamSlot(void);
void Deck_CompactRegisteredTeams(void);
u8 func_80055CCC(s32 arg0);
void func_80055DC4(s32 arg0, u8 arg1);
void Save_SetRoundProgress(void *arg0, s32 arg1);
s32 Save_GetCastleRoomClearBit(s32 arg0);
s32 Save_IsRivalUnlocked(s32 arg0);
s32 Save_AreAllCupsCleared(void *arg0);
s32 Save_GetGbTowerUnlockTier(void);
s32 Save_GetRivalRoundsBeaten(void);


s32 Save_GetRecordBank(s32 arg0, s32 arg1);
void * Save_GetProgressRecord(s32 arg0);
void Save_WriteFooter(void *arg0, s32 arg1, s32 arg2);
s32 Save_SetTypedRecordFlags(u32 arg0, void *arg1, s16 arg2);
void Save_CommitBankRecords(s32 arg0);
s32 Deck_ReadSaveEntry(s32 arg0, s32 arg1, s32 arg2, u8 *arg3);
s32 Save_WriteRecordEntry(s32 arg0, s32 arg1, s32 arg2, u8 *arg3);
s32 Save_SuspendHeaderIsValid(u16 *arg0);
void Save_LoadWithRepair(s32 arg0, s32 arg1);
void func_800555B4(s32 arg0);
void func_8005565C(s32 arg0);
s32 Save_ReadTeam(void *arg0, s32 arg1);
s32 Save_WriteTeam(void *arg0, s32 arg1);
void Save_GetRoundProgress(void *arg0, s32 arg1);
s32 Save_IsRivalBeaten(s32 arg0);

#endif // _517E0_H_
