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
#ifdef VERSION_JP
extern s8 D_jp_80098C34[];
extern void Save_CommitTypedRecord(s32, s32);
extern void Save_EnsureBankLoaded(s32);
extern void Save_FlushBank(s32);
extern void Save_GetOptions(void *);
extern void func_800627F0(GbTeam *, u8 *);
extern void func_800627FC(u8 *, GbTeam *);
extern void Pokemon_SanitizeImported(void *, s32, s32);
#endif


// GbSave_CacheTrainerInfo refreshes this identity and clears the two bytes at 0x5E.
// GbSave_GetTrainerIdAndName copies the ID, decoded name area and cleared pair as 16 bytes.


/* Reads a little-endian u16 from a Game Boy save buffer (Gen 2 checksums are stored low byte first). */
u16 GbSave_ReadU16LE(const u8* arg0) {
    return (u16)((arg0[1] << 8) | arg0[0]);
}

/* Stores the 16-bit value arg1 at arg0 low byte first, the byte order of the Gold/Silver/Crystal save checksums. Called by GbSave_ComputeChecksumRange. */
void GbSave_WriteU16LittleEndian(u8 *arg0, u16 arg1)
{
  u16 new_var;
  arg0[0] = arg1 & 0xFFFF;
  arg0[1] = (new_var = arg1 >> 8);
}

#ifdef VERSION_JP
/* Kin Gin only: returns whether the Pokémon Center or carrier cartridge block at arg0 (arg1 bytes, which include the two
 * tag bytes) is intact. Its footer arg2 holds the tag bytes 'P' '3', then the 16-bit byte sum, low byte first. */
s32 func_jp_8005785C(u8 *arg0, u32 arg1, u8 *arg2) {
    u16 sum = 0;

    while (arg1-- > 0) {
        sum += *arg0++;
    }
    if (((s8 *)arg2)[0] == 'P' && ((s8 *)arg2)[1] == '3' && sum == GbSave_ReadU16LE(arg2 + 2)) {
        return 1;
    }
    return 0;
}

/* Kin Gin only: returns the 16-bit sum of the arg1 bytes at arg0. */
u16 func_jp_800578EC(u8 *arg0, u32 arg1) {
    u16 sum = 0;

    while (arg1-- > 0) {
        sum += *arg0++;
    }
    return sum;
}

/* Kin Gin only: writes the footer that func_jp_8005785C accepts for the arg1 bytes at arg0. */
void func_jp_80057928(u8 *arg0, u32 arg1, u8 *arg2) {
    arg2[0] = 'P';
    arg2[1] = '3';
    GbSave_WriteU16LittleEndian(arg2 + 2, func_jp_800578EC(arg0, arg1));
}

/* Kin Gin only: writes a footer that func_jp_8005785C rejects ('X' 'X' and the inverted sum) for the arg1 bytes at
 * arg0. */
void func_jp_80057968(u8 *arg0, u32 arg1, u8 *arg2) {
    arg2[0] = 'X';
    arg2[1] = 'X';
    GbSave_WriteU16LittleEndian(arg2 + 2, func_jp_800578EC(arg0, arg1) ^ 0xFFFF);
}
#else
/* Empty function; nothing calls or references it.
 * No caller in the US build: no C, asm or ROM-table reference (static scan of a382167). */
void func_800579FC(void) {}
/* Empty filler function after func_800579FC; nothing calls or references it. */
void func_800579FC_padding(void) {}
/* Empty filler function after func_800579FC; nothing calls or references it. */
void func_800579FC_padding2(void) {}
/* Empty filler function after func_800579FC; nothing calls or references it. */
void func_800579FC_padding3(void) {}
#endif

extern u8 D_80128574[];
/* Returns 1 when the cartridge on Transfer Pak port arg0 was identified as Gold or Silver (version 5 or 6 from GbSave_IdentifyFormat's 'POKEMON G'/'POKEMON S' title check). */
s32 GbSave_IsGoldSilver(s32 arg0) {
    u8 value = D_80128574[arg0 * 0x70];
    if ((value == 5) || (value == 6)) {
        return 1;
    }
    return 0;
}

extern u8 D_80128574[]; s32 func_80057A5C(s32 index) { return D_80128574[index * 112] == 7; }

u8 func_8005D92C(s32);
/* Returns 1 if the cartridge on port arg0 is a Gen 1 game (save versions 1-4), otherwise 0.
 * Versions 5-6 are Gold/Silver and 7 is Crystal. */
s32 GbSave_IsGen1Cartridge(s32 arg0) {
    s32 v0 = func_8005D92C(arg0);
    if (v0 == 1 || v0 == 2 || v0 == 3 || v0 == 4) {
        return 1;
    }
    return 0;
}

extern s32 GbPak_ReadCommand(s32, u8 *, s32, s32);
/* Reads size bytes back from cartridge address addr on port in 0x400-byte chunks (GbPak_ReadCommand) and compares them with data; returns 1 only if every byte matches.
 * GbPak_WriteVerified calls it after each write. */
