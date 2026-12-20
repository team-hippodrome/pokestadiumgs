#ifndef _585D0_H_
#define _585D0_H_

#include "global.h"


// Save-buffer handle; the format validators take it by value.
typedef struct { u8 *p; } Arg1_80057F58;

typedef struct {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u8 version;
    /* 0x05 */ u8 state;
    /* 0x06 */ u16 unk_06;
    /* 0x08 */ u8 unk_08[0x40];
    /* 0x48 */ u8 unk_48;
    /* 0x49 */ u8 unk_49;
    /* 0x4A */ u8 pad_4A[6];
    /* 0x50 */ u16 trainer_id;
    /* 0x52 */ u8 trainer_name[12];
    /* 0x5E */ u8 reserved_5E[2];
    /* 0x60 */ Arg1_80057F58 save_data;
    /* 0x64 */ u8 *unk_64;
    /* 0x68 */ u8 *unk_68;
    /* 0x6C */ u8 *unk_6C;
} GbSavePortView;

typedef struct unk_D_801285D0 {
    /* 0x00 */ u8 *unk_00;
    /* 0x04 */ u8 pad_04[0x6C];
} unk_D_801285D0; /* size = 0x70 */

typedef struct unk_D_80128748 {
    /* 0x00 */ u8 pad_00[3];
    /* 0x03 */ u8 unk_03;
} unk_D_80128748;

typedef struct unk_func_8005B6F0 {
    /* 0x00 */ u8 unk_00[6];
    /* 0x06 */ u16 unk_06;
} unk_func_8005B6F0;

typedef struct unk_func_8005D9E0 {
    /* 0x00 */ s64 unk_00;
    /* 0x08 */ s64 unk_08;
} unk_func_8005D9E0;

typedef struct unk_func_8005E304_arg1 {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ s8 unk_01;
    /* 0x02 */ u16 unk_02;
} unk_func_8005E304_arg1;

typedef struct unk_func_8005DF98_mail {
    /* 0x000 */ u8 pad_000[0x40B];
    /* 0x40B */ u8 unk_40B;
    /* 0x40C */ u8 pad_40C[0x1D8];
    /* 0x5E4 */ u8 unk_5E4;
    /* 0x5E5 */ u8 unk_5E5;
    /* 0x5E6 */ u8 unk_5E6[0x0A];
    /* 0x5F0 */ u8 unk_5F0[0x0A];
    /* 0x5FA */ u8 unk_5FA[3];
    /* 0x5FD */ u8 unk_5FD;
    /* 0x5FE */ u8 unk_5FE[0x20];
} unk_func_8005DF98_mail;

typedef u8 GbSaveBoxName[11];

typedef struct {
    u8 count;
    u8 species[21];
    u8 pokemon[20][33];
    GbSaveBoxName trainer_names[20];
    GbSaveBoxName nicknames[20];
} GbSaveGen1BoxView;

typedef struct {
    u8 count;
    u8 species[21];
    u8 pokemon[20][32];
    GbSaveBoxName trainer_names[20];
    GbSaveBoxName nicknames[20];
    u8 unk_44E[2];
} GbSaveGen2BoxView;


typedef struct { u8 bytes[0x4DF]; } GbSaveBackupBlock4DF;

typedef struct { u8 bytes[0x34]; } GbSaveBackupBlock34;

typedef struct { u8 bytes[8]; } GbSaveBackupHeader8;

typedef struct { u8 *data; } Batch59578Buffer;

typedef struct {
    u8 count;
    u8 species[7];
    u8 pokemon[6][44];
    GbSaveBoxName trainer_names[6];
    GbSaveBoxName nicknames[6];
} GbSaveGen1PartyView;


