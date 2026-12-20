#include "global.h"
#include "585D0.h"
#include "3280.h"
#include "C180.h"
#include "4C2E0.h"
#include "517E0.h"
#include "65820.h"
#include "4CC20.h"
#include "641E0.h"
#include "pokemon.h"
#include "items.h"

extern s32 GbTower_CheckPakRemoved(s32, u8);


// func_8005D964 refreshes this identity and clears the two bytes at 0x5E.
// func_8005D9E0 copies the ID, decoded name area and cleared pair as 16 bytes.


u16 func_800579D0(const u8* arg0) {
    return (u16)((arg0[1] << 8) | arg0[0]);
}

void func_800579E8(u8 *arg0, u16 arg1)
{
  u16 new_var;
  arg0[0] = arg1 & 0xFFFF;
  arg0[1] = (new_var = arg1 >> 8);
}

/* Empty function; nothing calls or references it. */
void func_800579FC(void) {}
/* Empty filler function after func_800579FC; nothing calls or references it. */
void func_800579FC_padding(void) {}
/* Empty filler function after func_800579FC; nothing calls or references it. */
void func_800579FC_padding2(void) {}
/* Empty filler function after func_800579FC; nothing calls or references it. */
void func_800579FC_padding3(void) {}

extern u8 D_80128574[];
s32 func_80057A1C(s32 arg0) {
    u8 value = D_80128574[arg0 * 0x70];
    if ((value == 5) || (value == 6)) {
        return 1;
    }
    return 0;
}

extern u8 D_80128574[]; s32 func_80057A5C(s32 index) { return D_80128574[index * 112] == 7; }

u8 func_8005D92C(s32);
s32 func_80057A80(s32 arg0) {
    s32 v0 = func_8005D92C(arg0);
    if (v0 == 1 || v0 == 2 || v0 == 3 || v0 == 4) {
        return 1;
    }
    return 0;
}

extern s32 GbPak_ReadCommand(s32, u8 *, s32, s32);
s32 func_80057ACC(s32 port, u8 *data, s32 addr, u32 size) {
    u32 chunk;
    u8 *buf;

    while (size != 0) {
        chunk = (size < 0x400) ? size : 0x400;
        buf = D_80128750;
        if (GbPak_ReadCommand(port, D_80128750, addr, (chunk + 0x1F) & 0xFFE0) != 0) {
            if (!port) {} // FAKE
            return 0;
        }
        size -= chunk;
        addr += chunk;
        while (chunk-- > 0) {
            if (*data++ != *buf++) {
                return 0;
            }
        }
    }
    return 1;
}

s32 GbPak_WriteCommand(s32, s32, s32, s32);
s32 func_80057ACC(s32, u8 *, s32, u32);
s32 func_80057BCC(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 var_s0;

    var_s0 = 0;
loop_1:
    if ((GbPak_WriteCommand(arg0, arg1, arg2, arg3) == 0) && (func_80057ACC(arg0, arg1, arg2, arg3) != 0)) {
        return 1;
    }
    var_s0 += 1;
    if (var_s0 == 4) {
        return 0;
    }
    goto loop_1;
}

/* Returns 1 if the 11-byte Game Boy name at arg0 contains the 0x50 string terminator, else 0.
 * The save checks use it on the player name (Gen 1 0x2598, Gen 2 0x200B) to reject blank or corrupt saves.
 * Called by GbSave_IsGen1ChecksumValid, GbSave_IsGsChecksumValid and GbSave_IsCrystalChecksumValid. */
s32 GbSave_IsNameTerminated(s8 *arg0) {
    s32 i = 0;
    if (*arg0++ == 0x50) return 1;
    i += 1;
    if (*arg0++ == 0x50) return 1;
    i += 1;
    if (*arg0++ == 0x50) return 1;
    i = 3;
    while (i != 0xB) {
        i += 4;
        if (*arg0++ == 0x50) return 1;
        if (*arg0++ == 0x50) return 1;
        if (*arg0++ == 0x50) return 1;
        if (*arg0++ == 0x50) return 1;
    }
    return 0;
}

// Save-buffer handle passed by value to the format validators.

/* Validates a cached Red/Blue/Yellow main save (arg1 points at its SRAM 0x2580 copy): the player name must be
 * terminated and the bytes 0x2598-0x3523 (sMainData plus its complemented checksum) must sum to 0xFF.
 * Called by func_80057F58 for versions 1-4. */
s32 GbSave_IsGen1ChecksumValid(s32 arg0, Arg1_80057F58 arg1) {
    s32 result = 0;
    u32 sum = 0;
    u8 *start;
    u8 *last;
    u8 *p;
    u8 *e;

    start = arg1.p + 0x18;
    last = arg1.p + 0xFA3;
    p = start;
    e = last;
    if (GbSave_IsNameTerminated((s8 *)start) != 0) {
        if (p <= e) {
            do {
                sum += *p++;
            } while (p <= e);
        }
        result = (sum & 0xFF) == 0xFF;
    }
    return result;
}

/* Validates a cached Gold/Silver main save (arg1 points at its SRAM 0x2000 copy): the player name at 0x200B must be
 * terminated and the 16-bit sum of 0x2009-0x2D68 must equal the little-endian checksum at 0x2D69.
 * Called by func_80057F58 for versions 5 and 6. */
s32 GbSave_IsGsChecksumValid(s32 arg0, Arg1_80057F58 arg1) {
    s32 result = 0;
    u32 sum = 0;
    u8 *start;
    u8 *last;
    u8 *p;
    u8 *e;

    start = arg1.p + 9;
    last = arg1.p + 0xD68;
    p = start;
    e = last;
    if (GbSave_IsNameTerminated((s8 *)(arg1.p + 0xB)) != 0) {
        if (p <= e) {
            do {
                sum += *p++;
            } while (p <= e);
        }
        result = (u16)(sum & 0xFFFF) == func_800579D0(arg1.p + 0xD69);
    }
    return result;
}

/* Validates a cached Crystal main save (arg1 points at its SRAM 0x2000 copy): the player name at 0x200B must be
 * terminated and the 16-bit sum of 0x2009-0x2B82 must equal the little-endian checksum at 0x2D0D (pokecrystal sChecksum).
 * Called by func_80057F58 for version 7. */
s32 GbSave_IsCrystalChecksumValid(s32 arg0, Arg1_80057F58 arg1) {
    s32 result = 0;
    u32 sum = 0;
    u8 *start;
    u8 *last;
    u8 *p;
    u8 *e;

    start = arg1.p + 9;
    last = arg1.p + 0xB82;
    p = start;
    e = last;
    if (GbSave_IsNameTerminated((s8 *)(arg1.p + 0xB)) != 0) {
        if (p <= e) {
            do {
                sum += *p++;
            } while (p <= e);
        }
        result = (u16)(sum & 0xFFFF) == func_800579D0(arg1.p + 0xD0D);
    }
    return result;
}

extern s32 GbSave_IsGen1ChecksumValid(s32, Arg1_80057F58);
extern s32 GbSave_IsGsChecksumValid(s32, Arg1_80057F58);
extern s32 GbSave_IsCrystalChecksumValid(s32, Arg1_80057F58);
s32 func_80057F58(s32 arg0, Arg1_80057F58 arg1) {
    s32 result = 0;
    switch (func_8005D92C(arg0)) {
    case 1:
    case 2:
    case 3:
    case 4:
        result = GbSave_IsGen1ChecksumValid(arg0, arg1);
        break;
    case 5:
    case 6:
        result = GbSave_IsGsChecksumValid(arg0, arg1);
        break;
    case 7:
        result = GbSave_IsCrystalChecksumValid(arg0, arg1);
        break;
    }
    return result;
}

void GbSave_ComputeChecksum(u8 *start, u8 *end) {
    s32 sum = 0;

    while (start < end) {
        sum += *start++;
    }
    *end = 0xFF - (sum & 0xFF);
}

void GbSave_ComputeChecksumRange(u8 *arg0, u8 *arg1, u8 *arg2) {
    s32 sum;
    sum = 0;
    if (arg0 <= arg1) {
        do {
            sum += *arg0++;
        } while (arg0 <= arg1);
    }
    func_800579E8(arg2, sum);
}

extern s32 func_80057294(u8, OSGbpakId *, u8 *);
s32 GbSave_IdentifyFormat(s32 arg0) {
    OSGbpakId id;
    u8 status;
    s32 result = 0;
    if (func_80057294(arg0 & 0xFF, &id, &status) == 0 && id.company_code == 0x3031 && id.country_code != 0) {
        id.game_title[7] = 0;
        if (HAL_Strcmp(id.game_title, (const s8 *)"POKEMON") == 0) {
            if (HAL_Strcmp(id.game_title + 8, (const s8 *)"RED") == 0) result = 1;
            else if (HAL_Strcmp(id.game_title + 8, (const s8 *)"GREEN") == 0) result = 2;
            else if (HAL_Strcmp(id.game_title + 8, (const s8 *)"BLUE") == 0) result = 3;
            else {
                id.game_title[9] = 0;
                if (HAL_Strcmp(id.game_title + 8, (const s8 *)"Y") == 0) result = 4;
                else if (HAL_Strcmp(id.game_title + 8, (const s8 *)"G") == 0) result = 5;
                else if (HAL_Strcmp(id.game_title + 8, (const s8 *)"S") == 0) result = 6;
            }
        } else if (HAL_Strcmp(id.game_title, (const s8 *)"PM_CRYS") == 0) result = 7;
    }
    return result;
}

extern s32 GbPak_ReadCommand(s32, u8 *, s32, s32);
s32 func_8005818C(s32 index) {
    u8 *rec;
    s32 result;
    Arg1_80057F58 data;
    s32 i;

    rec = &D_80128570[index * 112];
    data = *(Arg1_80057F58 *)(rec + 0x60);
    result = 0;
    if (GbPak_ReadCommand(index, data.p, 0x2580, 0xFC0) == 0) {
        for (i = 0; i < 3; i++) {
            result = func_80057F58(index, data);
            if (result != 0) {
                if (*(u32 *)rec & 0x80000000) {
                    *(u16 *)(rec + 6) = data.p[0xFA3];
                    *(u32 *)rec &= 0x7FFFFFFF;
                } else {
                    result = data.p[0xFA3] == *(u16 *)(rec + 6);
                }
                return result;
            }
        }
    }
    return result;
}

extern void _bcopy(const void *, void *, s32);
extern s32 GbPak_ReadCommand(s32, u8 *, s32, s32);
s32 GbSave_ReadGoldSilverMainSave(s32 port) {
    s32 result = 0;
    s32 attempt;
    Arg1_80057F58 data;
    u8 backup_primary[0xBA0];
    u8 backup_secondary[0x1C0];
    u8 backup_metadata[0x60];
    data = *(Arg1_80057F58 *)&D_80128570[port * 112 + 0x60];
    for (attempt = 0; attempt != 3; attempt++) {
        if (GbPak_ReadCommand(port, data.p, 0x2000, 0xD80) == 0) {
            result = func_80057F58(port, data);
            if (result != 0) {
                if (*(u32 *)&D_80128570[port * 112] & 0x80000000) {
                    *(u16 *)&D_80128570[port * 112 + 6] = func_800579D0(data.p + 0xD69);
                    *(u32 *)&D_80128570[port * 112] &= 0x7FFFFFFF;
                } else {
                    result = *(u16 *)&D_80128570[port * 112 + 6] == func_800579D0(data.p + 0xD69);
                }
                return result;
            }
            if (GbPak_ReadCommand(port, backup_primary, 0xC60, 0xBA0) == 0 &&
                GbPak_ReadCommand(port, backup_secondary, 0x3D80, 0x1C0) == 0 &&
                GbPak_ReadCommand(port, backup_metadata, 0x7E20, 0x60) == 0) {
                _bcopy(backup_primary + 0xB, data.p + 0x3D9, 0x47D);
                *(GbSaveBackupBlock4DF *)(data.p + 0x88A) = *(GbSaveBackupBlock4DF *)(backup_primary + 0x488);
                _bcopy(backup_primary + 0x967, data.p + 9, 0x226);
                _bcopy(backup_secondary + 0x16, data.p + 0x22F, 0x1AA);
                *(GbSaveBackupHeader8 *)data.p = *(GbSaveBackupHeader8 *)(backup_metadata + 0x10);
                data.p[8] = backup_metadata[0x18];
                *(GbSaveBackupBlock34 *)(data.p + 0x856) = *(GbSaveBackupBlock34 *)(backup_metadata + 0x19);
                _bcopy(backup_metadata + 0x4D, data.p + 0xD69, 2);
                data.p[0xD6B] = backup_metadata[0x4F];
                result = func_80057F58(port, data);
                if (result != 0) {
                    if (*(u32 *)&D_80128570[port * 112] & 0x80000000) {
                        *(u16 *)&D_80128570[port * 112 + 6] = func_800579D0(data.p + 0xD69);
                        *(u32 *)&D_80128570[port * 112] &= 0x7FFFFFFF;
                    } else {
                        result = *(u16 *)&D_80128570[port * 112 + 6] == func_800579D0(data.p + 0xD69);
                    }
                    return result;
                }
            }
        }
    }
    return result;
}

extern s32 GbPak_ReadCommand(s32, u8 *, s32, s32);
s32 GbSave_ReadCrystalMainSave(s32 port) {
    s32 result = 0;
    s32 i;
    Arg1_80057F58 data;
    data = *(Arg1_80057F58 *)&D_80128570[port * 112 + 96];
    for (i = 0; i != 3; i++) {
        if (GbPak_ReadCommand(port, data.p, 0x2000, 0xD20) == 0) {
            result = func_80057F58(port, data);
            if (result != 0) {
                if (*(u32 *)&D_80128570[port * 112] & 0x80000000) {
                    *(u16 *)&D_80128570[port * 112 + 6] = func_800579D0(data.p + 0xD0D);
                    *(u32 *)&D_80128570[port * 112] &= 0x7FFFFFFF;
                } else {
                    result = *(u16 *)&D_80128570[port * 112 + 6] == func_800579D0(data.p + 0xD0D);
                }
                return result;
            }
            if (GbPak_ReadCommand(port, data.p, 0x1200, 0xD20) == 0) {
                result = func_80057F58(port, data);
                if (result != 0) {
                    if (*(u32 *)&D_80128570[port * 112] & 0x80000000) {
                        *(u16 *)&D_80128570[port * 112 + 6] = func_800579D0(data.p + 0xD0D);
                        *(u32 *)&D_80128570[port * 112] &= 0x7FFFFFFF;
                    } else {
                        result = *(u16 *)&D_80128570[port * 112 + 6] == func_800579D0(data.p + 0xD0D);
                    }
                    return result;
                }
            }
        }
    }
    return result;
}

s32 func_800587BC(s32 arg0)
{
    s32 result = 0;
    switch (func_8005D92C(arg0)) {
    case 1:
    case 2:
    case 3:
    case 4:
        result = func_8005818C(arg0);
        break;
    case 5:
    case 6:
        result = GbSave_ReadGoldSilverMainSave(arg0);
        break;
    case 7:
        result = GbSave_ReadCrystalMainSave(arg0);
        if (result != 0) {
            GbSave_RepairCrystalEggTrainerNames(arg0);
        }
        break;
    }
    return result;
}

s32 func_80058850(u8 arg0) {
    return (arg0 < 0x29) ? ((arg0 + 0x2A4) & 0xFFFF) : ((arg0 + 0x2A7) & 0xFFFF);
}

extern s32 GbPak_ReadCommand(s32, u8 *, s32, s32);
extern void func_8005F9CC(s32 arg0, u16 arg1);
s32 GbSave_ReadGiftDataAndSyncFlags(s32 index) {
    s32 result;
    u8 *buffer = ((unk_D_801285D0 *)D_801285D8)[index].unk_00;
    s32 i;

    result = GbPak_ReadCommand(index, buffer, 0x600, 0x640) == 0;
    if (result) {
        for (i = 1; i != 43; i++) {
            if (func_8005F790(index, (u8)i)) {
                func_8005F9CC(index, func_80058850((u8)i));
            }
        }
    }
    return result;
}

s32 GbSave_WriteGen1SaveBlock(s32 index) {
    Arg1_80057F58 data;

    data = ((GbSavePortView *)D_80128570)[index].save_data;
    GbSave_ComputeChecksum(data.p + 0x18, data.p + 0xFA3);
    *(u16 *)(&D_80128570[index * 112] + 6) = data.p[0xFA3];
    return func_80057BCC(index, (s32)data.p, 0x2580, 0xFC0);
}

extern s32 GbPak_ReadCommand(s32, u8 *, s32, s32);
s32 GbSave_WriteGoldSilverMainSave(s32 port) {
    Arg1_80057F58 data;
    u8 backup_primary[0xBA0];
    u8 backup_secondary[0x1C0];
    u8 backup_metadata[0x60];
    data = *(Arg1_80057F58 *)&D_80128570[port * 112 + 0x60];
    GbSave_ComputeChecksumRange(data.p + 9, data.p + 0xD68, data.p + 0xD69);
    *(u16 *)&D_80128570[port * 112 + 6] = func_800579D0(data.p + 0xD69);
    if (func_80057BCC(port, (s32)data.p, 0x2000, 0xD80) != 0) {
        if (GbPak_ReadCommand(port, backup_primary, 0xC60, 0x20) != 0) return 0;
        if (GbPak_ReadCommand(port, backup_primary + 0xB80, 0x17E0, 0x20) != 0) return 0;
        _bcopy(data.p + 0x3D9, backup_primary + 0xB, 0x47D);
        *(GbSaveBackupBlock4DF *)(backup_primary + 0x488) = *(GbSaveBackupBlock4DF *)(data.p + 0x88A);
        _bcopy(data.p + 9, backup_primary + 0x967, 0x226);
        if (GbPak_ReadCommand(port, backup_secondary, 0x3D80, 0x20) != 0) return 0;
        _bcopy(data.p + 0x22F, backup_secondary + 0x16, 0x1AA);
        if (GbPak_ReadCommand(port, backup_metadata, 0x7E20, 0x20) != 0) return 0;
        *(GbSaveBackupHeader8 *)(backup_metadata + 0x10) = *(GbSaveBackupHeader8 *)data.p;
        backup_metadata[0x18] = data.p[8];
        *(GbSaveBackupBlock34 *)(backup_metadata + 0x19) = *(GbSaveBackupBlock34 *)(data.p + 0x856);
        _bcopy(data.p + 0xD69, backup_metadata + 0x4D, 2);
        backup_metadata[0x4F] = data.p[0xD6B];
        if (func_80057BCC(port, (s32)backup_primary, 0xC60, 0xBA0) != 0 &&
            func_80057BCC(port, (s32)backup_secondary, 0x3D80, 0x1C0) != 0 &&
            func_80057BCC(port, (s32)backup_metadata, 0x7E20, 0x60) != 0) return 1;
    }
    return 0;
}

