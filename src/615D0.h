#ifndef _615D0_H_
#define _615D0_H_

#include "global.h"
#include "pokemon.h"


typedef struct S1_DeckHandle {
    /* 0x00 */ u8 mode; // Deck_Open's arg3; ==1 selected by Deck_Initialize*Backend to reset the entry count
    /* 0x01 */ u8 deckType; // Deck_Open's arg0; high nibble dispatches Deck_InitializeSaveBackend(0x10)/InitializeBoxBackend(0x20)
    /* 0x02 */ u8 port; // Deck_Open's arg1
    /* 0x03 */ u8 slot; // Deck_Open's arg2 (box/save-record index)
    /* 0x04 */ u8 dirty; // bit 0 set when the deck was modified; checked by Deck_CloseAndFlush/CloseAndFlushBox to decide whether to commit
    /* 0x05 */ u8 recordSize; // Deck_GetSaveRecordSize/Deck_GetEntrySize
    /* 0x06 */ s16 capacity; // Deck_GetSaveRecordCapacity/Deck_GetCapacity
    /* 0x08 */ s16 count; // Deck_GetSaveEntryCount/Deck_GetCount
    /* 0x0A */ s16 cursor; // Deck_SetCursor
} S1_DeckHandle;

typedef struct unk_func_80060FF8 {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02[4];
    /* 0x06 */ u16 unk_06;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u16 unk_0C;
    /* 0x0E */ u16 unk_0E;
    /* 0x10 */ u16 unk_10;
    /* 0x12 */ u16 unk_12;
    /* 0x14 */ u16 unk_14;
    /* 0x16 */ u16 unk_16;
    /* 0x18 */ u8 unk_18[4];
    /* 0x1C */ u8 unk_1C;
    /* 0x1D */ u8 unk_1D;
    /* 0x1E */ u8 unk_1E;
    /* 0x1F */ u8 pad_1F;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21;
    /* 0x22 */ u8 unk_22;
    /* 0x23 */ u8 pad_23;
    /* 0x24 */ u8 unk_24;
    /* 0x25 */ u8 pad_25;
    /* 0x26 */ u16 unk_26;
    /* 0x28 */ u16 unk_28;
    /* 0x2A */ u16 unk_2A;
    /* 0x2C */ u16 unk_2C;
    /* 0x2E */ u16 unk_2E;
    /* 0x30 */ u16 unk_30;
    /* 0x32 */ u16 unk_32;
} unk_func_80060FF8;

typedef struct unk_func_8006276C_arg0 {
    /* 0x00 */ u8 pad_00[0x21];
    /* 0x21 */ u8 unk_21[US_JP(8, 5)];
#ifndef VERSION_JP
    /* 0x29 */ u8 unk_29;
    /* 0x2A */ u8 unk_2A;
#endif
    /* 0x2B */ u8 unk_2B[2];
    /* 0x2D */ u8 unk_2D;
    /* 0x2E */ u8 unk_2E;
} unk_func_8006276C_arg0;

typedef struct unk_func_8006276C_arg1 {
    /* 0x00 */ u8 pad_00[0x42];
    /* 0x42 */ u8 unk_42[2];
    /* 0x44 */ u8 unk_44[0x21];
    /* 0x65 */ u8 unk_65;
    /* 0x66 */ u8 unk_66[0xC];
    /* 0x72 */ u16 unk_72;
    /* 0x74 */ u8 unk_74;
    /* 0x75 */ u8 unk_75;
} unk_func_8006276C_arg1;