/* Function prototypes */
u16 func_800579D0(const u8* arg0);
void func_800579FC(void);
void func_800579FC_padding(void);
void func_800579FC_padding2(void);
void func_800579FC_padding3(void);
s32 func_80057A1C(s32 arg0);
s32 func_80057BCC(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 GbSave_IsNameTerminated(s8 *arg0);
s32 func_80057F58(s32 arg0, Arg1_80057F58 arg1);
void GbSave_ComputeChecksum(u8 *start, u8 *end);
void GbSave_ComputeChecksumRange(u8 *arg0, u8 *arg1, u8 *arg2);
s32 func_8005818C(s32 index);
s32 GbSave_ReadGoldSilverMainSave(s32 port);
s32 GbSave_ReadCrystalMainSave(s32 port);
s32 func_80058850(u8 arg0);
s32 GbSave_WriteGen1SaveBlock(s32 index);
s32 GbSave_WriteGoldSilverMainSave(s32 port);
s32 func_80058C6C(s32 index);
void func_80058D98_padding(void);
void func_80058D98_padding2(void);
s32 func_80058E60(s32 arg0);
s32 func_80058F18(s32 arg0);
s32 GbSave_RewriteChecksum(s32 arg0);
s32 func_80059050(s32 arg0, s32 arg1);
s32 GbSave_ReadGen1BoxBanks(s32 arg0);
s32 func_8005910C(s32 arg0);
s32 GbSave_ReadBoxBanks(s32 arg0);
s32 GbSave_WriteGen1BoxBanks(s32 arg0);
s32 GbSave_WriteGen2BoxBanks(s32 arg0);
s32 func_800592B0(s32 arg0);
s32 GbSave_WriteRequestedBuffers(s32 port, u8 flags);
void func_80059468(s32 arg0);
void GbSave_ClearBoxBuffers(s32 arg0);
void func_800596D0(s32 arg0, u32 arg1);
s32 func_80059D00(s32 arg0);
void func_80059D00_padding(void);
void func_80059D00_padding2(void);
s32 GbSave_LoadRequestedBuffers(s32 port, u8 flags);
s32 func_8005A014(s32 arg0);
void func_8005A034(s32 arg0);
void func_8005A054(s32 arg0);
void func_8005A074(s32 arg0);
void func_8005A094(s32 arg0);
s32 func_8005A0B4(s32 arg0);
s32 func_8005A0F4(s32 arg0);
s32 func_8005A134(s32 arg0);
s32 GbTower_PollPortState(s32 arg0);
s32 GbTower_ValidatePortCartridge(s32 port);
void func_8005A468_padding(void);
void func_8005A8E4(void);
u8 func_8005A8EC(u8 arg0, u8 *arg1);
void GbSave_ReadAuxiliaryStatus(u8 port);
void func_8005AD58(s32 arg0);
void GbTower_StartPortSession(s32 arg0);
s32 func_8005AEA0(void);
void GbSave_SetGen1BoxesInitialized(s32 arg0);
void func_8005B058(s32 arg0);
s32 func_8005B078(s32 arg0);
s32 func_8005B0B0(s32 arg0);
s32 func_8005B0E8(s32 arg0);
void func_8005B120(s32 arg0);
void func_8005B140(s32 arg0);
void GbSave_RequirePakPresent(s32 arg0);
s32 func_8005B1C4(s32 arg0, s32 arg1);
void func_8005B6F0(u8 *arg0, s32 arg1, s32 arg2);
void GbSave_WriteGen1PartyPokemon(u8 *mon, s32 port, s32 slot);
void GbSave_WriteGsPartyPokemon(u8 *arg0, s32 arg1, s32 arg2);
void GbSave_WriteCrystalPartyPokemon(u8 *arg0, s32 arg1, s32 arg2);
void func_8005BA00(u8 *arg0, s32 arg1, s32 arg2);
void func_8005BCF0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8005BECC(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 GbSave_GetGen1BoxCount(s32 index, s32 box);
u8 func_8005BF78(s32 index, s32 box);
void func_8005BFF0(s32 arg0, s32 arg1, s32 arg2);
void func_8005C028(s32 arg0, s32 arg1, s32 arg2);
void func_8005C060(s32 arg0, s32 arg1, s32 arg2);
void func_8005C22C(s32 arg0, s32 arg1, s32 arg2);
void func_8005C394(s32 arg0, s32 arg1, s32 arg2);
void GbSave_ClampInventoryPacket(u8 *data);
void GbSave_ReadGen1Inventory(s32 arg0, s32 arg1);
void GbSave_ReadGsInventory(s32 arg0, s32 arg1);
void GbSave_ReadCrystalInventory(s32 arg0, s32 arg1);
void func_8005C614(s32 arg0, s32 arg1);
void GbSave_WriteGen1Inventory(s32 arg0, s32 arg1);
void GbSave_WriteGsInventory(s32 arg0, s32 arg1);
void GbSave_WriteCrystalInventory(s32 arg0, s32 arg1);
void func_8005C750(s32 arg0, s32 arg1);
void func_8005C880(s32 arg0, s32 arg1, s32 arg2);
void func_8005C988(s32 arg0, s32 arg1, s32 arg2);
s32 GbSave_GetRecordListCount(s32 arg0, s32 arg1);
s32 GbSave_GetRecordSize(s32 selector);
void func_8005D2BC(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8005D610(s32 arg0, s32 arg1, s32 arg2);
s32 GbSave_ReadRecord(s32 selector, s32 port, s32 box, s32 slot, s32 output);
s32 GbSave_WriteRecord(s32 selector, s32 port, s32 box, s32 slot, s32 input);
s32 func_8005D8C0(void);
s32 GbSave_GetPortAvailability(s32 arg0);
void func_8005D9E0(s32 arg0, void *arg1);
void GbSave_SetTrainerId(s32 arg0, u16 arg1);
s32 func_8005DB84(s32 arg0);
s32 func_8005DC48(s32 arg0, s32 arg1);
s32 func_8005DD14(s32 arg0, void *arg1);
u8 func_8005DF98(s32 i);
u8 func_8005E03C(s32 arg0);
void func_8005E07C(s32 arg0, u8 arg1);
void func_8005E0BC(s32 arg0, u8 arg1, u16 arg2);
s32 GbSave_IsGiftTrainerUnrecorded(s32 index, u16 value);
void func_8005E1F0(u8 arg0, void *arg1);
void GbSave_GetMysteryGiftTimer(u8 arg0, void *arg1);
void GbSave_SetMysteryGiftTimer(u8 arg0, void *arg1);
s32 func_8005E304(s32 arg0, void *arg1);
void GbSave_BuildGen1SpeciesBitmap(s32 port);
void GbSave_BuildGsSpeciesBitmap(s32 arg0);
void GbSave_BuildCrystalSpeciesBitmap(s32 arg0);
void func_8005E6B8(s32 arg0);
s32 func_8005E728(s32 arg0, s32 arg1);
void GbSave_SetSeenOwnedBits(s32 port, s32 species, u16 dvs, s32 discovery_state);
s32 GbSave_CountBitmapBits(u8 *data, u8 count);
s32 func_8005ECA4(s32 arg0);
s32 func_8005ED78(s32 arg0);
s32 func_8005EE4C(s32 arg0);
void * GbSave_GetBoxName(s32 arg0, s32 arg1, void *arg2);
s32 GbSave_WriteGen2BoxName(s32 port, s32 box, void *text);
void func_8005F04C(u8 port);
void func_8005F0B8(u8 port);
void GbSave_ResetPortState(u8 port);
s32 GbSave_ReadRtcTimeWithSavedOffset(u8 port, u16 *days, u8 *hours, u8 *minutes, u8 *seconds);
void func_8005F3B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
s32 GbSave_SetRelativeRtcTime(u8 port, u16 days, u8 hours, u8 minutes, u8 seconds);
void func_8005F620(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4);
s32 func_8005F790(s32 arg0, u8 arg1);
void func_8005F7B8(s32 arg0, u8 arg1);
void GbSave_ClearGiftDecorationFlag(s32 arg0, u8 arg1);
u8 * GbSave_GetRoomDecorations(s32 index);
u8 GbSave_GetSavedMapX(s32 index);
u8 GbSave_GetSavedMapY(s32 index);
void func_8005FBCC(s32 arg0, u8 arg1, u8 arg2);
void GbSave_SetRoomMapBlock(s32 index, u8 entry, u8 value);
u8 * GbSave_GetRoomSpriteIds(s32 index);
void GbSave_SetMapObjectState(s32 index, u8 entry, u8 value);
u8 * GbSave_GetMapActor(s32 index, u8 entry);
u8 * GbSave_GetMapObject(s32 index, u8 entry);
u8 GbSave_GetRoomDecoration(s32 index, u8 category);
s32 GbSave_GetFirstUnownSeen(s32 arg0);
s32 GbSave_GetUnownDexEntry(s32 index, u8 entry);
s32 func_80060250(s32 port);
s32 func_80060348(s32 arg0, s32 arg1);
s32 func_80060358(s32 arg0, s32 arg1);
s32 GbSave_GetCoins(s32 arg0);
s32 GbSave_SetCoins(s32 arg0, u16 arg1);
u8 * func_800606D8(u8 *arg0);
s32 func_800606E8(s32 arg0);
u8 func_800606F4(s32 arg0);
s32 GbSave_RepairCrystalEggTrainerNames(s32 port);
s32 GbSave_GetGen2HeaderFlag80(s32 index);


s32 func_80057A80(s32 arg0);
s32 GbSave_IsGen1ChecksumValid(s32 arg0, Arg1_80057F58 arg1);
s32 GbSave_IsGsChecksumValid(s32 arg0, Arg1_80057F58 arg1);
s32 GbSave_IsCrystalChecksumValid(s32 arg0, Arg1_80057F58 arg1);
s32 GbSave_IdentifyFormat(s32 arg0);
s32 func_800587BC(s32 arg0);
s32 GbSave_ReadGiftDataAndSyncFlags(s32 index);
s32 func_80058D18(s32 arg0);
s32 func_80058D98(s32 arg0);
s32 GbSave_WriteGen1BoxBank(s32 arg0, s32 arg1);
void func_80059488(s32 arg0);
void func_80059578(s32 arg0);
void func_8005989C(s32 arg0);
s8 GbSave_LoadMainSave(s32 port);
s32 func_80059DD0(s32 arg0);
void GbSave_ResetPortCache(u8 port);
void func_8005A468(s32 port);
u8 func_8005A5C4(u8 arg0, u8 *arg1);
void GbSave_CollectGsFeatureFlags(s32 port);
void GbSave_CollectCrystalFeatureFlags(s32 port);
void func_8005ACE8(s32 arg0);
u8 * GbSave_GetGen2BoxBuffer(s32 index, s32 box);
void func_8005B314(u8 *arg0, const u8 *arg1, const u8 *arg2);
void GbSave_ReadGen1PartyPokemon(u8 *out, s32 port, s32 slot);
void GbSave_ReadGsPartyPokemon(u8 *out, s32 port, s32 slot);
void GbSave_ReadCrystalPartyPokemon(u8 *out, s32 port, s32 slot);
void GbSave_ReadGen1BoxPokemon(u8 *mon, s32 port, s32 box, s32 slot);
void GbSave_ReadGen2BoxPokemon(u8 *mon, s32 port, s32 box, s32 slot);
void GbSave_WriteGen1BoxPokemon(u8 *mon, s32 port, s32 box, s32 slot);
void GbSave_WriteGen2BoxPokemon(u8 *mon, s32 port, s32 box, s32 slot);
s32 GbSave_GetBoxCount(s32 index, s32 box);
void GbSave_GetGen1ItemPair(s32 arg0, s32 arg1, s32 arg2);
void GbSave_GetGsItemPair(s32 arg0, s32 arg1, s32 arg2);
void GbSave_GetCrystalItemPair(s32 arg0, s32 arg1, s32 arg2);
void GbSave_SetGen1ItemPair(s32 source, s32 port, s32 entry);
void GbSave_SetGsItemPair(s32 arg0, s32 arg1, s32 arg2);
void GbSave_SetCrystalItemPair(s32 arg0, s32 arg1, s32 arg2);
void func_8005C7D0(u8 *dest, s32 port, s32 entry);
void func_8005C8D8(u8 *dest, s32 port, s32 entry);
s32 GbSave_IsRecordTypeAvailable(u8 port, u8 selector);
s32 GbSave_GetRecordCapacity(s32 selector);
s32 func_8005CC14(s32 arg0, s32 arg1, s32 arg2);
s32 GbSave_GetGsRecordCount(s32 selector, s32 port, s32 box);
s32 GbSave_GetCrystalRecordCount(s32 selector, s32 port, s32 box);
s32 func_8005CF20(s32 arg0, s32 arg1, s32 arg2);
void GbSave_TruncateGen1RecordCount(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void GbSave_TruncateGsRecordCount(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void GbSave_TruncateCrystalRecordCount(s32 selector, s32 port, s32 box, s32 count);
void func_8005D348(s32 arg0, s32 arg1, s32 arg2);
void func_8005D418(s32 arg0, s32 arg1, s32 arg2);
void GbSave_IncrementCrystalRecordCount(s32 selector, s32 port, s32 box);
s32 func_8005D964(s32 arg0);
s32 func_8005DA1C(s32 arg0);
void func_8005DFD4(s32 arg0, u8 arg1);
void func_8005E350(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void GbSave_AddGen2BoxSpeciesToBitmap(u8 arg0, s32 arg1);
s32 GbSave_ReadRtcTime(u8 port, u16 *days, u8 *hours, u8 *minutes, u8 *seconds, u8 add_saved_time);
s32 GbSave_WriteRtcTime(u8 port, u16 days, u8 hours, u8 minutes, u8 seconds, u8 subtract_saved_time);
s32 GbSave_AccessGiftDecorationFlag(s32 arg0, u8 arg1, u8 arg2);
s32 GbSave_AccessEventFlag(s32 index, u16 flag, u8 mode);
s32 func_8005F9A4(s32 arg0, u16 arg1);
void func_8005F9CC(s32 arg0, u16 arg1);
void func_8005F9F4(s32 arg0, u16 arg1);

#endif // _585D0_H_