s32 GbPak_VerifyWrite(s32 port, u8 *data, s32 addr, u32 size) {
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
s32 GbPak_VerifyWrite(s32, u8 *, s32, u32);
/* Writes arg3 bytes from arg1 to Game Boy address arg2 on port arg0 and reads them back to verify,
 * retrying up to 4 times. Returns 1 on success, 0 if every attempt failed. */
s32 GbPak_WriteVerified(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 var_s0;

    var_s0 = 0;
loop_1:
    if ((GbPak_WriteCommand(arg0, arg1, arg2, arg3) == 0) && (GbPak_VerifyWrite(arg0, arg1, arg2, arg3) != 0)) {
        return 1;
    }
    var_s0 += 1;
    if (var_s0 == 4) {
        return 0;
    }
    goto loop_1;
}

/* Returns 1 if one of the 11 bytes (6 in Kin Gin) at arg0 is the Game Boy string terminator 0x50, else 0. The main-save checks
 * run it on the player name (pokered sPlayerName, SRAM 0x2598; pokegold/pokecrystal wPlayerName, SRAM 0x200B) to
 * reject blank or corrupt saves. Called by GbSave_IsGen1ChecksumValid, GbSave_IsGsChecksumValid and
 * GbSave_IsCrystalChecksumValid. */
s32 GbSave_IsNameTerminated(s8 *arg0) {
#ifdef VERSION_JP
    s32 i;

    for (i = 0; i < 6; i++) {
        if (*arg0++ == 0x50) {
            return 1;
        }
    }
#else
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
#endif
    return 0;
}

// Save-buffer handle passed by value to the format validators.

/* Validates a cached Red/Blue/Yellow main save; arg1 is the copy of SRAM 0x2580-0x353F that GbSave_ReadGen1MainSave
 * reads. The player name (0x2598, pokered sPlayerName) must be terminated and bytes 0x2598-0x3523 must sum to 0xFF:
 * pokered stores the complemented sum of sGameData (0x2598-0x3522) in sMainDataCheckSum (0x3523).
 * Called by GbSave_VerifyMainSaveChecksum for versions 1-4. */
s32 GbSave_IsGen1ChecksumValid(s32 arg0, Arg1_80057F58 arg1) {
    s32 result = 0;
    u32 sum = 0;
    u8 *start;
    u8 *last;
    u8 *p;
    u8 *e;

    start = arg1.p + 0x18;
    last = arg1.p + US_JP(0xFA3, 0x1014);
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

/* Validates a cached Gold/Silver main save; arg1 is the copy of SRAM 0x2000-0x2D7F (GbSave_ReadGoldSilverMainSave). The player name (0x200B,
 * wPlayerName) must be terminated and the 16-bit sum of 0x2009-0x2D68 (pokegold sGameData up to sGameDataEnd) must
 * equal the little-endian word at 0x2D69 (pokegold sChecksum). Called by GbSave_VerifyMainSaveChecksum for versions 5 and 6. */
s32 GbSave_IsGsChecksumValid(s32 arg0, Arg1_80057F58 arg1) {
    s32 result = 0;
    u32 sum = 0;
    u8 *start;
    u8 *last;
    u8 *p;
    u8 *e;

    start = arg1.p + 9;
    last = arg1.p + US_JP(0xD68, 0xC8B);
    p = start;
    e = last;
    if (GbSave_IsNameTerminated((s8 *)(arg1.p + 0xB)) != 0) {
        if (p <= e) {
            do {
                sum += *p++;
            } while (p <= e);
        }
        result = (u16)(sum & 0xFFFF) == GbSave_ReadU16LE(arg1.p + US_JP(0xD69, 0xD0D));
    }
    return result;
}

/* Validates a cached Crystal main save; arg1 is the copy of SRAM 0x2000-0x2D1F (GbSave_ReadCrystalMainSave). The player name (0x200B) must be
 * terminated and the 16-bit sum of 0x2009-0x2B82 (pokecrystal sGameData up to sGameDataEnd) must equal the
 * little-endian word at 0x2D0D (pokecrystal sChecksum). Called by GbSave_VerifyMainSaveChecksum for version 7. */
s32 GbSave_IsCrystalChecksumValid(s32 arg0, Arg1_80057F58 arg1) {
    s32 result = 0;
    u32 sum = 0;
    u8 *start;
    u8 *last;
    u8 *p;
    u8 *e;

    start = arg1.p + 9;
    last = arg1.p + US_JP(0xB82, 0xAE2);
    p = start;
    e = last;
    if (GbSave_IsNameTerminated((s8 *)(arg1.p + 0xB)) != 0) {
        if (p <= e) {
            do {
                sum += *p++;
            } while (p <= e);
        }
        result = (u16)(sum & 0xFFFF) == GbSave_ReadU16LE(arg1.p + 0xD0D);
    }
    return result;
}

extern s32 GbSave_IsGen1ChecksumValid(s32, Arg1_80057F58);
extern s32 GbSave_IsGsChecksumValid(s32, Arg1_80057F58);
extern s32 GbSave_IsCrystalChecksumValid(s32, Arg1_80057F58);
/* Checks the main save checksum of the copy in arg1 for the cartridge version on port arg0:
 * an 8-bit sum for Gen 1, the 16-bit little-endian sum for Gold/Silver and Crystal. */
s32 GbSave_VerifyMainSaveChecksum(s32 arg0, Arg1_80057F58 arg1) {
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
    GbSave_WriteU16LittleEndian(arg2, sum);
}

extern s32 GbPak_ReadId(u8, OSGbpakId *, u8 *);
s32 GbSave_IdentifyFormat(s32 arg0) {
    OSGbpakId id;
    u8 status;
    s32 result = 0;
    if (GbPak_ReadId(arg0 & 0xFF, &id, &status) == 0 && id.company_code == 0x3031 && US_JP(id.country_code != 0, id.country_code == 0)) {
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

#ifdef VERSION_JP
/* Kin Gin only: when the cartridge in port arg0 starts with the carrier cartridge's name (which GbSave_FormatCarrierCartridge
 * wrote), marks the port ready with version 0xD and returns 1. */
s32 func_jp_800580E4(s32 arg0) {
    s8 header[0x24];
    s32 result = 0;

    if (GbPak_ReadCommand(arg0, header, 0x20, 0x20) == 0) {
        header[0x20] = 0;
        if (HAL_Strcmp(header, D_jp_80098C34) == 0) {
            result = 1;
            ((GbSavePortView *)D_80128570)[arg0].version = 0xD;
            ((GbSavePortView *)D_80128570)[arg0].state = 0;
        }
    }
    return result;
}

/* Kin Gin only: copies the first entry of deck group 0x1A to the carrier cartridge in port arg0 and plays cue 2 when that
 * succeeds. */
void func_jp_80058164(s32 arg0) {
    u8 *deck;
    u8 entry[0x480];

    deck = Deck_Open(0x1A, 0, 0, 0);
    if (Deck_ReadEntries(entry, 1, deck) > 0) {
        if (func_80060348(arg0, entry) != 0) {
            Audio_PlayCue(2);
        }
    }
    Deck_Close(deck);
}
#endif

extern s32 GbPak_ReadCommand(s32, u8 *, s32, s32);
/* Reads the 0xFC0-byte Red/Blue/Yellow main-data block from cartridge SRAM 0x2580 (bank 1 $A580: pokered sPlayerName at 0x2598 through sMainDataCheckSum at 0x3523) into the port's buffer,
 * retrying the checksum test up to three times. The first good read caches the checksum byte in the port view; later reads return whether it still matches,
 * which detects a save changed on the Game Boy. */
s32 GbSave_ReadGen1MainSave(s32 index) {
    u8 *rec;
    s32 result;
    Arg1_80057F58 data;
    s32 i;

    rec = &D_80128570[index * 112];
    data = *(Arg1_80057F58 *)(rec + 0x60);
    result = 0;
    if (GbPak_ReadCommand(index, data.p, 0x2580, US_JP(0xFC0, 0x1020)) == 0) {
        for (i = 0; i < 3; i++) {
            result = GbSave_VerifyMainSaveChecksum(index, data);
            if (result != 0) {
                if (*(u32 *)rec & 0x80000000) {
                    *(u16 *)(rec + 6) = data.p[US_JP(0xFA3, 0x1014)];
                    *(u32 *)rec &= 0x7FFFFFFF;
                } else {
                    result = data.p[US_JP(0xFA3, 0x1014)] == *(u16 *)(rec + 6);
                }
                return result;
            }
        }
    }
    return result;
}

extern void _bcopy(const void *, void *, s32);
extern s32 GbPak_ReadCommand(s32, u8 *, s32, s32);
#ifdef VERSION_JP
s32 GbSave_ReadGoldSilverMainSave(s32 port) {
    s32 result = 0;
    s32 i;
    Arg1_80057F58 data;
    data = *(Arg1_80057F58 *)&D_80128570[port * 112 + 96];
    for (i = 0; i != 3; i++) {
        if (GbPak_ReadCommand(port, data.p, 0x2000, 0xD20) == 0) {
            result = GbSave_VerifyMainSaveChecksum(port, data);
            if (result != 0) {
                if (*(u32 *)&D_80128570[port * 112] & 0x80000000) {
                    *(u16 *)&D_80128570[port * 112 + 6] = GbSave_ReadU16LE(data.p + 0xD0D);
                    *(u32 *)&D_80128570[port * 112] &= 0x7FFFFFFF;
                } else {
                    result = *(u16 *)&D_80128570[port * 112 + 6] == GbSave_ReadU16LE(data.p + 0xD0D);
                }
                return result;
            }
            if (GbPak_ReadCommand(port, data.p, US_JP(0x7200, 0x7200), 0xD20) == 0) {
                result = GbSave_VerifyMainSaveChecksum(port, data);
                if (result != 0) {
                    if (*(u32 *)&D_80128570[port * 112] & 0x80000000) {
                        *(u16 *)&D_80128570[port * 112 + 6] = GbSave_ReadU16LE(data.p + 0xD0D);
                        *(u32 *)&D_80128570[port * 112] &= 0x7FFFFFFF;
                    } else {
                        result = *(u16 *)&D_80128570[port * 112 + 6] == GbSave_ReadU16LE(data.p + 0xD0D);
                    }
                    return result;
                }
            }
        }
    }
    return result;
}
#else
s32 GbSave_ReadGoldSilverMainSave(s32 port) {
    s32 result = 0;
    s32 attempt;
    Arg1_80057F58 data;
    u8 backup_primary[US_JP(0xBA0, 0xD20)];
    u8 backup_secondary[0x1C0];
    u8 backup_metadata[0x60];
    data = *(Arg1_80057F58 *)&D_80128570[port * 112 + 0x60];
    for (attempt = 0; attempt != 3; attempt++) {
        if (GbPak_ReadCommand(port, data.p, 0x2000, US_JP(0xD80, 0xD20)) == 0) {
            result = GbSave_VerifyMainSaveChecksum(port, data);
            if (result != 0) {
                if (*(u32 *)&D_80128570[port * 112] & 0x80000000) {
                    *(u16 *)&D_80128570[port * 112 + 6] = GbSave_ReadU16LE(data.p + US_JP(0xD69, 0xD0D));
                    *(u32 *)&D_80128570[port * 112] &= 0x7FFFFFFF;
                } else {
                    result = *(u16 *)&D_80128570[port * 112 + 6] == GbSave_ReadU16LE(data.p + US_JP(0xD69, 0xD0D));
                }
                return result;
            }
            if (GbPak_ReadCommand(port, backup_primary, US_JP(0xC60, 0x7200), US_JP(0xBA0, 0xD20)) == 0 &&
                GbPak_ReadCommand(port, backup_secondary, 0x3D80, 0x1C0) == 0 &&
                GbPak_ReadCommand(port, backup_metadata, 0x7E20, 0x60) == 0) {
                _bcopy(backup_primary + 0xB, data.p + 0x3D9, 0x47D);
                *(GbSaveBackupBlock4DF *)(data.p + 0x88A) = *(GbSaveBackupBlock4DF *)(backup_primary + 0x488);
                _bcopy(backup_primary + 0x967, data.p + 9, 0x226);
                _bcopy(backup_secondary + 0x16, data.p + 0x22F, 0x1AA);
                *(GbSaveBackupHeader8 *)data.p = *(GbSaveBackupHeader8 *)(backup_metadata + 0x10);
                data.p[8] = backup_metadata[0x18];
                *(GbSaveBackupBlock34 *)(data.p + 0x856) = *(GbSaveBackupBlock34 *)(backup_metadata + 0x19);
                _bcopy(backup_metadata + 0x4D, data.p + US_JP(0xD69, 0xD0D), 2);
                data.p[0xD6B] = backup_metadata[0x4F];
                result = GbSave_VerifyMainSaveChecksum(port, data);
                if (result != 0) {
                    if (*(u32 *)&D_80128570[port * 112] & 0x80000000) {
                        *(u16 *)&D_80128570[port * 112 + 6] = GbSave_ReadU16LE(data.p + US_JP(0xD69, 0xD0D));
                        *(u32 *)&D_80128570[port * 112] &= 0x7FFFFFFF;
                    } else {
                        result = *(u16 *)&D_80128570[port * 112 + 6] == GbSave_ReadU16LE(data.p + US_JP(0xD69, 0xD0D));
                    }
                    return result;
                }
            }
        }
    }
    return result;
}
#endif

extern s32 GbPak_ReadCommand(s32, u8 *, s32, s32);
s32 GbSave_ReadCrystalMainSave(s32 port) {
    s32 result = 0;
    s32 i;
    Arg1_80057F58 data;
    data = *(Arg1_80057F58 *)&D_80128570[port * 112 + 96];
    for (i = 0; i != 3; i++) {
        if (GbPak_ReadCommand(port, data.p, 0x2000, 0xD20) == 0) {
            result = GbSave_VerifyMainSaveChecksum(port, data);
            if (result != 0) {
                if (*(u32 *)&D_80128570[port * 112] & 0x80000000) {
                    *(u16 *)&D_80128570[port * 112 + 6] = GbSave_ReadU16LE(data.p + 0xD0D);
                    *(u32 *)&D_80128570[port * 112] &= 0x7FFFFFFF;
                } else {
                    result = *(u16 *)&D_80128570[port * 112 + 6] == GbSave_ReadU16LE(data.p + 0xD0D);
                }
                return result;
            }
            if (GbPak_ReadCommand(port, data.p, US_JP(0x1200, 0x7200), 0xD20) == 0) {
                result = GbSave_VerifyMainSaveChecksum(port, data);
                if (result != 0) {
                    if (*(u32 *)&D_80128570[port * 112] & 0x80000000) {
                        *(u16 *)&D_80128570[port * 112 + 6] = GbSave_ReadU16LE(data.p + 0xD0D);
                        *(u32 *)&D_80128570[port * 112] &= 0x7FFFFFFF;
                    } else {
                        result = *(u16 *)&D_80128570[port * 112 + 6] == GbSave_ReadU16LE(data.p + 0xD0D);
                    }
                    return result;
                }
            }
        }
    }
    return result;
}

/* Reads the main save from the cartridge on port arg0 with the reader for its version.
 * Crystal saves also get their egg trainer names repaired. Returns nonzero on success. */
s32 GbSave_ReadMainSave(s32 arg0)
{
    s32 result = 0;
    switch (func_8005D92C(arg0)) {
    case 1:
    case 2:
    case 3:
    case 4:
        result = GbSave_ReadGen1MainSave(arg0);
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

/* Maps a Mystery Gift decoration index (a bit of sMysteryGiftDecorationsReceived) to the Gold/Silver/Crystal event flag that marks that decoration owned:
 * 0x2A4 + index below 41 (EVENT_DECO_BED_1 = 0x2A4 in pokecrystal/pokegold event_flags[0]sm), 0x2A7 + index from 41 on (skipping the trophy and big Snorlax doll flags).
 * GbSave_ReadGiftDataAndSyncFlags sets the flag for each received decoration 1-42. */
s32 GbSave_GetDecorationEventFlag(u8 arg0) {
    return (arg0 < 0x29) ? ((arg0 + 0x2A4) & 0xFFFF) : ((arg0 + 0x2A7) & 0xFFFF);
}

extern s32 GbPak_ReadCommand(s32, u8 *, s32, s32);
extern void GbSave_SetEventFlag(s32 arg0, u16 arg1);
s32 GbSave_ReadGiftDataAndSyncFlags(s32 index) {
    s32 result;
    u8 *buffer = ((unk_D_801285D0 *)D_801285D8)[index].unk_00;
    s32 i;

    result = GbPak_ReadCommand(index, buffer, 0x600, US_JP(0x640, 0x600)) == 0;
    if (result) {
        for (i = 1; i != 43; i++) {
            if (GbSave_TestGiftDecorationFlag(index, (u8)i)) {
                GbSave_SetEventFlag(index, GbSave_GetDecorationEventFlag((u8)i));
            }
        }
    }
    return result;
}

#ifdef VERSION_JP
/* Kin Gin only: reads the 0x180-byte Pokémon Center block at address 0xE000 of port arg0 into its buffer and records
 * whether its check passes. Returns 1 when the read succeeds. */
s32 func_jp_8005878C(s32 arg0) {
    s32 result = 0;
    s32 pad; // FAKE
    u8 *data = ((GbSavePortView *)D_80128570)[arg0].unk_6C;

    if (GbPak_ReadCommand(arg0, data, 0xE000, 0x180) == 0) {
        if (func_jp_8005785C(data + 1, 0x172, data + 0x171) != 0) {
            D_80128744[arg0] = 1;
        }
        result = 1;
    }
    return result;
}

/* Kin Gin only: reads the 0x1000-byte download block at address 0xF000 of port arg0, moves its valid 0x480-byte and
 * 0x48-byte entries to the front, updates their counts, and copies the block's two unlock bits to the save file. Returns 1
 * when the read succeeds, even if the block fails its check. */
s32 func_jp_80058810(s32 arg0) {
    s32 i;
    s32 result = 0;
    s32 count_a = 0;
    s32 count_b = 0;
    s32 changed;
    u16 flags[4];

    if (GbPak_ReadCommand(arg0, (u8 *)gGbSaveDldBuffers[arg0], 0xF000, 0x1000) == 0) {
        if (func_jp_8005785C((u8 *)gGbSaveDldBuffers[arg0], 0xFFC, (u8 *)gGbSaveDldBuffers[arg0] + 0xFFA) != 0) {
            for (i = 0; i < 3; i++) {
                if (func_jp_8005785C((u8 *)((GbSaveDownloadBlock **)gGbSaveDldBuffers)[arg0]->unk_004[i].unk_000, 0x47E, ((GbSaveDownloadBlock **)gGbSaveDldBuffers)[arg0]->unk_004[i].unk_47C) != 0) {
                    ((GbSaveDownloadBlock **)gGbSaveDldBuffers)[arg0]->unk_004[count_a++] = ((GbSaveDownloadBlock **)gGbSaveDldBuffers)[arg0]->unk_004[i];
                }
            }
            for (i = 0; i != 5; i++) {
                if (func_jp_8005785C((u8 *)((GbSaveDownloadBlock **)gGbSaveDldBuffers)[arg0]->unk_D84[i].unk_00.unk_00, 0x46, ((GbSaveDownloadBlock **)gGbSaveDldBuffers)[arg0]->unk_D84[i].unk_44) != 0) {
                    ((GbSaveDownloadBlock **)gGbSaveDldBuffers)[arg0]->unk_D84[count_b++] = ((GbSaveDownloadBlock **)gGbSaveDldBuffers)[arg0]->unk_D84[i];
                }
            }
            main_pool_push_state(0x646C636B); // 'dlck'
            Save_EnsureBankLoaded(3);
            func_8005493C((Pair80054210 *)flags);
            if ((flags[0] ^ 1) | 2) {
                changed = 0;
                if (((GbSaveDownloadBlock **)gGbSaveDldBuffers)[arg0]->unk_FE1 & 1) {
                    flags[0] |= 1;
                    changed = 1;
                }
                if (((GbSaveDownloadBlock **)gGbSaveDldBuffers)[arg0]->unk_FE1 & 2) {
                    flags[0] |= 2;
                    changed = 1;
                }
                if (changed) {
                    func_80054974((Pair80054210 *)flags);
                    Save_CommitTypedRecord(0x14, 0);
                    Save_FlushBank(3);
                }
            }
            main_pool_pop_state(0x646C636B); // 'dlck'
            D_80128740[arg0] = 1;
        }
        result = 1;
    }
    ((GbSaveDownloadBlock **)gGbSaveDldBuffers)[arg0]->unk_000 = count_a;
    ((GbSaveDownloadBlock **)gGbSaveDldBuffers)[arg0]->unk_001 = count_b;
    return result;
}
#endif

s32 GbSave_WriteGen1SaveBlock(s32 index) {
    Arg1_80057F58 data;

    data = ((GbSavePortView *)D_80128570)[index].save_data;
    GbSave_ComputeChecksum(data.p + 0x18, data.p + US_JP(0xFA3, 0x1014));
    *(u16 *)(&D_80128570[index * 112] + 6) = data.p[US_JP(0xFA3, 0x1014)];
    return GbPak_WriteVerified(index, (s32)data.p, 0x2580, US_JP(0xFC0, 0x1020));
}

extern s32 GbPak_ReadCommand(s32, u8 *, s32, s32);
#ifdef VERSION_JP
s32 GbSave_WriteGoldSilverMainSave(s32 port) {
    Arg1_80057F58 data;
    s32 result;

    data = ((GbSavePortView *)D_80128570)[port].save_data;
    GbSave_ComputeChecksumRange(data.p + 9, data.p + 0xC8B, data.p + 0xD0D);
    *(u16 *)(&D_80128570[port * 112] + 6) = GbSave_ReadU16LE(data.p + 0xD0D);
    result = GbPak_WriteVerified(port, (s32)data.p, 0x2000, 0xD20);
    return GbPak_WriteVerified(port, (s32)data.p, 0x7200, 0xD20) & result;
}
#else
s32 GbSave_WriteGoldSilverMainSave(s32 port) {
    Arg1_80057F58 data;
    u8 backup_primary[0xBA0];
    u8 backup_secondary[0x1C0];
    u8 backup_metadata[0x60];
    data = *(Arg1_80057F58 *)&D_80128570[port * 112 + 0x60];
    GbSave_ComputeChecksumRange(data.p + 9, data.p + 0xD68, data.p + US_JP(0xD69, 0xD0D));
    *(u16 *)&D_80128570[port * 112 + 6] = GbSave_ReadU16LE(data.p + US_JP(0xD69, 0xD0D));
    if (GbPak_WriteVerified(port, (s32)data.p, 0x2000, 0xD80) != 0) {
        if (GbPak_ReadCommand(port, backup_primary, US_JP(0xC60, 0x7200), US_JP(0x20, 0xD20)) != 0) return 0;
        if (GbPak_ReadCommand(port, backup_primary + 0xB80, 0x17E0, US_JP(0x20, 0xD20)) != 0) return 0;
        _bcopy(data.p + 0x3D9, backup_primary + 0xB, 0x47D);
        *(GbSaveBackupBlock4DF *)(backup_primary + 0x488) = *(GbSaveBackupBlock4DF *)(data.p + 0x88A);
        _bcopy(data.p + 9, backup_primary + 0x967, 0x226);
        if (GbPak_ReadCommand(port, backup_secondary, 0x3D80, US_JP(0x20, 0xD20)) != 0) return 0;
        _bcopy(data.p + 0x22F, backup_secondary + 0x16, 0x1AA);
        if (GbPak_ReadCommand(port, backup_metadata, 0x7E20, US_JP(0x20, 0xD20)) != 0) return 0;
        *(GbSaveBackupHeader8 *)(backup_metadata + 0x10) = *(GbSaveBackupHeader8 *)data.p;
        backup_metadata[0x18] = data.p[8];
        *(GbSaveBackupBlock34 *)(backup_metadata + 0x19) = *(GbSaveBackupBlock34 *)(data.p + 0x856);
        _bcopy(data.p + US_JP(0xD69, 0xD0D), backup_metadata + 0x4D, 2);
        backup_metadata[0x4F] = data.p[0xD6B];
        if (GbPak_WriteVerified(port, (s32)backup_primary, US_JP(0xC60, 0x7200), 0xBA0) != 0 &&
            GbPak_WriteVerified(port, (s32)backup_secondary, 0x3D80, 0x1C0) != 0 &&
            GbPak_WriteVerified(port, (s32)backup_metadata, 0x7E20, 0x60) != 0) return 1;
    }
    return 0;
}
#endif

/* Recomputes the Crystal main-data checksum (sum of SRAM 0x2009-0x2B82, pokecrystal sGameData..sGameDataEnd, stored little-endian at 0x2D0D sChecksum), caches it,
 * and writes the 0xD20-byte block from the port's buffer to the cartridge at SRAM 0x2000 (sOptions) and at the backup copy 0x1200 (sBackupOptions). Returns 1 if both writes verify. */
#ifdef VERSION_JP
s32 GbSave_WriteCrystalMainSave(s32 port) {
    Arg1_80057F58 data;
    s32 result;

    data = ((GbSavePortView *)D_80128570)[port].save_data;
    GbSave_ComputeChecksumRange(data.p + 9, data.p + 0xAE2, data.p + 0xD0D);
    *(u16 *)(&D_80128570[port * 112] + 6) = GbSave_ReadU16LE(data.p + 0xD0D);
    result = GbPak_WriteVerified(port, (s32)data.p, 0x2000, 0xD20);
    return GbPak_WriteVerified(port, (s32)data.p, 0x7200, 0xD20) & result;
}
#else
s32 GbSave_WriteCrystalMainSave(s32 index) {
    Arg1_80057F58 data;

    data = ((GbSavePortView *)D_80128570)[index].save_data;
    GbSave_ComputeChecksumRange(data.p + 9, data.p + US_JP(0xB82, 0xAE2), data.p + 0xD0D);
    *(u16 *)(&D_80128570[index * 112] + 6) = GbSave_ReadU16LE(data.p + 0xD0D);
    if (GbPak_WriteVerified(index, (s32)data.p, 0x2000, 0xD20) != 0 &&
        GbPak_WriteVerified(index, (s32)data.p, US_JP(0x1200, 0x7200), 0xD20) != 0) {
        return 1;
    }
    return 0;
}
#endif

/* Writes the cached main save back to the cartridge on port arg0 with the writer for its version. */
s32 GbSave_WriteMainSave(s32 arg0)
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
        result = GbSave_WriteCrystalMainSave(arg0);
        break;
    }
    return result;
}

/* Writes the port's cached 0x640-byte SRAM bank 0 block back to cartridge SRAM 0x0600-0x0C3F (buffer to cartridge): pokecrystal/pokegold sPartyMail, sPartyMailBackup,
 * sMailboxCount, sMailboxes and their backups, then sMysteryGiftData (sMysteryGiftItem 0x0BE2 .. sMysteryGiftTrainer, ending at 0x0C30). Returns 1 if the write verifies. */
s32 GbSave_WriteMailAndGiftBlock(s32 arg0) {
    return GbPak_WriteVerified(arg0, (s32)((unk_D_801285D0 *)D_801285D8)[arg0].unk_00, 0x600, US_JP(0x640, 0x600));
}
#ifdef VERSION_JP
/* Kin Gin only: writes the port's 0x180-byte Pokémon Center block to address 0xE000 with a valid footer if D_80128744 marks it
 * valid, else with an invalid one. */
s32 func_jp_80058CD4(s32 arg0) {
    u8 *data = ((GbSavePortView *)D_80128570)[arg0].unk_6C;

    if (D_80128744[arg0] > 0) {
        func_jp_80057928(data + 1, 0x172, data + 0x171);
    } else {
        func_jp_80057968(data + 1, 0x172, data + 0x171);
    }
    return GbPak_WriteVerified(arg0, (s32)data, 0xE000, 0x180);
}

/* Kin Gin only: writes the footers of the port's download block (valid for the counted entries, invalid for the rest) and
 * writes the 0x1000 bytes to address 0xF000. */
s32 func_jp_80058D5C(s32 arg0) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (i < ((GbSaveDownloadBlock **)gGbSaveDldBuffers)[arg0]->unk_000) {
            func_jp_80057928((u8 *)((GbSaveDownloadBlock **)gGbSaveDldBuffers)[arg0]->unk_004[i].unk_000, 0x47E, ((GbSaveDownloadBlock **)gGbSaveDldBuffers)[arg0]->unk_004[i].unk_47C);
        } else {
            func_jp_80057968((u8 *)((GbSaveDownloadBlock **)gGbSaveDldBuffers)[arg0]->unk_004[i].unk_000, 0x47E, ((GbSaveDownloadBlock **)gGbSaveDldBuffers)[arg0]->unk_004[i].unk_47C);
        }
    }
    for (i = 0; i != 5; i++) {
        if (i < ((GbSaveDownloadBlock **)gGbSaveDldBuffers)[arg0]->unk_001) {
            func_jp_80057928((u8 *)((GbSaveDownloadBlock **)gGbSaveDldBuffers)[arg0]->unk_D84[i].unk_00.unk_00, 0x46, ((GbSaveDownloadBlock **)gGbSaveDldBuffers)[arg0]->unk_D84[i].unk_44);
        } else {
            func_jp_80057968((u8 *)((GbSaveDownloadBlock **)gGbSaveDldBuffers)[arg0]->unk_D84[i].unk_00.unk_00, 0x46, ((GbSaveDownloadBlock **)gGbSaveDldBuffers)[arg0]->unk_D84[i].unk_44);
        }
    }
    func_jp_80057928((u8 *)gGbSaveDldBuffers[arg0], 0xFFC, (u8 *)gGbSaveDldBuffers[arg0] + 0xFFA);
    return GbPak_WriteVerified(arg0, (s32)gGbSaveDldBuffers[arg0], 0xF000, 0x1000);
}
#else
/* Empty filler function after GbSave_WriteMailAndGiftBlock; nothing calls or references it. */
void func_80058D98_padding(void) {}
/* Empty filler function after GbSave_WriteMailAndGiftBlock; nothing calls or references it. */
void func_80058D98_padding2(void) {}
#endif

/* Recomputes the Red/Blue/Yellow main-data checksum, inverts it (^ 0xFF) and writes the 0x20-byte row holding it to SRAM 0x3520, so pokered sMainDataCheckSum (0x3523)
 * no longer matches and the Game Boy game rejects the save. Called by GbSave_InvalidateMainSaveChecksum (//@src/585D0.c) before a trade's multi-bank writes.
 * pj64 (Dec 20 hunt on a382167): hit committing a Gen 1 Red Time Capsule trade save, called from GbSave_InvalidateMainSaveChecksum+0x40. */
s32 GbSave_InvalidateGen1Checksum(s32 arg0)
{
    Arg1_80057F58 data;
    s64 padding; // FAKE: pads the frame; never accessed

    data = ((GbSavePortView *)D_80128570)[arg0].save_data;
    GbSave_ComputeChecksum(data.p + 0x18, data.p + US_JP(0xFA3, 0x1014));
    data.p[US_JP(0xFA3, 0x1014)] ^= 0xFF;
    return GbPak_WriteVerified(arg0, (s32)(data.p + US_JP(0xFA0, 0x1000)), US_JP(0x3520, 0x3580), 0x20);
}

/* Recomputes the Gold/Silver main checksum (0x2009-0x2D68, pokegold sChecksum at SRAM 0x2D69), inverts it and writes the 0x20-byte row holding it to SRAM 0x2D00,
 * so the Game Boy game rejects the main save. The same row is also written to 0x7F00, which in pokegold's layout lies after sBackupCheckValue2 (0x7E6F);
 * the backup checksum sBackupChecksum (0x7E6D) is not touched. Called by GbSave_InvalidateMainSaveChecksum.
 * pj64 (Dec 20 hunt on a382167): hit committing a Gold/Crystal trade save, called from GbSave_InvalidateMainSaveChecksum+0x50. */
s32 GbSave_InvalidateGoldSilverChecksum(s32 arg0) {
    Arg1_80057F58 data;
    s32 result;
    s64 padding; // FAKE: grows the frame from 0x28 to 0x30 bytes; never accessed

    data = ((GbSavePortView *)D_80128570)[arg0].save_data;
    GbSave_ComputeChecksumRange(data.p + 9, data.p + US_JP(0xD68, 0xC8B), data.p + US_JP(0xD69, 0xD0D));
    *(u16 *)(data.p + US_JP(0xD69, 0xD0D)) ^= 0xFFFF;
    result = GbPak_WriteVerified(arg0, (s32)(data.p + 0xD00), 0x2D00, 0x20);
    result &= GbPak_WriteVerified(arg0, (s32)(data.p + 0xD00), 0x7F00, 0x20);
    return result;
}

/* Recomputes the Crystal main checksum (0x2009-0x2B82, pokecrystal sChecksum at SRAM 0x2D0D), inverts it and writes the 0x20-byte row holding it to SRAM 0x2D00,
 * so the Game Boy game rejects the main save. The same row is also written to 0x7F00, after pokecrystal's sBox14End (0x7E2E); the backup checksum
 * sBackupChecksum (0x1F0D) is not touched. Called by GbSave_InvalidateMainSaveChecksum. */
s32 GbSave_InvalidateCrystalChecksum(s32 arg0) {
    Arg1_80057F58 data;
    s32 result;
    s64 padding; // FAKE: pads the frame; never accessed

    data = ((GbSavePortView *)D_80128570)[arg0].save_data;
    GbSave_ComputeChecksumRange(data.p + 9, data.p + US_JP(0xB82, 0xAE2), data.p + 0xD0D);
    *(u16 *)(data.p + 0xD0D) ^= 0xFFFF;
    result = GbPak_WriteVerified(arg0, (s32)(data.p + 0xD00), 0x2D00, 0x20);
    result &= GbPak_WriteVerified(arg0, (s32)(data.p + 0xD00), 0x7F00, 0x20);
    return result;
}

/* Invalidates the main-save checksum of the Game Boy save in port arg0 by calling the generation's
 * invalidate function (GbSave_InvalidateGen1Checksum, ...GoldSilver..., ...Crystal..., which XOR it).
 * The Trade Machine calls it before it writes boxes and mail, and restores a valid checksum when it
 * commits, so a power cut mid-trade leaves an invalid save. Stadium 1: GbSave_InvalidateMainDataChecksum. */
s32 GbSave_InvalidateMainSaveChecksum(s32 arg0) {
    s32 result = 0;
    switch (func_8005D92C(arg0)) {
    case 1:
    case 2:
    case 3:
    case 4:
        result = GbSave_InvalidateGen1Checksum(arg0);
        break;
    case 5:
    case 6:
        result = GbSave_InvalidateGoldSilverChecksum(arg0);
        break;
    case 7:
        result = GbSave_InvalidateCrystalChecksum(arg0);
        break;
    }
    return result;
}

extern s32 GbPak_ReadCommand(s32, u8 *, s32, s32);
extern s32 GbSave_WriteGen1BoxBank(s32, s32);
/* Reads one Red/Blue/Yellow PC box bank (six 0x462-byte boxes and their checksums, 0x1A60 bytes) from cartridge SRAM 0x4000 (arg1 0: pokered sBox1, bank 2) or 0x6000
 * (arg1 1: sBox7, bank 3) into the port's box buffer at arg1 * 0x1A60. Returns 1 on success.
 * pj64 (Dec 20 hunt on a382167): hit entering Pokemon Lab with a Gen 1 Red Pak, called from GbSave_ReadGen1BoxBanks+0xC. */
s32 GbSave_ReadGen1BoxBank(s32 arg0, s32 arg1) {
    s32 base = (s32)((unk_D_801285D0 *)D_801285D4)[arg0].unk_00;
    s32 size = (arg1 == 0) ? 0x4000 : 0x6000;
    return GbPak_ReadCommand(arg0, base + arg1 * US_JP(0x1A60, 0x15A0), size, US_JP(0x1A60, 0x15A0)) == 0;
}

/* Reads both Red/Blue/Yellow PC box banks (SRAM 0x4000 and 0x6000, 0x1A60 bytes each: pokered sBox1-sBox6 and
 * sBox7-sBox12 plus sBank2/sBank3 box checksums at +0x1A4C) into the port's box buffer. Returns 1 only if both
 * reads succeed. Called by GbSave_ReadBoxBanks.
 * pj64 (Dec 20 hunt on a382167): hit entering Pokemon Lab with a Gen 1 Red Pak, called from GbSave_ReadBoxBanks+0x40. */
s32 GbSave_ReadGen1BoxBanks(s32 arg0) {
    if (GbSave_ReadGen1BoxBank(arg0, 0) != 0) {
        return GbSave_ReadGen1BoxBank(arg0, 1);
    }
    return 0;
}

extern s32 GbSave_ReadRtcTime(u8, u16 *, u8 *, u8 *, u8 *, u8);
extern s32 GbPak_ReadCommand();

/* Reads the 0x3E40-byte Gold/Silver/Crystal PC box area at SRAM 0x4000 (banks 2 and 3) into the port's
 * box buffer. Returns 1 on success. */
s32 GbSave_ReadGen2BoxBanks(s32 arg0) {
    return GbPak_ReadCommand(arg0, ((unk_D_801285D0 *)D_801285D4)[arg0].unk_00, 0x4000, US_JP(0x3E40, 0x2FE0)) == 0;
}

/* Reads the PC box banks of the cartridge in port arg0, picking the Gen 1 (GbSave_ReadGen1BoxBanks) or Gen 2
 * (GbSave_ReadGen2BoxBanks) layout from the detected version. Called by GbSave_LoadBoxData. */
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
        result = GbSave_ReadGen2BoxBanks(arg0);
        break;
    }
    return result;
}

/* Writes Red/Blue/Yellow box bank arg1 (0: cartridge SRAM 0x4000, pokered sBox1-sBox6; 1: 0x6000, sBox7-sBox12;
 * 0x1A60 bytes including the bank's box checksums) from the port's box buffer through GbPak_WriteVerified.
 * Called by GbSave_WriteGen1BoxBanks.
 * pj64 (Dec 20 hunt on a382167): hit saving PC box changes on a Gen 1 Red Pak, called from GbSave_WriteGen1BoxBanks+0xC. */
s32 GbSave_WriteGen1BoxBank(s32 arg0, s32 arg1) {
    s32 base = (s32)((unk_D_801285D0 *)D_801285D4)[arg0].unk_00;
    s32 size = (arg1 == 0) ? 0x4000 : 0x6000;
    return GbPak_WriteVerified(arg0, base + arg1 * US_JP(0x1A60, 0x15A0), size, US_JP(0x1A60, 0x15A0));
}

/* Writes both Red/Blue/Yellow PC box banks back to the cartridge with GbSave_WriteGen1BoxBank; returns 1 only if
 * both writes succeed. Called by GbSave_WriteBoxBanks.
 * pj64 (Dec 20 hunt on a382167): hit saving PC box changes on a Gen 1 Red Pak, called from GbSave_WriteBoxBanks+0x40. */
s32 GbSave_WriteGen1BoxBanks(s32 arg0) {
    if (GbSave_WriteGen1BoxBank(arg0, 0) != 0) {
        return GbSave_WriteGen1BoxBank(arg0, 1);
    }
    return 0;
}

/* Writes the Gold/Silver/Crystal PC box buffer back to cartridge SRAM 0x4000-0x7E3F: pokegold/pokecrystal sBox1-sBox7
 * (0x4000-0x5E2D) and sBox8-sBox14 (0x6000-0x7E2D). Has no return statement; GbSave_WriteBoxBanks uses whatever
 * GbPak_WriteVerified left in v0. Called by GbSave_WriteBoxBanks. */
s32 GbSave_WriteGen2BoxBanks(s32 arg0) {
    GbPak_WriteVerified(arg0, (s32)((unk_D_801285D0 *)D_801285D4)[arg0].unk_00, 0x4000, US_JP(0x3E40, 0x2FE0));
}

/* Writes the port's cached PC box buffer back to the cartridge (buffer to cartridge): both Red/Blue/Yellow box banks at SRAM 0x4000/0x6000 (GbSave_WriteGen1BoxBanks)
 * or the Gold/Silver/Crystal box area at 0x4000 (GbSave_WriteGen2BoxBanks), chosen by the detected version. */