/* Function prototypes */
void GbText_SelectDefaultCharTable(void);
u16 GbData_ReadU16BE(const u8* arg0);
u32 GbData_ReadU24BE(const u8 *arg0);
void GbData_WriteU16BE(u8* arg0, s32 arg1);
void GbData_WriteU24BE(u8 *arg0, s32 arg1);
#ifdef VERSION_JP
u16 GbText_DecodeChar(u8 arg0);
#else
u8 GbText_DecodeChar(u8 arg0);
#endif
u8 GbText_DecodeCharForMode(u8 value, s32 mode);
#ifdef VERSION_JP
s32 GbText_EncodeChar(u16 arg0);
#else
s32 GbText_EncodeChar(u8 arg0);
#endif
s32 GbText_EncodeCharForMode(u8 value, s32 mode);
s8 * GbText_DecodeString(s8 *arg0, u8 *arg1);
s8 * func_80060C50(s8 *arg0, u8 *arg1);
#ifdef VERSION_JP
s8 * GbText_Decode(s8 *arg0, u8 *arg1);
#else
s8 * GbText_Decode(s8 *arg0, u8 *arg1, s32 arg2);
#endif
s8 * GbText_DecodeTrainerName(s8 *arg0, u8 *arg1);
u8 * GbText_EncodeString(u8 *arg0, s8 *arg1);
u8 * GbText_EncodeTrainerName(u8 *arg0, s8 *arg1);
void GbText_DecodeName(void *arg0, void *arg1);
void GbText_DecodeTrainerName10(void *arg0, void *arg1);
u8 * GbText_EncodeName(void *arg0, void *arg1);
void GbText_DecodeName8(void *arg0, void *arg1);
void GbText_EncodeBoxName(void *arg0, void *arg1);
s32 GbData_GetDefaultFriendship(void);
s32 GbData_GetDefaultPokerus(void);
u8 GbData_ConvertCatchRateToItem(u8 arg0);
void GbMon_UnpackGen1Box(unk_func_80060FF8 *arg0, u8 *arg1);
void GbMon_UnpackGen2Box(unk_func_80060FF8 *arg0, u8 *arg1);
void Pokemon_UnpackSaveRecord(u8 *arg0, u8 *arg1);
void GbMon_UnpackGen1Party(unk_func_80060FF8 *arg0, u8 *arg1);
void GbMon_UnpackGen2Party(unk_func_80060FF8 *arg0, u8 *arg1);
void GbMon_PackGen1Box(u8 *arg0, unk_func_80060FF8 *arg1);
void GbMon_PackGen2Box(u8 *arg0, unk_func_80060FF8 *arg1);
void Pokemon_PackSaveRecord(void *arg0, void *arg1);
void GbMon_PackGen1Party(u8 *arg0, unk_func_80060FF8 *arg1);
void GbData_WriteGen2PartyMon(u8 *arg0, unk_func_80060FF8 *arg1);
u16 StatExpSqrt(u16 arg0);
u16 Pokemon_GetDVForStat(s32 stat, u16 dvs);
u16 Pokemon_ClampCurrentStat(s32 stat, s32 species, u16 stat_exp, u16 level, u16 dvs, u16 current);
void Pokemon_RecalcStats(unk_func_80060FF8 *arg0);
u16 Pokemon_StatExpForTarget(s32 stat, s32 species, u16 target, u16 level, u16 dvs);
s32 Pokemon_ExpForLevel(s32 arg0, u16 arg1);
u32 Pokemon_LevelFromExpWithHint(s32 species, u32 experience, u8 level);
void Pokemon_HealFully(unk_func_80060FF8 *arg0);
void Deck_InitializeSaveBackend(S1_DeckHandle *arg0);
void Deck_InitializeBoxBackend(S1_DeckHandle *arg0);
u8 * Deck_Open(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
S1_DeckHandle* Deck_OpenAndSetName(s32 arg0, s32 arg1, s32 arg2, s32 arg3, char* arg4, u16 arg5);
s32 Deck_CloseAndInvalidate(u8 *arg0);
s32 Deck_Close(u8 *arg0);
s32 Deck_SetCursor(S1_DeckHandle *arg0, s32 arg1);
s32 Deck_ReadEntries(u8 *buffer, s32 remaining, S1_DeckHandle *handle);
s32 Deck_WriteEntries(u8 *buffer, s32 remaining, S1_DeckHandle *handle);
s32 Text_CopySpeciesName(s32 arg0, s32 arg1);
void GbMail_ImportRecord(u8 *dest, u8 *src);
void GbMail_ExportRecord(s32 arg0, s32 arg1);
#ifdef VERSION_JP
void func_800627F0(GbTeam *arg0, u8 *arg1);
void func_800627FC(u8 *arg0, GbTeam *arg1);
#else
void func_800627F0(s32 arg0, s32 arg1);
void func_800627FC(s32 arg0, s32 arg1);
#endif
void Pokemon_SanitizeImported(void *arg0, s32 arg1, s32 arg2);
#ifdef VERSION_JP
s32 func_80062C18(u8 arg0);
#else
s32 func_80062C18(s32 arg0);
#endif
void GbMail_SetNationalityForLanguage(u8 *arg0);


u32 Pokemon_CalculateStat(s32 stat, s32 species, u16 stat_exp, u16 level, u16 dvs);
u16 Pokemon_LevelFromExp(s32 species, s32 experience);
s32 Species_ToInternalIndex(s32 index);
s32 Species_FromInternalIndex(s32 index);
s32 GbData_ValidateSpeciesId(s32 value);
void Pokemon_ValidateSpeciesForGbPort(void *record, u8 port);
void Pokemon_ValidateMovesForGbPort(void *record, u8 port);
void Pokemon_FixLevelAndStats(void *record, s32 mode);
#ifdef VERSION_JP
s32 GbText_IsValid(u8 *arg0);
#else
s32 GbText_IsValid(s32 arg0);
#endif

#endif // _615D0_H_