s32 func_80058C6C(s32 index) {
    Arg1_80057F58 data;

    data = ((GbSavePortView *)D_80128570)[index].save_data;
    GbSave_ComputeChecksumRange(data.p + 9, data.p + 0xB82, data.p + 0xD0D);
    *(u16 *)(&D_80128570[index * 112] + 6) = func_800579D0(data.p + 0xD0D);
    if (func_80057BCC(index, (s32)data.p, 0x2000, 0xD20) != 0 &&
        func_80057BCC(index, (s32)data.p, 0x1200, 0xD20) != 0) {
        return 1;
    }
    return 0;
}

s32 func_80058D18(s32 arg0)
{
    s32 result = 0;
    switch (func_8005D92C(arg0)) {
    case 1:
    case 2:
    case 3:
    case 4:
        result = GbSave_WriteGen1SaveBlock(arg0);
        break;
    case 5:
    case 6:
        result = GbSave_WriteGoldSilverMainSave(arg0);
        break;
    case 7:
        result = func_80058C6C(arg0);
        break;
    }
    return result;
}

s32 func_80058D98(s32 arg0) {
    return func_80057BCC(arg0, (s32)((unk_D_801285D0 *)D_801285D8)[arg0].unk_00, 0x600, 0x640);
}
/* Empty filler function after func_80058D98; nothing calls or references it. */
void func_80058D98_padding(void) {}
/* Empty filler function after func_80058D98; nothing calls or references it. */
void func_80058D98_padding2(void) {}

s32 func_80058DE4(s32 arg0)
{
    Arg1_80057F58 data;
    s64 padding; // FAKE: pads the frame; never accessed

    data = ((GbSavePortView *)D_80128570)[arg0].save_data;
    GbSave_ComputeChecksum(data.p + 0x18, data.p + 0xFA3);
    data.p[0xFA3] ^= 0xFF;
    return func_80057BCC(arg0, (s32)(data.p + 0xFA0), 0x3520, 0x20);
}

s32 func_80058E60(s32 arg0) {
    Arg1_80057F58 data;
    s32 result;
    s64 padding; // FAKE: grows the frame from 0x28 to 0x30 bytes; never accessed

    data = ((GbSavePortView *)D_80128570)[arg0].save_data;
    GbSave_ComputeChecksumRange(data.p + 9, data.p + 0xD68, data.p + 0xD69);
    *(u16 *)(data.p + 0xD69) ^= 0xFFFF;
    result = func_80057BCC(arg0, (s32)(data.p + 0xD00), 0x2D00, 0x20);
    result &= func_80057BCC(arg0, (s32)(data.p + 0xD00), 0x7F00, 0x20);
    return result;
}

s32 func_80058F18(s32 arg0) {
    Arg1_80057F58 data;
    s32 result;
    s64 padding; // FAKE: pads the frame; never accessed

    data = ((GbSavePortView *)D_80128570)[arg0].save_data;
    GbSave_ComputeChecksumRange(data.p + 9, data.p + 0xB82, data.p + 0xD0D);
    *(u16 *)(data.p + 0xD0D) ^= 0xFFFF;
    result = func_80057BCC(arg0, (s32)(data.p + 0xD00), 0x2D00, 0x20);
    result &= func_80057BCC(arg0, (s32)(data.p + 0xD00), 0x7F00, 0x20);
    return result;
}

/* Recomputes the main-save checksum of the cached save in port arg0 and writes only the checksum block back to the
 * cartridge (Gen 1: 0x3520; Gen 2: 0x2D00 and its 0x7F00 copy). Returns 1 on success.
 * Called by func_88506B2C in the Trade Machine (//@src/fragments/trade_machine/fragment34_1C3FA0.c) after a trade. */
s32 GbSave_RewriteChecksum(s32 arg0) {
    s32 result = 0;
    switch (func_8005D92C(arg0)) {
    case 1:
    case 2:
    case 3:
    case 4:
        result = func_80058DE4(arg0);
        break;
    case 5:
    case 6:
        result = func_80058E60(arg0);
        break;
    case 7:
        result = func_80058F18(arg0);
        break;
    }
    return result;
}

extern s32 GbPak_ReadCommand(s32, u8 *, s32, s32);
extern s32 GbSave_WriteGen1BoxBank(s32, s32);
s32 func_80059050(s32 arg0, s32 arg1) {
    s32 base = (s32)((unk_D_801285D0 *)D_801285D4)[arg0].unk_00;
    s32 size = (arg1 == 0) ? 0x4000 : 0x6000;
    return GbPak_ReadCommand(arg0, base + arg1 * 0x1A60, size, 0x1A60) == 0;
}

/* Reads both Red/Blue/Yellow PC box banks (SRAM 0x4000 and 0x6000, 0x1A60 bytes each) into the port's box buffer.
 * Returns 1 only if both reads succeed. Called by GbSave_ReadBoxBanks. */
s32 GbSave_ReadGen1BoxBanks(s32 arg0) {
    if (func_80059050(arg0, 0) != 0) {
        return func_80059050(arg0, 1);
    }
    return 0;
}

extern s32 GbSave_ReadRtcTime(u8, u16 *, u8 *, u8 *, u8 *, u8);
extern s32 GbPak_ReadCommand();
s32 func_8005910C(s32 arg0) {
    return GbPak_ReadCommand(arg0, ((unk_D_801285D0 *)D_801285D4)[arg0].unk_00, 0x4000, 0x3E40) == 0;
}

/* Reads the PC box banks of the cartridge in port arg0, picking the Gen 1 (GbSave_ReadGen1BoxBanks) or Gen 2
 * (func_8005910C) layout from the detected version. Called by func_80059DD0. */
s32 GbSave_ReadBoxBanks(s32 arg0) {
    s32 result;
    result = 0x0;
    switch ((u16)func_8005D92C(arg0)) {
    case 1:
    case 2:
    case 3:
    case 4:
        result = GbSave_ReadGen1BoxBanks(arg0);
        break;
    case 5:
    case 6:
    case 7:
        result = func_8005910C(arg0);
        break;
    }
    return result;
}

/* Writes Red/Blue/Yellow box bank arg1 (0: SRAM 0x4000, 1: 0x6000; 0x1A60 bytes) from the port's box buffer to the
 * cartridge, retrying through func_80057BCC. Called by GbSave_WriteGen1BoxBanks. */
s32 GbSave_WriteGen1BoxBank(s32 arg0, s32 arg1) {
    s32 base = (s32)((unk_D_801285D0 *)D_801285D4)[arg0].unk_00;
    s32 size = (arg1 == 0) ? 0x4000 : 0x6000;
    return func_80057BCC(arg0, base + arg1 * 0x1A60, size, 0x1A60);
}

/* Writes both Red/Blue/Yellow PC box banks back to the cartridge; returns 1 only if both writes succeed.
 * Called by func_800592B0. */
s32 GbSave_WriteGen1BoxBanks(s32 arg0) {
    if (GbSave_WriteGen1BoxBank(arg0, 0) != 0) {
        return GbSave_WriteGen1BoxBank(arg0, 1);
    }
    return 0;
}

/* Writes the Gold/Silver/Crystal PC box buffer (0x3E40 bytes, boxes 1-14) back to SRAM 0x4000 on the cartridge.
 * Called by func_800592B0. */
s32 GbSave_WriteGen2BoxBanks(s32 arg0) {
    func_80057BCC(arg0, (s32)((unk_D_801285D0 *)D_801285D4)[arg0].unk_00, 0x4000, 0x3E40);
}

s32 func_800592B0(s32 arg0) {
    s32 result;
    result = 0x0;
    switch ((u16)func_8005D92C(arg0)) {
    case 1:
    case 2:
    case 3:
    case 4:
        result = GbSave_WriteGen1BoxBanks(arg0);
        break;
    case 5:
    case 6:
    case 7:
        result = GbSave_WriteGen2BoxBanks(arg0);
        break;
    }
    return result;
}

extern s32 func_8005D964(s32);
extern s32 func_8005CF20(s32, s32, s32);
extern s32 func_80058D98(s32);
extern s32 GbPak_ValidateAndRefresh(s32, u8 *, u8 *);
extern s32 GbTower_CheckPakRemoved(s32, u8);
extern s32 func_80058D18(s32 arg0);
s32 GbSave_WriteRequestedBuffers(s32 port, u8 flags) {
    u8 status;
    s32 result = 1;
    s32 touched = 0;
    if (GbPak_ValidateAndRefresh(port, &status, D_80128570 + port * 112 + 40) == 0) {
        Game_ShutdownAndLoadFragment(port, 2);
    }
    if ((flags & 2) && (*(u32 *)(D_80128570 + port * 112) & 2)) {
        result &= func_80058D98(port);
        touched = 1;
    }
    if ((flags & 1) && (*(u32 *)(D_80128570 + port * 112) & 1)) {
        result &= func_80058D18(port), touched = 1;
        if (result != 0) {
            func_8005D964(port);
            (D_80128570 + port * 112)[72] = func_8005CF20(32, port, 0);
        }
    }
    if ((flags & 4) && (*(u32 *)(D_80128570 + port * 112) & 4)) {
        result &= func_800592B0(port), touched = 1;
    }
    result &= GbTower_CheckPakRemoved(port, status);
    return result & touched;
}

void func_80059468(s32 arg0) {
    GbSave_WriteRequestedBuffers(arg0, 4);
}

void func_80059488(s32 arg0)
{
    s32 i;
    struct Buffer { u8 *data; } buffer;

    buffer = *(struct Buffer *)&((GbSavePortView *)D_80128570)[arg0].unk_64;
    HAL_Memset(buffer.data, 0xFF, 0x34C0);
    for (i = 0; i < 6; i++) {
        buffer.data[i * 0x462] = 0;
        buffer.data[i * 0x462 + 0x1A60] = 0;
    }
}

void func_80059578(s32 arg0)
{
    s32 i;
    Batch59578Buffer buffer;

    buffer = *(Batch59578Buffer *)&((GbSavePortView *)D_80128570)[arg0].unk_64;
    HAL_Memset(buffer.data, 0xFF, 0x3E40);
    for (i = 0; i < 7; i++) {
        buffer.data[i * 0x450] = 0;
        buffer.data[i * 0x450 + 0x2000] = 0;
    }
}

extern void func_80059488(s32 arg0);
extern void func_80059578(s32 arg0);
/* Resets the port's cached PC boxes to empty (0xFF fill with each box count set to 0), using the Gen 1
 * (func_80059488) or Gen 2 (func_80059578) layout. Called by func_80059DD0. */
void GbSave_ClearBoxBuffers(s32 arg0) {
    switch (func_8005D92C(arg0)) {
        case 1: case 2: case 3: case 4:
            func_80059488(arg0);
            break;
        case 5: case 6: case 7:
            func_80059578(arg0);
            break;
    }
}

void func_800596D0(s32 arg0, u32 arg1) {
    GbSavePortView *record;
    s32 index;
    if (arg1 >= 0x44415430U && arg1 < 0x44415434U) {
        index = arg1 - 0x44415430U;
        record = &((GbSavePortView *)D_80128570)[index];
        record->flags &= 0xDFFFFFFE;
        record->save_data.p = NULL;
        return;
    }
    if (arg1 >= 0x424F5830U && arg1 < 0x424F5834U) {
        index = arg1 - 0x424F5830U;
        record = &((GbSavePortView *)D_80128570)[index];
        record->flags &= 0xBFFFFFFB;
        record->unk_64 = NULL;
        return;
    }
    if (arg1 >= 0x44543230U && arg1 < 0x44543234U) {
        index = arg1 - 0x44543230U;
        record = &((GbSavePortView *)D_80128570)[index];
        record->flags &= 0xDFFFFFFD;
        record->unk_68 = NULL;
        return;
    }
    if (arg1 >= 0x50545030U && arg1 < 0x50545034U) {
        index = arg1 - 0x50545030U;
        record = &((GbSavePortView *)D_80128570)[index];
        record->flags &= 0xDFFFFFF7;
        record->unk_6C = NULL;
        return;
    }
    if (arg1 >= 0x444C4430U && arg1 < 0x444C4434U) {
        index = arg1 - 0x444C4430U;
        record = &((GbSavePortView *)D_80128570)[index];
        record->flags &= 0xDFFFFFEF;
        D_80128730[index] = 0;
    }
}


void func_8005989C(s32 arg0) {
    s32 i;
    s32 a;
    s32 b;
    Arg1_80057F58 data = *(Arg1_80057F58 *)&D_80128570[arg0 * 112 + 0x60];

    *(u32 *)&D_80128570[arg0 * 112] &= ~0x100;
    switch (func_8005D92C(arg0)) {
    case 1:
    case 2:
    case 3:
    case 4:
        b = data.p[0x8A];
        for (i = 0; i < 12; i++) {
            if (b == D_800972E0[i]) {
                *(u32 *)&D_80128570[arg0 * 112] |= 0x100;
                break;
            }
        }
        break;
    case 5:
    case 6:
        b = data.p[0x869];
        a = data.p[0x868];
        if (a == D_8009734C[0] && b == D_8009734C[1]) {
            *(u32 *)&D_80128570[arg0 * 112] |= 0x10000;
        } else if (a == D_80097350[0] && b == D_80097350[1]) {
            *(u32 *)&D_80128570[arg0 * 112] |= 0x20100;
        } else {
            for (i = 0; i < 23; i++) {
                if (a == D_800972EC[i][0] && b == D_800972EC[i][1]) {
                    *(u32 *)&D_80128570[arg0 * 112] |= 0x100;
                    break;
                }
            }
        }
        break;
    case 7:
        b = data.p[0x844];
        a = data.p[0x843];
        if (a == D_8009734C[0] && b == D_8009734C[1]) {
            *(u32 *)&D_80128570[arg0 * 112] |= 0x10000;
        } else if (a == D_80097350[0] && b == D_80097350[1]) {
            *(u32 *)&D_80128570[arg0 * 112] |= 0x20100;
        } else {
            for (i = 0; i < 24; i++) {
                if (a == D_8009731C[i][0] && b == D_8009731C[i][1]) {
                    *(u32 *)&D_80128570[arg0 * 112] |= 0x100;
                    break;
                }
            }
        }
        break;
    }
}

extern u8 D_80128570[]; s32 func_80059AE0(s32 index) { return (((GbSavePortView *)D_80128570)[index].flags & 0x10000) != 0; }

extern s32 func_800587BC(s32 arg0);
extern u8 func_8005D92C(s32 index);
s8 GbSave_LoadMainSave(s32 port) {
    s32 result = 0;
    if (((GbSavePortView *)D_80128570)[port].flags & 1) {
        return 0;
    }
    switch ((u32)func_8005D92C(port)) {
    case 1:
    case 2:
    case 3:
    case 4:
        ((GbSavePortView *)D_80128570)[port].save_data.p = (u8 *)main_pool_alloc_with_func(4032, 0, port + 0x44415430, func_800596D0);
        break;
    case 5:
    case 6:
        ((GbSavePortView *)D_80128570)[port].save_data.p = (u8 *)main_pool_alloc_with_func(3456, 0, port + 0x44415430, func_800596D0);
        break;
    case 7:
        ((GbSavePortView *)D_80128570)[port].save_data.p = (u8 *)main_pool_alloc_with_func(3360, 0, port + 0x44415430, func_800596D0);
        break;
    }
    if (((GbSavePortView *)D_80128570)[port].save_data.p != NULL) {
        ((GbSavePortView *)D_80128570)[port].flags |= 1;
        result = func_800587BC(port);
        if (result == 0) {
            main_pool_try_free(((GbSavePortView *)D_80128570)[port].save_data.p);
        }
    }
    if (result != 0) {
        switch ((u32)func_8005D92C(port)) {
        case 5:
        case 6:
            if (((GbSavePortView *)D_80128570)[port].save_data.p[8] == 99 && ((GbSavePortView *)D_80128570)[port].save_data.p[3435] == 127) {
                break;
            }
            return 5;
        case 7:
            if (((GbSavePortView *)D_80128570)[port].save_data.p[8] == 99 && ((GbSavePortView *)D_80128570)[port].save_data.p[3343] == 127) {
                break;
            }
            return 5;
        }
        return 0;
    }
    return 3;
}

extern s32 GbSave_ReadGiftDataAndSyncFlags(s32);
s32 func_80059D00(s32 arg0) {
    s32 result = 0;
    if ((((GbSavePortView *)D_80128570)[arg0].flags & 2) != 0) return 1;
    ((GbSavePortView *)D_80128570)[arg0].unk_68 = (u8 *)main_pool_alloc_with_func(0x640, 0, arg0 + 0x44543230, (s32)func_800596D0);
    if (((GbSavePortView *)D_80128570)[arg0].unk_68 != NULL) {
        ((GbSavePortView *)D_80128570)[arg0].flags |= 2;
        result = GbSave_ReadGiftDataAndSyncFlags(arg0);
        if (result == 0) main_pool_try_free(((GbSavePortView *)D_80128570)[arg0].unk_68);
    }
    return result;
}
/* Empty filler function after func_80059D00; nothing calls or references it. */
void func_80059D00_padding(void) {}
/* Empty filler function after func_80059D00; nothing calls or references it. */
void func_80059D00_padding2(void) {}

extern s32 func_80057A80(s32 arg0);
s32 func_80059DD0(s32 arg0)
{
    u8 pad[8];
    s32 result;
    s32 flags;
    GbSavePortView *p;

    p = &((GbSavePortView *)D_80128570)[arg0];
    flags = p->flags;
    result = 0;
    if (!(flags & 1)) {
        return 0;
    }
    if (flags & 4) {
        return 1;
    }
    if (func_80057A80(arg0) != 0) {
        p->unk_64 = (u8 *)main_pool_alloc_with_func(0x34C0, 0, arg0 + 0x424F5830, func_800596D0);
    } else {
        p->unk_64 = (u8 *)main_pool_alloc_with_func(0x3E40, 0, arg0 + 0x424F5830, func_800596D0);
    }
    if (p->unk_64 != NULL) {
        p->flags |= 4;
        if (func_8005DB84(arg0) > 0) {
            result = GbSave_ReadBoxBanks(arg0);
            if (result == 0) {
                main_pool_try_free(p->unk_64);
            }
        } else {
            GbSave_SetGen1BoxesInitialized(arg0);
            GbSave_ClearBoxBuffers(arg0);
            result = 1;
        }
    }
    return result;
}

extern s8 GbSave_LoadMainSave(s32);
extern s32 GbPak_ValidateAndRefresh(s32, u8 *, u8 *);
extern s32 GbTower_CheckPakRemoved(s32, u8);
extern s32 func_80057A80(s32 arg0);
extern s32 func_80059DD0(s32 arg0);
s32 GbSave_LoadRequestedBuffers(s32 port, u8 flags) {
    u8 status;
    s32 result = 0;
    if ((D_80128748 & (1 << port)) && (D_80128570 + port * 112)[5] == 0) {
        result = GbPak_ValidateAndRefresh(port, &status, D_80128570 + port * 112 + 40);
        if (result == 0) {
            Game_ShutdownAndLoadFragment(port, 2);
        }
        if (flags & 1) {
            result &= !GbSave_LoadMainSave(port);
        }
        if (flags & 4) {
            result &= func_80059DD0(port);
        }
        if (func_80057A80(port) == 0 && (flags & 2)) {
            result &= func_80059D00(port);
        }
        if (GbTower_CheckPakRemoved(port, status) == 0) {
            Game_ShutdownAndLoadFragment(port, 2);
        }
    }
    return result;
}