s32 GbSave_WriteBoxBanks(s32 arg0) {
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

extern s32 GbSave_CacheTrainerInfo(s32);
extern s32 GbSave_GetRecordCount(s32, s32, s32);
extern s32 GbSave_WriteMailAndGiftBlock(s32);
extern s32 GbPak_ValidateAndRefresh(s32, u8 *, u8 *);
extern s32 GbTower_CheckPakRemoved(s32, u8);
extern s32 GbSave_WriteMainSave(s32 arg0);
s32 GbSave_WriteRequestedBuffers(s32 port, u8 flags) {
    u8 status;
    s32 result = 1;
    s32 touched = 0;
    if (GbPak_ValidateAndRefresh(port, &status, D_80128570 + port * 112 + 40) == 0) {
        Game_ShutdownAndLoadFragment(port, 2);
    }
    if ((flags & 2) && (*(u32 *)(D_80128570 + port * 112) & 2)) {
        result &= GbSave_WriteMailAndGiftBlock(port);
        touched = 1;
    }
    if ((flags & 1) && (*(u32 *)(D_80128570 + port * 112) & 1)) {
        result &= GbSave_WriteMainSave(port), touched = 1;
        if (result != 0) {
            GbSave_CacheTrainerInfo(port);
            (D_80128570 + port * 112)[72] = GbSave_GetRecordCount(32, port, 0);
        }
    }
    if ((flags & 4) && (*(u32 *)(D_80128570 + port * 112) & 4)) {
        result &= GbSave_WriteBoxBanks(port), touched = 1;
    }
#ifdef VERSION_JP
    if ((flags & 8) && (*(u32 *)(D_80128570 + port * 112) & 8)) {
        result &= func_jp_80058CD4(port), touched = 1;
    }
    if ((flags & 0x10) && (*(u32 *)(D_80128570 + port * 112) & 0x10)) {
        result &= func_jp_80058D5C(port), touched = 1;
    }
#endif
    result &= GbTower_CheckPakRemoved(port, status);
    return result & touched;
}

/* Writes the cached PC boxes of port arg0 to the cartridge (GbSave_WriteRequestedBuffers flag 4, which revalidates the Transfer Pak first). Called by the Trade Machine and debug Pokemon editor fragments. */
void GbSave_CommitBoxes(s32 arg0) {
    GbSave_WriteRequestedBuffers(arg0, 4);
}

/* Fills the port's Red/Blue/Yellow box buffer (two 0x1A60-byte banks) with 0xFF and sets the Pokemon count of all twelve boxes (six per bank, 0x462 bytes each) to 0. */
void GbSave_ClearGen1Boxes(s32 arg0)
{
    s32 i;
    struct Buffer { u8 *data; } buffer;

    buffer = *(struct Buffer *)&((GbSavePortView *)D_80128570)[arg0].unk_64;
    HAL_Memset(buffer.data, 0xFF, US_JP(0x34C0, 0x2B40));
    for (i = 0; i < US_JP(6, 4); i++) {
        buffer.data[i * US_JP(0x462, 0x566)] = 0;
        buffer.data[i * US_JP(0x462, 0x566) + US_JP(0x1A60, 0x15A0)] = 0;
    }
}

/* Fills the port's Gold/Silver/Crystal box buffer with 0xFF and sets the Pokemon count of the seven 0x450-byte boxes in each 0x2000-byte half (SRAM banks 2 and 3) to 0.
 * Unreachable for Gen 2: GbSave_LoadBoxData only calls GbSave_ClearBoxBuffers when GbSave_GetCurrentBoxNumber <= 0, but for Gen 2 (versions 5-7) it returns u8 + 1 (1-256). */
void GbSave_ClearGen2Boxes(s32 arg0)
{
#ifndef VERSION_JP
    s32 i;
#endif
    Batch59578Buffer buffer;

    buffer = *(Batch59578Buffer *)&((GbSavePortView *)D_80128570)[arg0].unk_64;
    HAL_Memset(buffer.data, 0xFF, US_JP(0x3E40, 0x2FE0));
#ifdef VERSION_JP
    buffer.data[0] = 0;
    buffer.data[0x54A] = 0;
    buffer.data[0xA94] = 0;
    buffer.data[0xFDE] = 0;
    buffer.data[0x1528] = 0;
    buffer.data[0x1A72] = 0;
    buffer.data[0x2000] = 0;
    buffer.data[0x254A] = 0;
    buffer.data[0x2A94] = 0;
#else
    for (i = 0; i < 7; i++) {
        buffer.data[i * 0x450] = 0;
        buffer.data[i * 0x450 + 0x2000] = 0;
    }
#endif
}

extern void GbSave_ClearGen1Boxes(s32 arg0);
extern void GbSave_ClearGen2Boxes(s32 arg0);
/* Resets the port's cached PC boxes to empty with the Gen 1 (GbSave_ClearGen1Boxes, versions 1-4) or Gen 2
 * (GbSave_ClearGen2Boxes, versions 5-7) layout. Called by GbSave_LoadBoxData. */
void GbSave_ClearBoxBuffers(s32 arg0) {
    switch (func_8005D92C(arg0)) {
        case 1: case 2: case 3: case 4:
            GbSave_ClearGen1Boxes(arg0);
            break;
        case 5: case 6: case 7:
            GbSave_ClearGen2Boxes(arg0);
            break;
    }
}

/* Memory-pool free callback for the Transfer Pak buffers (registered by GbSave_LoadMainSave, GbSave_LoadBoxData and GbSave_LoadMailAndGiftData). The pool tag names the buffer
 * and port ('DAT0'-'DAT3' main save, 'BOX0'-'BOX3' boxes, 'DT20'-'DT23' SRAM bank 0 mail/Mystery Gift block, 'PTP0'-'PTP3', 'DLD0'-'DLD3'); clears that buffer's pointer and loaded flag. */
void GbSave_OnBufferFreed(s32 arg0, u32 arg1) {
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
        gGbSaveDldBuffers[index] = 0;
    }
}


/* Sets port flags from the map the Game Boy save was made on: 0x100 for a Pokemon Center (the 12 Red/Blue/Yellow center map IDs in D_800972E0 against pokered wCurMap,
 * or the Gold/Silver (23) / Crystal (24) map group and number pairs in D_800972EC / D_8009731C against wMapGroup/wMapNumber),
 * 0x10000 for the player's room (group 24, map 7: PLAYERS_HOUSE_2F) and 0x20100 for Pokemon Center 2F (group 20, map 1: POKECENTER_2F). */
void GbSave_ClassifySaveLocation(s32 arg0) {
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
        b = data.p[US_JP(0x8A, 0x80)];
        for (i = 0; i < 12; i++) {
            if (b == D_800972E0[i]) {
                *(u32 *)&D_80128570[arg0 * 112] |= 0x100;
                break;
            }
        }
        break;
    case 5:
    case 6:
        b = data.p[US_JP(0x869, 0x81D)];
        a = data.p[US_JP(0x868, 0x81C)];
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
        b = data.p[US_JP(0x844, 0x7F9)];
        a = data.p[US_JP(0x843, 0x7F8)];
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

extern s32 GbSave_ReadMainSave(s32 arg0);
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
        ((GbSavePortView *)D_80128570)[port].save_data.p = (u8 *)main_pool_alloc_with_func(US_JP(4032, 4128), 0, port + 0x44415430, GbSave_OnBufferFreed);
        break;
    case 5:
    case 6:
        ((GbSavePortView *)D_80128570)[port].save_data.p = (u8 *)main_pool_alloc_with_func(US_JP(3456, 3360), 0, port + 0x44415430, GbSave_OnBufferFreed);
        break;
    case 7:
        ((GbSavePortView *)D_80128570)[port].save_data.p = (u8 *)main_pool_alloc_with_func(3360, 0, port + 0x44415430, GbSave_OnBufferFreed);
        break;
    }
    if (((GbSavePortView *)D_80128570)[port].save_data.p != NULL) {
        ((GbSavePortView *)D_80128570)[port].flags |= 1;
        result = GbSave_ReadMainSave(port);
        if (result == 0) {
            main_pool_try_free(((GbSavePortView *)D_80128570)[port].save_data.p);
        }
    }
#ifdef VERSION_JP
    if (result != 0) {
        if (GbSave_IsGen1Cartridge(port) == 0 &&
            (((GbSavePortView *)D_80128570)[port].save_data.p[8] != 99 || ((GbSavePortView *)D_80128570)[port].save_data.p[0xD0F] != 127)) {
            return 5;
        }
        return 0;
    }
#else
    if (result != 0) {
        switch ((u32)func_8005D92C(port)) {
        case 5:
        case 6:
            if (((GbSavePortView *)D_80128570)[port].save_data.p[8] == 99 && ((GbSavePortView *)D_80128570)[port].save_data.p[US_JP(3435, 3343)] == 127) {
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
#endif
    return 3;
}

extern s32 GbSave_ReadGiftDataAndSyncFlags(s32);

/* Allocates the port's 0x640-byte buffer (main pool tag 'DT20' + port) and reads SRAM bank 0 0x0600-0x0C3F
 * of a Gen 2 cartridge into it: party mail and its backup, the mailboxes and their backup, and the Mystery
 * Gift data (pokecrystal sram.asm sPartyMail..sMysteryGiftTrainer). Then syncs the received gift
 * decorations to event flags. Returns 1 if already loaded; frees the buffer on failure. */
s32 GbSave_LoadMailAndGiftData(s32 arg0) {
    s32 result = 0;
    if ((((GbSavePortView *)D_80128570)[arg0].flags & 2) != 0) return 1;
    ((GbSavePortView *)D_80128570)[arg0].unk_68 = (u8 *)main_pool_alloc_with_func(US_JP(0x640, 0x600), 0, arg0 + 0x44543230, (s32)GbSave_OnBufferFreed);
    if (((GbSavePortView *)D_80128570)[arg0].unk_68 != NULL) {
        ((GbSavePortView *)D_80128570)[arg0].flags |= 2;
        result = GbSave_ReadGiftDataAndSyncFlags(arg0);
        if (result == 0) main_pool_try_free(((GbSavePortView *)D_80128570)[arg0].unk_68);
    }
    return result;
}
#ifdef VERSION_JP
/* Kin Gin only: allocates the port's 0x180-byte Pokémon Center buffer (main pool tag 'PTP0' + port) and reads the block into it.
 * Returns 1 if already loaded; frees the buffer on failure. */
s32 func_jp_80059D94(s32 arg0) {
    s32 result = 0;
    if ((((GbSavePortView *)D_80128570)[arg0].flags & 8) != 0) return 1;
    ((GbSavePortView *)D_80128570)[arg0].unk_6C = (u8 *)main_pool_alloc_with_func(0x180, 0, arg0 + 0x50545030, (s32)GbSave_OnBufferFreed);
    if (((GbSavePortView *)D_80128570)[arg0].unk_6C != NULL) {
        ((GbSavePortView *)D_80128570)[arg0].flags |= 8;
        result = func_jp_8005878C(arg0);
        if (result == 0) main_pool_try_free(((GbSavePortView *)D_80128570)[arg0].unk_6C);
    }
    return result;
}

/* Kin Gin only: allocates the port's 0x1000-byte download buffer (main pool tag 'DLD0' + port) and reads the block into it.
 * Returns 1 if already loaded; frees the buffer on failure. */
s32 func_jp_80059E54(s32 arg0) {
    s32 result = 0;
    if ((((GbSavePortView *)D_80128570)[arg0].flags & 0x10) != 0) return 1;
    gGbSaveDldBuffers[arg0] = main_pool_alloc_with_func(0x1000, 0, arg0 + 0x444C4430, (s32)GbSave_OnBufferFreed);
    if (gGbSaveDldBuffers[arg0] != NULL) {
        ((GbSavePortView *)D_80128570)[arg0].flags |= 0x10;
        result = func_jp_80058810(arg0);
        if (result == 0) main_pool_try_free(gGbSaveDldBuffers[arg0]);
    }
    return result;
}
#else
/* Empty filler function after GbSave_LoadMailAndGiftData; nothing calls or references it. */
void func_80059D00_padding(void) {}
/* Empty filler function after GbSave_LoadMailAndGiftData; nothing calls or references it. */
void func_80059D00_padding2(void) {}
#endif

extern s32 GbSave_IsGen1Cartridge(s32 arg0);
/* Allocates the port's PC box buffer (main pool tag 'BOX0' + port; 0x34C0 bytes for Gen 1,
 * 0x3E40 for Gen 2) and reads the cartridge's boxes into it. Returns 1 if already loaded. */
s32 GbSave_LoadBoxData(s32 arg0)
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
    if (GbSave_IsGen1Cartridge(arg0) != 0) {
        p->unk_64 = (u8 *)main_pool_alloc_with_func(US_JP(0x34C0, 0x2B40), 0, arg0 + 0x424F5830, GbSave_OnBufferFreed);
    } else {
        p->unk_64 = (u8 *)main_pool_alloc_with_func(US_JP(0x3E40, 0x2FE0), 0, arg0 + 0x424F5830, GbSave_OnBufferFreed);
    }
    if (p->unk_64 != NULL) {
        p->flags |= 4;
        if (GbSave_GetCurrentBoxNumber(arg0) > 0) {
            result = GbSave_ReadBoxBanks(arg0);
            if (result == 0) {
                main_pool_try_free(p->unk_64);
            }
        } else {
            GbSave_SetGen1HasChangedBoxes(arg0);
            GbSave_ClearBoxBuffers(arg0);
            result = 1;
        }
    }
    return result;
}

extern s8 GbSave_LoadMainSave(s32);
extern s32 GbPak_ValidateAndRefresh(s32, u8 *, u8 *);
extern s32 GbTower_CheckPakRemoved(s32, u8);
extern s32 GbSave_IsGen1Cartridge(s32 arg0);
extern s32 GbSave_LoadBoxData(s32 arg0);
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
            result &= GbSave_LoadBoxData(port);
        }
#ifdef VERSION_JP
        if (GbSave_IsGen1Cartridge(port) == 0) {
            if (flags & 2) {
                result &= GbSave_LoadMailAndGiftData(port);
            }
            if (func_80057A5C(port) != 0) {
                if (flags & 8) {
                    result &= func_jp_80059D94(port);
                }
                if (flags & 0x10) {
                    result &= func_jp_80059E54(port);
                }
            }
        }
#else
        if (GbSave_IsGen1Cartridge(port) == 0 && (flags & 2)) {
            result &= GbSave_LoadMailAndGiftData(port);
        }
#endif
        if (GbTower_CheckPakRemoved(port, status) == 0) {
            Game_ShutdownAndLoadFragment(port, 2);
        }
    }
    return result;
}

/* Loads only the main save of port arg0 (GbSave_LoadRequestedBuffers flag 1). */
s32 GbSave_LoadMainSaveBuffer(s32 arg0) {
    return GbSave_LoadRequestedBuffers(arg0, 1);
}

/* Loads the SRAM bank 0 mail and Mystery Gift block (0x0600-0x0C3F) of port arg0 (GbSave_LoadRequestedBuffers flag 2; Gen 2 cartridges only).
 * Called by the Mystery Gift, debug item editor and debug clock editor fragments. */
void GbSave_LoadMailAndGiftBlock(s32 arg0) {
    GbSave_LoadRequestedBuffers(arg0, 2);
}

/* Loads the main save and the PC boxes of port arg0 (GbSave_LoadRequestedBuffers flags 1 | 4). No caller outside this file was found. */
void GbSave_LoadMainSaveAndBoxes(s32 arg0) {
    GbSave_LoadRequestedBuffers(arg0, 5);
}

/* Calls GbSave_LoadRequestedBuffers with flag 8, which selects no buffer, so it only revalidates
 * the Transfer Pak on port arg0. */
void GbSave_LoadRequestedBuffersFlag08(s32 arg0) {
    GbSave_LoadRequestedBuffers(arg0, 8);
}

/* Calls GbSave_LoadRequestedBuffers with flag 0x10, which selects no buffer, so it only revalidates
 * the Transfer Pak on port arg0. */
void GbSave_LoadRequestedBuffersFlag10(s32 arg0) {
    GbSave_LoadRequestedBuffers(arg0, 16);
}

/* Loads the main save and PC boxes of port arg0, then rebuilds the port's bitmap of species held in the party and boxes (GbSave_BuildSpeciesBitmap). Returns the load result. */
s32 GbSave_LoadMainSaveAndBoxSpecies(s32 arg0) {
    s32 result = GbSave_LoadRequestedBuffers(arg0, 5);
    if (result != 0) {
        GbSave_BuildSpeciesBitmap(arg0);
    }
    return result;
}

/* Loads the main save, the SRAM bank 0 mail and Mystery Gift block and the PC boxes of port arg0 (flags 7, every buffer GbSave_LoadRequestedBuffers loads),
 * then rebuilds the party/box species bitmap. Returns the load result. Called from //@src/6DEC0.c and the Trade Machine fragment. */
s32 GbSave_LoadAllAndBoxSpecies(s32 arg0) {
    s32 result = GbSave_LoadRequestedBuffers(arg0, 7);
    if (result != 0) {
        GbSave_BuildSpeciesBitmap(arg0);
    }
    return result;
}

/* Loads every save buffer of port arg0 (flags 0xFF) and, on success, calls GbSave_BuildSpeciesBitmap. */
s32 GbSave_LoadAllBuffers(s32 arg0) {
    s32 result = GbSave_LoadRequestedBuffers(arg0, 0xFF);
    if (result != 0) {
        GbSave_BuildSpeciesBitmap(arg0);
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
    gGbSaveDldBuffers[port] = 0;
    D_80128740[port] = 0;
    D_80128744[port] = 0;
    _bzero((s32)((u8 *)record + 73), 7);
}

extern s32 GbPak_IsCartOff(s32);
extern s32 GbPak_IsCartOn(s32);
extern s32 GbPak_InitializeCartridge(s32);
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
        if (GbPak_InitializeCartridge(arg0) != 0) {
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

extern s32 GbSave_IdentifyFormat(s32);
extern s32 GbTower_VerifyPakStillInserted(s32, u8 *);
extern s32 GbTower_CheckPakRemoved(s32, u8);
extern void GbPak_ClearPortState(u8);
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
        GbPak_ClearPortState((u8)port);
        GbSave_ResetPortCache((u8)port);
    }
    return result;
}

/* mkdraft:GbSave_CollectGen1FeatureFlags begin */
extern s32 GbSave_GetRecordCount(s32, s32, s32);
// Item lists: bag at save_data + 0x4A (GbSave_GetRecordCount command 43) and PC items at
// save_data + 0x267 (command 34), two bytes per entry.
//
// The port state base (D_80128570 + port * 112) is written inline rather than
// held in a local: IDO folds the repeated expression into one common
// subexpression and spills it once for the whole body.


/* Red/Blue/Yellow branch of the feature-flag scan: caches the party count, sets port flag 0x200 from bit 5 of pokered wEventFlags+4 and 0x400 from bit 0 of wEventFlags+0xAA,
 * and flag 0x4000 when the bag (wBagItems) or PC (wBoxItems) holds a Coin Case. What flags 0x200 and 0x400 enable in Stadium is not established. */
void GbSave_CollectGen1FeatureFlags(s32 port) {
    s32 item_index;
    s32 item_count;
    u8 item;
    u8 *save_data;

    save_data = ((GbSavePortView *)D_80128570)[port].save_data.p;
    ((GbSavePortView *)D_80128570)[port].unk_48 = GbSave_GetRecordCount(32, port, 0);
    if (*(s8 *)(save_data + US_JP(0x477, 0x46D)) & 0x20) {
        ((GbSavePortView *)D_80128570)[port].flags |= 0x200;
    }
    if (*(s8 *)(save_data + US_JP(0x51D, 0x513)) & 1) {
        ((GbSavePortView *)D_80128570)[port].flags |= 0x400;
    }
    item_count = GbSave_GetRecordCount(43, port, 0);
    for (item_index = 0; item_index < item_count; item_index++) {
        item = save_data[item_index * 2 + US_JP(0x4A, 0x45)];
        if (item == RGBY_COIN_CASE) {
            ((GbSavePortView *)D_80128570)[port].flags |= 0x4000;
        }
    }
    item_count = GbSave_GetRecordCount(34, port, 0);
    for (item_index = 0; item_index < item_count; item_index++) {
        item = save_data[item_index * 2 + US_JP(0x267, 0x25D)];
        if (item == RGBY_COIN_CASE) {
            ((GbSavePortView *)D_80128570)[port].flags |= 0x4000;
        }
    }
}
/* mkdraft:GbSave_CollectGen1FeatureFlags end */

// Unreferenced `jr ra; nop` pair at 0x8005A5BC, immediately after GbSave_CollectGen1FeatureFlags and
// before GbSave_FlagEventMailItem.
//@asm/us/nonmatchings/585D0/GbSave_CollectGen1FeatureFlags.s
void func_8005A468_padding(void) {}

/* Sets bit 0x01 of *arg1 if item arg0 is BLUESKY MAIL (0xBB) and bit 0x02 if it is MIRAGE MAIL (0xBD).
 * Returns the updated flags. */
u8 GbSave_FlagEventMailItem(u8 arg0, u8 *arg1) {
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

extern s32 GbSave_GetRecordCount(s32, s32, s32);
extern s32 GbPak_ReadCommand(s32, u8 *, s32, s32);
extern s32 GbSave_TestEventFlag(s32, u16);
extern void Save_CommitTypedRecord(s32, s32);
extern u8 GbSave_FlagEventMailItem(u8, u8 *);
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
    port_state[72] = GbSave_GetRecordCount(32, port, 0);
    if (GbPak_ReadCommand(port, command_block, US_JP(0xBE0, 0xB40), 32) == 0 && command_block[US_JP(5, 0x13)] != 255) {
        *(u32 *)port_state |= 0x1000;
        if (command_block[US_JP(4, 0x12)] != 0) {
            *(u32 *)port_state |= 0x2000;
        }
    }
    if (GbSave_TestEventFlag(port, 68) != 0) {
        *(u32 *)port_state |= 0x800;
    }
    if (GbSave_TestEventFlag(port, 31) != 0) {
        *(u32 *)port_state |= 0x100000;
    }
    progress = payload[US_JP(976, 945)];
    if (progress & 1) {
        *(u32 *)port_state |= 0x200;
    }
    progress = payload[US_JP(976, 945)];
    if (progress & 2) {
        *(u32 *)port_state |= 0x200000;
    }
    progress = payload[US_JP(976, 945)];
    if (progress & 64) {
        *(u32 *)port_state |= 0x80000;
    }
    flags = Save_GetAcademyItemFlags();
    item_count = GbSave_GetRecordCount(44, port, 0);
    item_index = 0;
    if (item_count > 0) {
        item_cursor = payload;
        do {
            item = item_cursor[item_index + US_JP(1089, 1058)];
            if (item == COIN_CASE) {
                *(u32 *)port_state |= 0x4000;
            }
            item_index++;
        } while (item_index < item_count);
    }
    item_count = GbSave_GetRecordCount(32, port, 0);
    item_index = 0;
    if (item_count > 0) {
        item_cursor = save_data + US_JP(2186, 2110);
        do {
            GbSave_FlagEventMailItem(((u8 (*)[48])(item_cursor + 8))[item_index][1], &flags);
            item_index++;
        } while (item_index < item_count);
    }
    item_count = GbSave_GetRecordCount(43, port, 0);
    item_index = 0;
    if (item_count > 0) {
        item_cursor = payload;
        do {
            GbSave_FlagEventMailItem(((u8 (*)[2])(item_cursor + US_JP(1047, 1016)))[item_index][0], &flags);
            item_index++;
        } while (item_index < item_count);
    }
    item_count = GbSave_GetRecordCount(34, port, 0);
    item_index = 0;
    if (item_count > 0) {
        item_cursor = payload;
        do {
            item = ((u8 (*)[2])(item_cursor + US_JP(1142, 1111)))[item_index][0];
            if (item == COIN_CASE) {
                *(u32 *)port_state |= 0x4000;
            }
            GbSave_FlagEventMailItem(item, &flags);
            item_index++;
        } while (item_index < item_count);
    }
    if (flags != Save_GetAcademyItemFlags()) {
        Save_SetAcademyItemFlags(flags);
        Save_CommitTypedRecord(19, 0);
    }
}

