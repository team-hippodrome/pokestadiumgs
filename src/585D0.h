#ifndef _585D0_H_
#define _585D0_H_

#include "global.h"

#ifdef VERSION_US

typedef struct {
    u32 flags;
    u8 version;
    u8 state;
    u8 unk_06[66];
    u8 unk_48;
    u8 unk_49[7];
    u16 trainer_id;
    u8 trainer_name[12];
    u8 reserved_5E[2];
    u8 *save_data;
    u8 unk_64[12];
} GbSavePortView;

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

typedef struct { u8 *p; } Arg1_80057F58;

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

#endif


/* Function prototypes */
#ifdef VERSION_US
u16 func_800579D0(const u8* arg0);
void func_800579FC(void);
void func_800579FC_padding(void);
void func_800579FC_padding2(void);
void func_800579FC_padding3(void);
s32 func_80057A1C(s32 arg0);
s32 func_80057BCC(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_80057C74(s8 *arg0);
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
s32 func_80058FD0(s32 arg0);
s32 func_80059050(s32 arg0, s32 arg1);
s32 func_800590CC(s32 arg0);
s32 func_8005910C(s32 arg0);
s32 func_8005914C(s32 arg0);
s32 func_80059234(s32 arg0);
s32 func_80059274(s32 arg0);
s32 func_800592B0(s32 arg0);
s32 GbSave_WriteRequestedBuffers(s32 port, u8 flags);
void func_80059468(s32 arg0);
void func_80059670(s32 arg0);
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
#endif
void func_8005A8E4(void);
#ifdef VERSION_US
u8 func_8005A8EC(u8 arg0, u8 *arg1);
void GbSave_ReadAuxiliaryStatus(u8 port);
void func_8005AD58(s32 arg0);
void GbTower_StartPortSession(s32 arg0);
s32 func_8005AEA0(void);
void func_8005AFF4(s32 arg0);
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
void func_8005B848(u8 *arg0, s32 arg1, s32 arg2);
void func_8005B924(u8 *arg0, s32 arg1, s32 arg2);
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
void func_8005C52C(s32 arg0, s32 arg1);
void func_8005C584(s32 arg0, s32 arg1);
void func_8005C5CC(s32 arg0, s32 arg1);
void func_8005C614(s32 arg0, s32 arg1);
void func_8005C694(s32 arg0, s32 arg1);
void func_8005C6D8(s32 arg0, s32 arg1);
void func_8005C714(s32 arg0, s32 arg1);
void func_8005C750(s32 arg0, s32 arg1);
void func_8005C880(s32 arg0, s32 arg1, s32 arg2);
void func_8005C988(s32 arg0, s32 arg1, s32 arg2);
s32 func_8005CB38(s32 arg0, s32 arg1);
s32 GbSave_GetRecordSize(s32 selector);
void func_8005D2BC(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8005D610(s32 arg0, s32 arg1, s32 arg2);
s32 GbSave_ReadRecord(s32 selector, s32 port, s32 box, s32 slot, s32 output);
s32 GbSave_WriteRecord(s32 selector, s32 port, s32 box, s32 slot, s32 input);
s32 func_8005D8C0(void);
s32 GbSave_GetPortAvailability(s32 arg0);
void func_8005D9E0(s32 arg0, void *arg1);
void func_8005DAC8(s32 arg0, u16 arg1);
s32 func_8005DB84(s32 arg0);
s32 func_8005DC48(s32 arg0, s32 arg1);
s32 func_8005DD14(s32 arg0, void *arg1);
u8 func_8005DF98(s32 i);
u8 func_8005E03C(s32 arg0);
void func_8005E07C(s32 arg0, u8 arg1);
void func_8005E0BC(s32 arg0, u8 arg1, u16 arg2);
s32 GbSave_IsGiftTrainerUnrecorded(s32 index, u16 value);
void func_8005E1F0(u8 arg0, void *arg1);
void func_8005E278(u8 arg0, void *arg1);
void func_8005E2BC(u8 arg0, void *arg1);
s32 func_8005E304(s32 arg0, void *arg1);
void GbSave_BuildGen1SpeciesBitmap(s32 port);
void func_8005E5D8(s32 arg0);
void func_8005E648(s32 arg0);
void func_8005E6B8(s32 arg0);
s32 func_8005E728(s32 arg0, s32 arg1);
void GbSave_SetSeenOwnedBits(s32 port, s32 species, u16 dvs, s32 discovery_state);
s32 GbSave_CountBitmapBits(u8 *data, u8 count);
s32 func_8005ECA4(s32 arg0);
s32 func_8005ED78(s32 arg0);
s32 func_8005EE4C(s32 arg0);
void * func_8005EE88(s32 arg0, s32 arg1, void *arg2);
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
void func_8005F7E0(s32 arg0, u8 arg1);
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
s32 func_80060110(s32 arg0);
s32 GbSave_GetUnownDexEntry(s32 index, u8 entry);
s32 func_80060250(s32 port);
s32 func_80060348(s32 arg0, s32 arg1);
s32 func_80060358(s32 arg0, s32 arg1);
s32 func_80060368(s32 arg0);
s32 func_80060538(s32 arg0, u16 arg1);
u8 * func_800606D8(u8 *arg0);
s32 func_800606E8(s32 arg0);
u8 func_800606F4(s32 arg0);
s32 GbSave_RepairCrystalEggTrainerNames(s32 port);
s32 GbSave_GetGen2HeaderFlag80(s32 index);
#endif

#endif // _585D0_H_