s32 func_8005A014(s32 arg0) {
    return GbSave_LoadRequestedBuffers(arg0, 1);
}

void func_8005A034(s32 arg0) {
    GbSave_LoadRequestedBuffers(arg0, 2);
}

void func_8005A054(s32 arg0) {
    GbSave_LoadRequestedBuffers(arg0, 5);
}

void func_8005A074(s32 arg0) {
    GbSave_LoadRequestedBuffers(arg0, 8);
}

void func_8005A094(s32 arg0) {
    GbSave_LoadRequestedBuffers(arg0, 16);
}

s32 func_8005A0B4(s32 arg0) {
    s32 result = GbSave_LoadRequestedBuffers(arg0, 5);
    if (result != 0) {
        func_8005E6B8(arg0);
    }
    return result;
}

s32 func_8005A0F4(s32 arg0) {
    s32 result = GbSave_LoadRequestedBuffers(arg0, 7);
    if (result != 0) {
        func_8005E6B8(arg0);
    }
    return result;
}

s32 func_8005A134(s32 arg0) {
    s32 result = GbSave_LoadRequestedBuffers(arg0, 0xFF);
    if (result != 0) {
        func_8005E6B8(arg0);
    }
    return result;
}

extern void GbSave_ResetPortCache(u8);
extern void _bzero(s32, s32);
void GbSave_ResetPortCache(u8 port) {
    GbSavePortView *record;
    s64 *identity;

    record = &((GbSavePortView *)D_80128570)[port];
    identity = (s64 *)((u8 *)record + 80);
    record->flags = 0x80000000;
    record->save_data.p = NULL;
    record->unk_64 = NULL;
    record->unk_68 = NULL;
    record->unk_6C = NULL;
    record->state = 1;
    record->version = 0;
    record->unk_48 = 0;
    identity[0] = 0;
    identity[1] = 0;
    D_80128730[port] = 0;
    D_80128740[port] = 0;
    D_80128744[port] = 0;
    _bzero((s32)((u8 *)record + 73), 7);
}

extern s32 GbPak_IsCartOff(s32);
extern s32 GbPak_IsCartOn(s32);
extern s32 func_80056F7C(s32);
extern s32 GbTower_VerifyPakStillInserted(s32, u8 *);
extern s32 GbSave_IdentifyFormat(s32 arg0);
s32 GbTower_PollPortState(s32 arg0) {
    s32 result = 0;
    u8 *status = D_80097374 + arg0;
    switch (*status) {
    case 0:
        GbTower_CheckPakRemoved(arg0, 0);
        *status += 1;
    case 1:
        if (GbPak_IsCartOff(arg0) != 0) {
            *status += 1;
        }
        break;
    case 2:
        if (GbPak_IsCartOn(arg0) != 0) {
            *status += 1;
        }
        result = 1;
        break;
    case 3:
        if (func_80056F7C(arg0) != 0) {
            result = 3;
            if (GbSave_IdentifyFormat(arg0) == *(u8 *)(D_80128570 + arg0 * 0x70 + 4)) {
                if (GbTower_VerifyPakStillInserted(arg0, D_80128570 + arg0 * 0x70 + 0x28) != 0) {
                    result = 2;
                }
            }
        }
        *status = 0;
        break;
    }
    return result;
}

extern s32 GbPak_InitializeCartridge(s32);
extern s32 GbSave_IdentifyFormat(s32);
extern s32 GbTower_VerifyPakStillInserted(s32, u8 *);
extern s32 GbTower_CheckPakRemoved(s32, u8);
extern void func_80057970(u8);
extern void GbSave_ResetPortCache(u8);
s32 GbTower_ValidatePortCartridge(s32 port) {
    s32 format;
    s32 result = 0;
    if ((1 << port) & D_80128748) {
        if (GbPak_InitializeCartridge(port) != 0) {
            format = GbSave_IdentifyFormat(port);
            if (format == (D_80128570 + port * 112)[4]) {
                if (GbTower_VerifyPakStillInserted(port, D_80128570 + port * 112 + 40) != 0) {
                    result = 1;
                }
            }
        }
        if (GbTower_CheckPakRemoved(port, 0) == 0) {
            Game_ShutdownAndLoadFragment(port, 2);
        }
    }
    if (result == 0) {
        D_80128748 &= ~(1 << port);
        D_8012874D &= ~(1 << port);
        func_80057970((u8)port);
        GbSave_ResetPortCache((u8)port);
    }
    return result;
}

/* mkdraft:func_8005A468 begin */
extern s32 func_8005CF20(s32, s32, s32);
// Record GS feature flags for one Transfer Pak port from its cached save data:
// 0x200 when save_data[0x477] has bit 0x20, 0x400 when save_data[0x51D] has
// bit 1, and 0x4000 when MYSTERY_EGG appears in either two-byte item list. The list
// lengths come from func_8005CF20 commands 43 and 34; the lists start at
// save_data + 0x4A and save_data + 0x267.
//
// The port state base (D_80128570 + port * 112) is written inline rather than
// held in a local: IDO folds the repeated expression into one common
// subexpression and spills it once for the whole body.


void func_8005A468(s32 port) {
    s32 item_index;
    s32 item_count;
    u8 item;
    u8 *save_data;

    save_data = ((GbSavePortView *)D_80128570)[port].save_data.p;
    ((GbSavePortView *)D_80128570)[port].unk_48 = func_8005CF20(32, port, 0);
    if (*(s8 *)(save_data + 0x477) & 0x20) {
        ((GbSavePortView *)D_80128570)[port].flags |= 0x200;
    }
    if (*(s8 *)(save_data + 0x51D) & 1) {
        ((GbSavePortView *)D_80128570)[port].flags |= 0x400;
    }
    item_count = func_8005CF20(43, port, 0);
    for (item_index = 0; item_index < item_count; item_index++) {
        item = save_data[item_index * 2 + 0x4A];
        if (item == MYSTERY_EGG) {
            ((GbSavePortView *)D_80128570)[port].flags |= 0x4000;
        }
    }
    item_count = func_8005CF20(34, port, 0);
    for (item_index = 0; item_index < item_count; item_index++) {
        item = save_data[item_index * 2 + 0x267];
        if (item == MYSTERY_EGG) {
            ((GbSavePortView *)D_80128570)[port].flags |= 0x4000;
        }
    }
}
/* mkdraft:func_8005A468 end */

// Unreferenced `jr ra; nop` pair at 0x8005A5BC, immediately after func_8005A468 and
// before func_8005A5C4.
//@asm/us/nonmatchings/585D0/func_8005A468.s
void func_8005A468_padding(void) {}

u8 func_8005A5C4(u8 arg0, u8 *arg1) {
    arg0 = arg0 & 0xFF;
    switch (arg0) {
    case 0xBB:
        *arg1 |= 1;
        break;
    case 0xBD:
        *arg1 |= 2;
        break;
    }
    return *arg1;
}

extern s32 func_8005CF20(s32, s32, s32);
extern s32 GbPak_ReadCommand(s32, u8 *, s32, s32);
extern s32 func_8005F9A4(s32, u16);
extern void func_80051D64(s32, s32);
extern u8 func_8005A5C4(u8, u8 *);
void GbSave_CollectGsFeatureFlags(s32 port) {
    u8 *save_data;
    u8 *port_state;
    s32 item_count;
    u8 flags;
    u8 item;
    u8 progress;
    s32 item_index;
    u8 *item_cursor;
    u8 *payload;
    u8 command_block[32];
    port_state = (D_80128570 + port * 112);
    save_data = ((GbSavePortView *)port_state)->save_data.p;
    payload = save_data + 9;
    port_state[72] = func_8005CF20(32, port, 0);
    if (GbPak_ReadCommand(port, command_block, 0xBE0, 32) == 0 && command_block[5] != 255) {
        *(u32 *)port_state |= 0x1000;
        if (command_block[4] != 0) {
            *(u32 *)port_state |= 0x2000;
        }
    }
    if (func_8005F9A4(port, 68) != 0) {
        *(u32 *)port_state |= 0x800;
    }
    if (func_8005F9A4(port, 31) != 0) {
        *(u32 *)port_state |= 0x100000;
    }
    progress = payload[976];
    if (progress & 1) {
        *(u32 *)port_state |= 0x200;
    }
    progress = payload[976];
    if (progress & 2) {
        *(u32 *)port_state |= 0x200000;
    }
    progress = payload[976];
    if (progress & 64) {
        *(u32 *)port_state |= 0x80000;
    }
    flags = func_8005431C();
    item_count = func_8005CF20(44, port, 0);
    item_index = 0;
    if (item_count > 0) {
        item_cursor = payload;
        do {
            item = item_cursor[item_index + 1089];
            if (item == COIN_CASE) {
                *(u32 *)port_state |= 0x4000;
            }
            item_index++;
        } while (item_index < item_count);
    }
    item_count = func_8005CF20(32, port, 0);
    item_index = 0;
    if (item_count > 0) {
        item_cursor = save_data + 2186;
        do {
            func_8005A5C4(((u8 (*)[48])(item_cursor + 8))[item_index][1], &flags);
            item_index++;
        } while (item_index < item_count);
    }
    item_count = func_8005CF20(43, port, 0);
    item_index = 0;
    if (item_count > 0) {
        item_cursor = payload;
        do {
            func_8005A5C4(((u8 (*)[2])(item_cursor + 1047))[item_index][0], &flags);
            item_index++;
        } while (item_index < item_count);
    }
    item_count = func_8005CF20(34, port, 0);
    item_index = 0;
    if (item_count > 0) {
        item_cursor = payload;
        do {
            item = ((u8 (*)[2])(item_cursor + 1142))[item_index][0];
            if (item == COIN_CASE) {
                *(u32 *)port_state |= 0x4000;
            }
            func_8005A5C4(item, &flags);
            item_index++;
        } while (item_index < item_count);
    }
    if (flags != func_8005431C()) {
        func_8005437C(flags);
        func_80051D64(19, 0);
    }
}

/* Empty function; nothing calls or references it. */
void func_8005A8E4(void) {
}

u8 func_8005A8EC(u8 arg0, u8 *arg1) {
    arg0 = arg0 & 0xFF;
    if (arg0 != 0x46) {
        if (arg0 == 0x74) {
            *arg1 |= 4;
        }
    } else {
        *arg1 |= 8;
    }
    return *arg1;
}

extern s32 GbPak_ReadCommand(s32, u8 *, s32, s32);
void GbSave_ReadAuxiliaryStatus(u8 port) {
    u8 block[32];
    if (GbPak_ReadCommand(port, block, 0x8000, sizeof(block)) == 0) {
        _bcopy(block, D_80128570 + (u32)port * 112 + 0x49, 7);
    }
}

extern void func_8005487C(void *);
void GbSave_CollectCrystalFeatureFlags(s32 port) {
    s32 item_count;
    u8 *item_cursor;
    u8 *payload;
    /* The item byte survives the first callback; the other byte holds feature flags. */
    u16 item_and_features;
    u8 progress_flags;
    u8 current_item;
    u8 *save_data;
    u8 *port_state;
    s32 item_index;
    u8 command_block[32];
    struct { u16 unknown_00; u16 flags; u32 unknown_04[3]; } persistent_status;
    port_state = (D_80128570 + port * 112);
    save_data = ((GbSavePortView *)port_state)->save_data.p;
    payload = save_data + 9;
    port_state[72] = func_8005CF20(32, port, 0);
    if (GbPak_ReadCommand(port, command_block, 0xBE0, 32) == 0 && command_block[5] != 255) {
        *(u32 *)port_state |= 0x1000;
        if (command_block[4] != 0) {
            *(u32 *)port_state |= 0x2000;
        }
    }
    if (func_8005F9A4(port, 68) != 0) {
        *(u32 *)port_state |= 0x800;
    }
    if (func_8005F9A4(port, 31) != 0) {
        *(u32 *)port_state |= 0x100000;
    }
    progress_flags = payload[977];
    if (progress_flags & 1) {
        *(u32 *)port_state |= 0x200;
    }
    progress_flags = payload[977];
    if (progress_flags & 2) {
        *(u32 *)port_state |= 0x200000;
    }
    progress_flags = payload[977];
    if (progress_flags & 64) {
        *(u32 *)port_state |= 0x80000;
    }
    ((u8 *)&item_and_features)[1] = func_8005431C();
    item_count = func_8005CF20(44, port, 0);
    item_index = 0;
    if (item_count > 0) {
        item_cursor = payload;
        do {
            current_item = item_cursor[item_index + 1090];
            if (current_item == COIN_CASE) {
                *(u32 *)port_state |= 0x4000;
            }
            func_8005A8EC(current_item, &((u8 *)&item_and_features)[1]);
            item_index++;
        } while (item_index < item_count);
    }
    item_count = func_8005CF20(32, port, 0);
    item_index = 0;
    if (item_count > 0) {
        item_cursor = save_data + 2149;
        do {
            func_8005A5C4(((u8 (*)[48])(item_cursor + 8))[item_index][1], &((u8 *)&item_and_features)[1]);
            item_index++;
        } while (item_index < item_count);
    }
    item_count = func_8005CF20(43, port, 0);
    item_index = 0;
    if (item_count > 0) {
        item_cursor = payload;
        do {
            func_8005A5C4(((u8 (*)[2])(item_cursor + 1048))[item_index][0], &((u8 *)&item_and_features)[1]);
            item_index++;
        } while (item_index < item_count);
    }
    item_count = func_8005CF20(34, port, 0);
    item_index = 0;
    if (item_count > 0) {
        item_cursor = payload;
        do {
            current_item = ((u8 (*)[2])(item_cursor + 1143))[item_index][0];
            if (current_item == COIN_CASE) {
                *(u32 *)port_state |= 0x4000;
            }
            ((u8 *)&item_and_features)[0] = current_item;
            func_8005A8EC(current_item, &((u8 *)&item_and_features)[1]);
            func_8005A5C4(((u8 *)&item_and_features)[0], &((u8 *)&item_and_features)[1]);
            item_index++;
        } while (item_index < item_count);
    }
    func_8005487C(&persistent_status);
    if ((persistent_status.flags & 0x100) == 0) {
        persistent_status.flags |= 0x100;
        func_800548C4(&persistent_status);
        func_80051D64(20, 0);
    }
    if (func_8005F9A4(port, 0x340) != 0) {
        ((u8 *)&item_and_features)[1] |= 0x10;
    }
    GbSave_ReadAuxiliaryStatus((u8)port);
    if (((u8 *)&item_and_features)[1] != func_8005431C()) {
        func_8005437C(((u8 *)&item_and_features)[1]);
        func_80051D64(19, 0);
    }
}

extern void func_8005A468(s32);
extern void GbSave_CollectGsFeatureFlags(s32);
extern void GbSave_CollectCrystalFeatureFlags(s32);
void func_8005ACE8(s32 arg0) {
    switch (func_8005D92C(arg0)) {
        case 1: case 2: case 3: case 4:
            func_8005A468(arg0);
            break;
        case 5: case 6:
            GbSave_CollectGsFeatureFlags(arg0);
            break;
        case 7:
            GbSave_CollectCrystalFeatureFlags(arg0);
            break;
    }
}

extern s8 GbSave_LoadMainSave(s32);
extern s32 func_8005D964(s32);
extern void func_8005989C(s32);
extern void func_8005ACE8(s32);
void func_8005AD58(s32 arg0) {
    u8 *record = D_80128570 + arg0 * 112;
    s8 result;
    *(s32 *)record &= 0xFF0000FF;
    result = GbSave_LoadMainSave(arg0);
    record[5] = result;
    if ((result & 0xFF) == 0) {
        func_8005D964(arg0);
        func_8005989C(arg0);
        func_8005ACE8(arg0);
    }
}

extern void func_80055948(s32);
extern s32 func_80056870(s32, u8 *, void *);
extern void func_80054E48(s32);
void GbTower_StartPortSession(s32 arg0) {
    u8 flag;
    if (D_80128748 & (1 << arg0)) {
        func_80055948(3);
        if (func_80056870(arg0, &flag, (s32 *)(D_80128570 + arg0 * 112) + 10) == 0) {
            Game_ShutdownAndLoadFragment(arg0, 2);
        }
        *(s32 *)(D_80128570 + arg0 * 112) |= 0x80000000;
        func_8005AD58(arg0);
        if (GbTower_CheckPakRemoved(arg0, flag) == 0) {
            Game_ShutdownAndLoadFragment(arg0, 2);
        }
        func_80054E48(3);
    }
}

s32 func_8005AEA0(void) {
    s32 i;
    s32 j;
    s32 temp_v0 = GbPak_InitializePorts();

    D_8012874C = temp_v0 & 0xFF;
    D_8012874D = (temp_v0 >> 16) & 0xFF;
    D_80128748 = 0;

    func_80055948(3);

    for (i = 0; i < 4; i++) {
        u8 *entry = D_80128570 + i * 112;
        GbSave_ResetPortCache((u8)i);
        if (D_8012874D & (1 << i)) {
            entry[5] = 2;
            entry[4] = func_8005805C(i);
            if (entry[4]) {
                D_80128748 |= 1 << i;
                if (GbPak_DetectRam(i, entry + 0x28) == 0) {
                    Game_ShutdownAndLoadFragment(i, 2);
                }
                func_8005AD58(i);
            }
            GbTower_CheckPakRemoved(i, 0);
        }
    }

    func_80054E48(3);

    if (D_8012874C != 0) {
        GbTower_SetPollMask(((unk_D_80128748 *)&D_80128748)->unk_03);
    }

    return D_80128748;
}

extern u16 func_80060A4C(const u8 *);
extern s32 func_80057A80(s32 arg0);
extern void func_80060A84(u8* arg0, s32 arg1);
/* For Red/Blue/Yellow saves, sets bit 7 of the current-box byte (SRAM 0x284C, pokered wCurrentBoxNum), the flag those
 * games set once the PC boxes have been initialized. Called by func_80059DD0 after it resets the box buffers. */
void GbSave_SetGen1BoxesInitialized(s32 arg0) {
    s32 record;
    u16 value;
    if (func_80057A80(arg0) != 0) {
        record = (s32)((unk_D_801285D0 *)D_801285D0)[arg0].unk_00;
        value = func_80060A4C((u8 *)(record + 0x2CC));
        if ((value & 0x8000) == 0) {
            func_80060A84((u8 *)(record + 0x2CC), value | 0x8000);
        }
    }
}

void func_8005B058(s32 arg0) {
    GbSave_WriteRequestedBuffers(arg0, 1);
}

s32 func_80057A80(s32);
s32 func_8005B078(s32 arg0) {
    if (func_80057A80(arg0) != 0) {
        return 1;
    }
    return GbSave_WriteRequestedBuffers(arg0, 2);
}

s32 func_80057A80(s32);
s32 func_8005B0B0(s32 arg0) {
    if (func_80057A80(arg0) != 0) {
        return 1;
    }
    return GbSave_WriteRequestedBuffers(arg0, 8);
}

s32 func_80057A80(s32);
s32 func_8005B0E8(s32 arg0) {
    if (func_80057A80(arg0) != 0) {
        return 1;
    }
    return GbSave_WriteRequestedBuffers(arg0, 16);
}