/* Empty function; nothing calls or references it.
 * No caller in the US build: no C, asm or ROM-table reference (static scan of a382167). */
void func_8005A8E4(void) {
}

/* ORs a bit into *arg1 for a Crystal key item: Clear Bell sets bit 3, Blue Card sets bit 2; other items change nothing. Returns the updated flags. Called by GbSave_CollectCrystalFeatureFlags. */
u8 GbSave_AddCrystalKeyItemFlag(u8 arg0, u8 *arg1) {
    arg0 = arg0 & 0xFF; // FAKE
    if (arg0 != CLEAR_BELL) {
        if (arg0 == BLUE_CARD) {
            *arg1 |= 4;
        }
    } else {
        *arg1 |= 8;
    }
    return *arg1;
}

#ifdef VERSION_JP
/* Kin Gin only: returns 1 when address 0xE800 of port arg0 holds the complement of the byte at 0x9000 and that byte is not
 * 0xFF. Also sets option flag 4 in the save file the first time. */
u8 func_jp_8005AAB8(u8 arg0) {
    u8 block_a[0x20];
    u8 block_b[0x20];
    u8 result = 0;
    struct { u16 unknown_00; u16 flags; u32 unknown_04[3]; } options;

    if (GbPak_ReadCommand(arg0, block_a, 0x9000, 0x20) == 0 && GbPak_ReadCommand(arg0, block_b, 0xE800, 0x20) == 0) {
        if ((block_a[0] ^ block_b[0]) == 0xFF && block_a[0] != 0xFF) {
            result = 1;
        }
    }
    if (result) {
        Save_GetOptions(&options);
        if (!(options.flags & 4)) {
            options.flags |= 4;
            Save_SetOptions(&options);
            Save_CommitTypedRecord(0x14, 0);
        }
    }
    return result;
}
#endif

extern s32 GbPak_ReadCommand(s32, u8 *, s32, s32);
void GbSave_ReadAuxiliaryStatus(u8 port) {
    u8 block[32];
    if (GbPak_ReadCommand(port, block, 0x8000, sizeof(block)) == 0) {
        _bcopy(block, D_80128570 + (u32)port * 112 + 0x49, 7);
    }
}

extern void Save_GetOptions(void *);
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
#ifndef VERSION_JP
    struct { u16 unknown_00; u16 flags; u32 unknown_04[3]; } persistent_status;
#endif
    port_state = (D_80128570 + port * 112);
    save_data = ((GbSavePortView *)port_state)->save_data.p;
    payload = save_data + 9;
    port_state[72] = GbSave_GetRecordCount(32, port, 0);
    if (GbPak_ReadCommand(port, command_block, US_JP(0xBE0, 0xB40), 32) == 0 && command_block[US_JP(5, 0x13)] != 255) {
        *(u32 *)port_state |= 0x1000;
        if (command_block[US_JP(4, 0x12)] != 0) {
            *(u32 *)port_state |= 0x2000;
        }
    }
#ifdef VERSION_JP
    if (GbPak_ReadCommand(port, command_block, 0xAA20, 0x20) == 0 && (command_block[0x1E] == 1 || command_block[0x1E] == 2)) {
        *(u32 *)port_state |= 0x40000;
    }
#endif
    if (GbSave_TestEventFlag(port, 68) != 0) {
        *(u32 *)port_state |= 0x800;
    }
    if (GbSave_TestEventFlag(port, 31) != 0) {
        *(u32 *)port_state |= 0x100000;
    }
    progress_flags = payload[US_JP(977, 947)];
    if (progress_flags & 1) {
        *(u32 *)port_state |= 0x200;
    }
    progress_flags = payload[US_JP(977, 947)];
    if (progress_flags & 2) {
        *(u32 *)port_state |= 0x200000;
    }
    progress_flags = payload[US_JP(977, 947)];
    if (progress_flags & 64) {
        *(u32 *)port_state |= 0x80000;
    }
    ((u8 *)&item_and_features)[1] = Save_GetAcademyItemFlags();
    item_count = GbSave_GetRecordCount(44, port, 0);
    item_index = 0;
    if (item_count > 0) {
        item_cursor = payload;
        do {
            current_item = item_cursor[item_index + US_JP(1090, 1060)];
            if (current_item == COIN_CASE) {
                *(u32 *)port_state |= 0x4000;
            }
            GbSave_AddCrystalKeyItemFlag(current_item, &((u8 *)&item_and_features)[1]);
            item_index++;
        } while (item_index < item_count);
    }
    item_count = GbSave_GetRecordCount(32, port, 0);
    item_index = 0;
    if (item_count > 0) {
        item_cursor = save_data + US_JP(2149, 2074);
        do {
            GbSave_FlagEventMailItem(((u8 (*)[48])(item_cursor + 8))[item_index][1], &((u8 *)&item_and_features)[1]);
            item_index++;
        } while (item_index < item_count);
    }
    item_count = GbSave_GetRecordCount(43, port, 0);
    item_index = 0;
    if (item_count > 0) {
        item_cursor = payload;
        do {
            GbSave_FlagEventMailItem(((u8 (*)[2])(item_cursor + US_JP(1048, 1018)))[item_index][0], &((u8 *)&item_and_features)[1]);
            item_index++;
        } while (item_index < item_count);
    }
    item_count = GbSave_GetRecordCount(34, port, 0);
    item_index = 0;
    if (item_count > 0) {
        item_cursor = payload;
        do {
            current_item = ((u8 (*)[2])(item_cursor + US_JP(1143, 1113)))[item_index][0];
            if (current_item == COIN_CASE) {
                *(u32 *)port_state |= 0x4000;
            }
            ((u8 *)&item_and_features)[0] = current_item;
            GbSave_AddCrystalKeyItemFlag(current_item, &((u8 *)&item_and_features)[1]);
            GbSave_FlagEventMailItem(((u8 *)&item_and_features)[0], &((u8 *)&item_and_features)[1]);
            item_index++;
        } while (item_index < item_count);
    }
#ifndef VERSION_JP
    Save_GetOptions(&persistent_status);
    if ((persistent_status.flags & 0x100) == 0) {
        persistent_status.flags |= 0x100;
        Save_SetOptions(&persistent_status);
        Save_CommitTypedRecord(20, 0);
    }
#endif
    if (GbSave_TestEventFlag(port, 0x340) != 0) {
        ((u8 *)&item_and_features)[1] |= 0x10;
    }
#ifdef VERSION_JP
    if (func_jp_8005AAB8((u8)port) != 0) {
        ((u8 *)&item_and_features)[1] |= 0x20;
        *(u32 *)port_state |= 0x8000;
    }
#endif
    GbSave_ReadAuxiliaryStatus((u8)port);
    if (((u8 *)&item_and_features)[1] != Save_GetAcademyItemFlags()) {
        Save_SetAcademyItemFlags(((u8 *)&item_and_features)[1]);
        Save_CommitTypedRecord(19, 0);
    }
}

