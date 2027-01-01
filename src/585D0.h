#ifndef _585D0_H_
#define _585D0_H_

#include "global.h"


// Save-buffer handle; the format validators take it by value.
typedef struct { u8 *p; } Arg1_80057F58;

typedef struct {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u8 version; // GbSave_IdentifyFormat: 1-4 Red/Green/Blue/Yellow, 5/6 Gold/Silver, 7 Crystal
    /* 0x05 */ u8 state;
    /* 0x06 */ u16 unk_06; // the save's checksum when it was loaded
    /* 0x08 */ u8 unk_08[0x40]; // a Pokédex bitmap (GbSave_CountBitmapBits)
    /* 0x48 */ u8 unk_48;
    /* 0x49 */ u8 unk_49;
    /* 0x4A */ u8 pad_4A[6];
    /* 0x50 */ u16 trainer_id;
    /* 0x52 */ u8 trainer_name[12];
    /* 0x5E */ u8 reserved_5E[2];
    /* 0x60 */ Arg1_80057F58 save_data;
    /* 0x64 */ u8 *unk_64; // the boxes
    /* 0x68 */ u8 *unk_68; // the mail / Mystery Gift buffer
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
    /* 0x000 */ u8 pad_000[US_JP(0x40B, 0x39D)];
    /* 0x40B */ u8 unk_40B;
    /* 0x40C */ u8 pad_40C[US_JP(0x1D8, 0x1B4)];
    /* 0x5E4 */ u8 unk_5E4;
    /* 0x5E5 */ u8 unk_5E5;
    /* 0x5E6 */ u8 unk_5E6[0x0A];
    /* 0x5F0 */ u8 unk_5F0[0x0A];
    /* 0x5FA */ u8 unk_5FA[3];
    /* 0x5FD */ u8 unk_5FD;
    /* 0x5FE */ u8 unk_5FE[0x20];
} unk_func_8005DF98_mail;

typedef u8 GbSaveBoxName[US_JP(11, 6)];

typedef struct {
    u8 count;
    u8 species[US_JP(21, 31)];
    u8 pokemon[US_JP(20, 30)][33];
    GbSaveBoxName trainer_names[US_JP(20, 30)];
    GbSaveBoxName nicknames[US_JP(20, 30)];
} GbSaveGen1BoxView;

typedef struct {
    u8 count;
    u8 species[US_JP(21, 31)];
    u8 pokemon[US_JP(20, 30)][32];
    GbSaveBoxName trainer_names[US_JP(20, 30)];
    GbSaveBoxName nicknames[US_JP(20, 30)];
    u8 unk_44E[2];
} GbSaveGen2BoxView;


typedef struct { u8 bytes[0x4DF]; } GbSaveBackupBlock4DF;

typedef struct { u8 bytes[0x34]; } GbSaveBackupBlock34;

typedef struct { u8 bytes[8]; } GbSaveBackupHeader8;

typedef struct { u8 *data; } Batch59578Buffer;

#ifdef VERSION_JP
/* A large entry of the Kin Gin download block with its check footer. */
typedef struct {
    /* 0x000 */ s32 unk_000[0x11F];
    /* 0x47C */ u8 unk_47C[4];
} GbSaveDownloadEntryA; /* size = 0x480 */

/* The contents of a small entry of the Kin Gin download block. */
typedef struct {
    /* 0x00 */ s32 unk_00[0x11];
} GbSaveDownloadRecordB; /* size = 0x44 */

/* A small entry of the Kin Gin download block with its check footer. */
typedef struct {
    /* 0x00 */ GbSaveDownloadRecordB unk_00;
    /* 0x44 */ u8 unk_44[4];
} GbSaveDownloadEntryB; /* size = 0x48 */