void func_8005B120(s32 arg0) {
    GbSave_WriteRequestedBuffers(arg0, 0xFF);
}

extern s32 GbPak_ValidateAndRefresh(s32, u8 *, u8 *);
void func_8005B140(s32 arg0) {
    if (GbPak_ValidateAndRefresh(arg0, 0, D_80128570 + arg0 * 112 + 0x28) == 0) {
        Game_ShutdownAndLoadFragment(arg0, 2);
    }
}

void GbSave_RequirePakPresent(s32 arg0) {
    if (GbTower_CheckPakRemoved(arg0, 0) == 0)
        Game_ShutdownAndLoadFragment(arg0, 2);
}

s32 func_8005B1C4(s32 arg0, s32 arg1) {
    s32 result = 0;
    u32 state = (u32)func_8005DB84(arg0);
    GbSavePortView *record = &((GbSavePortView *)D_80128570)[arg0];
    s32 base = (s32)record->save_data.p;
    s32 field = (s32)record->unk_64;
    s32 product = arg1 * 0x462;
    if ((s32)state > 0) {
        if ((u32)(arg1 + 1) == state) result = base + 0xB40;
        else if (arg1 < 6) result = field + product;
        else result = field + product + 0x14;
    }
    return result;
}

u8 *GbSave_GetGen2BoxBuffer(s32 index, s32 box) {
    u8 *result = 0;
    s32 state = func_8005DB84(index);
    u8 *base = ((unk_D_801285D0 *)D_801285D4)[index].unk_00;
    s32 offset = box * 0x450;
    if (state > 0) {
        if (box >= 7) {
            result = base + offset + 0x1D0;
        } else {
            result = base + offset;
        }
    }
    return result;
}

extern s32 func_80062C24(void *);
extern void GbText_DecodeName10(void *, void *);
void func_8005B314(u8 *arg0, const u8 *arg1, const u8 *arg2)
{
    u8 buffer[11];

    _bcopy(arg1, (s32)buffer, 11);
    buffer[10] = 0x50;
    if (func_80062C24(buffer) != 0) {
        GbText_DecodeName10((void *)arg0, buffer);
    } else {
        HAL_Strcpy((s8 *)arg0, (s8 *)arg2);
    }
}

extern void func_800612B8(u8 *, u8 *);
extern void func_80062BD4(void *, s32, s32);
extern void func_8005B314(u8 *arg0, const u8 *arg1, const u8 *arg2);
void GbSave_ReadGen1PartyPokemon(u8 *out, s32 port, s32 slot) {
    u8 *save;
    u8 *party;
    u8 *row;
    save = ((GbSavePortView *)D_80128570)[port].save_data.p;
    party = save + 2476;
    func_800612B8(out, save + 2484 + slot * 44);
    func_80062BD4(out, port, 1);
    row = ((GbSaveBoxName *)party)[slot];
    bcopy(row + 272, out + 76, 11);
    row = func_8004B7A4(out[0]);
    func_8005B314(out + 52, (((GbSaveBoxName *)party)[slot]) + 338, row);
    func_8005B314(out + 64, (((GbSaveBoxName *)party)[slot]) + 272, ((GbSavePortView *)D_80128570)[port].trainer_name);
    out[30] = 0;
    if (out[0] == 25 && ((GbSavePortView *)D_80128570)[port].version == 4 &&
        ((unk_func_8005B6F0 *)out)->unk_06 == ((GbSavePortView *)D_80128570)[port].trainer_id &&
        HAL_Strcmp((const s8 *)(out + 64), (const s8 *)((GbSavePortView *)D_80128570)[port].trainer_name) == 0) {
        out[30] |= 2;
    }
}

extern void func_8006136C(u8 *, u8 *);
void GbSave_ReadGsPartyPokemon(u8 *out, s32 port, s32 slot) {
    u8 *save;
    u8 *party;
    u8 *row;
    save = ((GbSavePortView *)D_80128570)[port].save_data.p;
    party = save + 2186;
    func_8006136C(out, save + 2194 + slot * 48);
    func_80062BD4(out, port, 1);
    row = ((GbSaveBoxName *)party)[slot];
    bcopy(row + 296, out + 76, 11);
    row = func_8004B7A4(out[0]);
    func_8005B314(out + 52, (((GbSaveBoxName *)party)[slot]) + 362, row);
    func_8005B314(out + 64, (((GbSaveBoxName *)party)[slot]) + 296, ((GbSavePortView *)D_80128570)[port].trainer_name);
    out[30] = 0;
    if (*(party + slot + 1) == 0xFD) {
        out[30] |= 1;
    } else {
        out[30] &= ~1;
    }
}

void GbSave_ReadCrystalPartyPokemon(u8 *out, s32 port, s32 slot) {
    u8 *save;
    u8 *party;
    u8 *row;
    save = *(u8 **)(D_80128570 + port * 112 + 96);
    party = save + 2149;
    func_8006136C(out, save + 2157 + slot * 48);
    func_80062BD4(out, port, 1);
    row = ((GbSaveBoxName *)party)[slot];
    bcopy(row + 296, out + 76, 11);
    row = func_8004B7A4(out[0]);
    func_8005B314(out + 52, (((GbSaveBoxName *)party)[slot]) + 362, row);
    func_8005B314(out + 64, (((GbSaveBoxName *)party)[slot]) + 296, D_80128570 + port * 112 + 82);
    out[30] = 0;
    if (*(party + slot + 1) == 0xFD) {
        out[30] |= 1;
    } else {
        out[30] &= ~1;
    }
}

extern void GbSave_ReadGen1PartyPokemon(u8 *, s32, s32);
extern void GbSave_ReadGsPartyPokemon(u8 *, s32, s32);
extern void GbSave_ReadCrystalPartyPokemon(u8 *, s32, s32);
void func_8005B6F0(u8 *arg0, s32 arg1, s32 arg2) {
    switch (func_8005D92C(arg1)) {
        case 1: case 2: case 3: case 4:
            GbSave_ReadGen1PartyPokemon(arg0, arg1, arg2);
            return;
        case 5: case 6:
            GbSave_ReadGsPartyPokemon(arg0, arg1, arg2);
            return;
        case 7:
            GbSave_ReadCrystalPartyPokemon(arg0, arg1, arg2);
            return;
    }
}

extern void func_8006162C(u8 *, u8 *);
extern u8 *func_80060DDC(u8 *, s8 *);
void GbSave_WriteGen1PartyPokemon(u8 *mon, s32 port, s32 slot) {
    u8 *base = ((GbSavePortView *)D_80128570)[port].save_data.p;
    GbSaveGen1PartyView *party;

    party = (GbSaveGen1PartyView *)(base + 2476);
    func_8006162C(party->pokemon[slot], mon);
    bcopy(mon + 76, party->trainer_names[slot], 11);
    func_80060DDC(party->nicknames[slot], (s8 *)(mon + 52));
    party->species[slot] = party->pokemon[slot][0];
}

extern void GbData_WriteGen2PartyMon(u8 *, u8 *);
extern u8 *func_80060EC8(void *, void *);
/* Writes Stadium-format Pokemon arg0 into Gold/Silver party slot arg2 of the cached save in port arg1: the 48-byte
 * party struct (0x2892), OT name, nickname and the species list entry (0xFD for an Egg).
 * Called by func_8005BA00 for versions 5 and 6. */
void GbSave_WriteGsPartyPokemon(u8 *arg0, s32 arg1, s32 arg2) {
    s32 base;
    s32 record;
    base = (s32)((unk_D_801285D0 *)D_801285D0)[arg1].unk_00;
    record = base + 0x88A;
    GbData_WriteGen2PartyMon((u8 *)base + arg2 * 48 + 0x892, arg0);
    _bcopy(arg0 + 0x4C, (u8 *)record + arg2 * 11 + 0x128, 11);
    func_80060EC8((u8 *)record + arg2 * 11 + 0x16A, arg0 + 0x34);
    if ((arg0[0x1E] & 1) != 0) *(u8 *)(record + arg2 + 1) = 0xFD;
    else *(u8 *)(record + arg2 + 1) = arg0[0];
}

extern u8 *func_80060EC8(void *, void *);
extern void GbData_WriteGen2PartyMon(u8 *arg0, u8 *arg1);
/* Crystal version of GbSave_WriteGsPartyPokemon (party at SRAM 0x2865). Called by func_8005BA00 for version 7. */
void GbSave_WriteCrystalPartyPokemon(u8 *arg0, s32 arg1, s32 arg2) {
    s32 base;
    s32 record;
    base = (s32)((unk_D_801285D0 *)D_801285D0)[arg1].unk_00;
    record = base + 0x865;
    GbData_WriteGen2PartyMon((u8 *)base + arg2 * 0x30 + 0x86D, arg0);
    _bcopy(arg0 + 0x4C, (u8 *)record + arg2 * 0xB + 0x128, 0xB);
    func_80060EC8((u8 *)record + arg2 * 0xB + 0x16A, arg0 + 0x34);
    if ((arg0[0x1E] & 1) != 0) *(u8 *)(record + arg2 + 1) = 0xFD;
    else *(u8 *)(record + arg2 + 1) = arg0[0];
}

extern u8 func_8005D92C(s32 index);

void func_8005BA00(u8 *arg0, s32 arg1, s32 arg2) {
    switch (func_8005D92C(arg1)) {
        case 1:
        case 2:
        case 3:
        case 4:
            GbSave_WriteGen1PartyPokemon(arg0, arg1, arg2);
            break;
        case 5:
        case 6:
            GbSave_WriteGsPartyPokemon(arg0, arg1, arg2);
            break;
        case 7:
            GbSave_WriteCrystalPartyPokemon(arg0, arg1, arg2);
            break;
    }
}

extern void func_80060FF8(u8 *, u8 *);
extern void func_80062BD4(void *, s32, s32);
extern void func_8005B314(u8 *arg0, const u8 *arg1, const u8 *arg2);
void GbSave_ReadGen1BoxPokemon(u8 *mon, s32 port, s32 box, s32 slot) {
    GbSaveGen1BoxView *base = (GbSaveGen1BoxView *)func_8005B1C4(port, box);

    if (base != 0) {
        func_80060FF8(mon, base->pokemon[slot]);
        func_80062BD4(mon, port, 2);
        bcopy(base->trainer_names[slot], mon + 76, 11);
        func_8005B314(mon + 52, base->nicknames[slot], (u8 *)func_8004B7A4(mon[0]));
        func_8005B314(mon + 64, base->trainer_names[slot], ((GbSavePortView *)D_80128570)[port].trainer_name);
        mon[30] = 0;
        if (mon[0] == 25 && ((GbSavePortView *)D_80128570)[port].version == 4 &&
            ((unk_func_8005B6F0 *)mon)->unk_06 == ((GbSavePortView *)D_80128570)[port].trainer_id &&
            HAL_Strcmp((s8 *)(mon + 64), (s8 *)(((GbSavePortView *)D_80128570)[port].trainer_name)) == 0) {
            mon[30] |= 2;
        }
    }
}

extern void func_80061124(u8 *, u8 *);
extern void func_80062BD4(void *, s32, s32);
extern u8 * GbSave_GetGen2BoxBuffer(s32 index, s32 box);
extern void func_8005B314(u8 *arg0, const u8 *arg1, const u8 *arg2);
void GbSave_ReadGen2BoxPokemon(u8 *mon, s32 port, s32 box, s32 slot) {
    GbSaveGen2BoxView *base = (GbSaveGen2BoxView *)GbSave_GetGen2BoxBuffer(port, box);

    if (base != 0) {
        func_80061124(mon, base->pokemon[slot]);
        func_80062BD4(mon, port, 0);
        bcopy(base->trainer_names[slot], mon + 76, 11);
        func_8005B314(mon + 52, base->nicknames[slot], (u8 *)func_8004B7A4(mon[0]));
        func_8005B314(mon + 64, base->trainer_names[slot], D_80128570 + port * 112 + 0x52);
        mon[30] = 0;
        if (base->species[slot] == EGG) {
            mon[30] |= 1;
        } else {
            mon[30] &= ~1;
        }
    }
}

s32 func_80057A80(s32);
extern void GbSave_ReadGen1BoxPokemon(u8 *, s32, s32, s32);
extern void GbSave_ReadGen2BoxPokemon(u8 *, s32, s32, s32);
void func_8005BCF0(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (func_80057A80(arg1) != 0) {
        GbSave_ReadGen1BoxPokemon(arg0, arg1, arg2, arg3);
        return;
    }
    GbSave_ReadGen2BoxPokemon(arg0, arg1, arg2, arg3);
}

extern u8 * func_80060EC8(void *, void *);
extern void func_800613F8(u8 *, u8 *);
void GbSave_WriteGen1BoxPokemon(u8 *mon, s32 port, s32 box, s32 slot) {
    GbSaveGen1BoxView *base = (GbSaveGen1BoxView *)func_8005B1C4(port, box);

    if (base != 0) {
        func_800613F8(base->pokemon[slot], mon);
        bcopy(mon + 76, base->trainer_names[slot], 11);
        func_80060EC8(base->nicknames[slot], mon + 52);
        base->species[slot] = base->pokemon[slot][0];
    }
}

extern void func_800613F8(u8 *, u8 *);
extern void func_800614EC(u8 *, u8 *);
extern u8 * GbSave_GetGen2BoxBuffer(s32 index, s32 box);
extern u8 * func_80060EC8(void *, void *);
void GbSave_WriteGen2BoxPokemon(u8 *mon, s32 port, s32 box, s32 slot) {
    GbSaveGen2BoxView *base;

    base = (GbSaveGen2BoxView *)GbSave_GetGen2BoxBuffer(port, box);
    if (base != 0) {
        func_800614EC(base->pokemon[slot], mon);
        func_80060EC8(base->nicknames[slot], mon + 52);
        bcopy(mon + 76, base->trainer_names[slot], 11);
        if (mon[30] & 1) {
            base->species[slot] = 0xFD;
        } else {
            base->species[slot] = mon[0];
        }
    }
}

s32 func_80057A80(s32);
extern void GbSave_WriteGen1BoxPokemon(u8 *, s32, s32, s32);
extern void GbSave_WriteGen2BoxPokemon(u8 *, s32, s32, s32);
void func_8005BECC(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (func_80057A80(arg1) != 0) {
        GbSave_WriteGen1BoxPokemon(arg0, arg1, arg2, arg3);
        return;
    }
    GbSave_WriteGen2BoxPokemon(arg0, arg1, arg2, arg3);
}

extern s32 GbSave_GetRecordCapacity(s32);
s32 GbSave_GetGen1BoxCount(s32 index, s32 box) {
    u8 *data;
    s32 limit;
    s32 count;

    data = (u8 *)func_8005B1C4(index, box);
    if (data != 0) {
        limit = GbSave_GetRecordCapacity(33);
        count = data[0];
        if (count <= limit) {
            return count;
        }
    }
    return 0;
}

u8 *GbSave_GetGen2BoxBuffer(s32, s32);

u8 func_8005BF78(s32 index, s32 box) {
    u8 *temp_v0;
    u8 var_v1;

    temp_v0 = GbSave_GetGen2BoxBuffer(index, box);
    if (temp_v0 != NULL) {
        var_v1 = *temp_v0;
    } else {
        var_v1 = 0;
    }
    return var_v1;
}

extern s32 func_80057A80(s32 arg0);
s32 GbSave_GetBoxCount(s32 index, s32 box) {
    if (func_80057A80(index) != 0) {
        return GbSave_GetGen1BoxCount(index, box);
    }
    return func_8005BF78(index, box);
}

typedef struct S1_GbSaveBoxEntry S1_GbSaveBoxEntry;
struct S1_GbSaveBoxEntry {
      u8 count;
      u8 speciesIndices[1];
      char unk002[0x12];
};
void func_8005BFF0(s32 arg0, s32 arg1, s32 arg2) {
    S1_GbSaveBoxEntry* temp_v0 = func_8005B1C4(arg0, arg1);

    if (temp_v0 != NULL) {
        temp_v0->count = arg2;
        temp_v0->speciesIndices[arg2] = 0xFF;
    }
}

void func_8005C028(s32 arg0, s32 arg1, s32 arg2) {
    S1_GbSaveBoxEntry* temp_v0 = GbSave_GetGen2BoxBuffer(arg0, arg1);

    if (temp_v0 != NULL) {
        temp_v0->count = arg2;
        temp_v0->speciesIndices[arg2] = 0xFF;
    }
}

void func_8005C060(s32 arg0, s32 arg1, s32 arg2) {
    if (func_80057A80(arg0) != 0) {
        func_8005BFF0(arg0, arg1, arg2);
        return;
    }
    func_8005C028(arg0, arg1, arg2);
}

extern s32 func_8005CF20(s32, s32, s32);
/* Copies entry arg2 (item id, quantity) of the Red/Blue/Yellow PC item list (SRAM 0x27E7) into arg0 when the entry is
 * within the stored count. Called by func_8005C22C. */
void GbSave_GetGen1ItemPair(s32 arg0, s32 arg1, s32 arg2) {
    typedef struct {u8 first; u8 second;} Pair;
    s32 base = (s32)((unk_D_801285D0 *)D_801285D0)[arg1].unk_00;
    if (arg2 >= 0) {
        if (func_8005CF20(0x22, arg1, 0) >= arg2) {
            *(Pair *)arg0 = ((Pair *)(base + 0x267))[arg2];
        }
    }
}

extern s32 func_8005CF20(s32 arg0, s32 arg1, s32 arg2);
/* Gold/Silver version of GbSave_GetGen1ItemPair (PC item list at SRAM 0x247F). Called by func_8005C22C. */
void GbSave_GetGsItemPair(s32 arg0, s32 arg1, s32 arg2) {
    s32 base = (s32)((unk_D_801285D0 *)D_801285D0)[arg1].unk_00;
    base += 9;
    if (arg2 >= 0) {
        if (func_8005CF20(0x22, arg1, 0) >= arg2) {
            typedef struct {u8 a; u8 b;} Pair; *(Pair *)arg0 = ((Pair *)(base + 0x476))[arg2];
        }
    }
}

extern s32 func_8005CF20(s32 arg0, s32 arg1, s32 arg2);
/* Crystal version of GbSave_GetGen1ItemPair (PC item list one byte later than Gold/Silver). Called by func_8005C22C. */
void GbSave_GetCrystalItemPair(s32 arg0, s32 arg1, s32 arg2) {
    s32 base = (s32)((unk_D_801285D0 *)D_801285D0)[arg1].unk_00;
    base += 9;
    if (arg2 >= 0) {
        if (func_8005CF20(0x22, arg1, 0) >= arg2) {
            typedef struct {u8 a; u8 b;} Pair; *(Pair *)arg0 = ((Pair *)(base + 0x477))[arg2];
        }
    }
}