extern void GbSave_CollectGen1FeatureFlags(s32);
extern void GbSave_CollectGsFeatureFlags(s32);
extern void GbSave_CollectCrystalFeatureFlags(s32);
/* Collects the port's feature flags with the collector for its cartridge version. */
void GbSave_CollectFeatureFlags(s32 arg0) {
    switch (func_8005D92C(arg0)) {
        case 1: case 2: case 3: case 4:
            GbSave_CollectGen1FeatureFlags(arg0);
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
extern s32 GbSave_CacheTrainerInfo(s32);
extern void GbSave_ClassifySaveLocation(s32);
extern void GbSave_CollectFeatureFlags(s32);
/* Clears the port's per-save flags and loads its main save. On success it also runs
 * GbSave_CacheTrainerInfo, GbSave_ClassifySaveLocation and GbSave_CollectFeatureFlags. */
void GbSave_LoadPortSave(s32 arg0) {
    u8 *record = D_80128570 + arg0 * 112;
    s8 result;
    *(s32 *)record &= 0xFF0000FF;
    result = GbSave_LoadMainSave(arg0);
    record[5] = result;
    if ((result & 0xFF) == 0) {
        GbSave_CacheTrainerInfo(arg0);
        GbSave_ClassifySaveLocation(arg0);
        GbSave_CollectFeatureFlags(arg0);
    }
}

extern void Save_EnsureBankLoaded(s32);
extern s32 GbPak_ReadIdAndDetectRam(s32, u8 *, void *);
extern void Save_FlushBank(s32);
void GbTower_StartPortSession(s32 arg0) {
    u8 flag;
    if (D_80128748 & (1 << arg0)) {
        Save_EnsureBankLoaded(3);
        if (GbPak_ReadIdAndDetectRam(arg0, &flag, (s32 *)(D_80128570 + arg0 * 112) + 10) == 0) {
            Game_ShutdownAndLoadFragment(arg0, 2);
        }
        *(s32 *)(D_80128570 + arg0 * 112) |= 0x80000000;
        GbSave_LoadPortSave(arg0);
        if (GbTower_CheckPakRemoved(arg0, flag) == 0) {
            Game_ShutdownAndLoadFragment(arg0, 2);
        }
        Save_FlushBank(3);
    }
}

/* Initializes the Transfer Pak ports, records which ports have a pak and a cartridge, identifies each
 * cartridge's version and loads its save. */
s32 GbSave_ScanAllPorts(void) {
    s32 i;
    s32 j;
    s32 temp_v0 = GbPak_InitializePorts();

    D_8012874C = temp_v0 & 0xFF;
    D_8012874D = (temp_v0 >> 16) & 0xFF;
    D_80128748 = 0;

    Save_EnsureBankLoaded(3);

    for (i = 0; i < 4; i++) {
        u8 *entry = D_80128570 + i * 112;
        GbSave_ResetPortCache((u8)i);
        if (D_8012874D & (1 << i)) {
            entry[5] = 2;
            entry[4] = GbSave_IdentifyFormat(i);
            if (entry[4]) {
                D_80128748 |= 1 << i;
                if (GbPak_DetectRam(i, entry + 0x28) == 0) {
                    Game_ShutdownAndLoadFragment(i, 2);
                }
#ifdef VERSION_JP
                if (i == 0 && func_jp_800580E4(i) != 0) {
                    func_jp_80058164(i);
                } else {
                    GbSave_LoadPortSave(i);
                }
#else
                GbSave_LoadPortSave(i);
#endif
            }
            GbTower_CheckPakRemoved(i, 0);
        }
    }

    Save_FlushBank(3);

    if (D_8012874C != 0) {
        GbTower_SetPollMask(((unk_D_80128748 *)&D_80128748)->unk_03);
    }

    return D_80128748;
}

extern u16 GbData_ReadU16BE(const u8 *);
extern s32 GbSave_IsGen1Cartridge(s32 arg0);
extern void GbData_WriteU16BE(u8* arg0, s32 arg1);
/* For Red/Blue/Yellow saves, sets bit 7 of the byte at SRAM 0x284C (pokered wCurrentBoxNum, bit BIT_HAS_CHANGED_BOXES).
 * Red/Blue/Yellow empty every SRAM box the first time the player changes boxes while that bit is clear
 * (pokered engine/menus/save.asm ChangeBox), so setting it keeps the boxes Stadium 2 writes. Called by
 * GbSave_LoadBoxData after it resets the box buffers. */
void GbSave_SetGen1HasChangedBoxes(s32 arg0) {
    s32 record;
    u16 value;
    if (GbSave_IsGen1Cartridge(arg0) != 0) {
        record = (s32)((unk_D_801285D0 *)D_801285D0)[arg0].unk_00;
        value = GbData_ReadU16BE((u8 *)(record + US_JP(0x2CC, 0x2C2)));
        if ((value & 0x8000) == 0) {
            GbData_WriteU16BE((u8 *)(record + US_JP(0x2CC, 0x2C2)), value | 0x8000);
        }
    }
}

/* Writes the cached main save of port arg0 to the cartridge (GbSave_WriteRequestedBuffers flag 1, which then refreshes the cached trainer info). Called by the Trade Machine and debug Pokemon editor fragments. */
void GbSave_CommitMainSave(s32 arg0) {
    GbSave_WriteRequestedBuffers(arg0, 1);
}

s32 GbSave_IsGen1Cartridge(s32);
/* Writes the cached SRAM bank 0 mail and Mystery Gift block of port arg0 to the cartridge (GbSave_WriteRequestedBuffers flag 2). Red/Blue/Yellow have no such block and return 1. */
s32 GbSave_CommitMailAndGiftBlock(s32 arg0) {
    if (GbSave_IsGen1Cartridge(arg0) != 0) {
        return 1;
    }
    return GbSave_WriteRequestedBuffers(arg0, 2);
}

s32 GbSave_IsGen1Cartridge(s32);
/* Calls GbSave_WriteRequestedBuffers with flag 8 for port arg0 (Red/Blue/Yellow return 1). GbSave_WriteRequestedBuffers has no flag 8 branch, so it only revalidates the Transfer Pak
 * and returns 0. Flag 8 is the 'PTP' buffer's loaded bit in GbSave_OnBufferFreed. No caller found. */
s32 GbSave_CommitBufferFlag8(s32 arg0) {
    if (GbSave_IsGen1Cartridge(arg0) != 0) {
        return 1;
    }
    return GbSave_WriteRequestedBuffers(arg0, 8);
}

s32 GbSave_IsGen1Cartridge(s32);
/* Calls GbSave_WriteRequestedBuffers with flag 0x10 for port arg0 (Red/Blue/Yellow return 1). GbSave_WriteRequestedBuffers has no flag 0x10 branch, so it only revalidates the Transfer Pak
 * and returns 0. Flag 0x10 is the 'DLD' buffer's loaded bit in GbSave_OnBufferFreed. No caller found. */
s32 GbSave_CommitBufferFlag16(s32 arg0) {
    if (GbSave_IsGen1Cartridge(arg0) != 0) {
        return 1;
    }
    return GbSave_WriteRequestedBuffers(arg0, 16);
}

/* Writes every loaded save buffer of port arg0 (main save, mail/Mystery Gift block, PC boxes) to the cartridge (GbSave_WriteRequestedBuffers flags 0xFF). */
void GbSave_CommitAll(s32 arg0) {
    GbSave_WriteRequestedBuffers(arg0, 0xFF);
}

extern s32 GbPak_ValidateAndRefresh(s32, u8 *, u8 *);
/* Revalidates the Transfer Pak on port arg0; if that fails, shuts down and loads the pak error
 * fragment through Game_ShutdownAndLoadFragment. */
void GbSave_RequirePakValid(s32 arg0) {
    if (GbPak_ValidateAndRefresh(arg0, 0, D_80128570 + arg0 * 112 + 0x28) == 0) {
        Game_ShutdownAndLoadFragment(arg0, 2);
    }
}

void GbSave_RequirePakPresent(s32 arg0) {
    if (GbTower_CheckPakRemoved(arg0, 0) == 0)
        Game_ShutdownAndLoadFragment(arg0, 2);
}

/* Returns Gen 1 PC box arg1 of port arg0: the current box lives in the main save at +0xB40,
 * the others in the box buffer (0x462 bytes each, plus 0x14 from box 6 on). NULL if no boxes. */
s32 GbSave_GetGen1BoxBuffer(s32 arg0, s32 arg1) {
    s32 result = 0;
    u32 state = (u32)GbSave_GetCurrentBoxNumber(arg0);
    GbSavePortView *record = &((GbSavePortView *)D_80128570)[arg0];
    s32 base = (s32)record->save_data.p;
    s32 field = (s32)record->unk_64;
    s32 product = arg1 * US_JP(0x462, 0x566);
    if ((s32)state > 0) {
        if ((u32)(arg1 + 1) == state) result = base + US_JP(0xB40, 0xAAD);
        else if (arg1 < US_JP(6, 4)) result = field + product;
        else result = field + product + US_JP(0x14, 0x8);
    }
    return result;
}

#ifdef VERSION_JP
u8 *GbSave_GetGen2BoxBuffer(s32 index, s32 box) {
    u8 *result = 0;
    s32 state = GbSave_GetCurrentBoxNumber(index);
    u8 *base = ((unk_D_801285D0 *)D_801285D4)[index].unk_00;
    if (state > 0) {
        switch (box) {
        case 0:
            result = base;
            break;
        case 1:
            result = base + 0x54A;
            break;
        case 2:
            result = base + 0xA94;
            break;
        case 3:
            result = base + 0xFDE;
            break;
        case 4:
            result = base + 0x1528;
            break;
        case 5:
            result = base + 0x1A72;
            break;
        case 6:
            result = base + 0x2000;
            break;
        case 7:
            result = base + 0x254A;
            break;
        case 8:
            result = base + 0x2A94;
            break;
        }
    }
    return result;
}
#else
u8 *GbSave_GetGen2BoxBuffer(s32 index, s32 box) {
    u8 *result = 0;
    s32 state = GbSave_GetCurrentBoxNumber(index);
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
#endif

extern s32 GbText_IsValid(void *);
extern void GbText_DecodeTrainerName10(void *, void *);
/* Converts the 11-byte Game Boy name arg1 into arg0, or copies the fallback name arg2 if the
 * name is not valid text. */
void GbSave_ImportName(u8 *arg0, const u8 *arg1, const u8 *arg2)
{
    u8 buffer[US_JP(11, 6)];

    _bcopy(arg1, (s32)buffer, US_JP(11, 6));
    buffer[US_JP(10, 5)] = 0x50;
    if (GbText_IsValid(buffer) != 0) {
        GbText_DecodeTrainerName10((void *)arg0, buffer);
    } else {
        HAL_Strcpy((s8 *)arg0, (s8 *)arg2);
    }
}

extern void GbMon_UnpackGen1Party(u8 *, u8 *);
extern void Pokemon_SanitizeImported(void *, s32, s32);
extern void GbSave_ImportName(u8 *arg0, const u8 *arg1, const u8 *arg2);
void GbSave_ReadGen1PartyPokemon(u8 *out, s32 port, s32 slot) {
    u8 *save;
    u8 *party;
    u8 *row;
    save = ((GbSavePortView *)D_80128570)[port].save_data.p;
    party = save + US_JP(2476, 2389);
    GbMon_UnpackGen1Party(out, save + US_JP(2484, 2397) + slot * 44);
    Pokemon_SanitizeImported(out, port, 1);
    row = ((GbSaveBoxName *)party)[slot];
    bcopy(row + 272, out + 76, US_JP(11, 6));
    row = Species_GetName(out[0]);
    GbSave_ImportName(out + 52, (((GbSaveBoxName *)party)[slot]) + US_JP(338, 308), row);
    GbSave_ImportName(out + 64, (((GbSaveBoxName *)party)[slot]) + 272, ((GbSavePortView *)D_80128570)[port].trainer_name);
    out[30] = 0;
    if (out[0] == 25 && ((GbSavePortView *)D_80128570)[port].version == 4 &&
        ((unk_func_8005B6F0 *)out)->unk_06 == ((GbSavePortView *)D_80128570)[port].trainer_id &&
        HAL_Strcmp((const s8 *)(out + 64), (const s8 *)((GbSavePortView *)D_80128570)[port].trainer_name) == 0) {
        out[30] |= 2;
    }
}

extern void GbMon_UnpackGen2Party(u8 *, u8 *);
void GbSave_ReadGsPartyPokemon(u8 *out, s32 port, s32 slot) {
    u8 *save;
    u8 *party;
    u8 *row;
    save = ((GbSavePortView *)D_80128570)[port].save_data.p;
    party = save + US_JP(2186, 2110);
    GbMon_UnpackGen2Party(out, save + US_JP(2194, 2118) + slot * 48);
    Pokemon_SanitizeImported(out, port, 1);
    row = ((GbSaveBoxName *)party)[slot];
    bcopy(row + 296, out + 76, US_JP(11, 6));
    row = Species_GetName(out[0]);
    GbSave_ImportName(out + 52, (((GbSaveBoxName *)party)[slot]) + US_JP(362, 332), row);
    GbSave_ImportName(out + 64, (((GbSaveBoxName *)party)[slot]) + 296, ((GbSavePortView *)D_80128570)[port].trainer_name);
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
    party = save + US_JP(2149, 2074);
    GbMon_UnpackGen2Party(out, save + US_JP(2157, 2082) + slot * 48);
    Pokemon_SanitizeImported(out, port, 1);
    row = ((GbSaveBoxName *)party)[slot];
    bcopy(row + 296, out + 76, US_JP(11, 6));
    row = Species_GetName(out[0]);
    GbSave_ImportName(out + 52, (((GbSaveBoxName *)party)[slot]) + US_JP(362, 332), row);
    GbSave_ImportName(out + 64, (((GbSaveBoxName *)party)[slot]) + 296, D_80128570 + port * 112 + 82);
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
/* Reads party slot arg2 of port arg1 into arg0 with the reader for the cartridge version. */
void GbSave_ReadPartyPokemon(u8 *arg0, s32 arg1, s32 arg2) {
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

extern void GbMon_PackGen1Party(u8 *, u8 *);
extern u8 *GbText_EncodeTrainerName(u8 *, s8 *);
void GbSave_WriteGen1PartyPokemon(u8 *mon, s32 port, s32 slot) {
    u8 *base = ((GbSavePortView *)D_80128570)[port].save_data.p;
    GbSaveGen1PartyView *party;

    party = (GbSaveGen1PartyView *)(base + US_JP(2476, 2389));
    GbMon_PackGen1Party(party->pokemon[slot], mon);
    bcopy(mon + 76, party->trainer_names[slot], US_JP(11, 6));
    GbText_EncodeTrainerName(party->nicknames[slot], (s8 *)(mon + 52));
    party->species[slot] = party->pokemon[slot][0];
}

extern void GbData_WriteGen2PartyMon(u8 *, u8 *);
extern u8 *GbText_EncodeName(void *, void *);
/* Writes Stadium-format Pokemon arg0 into party slot arg2 of the cached Gold/Silver save in port arg1: the 48-byte
 * party struct at SRAM 0x2892 (pokegold wPartyMon1), the OT name at 0x29B2 (wPartyMonOTs), the nickname at 0x29F4
 * (wPartyMonNicknames) and the species list entry at 0x288B (wPartySpecies; 0xFD for an Egg).
 * Called by GbSave_WritePartyPokemon for versions 5 and 6.
 * pj64 (Dec 20 hunt on a382167): hit committing Gold Lab PC list/party changes, called from GbSave_WritePartyPokemon+0x60. */
void GbSave_WriteGsPartyPokemon(u8 *arg0, s32 arg1, s32 arg2) {
    s32 base;
    s32 record;
    base = (s32)((unk_D_801285D0 *)D_801285D0)[arg1].unk_00;
    record = base + US_JP(0x88A, 0x83E);
    GbData_WriteGen2PartyMon((u8 *)base + arg2 * 48 + US_JP(0x892, 0x846), arg0);
    _bcopy(arg0 + 0x4C, (u8 *)record + arg2 * US_JP(11, 6) + 0x128, US_JP(11, 6));
    GbText_EncodeName((u8 *)record + arg2 * US_JP(11, 6) + US_JP(0x16A, 0x14C), arg0 + 0x34);
    if ((arg0[0x1E] & 1) != 0) *(u8 *)(record + arg2 + 1) = 0xFD;
    else *(u8 *)(record + arg2 + 1) = arg0[0];
}

extern u8 *GbText_EncodeName(void *, void *);
extern void GbData_WriteGen2PartyMon(u8 *arg0, u8 *arg1);
/* Crystal version of GbSave_WriteGsPartyPokemon: party struct at SRAM 0x286D (pokecrystal wPartyMon1), OT names at
 * 0x298D (wPartyMonOTs), nicknames at 0x29CF (wPartyMonNicknames), species list at 0x2866 (wPartySpecies).
 * Called by GbSave_WritePartyPokemon for version 7. */
void GbSave_WriteCrystalPartyPokemon(u8 *arg0, s32 arg1, s32 arg2) {
    s32 base;
    s32 record;
    base = (s32)((unk_D_801285D0 *)D_801285D0)[arg1].unk_00;
    record = base + US_JP(0x865, 0x81A);
    GbData_WriteGen2PartyMon((u8 *)base + arg2 * 0x30 + US_JP(0x86D, 0x822), arg0);
    _bcopy(arg0 + 0x4C, (u8 *)record + arg2 * US_JP(0xB, 6) + 0x128, US_JP(0xB, 6));
    GbText_EncodeName((u8 *)record + arg2 * US_JP(0xB, 6) + US_JP(0x16A, 0x14C), arg0 + 0x34);
    if ((arg0[0x1E] & 1) != 0) *(u8 *)(record + arg2 + 1) = 0xFD;
    else *(u8 *)(record + arg2 + 1) = arg0[0];
}

extern u8 func_8005D92C(s32 index);

/* Writes arg0 to party slot arg2 of port arg1 with the writer for the cartridge version. */
void GbSave_WritePartyPokemon(u8 *arg0, s32 arg1, s32 arg2) {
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

extern void GbMon_UnpackGen1Box(u8 *, u8 *);
extern void Pokemon_SanitizeImported(void *, s32, s32);
extern void GbSave_ImportName(u8 *arg0, const u8 *arg1, const u8 *arg2);
void GbSave_ReadGen1BoxPokemon(u8 *mon, s32 port, s32 box, s32 slot) {
    GbSaveGen1BoxView *base = (GbSaveGen1BoxView *)GbSave_GetGen1BoxBuffer(port, box);

    if (base != 0) {
        GbMon_UnpackGen1Box(mon, base->pokemon[slot]);
        Pokemon_SanitizeImported(mon, port, 2);
        bcopy(base->trainer_names[slot], mon + 76, US_JP(11, 6));
        GbSave_ImportName(mon + 52, base->nicknames[slot], (u8 *)Species_GetName(mon[0]));
        GbSave_ImportName(mon + 64, base->trainer_names[slot], ((GbSavePortView *)D_80128570)[port].trainer_name);
        mon[30] = 0;
        if (mon[0] == 25 && ((GbSavePortView *)D_80128570)[port].version == 4 &&
            ((unk_func_8005B6F0 *)mon)->unk_06 == ((GbSavePortView *)D_80128570)[port].trainer_id &&
            HAL_Strcmp((s8 *)(mon + 64), (s8 *)(((GbSavePortView *)D_80128570)[port].trainer_name)) == 0) {
            mon[30] |= 2;
        }
    }
}

extern void GbMon_UnpackGen2Box(u8 *, u8 *);
extern void Pokemon_SanitizeImported(void *, s32, s32);
extern u8 * GbSave_GetGen2BoxBuffer(s32 index, s32 box);
extern void GbSave_ImportName(u8 *arg0, const u8 *arg1, const u8 *arg2);
void GbSave_ReadGen2BoxPokemon(u8 *mon, s32 port, s32 box, s32 slot) {
    GbSaveGen2BoxView *base = (GbSaveGen2BoxView *)GbSave_GetGen2BoxBuffer(port, box);

    if (base != 0) {
        GbMon_UnpackGen2Box(mon, base->pokemon[slot]);
        Pokemon_SanitizeImported(mon, port, 0);
        bcopy(base->trainer_names[slot], mon + 76, US_JP(11, 6));
        GbSave_ImportName(mon + 52, base->nicknames[slot], (u8 *)Species_GetName(mon[0]));
        GbSave_ImportName(mon + 64, base->trainer_names[slot], D_80128570 + port * 112 + 0x52);
        mon[30] = 0;
        if (base->species[slot] == EGG) {
            mon[30] |= 1;
        } else {
            mon[30] &= ~1;
        }
    }
}

s32 GbSave_IsGen1Cartridge(s32);
extern void GbSave_ReadGen1BoxPokemon(u8 *, s32, s32, s32);
extern void GbSave_ReadGen2BoxPokemon(u8 *, s32, s32, s32);
/* Reads slot arg3 of PC box arg2 on port arg1 into arg0 (Gen 1 or Gen 2 layout). */
void GbSave_ReadBoxPokemon(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (GbSave_IsGen1Cartridge(arg1) != 0) {
        GbSave_ReadGen1BoxPokemon(arg0, arg1, arg2, arg3);
        return;
    }
    GbSave_ReadGen2BoxPokemon(arg0, arg1, arg2, arg3);
}

extern u8 * GbText_EncodeName(void *, void *);
extern void GbMon_PackGen1Box(u8 *, u8 *);
void GbSave_WriteGen1BoxPokemon(u8 *mon, s32 port, s32 box, s32 slot) {
    GbSaveGen1BoxView *base = (GbSaveGen1BoxView *)GbSave_GetGen1BoxBuffer(port, box);

    if (base != 0) {
        GbMon_PackGen1Box(base->pokemon[slot], mon);
        bcopy(mon + 76, base->trainer_names[slot], US_JP(11, 6));
        GbText_EncodeName(base->nicknames[slot], mon + 52);
        base->species[slot] = base->pokemon[slot][0];
    }
}

extern void GbMon_PackGen1Box(u8 *, u8 *);
extern void GbMon_PackGen2Box(u8 *, u8 *);
extern u8 * GbSave_GetGen2BoxBuffer(s32 index, s32 box);
extern u8 * GbText_EncodeName(void *, void *);
void GbSave_WriteGen2BoxPokemon(u8 *mon, s32 port, s32 box, s32 slot) {
    GbSaveGen2BoxView *base;

    base = (GbSaveGen2BoxView *)GbSave_GetGen2BoxBuffer(port, box);
    if (base != 0) {
        GbMon_PackGen2Box(base->pokemon[slot], mon);
        GbText_EncodeName(base->nicknames[slot], mon + 52);
        bcopy(mon + 76, base->trainer_names[slot], US_JP(11, 6));
        if (mon[30] & 1) {
            base->species[slot] = 0xFD;
        } else {
            base->species[slot] = mon[0];
        }
    }
}

s32 GbSave_IsGen1Cartridge(s32);
extern void GbSave_WriteGen1BoxPokemon(u8 *, s32, s32, s32);
extern void GbSave_WriteGen2BoxPokemon(u8 *, s32, s32, s32);
/* Writes arg0 to slot arg3 of PC box arg2 on port arg1 (Gen 1 or Gen 2 layout). */
void GbSave_WriteBoxPokemon(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (GbSave_IsGen1Cartridge(arg1) != 0) {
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

    data = (u8 *)GbSave_GetGen1BoxBuffer(index, box);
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

/* Returns the number of Pokemon in Gen 2 PC box arg1 of port arg0, or 0 if it is not loaded. */
u8 GbSave_GetGen2BoxCount(s32 index, s32 box) {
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

extern s32 GbSave_IsGen1Cartridge(s32 arg0);
s32 GbSave_GetBoxCount(s32 index, s32 box) {
    if (GbSave_IsGen1Cartridge(index) != 0) {
        return GbSave_GetGen1BoxCount(index, box);
    }
    return GbSave_GetGen2BoxCount(index, box);
}

typedef struct S1_GbSaveBoxEntry S1_GbSaveBoxEntry;
struct S1_GbSaveBoxEntry {
      u8 count;
      u8 speciesIndices[1];
      char unk002[0x12];
};
/* Sets the Pokemon count of Gen 1 PC box arg1 to arg2 and terminates its species list with 0xFF.
 * pj64 (Dec 20 hunt on a382167): hit saving Gen 1 Red PC box changes, called from GbSave_SetBoxCount+0x28. */
void GbSave_SetGen1BoxCount(s32 arg0, s32 arg1, s32 arg2) {
    S1_GbSaveBoxEntry* temp_v0 = GbSave_GetGen1BoxBuffer(arg0, arg1);

    if (temp_v0 != NULL) {
        temp_v0->count = arg2;
        temp_v0->speciesIndices[arg2] = 0xFF;
    }
}

/* Sets the Pokemon count of Gen 2 PC box arg1 to arg2 and terminates its species list with 0xFF. */
void GbSave_SetGen2BoxCount(s32 arg0, s32 arg1, s32 arg2) {
    S1_GbSaveBoxEntry* temp_v0 = GbSave_GetGen2BoxBuffer(arg0, arg1);

    if (temp_v0 != NULL) {
        temp_v0->count = arg2;
        temp_v0->speciesIndices[arg2] = 0xFF;
    }
}

/* Sets the Pokemon count of PC box arg1 on port arg0 for either generation. */
void GbSave_SetBoxCount(s32 arg0, s32 arg1, s32 arg2) {
    if (GbSave_IsGen1Cartridge(arg0) != 0) {
        GbSave_SetGen1BoxCount(arg0, arg1, arg2);
        return;
    }
    GbSave_SetGen2BoxCount(arg0, arg1, arg2);
}

extern s32 GbSave_GetRecordCount(s32, s32, s32);
/* Copies entry arg2 (item id, quantity) of the Red/Blue/Yellow PC item list at SRAM 0x27E7 (pokered wBoxItems; its
 * count wNumBoxItems is at 0x27E6) into arg0 when arg2 is within the stored count (GbSave_GetRecordCount type 0x22).
 * Called by GbSave_ReadPcItemEntry. */
void GbSave_GetGen1ItemPair(s32 arg0, s32 arg1, s32 arg2) {
    typedef struct {u8 first; u8 second;} Pair;
    s32 base = (s32)((unk_D_801285D0 *)D_801285D0)[arg1].unk_00;
    if (arg2 >= 0) {
        if (GbSave_GetRecordCount(0x22, arg1, 0) >= arg2) {
            *(Pair *)arg0 = ((Pair *)(base + US_JP(0x267, 0x25D)))[arg2];
        }
    }
}

extern s32 GbSave_GetRecordCount(s32 arg0, s32 arg1, s32 arg2);
/* Gold/Silver version of GbSave_GetGen1ItemPair: entry arg2 of the PC item list at SRAM 0x247F (pokegold wPCItems;
 * count wNumPCItems at 0x247E). Called by GbSave_ReadPcItemEntry.
 * pj64 (Dec 20 hunt on a382167): hit entering Pokemon Lab with a Gold Pak, called from GbSave_ReadPcItemEntry+0x60. */
void GbSave_GetGsItemPair(s32 arg0, s32 arg1, s32 arg2) {
    s32 base = (s32)((unk_D_801285D0 *)D_801285D0)[arg1].unk_00;
    base += 9;
    if (arg2 >= 0) {
        if (GbSave_GetRecordCount(0x22, arg1, 0) >= arg2) {
            typedef struct {u8 a; u8 b;} Pair; *(Pair *)arg0 = ((Pair *)(base + US_JP(0x476, 0x457)))[arg2];
        }
    }
}

extern s32 GbSave_GetRecordCount(s32 arg0, s32 arg1, s32 arg2);
/* Crystal version of GbSave_GetGen1ItemPair: entry arg2 of the PC item list at SRAM 0x2480 (pokecrystal wPCItems;
 * count wNumPCItems at 0x247F). Called by GbSave_ReadPcItemEntry. */
void GbSave_GetCrystalItemPair(s32 arg0, s32 arg1, s32 arg2) {
    s32 base = (s32)((unk_D_801285D0 *)D_801285D0)[arg1].unk_00;
    base += 9;
    if (arg2 >= 0) {
        if (GbSave_GetRecordCount(0x22, arg1, 0) >= arg2) {
            typedef struct {u8 a; u8 b;} Pair; *(Pair *)arg0 = ((Pair *)(base + US_JP(0x477, 0x459)))[arg2];
        }
    }
}

extern u8 func_8005D92C(s32 index);
extern void GbSave_GetGen1ItemPair(s32, s32, s32);
extern void GbSave_GetGsItemPair(s32, s32, s32);
extern void GbSave_GetCrystalItemPair(s32, s32, s32);
/* Copies PC item entry arg2 (item ID and quantity) of port arg1's save into arg0 (save to buffer), from pokered wBoxItems (SRAM 0x27E7), pokegold wPCItems (0x247F)
 * or pokecrystal wPCItems (0x2480). GbSave_ReadRecord uses it for GB record type 0x22. */
void GbSave_ReadPcItemEntry(s32 arg0, s32 arg1, s32 arg2) {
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
        ((Pair *)(base + US_JP(0x267, 0x25D)))[entry] = *(Pair *)source;
    }
}

/* Gold/Silver version of GbSave_SetGen1ItemPair: stores pair arg0 as entry arg2 (0-49) of the PC item list at SRAM
 * 0x247F (pokegold wPCItems). Called by GbSave_SetItemPair.
 * pj64 (Dec 20 hunt on a382167): hit saving Gold Lab PC item changes, called from GbSave_SetItemPair+0x60. */
void GbSave_SetGsItemPair(s32 arg0, s32 arg1, s32 arg2)
{
    typedef struct { u8 first; u8 second; } Pair;
    s32 temp_v0;
    temp_v0 = (s32)((unk_D_801285D0 *)D_801285D0)[arg1].unk_00 + 9;
    if ((arg2 >= 0) && (arg2 < 50)) {
        ((Pair *)(temp_v0 + US_JP(0x476, 0x457)))[arg2] = *(Pair *)arg0;
    }
}

/* Crystal version of GbSave_SetGen1ItemPair: stores pair arg0 as entry arg2 (0-49) of the PC item list at SRAM 0x2480
 * (pokecrystal wPCItems). Called by GbSave_SetItemPair. */
void GbSave_SetCrystalItemPair(s32 arg0, s32 arg1, s32 arg2)
{
    typedef struct { u8 first; u8 second; } Pair;
    s32 temp_v0;
    temp_v0 = (s32)((unk_D_801285D0 *)D_801285D0)[arg1].unk_00 + 9;
    if ((arg2 >= 0) && (arg2 < 50)) {
        ((Pair *)(temp_v0 + US_JP(0x477, 0x459)))[arg2] = *(Pair *)arg0;
    }
}

extern void GbSave_SetGen1ItemPair(s32, s32, s32);
extern void GbSave_SetGsItemPair(s32, s32, s32);
extern void GbSave_SetCrystalItemPair(s32, s32, s32);
/* Writes item/quantity pair arg0 to PC item slot arg2 of port arg1 with the writer for its version. */
void GbSave_SetItemPair(s32 arg0, s32 arg1, s32 arg2) {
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
/* Fills the 0x98-byte Gen 2-layout bag packet arg0 from a Red/Blue/Yellow save: the bag item list at SRAM 0x25C9
 * (pokered wNumBagItems + wBagItems, 0x2A bytes) goes to packet offset 0x39, where the Gen 2 item pocket follows the
 * 0x39-byte TM/HM pocket; the TM/HM, key item and ball pockets stay zero. Called by GbSave_ReadInventoryPacket. */
void GbSave_ReadGen1Inventory(s32 arg0, s32 arg1) {
    s32 v0 = (s32)((unk_D_801285D0 *)D_801285D0)[arg1].unk_00;
    _bzero(arg0, 0x98);
    _bcopy(v0 + US_JP(0x49, 0x44), arg0 + 0x39, 0x2A);
}

/* Copies the Gold/Silver bag (0x98 bytes from SRAM 0x23E6: pokegold wTMsHMs, then the item, key item and ball
 * pockets) into packet arg0. Called by GbSave_ReadInventoryPacket.
 * pj64 (Dec 20 hunt on a382167): hit entering Pokemon Lab with a Gold Pak, called from GbSave_ReadInventoryPacket+0x50. */
void GbSave_ReadGsInventory(s32 arg0, s32 arg1) {
    s32 v0 = (s32)((unk_D_801285D0 *)D_801285D0)[arg1].unk_00;
    _bcopy(v0 + US_JP(0x3E6, 0x3C7), arg0, 0x98);
}

/* Crystal version of GbSave_ReadGsInventory: the bag starts at SRAM 0x23E7 (pokecrystal wTMsHMs).
 * Called by GbSave_ReadInventoryPacket. */
void GbSave_ReadCrystalInventory(s32 arg0, s32 arg1) {
    s32 v0 = (s32)((unk_D_801285D0 *)D_801285D0)[arg1].unk_00;
    _bcopy(v0 + US_JP(0x3E7, 0x3C9), arg0, 0x98);
}

/* Reads the bag inventory of port arg1 into packet arg0 for its version, then clamps the packet. */
void GbSave_ReadInventoryPacket(s32 arg0, s32 arg1) {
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

/* Writes the item pocket of bag packet arg0 (offset 0x39, 0x2A bytes) back to the Red/Blue/Yellow bag at SRAM 0x25C9
 * (pokered wNumBagItems). Called by GbSave_WriteInventoryPacket.
 * pj64 (Dec 20 hunt on a382167): hit committing Gen 1 Red Lab PC item changes, called from GbSave_WriteInventoryPacket+0x48. */
void GbSave_WriteGen1Inventory(s32 arg0, s32 arg1) {
    s32 v0 = (s32)((unk_D_801285D0 *)D_801285D0)[arg1].unk_00;
    _bcopy(arg0 + 0x39, v0 + US_JP(0x49, 0x44), 0x2A);
}

/* Writes bag packet arg0 back to the Gold/Silver bag at SRAM 0x23E6 (pokegold wTMsHMs, 0x98 bytes).
 * Called by GbSave_WriteInventoryPacket.
 * pj64 (Dec 20 hunt on a382167): hit committing Gold Lab PC/Gift item changes, called from GbSave_WriteInventoryPacket+0x58. */
void GbSave_WriteGsInventory(s32 arg0, s32 arg1) {
    s32 v0 = (s32)((unk_D_801285D0 *)D_801285D0)[arg1].unk_00;
    _bcopy(arg0, v0 + US_JP(0x3E6, 0x3C7), 0x98);
}

/* Writes bag packet arg0 back to the Crystal bag at SRAM 0x23E7 (pokecrystal wTMsHMs, 0x98 bytes).
 * Called by GbSave_WriteInventoryPacket. */
void GbSave_WriteCrystalInventory(s32 arg0, s32 arg1) {
    s32 v0 = (s32)((unk_D_801285D0 *)D_801285D0)[arg1].unk_00;
    _bcopy(arg0, v0 + US_JP(0x3E7, 0x3C9), 0x98);
}

extern u8 func_8005D92C(s32 index);

/* Clamps inventory packet arg0, then writes it to the bag of port arg1 for its version. */
void GbSave_WriteInventoryPacket(s32 arg0, s32 arg1) {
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

/* Reads mailbox entry arg2 (record type 36) of port arg1 into arg0 from the 'DT20' buffer at +0x40C,
 * which is SRAM 0xAA0C, pokecrystal's sMailboxBackup. A mail whose sender name (+0x21) is not valid
 * text gets the port's trainer name written back first. */
void GbSave_ReadMailboxMail(u8 *dest, s32 port, s32 entry) {
    GbSaveBoxName name;
    u8 *mail = ((GbSavePortView *)D_80128570)[port].unk_68;


    bcopy((((u8 (*)[US_JP(47, 42)])mail)[entry]) + US_JP(1069, 959), name, US_JP(8, 5));
    name[US_JP(7, 5)] = 0x50;
    if (GbText_IsValid(name) == 0) {
        GbText_EncodeName(name, ((GbSavePortView *)D_80128570)[port].trainer_name);
        bcopy(name, (((u8 (*)[US_JP(47, 42)])mail)[entry]) + US_JP(1069, 959), US_JP(11, 6));
    }
    GbMail_ImportRecord(dest, (((u8 (*)[US_JP(47, 42)])mail)[entry]) + US_JP(1036, 926));
}

extern void GbMail_ExportRecord(s32, s32);

/* Writes mail message `arg0` into mailbox slot `arg2` of port `arg1` (0x2F-byte mail entries from SRAM
 * 0x0A0C), the slot GbSave_ReadMailboxMail reads. */
void GbSave_WriteMailboxMail(s32 arg0, s32 arg1, s32 arg2) {
    s32 offset = arg2 * US_JP(47, 42);
    s32 v0 = (s32)((unk_D_801285D0 *)D_801285D8)[arg1].unk_00;
    GbMail_ExportRecord(v0 + offset + US_JP(0x40C, 0x39E), arg0);
}

/* Reads party mail entry arg2 (record type 37) of port arg1 into arg0 from the 'DT20' buffer at +0x11A,
 * which is SRAM 0xA71A, pokecrystal's sPartyMailBackup. A mail whose sender name (+0x21) is not valid
 * text gets the port's trainer name written back first. */
void GbSave_ReadPartyMail(u8 *dest, s32 port, s32 entry) {
    GbSaveBoxName name;
    u8 *mail = ((GbSavePortView *)D_80128570)[port].unk_68;


    bcopy((((u8 (*)[US_JP(47, 42)])mail)[entry]) + US_JP(315, 285), name, US_JP(8, 5));
    name[US_JP(7, 5)] = 0x50;
    if (GbText_IsValid(name) == 0) {
        GbText_EncodeName(name, ((GbSavePortView *)D_80128570)[port].trainer_name);
        bcopy(name, (((u8 (*)[US_JP(47, 42)])mail)[entry]) + US_JP(315, 285), US_JP(11, 6));
    }
    GbMail_ImportRecord(dest, (((u8 (*)[US_JP(47, 42)])mail)[entry]) + US_JP(282, 252));
}

/* Writes mail message `arg0` into party mail slot `arg2` of port `arg1` (0x2F-byte mail entries from
 * SRAM 0x071A), the slot GbSave_ReadPartyMail reads. */
void GbSave_WritePartyMail(s32 arg0, s32 arg1, s32 arg2) {
    s32 offset = arg2 * US_JP(47, 42);
    s32 v0 = (s32)((unk_D_801285D0 *)D_801285D8)[arg1].unk_00;
    GbMail_ExportRecord(v0 + offset + US_JP(0x11A, 0xFC), arg0);
}

#ifdef VERSION_JP
/* Kin Gin only: copies entry arg2 of the port's five 0x44-byte download records to arg0. */
void func_jp_8005CC74(GbSaveDownloadRecordB *arg0, s32 arg1, s32 arg2) {
    *arg0 = ((GbSaveDownloadBlock **)gGbSaveDldBuffers)[arg1]->unk_D84[arg2].unk_00;
}

/* Kin Gin only: copies arg0 to entry arg2 of the port's five 0x44-byte download records. */
void func_jp_8005CCD4(GbSaveDownloadRecordB *arg0, s32 arg1, s32 arg2) {
    ((GbSaveDownloadBlock **)gGbSaveDldBuffers)[arg1]->unk_D84[arg2].unk_00 = *arg0;
}

/* Kin Gin only: copies entry arg2 of the port's three 0x480-byte download records to arg0. */
void func_jp_8005CD34(GbSaveDownloadEntryA *arg0, s32 arg1, s32 arg2) {
    *arg0 = ((GbSaveDownloadBlock **)gGbSaveDldBuffers)[arg1]->unk_004[arg2];
}

/* Kin Gin only: copies arg0 to entry arg2 of the port's three 0x480-byte download records. */
void func_jp_8005CD88(GbSaveDownloadEntryA *arg0, s32 arg1, s32 arg2) {
    ((GbSaveDownloadBlock **)gGbSaveDldBuffers)[arg1]->unk_004[arg2] = *arg0;
}

/* Kin Gin only: unpacks the team in the port's Pokémon Center block into arg0, checking its Pokémon and replacing names that
 * cannot be read. */
void func_jp_8005CDDC(GbTeam *arg0, s32 arg1) {
    u8 *data = ((GbSavePortView *)D_80128570)[arg1].unk_6C + 1;
    s32 i;

    _bzero(arg0, sizeof(GbTeam));
    func_800627F0(arg0, data);
    for (i = 0; i < 6; i++) {
        if (arg0->pokemon[i][0] == 0) {
            break;
        }
        if (arg0->pokemon[i][0x1D] == 5 && *(u16 *)&arg0->pokemon[i][0x26] == 0) {
            arg0->pokemon[i][0x1E] |= 1;
        }
        Pokemon_SanitizeImported(arg0->pokemon[i], arg1, 1);
        _bcopy(data + 0x2C + i * 6, &arg0->pokemon[i][0x4C], 6);
        GbSave_ImportName(&arg0->pokemon[i][0x34], data + 8 + i * 6, Species_GetName(arg0->pokemon[i][0]));
        GbSave_ImportName(&arg0->pokemon[i][0x40], data + 0x2C + i * 6, ((GbSavePortView *)D_80128570)[arg1].trainer_name);
        GbSave_ImportName((u8 *)arg0->name, data, ((GbSavePortView *)D_80128570)[arg1].trainer_name);
    }
}

/* Kin Gin only: packs the team arg0 into the port's Pokémon Center block. */
void func_jp_8005CF40(GbTeam *arg0, s32 arg1) {
    func_800627FC(((GbSavePortView *)D_80128570)[arg1].unk_6C + 1, arg0);
}
#endif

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
        result = US_JP(20, 30);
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

/* Number of separate lists Game Boy save record type arg1 has: 12 PC boxes on Red/Blue/Yellow (pokered NUM_BOXES)
 * or 14 on Gold/Silver/Crystal (sBox1-sBox14) for type 0x21, 1 for the other types 0x20-0x28 (0x20 party,
 * 0x22 PC items). Called by the Lab PC, Pokemon Lab, Pokedex, Team Entry and widget fragments
 * (e.g. func_88204080 //@src/fragments/lab_pc/fragment31_1768F0.c). */
s32 GbSave_GetRecordListCount(s32 arg0, s32 arg1) {
    s32 result = 0;
    switch ((s32)arg1) {
    case 0x21:
        if (GbSave_IsGen1Cartridge(arg0) != 0) {
            result = US_JP(0xC, 8);
        } else {
            result = US_JP(0xE, 9);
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
        result = US_JP(88, 84);
        break;
    case 33:
        result = US_JP(88, 84);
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
        result = US_JP(1168, 1152);
        break;
    case 40:
        result = US_JP(437, 372);
        break;
    }
    return result;
}

extern s32 GbSave_GetBoxCount(s32, s32);
extern s32 GbSave_GetRecordCapacity(s32);
/* Returns how many records of type arg0 (32 party, 33 box, 34 PC items, 35 bag or 43) the Gen 1
 * save on port arg1 holds, clamped to GbSave_GetRecordCapacity. */
s32 GbSave_GetGen1RecordCount(s32 arg0, s32 arg1, s32 arg2) {
    s32 result = 0;
    u8 *record = ((unk_D_801285D0 *)D_801285D0)[arg1].unk_00;
    s32 ret;

    switch (arg0) {
    case 0x20:
        result = record[US_JP(0x9AC, 0x955)];
        break;
    case 0x21:
        result = GbSave_GetBoxCount(arg1, arg2);
        break;
    case 0x22:
        result = record[US_JP(0x266, 0x25C)];
        break;
    case 0x23:
        result = 1;
        break;
    case 0x2B:
        result = record[US_JP(0x49, 0x44)];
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
        result = data[US_JP(2186, 2110)];
        break;
    case 33:
        result = GbSave_GetBoxCount(port, box);
        break;
    case 34:
        result = data[US_JP(1150, 1119)];
        break;
    case 35:
        result = 1;
        break;
    case 36:
        result = mail[US_JP(1035, 925)];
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
        result = data[US_JP(1055, 1024)];
        break;
    case 44:
        result = data[US_JP(1097, 1066)];
        break;
    case 45:
        result = data[US_JP(1124, 1093)];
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
        result = data[US_JP(2149, 2074)];
        break;
    case 33:
        result = GbSave_GetBoxCount(port, box);
        break;
    case 34:
        result = data[US_JP(1151, 1121)];
        break;
    case 35:
        result = 1;
        break;
    case 36:
        result = mail[US_JP(1035, 925)];
        if (result >= 11) {
            result = 0;
        }
        break;
    case 37:
        result = 6;
        break;
    case 38:
        result = ((u8 *)gGbSaveDldBuffers[port])[1];
        break;
    case 39:
        result = ((u8 *)gGbSaveDldBuffers[port])[0];
        break;
    case 40:
        result = D_80128744[port];
        break;
    case 42:
        result = 57;
        break;
    case 43:
        result = data[US_JP(1056, 1026)];
        break;
    case 44:
        result = data[US_JP(1098, 1068)];
        break;
    case 45:
        result = data[US_JP(1125, 1095)];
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
extern s32 GbSave_GetGen1RecordCount(s32, s32, s32);
extern s32 GbSave_GetGsRecordCount(s32, s32, s32);
extern s32 GbSave_GetCrystalRecordCount(s32, s32, s32);
/* Returns how many records of type arg0 the save on port arg1 holds (box arg2 for type 33),
 * or 0 if that type is not available for the cartridge. */
s32 GbSave_GetRecordCount(s32 arg0, s32 arg1, s32 arg2) {
    s32 result = 0;
    if (GbSave_IsRecordTypeAvailable(arg1, arg0) == 0) {
        return 0;
    }
    switch (func_8005D92C(arg1)) {
        case 1: case 2: case 3: case 4:
            result = GbSave_GetGen1RecordCount(arg0, arg1, arg2);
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

extern s32 GbSave_GetRecordCount(s32, s32, s32);
/* Red/Blue/Yellow version of GbSave_TruncateCrystalRecordCount: when arg3 is below the current count of record type
 * arg0, stores arg3 as the count and writes the 0xFF list terminator after it: party at SRAM 0x2F2C (pokered
 * wPartyCount), boxes through GbSave_SetBoxCount, PC items at 0x27E6 (wNumBoxItems). Called by GbSave_TruncateRecordCount. */
void GbSave_TruncateGen1RecordCount(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 *record = ((unk_D_801285D0 *)D_801285D0)[arg1].unk_00;
    if (arg3 < GbSave_GetRecordCount(arg0, arg1, arg2)) {
        switch (arg0) {
        case 0x20:
            record[US_JP(0x9AC, 0x955)] = arg3;
            record[arg3 + US_JP(0x9AD, 0x956)] = 0xFF;
            break;
        case 0x21:
            GbSave_SetBoxCount(arg1, arg2, arg3);
            break;
        case 0x22:
            record[US_JP(0x266, 0x25C)] = arg3;
            record[arg3 * 2 + US_JP(0x267, 0x25D)] = 0xFF;
            break;
        case 0x23:
            break;
        }
    }
}

extern s32 GbSave_GetRecordCount(s32, s32, s32);
/* Gold/Silver version of GbSave_TruncateCrystalRecordCount: party count at SRAM 0x288A (pokegold wPartyCount),
 * PC item count at 0x247E (wNumPCItems), type 0x24 in the bank-0 buffer. Called by GbSave_TruncateRecordCount.
 * pj64 (Dec 20 hunt on a382167): hit updating Gold Lab PC/Gift record counts, called from GbSave_TruncateRecordCount+0x64. */
void GbSave_TruncateGsRecordCount(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 *base = ((GbSavePortView *)D_80128570)[arg1].save_data.p;
    unk_func_8005DF98_mail *data = (unk_func_8005DF98_mail *)((GbSavePortView *)D_80128570)[arg1].unk_68;
    if (arg3 < GbSave_GetRecordCount(arg0, arg1, arg2)) {
        switch (arg0) {
        case 0x20:
            base[US_JP(0x88A, 0x83E)] = arg3;
            base[arg3 + US_JP(0x88B, 0x83F)] = 0xFF;
            break;
        case 0x21:
            GbSave_SetBoxCount(arg1, arg2, arg3);
            break;
        case 0x22:
            base[US_JP(0x47E, 0x45F)] = arg3;
            base[arg3 * 2 + US_JP(0x47F, 0x460)] = 0xFF;
            base[arg3 * 2 + US_JP(0x480, 0x461)] = 1;
            break;
        case 0x24:
            data->unk_40B = arg3;
            break;
        }
    }
}

extern s32 GbSave_GetRecordCount(s32 arg0, s32 arg1, s32 arg2);
void GbSave_TruncateCrystalRecordCount(s32 selector, s32 port, s32 box, s32 count) {
    u8 *data = ((GbSavePortView *)D_80128570)[port].save_data.p;
    u8 *mail = ((GbSavePortView *)D_80128570)[port].unk_68;

    if (count < GbSave_GetRecordCount(selector, port, box)) {
        switch (selector) {
        case 32:
            data[US_JP(2149, 2074)] = count;
            data[US_JP(2150, 2075) + count] = 0xFF;
            break;
        case 33:
            GbSave_SetBoxCount(port, box, count);
            break;
        case 34:
            data[US_JP(1151, 1121)] = count;
            data[US_JP(1152, 1122) + count * 2] = 0xFF;
            data[US_JP(1153, 1123) + count * 2] = 1;
            break;
        case 35:
        case 37:
            break;
        case 36:
            mail[US_JP(1035, 925)] = count;
            break;
        case 38:
            ((u8 *)gGbSaveDldBuffers[port])[1] = count;
            break;
        case 39:
            ((u8 *)gGbSaveDldBuffers[port])[0] = count;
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
/* Lowers the entry count of Game Boy record type arg0 (party, box arg2, PC items, mailbox, ...) on port arg1 to arg3 when arg3 is below the current count, with the
 * Red/Blue/Yellow, Gold/Silver or Crystal routine (which also rewrites the list terminator). Called from //@src/615D0.c. */
void GbSave_TruncateRecordCount(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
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
extern s32 GbSave_GetGen1RecordCount(s32 arg0, s32 arg1, s32 arg2);
/* Adds one entry to a Red/Blue/Yellow list below GbSave_GetRecordCapacity: party (0x20, count at SRAM 0x2F2C pokered wPartyCount), box arg2 (0x21, GbSave_SetBoxCount)
 * or PC items (0x22, count at 0x27E6 wNumBoxItems), and writes the 0xFF list terminator. */
void GbSave_IncrementGen1RecordCount(s32 arg0, s32 arg1, s32 arg2)
{
    u8 *data;
    s32 count;

    data = ((unk_D_801285D0 *)D_801285D0)[arg1].unk_00;
    count = GbSave_GetGen1RecordCount(arg0, arg1, arg2);
    if (count < GbSave_GetRecordCapacity(arg0)) {
        count++;
        switch (arg0) {
            case 0x20:
                data[US_JP(0x9AC, 0x955)] = count;
                data[count + US_JP(0x9AD, 0x956)] = 0xFF;
                break;
            case 0x21:
                GbSave_SetBoxCount(arg1, arg2, count);
                break;
            case 0x22:
                data[US_JP(0x266, 0x25C)] = count;
                data[count * 2 + US_JP(0x267, 0x25D)] = 0xFF;
                break;
            case 0x23:
                break;
        }
    }
}

extern s32 GbSave_GetRecordCapacity(s32);
extern s32 GbSave_GetGsRecordCount(s32, s32, s32);
/* Adds one to the Gold/Silver count of record type arg0 on port arg1, unless it is at capacity,
 * and moves the list terminator.
 * pj64 (Dec 20 hunt on a382167): hit committing Gold Lab PC list changes, called from GbSave_IncrementRecordCount+0x60. */
void GbSave_IncrementGsRecordCount(s32 arg0, s32 arg1, s32 arg2) {
    u8 *base = ((GbSavePortView *)D_80128570)[arg1].save_data.p;
    unk_func_8005DF98_mail *data = (unk_func_8005DF98_mail *)((GbSavePortView *)D_80128570)[arg1].unk_68;
    s32 result = GbSave_GetGsRecordCount(arg0, arg1, arg2);
    if (result < GbSave_GetRecordCapacity(arg0)) {
        result++;
        switch (arg0) {
        case 0x20:
            base[US_JP(0x88A, 0x83E)] = result;
            base[result + US_JP(0x88B, 0x83F)] = 0xFF;
            break;
        case 0x21:
            GbSave_SetBoxCount(arg1, arg2, result);
            break;
        case 0x22:
            base[US_JP(0x47E, 0x45F)] = result;
            base[result * 2 + US_JP(0x47F, 0x460)] = 0xFF;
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
            data[US_JP(2149, 2074)] = count;
            data[US_JP(2150, 2075) + count] = 0xFF;
            break;
        case 33:
            GbSave_SetBoxCount(port, box, count);
            break;
        case 34:
            data[US_JP(1151, 1121)] = count;
            data[US_JP(1152, 1122) + count * 2] = 0xFF;
            break;
        case 35:
        case 37:
            break;
        case 36:
            mail[US_JP(1035, 925)] = count;
            break;
        case 38:
            ((u8 *)gGbSaveDldBuffers[port])[1] = count;
            break;
        case 39:
            ((u8 *)gGbSaveDldBuffers[port])[0] = count;
            break;
        }
    }
}

extern u8 func_8005D92C(s32 index);

extern void GbSave_IncrementGen1RecordCount(s32, s32, s32);
extern void GbSave_IncrementGsRecordCount(s32, s32, s32);
extern void GbSave_IncrementCrystalRecordCount(s32, s32, s32);
/* Adds one to the count of record type arg0 on port arg1 with the version's incrementer. */
void GbSave_IncrementRecordCount(s32 arg0, s32 arg1, s32 arg2) {
    s32 state = func_8005D92C(arg1);
    switch (state) {
    case 1:
    case 2:
    case 3:
    case 4:
        GbSave_IncrementGen1RecordCount(arg0, arg1, arg2);
        break;
    case 5:
    case 6:
        GbSave_IncrementGsRecordCount(arg0, arg1, arg2);
        break;
    case 7:
            GbSave_IncrementCrystalRecordCount(arg0, arg1, arg2);
        break;
    }
}

extern void GbSave_ReadMailboxMail(u8 *, s32, s32);
extern void GbSave_ReadPartyMail(u8 *, s32, s32);
extern s32 GbSave_GetRecordCount(s32 arg0, s32 arg1, s32 arg2);
s32 GbSave_ReadRecord(s32 selector, s32 port, s32 box, s32 slot, s32 output) {
    s32 result = 0;

    if (slot < GbSave_GetRecordCount(selector, port, box)) {
        switch (selector) {
        case 32:
            GbSave_ReadPartyPokemon((u8 *)output, port, slot);
            break;
        case 33:
            GbSave_ReadBoxPokemon(output, port, box, slot);
            break;
        case 34:
            GbSave_ReadPcItemEntry(output, port, slot);
            break;
        case 35:
            GbSave_ReadInventoryPacket(output, port);
            break;
        case 36:
            GbSave_ReadMailboxMail((u8 *)output, port, slot);
            break;
        case 37:
            GbSave_ReadPartyMail((u8 *)output, port, slot);
            break;
        case 38:
#ifdef VERSION_JP
            func_jp_8005CC74((GbSaveDownloadRecordB *)output, port, slot);
            break;
        case 39:
            func_jp_8005CD34((GbSaveDownloadEntryA *)output, port, slot);
            break;
        case 40:
            func_jp_8005CDDC((GbTeam *)output, port);
#else
        case 39:
        case 40:
#endif
            break;
        }
        result = 1;
    }
    return result;
}

extern s32 GbSave_GetRecordCapacity(s32 selector);
extern s32 GbSave_GetRecordCount(s32 arg0, s32 arg1, s32 arg2);
s32 GbSave_WriteRecord(s32 selector, s32 port, s32 box, s32 slot, s32 input) {
    s32 result = 0;
    s32 capacity;
    s32 count;

    capacity = GbSave_GetRecordCapacity(selector);
    count = GbSave_GetRecordCount(selector, port, box);
    if (slot < count || (slot == count && slot < capacity)) {
        switch (selector) {
        case 32:
            GbSave_WritePartyPokemon(input, port, slot);
            break;
        case 33:
            GbSave_WriteBoxPokemon(input, port, box, slot);
            break;
        case 34:
            GbSave_SetItemPair(input, port, slot);
            break;
        case 35:
            GbSave_WriteInventoryPacket(input, port);
            break;
        case 36:
            GbSave_WriteMailboxMail(input, port, slot);
            break;
        case 37:
            GbSave_WritePartyMail(input, port, slot);
            break;
        case 38:
#ifdef VERSION_JP
            func_jp_8005CCD4((GbSaveDownloadRecordB *)input, port, slot);
            break;
        case 39:
            func_jp_8005CD88((GbSaveDownloadEntryA *)input, port, slot);
            break;
        case 40:
            func_jp_8005CF40((GbTeam *)input, port);
#else
        case 39:
        case 40:
#endif
            break;
        }
        if (slot == count) {
            GbSave_IncrementRecordCount(selector, port, box);
        }
        result = 1;
    }
    return result;
}

/* Returns the bitmask of ports whose Game Boy cartridge was identified as a Pokemon game by
 * GbSave_ScanAllPorts (D_80128748). */
s32 GbSave_GetPresentPortMask(void) {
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
extern s32 GbSave_GetTrainerId(s32 arg0);
/* Copies the loaded save's trainer ID (GbSave_GetTrainerId) and decoded player name (GbSave_GetPlayerName) into port arg0's view and clears the two bytes after them.
 * Returns 0 if no main save is loaded, else 1. */
s32 GbSave_CacheTrainerInfo(s32 arg0) {
    if ((((GbSavePortView *)D_80128570)[arg0].flags & 1) == 0) {
        return 0;
    }
    ((GbSavePortView *)D_80128570)[arg0].trainer_id = GbSave_GetTrainerId(arg0);
    GbSave_GetPlayerName(arg0, (s32)((GbSavePortView *)D_80128570)[arg0].trainer_name);
    _bzero((s32)((GbSavePortView *)D_80128570)[arg0].reserved_5E, 2);
    return 1;
}

/* Copies the 16-byte trainer ID and name block of port arg0 into arg1. */
void GbSave_GetTrainerIdAndName(s32 arg0, void *arg1) {
    unk_func_8005D9E0 *dst = (unk_func_8005D9E0 *)arg1;
    unk_func_8005D9E0 *src = (unk_func_8005D9E0 *)&((GbSavePortView *)D_80128570)[arg0].trainer_id;
    dst->unk_00 = src->unk_00;
    dst->unk_08 = src->unk_08;
}

/* Returns the trainer ID of port arg0's loaded save, read big-endian from pokered wPlayerID (SRAM 0x2605) or pokegold/pokecrystal wPlayerID (SRAM 0x2009, start of sPlayerData);
 * -1 if no main save is loaded. */
s32 GbSave_GetTrainerId(s32 arg0)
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
            return GbData_ReadU16BE(((GbSavePortView *)D_80128570)[arg0].save_data.p + US_JP(0x85, 0x7B));
        case 5:
        case 6:
            return GbData_ReadU16BE(((GbSavePortView *)D_80128570)[arg0].save_data.p + 9);
        case 7:
            return GbData_ReadU16BE(((GbSavePortView *)D_80128570)[arg0].save_data.p + 9);
    }
}

extern u8 func_8005D92C(s32 index);
extern void GbData_WriteU16BE(u8 *arg0, s32 arg1);

/* Writes trainer ID arg1 (big-endian) into the cached save: SRAM 0x2605 on Red/Blue/Yellow (pokered wPlayerID), 0x2009
 * on Gold/Silver/Crystal (pokegold/pokecrystal wPlayerID). Called by func_8F8013FC in the debug Pokemon editor
 * (//@src/fragments/debug_pokemon_editor/fragment77_code.c). */
void GbSave_SetTrainerId(s32 arg0, u16 arg1) {
    if ((((GbSavePortView *)D_80128570)[arg0].flags & 1) != 0) {
        switch (func_8005D92C(arg0)) {
            case 1: case 2: case 3: case 4:
                GbData_WriteU16BE(((GbSavePortView *)D_80128570)[arg0].save_data.p + US_JP(0x85, 0x7B), arg1);
                break;
            case 5: case 6:
                GbData_WriteU16BE(((GbSavePortView *)D_80128570)[arg0].save_data.p + 0x9, arg1);
                break;
            case 7:
                GbData_WriteU16BE(((GbSavePortView *)D_80128570)[arg0].save_data.p + 0x9, arg1);
                break;
        }
    }
}

extern u8 func_8005D92C(s32 index);
extern u16 GbData_ReadU16BE(const u8* arg0);

/* Returns the save's current PC box, one-based: pokered wCurrentBoxNum (SRAM 0x284C, 0 when bit 7, the boxes-initialized bit, is clear), pokegold wCurBox (0x2724)
 * or pokecrystal wCurBox (0x2700); -1 if no main save is loaded. GbSave_LoadBoxData reads the box banks only when it is above 0. */
s32 GbSave_GetCurrentBoxNumber(s32 port) {
    s32 result = -1;

    if (((GbSavePortView *)D_80128570)[port].flags & 1) {
        switch (func_8005D92C(port)) {
            case 1:
            case 2:
            case 3:
            case 4:
                result = GbData_ReadU16BE(((GbSavePortView *)D_80128570)[port].save_data.p + US_JP(0x2CC, 0x2C2)) >> 8;
                if (result & 0x80) {
                    result = (result & 0x7F) + 1;
                } else {
                    result = 0;
                }
                break;
            case 5:
            case 6:
                result = ((GbSavePortView *)D_80128570)[port].save_data.p[US_JP(0x724, 0x705)] + 1;
                break;
            case 7:
                result = ((GbSavePortView *)D_80128570)[port].save_data.p[US_JP(0x700, 0x6E2)] + 1;
                break;
        }
    }
    return result;
}

extern u8 func_8005D92C(s32 index);
extern void GbText_DecodeName(void *arg0, void *arg1);
/* Converts the player name from the save on port arg0 into arg1. Returns 0 if no save is loaded.
 * //!bug: returns no value after a successful copy. */
s32 GbSave_GetPlayerName(s32 arg0, s32 arg1) {
    if ((((GbSavePortView *)D_80128570)[arg0].flags & 1) == 0) {
        return 0;
    }
    switch (func_8005D92C(arg0)) {
        case 1: case 2: case 3: case 4:
            GbText_DecodeName((void *)arg1, ((GbSavePortView *)D_80128570)[arg0].save_data.p + 0x18);
            break;
        case 5: case 6:
            GbText_DecodeName((void *)arg1, ((GbSavePortView *)D_80128570)[arg0].save_data.p + 0xB);
            break;
        case 7:
            GbText_DecodeName((void *)arg1, ((GbSavePortView *)D_80128570)[arg0].save_data.p + 0xB);
            break;
        default:
            return 0;
    }
}

extern u8 func_8005D92C(s32 index);
extern u8 *GbText_EncodeName(void *, void *);

#ifdef CC_CHECK
#define RETURN_NO_VALUE return 0
#else
#define RETURN_NO_VALUE return
#endif
/* Writes Stadium string `arg1` into the player name of the cached save of port `arg0`
 * (GbText_EncodeName into save offset 0x18 for Red/Blue/Yellow, 0xB for Gold/Silver/Crystal).
 * Setter counterpart of GbSave_GetPlayerName. Returns 0 when the port has no save loaded.
 * No caller in the US build: no C, asm or ROM-table reference (static scan of a382167). */
s32 GbSave_SetPlayerName(s32 arg0, void *arg1) {
    if ((((GbSavePortView *)D_80128570)[arg0].flags & 1) == 0) {
        return 0;
    }
    switch (func_8005D92C(arg0)) {
        case 1: case 2: case 3: case 4:
            GbText_EncodeName(((GbSavePortView *)D_80128570)[arg0].save_data.p + 0x18, arg1);
            RETURN_NO_VALUE;
        case 5: case 6:
            GbText_EncodeName(((GbSavePortView *)D_80128570)[arg0].save_data.p + 0xB, arg1);
            RETURN_NO_VALUE;
        case 7:
            GbText_EncodeName(((GbSavePortView *)D_80128570)[arg0].save_data.p + 0xB, arg1);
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
 * when that buffer is loaded, else 0. Called by func_881024F8 in the Pokemon Lab (//@src/fragments/pokemon_lab/fragment30_16D4F0.c).
 * pj64 (Dec 20 hunt on a382167): hit entering Pokemon Lab with a pending Gold Mystery Gift item, called from func_881024F8+0x218. */
u8 GbSave_GetMysteryGiftItem(s32 i) {
    GbSavePortView *p = &((GbSavePortView *)D_80128570)[i];
    u8 r = 0;
    if (p->flags & 2)
        r = ((unk_func_8005DF98_mail *)p->unk_68)->unk_5E4;
    return r;
}

extern void GbSave_SetEventFlag(s32, u16);
extern void GbSave_ClearEventFlag(s32, u16);
/* Stores item arg1 in sBackupMysteryGiftItem (SRAM 0x0BE4) of port arg0's bank 0 buffer, where the Game Boy game's Pokemon Center 2F delivery man hands it out,
 * and clears EVENT_MYSTERY_GIFT_DELIVERY_GUY (0x711) when the item is nonzero, setting it otherwise. Called by Mystery Gift support and the Pokemon Lab. */
void GbSave_SetMysteryGiftItem(s32 arg0, u8 arg1)
{
  GbSavePortView *rec = &((GbSavePortView *)D_80128570)[arg0];
  if (rec->flags & 2)
  {
    s32 t0 = (s32)rec->unk_68;
    ((unk_func_8005DF98_mail *)rec->unk_68)->unk_5E4 = arg1;
    if (arg1 == 0)
    {
      GbSave_SetEventFlag(arg0, 0x711);
    }
    else
    {
      GbSave_ClearEventFlag(arg0, 0x711);
    }
  }
}

/* Returns sNumDailyMysteryGiftPartnerIDs (SRAM 0x0BE5) from port arg0's bank 0 buffer: how many trainers the Game Boy save has exchanged Mystery Gifts with today; 0 if not loaded. */
u8 GbSave_GetMysteryGiftPartnerCount(s32 arg0) {
    GbSavePortView *entry = &((GbSavePortView *)D_80128570)[arg0];
    if (entry->flags & 2) {
        return ((unk_func_8005DF98_mail *)entry->unk_68)->unk_5E5;
    }
    return 0;
}

/* Writes arg1 to sNumDailyMysteryGiftPartnerIDs (SRAM 0x0BE5) in port arg0's bank 0 buffer when it is loaded. */
void GbSave_SetMysteryGiftPartnerCount(s32 arg0, u8 arg1) { GbSavePortView *entry = &((GbSavePortView *)D_80128570)[arg0]; if ((entry->flags & 2) != 0) ((unk_func_8005DF98_mail *)entry->unk_68)->unk_5E5 = arg1; }

extern void GbData_WriteU16BE(u8* arg0, s32 arg1);
/* Stores trainer ID arg2 big-endian as today's Mystery Gift partner arg1 (0-4) in sDailyMysteryGiftPartnerIDs (SRAM 0x0BE6) of port arg0's bank 0 buffer. */
void GbSave_SetMysteryGiftPartnerId(s32 arg0, u8 arg1, u16 arg2) {
    GbSavePortView *entry = &((GbSavePortView *)D_80128570)[arg0];
    u8 index = arg1;
    u16 value = arg2;
    if ((entry->flags & 2) != 0 && index < 5) {
        GbData_WriteU16BE(entry->unk_68 + index * 2 + US_JP(0x5E6, 0x554), value);
    }
}

extern u16 GbData_ReadU16BE(const u8 *);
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
                if (value == GbData_ReadU16BE(record->unk_68 + i * 2 + US_JP(0x5E6, 0x554))) {
                    result = 0;
                    break;
                }
            }
        }
    }
    return result;
}

/* Sets sMysteryGiftTrainerHouseFlag (SRAM 0x0BFD) and copies the 0x32-byte record arg1 over sMysteryGiftPartnerName, sMysteryGiftUnusedFlag and sMysteryGiftTrainer
 * (0x0BFE-0x0C2F) in port arg0's bank 0 buffer: the trainer the Game Boy game's Trainer House offers, as a Mystery Gift exchange leaves it. */
void GbSave_SetTrainerHouseEntry(u8 arg0, void *arg1) {
    typedef struct { u8 bytes[0x32]; } Copy32;
    GbSavePortView *entry;

    entry = &((GbSavePortView *)D_80128570)[arg0];
    ((unk_func_8005DF98_mail *)entry->unk_68)->unk_5FD = 1;
    *(Copy32 *)((unk_func_8005DF98_mail *)entry->unk_68)->unk_5FE = *(Copy32 *)arg1;
}

/* Copies 3 bytes from SRAM 0xABFA of the cartridge in port arg0 into arg1: pokegold/pokecrystal sMysteryGiftTimer (dw)
 * and the padding byte after it (sMysteryGiftTrainerHouseFlag is at 0xABFD). The buffer holds bank 0 from 0xA600.
 * Called by func_81C007A4 (//@src/fragments/mystery_gift_support/fragment88_code.c). */
void GbSave_GetMysteryGiftTimer(u8 arg0, void *arg1) {
    s32 idx = arg0;
    _bcopy(((unk_D_801285D0 *)D_801285D8)[idx].unk_00 + US_JP(0x5FA, 0x568), arg1, 3);
}

/* Writes 3 bytes from arg1 back to SRAM 0xABFA (pokegold/pokecrystal sMysteryGiftTimer) in the port's bank-0 buffer.
 * Called by func_81C007A4 (//@src/fragments/mystery_gift_support/fragment88_code.c). */
void GbSave_SetMysteryGiftTimer(u8 arg0, void *arg1) {
    _bcopy(arg1, ((unk_D_801285D0 *)D_801285D8)[arg0].unk_00 + US_JP(0x5FA, 0x568), 3);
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

/* Sets the bitmap bit (Pokedex number - 1) at arg0 for each of the arg1 species bytes at arg2. Red/Blue/Yellow lists (arg3 0) hold internal indices that Species_FromInternalIndex converts
 * (limit 151); Gold/Silver/Crystal lists hold Pokedex numbers (limit 251). */
void GbSave_MarkSpeciesInBitmap(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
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
    second_bank = ((GbSavePortView *)D_80128570)[port].unk_64 + US_JP(6752, 5536);
    bitmap = (s32)((GbSavePortView *)D_80128570)[port].unk_08;
    _bzero(bitmap, 32);
    GbSave_MarkSpeciesInBitmap(bitmap, save[US_JP(2476, 2389)], (s32)(save + US_JP(2477, 2390)), 0);
    GbSave_MarkSpeciesInBitmap(bitmap, save[US_JP(2880, 2733)], (s32)(save + US_JP(2881, 2734)), 0);
    for (offset = 0; offset != US_JP(6732, 5528); offset += US_JP(1122, 1382)) {
        GbSave_MarkSpeciesInBitmap(bitmap, boxes[offset], (s32)(boxes + offset + 1), 0);
        GbSave_MarkSpeciesInBitmap(bitmap, second_bank[offset], (s32)(second_bank + offset + 1), 0);
    }
}

extern void GbSave_MarkSpeciesInBitmap(s32, s32, s32, s32);
/* Adds every species listed in the 14 cached Gold/Silver/Crystal PC boxes to species bitmap arg1: each box's count
 * and species list (pokegold/pokecrystal sBoxCount, sBoxSpecies) at buffer offsets 0x450 * k (sBox1-sBox7, SRAM
 * 0x4000) and 0x2000 + 0x450 * k (sBox8-sBox14, SRAM 0x6000). Called by GbSave_BuildGsSpeciesBitmap and
 * GbSave_BuildCrystalSpeciesBitmap. */
#ifdef VERSION_JP
void GbSave_AddGen2BoxSpeciesToBitmap(u8 arg0, s32 arg1) {
    u8 *base = ((unk_D_801285D0 *)D_801285D4)[arg0].unk_00;

    GbSave_MarkSpeciesInBitmap(arg1, base[0], (s32)base + 1, 1);
    GbSave_MarkSpeciesInBitmap(arg1, base[0x54A], (s32)base + 0x54B, 1);
    GbSave_MarkSpeciesInBitmap(arg1, base[0xA94], (s32)base + 0xA95, 1);
    GbSave_MarkSpeciesInBitmap(arg1, base[0xFDE], (s32)base + 0xFDF, 1);
    GbSave_MarkSpeciesInBitmap(arg1, base[0x1528], (s32)base + 0x1529, 1);
    GbSave_MarkSpeciesInBitmap(arg1, base[0x1A72], (s32)base + 0x1A73, 1);
    GbSave_MarkSpeciesInBitmap(arg1, base[0x2000], (s32)base + 0x2001, 1);
    GbSave_MarkSpeciesInBitmap(arg1, base[0x254A], (s32)base + 0x254B, 1);
    GbSave_MarkSpeciesInBitmap(arg1, base[0x2A94], (s32)base + 0x2A95, 1);
}
#else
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
        GbSave_MarkSpeciesInBitmap(saved_arg1, base[offset], address1, 1);
        GbSave_MarkSpeciesInBitmap(saved_arg1, base[offset + 0x2000], address2, 1);
        offset += 0x450;
        address1 += 0x450;
        address2 += 0x450;
    } while (offset != limit);
}
#endif

extern void _bzero(s32, s32);
extern void GbSave_MarkSpeciesInBitmap(s32, s32, s32, s32);
extern void GbSave_AddGen2BoxSpeciesToBitmap(u8, s32);
/* Gold/Silver version of GbSave_BuildGen1SpeciesBitmap: clears the port's 0x20-byte species bitmap and sets a bit for
 * every species in the party (SRAM 0x288A, pokegold wPartyCount + wPartySpecies) and the PC boxes.
 * Called by GbSave_BuildSpeciesBitmap.
 * pj64 (Dec 20 hunt on a382167): hit entering Pokemon Lab with a Gold Pak, called from GbSave_BuildSpeciesBitmap+0x48. */
void GbSave_BuildGsSpeciesBitmap(s32 arg0) {
    s32 sp1C;
    u8 *sp20;

    sp20 = ((GbSavePortView *)D_80128570)[arg0].save_data.p;
    sp1C = (s32)((GbSavePortView *)D_80128570)[arg0].unk_08;
    _bzero(sp1C, 0x20);
    GbSave_MarkSpeciesInBitmap(sp1C, sp20[US_JP(0x88A, 0x83E)], (s32)(sp20 + US_JP(0x88B, 0x83F)), 1);
    GbSave_AddGen2BoxSpeciesToBitmap((u8)arg0, sp1C);
}

/* Crystal version of GbSave_BuildGsSpeciesBitmap (party at SRAM 0x2865, pokecrystal wPartyCount + wPartySpecies).
 * Called by GbSave_BuildSpeciesBitmap. */
void GbSave_BuildCrystalSpeciesBitmap(s32 arg0) {
    s32 sp1C;
    u8 *sp20;

    sp20 = ((GbSavePortView *)D_80128570)[arg0].save_data.p;
    sp1C = (s32)((GbSavePortView *)D_80128570)[arg0].unk_08;
    _bzero(sp1C, 0x20);
    GbSave_MarkSpeciesInBitmap(sp1C, sp20[US_JP(0x865, 0x81A)], (s32)(sp20 + US_JP(0x866, 0x81B)), 1);
    GbSave_AddGen2BoxSpeciesToBitmap((u8)arg0, sp1C);
}

extern u8 func_8005D92C(s32 index);
/* Rebuilds port arg0's 0x20-byte bitmap (port view +8) of species held in the party and PC boxes, with the Red/Blue/Yellow, Gold/Silver or Crystal layout. Called by the GbSave_Load*Species helpers and the Pokedex fragment. */
void GbSave_BuildSpeciesBitmap(s32 arg0) {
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
/* Returns 0-3 for Pokedex number arg1 on port arg0: one each for its bit in the save's caught bitmap (pokered wPokedexOwned, pokegold/pokecrystal wPokedexCaught),
 * its seen bitmap (wPokedexSeen) and the party/box species bitmap (GbSave_BuildSpeciesBitmap). GbSave_SetSeenOwnedBits writes the same three levels. Called by the Pokedex fragment. */
s32 GbSave_GetSpeciesProgressLevel(s32 arg0, s32 arg1) {
    u8 *first;
    u8 *second;
    s32 index;
    u8 limit;

    switch (func_8005D92C(arg0)) {
        case 1:
        case 2:
        case 3:
        case 4:
            first = ((unk_D_801285D0 *)D_801285D0)[arg0].unk_00 + US_JP(0x23, 0x1E);
            second = ((unk_D_801285D0 *)D_801285D0)[arg0].unk_00 + US_JP(0x36, 0x31);
            limit = 151;
            break;
        case 5:
        case 6:
            first = ((unk_D_801285D0 *)D_801285D0)[arg0].unk_00 + US_JP(0xA4C, 0x9CE);
            second = ((unk_D_801285D0 *)D_801285D0)[arg0].unk_00 + US_JP(0xA6C, 0x9EE);
            limit = 251;
            break;
        case 7:
            first = ((unk_D_801285D0 *)D_801285D0)[arg0].unk_00 + US_JP(0xA27, 0x9AA);
            second = ((unk_D_801285D0 *)D_801285D0)[arg0].unk_00 + US_JP(0xA47, 0x9CA);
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
            owned = *(u8 **)(D_801285D0 + port_record * 112) + US_JP(35, 30);
            seen = *(u8 **)(D_801285D0 + port_record * 112) + US_JP(54, 49);
            species_limit = 151;
            break;
        case 5:
        case 6:
            owned = *(u8 **)(D_801285D0 + port_record * 112) + US_JP(2636, 2510);
            seen = *(u8 **)(D_801285D0 + port_record * 112) + US_JP(2668, 2542);
            unown_forms = *(u8 **)(D_801285D0 + port_record * 112) + US_JP(2700, 2574);
            first_unown_form = *(u8 **)(D_801285D0 + port_record * 112) + US_JP(2727, 2601);
            species_limit = 251;
            break;
        case 7:
            owned = *(u8 **)(D_801285D0 + port_record * 112) + US_JP(2599, 2474);
            seen = *(u8 **)(D_801285D0 + port_record * 112) + US_JP(2631, 2506);
            unown_forms = *(u8 **)(D_801285D0 + port_record * 112) + US_JP(2663, 2538);
            first_unown_form = *(u8 **)(D_801285D0 + port_record * 112) + US_JP(2690, 2565);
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
            form_result = Unown_GetLetter((u16)dvs);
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
/* Returns how many of the first 151 (Red/Blue/Yellow, pokered wPokedexSeen) or 251 (Gold/Silver/Crystal, wPokedexSeen) species the save's Pokedex marks as seen. */
s32 GbSave_CountSeenSpecies(s32 arg0) {
    u8 *address;
    u8 value;

    switch (func_8005D92C(arg0)) {
    case 1:
    case 2:
    case 3:
    case 4:
        address = ((unk_D_801285D0 *)D_801285D0)[arg0].unk_00 + US_JP(0x36, 0x31);
        value = 0x97;
        break;
    case 5:
    case 6:
        address = ((unk_D_801285D0 *)D_801285D0)[arg0].unk_00 + US_JP(0xA6C, 0x9EE);
        value = 0xFB;
        break;
    case 7:
        address = ((unk_D_801285D0 *)D_801285D0)[arg0].unk_00 + US_JP(0xA47, 0x9CA);
        value = 0xFB;
        break;
    }
    return GbSave_CountBitmapBits(address, value);
}

extern u8 func_8005D92C(s32 index);

// Forward the saved bitmap count consumed by func_88308080.
//@src/fragments/32/fragment32_1B9390.c
/* Returns how many of the first 151 (Red/Blue/Yellow, pokered wPokedexOwned) or 251 (Gold/Silver/Crystal, wPokedexCaught) species the save's Pokedex marks as caught. */
s32 GbSave_CountOwnedSpecies(s32 arg0) {
    u8 *address;
    u8 value;

    switch (func_8005D92C(arg0)) {
    case 1:
    case 2:
    case 3:
    case 4:
        address = ((unk_D_801285D0 *)D_801285D0)[arg0].unk_00 + US_JP(0x23, 0x1E);
        value = 0x97;
        break;
    case 5:
    case 6:
        address = ((unk_D_801285D0 *)D_801285D0)[arg0].unk_00 + US_JP(0xA4C, 0x9CE);
        value = 0xFB;
        break;
    case 7:
        address = ((unk_D_801285D0 *)D_801285D0)[arg0].unk_00 + US_JP(0xA27, 0x9AA);
        value = 0xFB;
        break;
    }
    return GbSave_CountBitmapBits(address, value);
}


// Forward the saved bitmap count consumed by func_88308080.
//@src/fragments/32/fragment32_1B9390.c
/* Returns how many species are set in port arg0's party/box species bitmap (port view +8, built by GbSave_BuildSpeciesBitmap). Called by the Pokedex fragment. */
s32 GbSave_CountSpeciesInPartyAndBoxes(s32 arg0) {
    return GbSave_CountBitmapBits(((GbSavePortView *)D_80128570)[arg0].unk_08, 0xFB);
}

extern void func_8004C594(s32, s32);
extern void GbText_DecodeName8(void *, void *);
/* Writes the name of PC box arg1 to arg2 and returns arg2 (NULL with no save loaded). Red/Blue/Yellow boxes have no
 * stored names, so it formats a numbered box label through the text system; Gold/Silver/Crystal copy the 9-byte name
 * from SRAM 0x2727 (pokegold wBoxNames) or 0x2703 (pokecrystal wBoxNames). Called by the Lab PC, Pokemon Lab, Trade
 * Machine and debug Pokemon editor fragments. */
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
            Text_FormatString(arg2, 0x12, 0x41, 0);
            break;
        case 5:
        case 6:
            GbText_DecodeName8(arg2, ((GbSavePortView *)D_80128570)[arg0].save_data.p + arg1 * 9 + US_JP(0x727, 0x708));
            break;
        case 7:
            GbText_DecodeName8(arg2, ((GbSavePortView *)D_80128570)[arg0].save_data.p + arg1 * 9 + US_JP(0x703, 0x6E5));
            break;
    }
    return arg2;
}

extern void GbText_EncodeBoxName(void *, void *);
extern u8 func_8005D92C(s32 index);
s32 GbSave_WriteGen2BoxName(s32 port, s32 box, void *text) {
    s32 result = 0;

    if ((((GbSavePortView *)D_80128570)[port].flags & 1) == 0) {
        return 0;
    }
    switch ((u32)func_8005D92C(port)) {
    case 5:
    case 6:
        GbText_EncodeBoxName(((GbSavePortView *)D_80128570)[port].save_data.p + box * 9 + US_JP(1831, 1800), text);
        result = 1;
        break;
    case 7:
        GbText_EncodeBoxName(((GbSavePortView *)D_80128570)[port].save_data.p + box * 9 + US_JP(1795, 1765), text);
        result = 1;
        break;
    }
    return result;
}

extern void GbSave_ResetPortCache(u8);
/* Clears port arg0 from the Transfer Pak, cartridge and save present masks and resets its cache. */
void GbSave_ClearPortPakState(u8 port) {
    u32 mask = ~(1 << port);

    D_8012874C &= mask;
    D_8012874D &= mask;
    D_80128748 &= mask;
    GbSave_ResetPortCache(port);
}

extern void GbSave_ResetPortCache(u8);
/* Clears port arg0 from the cartridge and save present masks and resets its cache,
 * keeping its Transfer Pak bit. */
void GbSave_ClearPortCartridgeState(u8 port) {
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
extern s32 GbSave_IsGen1Cartridge(s32 arg0);
s32 GbSave_ReadRtcTime(u8 port, u16 *days, u8 *hours, u8 *minutes, u8 *seconds, u8 add_saved_time) {
    u8 days_delta;
    u8 hours_delta;
    u8 minutes_delta;
    u8 seconds_delta;
    u8 block[32];
    s32 result = 1;
    s32 read_status;
    if (D_80128748 & (1 << port)) {
        if (((GbSavePortView *)D_80128570)[port].state == 0 && GbSave_IsGen1Cartridge(port) == 0) {
            GbSave_RequirePakValid(port);
            read_status = GbPak_ReadClock(port, days, hours, minutes, seconds);
            if (read_status == 0) {
                if (*days & 0xC000) {
                    result = 2;
                } else {
                    if (add_saved_time != 0) {
                        if (((GbSavePortView *)D_80128570)[port].flags & 1) {
                            days_delta = ((GbSavePortView *)D_80128570)[port].save_data.p[US_JP(68, 43)];
                            hours_delta = ((GbSavePortView *)D_80128570)[port].save_data.p[US_JP(69, 44)];
                            minutes_delta = ((GbSavePortView *)D_80128570)[port].save_data.p[US_JP(70, 45)];
                            seconds_delta = ((GbSavePortView *)D_80128570)[port].save_data.p[US_JP(71, 46)];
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

/* Reads the cartridge real-time clock of port arg0 into the days/hours/minutes/seconds pointers arg1-arg4 (GbSave_ReadRtcTime with add_saved_time 0, so the save's time offset
 * at save_data+0x44 is not added). Gen 2 cartridges only. Called by the debug clock editor (//@src/fragments/debug_clock_editor/fragment41_code.c). */
void GbSave_ReadClock(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    GbSave_ReadRtcTime(arg0 & 0xFF, arg1, arg2, arg3, arg4, 0);
}

extern s32 GbPak_WriteClock(u8, u16, u8, u8, u8);
extern s32 GbPak_ReadCommand(s32, u8 *, s32, s32);
extern s32 GbSave_IsGen1Cartridge(s32 arg0);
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
        if (record->state == 0 && GbSave_IsGen1Cartridge(port) == 0) {
            GbSave_RequirePakValid(port);
            if (subtract_saved_time != 0) {
                if (record->flags & 1) {
                    days_delta = record->save_data.p[US_JP(68, 43)];
                    hours_delta = record->save_data.p[US_JP(69, 44)];
                    minutes_delta = record->save_data.p[US_JP(70, 45)];
                    seconds_delta = record->save_data.p[US_JP(71, 46)];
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
/* Sets the cartridge real-time clock of port arg0 to days arg1, hours arg2, minutes arg3, seconds arg4 (GbSave_WriteRtcTime with subtract_saved_time 0, values written as given).
 * Called by the debug clock editor (//@src/fragments/debug_clock_editor/fragment41_code.c).
 * pj64 (Dec 20 hunt on a382167): hit pressing Controller 2 Start ('Break the clock') in Debug Clock Editor, called from func_88C00084+0x18C. */
void GbSave_WriteClock(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4) {
    GbSave_WriteRtcTime(arg0 & 0xFF, arg1 & 0xFFFF, arg2 & 0xFF, arg3 & 0xFF, (s32) arg4, 0);
}

/* Reads (arg2 0), sets (1) or clears (2) flag arg1 (< 0x50) of the bit array at SRAM 0xABF0 (pokegold/pokecrystal
 * sMysteryGiftDecorationsReceived) in the port's bank-0 buffer. Returns the flag for reads, 1 when done, 0 otherwise.
 * Called by GbSave_TestGiftDecorationFlag, GbSave_MarkGiftDecorationReceived and GbSave_ClearGiftDecorationFlag. */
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
        ptr = record->unk_68 + (u8)(arg1 / 8) + US_JP(0x5F0, 0x55E);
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

/* Returns bit arg1 (0-79) of the Mystery Gift decorations-received array (SRAM 0x0BF0, pokecrystal
 * sMysteryGiftDecorationsReceived) of port arg0. GbSave_ReadGiftDataAndSyncFlags sets the matching
 * decoration event flag for each set bit; My Room reads those flags. */
s32 GbSave_TestGiftDecorationFlag(s32 arg0, u8 arg1) {
    return GbSave_AccessGiftDecorationFlag(arg0, arg1, 0);
}

/* Sets decoration arg1's bit in sMysteryGiftDecorationsReceived (SRAM 0x0BF0) of port arg0's bank 0 buffer (GbSave_AccessGiftDecorationFlag mode 1).
 * Called by Mystery Gift support (//@src/fragments/mystery_gift_support/fragment88_code.c).
 * pj64 (Dec 20 hunt on a382167): hit receiving a Mystery Gift room decoration on Gold, called from MysteryGift_ReceiveReward_fragment88+0x68. */
void GbSave_MarkGiftDecorationReceived(s32 arg0, u8 arg1) {
    GbSave_AccessGiftDecorationFlag(arg0, arg1, 1);
}

/* Clears flag arg1 of the Mystery Gift decoration bit array (sMysteryGiftDecorationsReceived) through
 * GbSave_AccessGiftDecorationFlag mode 2. No caller found in code, data or the Dec 20 pj64 runs. */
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
        base = ((GbSavePortView *)D_80128570)[index].save_data.p + US_JP(0x61F, 0x600);
        break;
    case 7:
        base = ((GbSavePortView *)D_80128570)[index].save_data.p + US_JP(0x600, 0x5E2);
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

/* Returns Gen 2 event flag arg1 of port arg0. */
s32 GbSave_TestEventFlag(s32 arg0, u16 arg1) {
    return GbSave_AccessEventFlag(arg0, arg1, 0);
}

/* Sets Gen 2 event flag arg1 of port arg0. */
void GbSave_SetEventFlag(s32 arg0, u16 arg1) {
    GbSave_AccessEventFlag(arg0, arg1, 1);
}


/* Clears Gen 2 event flag arg1 of port arg0. */
void GbSave_ClearEventFlag(s32 arg0, u16 arg1) {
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
        result = ((GbSavePortView *)D_80128570)[index].save_data.p + US_JP(0x7C1, 0x775);
        break;
    case 7:
        result = ((GbSavePortView *)D_80128570)[index].save_data.p + US_JP(0x79D, 0x752);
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
        return ((GbSavePortView *)D_80128570)[index].save_data.p[US_JP(0x86B, 0x81F)];
    case 7:
        return ((GbSavePortView *)D_80128570)[index].save_data.p[US_JP(0x846, 0x7FB)];
    }
}

u8 GbSave_GetSavedMapY(s32 index) {
    if ((((GbSavePortView *)D_80128570)[index].flags & 1) == 0) {
        return 0;
    }
    switch ((u32)func_8005D92C(index)) {
    case 5:
    case 6:
        return ((GbSavePortView *)D_80128570)[index].save_data.p[US_JP(0x86A, 0x81E)];
    case 7:
        return ((GbSavePortView *)D_80128570)[index].save_data.p[US_JP(0x845, 0x7FA)];
    }
}

extern u8 func_8005D92C(s32 index);
/* Writes the save's player X (arg1) and Y (arg2) map coordinates: pokegold wXCoord/wYCoord (SRAM 0x286B/0x286A) or pokecrystal wXCoord/wYCoord (0x2846/0x2845).
 * The room decoration fragment (//@src/fragments/my_room_decor/fragment87_code.c) moves the player to (2, 2) when it rewrites the room. */
void GbSave_SetPlayerPosition(s32 arg0, u8 arg1, u8 arg2) {
    if ((((GbSavePortView *)D_80128570)[arg0].flags & 1) != 0) {
        switch (func_8005D92C(arg0)) {
        case 5:
        case 6:
            ((GbSavePortView *)D_80128570)[arg0].save_data.p[US_JP(0x86B, 0x81F)] = arg1;
            ((GbSavePortView *)D_80128570)[arg0].save_data.p[US_JP(0x86A, 0x81E)] = arg2;
            break;
        case 7:
            ((GbSavePortView *)D_80128570)[arg0].save_data.p[US_JP(0x846, 0x7FB)] = arg1;
            ((GbSavePortView *)D_80128570)[arg0].save_data.p[US_JP(0x845, 0x7FA)] = arg2;
            break;
        }
    }
}

void GbSave_SetRoomMapBlock(s32 index, u8 entry, u8 value) {
    if ((((GbSavePortView *)D_80128570)[index].flags & 1) != 0) {
        switch ((u32)func_8005D92C(index)) {
        case 5:
        case 6:
            ((GbSavePortView *)D_80128570)[index].save_data.p[entry + US_JP(0x86C, 0x820)] = value;
            break;
        case 7:
            ((GbSavePortView *)D_80128570)[index].save_data.p[entry + US_JP(0x847, 0x7FC)] = value;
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
        return ((GbSavePortView *)D_80128570)[index].save_data.p + US_JP(0x3BD, 0x39E);
    case 7:
        return ((GbSavePortView *)D_80128570)[index].save_data.p + US_JP(0x3BC, 0x39E);
    }
}

void GbSave_SetMapObjectState(s32 index, u8 entry, u8 value) {
    if ((((GbSavePortView *)D_80128570)[index].flags & 1) != 0) {
        switch ((u32)func_8005D92C(index)) {
        case 5:
        case 6:
            ((GbSavePortView *)D_80128570)[index].save_data.p[entry + US_JP(0x3AD, 0x38E)] = value;
            break;
        case 7:
            ((GbSavePortView *)D_80128570)[index].save_data.p[entry + US_JP(0x3AC, 0x38E)] = value;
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
        return ((GbSavePortView *)D_80128570)[index].save_data.p + entry * 40 + US_JP(0x65, 0x46);
    case 7:
        return ((GbSavePortView *)D_80128570)[index].save_data.p + entry * 40 + US_JP(0x64, 0x46);
    }
}

u8 *GbSave_GetMapObject(s32 index, u8 entry) {
    if ((((GbSavePortView *)D_80128570)[index].flags & 1) == 0) {
        return 0;
    }
    switch ((u32)func_8005D92C(index)) {
    case 5:
    case 6:
        return ((GbSavePortView *)D_80128570)[index].save_data.p + entry * 16 + US_JP(0x2AD, 0x28E);
    case 7:
        return ((GbSavePortView *)D_80128570)[index].save_data.p + entry * 16 + US_JP(0x2AC, 0x28E);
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
        return GbSave_TestEventFlag(index, 716) ? decorations[3] : 0;
    case 4:
        return GbSave_TestEventFlag(index, 1857) ? 0 : decorations[4];
    case 5:
        return GbSave_TestEventFlag(index, 1858) ? 0 : decorations[5];
    case 6:
        return GbSave_TestEventFlag(index, 1859) ? 0 : decorations[6];
    case 7:
        return GbSave_TestEventFlag(index, 1860) ? 0 : decorations[7];
    }
    return 0;
}

extern u8 func_8005D92C(s32 index);
/* Returns the byte at SRAM 0x2AA7 (Gold/Silver) or 0x2A82 (Crystal), pokegold/pokecrystal wFirstUnownSeen; 0 for
 * Gen 1 saves. The Pokedex passes it on for species 201 (Unown). Called by func_88306B24
 * (//@src/fragments/pokedex/fragment32_1B6E40.c). */
s32 GbSave_GetFirstUnownSeen(s32 arg0) {
    if ((((GbSavePortView *)D_80128570)[arg0].flags & 1) == 0) {
        return 0;
    }
    switch (func_8005D92C(arg0)) {
        case 1: case 2: case 3: case 4:
            return 0;
        case 5: case 6:
            return ((GbSavePortView *)D_80128570)[arg0].save_data.p[US_JP(0xAA7, 0xA29)];
        case 7:
            return ((GbSavePortView *)D_80128570)[arg0].save_data.p[US_JP(0xA82, 0xA05)];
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
                return (record->save_data.p + US_JP(0xA8C, 0xA0E))[entry];
            case 7:
                return (record->save_data.p + US_JP(0xA67, 0x9EA))[entry];
            }
        }
    }
    return 0;
}

extern s32 GbPak_ValidateAndRefresh(s32, u8 *, u8 *);
extern s32 GbTower_CheckPakRemoved(s32, u8);
extern void _bzero(s32, s32);
/* Debug Making VS helper: writes "PokeMonStadium3CarrierCartridge" to Game Boy address 0x20 and
 * zeroes 0x1000-0x149F of the cartridge on port arg0, then marks its version as 13.
 * //!bug: writes 0x4A0 bytes from a 0x490-byte stack buffer. */
s32 GbSave_FormatCarrierCartridge(s32 port) {
    u8 status;
    s32 ret;
    u8 buf[US_JP(0x490, 0x480)];

    ret = 0;
    _bzero(buf, sizeof(buf));
    if ((D_80128570 + port * 112)[4] != 0 && (D_80128748 & (1 << port))) {
        if (GbPak_ValidateAndRefresh(port, &status, (D_80128570 + port * 112) + 0x28) == 0) {
            Game_ShutdownAndLoadFragment(port, 2);
        }
        if (GbPak_WriteVerified(port, (s32)D_80097354, 0x20, 0x20) != 0 &&
            GbPak_WriteVerified(port, (u32)buf, 0x1000, US_JP(0x4A0, 0x480)) != 0) {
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
#ifdef VERSION_JP
/* Kin Gin only: writes the 0x480-byte deck arg1 to the carrier cartridge in port arg0. Returns 1 on success, 0 when the
 * port holds no carrier cartridge. */
s32 func_80060348(s32 arg0, s32 arg1) {
    u8 status;
    s32 result = 0;

    if (((GbSavePortView *)D_80128570)[arg0].version == 0xD && (D_80128748 & (1 << arg0))) {
        if (GbPak_ReadIdAndDetectRam(arg0, &status, &D_80128570[arg0 * 112] + 0x28) == 0) {
            Game_ShutdownAndLoadFragment(arg0, 2);
        }
        if (GbPak_WriteVerified(arg0, arg1, 0x1000, 0x480) != 0) {
            result = 1;
        }
        if (GbTower_CheckPakRemoved(arg0, status) == 0) {
            Game_ShutdownAndLoadFragment(arg0, 2);
        }
    }
    return result;
}
#else
s32 func_80060348(s32 arg0, s32 arg1) {
    return 0;
}
#endif

/* Stub that returns 0. Called by func_8FC00FD0 in the debug Making VS fragment (//@src/fragments/debug_making_vs/fragment84_code.c).
 * pj64 (Dec 20 hunt on a382167): hit in Debug Creating VS after carrier cart initialization, called from func_8FC00FD0+0x10. */
#ifdef VERSION_JP
/* Kin Gin only: reads the 0x480-byte deck of the carrier cartridge into arg1 from port arg0. Returns 1 on success, 0 when the
 * port holds no carrier cartridge. */
s32 func_80060358(s32 arg0, s32 arg1) {
    u8 status;
    s32 result = 0;

    if (((GbSavePortView *)D_80128570)[arg0].version == 0xD && (D_80128748 & (1 << arg0))) {
        if (GbPak_ReadIdAndDetectRam(arg0, &status, &D_80128570[arg0 * 112] + 0x28) == 0) {
            Game_ShutdownAndLoadFragment(arg0, 2);
        }
        if (GbPak_ReadCommand(arg0, (u8 *)arg1, 0x1000, 0x480) == 0) {
            result = 1;
        }
        if (GbTower_CheckPakRemoved(arg0, status) == 0) {
            Game_ShutdownAndLoadFragment(arg0, 2);
        }
    }
    return result;
}
#else
s32 func_80060358(s32 arg0, s32 arg1) {
    return 0;
}
#endif

extern u8 func_8005D92C(s32 index);
extern u16 GbData_ReadU16BE(const u8 *arg0);
/* Returns the Game Corner coin count from the cached save: Red/Blue/Yellow store it as 4 BCD digits at SRAM 0x2850
 * (pokered wPlayerCoins), converted here to binary; Gold/Silver/Crystal as a big-endian word at 0x23E2 (pokegold
 * wCoins) or 0x23E3 (pokecrystal wCoins). Called by func_87E0835C and func_87E1921C in the mini-game select
 * (//@src/fragments/minigame_select/fragment63_30B540.c).
 * pj64 (Dec 20 hunt on a382167): hit awarding Game Corner coins after winning Mini-Game Champion with a Crystal Pak (Coin Case), called from func_87E0835C+0x28. */
s32 GbSave_GetCoins(s32 arg0) {
    u16 result = 0;
    u16 value;
    if ((((GbSavePortView *)D_80128570)[arg0].flags & 1) == 0) {
        return 0;
    }
    switch (func_8005D92C(arg0)) {
        case 1: case 2: case 3: case 4:
            value = GbData_ReadU16BE(((GbSavePortView *)D_80128570)[arg0].save_data.p + US_JP(0x2D0, 0x2C6));
            result = ((value & 0xF000) >> 12) % 10 * 1000 + ((value & 0xF00) >> 8) % 10 * 100 + ((value & 0xF0) >> 4) % 10 * 10 + (value & 0xF) % 10;
            break;
        case 5: case 6:
            result = GbData_ReadU16BE(((GbSavePortView *)D_80128570)[arg0].save_data.p + US_JP(0x3E2, 0x3C3));
            break;
        case 7:
            result = GbData_ReadU16BE(((GbSavePortView *)D_80128570)[arg0].save_data.p + US_JP(0x3E3, 0x3C5));
            break;
    }
    return result;
}

extern u8 func_8005D92C(s32 index);
extern void GbData_WriteU16BE(u8 *arg0, s32 arg1);
/* Stores coin count arg1 (clamped to 9999) at the GbSave_GetCoins location (BCD at 0x2850 for Gen 1, wCoins for
 * Gen 2). Returns 0 with no save loaded, else 1. Called by func_87E0835C
 * (//@src/fragments/minigame_select/fragment63_30B540.c).
 * pj64 (Dec 20 hunt on a382167): hit awarding Game Corner coins after winning Mini-Game Champion with a Crystal Pak (Coin Case), called from func_87E0835C+0x54. */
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
            GbData_WriteU16BE(((GbSavePortView *)D_80128570)[arg0].save_data.p + US_JP(0x2D0, 0x2C6), packed & 0xFFFF);
            break;
        case 5: case 6:
            GbData_WriteU16BE(((GbSavePortView *)D_80128570)[arg0].save_data.p + US_JP(0x3E2, 0x3C3), arg1);
            break;
        case 7:
            GbData_WriteU16BE(((GbSavePortView *)D_80128570)[arg0].save_data.p + US_JP(0x3E3, 0x3C5), arg1);
            break;
    }
    return 1;
}

/* Returns an empty string; arg0 is unused. */
#ifdef VERSION_JP
u8 *GbSave_GetEmptyText(u8 *arg0) {
    s32 port = (s32)arg0;

    if ((((GbSavePortView *)D_80128570)[port].flags & 0x10) && D_80128740[port] != 0) {
        return ((GbSaveDownloadBlock **)gGbSaveDldBuffers)[port]->unk_EEC;
    }
    return (u8 *)"";
}
#else
u8 *GbSave_GetEmptyText(u8 *arg0) {
    return (u8 *)"";
}
#endif

/* Stub that returns 0 for port arg0. Called by func_828014AC in the Transfer Pak select screen
 * (//@src/fragments/transfer_pak_select/fragment10_D5250.c), which therefore never sets that port's bit.
 * JP Mobile Stadium only: transfer_pak_select only calls this when mode bit 0x20000000 is set, which only //@src/fragments/mobile_stadium/fragment7_BA250.c sets. */
#ifdef VERSION_JP
s32 func_800606E8(s32 arg0) {
    s32 result = 0;
    u8 block[0x20];
    u8 status;

    if ((D_80128748 & (1 << arg0)) && ((GbSavePortView *)D_80128570)[arg0].state == 0 &&
        ((GbSavePortView *)D_80128570)[arg0].version == 7) {
        if (GbPak_ValidateAndRefresh(arg0, &status, &D_80128570[arg0 * 112] + 0x28) == 0) {
            Game_ShutdownAndLoadFragment(arg0, 2);
        }
        if (GbPak_ReadCommand(arg0, block, 0xE000, 0x20) == 0 && block[0] != 1) {
            block[0] = 1;
            result = GbPak_WriteVerified(arg0, (s32)block, 0xE000, 0x20);
        }
        if (GbTower_CheckPakRemoved(arg0, status) == 0) {
            Game_ShutdownAndLoadFragment(arg0, 2);
        }
    }
    return result;
}
#else
s32 func_800606E8(s32 arg0) {
    return 0;
}
#endif

/* Returns the first byte that GbSave_ReadAuxiliaryStatus cached from cartridge address 0x8000 (port view + 0x49) when port arg0 holds Crystal (version 7), else 0.
 * Team entry, Event Battle, fragment 7 and the Lab PC treat a nonzero value as enabling an extra option; what the byte records is not established.
 * pj64: with a Crystal pak it was hit on the Lab PC item screen (ra func_8820C258+0x84) and returned 0x5E, the first of the 7 cached bytes, so it is not a boolean. */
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

extern void GbMon_UnpackGen2Party(u8 *, u8 *);
extern void Pokemon_SanitizeImported(void *, s32, s32);
extern void GbText_DecodeName(void *, void *);
extern s32 GbSave_GetRecordCount(s32, s32, s32);
extern u8 func_8005D92C(s32 index);
extern u8 * GbText_EncodeName(void *, void *);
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
    key_count = GbSave_GetRecordCount(44, port, 0);
    party_count = party_index = GbSave_GetRecordCount(32, port, 0);
    cursor = save + 9;
    for (key_index = 0; key_index < key_count; key_index++) {
        if (cursor[US_JP(1090, 1060) + key_index] == 129) {
            cursor = save + US_JP(2149, 2074);
            if ((u8)party_index > 0) {
                party_index = 0;
                do {
                    if (cursor[party_index + 1] == 0xFD) {
                        trainer_name = ((GbSaveBoxName *)cursor)[party_index] + 296;
                        GbText_DecodeName(decoded_name, trainer_name);
                        if (HAL_Strcmp(decoded_name, Text_GetString(65, 4)) == 0) {
                            HAL_Memset(trainer_name, 0x50, US_JP(11, 6));
                            changed = 1;
                            GbText_EncodeName(trainer_name, Text_GetString(65, 3));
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
        cursor[US_JP(1089, 1059)]--;
        for (; key_index < key_count; key_index++) {
            *(cursor + key_index + US_JP(1090, 1060)) = *(cursor + key_index + US_JP(1091, 1061));
        }
    }
    return changed;
}

#ifndef VERSION_JP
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
#endif