/* The 0x1000-byte download block at address 0xF000 of a Kin Gin cartridge. */
typedef struct {
    /* 0x000 */ u8 unk_000; /* number of valid entries in unk_004 */
    /* 0x001 */ u8 unk_001; /* number of valid entries in unk_D84 */
    /* 0x002 */ u8 unk_002[2];
    /* 0x004 */ GbSaveDownloadEntryA unk_004[3];
    /* 0xD84 */ GbSaveDownloadEntryB unk_D84[5];
    /* 0xEEC */ u8 unk_EEC[0xF5];
    /* 0xFE1 */ u8 unk_FE1;
    /* 0xFE2 */ u8 unk_FE2[0x1E];
} GbSaveDownloadBlock; /* size = 0x1000 */
#endif

typedef struct {
    u8 count;
    u8 species[7];
    u8 pokemon[6][44];
    GbSaveBoxName trainer_names[6];
    GbSaveBoxName nicknames[6];
} GbSaveGen1PartyView;


/* Function prototypes */
u16 GbSave_ReadU16LE(const u8* arg0);
void func_800579FC(void);
void func_800579FC_padding(void);
void func_800579FC_padding2(void);
void func_800579FC_padding3(void);
s32 GbSave_IsGoldSilver(s32 arg0);
s32 GbPak_WriteVerified(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 GbSave_IsNameTerminated(s8 *arg0);
s32 GbSave_VerifyMainSaveChecksum(s32 arg0, Arg1_80057F58 arg1);
void GbSave_ComputeChecksum(u8 *start, u8 *end);
void GbSave_ComputeChecksumRange(u8 *arg0, u8 *arg1, u8 *arg2);
s32 GbSave_ReadGen1MainSave(s32 index);
s32 GbSave_ReadGoldSilverMainSave(s32 port);
s32 GbSave_ReadCrystalMainSave(s32 port);
s32 GbSave_GetDecorationEventFlag(u8 arg0);
s32 GbSave_WriteGen1SaveBlock(s32 index);
s32 GbSave_WriteGoldSilverMainSave(s32 port);
s32 GbSave_WriteCrystalMainSave(s32 index);
void func_80058D98_padding(void);
void func_80058D98_padding2(void);
s32 GbSave_InvalidateGoldSilverChecksum(s32 arg0);
s32 GbSave_InvalidateCrystalChecksum(s32 arg0);
s32 GbSave_InvalidateMainSaveChecksum(s32 arg0);
s32 GbSave_ReadGen1BoxBank(s32 arg0, s32 arg1);
s32 GbSave_ReadGen1BoxBanks(s32 arg0);
s32 GbSave_ReadGen2BoxBanks(s32 arg0);
s32 GbSave_ReadBoxBanks(s32 arg0);
s32 GbSave_WriteGen1BoxBanks(s32 arg0);
s32 GbSave_WriteGen2BoxBanks(s32 arg0);
s32 GbSave_WriteBoxBanks(s32 arg0);
s32 GbSave_WriteRequestedBuffers(s32 port, u8 flags);
void GbSave_CommitBoxes(s32 arg0);
void GbSave_ClearBoxBuffers(s32 arg0);
void GbSave_OnBufferFreed(s32 arg0, u32 arg1);
s32 GbSave_LoadMailAndGiftData(s32 arg0);
void func_80059D00_padding(void);
void func_80059D00_padding2(void);
s32 GbSave_LoadRequestedBuffers(s32 port, u8 flags);
s32 GbSave_LoadMainSaveBuffer(s32 arg0);
void GbSave_LoadMailAndGiftBlock(s32 arg0);
void GbSave_LoadMainSaveAndBoxes(s32 arg0);
void GbSave_LoadRequestedBuffersFlag08(s32 arg0);
void GbSave_LoadRequestedBuffersFlag10(s32 arg0);
s32 GbSave_LoadMainSaveAndBoxSpecies(s32 arg0);
s32 GbSave_LoadAllAndBoxSpecies(s32 arg0);
s32 GbSave_LoadAllBuffers(s32 arg0);
s32 GbTower_PollPortState(s32 arg0);
s32 GbTower_ValidatePortCartridge(s32 port);
void func_8005A468_padding(void);
void func_8005A8E4(void);
u8 GbSave_AddCrystalKeyItemFlag(u8 arg0, u8 *arg1);
void GbSave_ReadAuxiliaryStatus(u8 port);
void GbSave_LoadPortSave(s32 arg0);
void GbTower_StartPortSession(s32 arg0);
s32 GbSave_ScanAllPorts(void);
void GbSave_SetGen1HasChangedBoxes(s32 arg0);
void GbSave_CommitMainSave(s32 arg0);
s32 GbSave_CommitMailAndGiftBlock(s32 arg0);
s32 GbSave_CommitBufferFlag8(s32 arg0);
s32 GbSave_CommitBufferFlag16(s32 arg0);
void GbSave_CommitAll(s32 arg0);
void GbSave_RequirePakValid(s32 arg0);
void GbSave_RequirePakPresent(s32 arg0);
s32 GbSave_GetGen1BoxBuffer(s32 arg0, s32 arg1);
void GbSave_ReadPartyPokemon(u8 *arg0, s32 arg1, s32 arg2);
void GbSave_WriteGen1PartyPokemon(u8 *mon, s32 port, s32 slot);
void GbSave_WriteGsPartyPokemon(u8 *arg0, s32 arg1, s32 arg2);
void GbSave_WriteCrystalPartyPokemon(u8 *arg0, s32 arg1, s32 arg2);
void GbSave_WritePartyPokemon(u8 *arg0, s32 arg1, s32 arg2);
void GbSave_ReadBoxPokemon(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void GbSave_WriteBoxPokemon(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 GbSave_GetGen1BoxCount(s32 index, s32 box);
u8 GbSave_GetGen2BoxCount(s32 index, s32 box);
void GbSave_SetGen1BoxCount(s32 arg0, s32 arg1, s32 arg2);
void GbSave_SetGen2BoxCount(s32 arg0, s32 arg1, s32 arg2);
void GbSave_SetBoxCount(s32 arg0, s32 arg1, s32 arg2);
void GbSave_ReadPcItemEntry(s32 arg0, s32 arg1, s32 arg2);
void GbSave_SetItemPair(s32 arg0, s32 arg1, s32 arg2);
void GbSave_ClampInventoryPacket(u8 *data);
void GbSave_ReadGen1Inventory(s32 arg0, s32 arg1);
void GbSave_ReadGsInventory(s32 arg0, s32 arg1);
void GbSave_ReadCrystalInventory(s32 arg0, s32 arg1);
void GbSave_ReadInventoryPacket(s32 arg0, s32 arg1);
void GbSave_WriteGen1Inventory(s32 arg0, s32 arg1);
void GbSave_WriteGsInventory(s32 arg0, s32 arg1);
void GbSave_WriteCrystalInventory(s32 arg0, s32 arg1);
void GbSave_WriteInventoryPacket(s32 arg0, s32 arg1);
void GbSave_WriteMailboxMail(s32 arg0, s32 arg1, s32 arg2);
void GbSave_WritePartyMail(s32 arg0, s32 arg1, s32 arg2);
s32 GbSave_GetRecordListCount(s32 arg0, s32 arg1);
s32 GbSave_GetRecordSize(s32 selector);
void GbSave_TruncateRecordCount(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void GbSave_IncrementRecordCount(s32 arg0, s32 arg1, s32 arg2);
s32 GbSave_ReadRecord(s32 selector, s32 port, s32 box, s32 slot, s32 output);
s32 GbSave_WriteRecord(s32 selector, s32 port, s32 box, s32 slot, s32 input);
s32 GbSave_GetPresentPortMask(void);
s32 GbSave_GetPortAvailability(s32 arg0);
void GbSave_GetTrainerIdAndName(s32 arg0, void *arg1);
void GbSave_SetTrainerId(s32 arg0, u16 arg1);
s32 GbSave_GetCurrentBoxNumber(s32 arg0);
s32 GbSave_GetPlayerName(s32 arg0, s32 arg1);
s32 GbSave_SetPlayerName(s32 arg0, void *arg1);
u8 GbSave_GetMysteryGiftItem(s32 i);
u8 GbSave_GetMysteryGiftPartnerCount(s32 arg0);
void GbSave_SetMysteryGiftPartnerCount(s32 arg0, u8 arg1);
void GbSave_SetMysteryGiftPartnerId(s32 arg0, u8 arg1, u16 arg2);
s32 GbSave_IsGiftTrainerUnrecorded(s32 index, u16 value);
void GbSave_SetTrainerHouseEntry(u8 arg0, void *arg1);
void GbSave_GetMysteryGiftTimer(u8 arg0, void *arg1);
void GbSave_SetMysteryGiftTimer(u8 arg0, void *arg1);
s32 func_8005E304(s32 arg0, void *arg1);
void GbSave_BuildGen1SpeciesBitmap(s32 port);
void GbSave_BuildGsSpeciesBitmap(s32 arg0);
void GbSave_BuildCrystalSpeciesBitmap(s32 arg0);
void GbSave_BuildSpeciesBitmap(s32 arg0);
s32 GbSave_GetSpeciesProgressLevel(s32 arg0, s32 arg1);
void GbSave_SetSeenOwnedBits(s32 port, s32 species, u16 dvs, s32 discovery_state);
s32 GbSave_CountBitmapBits(u8 *data, u8 count);
s32 GbSave_CountSeenSpecies(s32 arg0);
s32 GbSave_CountOwnedSpecies(s32 arg0);
s32 GbSave_CountSpeciesInPartyAndBoxes(s32 arg0);
void * GbSave_GetBoxName(s32 arg0, s32 arg1, void *arg2);
s32 GbSave_WriteGen2BoxName(s32 port, s32 box, void *text);
void GbSave_ClearPortPakState(u8 port);
void GbSave_ClearPortCartridgeState(u8 port);
void GbSave_ResetPortState(u8 port);
s32 GbSave_ReadRtcTimeWithSavedOffset(u8 port, u16 *days, u8 *hours, u8 *minutes, u8 *seconds);
void GbSave_ReadClock(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
s32 GbSave_SetRelativeRtcTime(u8 port, u16 days, u8 hours, u8 minutes, u8 seconds);
void GbSave_WriteClock(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4);
s32 GbSave_TestGiftDecorationFlag(s32 arg0, u8 arg1);
void GbSave_MarkGiftDecorationReceived(s32 arg0, u8 arg1);
void GbSave_ClearGiftDecorationFlag(s32 arg0, u8 arg1);
u8 * GbSave_GetRoomDecorations(s32 index);
u8 GbSave_GetSavedMapX(s32 index);
u8 GbSave_GetSavedMapY(s32 index);
void GbSave_SetPlayerPosition(s32 arg0, u8 arg1, u8 arg2);
void GbSave_SetRoomMapBlock(s32 index, u8 entry, u8 value);
u8 * GbSave_GetRoomSpriteIds(s32 index);
void GbSave_SetMapObjectState(s32 index, u8 entry, u8 value);
u8 * GbSave_GetMapActor(s32 index, u8 entry);
u8 * GbSave_GetMapObject(s32 index, u8 entry);
u8 GbSave_GetRoomDecoration(s32 index, u8 category);
s32 GbSave_GetFirstUnownSeen(s32 arg0);
s32 GbSave_GetUnownDexEntry(s32 index, u8 entry);
s32 GbSave_FormatCarrierCartridge(s32 port);
s32 func_80060348(s32 arg0, s32 arg1);
s32 func_80060358(s32 arg0, s32 arg1);
s32 GbSave_GetCoins(s32 arg0);
s32 GbSave_SetCoins(s32 arg0, u16 arg1);
u8 * GbSave_GetEmptyText(u8 *arg0);
s32 func_800606E8(s32 arg0);
u8 func_800606F4(s32 arg0);
s32 GbSave_RepairCrystalEggTrainerNames(s32 port);
s32 GbSave_GetGen2HeaderFlag80(s32 index);


s32 GbSave_IsGen1Cartridge(s32 arg0);
s32 GbSave_IsGen1ChecksumValid(s32 arg0, Arg1_80057F58 arg1);
s32 GbSave_IsGsChecksumValid(s32 arg0, Arg1_80057F58 arg1);
s32 GbSave_IsCrystalChecksumValid(s32 arg0, Arg1_80057F58 arg1);
s32 GbSave_IdentifyFormat(s32 arg0);
s32 GbSave_ReadMainSave(s32 arg0);
s32 GbSave_ReadGiftDataAndSyncFlags(s32 index);
s32 GbSave_WriteMainSave(s32 arg0);
s32 GbSave_WriteMailAndGiftBlock(s32 arg0);
s32 GbSave_WriteGen1BoxBank(s32 arg0, s32 arg1);
void GbSave_ClearGen1Boxes(s32 arg0);
void GbSave_ClearGen2Boxes(s32 arg0);
void GbSave_ClassifySaveLocation(s32 arg0);
s8 GbSave_LoadMainSave(s32 port);
s32 GbSave_LoadBoxData(s32 arg0);
void GbSave_ResetPortCache(u8 port);
void GbSave_CollectGen1FeatureFlags(s32 port);
u8 GbSave_FlagEventMailItem(u8 arg0, u8 *arg1);
void GbSave_CollectGsFeatureFlags(s32 port);
void GbSave_CollectCrystalFeatureFlags(s32 port);
void GbSave_CollectFeatureFlags(s32 arg0);
u8 * GbSave_GetGen2BoxBuffer(s32 index, s32 box);
void GbSave_ImportName(u8 *arg0, const u8 *arg1, const u8 *arg2);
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
void GbSave_ReadMailboxMail(u8 *dest, s32 port, s32 entry);
void GbSave_ReadPartyMail(u8 *dest, s32 port, s32 entry);
s32 GbSave_IsRecordTypeAvailable(u8 port, u8 selector);
s32 GbSave_GetRecordCapacity(s32 selector);
s32 GbSave_GetGen1RecordCount(s32 arg0, s32 arg1, s32 arg2);
s32 GbSave_GetGsRecordCount(s32 selector, s32 port, s32 box);
s32 GbSave_GetCrystalRecordCount(s32 selector, s32 port, s32 box);
s32 GbSave_GetRecordCount(s32 arg0, s32 arg1, s32 arg2);
void GbSave_TruncateGen1RecordCount(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void GbSave_TruncateGsRecordCount(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void GbSave_TruncateCrystalRecordCount(s32 selector, s32 port, s32 box, s32 count);
void GbSave_IncrementGen1RecordCount(s32 arg0, s32 arg1, s32 arg2);
void GbSave_IncrementGsRecordCount(s32 arg0, s32 arg1, s32 arg2);
void GbSave_IncrementCrystalRecordCount(s32 selector, s32 port, s32 box);
s32 GbSave_CacheTrainerInfo(s32 arg0);
s32 GbSave_GetTrainerId(s32 arg0);
void GbSave_SetMysteryGiftItem(s32 arg0, u8 arg1);
void GbSave_MarkSpeciesInBitmap(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void GbSave_AddGen2BoxSpeciesToBitmap(u8 arg0, s32 arg1);
s32 GbSave_ReadRtcTime(u8 port, u16 *days, u8 *hours, u8 *minutes, u8 *seconds, u8 add_saved_time);
s32 GbSave_WriteRtcTime(u8 port, u16 days, u8 hours, u8 minutes, u8 seconds, u8 subtract_saved_time);
s32 GbSave_AccessGiftDecorationFlag(s32 arg0, u8 arg1, u8 arg2);
s32 GbSave_AccessEventFlag(s32 index, u16 flag, u8 mode);
s32 GbSave_TestEventFlag(s32 arg0, u16 arg1);
void GbSave_SetEventFlag(s32 arg0, u16 arg1);
void GbSave_ClearEventFlag(s32 arg0, u16 arg1);

#endif // _585D0_H_