extern u8 func_8005D92C(s32 index);
extern void GbSave_GetGen1ItemPair(s32, s32, s32);
extern void GbSave_GetGsItemPair(s32, s32, s32);
extern void GbSave_GetCrystalItemPair(s32, s32, s32);
void func_8005C22C(s32 arg0, s32 arg1, s32 arg2) {
    switch (func_8005D92C(arg1)) {
    case 1:
    case 2:
    case 3:
    case 4:
        GbSave_GetGen1ItemPair(arg0, arg1, arg2);
        break;
    case 5:
    case 6:
        GbSave_GetGsItemPair(arg0, arg1, arg2);
        break;
    case 7:
        GbSave_GetCrystalItemPair(arg0, arg1, arg2);
        break;
    }
}

void GbSave_SetGen1ItemPair(s32 source, s32 port, s32 entry) {
    typedef struct { u8 first; u8 second; } Pair;
    s32 base = (s32)((unk_D_801285D0 *)D_801285D0)[port].unk_00;
    if ((entry >= 0) && (entry < 50)) {
        ((Pair *)(base + 0x267))[entry] = *(Pair *)source;
    }
}

/* Gold/Silver version of GbSave_SetGen1ItemPair: stores pair arg0 as entry arg2 (0-49) of the PC item list.
 * Called by func_8005C394. */
void GbSave_SetGsItemPair(s32 arg0, s32 arg1, s32 arg2)
{
    typedef struct { u8 first; u8 second; } Pair;
    s32 temp_v0;
    temp_v0 = (s32)((unk_D_801285D0 *)D_801285D0)[arg1].unk_00 + 9;
    if ((arg2 >= 0) && (arg2 < 50)) {
        ((Pair *)(temp_v0 + 0x476))[arg2] = *(Pair *)arg0;
    }
}

/* Crystal version of GbSave_SetGen1ItemPair. Called by func_8005C394. */
void GbSave_SetCrystalItemPair(s32 arg0, s32 arg1, s32 arg2)
{
    typedef struct { u8 first; u8 second; } Pair;
    s32 temp_v0;
    temp_v0 = (s32)((unk_D_801285D0 *)D_801285D0)[arg1].unk_00 + 9;
    if ((arg2 >= 0) && (arg2 < 50)) {
        ((Pair *)(temp_v0 + 0x477))[arg2] = *(Pair *)arg0;
    }
}

extern void GbSave_SetGen1ItemPair(s32, s32, s32);
extern void GbSave_SetGsItemPair(s32, s32, s32);
extern void GbSave_SetCrystalItemPair(s32, s32, s32);
void func_8005C394(s32 arg0, s32 arg1, s32 arg2) {
    switch (func_8005D92C(arg1)) {
        case 1:
        case 2:
        case 3:
        case 4:
            GbSave_SetGen1ItemPair(arg0, arg1, arg2);
            break;
        case 5:
        case 6:
            GbSave_SetGsItemPair(arg0, arg1, arg2);
            break;
        case 7:
            GbSave_SetCrystalItemPair(arg0, arg1, arg2);
            break;
    }
}

extern s32 GbSave_GetRecordCapacity(s32 selector);
// Clamp item/key-item/ball pocket counts and item/ball quantities.
void GbSave_ClampInventoryPacket(u8 *data) {
    s32 i;

    {
        s32 limit;

        limit = GbSave_GetRecordCapacity(43);
        if (limit < data[57]) {
            data[57] = limit;
        }
    }
    for (i = 0; i < data[57]; i++) {
        if (data[59 + i * 2] >= 100) {
            data[59 + i * 2] = 99;
        }
    }
    i = 0;
    {
        s32 limit;

        limit = GbSave_GetRecordCapacity(44);
        if (limit < data[99]) {
            data[99] = limit;
        }
    }
    {
        s32 limit;

        limit = GbSave_GetRecordCapacity(45);
        if (limit < data[126]) {
            data[126] = limit;
        }
    }
    {
        u8 *entry = data;

        for (; i < data[126]; i++, entry += 2) {
            if (entry[128] >= 100) {
                entry[128] = 99;
            }
        }
    }
}

extern void _bzero(s32, s32);
/* Fills the 0x98-byte inventory packet arg0 from a Red/Blue/Yellow save: the bag item list (SRAM 0x25C9, 0x2A bytes)
 * goes to packet offset 0x39 and the Gen 2-only TM/HM, key item and ball areas stay zero. Called by func_8005C614. */
void GbSave_ReadGen1Inventory(s32 arg0, s32 arg1) {
    s32 v0 = (s32)((unk_D_801285D0 *)D_801285D0)[arg1].unk_00;
    _bzero(arg0, 0x98);
    _bcopy(v0 + 0x49, arg0 + 0x39, 0x2A);
}

/* Copies the Gold/Silver bag (TM/HM counts, items, key items, balls; 0x98 bytes from SRAM 0x23E6) into arg0.
 * Called by func_8005C614. */
void GbSave_ReadGsInventory(s32 arg0, s32 arg1) {
    s32 v0 = (s32)((unk_D_801285D0 *)D_801285D0)[arg1].unk_00;
    _bcopy(v0 + 0x3E6, arg0, 0x98);
}

/* Crystal version of GbSave_ReadGsInventory (bag at SRAM 0x23E7). Called by func_8005C614. */
void GbSave_ReadCrystalInventory(s32 arg0, s32 arg1) {
    s32 v0 = (s32)((unk_D_801285D0 *)D_801285D0)[arg1].unk_00;
    _bcopy(v0 + 0x3E7, arg0, 0x98);
}

void func_8005C614(s32 arg0, s32 arg1) {
    switch (func_8005D92C(arg1)) {
        case 1:
        case 2:
        case 3:
        case 4:
            GbSave_ReadGen1Inventory(arg0, arg1);
            break;
        case 5:
        case 6:
            GbSave_ReadGsInventory(arg0, arg1);
            break;
        case 7:
            GbSave_ReadCrystalInventory(arg0, arg1);
            break;
    }
    GbSave_ClampInventoryPacket((u8 *)arg0);
}

/* Writes the item list of inventory packet arg0 back to the Red/Blue/Yellow bag (SRAM 0x25C9). Called by func_8005C750. */
void GbSave_WriteGen1Inventory(s32 arg0, s32 arg1) {
    s32 v0 = (s32)((unk_D_801285D0 *)D_801285D0)[arg1].unk_00;
    _bcopy(arg0 + 0x39, v0 + 0x49, 0x2A);
}

/* Writes inventory packet arg0 back to the Gold/Silver bag (SRAM 0x23E6). Called by func_8005C750. */
void GbSave_WriteGsInventory(s32 arg0, s32 arg1) {
    s32 v0 = (s32)((unk_D_801285D0 *)D_801285D0)[arg1].unk_00;
    _bcopy(arg0, v0 + 0x3E6, 0x98);
}

/* Writes inventory packet arg0 back to the Crystal bag (SRAM 0x23E7). Called by func_8005C750. */
void GbSave_WriteCrystalInventory(s32 arg0, s32 arg1) {
    s32 v0 = (s32)((unk_D_801285D0 *)D_801285D0)[arg1].unk_00;
    _bcopy(arg0, v0 + 0x3E7, 0x98);
}

extern u8 func_8005D92C(s32 index);

void func_8005C750(s32 arg0, s32 arg1) {
    u8 temp_v0;
    GbSave_ClampInventoryPacket((u8 *)arg0);
    temp_v0 = func_8005D92C(arg1);
    switch (temp_v0) {
    case 1:
    case 2:
    case 3:
    case 4:
        GbSave_WriteGen1Inventory(arg0, arg1);
        return;
    case 5:
    case 6:
        GbSave_WriteGsInventory(arg0, arg1);
        return;
    case 7:
        GbSave_WriteCrystalInventory(arg0, arg1);
        return;
    }
}

void func_8005C7D0(u8 *dest, s32 port, s32 entry) {
    GbSaveBoxName name;
    u8 *mail = ((GbSavePortView *)D_80128570)[port].unk_68;


    bcopy((((u8 (*)[47])mail)[entry]) + 1069, name, 8);
    name[7] = 0x50;
    if (func_80062C24(name) == 0) {
        func_80060EC8(name, ((GbSavePortView *)D_80128570)[port].trainer_name);
        bcopy(name, (((u8 (*)[47])mail)[entry]) + 1069, 11);
    }
    GbMail_ImportRecord(dest, (((u8 (*)[47])mail)[entry]) + 1036);
}

extern void GbMail_ExportRecord(s32, s32);
void func_8005C880(s32 arg0, s32 arg1, s32 arg2) {
    s32 offset = arg2 * 47;
    s32 v0 = (s32)((unk_D_801285D0 *)D_801285D8)[arg1].unk_00;
    GbMail_ExportRecord(v0 + offset + 0x40C, arg0);
}

void func_8005C8D8(u8 *dest, s32 port, s32 entry) {
    GbSaveBoxName name;
    u8 *mail = ((GbSavePortView *)D_80128570)[port].unk_68;


    bcopy((((u8 (*)[47])mail)[entry]) + 315, name, 8);
    name[7] = 0x50;
    if (func_80062C24(name) == 0) {
        func_80060EC8(name, ((GbSavePortView *)D_80128570)[port].trainer_name);
        bcopy(name, (((u8 (*)[47])mail)[entry]) + 315, 11);
    }
    GbMail_ImportRecord(dest, (((u8 (*)[47])mail)[entry]) + 282);
}

void func_8005C988(s32 arg0, s32 arg1, s32 arg2) {
    s32 offset = arg2 * 47;
    s32 v0 = (s32)((unk_D_801285D0 *)D_801285D8)[arg1].unk_00;
    GbMail_ExportRecord(v0 + offset + 0x11A, arg0);
}

s32 GbSave_IsRecordTypeAvailable(u8 port, u8 selector) {
    switch (selector) {
    case 33:
        if ((((GbSavePortView *)D_80128570)[port].flags & 4) == 0) {
            return 0;
        }
    case 32:
    case 34:
    case 35:
    case 42:
    case 43:
    case 44:
    case 45:
        if (((GbSavePortView *)D_80128570)[port].flags & 1) {
            break;
        }
        return 0;
    case 36:
    case 37:
        if (((GbSavePortView *)D_80128570)[port].flags & 2) {
            break;
        }
        return 0;
    }
    return 1;
}

s32 GbSave_GetRecordCapacity(s32 selector) {
    s32 result = 0;
    switch (selector) {
    case 32:
        result = 6;
        break;
    case 33:
        result = 20;
        break;
    case 34:
        result = 50;
        break;
    case 35:
        result = 1;
        break;
    case 36:
        result = 10;
        break;
    case 37:
        result = 6;
        break;
    case 38:
        result = 5;
        break;
    case 39:
        result = 3;
        break;
    case 40:
        result = 1;
        break;
    case 42:
        result = 57;
        break;
    case 43:
        result = 20;
        break;
    case 44:
        result = 25;
        break;
    case 45:
        result = 12;
        break;
    }
    return result;
}

/* Number of separate lists a Game Boy save record type has: 12 PC boxes (Gen 1) or 14 (Gen 2) for type 0x21,
 * 1 for the other types 0x20-0x28. Called by the Lab PC, Pokemon Lab, Pokedex, Team Entry and widget fragments
 * (e.g. func_88204080 //@src/fragments/lab_pc/fragment31_1768F0.c). */
s32 GbSave_GetRecordListCount(s32 arg0, s32 arg1) {
    s32 result = 0;
    switch ((s32)arg1) {
    case 0x21:
        if (func_80057A80(arg0) != 0) {
            result = 0xC;
        } else {
            result = 0xE;
        }
        break;
    case 0x20:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x25:
    case 0x26:
    case 0x27:
    case 0x28:
        result = 1;
        break;
    }
    return result;
}

s32 GbSave_GetRecordSize(s32 selector) {
    s32 result = 0;
    switch (selector) {
    case 32:
        result = 88;
        break;
    case 33:
        result = 88;
        break;
    case 34:
        result = 2;
        break;
    case 35:
        result = 152;
        break;
    case 36:
        result = 118;
        break;
    case 37:
        result = 118;
        break;
    case 38:
        result = 68;
        break;
    case 39:
        result = 1168;
        break;
    case 40:
        result = 437;
        break;
    }
    return result;
}

extern s32 GbSave_GetBoxCount(s32, s32);
extern s32 GbSave_GetRecordCapacity(s32);
s32 func_8005CC14(s32 arg0, s32 arg1, s32 arg2) {
    s32 result = 0;
    u8 *record = ((unk_D_801285D0 *)D_801285D0)[arg1].unk_00;
    s32 ret;

    switch (arg0) {
    case 0x20:
        result = record[0x9AC];
        break;
    case 0x21:
        result = GbSave_GetBoxCount(arg1, arg2);
        break;
    case 0x22:
        result = record[0x266];
        break;
    case 0x23:
        result = 1;
        break;
    case 0x2B:
        result = record[0x49];
        break;
    }

    if (result < GbSave_GetRecordCapacity(arg0)) {
        ret = result;
    } else {
        ret = GbSave_GetRecordCapacity(arg0);
    }
    return ret;
}

extern s32 GbSave_GetBoxCount(s32 index, s32 box);
extern s32 GbSave_GetRecordCapacity(s32 selector);
s32 GbSave_GetGsRecordCount(s32 selector, s32 port, s32 box) {
    s32 result = 0;
    GbSavePortView *record = &((GbSavePortView *)D_80128570)[port];
    u8 *data = record->save_data.p;
    u8 *mail = record->unk_68;
    s32 ret;

    switch (selector) {
    case 32:
        result = data[2186];
        break;
    case 33:
        result = GbSave_GetBoxCount(port, box);
        break;
    case 34:
        result = data[1150];
        break;
    case 35:
        result = 1;
        break;
    case 36:
        result = mail[1035];
        if (result >= 11) {
            result = 0;
        }
        break;
    case 37:
        result = 6;
        break;
    case 42:
        result = 57;
        break;
    case 43:
        result = data[1055];
        break;
    case 44:
        result = data[1097];
        break;
    case 45:
        result = data[1124];
        break;
    }
    if (result < GbSave_GetRecordCapacity(selector)) {
        ret = result;
    } else {
        ret = GbSave_GetRecordCapacity(selector);
    }
    return ret;
}

extern s32 GbSave_GetBoxCount(s32 index, s32 box);
extern s32 GbSave_GetRecordCapacity(s32 selector);
s32 GbSave_GetCrystalRecordCount(s32 selector, s32 port, s32 box) {
    s32 result = 0;
    GbSavePortView *record = &((GbSavePortView *)D_80128570)[port];
    u8 *data = record->save_data.p;
    u8 *mail = record->unk_68;
    s32 ret;

    switch (selector) {
    case 32:
        result = data[2149];
        break;
    case 33:
        result = GbSave_GetBoxCount(port, box);
        break;
    case 34:
        result = data[1151];
        break;
    case 35:
        result = 1;
        break;
    case 36:
        result = mail[1035];
        if (result >= 11) {
            result = 0;
        }
        break;
    case 37:
        result = 6;
        break;
    case 38:
        result = ((u8 *)D_80128730[port])[1];
        break;
    case 39:
        result = ((u8 *)D_80128730[port])[0];
        break;
    case 40:
        result = D_80128744[port];
        break;
    case 42:
        result = 57;
        break;
    case 43:
        result = data[1056];
        break;
    case 44:
        result = data[1098];
        break;
    case 45:
        result = data[1125];
        break;
    }
    if (result < GbSave_GetRecordCapacity(selector)) {
        ret = result;
    } else {
        ret = GbSave_GetRecordCapacity(selector);
    }
    return ret;
}

extern s32 GbSave_IsRecordTypeAvailable(u8, u8);
extern u8 func_8005D92C(s32 index);
extern s32 func_8005CC14(s32, s32, s32);
extern s32 GbSave_GetGsRecordCount(s32, s32, s32);
extern s32 GbSave_GetCrystalRecordCount(s32, s32, s32);
s32 func_8005CF20(s32 arg0, s32 arg1, s32 arg2) {
    s32 result = 0;
    if (GbSave_IsRecordTypeAvailable(arg1, arg0) == 0) {
        return 0;
    }
    switch (func_8005D92C(arg1)) {
        case 1: case 2: case 3: case 4:
            result = func_8005CC14(arg0, arg1, arg2);
            break;
        case 5: case 6:
            result = GbSave_GetGsRecordCount(arg0, arg1, arg2);
            break;
        case 7:
            result = GbSave_GetCrystalRecordCount(arg0, arg1, arg2);
            break;
    }
    return result;
}

extern s32 func_8005CF20(s32, s32, s32);
/* Red/Blue/Yellow version of GbSave_TruncateCrystalRecordCount: sets the stored count of record type arg0 to arg3
 * and writes the 0xFF list terminator (party 0x2F2C, boxes via func_8005C060, PC items 0x27E6). Called by func_8005D2BC. */
void GbSave_TruncateGen1RecordCount(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 *record = ((unk_D_801285D0 *)D_801285D0)[arg1].unk_00;
    if (arg3 < func_8005CF20(arg0, arg1, arg2)) {
        switch (arg0) {
        case 0x20:
            record[0x9AC] = arg3;
            record[arg3 + 0x9AD] = 0xFF;
            break;
        case 0x21:
            func_8005C060(arg1, arg2, arg3);
            break;
        case 0x22:
            record[0x266] = arg3;
            record[arg3 * 2 + 0x267] = 0xFF;
            break;
        case 0x23:
            break;
        }
    }
}

extern s32 func_8005CF20(s32, s32, s32);
/* Gold/Silver version of GbSave_TruncateCrystalRecordCount (party 0x288A, PC items 0x247E, type 0x24 in the
 * bank-0 buffer). Called by func_8005D2BC. */
void GbSave_TruncateGsRecordCount(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 *base = ((GbSavePortView *)D_80128570)[arg1].save_data.p;
    unk_func_8005DF98_mail *data = (unk_func_8005DF98_mail *)((GbSavePortView *)D_80128570)[arg1].unk_68;
    if (arg3 < func_8005CF20(arg0, arg1, arg2)) {
        switch (arg0) {
        case 0x20:
            base[0x88A] = arg3;
            base[arg3 + 0x88B] = 0xFF;
            break;
        case 0x21:
            func_8005C060(arg1, arg2, arg3);
            break;
        case 0x22:
            base[0x47E] = arg3;
            base[arg3 * 2 + 0x47F] = 0xFF;
            base[arg3 * 2 + 0x480] = 1;
            break;
        case 0x24:
            data->unk_40B = arg3;
            break;
        }
    }
}

extern s32 func_8005CF20(s32 arg0, s32 arg1, s32 arg2);
void GbSave_TruncateCrystalRecordCount(s32 selector, s32 port, s32 box, s32 count) {
    u8 *data = ((GbSavePortView *)D_80128570)[port].save_data.p;
    u8 *mail = ((GbSavePortView *)D_80128570)[port].unk_68;

    if (count < func_8005CF20(selector, port, box)) {
        switch (selector) {
        case 32:
            data[2149] = count;
            data[2150 + count] = 0xFF;
            break;
        case 33:
            func_8005C060(port, box, count);
            break;
        case 34:
            data[1151] = count;
            data[1152 + count * 2] = 0xFF;
            data[1153 + count * 2] = 1;
            break;
        case 35:
        case 37:
            break;
        case 36:
            mail[1035] = count;
            break;
        case 38:
            ((u8 *)D_80128730[port])[1] = count;
            break;
        case 39:
            ((u8 *)D_80128730[port])[0] = count;
            break;
        case 40:
            D_80128744[port] = count;
            break;
        }
    }
}

