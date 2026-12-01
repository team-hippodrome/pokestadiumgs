#ifndef _615D0_H_
#define _615D0_H_

#include "global.h"


typedef struct S1_DeckHandle {
    /* 0x00 */ u8 mode; // func_8006218C's arg3; ==1 selected by Deck_Initialize*Backend to reset the entry count
    /* 0x01 */ u8 deckType; // func_8006218C's arg0; high nibble dispatches Deck_InitializeSaveBackend(0x10)/InitializeBoxBackend(0x20)
    /* 0x02 */ u8 port; // func_8006218C's arg1
    /* 0x03 */ u8 slot; // func_8006218C's arg2 (box/save-record index)
    /* 0x04 */ u8 dirty; // bit 0 set when the deck was modified; checked by Deck_CloseAndFlush/CloseAndFlushBox to decide whether to commit
    /* 0x05 */ u8 recordSize; // Deck_GetSaveRecordSize/Deck_GetEntrySize
    /* 0x06 */ s16 capacity; // Deck_GetSaveRecordCapacity/Deck_GetCapacity
    /* 0x08 */ s16 count; // Deck_GetSaveEntryCount/Deck_GetCount
    /* 0x0A */ s16 cursor; // Deck_SetCursor
} S1_DeckHandle;


/* Function prototypes */
void func_800609D0(void);
u16 func_80060A4C(const u8* arg0);
u32 GbData_ReadU24BE(const u8 *arg0);
void func_80060A84(u8* arg0, s32 arg1);
void GbData_WriteU24BE(u8 *arg0, s32 arg1);
u8 func_80060AAC(u8 arg0);
u8 GbText_DecodeCharForMode(u8 value, s32 mode);
s32 func_80060B28(u8 arg0);
s32 GbText_EncodeCharForMode(u8 value, s32 mode);
s8 * func_80060C08(s8 *arg0, u8 *arg1);
s8 * func_80060C50(s8 *arg0, u8 *arg1);
s8 * func_80060C98(s8 *arg0, u8 *arg1, s32 arg2);
s8 * func_80060D1C(s8 *arg0, u8 *arg1);
u8 * func_80060D70(u8 *arg0, s8 *arg1);
u8 * func_80060DDC(u8 *arg0, s8 *arg1);
void func_80060E48(void *arg0, void *arg1);
void func_80060E88(void *arg0, void *arg1);
u8 * func_80060EC8(void *arg0, void *arg1);
void func_80060EF8(void *arg0, void *arg1);
void func_80060F38(void *arg0, void *arg1);
s32 func_80060F88(void);
s32 func_80060F90(void);
u8 func_80060F98(u8 arg0);
void func_80060FF8(u8 *arg0, u8 *arg1);
void func_80061124(u8 *arg0, u8 *arg1);
void func_80061248(u8 *arg0, u8 *arg1);
void func_800612B8(u8 *arg0, u8 *arg1);
void func_8006136C(u8 *arg0, u8 *arg1);
void func_800613F8(u8 *arg0, u8 *arg1);
void func_800614EC(u8 *arg0, u8 *arg1);
void func_800615D0(void *arg0, void *arg1);
void func_8006162C(u8 *arg0, u8 *arg1);
void func_800616BC(u8 *arg0, u8 *arg1);
u16 StatExpSqrt(u16 arg0);
u16 Pokemon_GetDVForStat(s32 stat, u16 dvs);
u16 Pokemon_ClampCurrentStat(s32 stat, s32 species, u16 stat_exp, u16 level, u16 dvs, u16 current);
void func_800619E8(u8 *arg0);
u16 Pokemon_StatExpForTarget(s32 stat, s32 species, u16 target, u16 level, u16 dvs);
s32 func_80061B88(s32 arg0, u16 arg1);
u32 Pokemon_LevelFromExpWithHint(s32 species, u32 experience, u8 level);
void func_80061F44(u8 *arg0);
void func_80062054(u8 *arg0);
void func_800620E8(u8 *arg0);
u8 * func_8006218C(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
S1_DeckHandle* Deck_OpenAndSetName(s32 arg0, s32 arg1, s32 arg2, s32 arg3, char* arg4, u16 arg5);
s32 func_8006229C(u8 *arg0);
s32 func_80062304(u8 *arg0);
s32 func_8006236C(u8 *arg0, s32 arg1);
s32 Deck_ReadEntries(u8 *buffer, s32 remaining, u8 *handle);
s32 Deck_WriteEntries(u8 *buffer, s32 remaining, u8 *handle);
s32 func_800625E0(s32 arg0, s32 arg1);
void GbMail_ImportRecord(u8 *dest, u8 *src);
void func_8006276C(s32 arg0, s32 arg1);
void func_800627F0(s32 arg0, s32 arg1);
void func_800627FC(s32 arg0, s32 arg1);
void func_80062BD4(void *arg0, s32 arg1, s32 arg2);
s32 func_80062C18(s32 arg0);
void func_80062C30(u8 *arg0);


u32 Pokemon_CalculateStat(s32 stat, s32 species, u16 stat_exp, u16 level, u16 dvs);
u16 Pokemon_LevelFromExp(s32 species, s32 experience);
s32 Species_ToInternalIndex(s32 index);
s32 func_80062008(s32 index);
s32 func_80062030(s32 value);
void Pokemon_ValidateSpeciesForGbPort(void *record, u8 port);
void Pokemon_ValidateMovesForGbPort(void *record, u8 port);
void func_80062978(void *record, s32 mode);
s32 func_80062C24(s32 arg0);

#endif // _615D0_H_