extern u8 func_8005D92C(s32 index);

extern void GbSave_TruncateGen1RecordCount(s32, s32, s32, s32);
extern void GbSave_TruncateGsRecordCount(s32, s32, s32, s32);
extern void GbSave_TruncateCrystalRecordCount(s32, s32, s32, s32);
void func_8005D2BC(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    switch (func_8005D92C(arg1)) {
    case 1:
    case 2:
    case 3:
    case 4:
        GbSave_TruncateGen1RecordCount(arg0, arg1, arg2, arg3);
        break;
    case 5:
    case 6:
        GbSave_TruncateGsRecordCount(arg0, arg1, arg2, arg3);
        break;
    case 7:
        GbSave_TruncateCrystalRecordCount(arg0, arg1, arg2, arg3);
        break;
    }
}

extern s32 GbSave_GetRecordCapacity(s32);
extern s32 func_8005CC14(s32 arg0, s32 arg1, s32 arg2);
void func_8005D348(s32 arg0, s32 arg1, s32 arg2)
{
    u8 *data;
    s32 count;

    data = ((unk_D_801285D0 *)D_801285D0)[arg1].unk_00;
    count = func_8005CC14(arg0, arg1, arg2);
    if (count < GbSave_GetRecordCapacity(arg0)) {
        count++;
        switch (arg0) {
            case 0x20:
                data[0x9AC] = count;
                data[count + 0x9AD] = 0xFF;
                break;
            case 0x21:
                func_8005C060(arg1, arg2, count);
                break;
            case 0x22:
                data[0x266] = count;
                data[count * 2 + 0x267] = 0xFF;
                break;
            case 0x23:
                break;
        }
    }
}

extern s32 GbSave_GetRecordCapacity(s32);
extern s32 GbSave_GetGsRecordCount(s32, s32, s32);
void func_8005D418(s32 arg0, s32 arg1, s32 arg2) {
    u8 *base = ((GbSavePortView *)D_80128570)[arg1].save_data.p;
    unk_func_8005DF98_mail *data = (unk_func_8005DF98_mail *)((GbSavePortView *)D_80128570)[arg1].unk_68;
    s32 result = GbSave_GetGsRecordCount(arg0, arg1, arg2);
    if (result < GbSave_GetRecordCapacity(arg0)) {
        result++;
        switch (arg0) {
        case 0x20:
            base[0x88A] = result;
            base[result + 0x88B] = 0xFF;
            break;
        case 0x21:
            func_8005C060(arg1, arg2, result);
            break;
        case 0x22:
            base[0x47E] = result;
            base[result * 2 + 0x47F] = 0xFF;
            break;
        case 0x24:
            data->unk_40B = result;
            break;
        }
    }
}

extern s32 GbSave_GetCrystalRecordCount(s32 selector, s32 port, s32 box);
extern s32 GbSave_GetRecordCapacity(s32 selector);
void GbSave_IncrementCrystalRecordCount(s32 selector, s32 port, s32 box) {
    u8 *data = ((GbSavePortView *)D_80128570)[port].save_data.p;
    u8 *mail = ((GbSavePortView *)D_80128570)[port].unk_68;
    s32 count;

    count = GbSave_GetCrystalRecordCount(selector, port, box);
    if (count < GbSave_GetRecordCapacity(selector)) {
        count++;
        switch (selector) {
        case 32:
            data[2149] = count;
            data[2150 + count] = 0xFF;
            break;
        case 33:
            func_8005C060(port, box, count);
            break;
        case 34:
            data[1151] = count;
            data[1152 + count * 2] = 0xFF;
            break;
        case 35:
        case 37:
            break;
        case 36:
            mail[1035] = count;
            break;
        case 38:
            ((u8 *)D_80128730[port])[1] = count;
            break;
        case 39:
            ((u8 *)D_80128730[port])[0] = count;
            break;
        }
    }
}

extern u8 func_8005D92C(s32 index);

extern void func_8005D348(s32, s32, s32);
extern void func_8005D418(s32, s32, s32);
extern void GbSave_IncrementCrystalRecordCount(s32, s32, s32);
void func_8005D610(s32 arg0, s32 arg1, s32 arg2) {
    s32 state = func_8005D92C(arg1);
    switch (state) {
    case 1:
    case 2:
    case 3:
    case 4:
        func_8005D348(arg0, arg1, arg2);
        break;
    case 5:
    case 6:
        func_8005D418(arg0, arg1, arg2);
        break;
    case 7:
            GbSave_IncrementCrystalRecordCount(arg0, arg1, arg2);
        break;
    }
}

extern void func_8005C7D0(u8 *, s32, s32);
extern void func_8005C8D8(u8 *, s32, s32);
extern s32 func_8005CF20(s32 arg0, s32 arg1, s32 arg2);
s32 GbSave_ReadRecord(s32 selector, s32 port, s32 box, s32 slot, s32 output) {
    s32 result = 0;

    if (slot < func_8005CF20(selector, port, box)) {
        switch (selector) {
        case 32:
            func_8005B6F0((u8 *)output, port, slot);
            break;
        case 33:
            func_8005BCF0(output, port, box, slot);
            break;
        case 34:
            func_8005C22C(output, port, slot);
            break;
        case 35:
            func_8005C614(output, port);
            break;
        case 36:
            func_8005C7D0((u8 *)output, port, slot);
            break;
        case 37:
            func_8005C8D8((u8 *)output, port, slot);
            break;
        case 38:
        case 39:
        case 40:
            break;
        }
        result = 1;
    }
    return result;
}

extern s32 GbSave_GetRecordCapacity(s32 selector);
extern s32 func_8005CF20(s32 arg0, s32 arg1, s32 arg2);
s32 GbSave_WriteRecord(s32 selector, s32 port, s32 box, s32 slot, s32 input) {
    s32 result = 0;
    s32 capacity;
    s32 count;

    capacity = GbSave_GetRecordCapacity(selector);
    count = func_8005CF20(selector, port, box);
    if (slot < count || (slot == count && slot < capacity)) {
        switch (selector) {
        case 32:
            func_8005BA00(input, port, slot);
            break;
        case 33:
            func_8005BECC(input, port, box, slot);
            break;
        case 34:
            func_8005C394(input, port, slot);
            break;
        case 35:
            func_8005C750(input, port);
            break;
        case 36:
            func_8005C880(input, port, slot);
            break;
        case 37:
            func_8005C988(input, port, slot);
            break;
        case 38:
        case 39:
        case 40:
            break;
        }
        if (slot == count) {
            func_8005D610(selector, port, box);
        }
        result = 1;
    }
    return result;
}


s32 func_8005D8C0(void) {
    return D_80128748;
}

extern u8 D_80128575[]; u8 func_8005D8CC(s32 index) { return D_80128575[index * 112]; }

s32 GbSave_GetPortAvailability(s32 arg0) {
    s32 mask = 1 << arg0;
    if (!(D_8012874C & mask)) {
        return 1;
    }
    if (!(D_8012874D & mask)) {
        return 2;
    }
    return 0;
}

extern u8 D_80128574[]; u8 func_8005D92C(s32 index) { return D_80128574[index * 112]; }

extern u8 D_801285B8[]; u8 func_8005D948(s32 index) { return D_801285B8[index * 112]; }

extern void _bzero(s32, s32);
extern s32 func_8005DA1C(s32 arg0);
s32 func_8005D964(s32 arg0) {
    if ((((GbSavePortView *)D_80128570)[arg0].flags & 1) == 0) {
        return 0;
    }
    ((GbSavePortView *)D_80128570)[arg0].trainer_id = func_8005DA1C(arg0);
    func_8005DC48(arg0, (s32)((GbSavePortView *)D_80128570)[arg0].trainer_name);
    _bzero((s32)((GbSavePortView *)D_80128570)[arg0].reserved_5E, 2);
    return 1;
}

void func_8005D9E0(s32 arg0, void *arg1) {
    unk_func_8005D9E0 *dst = (unk_func_8005D9E0 *)arg1;
    unk_func_8005D9E0 *src = (unk_func_8005D9E0 *)&((GbSavePortView *)D_80128570)[arg0].trainer_id;
    dst->unk_00 = src->unk_00;
    dst->unk_08 = src->unk_08;
}

s32 func_8005DA1C(s32 arg0)
{
    if ((((GbSavePortView *)D_80128570)[arg0].flags & 1) == 0)
    {
        return -1;
    }
    switch (func_8005D92C(arg0))
    {
        case 1:
        case 2:
        case 3:
        case 4:
            return func_80060A4C(((GbSavePortView *)D_80128570)[arg0].save_data.p + 0x85);
        case 5:
        case 6:
            return func_80060A4C(((GbSavePortView *)D_80128570)[arg0].save_data.p + 9);
        case 7:
            return func_80060A4C(((GbSavePortView *)D_80128570)[arg0].save_data.p + 9);
    }
}

extern u8 func_8005D92C(s32 index);
extern void func_80060A84(u8 *arg0, s32 arg1);

/* Writes trainer ID arg1 (big-endian) into the cached save: Gen 1 SRAM 0x2605 (pokered wPlayerID), Gen 2 0x2009
 * (wPlayerID). Called by func_8F8013FC in the debug Pokemon editor (//@src/fragments/debug_pokemon_editor/fragment77_code.c). */
void GbSave_SetTrainerId(s32 arg0, u16 arg1) {
    if ((((GbSavePortView *)D_80128570)[arg0].flags & 1) != 0) {
        switch (func_8005D92C(arg0)) {
            case 1: case 2: case 3: case 4:
                func_80060A84(((GbSavePortView *)D_80128570)[arg0].save_data.p + 0x85, arg1);
                break;
            case 5: case 6:
                func_80060A84(((GbSavePortView *)D_80128570)[arg0].save_data.p + 0x9, arg1);
                break;
            case 7:
                func_80060A84(((GbSavePortView *)D_80128570)[arg0].save_data.p + 0x9, arg1);
                break;
        }
    }
}

extern u8 func_8005D92C(s32 index);
extern u16 func_80060A4C(const u8* arg0);

s32 func_8005DB84(s32 port) {
    s32 result = -1;

    if (((GbSavePortView *)D_80128570)[port].flags & 1) {
        switch (func_8005D92C(port)) {
            case 1:
            case 2:
            case 3:
            case 4:
                result = func_80060A4C(((GbSavePortView *)D_80128570)[port].save_data.p + 0x2CC) >> 8;
                if (result & 0x80) {
                    result = (result & 0x7F) + 1;
                } else {
                    result = 0;
                }
                break;
            case 5:
            case 6:
                result = ((GbSavePortView *)D_80128570)[port].save_data.p[0x724] + 1;
                break;
            case 7:
                result = ((GbSavePortView *)D_80128570)[port].save_data.p[0x700] + 1;
                break;
        }
    }
    return result;
}

extern u8 func_8005D92C(s32 index);
extern void func_80060E48(void *arg0, void *arg1);
s32 func_8005DC48(s32 arg0, s32 arg1) {
    if ((((GbSavePortView *)D_80128570)[arg0].flags & 1) == 0) {
        return 0;
    }
    switch (func_8005D92C(arg0)) {
        case 1: case 2: case 3: case 4:
            func_80060E48((void *)arg1, ((GbSavePortView *)D_80128570)[arg0].save_data.p + 0x18);
            break;
        case 5: case 6:
            func_80060E48((void *)arg1, ((GbSavePortView *)D_80128570)[arg0].save_data.p + 0xB);
            break;
        case 7:
            func_80060E48((void *)arg1, ((GbSavePortView *)D_80128570)[arg0].save_data.p + 0xB);
            break;
        default:
            return 0;
    }
}

extern u8 func_8005D92C(s32 index);
extern u8 *func_80060EC8(void *, void *);

#ifdef CC_CHECK
#define RETURN_NO_VALUE return 0
#else
#define RETURN_NO_VALUE return
#endif
s32 func_8005DD14(s32 arg0, void *arg1) {
    if ((((GbSavePortView *)D_80128570)[arg0].flags & 1) == 0) {
        return 0;
    }
    switch (func_8005D92C(arg0)) {
        case 1: case 2: case 3: case 4:
            func_80060EC8(((GbSavePortView *)D_80128570)[arg0].save_data.p + 0x18, arg1);
            RETURN_NO_VALUE;
        case 5: case 6:
            func_80060EC8(((GbSavePortView *)D_80128570)[arg0].save_data.p + 0xB, arg1);
            RETURN_NO_VALUE;
        case 7:
            func_80060EC8(((GbSavePortView *)D_80128570)[arg0].save_data.p + 0xB, arg1);
            RETURN_NO_VALUE;
    }
    return 0;
}
#undef RETURN_NO_VALUE

extern u8 D_80128570[]; s32 func_8005DDD4(s32 index) { return (((GbSavePortView *)D_80128570)[index].flags & 0x100) != 0; }

extern u8 D_80128570[]; s32 func_8005DDF8(s32 index) { return (((GbSavePortView *)D_80128570)[index].flags & 0x200) != 0; }

extern u8 D_80128570[]; s32 func_8005DE1C(s32 index) { return (((GbSavePortView *)D_80128570)[index].flags & 0x200000) != 0; }

extern u8 D_80128570[]; s32 func_8005DE44(s32 index) { return (((GbSavePortView *)D_80128570)[index].flags & 0x400) != 0; }

extern u8 D_80128570[]; s32 func_8005DE68(s32 index) { return (((GbSavePortView *)D_80128570)[index].flags & 0x1000) != 0; }

extern u8 D_80128570[]; s32 func_8005DE8C(s32 index) { return !((((GbSavePortView *)D_80128570)[index].flags & 0x2000) != 0); }

extern u8 D_80128570[]; s32 func_8005DEB4(s32 index) { return (((GbSavePortView *)D_80128570)[index].flags & 0x800) != 0; }

extern u8 D_80128570[]; s32 func_8005DED8(s32 index) { return (((GbSavePortView *)D_80128570)[index].flags & 0x4000) != 0; }

extern u8 D_80128570[]; s32 func_8005DEFC(s32 index) { return (((GbSavePortView *)D_80128570)[index].flags & 0x8000) != 0; }

extern u8 D_80128570[]; s32 func_8005DF20(s32 index) { return (((GbSavePortView *)D_80128570)[index].flags & 0x40000) != 0; }

extern u8 D_80128570[]; s32 func_8005DF48(s32 index) { return (((GbSavePortView *)D_80128570)[index].flags & 0x80000) != 0; }

extern u8 D_80128570[]; s32 func_8005DF70(s32 index) { return (((GbSavePortView *)D_80128570)[index].flags & 0x100000) != 0; }

/* Returns the byte at offset 0x5E4 of the port's SRAM bank-0 buffer (SRAM 0xABE4, pokecrystal sBackupMysteryGiftItem)
 * when that buffer is loaded, else 0. Called by func_881024F8 in the Pokemon Lab (//@src/fragments/pokemon_lab/fragment30_16D4F0.c). */
u8 func_8005DF98(s32 i) {
    GbSavePortView *p = &((GbSavePortView *)D_80128570)[i];
    u8 r = 0;
    if (p->flags & 2)
        r = ((unk_func_8005DF98_mail *)p->unk_68)->unk_5E4;
    return r;
}

extern void func_8005F9CC(s32, u16);
extern void func_8005F9F4(s32, u16);
void func_8005DFD4(s32 arg0, u8 arg1)
{
  GbSavePortView *rec = &((GbSavePortView *)D_80128570)[arg0];
  if (rec->flags & 2)
  {
    s32 t0 = (s32)rec->unk_68;
    ((unk_func_8005DF98_mail *)rec->unk_68)->unk_5E4 = arg1;
    if (arg1 == 0)
    {
      func_8005F9CC(arg0, 0x711);
    }
    else
    {
      func_8005F9F4(arg0, 0x711);
    }
  }
}

u8 func_8005E03C(s32 arg0) {
    GbSavePortView *entry = &((GbSavePortView *)D_80128570)[arg0];
    if (entry->flags & 2) {
        return ((unk_func_8005DF98_mail *)entry->unk_68)->unk_5E5;
    }
    return 0;
}

void func_8005E07C(s32 arg0, u8 arg1) { GbSavePortView *entry = &((GbSavePortView *)D_80128570)[arg0]; if ((entry->flags & 2) != 0) ((unk_func_8005DF98_mail *)entry->unk_68)->unk_5E5 = arg1; }

extern void func_80060A84(u8* arg0, s32 arg1);
void func_8005E0BC(s32 arg0, u8 arg1, u16 arg2) {
    GbSavePortView *entry = &((GbSavePortView *)D_80128570)[arg0];
    u8 index = arg1;
    u16 value = arg2;
    if ((entry->flags & 2) != 0 && index < 5) {
        func_80060A84(entry->unk_68 + index * 2 + 0x5E6, value);
    }
}

extern u16 func_80060A4C(const u8 *);
s32 GbSave_IsGiftTrainerUnrecorded(s32 index, u16 value) {
    GbSavePortView *record = &((GbSavePortView *)D_80128570)[index];
    u8 count;
    s32 result = 0;
    s32 i;

    if ((record->flags & 2) != 0) {
        count = ((unk_func_8005DF98_mail *)record->unk_68)->unk_5E5;
        if (count != 0xFF) {
            result = 1;
            for (i = 0; i < count; i++) {
                if (value == func_80060A4C(record->unk_68 + i * 2 + 0x5E6)) {
                    result = 0;
                    break;
                }
            }
        }
    }
    return result;
}

void func_8005E1F0(u8 arg0, void *arg1) {
    typedef struct { u8 bytes[0x32]; } Copy32;
    GbSavePortView *entry;

    entry = &((GbSavePortView *)D_80128570)[arg0];
    ((unk_func_8005DF98_mail *)entry->unk_68)->unk_5FD = 1;
    *(Copy32 *)((unk_func_8005DF98_mail *)entry->unk_68)->unk_5FE = *(Copy32 *)arg1;
}

/* Copies 3 bytes from SRAM 0xABFA (pokecrystal sMysteryGiftTimer and the byte after it) of the cartridge in port arg0
 * into arg1. Called by func_81C007A4 (//@src/fragments/mystery_gift_support/fragment88_code.c). */
void GbSave_GetMysteryGiftTimer(u8 arg0, void *arg1) {
    s32 idx = arg0;
    _bcopy(((unk_D_801285D0 *)D_801285D8)[idx].unk_00 + 0x5FA, arg1, 3);
}

/* Writes 3 bytes from arg1 back to SRAM 0xABFA (sMysteryGiftTimer) in the port's bank-0 buffer.
 * Called by func_81C007A4 (//@src/fragments/mystery_gift_support/fragment88_code.c). */
void GbSave_SetMysteryGiftTimer(u8 arg0, void *arg1) {
    _bcopy(arg1, ((unk_D_801285D0 *)D_801285D8)[arg0].unk_00 + 0x5FA, 3);
}

/* If the port's main save is loaded, copies its version, cached checksum low byte and trainer ID into arg1 and
 * returns 1; else returns 0. No caller found in code or data. */
s32 func_8005E304(s32 arg0, void *arg1) {
    s32 temp_v1;
    GbSavePortView *temp_v0;
    unk_func_8005E304_arg1 *dst;

    temp_v0 = &((GbSavePortView *)D_80128570)[arg0];
    dst = (unk_func_8005E304_arg1 *)arg1;
    temp_v1 = (temp_v0->flags & 1) != 0;
    if (temp_v1 != 0) {
        dst->unk_00 = temp_v0->version;
        dst->unk_01 = (s8)temp_v0->unk_06;
        dst->unk_02 = temp_v0->trainer_id;
    }
    return temp_v1;
}

void func_8005E350(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    s32 index;

    while (arg1-- > 0) {
        index = (arg3 ? *(u8 *)arg2 : Species_FromInternalIndex(*(u8 *)arg2)) - 1;
        if (index < (arg3 ? 251 : 151)) {
            ((u8 *)arg0)[index / 8] |= 1 << (index % 8);
        }
        arg2++;
    }
}

void GbSave_BuildGen1SpeciesBitmap(s32 port) {
    u8 *save;
    u8 *boxes;
    s32 bitmap;
    s32 offset;
    u8 *second_bank;
    boxes = ((GbSavePortView *)D_80128570)[port].unk_64;
    save = ((GbSavePortView *)D_80128570)[port].save_data.p;
    second_bank = ((GbSavePortView *)D_80128570)[port].unk_64 + 6752;
    bitmap = (s32)((GbSavePortView *)D_80128570)[port].unk_08;
    _bzero(bitmap, 32);
    func_8005E350(bitmap, save[2476], (s32)(save + 2477), 0);
    func_8005E350(bitmap, save[2880], (s32)(save + 2881), 0);
    for (offset = 0; offset != 6732; offset += 1122) {
        func_8005E350(bitmap, boxes[offset], (s32)(boxes + offset + 1), 0);
        func_8005E350(bitmap, second_bank[offset], (s32)(second_bank + offset + 1), 0);
    }
}

extern void func_8005E350(s32, s32, s32, s32);
/* Adds the species of every Pokemon in the 14 cached Gold/Silver/Crystal PC boxes (7 per bank, 0x450 bytes each)
 * to species bitmap arg1. Called by GbSave_BuildGsSpeciesBitmap and GbSave_BuildCrystalSpeciesBitmap. */
void GbSave_AddGen2BoxSpeciesToBitmap(u8 arg0, s32 arg1) {
    u8 *base;
    s32 offset;
    s32 saved_arg1;
    s32 limit;
    s32 address1;
    s32 address2;

    base = ((unk_D_801285D0 *)D_801285D4)[arg0].unk_00;
    offset = 0;
    saved_arg1 = arg1;
    limit = 0x1E30;
    address1 = (s32)base + 1;
    address2 = (s32)base + 0x2001;
    do {
        func_8005E350(saved_arg1, base[offset], address1, 1);
        func_8005E350(saved_arg1, base[offset + 0x2000], address2, 1);
        offset += 0x450;
        address1 += 0x450;
        address2 += 0x450;
    } while (offset != limit);
}

extern void _bzero(s32, s32);
extern void func_8005E350(s32, s32, s32, s32);
extern void GbSave_AddGen2BoxSpeciesToBitmap(u8, s32);
/* Gold/Silver version of GbSave_BuildGen1SpeciesBitmap: clears the port's 0x20-byte species bitmap and sets a bit
 * for every species in the party (0x288A) and the PC boxes. Called by func_8005E6B8. */
void GbSave_BuildGsSpeciesBitmap(s32 arg0) {
    s32 sp1C;
    u8 *sp20;

    sp20 = ((GbSavePortView *)D_80128570)[arg0].save_data.p;
    sp1C = (s32)((GbSavePortView *)D_80128570)[arg0].unk_08;
    _bzero(sp1C, 0x20);
    func_8005E350(sp1C, sp20[0x88A], (s32)(sp20 + 0x88B), 1);
    GbSave_AddGen2BoxSpeciesToBitmap((u8)arg0, sp1C);
}

/* Crystal version of GbSave_BuildGsSpeciesBitmap (party at 0x2865). Called by func_8005E6B8. */
void GbSave_BuildCrystalSpeciesBitmap(s32 arg0) {
    s32 sp1C;
    u8 *sp20;

    sp20 = ((GbSavePortView *)D_80128570)[arg0].save_data.p;
    sp1C = (s32)((GbSavePortView *)D_80128570)[arg0].unk_08;
    _bzero(sp1C, 0x20);
    func_8005E350(sp1C, sp20[0x865], (s32)(sp20 + 0x866), 1);
    GbSave_AddGen2BoxSpeciesToBitmap((u8)arg0, sp1C);
}

extern u8 func_8005D92C(s32 index);
void func_8005E6B8(s32 arg0) {
    switch (func_8005D92C(arg0)) {
        case 1: case 2: case 3: case 4:
            GbSave_BuildGen1SpeciesBitmap(arg0);
            break;
        case 5: case 6:
            GbSave_BuildGsSpeciesBitmap(arg0);
            break;
        case 7:
            GbSave_BuildCrystalSpeciesBitmap(arg0);
            break;
    }
}

// Counts how many of three bit arrays have bit (arg1 - 1) set: two inside the buffer at
// *(D_801285D0 + arg0 * 112), chosen by the func_8005D92C result, and one in the
// D_80128570 + arg0 * 112 record at +8. Bits past limit count as 0.
s32 func_8005E728(s32 arg0, s32 arg1) {
    u8 *first;
    u8 *second;
    s32 index;
    u8 limit;

    switch (func_8005D92C(arg0)) {
        case 1:
        case 2:
        case 3:
        case 4:
            first = ((unk_D_801285D0 *)D_801285D0)[arg0].unk_00 + 0x23;
            second = ((unk_D_801285D0 *)D_801285D0)[arg0].unk_00 + 0x36;
            limit = 151;
            break;
        case 5:
        case 6:
            first = ((unk_D_801285D0 *)D_801285D0)[arg0].unk_00 + 0xA4C;
            second = ((unk_D_801285D0 *)D_801285D0)[arg0].unk_00 + 0xA6C;
            limit = 251;
            break;
        case 7:
            first = ((unk_D_801285D0 *)D_801285D0)[arg0].unk_00 + 0xA27;
            second = ((unk_D_801285D0 *)D_801285D0)[arg0].unk_00 + 0xA47;
            limit = 251;
            break;
    }

    if (arg1 > 0 && limit >= arg1) {
        index = (arg1 - 1) / 8;
        return ((first[index] >> ((arg1 - 1) % 8)) & 1) + ((second[index] >> ((arg1 - 1) % 8)) & 1) +
               (((D_80128570 + 8 + arg0 * 112)[index] >> ((arg1 - 1) % 8)) & 1);
    }
    return 0;
}

void GbSave_SetSeenOwnedBits(s32 port, s32 species, u16 dvs, s32 discovery_state) {
    u8 *owned;
    u8 *seen;
    s32 species_mask;
    u8 *unown_forms;
    u8 *first_unown_form;
    u8 unown_form;
    s32 form_index;
    u8 species_limit;
    s32 byte_index;
    s32 form_result;
    /* The local holds the port index first, then its native descriptor address. */
    s32 port_record;
    port_record = port;
    switch (func_8005D92C(port_record)) {
        case 1:
        case 2:
        case 3:
        case 4:
            owned = *(u8 **)(D_801285D0 + port_record * 112) + 35;
            seen = *(u8 **)(D_801285D0 + port_record * 112) + 54;
            species_limit = 151;
            break;
        case 5:
        case 6:
            owned = *(u8 **)(D_801285D0 + port_record * 112) + 2636;
            seen = *(u8 **)(D_801285D0 + port_record * 112) + 2668;
            unown_forms = *(u8 **)(D_801285D0 + port_record * 112) + 2700;
            first_unown_form = *(u8 **)(D_801285D0 + port_record * 112) + 2727;
            species_limit = 251;
            break;
        case 7:
            owned = *(u8 **)(D_801285D0 + port_record * 112) + 2599;
            seen = *(u8 **)(D_801285D0 + port_record * 112) + 2631;
            unown_forms = *(u8 **)(D_801285D0 + port_record * 112) + 2663;
            first_unown_form = *(u8 **)(D_801285D0 + port_record * 112) + 2690;
            species_limit = 251;
            break;
    }
    if (species > 0 && species_limit >= species) {
        port_record = (s32)(D_80128570 + port_record * 112);
        byte_index = (species - 1) / 8;
        if (discovery_state > 0) {
            seen[byte_index] |= (species_mask = 1 << ((species - 1) % 8));
        } else {
            seen[byte_index] &= ~(species_mask = 1 << ((species - 1) % 8));
        }
        if (discovery_state >= 2) {
            owned[byte_index] |= species_mask;
        } else {
            owned[byte_index] &= ~species_mask;
        }
        if (discovery_state >= 3) {
            *(u8 *)(port_record + byte_index + 8) |= species_mask;
        } else {
            *(u8 *)(port_record + byte_index + 8) &= ~species_mask;
        }
        if ((species - 1) == 200) {
            form_result = func_80064520((u16)dvs);
            unown_form = (u8)form_result;
            if (*first_unown_form == 0) {
                *first_unown_form = form_result;
            }
            for (form_index = 0; form_index < 26; form_index++) {
                if (unown_forms[form_index] == unown_form) {
                    break;
                }
                if (unown_forms[form_index] == 0) {
                    unown_forms[form_index] = unown_form;
                    break;
                }
            }
        }
    }
}

// Count set species flags in the first count bits of a saved bitmap.
s32 GbSave_CountBitmapBits(u8 *data, u8 count) {
    s32 result = 0;
    s32 i;
    for (i = 0; i < count; i++) {
        result += (data[i / 8] >> (i % 8)) & 1;
    }
    return result;
}

extern u8 func_8005D92C(s32 index);

// Forward the saved bitmap count consumed by func_88308080.
//@src/fragments/32/fragment32_1B9390.c
s32 func_8005ECA4(s32 arg0) {
    u8 *address;
    u8 value;

    switch (func_8005D92C(arg0)) {
    case 1:
    case 2:
    case 3:
    case 4:
        address = ((unk_D_801285D0 *)D_801285D0)[arg0].unk_00 + 0x36;
        value = 0x97;
        break;
    case 5:
    case 6:
        address = ((unk_D_801285D0 *)D_801285D0)[arg0].unk_00 + 0xA6C;
        value = 0xFB;
        break;
    case 7:
        address = ((unk_D_801285D0 *)D_801285D0)[arg0].unk_00 + 0xA47;
        value = 0xFB;
        break;
    }
    return GbSave_CountBitmapBits(address, value);
}

extern u8 func_8005D92C(s32 index);

// Forward the saved bitmap count consumed by func_88308080.
//@src/fragments/32/fragment32_1B9390.c
s32 func_8005ED78(s32 arg0) {
    u8 *address;
    u8 value;

    switch (func_8005D92C(arg0)) {
    case 1:
    case 2:
    case 3:
    case 4:
        address = ((unk_D_801285D0 *)D_801285D0)[arg0].unk_00 + 0x23;
        value = 0x97;
        break;
    case 5:
    case 6:
        address = ((unk_D_801285D0 *)D_801285D0)[arg0].unk_00 + 0xA4C;
        value = 0xFB;
        break;
    case 7:
        address = ((unk_D_801285D0 *)D_801285D0)[arg0].unk_00 + 0xA27;
        value = 0xFB;
        break;
    }
    return GbSave_CountBitmapBits(address, value);
}


// Forward the saved bitmap count consumed by func_88308080.
//@src/fragments/32/fragment32_1B9390.c
s32 func_8005EE4C(s32 arg0) {
    return GbSave_CountBitmapBits(((GbSavePortView *)D_80128570)[arg0].unk_08, 0xFB);
}

extern void func_8004C594(s32, s32);
extern void GbText_DecodeName8(void *, void *);
/* Writes the name of PC box arg1 to arg2 and returns arg2 (NULL with no save loaded): Gen 1 builds the box label
 * through the text system, Gen 2 copies the 9-byte name from SRAM 0x2727 (Gold/Silver) or 0x2703 (Crystal).
 * Called by the Lab PC, Pokemon Lab, Trade Machine and debug Pokemon editor fragments. */
void *GbSave_GetBoxName(s32 arg0, s32 arg1, void *arg2) {
    if ((((GbSavePortView *)D_80128570)[arg0].flags & 1) == 0) {
        return 0;
    }
    switch (func_8005D92C(arg0)) {
        case 1:
        case 2:
        case 3:
        case 4:
            func_8004C594(2, arg1 + 1);
            func_8004C8A0(arg2, 0x12, 0x41, 0);
            break;
        case 5:
        case 6:
            GbText_DecodeName8(arg2, ((GbSavePortView *)D_80128570)[arg0].save_data.p + arg1 * 9 + 0x727);
            break;
        case 7:
            GbText_DecodeName8(arg2, ((GbSavePortView *)D_80128570)[arg0].save_data.p + arg1 * 9 + 0x703);
            break;
    }
    return arg2;
}

extern void func_80060F38(void *, void *);
extern u8 func_8005D92C(s32 index);
s32 GbSave_WriteGen2BoxName(s32 port, s32 box, void *text) {
    s32 result = 0;

    if ((((GbSavePortView *)D_80128570)[port].flags & 1) == 0) {
        return 0;
    }
    switch ((u32)func_8005D92C(port)) {
    case 5:
    case 6:
        func_80060F38(((GbSavePortView *)D_80128570)[port].save_data.p + box * 9 + 1831, text);
        result = 1;
        break;
    case 7:
        func_80060F38(((GbSavePortView *)D_80128570)[port].save_data.p + box * 9 + 1795, text);
        result = 1;
        break;
    }
    return result;
}

extern void GbSave_ResetPortCache(u8);
void func_8005F04C(u8 port) {
    u32 mask = ~(1 << port);

    D_8012874C &= mask;
    D_8012874D &= mask;
    D_80128748 &= mask;
    GbSave_ResetPortCache(port);
}

extern void GbSave_ResetPortCache(u8);
void func_8005F0B8(u8 port) {
    u32 mask = ~(1 << port);

    D_8012874D &= mask;
    D_80128748 &= mask;
    GbSave_ResetPortCache(port);
}

extern void GbSave_ResetPortCache(u8 port);
void GbSave_ResetPortState(u8 port) {
    D_80128748 &= ~(1U << port);
    GbSave_ResetPortCache(port);
    if ((D_8012874D & (1U << port)) == 0) {
        return;
    }
    ((GbSavePortView *)D_80128570)[port].state = 2;
}

extern s32 GbPak_ReadClock(u8, u16 *, u8 *, u8 *, u8 *);
extern s32 GbPak_ReadCommand(s32, u8 *, s32, s32);
extern s32 func_80057A80(s32 arg0);
s32 GbSave_ReadRtcTime(u8 port, u16 *days, u8 *hours, u8 *minutes, u8 *seconds, u8 add_saved_time) {
    u8 days_delta;
    u8 hours_delta;
    u8 minutes_delta;
    u8 seconds_delta;
    u8 block[32];
    s32 result = 1;
    s32 read_status;
    if (D_80128748 & (1 << port)) {
        if (((GbSavePortView *)D_80128570)[port].state == 0 && func_80057A80(port) == 0) {
            func_8005B140(port);
            read_status = GbPak_ReadClock(port, days, hours, minutes, seconds);
            if (read_status == 0) {
                if (*days & 0xC000) {
                    result = 2;
                } else {
                    if (add_saved_time != 0) {
                        if (((GbSavePortView *)D_80128570)[port].flags & 1) {
                            days_delta = ((GbSavePortView *)D_80128570)[port].save_data.p[68];
                            hours_delta = ((GbSavePortView *)D_80128570)[port].save_data.p[69];
                            minutes_delta = ((GbSavePortView *)D_80128570)[port].save_data.p[70];
                            seconds_delta = ((GbSavePortView *)D_80128570)[port].save_data.p[71];
                        } else {
                            if (GbPak_ReadCommand(port, block, 0x2020, sizeof(block)) != 0) {
                                Game_ShutdownAndLoadFragment(port, 2);
                            }
                            days_delta = block[11];
                            hours_delta = block[12];
                            minutes_delta = block[13];
                            seconds_delta = block[14];
                        }
                        *seconds += seconds_delta;
                        if (*seconds >= 60) {
                            *seconds -= 60, minutes_delta++;
                        }
                        *minutes += minutes_delta;
                        if (*minutes >= 60) {
                            *minutes -= 60, hours_delta++;
                        }
                        *hours += hours_delta;
                        if (*hours >= 24) {
                            *hours -= 24, days_delta++;
                        }
                        *days += days_delta;
                    }
                    result = 0;
                }
            }
            GbSave_RequirePakPresent(port);
        }
    }
    return result;
}

s32 GbSave_ReadRtcTimeWithSavedOffset(u8 port, u16 *days, u8 *hours, u8 *minutes, u8 *seconds) {
    return GbSave_ReadRtcTime(port, days, hours, minutes, seconds, 1);
}

void func_8005F3B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    GbSave_ReadRtcTime(arg0 & 0xFF, arg1, arg2, arg3, arg4, 0);
}

extern s32 GbPak_WriteClock(u8, u16, u8, u8, u8);
extern s32 GbPak_ReadCommand(s32, u8 *, s32, s32);
extern s32 func_80057A80(s32 arg0);
s32 GbSave_WriteRtcTime(u8 port, u16 days, u8 hours, u8 minutes, u8 seconds, u8 subtract_saved_time) {
    u8 days_delta;
    u8 hours_delta;
    u8 minutes_delta;
    u8 seconds_delta;
    s16 adjusted_days;
    s16 adjusted_hours;
    s16 adjusted_minutes;
    s16 adjusted_seconds;
    u8 block[32];
    s32 result = 1;
    GbSavePortView *record;
    if (D_80128748 & (1 << port)) {
        record = &((GbSavePortView *)D_80128570)[port];
        if (record->state == 0 && func_80057A80(port) == 0) {
            func_8005B140(port);
            if (subtract_saved_time != 0) {
                if (record->flags & 1) {
                    days_delta = record->save_data.p[68];
                    hours_delta = record->save_data.p[69];
                    minutes_delta = record->save_data.p[70];
                    seconds_delta = record->save_data.p[71];
                } else {
                    if (GbPak_ReadCommand(port, block, 0x2020, sizeof(block)) != 0) {
                        Game_ShutdownAndLoadFragment(port, 2);
                    }
                    days_delta = block[11];
                    hours_delta = block[12];
                    minutes_delta = block[13];
                    seconds_delta = block[14];
                }
                adjusted_minutes = adjusted_hours = adjusted_days = 0;
                if ((adjusted_seconds = seconds - seconds_delta) < 0) {
                    adjusted_seconds += 60;
                    adjusted_minutes = -1;
                }
                adjusted_minutes = adjusted_minutes + minutes - minutes_delta;
                if (adjusted_minutes < 0) {
                    adjusted_minutes += 60;
                    adjusted_hours = -1;
                }
                adjusted_hours = adjusted_hours + hours - hours_delta;
                if (adjusted_hours < 0) {
                    adjusted_hours += 24;
                    adjusted_days = -1;
                }
                adjusted_days = adjusted_days + days - days_delta;
                if (adjusted_days < 0) {
                    return 1;
                }
            } else {
                adjusted_seconds = seconds;
                adjusted_minutes = minutes;
                adjusted_hours = hours;
                adjusted_days = days;
            }
            if (GbPak_WriteClock(port, (u16)adjusted_days, (u8)adjusted_hours, (u8)adjusted_minutes, (u8)adjusted_seconds) == 0) { result = 0; }
            GbSave_RequirePakPresent(port);
        }
    }
    return result;
}

extern s32 GbSave_WriteRtcTime(u8, u16, u8, u8, u8, u8);
s32 GbSave_SetRelativeRtcTime(u8 port, u16 days, u8 hours, u8 minutes, u8 seconds) {
    return GbSave_WriteRtcTime(port, days, hours, minutes, seconds, 1);
}

extern s32 GbSave_WriteRtcTime(u8, u16, u8, u8, u8, u8);
void func_8005F620(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4) {
    GbSave_WriteRtcTime(arg0 & 0xFF, arg1 & 0xFFFF, arg2 & 0xFF, arg3 & 0xFF, (s32) arg4, 0);
}

/* Reads (arg2 0), sets (1) or clears (2) flag arg1 (< 0x50) of the bitfield at SRAM 0xABF0 (pokecrystal
 * sMysteryGiftDecorationsReceived) in the port's bank-0 buffer. Returns the flag for reads, 1 when done, 0 otherwise.
 * Called by func_8005F790, func_8005F7B8 and GbSave_ClearGiftDecorationFlag. */
s32 GbSave_AccessGiftDecorationFlag(s32 arg0, u8 arg1, u8 arg2)
{
    GbSavePortView *record;
    u8 *ptr;
    s32 result;

    record = &((GbSavePortView *)D_80128570)[arg0];
    result = 0;
    if (!(record->flags & 2)) {
        return 0;
    }
    if (arg1 < 0x50) {
        ptr = record->unk_68 + (u8)(arg1 / 8) + 0x5F0;
        switch (arg2) {
        case 0:
            return (*ptr & (1 << (u8)(arg1 % 8))) != 0;
        case 1:
            *ptr |= 1 << (u8)(arg1 % 8);
            break;
        case 2:
            *ptr &= ~(1 << (u8)(arg1 % 8));
            break;
        }
        result = 1;
    }
    return result;
}

extern s32 GbSave_AccessGiftDecorationFlag(s32, u8, u8);
extern s32 GbSave_AccessEventFlag(s32, u16, u8);
s32 func_8005F790(s32 arg0, u8 arg1) {
    return GbSave_AccessGiftDecorationFlag(arg0, arg1, 0);
}

void func_8005F7B8(s32 arg0, u8 arg1) {
    GbSave_AccessGiftDecorationFlag(arg0, arg1, 1);
}

/* Clears flag arg1 of the Mystery Gift decoration bitfield (GbSave_AccessGiftDecorationFlag mode 2).
 * No caller found in code or data. */
void GbSave_ClearGiftDecorationFlag(s32 arg0, u8 arg1) {
    GbSave_AccessGiftDecorationFlag(arg0, arg1, 2);
}

// Modes 0, 1, and 2 read, set, and clear a saved event flag.
s32 GbSave_AccessEventFlag(s32 index, u16 flag, u8 mode) {
    s32 flag_index;
    u8 *base;

    if ((((GbSavePortView *)D_80128570)[index].flags & 1) == 0) {
        return 0;
    }
    switch ((u32)func_8005D92C(index)) {
    case 5:
    case 6:
        base = ((GbSavePortView *)D_80128570)[index].save_data.p + 0x61F;
        break;
    case 7:
        base = ((GbSavePortView *)D_80128570)[index].save_data.p + 0x600;
        break;
    }
    flag_index = flag;
    if (flag_index < 0x800) {
        switch (mode) {
        case 0:
            return (base[(u8)(flag_index / 8)] & (1 << (u8)(flag_index % 8))) != 0;
        case 1:
            base[(u8)(flag_index / 8)] |= 1 << (u8)(flag_index % 8);
            break;
        case 2:
            base[(u8)(flag_index / 8)] &= ~(1 << (u8)(flag_index % 8));
            break;
        }
    }
    return 1;
}

s32 func_8005F9A4(s32 arg0, u16 arg1) {
    return GbSave_AccessEventFlag(arg0, arg1, 0);
}

void func_8005F9CC(s32 arg0, u16 arg1) {
    GbSave_AccessEventFlag(arg0, arg1, 1);
}


void func_8005F9F4(s32 arg0, u16 arg1) {
    GbSave_AccessEventFlag(arg0, arg1, 2);
}

u8 *GbSave_GetRoomDecorations(s32 index) {
    u8 *result;

    if ((((GbSavePortView *)D_80128570)[index].flags & 1) == 0) {
        return 0;
    }
    switch ((u32)func_8005D92C(index)) {
    case 5:
    case 6:
        result = ((GbSavePortView *)D_80128570)[index].save_data.p + 0x7C1;
        break;
    case 7:
        result = ((GbSavePortView *)D_80128570)[index].save_data.p + 0x79D;
        break;
    }
    return result;
}

u8 GbSave_GetSavedMapX(s32 index) {
    if ((((GbSavePortView *)D_80128570)[index].flags & 1) == 0) {
        return 0;
    }
    switch ((u32)func_8005D92C(index)) {
    case 5:
    case 6:
        return ((GbSavePortView *)D_80128570)[index].save_data.p[0x86B];
    case 7:
        return ((GbSavePortView *)D_80128570)[index].save_data.p[0x846];
    }
}

u8 GbSave_GetSavedMapY(s32 index) {
    if ((((GbSavePortView *)D_80128570)[index].flags & 1) == 0) {
        return 0;
    }
    switch ((u32)func_8005D92C(index)) {
    case 5:
    case 6:
        return ((GbSavePortView *)D_80128570)[index].save_data.p[0x86A];
    case 7:
        return ((GbSavePortView *)D_80128570)[index].save_data.p[0x845];
    }
}

extern u8 func_8005D92C(s32 index);
void func_8005FBCC(s32 arg0, u8 arg1, u8 arg2) {
    if ((((GbSavePortView *)D_80128570)[arg0].flags & 1) != 0) {
        switch (func_8005D92C(arg0)) {
        case 5:
        case 6:
            ((GbSavePortView *)D_80128570)[arg0].save_data.p[0x86B] = arg1;
            ((GbSavePortView *)D_80128570)[arg0].save_data.p[0x86A] = arg2;
            break;
        case 7:
            ((GbSavePortView *)D_80128570)[arg0].save_data.p[0x846] = arg1;
            ((GbSavePortView *)D_80128570)[arg0].save_data.p[0x845] = arg2;
            break;
        }
    }
}

void GbSave_SetRoomMapBlock(s32 index, u8 entry, u8 value) {
    if ((((GbSavePortView *)D_80128570)[index].flags & 1) != 0) {
        switch ((u32)func_8005D92C(index)) {
        case 5:
        case 6:
            ((GbSavePortView *)D_80128570)[index].save_data.p[entry + 0x86C] = value;
            break;
        case 7:
            ((GbSavePortView *)D_80128570)[index].save_data.p[entry + 0x847] = value;
            break;
        }
    }
}

u8 *GbSave_GetRoomSpriteIds(s32 index) {
    if ((((GbSavePortView *)D_80128570)[index].flags & 1) == 0) {
        return 0;
    }
    switch ((u32)func_8005D92C(index)) {
    case 5:
    case 6:
        return ((GbSavePortView *)D_80128570)[index].save_data.p + 0x3BD;
    case 7:
        return ((GbSavePortView *)D_80128570)[index].save_data.p + 0x3BC;
    }
}

void GbSave_SetMapObjectState(s32 index, u8 entry, u8 value) {
    if ((((GbSavePortView *)D_80128570)[index].flags & 1) != 0) {
        switch ((u32)func_8005D92C(index)) {
        case 5:
        case 6:
            ((GbSavePortView *)D_80128570)[index].save_data.p[entry + 0x3AD] = value;
            break;
        case 7:
            ((GbSavePortView *)D_80128570)[index].save_data.p[entry + 0x3AC] = value;
            break;
        }
    }
}

u8 *GbSave_GetMapActor(s32 index, u8 entry) {
    if ((((GbSavePortView *)D_80128570)[index].flags & 1) == 0) {
        return 0;
    }
    switch ((u32)func_8005D92C(index)) {
    case 5:
    case 6:
        return ((GbSavePortView *)D_80128570)[index].save_data.p + entry * 40 + 0x65;
    case 7:
        return ((GbSavePortView *)D_80128570)[index].save_data.p + entry * 40 + 0x64;
    }
}

u8 *GbSave_GetMapObject(s32 index, u8 entry) {
    if ((((GbSavePortView *)D_80128570)[index].flags & 1) == 0) {
        return 0;
    }
    switch ((u32)func_8005D92C(index)) {
    case 5:
    case 6:
        return ((GbSavePortView *)D_80128570)[index].save_data.p + entry * 16 + 0x2AD;
    case 7:
        return ((GbSavePortView *)D_80128570)[index].save_data.p + entry * 16 + 0x2AC;
    }
}

u8 GbSave_GetRoomDecoration(s32 index, u8 category) {
    u8 *decorations;

    if ((((GbSavePortView *)D_80128570)[index].flags & 1) == 0) {
        return 0;
    }
    decorations = GbSave_GetRoomDecorations(index);
    switch (category) {
    case 0:
        return decorations[0];
    case 1:
        return decorations[1];
    case 2:
        return decorations[2];
    case 3:
        return func_8005F9A4(index, 716) ? decorations[3] : 0;
    case 4:
        return func_8005F9A4(index, 1857) ? 0 : decorations[4];
    case 5:
        return func_8005F9A4(index, 1858) ? 0 : decorations[5];
    case 6:
        return func_8005F9A4(index, 1859) ? 0 : decorations[6];
    case 7:
        return func_8005F9A4(index, 1860) ? 0 : decorations[7];
    }
    return 0;
}

extern u8 func_8005D92C(s32 index);
/* Returns the Gold/Silver (SRAM 0x2AA7) or Crystal (0x2A82) first-Unown-seen byte, the byte after the Unown dex and
 * unlocked-Unown flags (pokecrystal wFirstUnownSeen); 0 for Gen 1. The Pokedex uses it to pick the Unown form shown
 * for species 201. Called by func_88306B24 (//@src/fragments/pokedex/fragment32_1B6E40.c). */
s32 GbSave_GetFirstUnownSeen(s32 arg0) {
    if ((((GbSavePortView *)D_80128570)[arg0].flags & 1) == 0) {
        return 0;
    }
    switch (func_8005D92C(arg0)) {
        case 1: case 2: case 3: case 4:
            return 0;
        case 5: case 6:
            return ((GbSavePortView *)D_80128570)[arg0].save_data.p[0xAA7];
        case 7:
            return ((GbSavePortView *)D_80128570)[arg0].save_data.p[0xA82];
    }
}

extern u8 func_8005D92C(s32 index);
s32 GbSave_GetUnownDexEntry(s32 index, u8 entry) {
    GbSavePortView *record = &((GbSavePortView *)D_80128570)[index];
    if ((record->flags & 1) != 0) {
        if (entry < 26) {
            switch ((u32)func_8005D92C(index)) {
            case 5:
            case 6:
                return (record->save_data.p + 0xA8C)[entry];
            case 7:
                return (record->save_data.p + 0xA67)[entry];
            }
        }
    }
    return 0;
}

extern s32 GbPak_ValidateAndRefresh(s32, u8 *, u8 *);
extern s32 GbTower_CheckPakRemoved(s32, u8);
extern void _bzero(s32, s32);
s32 func_80060250(s32 port) {
    u8 status;
    s32 ret;
    u8 buf[0x490];

    ret = 0;
    _bzero(buf, sizeof(buf));
    if ((D_80128570 + port * 112)[4] != 0 && (D_80128748 & (1 << port))) {
        if (GbPak_ValidateAndRefresh(port, &status, (D_80128570 + port * 112) + 0x28) == 0) {
            Game_ShutdownAndLoadFragment(port, 2);
        }
        if (func_80057BCC(port, (s32)D_80097354, 0x20, 0x20) != 0 &&
            func_80057BCC(port, (u32)buf, 0x1000, 0x4A0) != 0) {
            ret = 1;
            (D_80128570 + port * 112)[4] = 13;
        }
        if (GbTower_CheckPakRemoved(port, status) == 0) {
            Game_ShutdownAndLoadFragment(port, 2);
        }
    }
    return ret;
}

/* Stub that returns 0. No caller found in code or data. */
s32 func_80060348(s32 arg0, s32 arg1) {
    return 0;
}

/* Stub that returns 0. Called by func_8FC00FD0 in the debug Making VS fragment (//@src/fragments/debug_making_vs/fragment84_code.c). */
s32 func_80060358(s32 arg0, s32 arg1) {
    return 0;
}

extern u8 func_8005D92C(s32 index);
extern u16 func_80060A4C(const u8 *arg0);
/* Returns the Game Corner coin count from the cached save: Gen 1 BCD at SRAM 0x2850 (pokered wPlayerCoins) converted to
 * binary, Gen 2 big-endian word at 0x23E2 (Gold/Silver) or 0x23E3 (Crystal). Called by func_87E0835C and func_87E1921C
 * in the mini-game select (//@src/fragments/minigame_select/fragment63_30B540.c). */
s32 GbSave_GetCoins(s32 arg0) {
    u16 result = 0;
    u16 value;
    if ((((GbSavePortView *)D_80128570)[arg0].flags & 1) == 0) {
        return 0;
    }
    switch (func_8005D92C(arg0)) {
        case 1: case 2: case 3: case 4:
            value = func_80060A4C(((GbSavePortView *)D_80128570)[arg0].save_data.p + 0x2D0);
            result = ((value & 0xF000) >> 12) % 10 * 1000 + ((value & 0xF00) >> 8) % 10 * 100 + ((value & 0xF0) >> 4) % 10 * 10 + (value & 0xF) % 10;
            break;
        case 5: case 6:
            result = func_80060A4C(((GbSavePortView *)D_80128570)[arg0].save_data.p + 0x3E2);
            break;
        case 7:
            result = func_80060A4C(((GbSavePortView *)D_80128570)[arg0].save_data.p + 0x3E3);
            break;
    }
    return result;
}

extern u8 func_8005D92C(s32 index);
extern void func_80060A84(u8 *arg0, s32 arg1);
/* Stores coin count arg1 (clamped to 9999) at the GbSave_GetCoins location, as BCD for Gen 1. Returns 0 with no save
 * loaded. Called by func_87E0835C (//@src/fragments/minigame_select/fragment63_30B540.c). */
s32 GbSave_SetCoins(s32 arg0, u16 arg1) {
    s32 packed;
    if ((((GbSavePortView *)D_80128570)[arg0].flags & 1) == 0) {
        return 0;
    }
    if (arg1 >= 10000) {
        arg1 = 9999;
    }
    switch (func_8005D92C(arg0)) {
        case 1: case 2: case 3: case 4:
            packed = (arg1 / 1000) << 12;
            arg1 %= 1000;
            packed |= (arg1 / 100) << 8;
            arg1 %= 100;
            packed |= (arg1 / 10) << 4;
            arg1 %= 10;
            packed |= arg1;
            func_80060A84(((GbSavePortView *)D_80128570)[arg0].save_data.p + 0x2D0, packed & 0xFFFF);
            break;
        case 5: case 6:
            func_80060A84(((GbSavePortView *)D_80128570)[arg0].save_data.p + 0x3E2, arg1);
            break;
        case 7:
            func_80060A84(((GbSavePortView *)D_80128570)[arg0].save_data.p + 0x3E3, arg1);
            break;
    }
    return 1;
}

u8 *func_800606D8(u8 *arg0) {
    return (u8 *)"";
}

/* Stub that returns 0 for port arg0. Called by func_828014AC in the Transfer Pak select screen
 * (//@src/fragments/transfer_pak_select/fragment10_D5250.c), which therefore never sets that port's bit. */
s32 func_800606E8(s32 arg0) {
    return 0;
}

u8 func_800606F4(s32 arg0) {
    u8 var_v1;
    GbSavePortView *temp_v0;

    temp_v0 = &((GbSavePortView *)D_80128570)[arg0];
    var_v1 = 0;
    if (temp_v0->version == 7) {
        var_v1 = temp_v0->unk_49;
    }
    return var_v1;
}

extern void func_8006136C(u8 *, u8 *);
extern void func_80062BD4(void *, s32, s32);
extern void func_80060E48(void *, void *);
extern s32 func_8005CF20(s32, s32, s32);
extern u8 func_8005D92C(s32 index);
extern u8 * func_80060EC8(void *, void *);
s32 GbSave_RepairCrystalEggTrainerNames(s32 port) {
    u8 changed = 0;
    u8 key_count;
    u8 party_count;
    s32 key_index;
    s32 party_index;
    s8 decoded_name[11];
    u8 *save;
    u8 *cursor;
    u8 *trainer_name;
    if (func_8005D92C(port) != 7) {
        return 0;
    }
    if ((((GbSavePortView *)D_80128570)[port].flags & 1) == 0) {
        return 0;
    }
    save = ((GbSavePortView *)D_80128570)[port].save_data.p;
    key_count = func_8005CF20(44, port, 0);
    party_count = party_index = func_8005CF20(32, port, 0);
    cursor = save + 9;
    for (key_index = 0; key_index < key_count; key_index++) {
        if (cursor[1090 + key_index] == 129) {
            cursor = save + 2149;
            if ((u8)party_index > 0) {
                party_index = 0;
                do {
                    if (cursor[party_index + 1] == 0xFD) {
                        trainer_name = ((GbSaveBoxName *)cursor)[party_index] + 296;
                        func_80060E48(decoded_name, trainer_name);
                        if (HAL_Strcmp(decoded_name, func_8004C874(65, 4)) == 0) {
                            HAL_Memset(trainer_name, 0x50, 11);
                            changed = 1;
                            func_80060EC8(trainer_name, func_8004C874(65, 3));
                        }
                    }
                    party_index++;
                } while (party_index != party_count);
            }
            break;
        }
    }
    cursor = save + 9;
    if ((u32)changed != 0) {
        cursor[1089]--;
        for (; key_index < key_count; key_index++) {
            *(cursor + key_index + 1090) = *(cursor + key_index + 1091);
        }
    }
    return changed;
}

extern u8 func_8005D92C(s32 index);
s32 GbSave_GetGen2HeaderFlag80(s32 index) {
    s32 result = 0;
    switch ((u32)func_8005D92C(index)) {
    case 5:
    case 6:
        result = (((unk_D_801285D0 *)D_801285D0)[index].unk_00[0x50] & 0x80) != 0;
        break;
    case 7:
        result = (((unk_D_801285D0 *)D_801285D0)[index].unk_00[0x50] & 0x80) != 0;
        break;
    }
    return result;
}
