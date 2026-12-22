#include "global.h"
#include "615D0.h"
#include "4CC20.h"
#include "517E0.h"
#include "585D0.h"
#include "638E0.h"
#include "641E0.h"
#include "C180.h"
#include "35D40.h"
#include "4C2E0.h"


#ifndef VERSION_JP
/* Points the default Game Boy character table D_80097680 at the table for language mode Game_GetLanguageMode: 1 English (D_80097380),
 * 2-3 French/German (D_80097480), 4-5 Italian/Spanish (D_80097580); other modes leave it unchanged.
 * GbText_DecodeChar, GbText_EncodeChar and the string helpers use D_80097680. No caller found statically in the US build. */
void GbText_SelectDefaultCharTable(void) {
    s32 mode;
    mode = Game_GetLanguageMode();
    switch (mode) {
    case 1:
        D_80097680 = D_80097380;
        break;
    case 2:
    case 3:
        D_80097680 = D_80097480;
        break;
    case 4:
    case 5:
        D_80097680 = D_80097580;
        break;
    }
}
#endif

/* Reads a big-endian u16 from Game Boy Pokemon data. */
u16 GbData_ReadU16BE(const u8* arg0) {
    return (u16)((arg0[0] << 8) | arg0[1]);
}

u32 GbData_ReadU24BE(const u8 *arg0) { return ((u32)arg0[0] << 16) | ((u32)arg0[1] << 8) | arg0[2]; }

/* Writes `arg1` to `arg0` as a big-endian 16-bit value, the byte order of Game Boy Pokemon data. Used by the GbMon_Pack* functions. */
void GbData_WriteU16BE(u8* arg0, s32 arg1) { arg0[0] = (arg1 >> 8) & 0xFF; arg0[1] = arg1 & 0xFF; }

void GbData_WriteU24BE(u8 *arg0, s32 arg1) {
    arg0[0] = (arg1 >> 16) & 0xFF;
    arg0[1] = (arg1 >> 8) & 0xFF;
    arg0[2] = arg1 & 0xFF;
}

/**
 * Decodes one Game Boy text byte with the current language table (D_80097680, selected by
 * GbText_SelectDefaultCharTable). GbText_DecodeCharForMode takes an explicit mode instead.
 * Called by func_8F900284 (//@src/fragments/debug_gb_sram_editor/fragment78_code.c).
 * In pj64 RAM, D_80097680 points to the US table at 0x80097380, which maps 0x80-0xBF to "A".."Z", "():;[]", "a".."z"
 * and 0xF6-0xFF to "0".."9", the pret pokecrystal charmap.
 */
#ifdef VERSION_JP
/* EUC-JP code or ASCII character for each Game Boy character code. */
extern u16 D_jp_80098C60[];

u16 GbText_DecodeChar(u8 arg0) {
    if (arg0 >= 0xF6 && arg0 < 0xFF) {
        return arg0 - 0xC6;
    }
    return D_jp_80098C60[arg0];
}
#else
u8 GbText_DecodeChar(u8 arg0) { extern u8 *D_80097680; return D_80097680[arg0]; }
#endif

#ifndef VERSION_JP
u8 GbText_DecodeCharForMode(u8 value, s32 mode) {
    u8 *table;
    table = D_80097680;
    switch (mode) {
    case 1:
        table = D_80097380;
        break;
    case 2:
    case 3:
        table = D_80097480;
        break;
    case 4:
    case 5:
        table = D_80097580;
        break;
    }
    return table[value];
}
#endif

/* Returns the Game Boy character code whose entry in the current character table D_80097680 equals N64 character `arg0`.
 * //!bug the u8 index never reaches 0x100, so a character missing from the table loops forever (observed in diaulos with the English table and an
 * accented European trainer name). */
#ifdef VERSION_JP
s32 GbText_EncodeChar(u16 arg0) {
    //!bug: the u8 index never reaches 0x100, so a character missing from the table loops forever.
    u8 i;

    for (i = 0; i < 0x100; i++) {
        if (arg0 == D_jp_80098C60[i]) {
            return i;
        }
    }
    return 0;
}
#else
s32 GbText_EncodeChar(u8 arg0) {
    //!bug: the u8 index never reaches 0x100, so a character missing from the table loops forever.
    u8 i;
    for (i = 0; i < 0x100; i++) {
        if (arg0 == D_80097680[i]) {
            return i;
        }
    }
    return 0;
}
#endif

#ifndef VERSION_JP
s32 GbText_EncodeCharForMode(u8 value, s32 mode) {
    u8 *table;
    //!bug: the byte index wraps forever if value is absent from the table.
    u8 i;
    table = D_80097680;
    switch (mode) {
    case 1:
        table = D_80097380;
        break;
    case 2:
    case 3:
        table = D_80097480;
        break;
    case 4:
    case 5:
        table = D_80097580;
        break;
    }
    for (i = 0; i < 0x100; i++) {
        if (value == table[i]) {
            return i;
        }
    }
    return 0;
}
#endif

/**
 * Decodes a Game Boy string (terminated by 0x50) to the N64 character set through the current language table
 * D_80097680, writing a NUL-terminated string. Returns dest.
 * Called by 8 functions: Save_GetEntryTrainerName, Save_GetBoxName, func_80053A50 (+2 more) in //@src/517E0.c;
 * GbText_DecodeTrainerName, GbText_DecodeName, GbText_DecodeName8 in //@src/615D0.c.
 * 0x50 is the "@" string terminator of the pret charmap. In pj64 RAM, D_80097680 points to the US table at 0x80097380,
 * which maps 0x80-0xBF to "A".."Z", "():;[]", "a".."z" and 0xF6-0xFF to "0".."9", the pret pokecrystal charmap.
 */
#ifdef VERSION_JP
s8 *GbText_DecodeString(s8 *arg0, u8 *arg1) {
    s8 *result;
    u8 character;
    s32 code;

    result = arg0;
    while ((character = *arg1) != 0x50) {
        code = character;
        if (code >= 0xF6 && code < 0x100) {
            *arg0++ = code - 0xC6;
        } else {
            code = D_jp_80098C60[character];
            if (code >= 0x100) {
                *arg0++ = (code >> 8) & 0xFF;
                *arg0++ = D_jp_80098C60[*arg1] & 0xFF;
            } else {
                *arg0++ = code & 0xFF;
            }
        }
        arg1++;
    }
    *arg0 = 0;
    return result;
}
#else
s8 *GbText_DecodeString(s8 *arg0, u8 *arg1) {
    s8 *result;
    result = arg0;
    while (*arg1 != 0x50) {
        *arg0++ = D_80097680[*arg1++];
    }
    *arg0 = 0;
    return result;
}
#endif

#ifndef VERSION_JP
/**
 * Same operation as GbText_DecodeString (decode a 0x50-terminated Game Boy string through D_80097680), written with a different loop shape.
 * No caller in code or data found statically.
 */
s8 *func_80060C50(s8 *arg0, u8 *arg1) {
    s8 *result;
    result = arg0;
    while (*arg1 != 0x50) {
        *arg0 = D_80097680[*arg1];
        arg0++;
        arg1++;
    }
    *arg0 = 0;
    return result;
}
#endif

/* Decodes Game Boy text arg1 (terminated by 0x50) into a zero-terminated string at arg0
 * with character mode arg2. Returns arg0. */
#ifdef VERSION_JP
/* The codes 0x1D and 0x25 expand to the character of code 0xC6 or 0xC9 and a space. */
s8 *GbText_Decode(s8 *arg0, u8 *arg1) {
    s8 *result;
    u8 character;
    s32 code;

    result = arg0;
    while ((character = *arg1) != 0x50) {
        code = character;
        if (code >= 0xF6 && code < 0x100) {
            *arg0++ = code - 0xC6;
        } else if (character == 0x1D) {
            *arg0++ = (D_jp_80098C60[0xC6] >> 8) & 0xFF;
            *arg0++ = D_jp_80098C60[0xC6] & 0xFF;
            *arg0++ = (D_jp_80098C60[0x7F] >> 8) & 0xFF;
            *arg0++ = D_jp_80098C60[0x7F] & 0xFF;
        } else if (character == 0x25) {
            *arg0++ = (D_jp_80098C60[0xC9] >> 8) & 0xFF;
            *arg0++ = D_jp_80098C60[0xC9] & 0xFF;
            *arg0++ = (D_jp_80098C60[0x7F] >> 8) & 0xFF;
            *arg0++ = D_jp_80098C60[0x7F] & 0xFF;
        } else {
            code = D_jp_80098C60[character];
            if (code >= 0x100) {
                *arg0++ = (code >> 8) & 0xFF;
                *arg0++ = D_jp_80098C60[*arg1] & 0xFF;
            } else {
                *arg0++ = code & 0xFF;
            }
        }
        arg1++;
    }
    *arg0 = 0;
    return result;
}
#else
s8 *GbText_Decode(s8 *arg0, u8 *arg1, s32 arg2) {
    s8 *result;
    result = arg0;
    while (*arg1 != 0x50) {
        *arg0++ = GbText_DecodeCharForMode(*arg1++, arg2);
    }
    *arg0 = 0;
    return result;
}
#endif

/* Decodes 0x50-terminated Game Boy name `arg1` into `arg0` like GbText_DecodeString, except that a name starting with control character 0x5D
 * (<TRAINER> in the pret charmaps, which the Game Boy games print as "TRAINER") becomes text table 0x41 entry 2 ("TRAINER" in the US build).
 * Inverse of GbText_EncodeTrainerName. Returns `arg0`. */
s8 *GbText_DecodeTrainerName(s8 *arg0, u8 *arg1) {
    if (arg1[0] == 0x5D) {
        HAL_Strcpy(arg0, (s8 *)Text_GetString(0x41, 2));
        return arg0;
    } else {
        return GbText_DecodeString(arg0, arg1);
    }
}

/* Encodes zero-terminated N64 string `arg1` into Game Boy text at `arg0` (GbText_EncodeChar per character) and terminates it with 0x50. Returns `arg0`. */
#ifdef VERSION_JP
u8 *GbText_EncodeString(u8 *arg0, s8 *arg1) {
    u8 *result;
    s32 i;
    s32 character;
    u16 code;

    result = arg0;
    while ((character = *arg1) != 0) {
        if (*(u8 *)arg1 & 0x80) {
            code = (((u8 *)arg1)[0] << 8) | ((u8 *)arg1)[1];
            if (code == 0xA1A1) {
                *arg0++ = 0x7F;
            } else {
                for (i = 0; i < 0x100; i++) {
                    if (code == D_jp_80098C60[i]) {
                        *arg0++ = i;
                        break;
                    }
                }
            }
            arg1 += 2;
        } else {
            arg1++;
            if (character >= '0' && character <= '9') {
                *arg0++ = character + 0xC6;
            } else if (character == '$') {
                *arg0++ = 0xEF;
            } else if (character == '@') {
                *arg0++ = 0xF5;
            } else if (character == '\n') {
                *arg0++ = 0x4E;
            }
        }
    }
    *arg0 = 0x50;
    return result;
}
#else
u8 *GbText_EncodeString(u8 *arg0, s8 *arg1) {
    u8 *result;
    result = arg0;
    while (*arg1 != 0) {
        *arg0++ = GbText_EncodeChar(*arg1++);
    }
    *arg0 = 0x50;
    return result;
}
#endif

/* Encodes zero-terminated string arg1 into Game Boy text at arg0. If it equals text table 0x41 entry 2
 * ("TRAINER" in the US build) it becomes the single control character 0x5D (<TRAINER> in the pret
 * charmaps, which the Game Boy games print as "TRAINER"). Inverse of GbText_DecodeTrainerName. Returns arg0. */
u8 *GbText_EncodeTrainerName(u8 *arg0, s8 *arg1) {
    u8 *result;

    if (HAL_Strcmp(arg1, (s8 *)Text_GetString(0x41, 2)) == 0) {
        result = arg0;
        *arg0++ = 0x5D;
        *arg0 = 0x50;
        return result;
    } else {
        return GbText_EncodeName(arg0, arg1);
    }
}

extern void _bcopy(const void *, void *, s32);
extern void Pokemon_ValidateSpeciesForGbPort(void *, u8);
extern void Pokemon_ValidateMovesForGbPort(void *, u8);
extern void Pokemon_FixLevelAndStats(void *, s32);
/* Decodes a 10-character Game Boy name (not necessarily terminated) from arg1 into arg0. */
void GbText_DecodeName(void *arg0, void *arg1) {
    u8 sp1C[US_JP(11, 6)];
    _bcopy(arg1, sp1C, sizeof(sp1C) - 1);
    sp1C[sizeof(sp1C) - 1] = 0x50;
    GbText_DecodeString(arg0, sp1C);
}

/* Copies a 10-byte Game Boy name field, appends the 0x50 terminator and decodes it with
 * GbText_DecodeTrainerName, which replaces a lone 0x5D byte (the GB <TRAINER> control code) with the text
 * from Text_GetString(0x41, 2). */
void GbText_DecodeTrainerName10(void *arg0, void *arg1) {
    u8 sp1C[US_JP(11, 6)];
    _bcopy(arg1, sp1C, sizeof(sp1C) - 1);
    sp1C[sizeof(sp1C) - 1] = 0x50;
    GbText_DecodeTrainerName(arg0, sp1C);
}

extern char * func_80060F68(char *arg0, char *arg1);
/* Encodes name arg1 into Game Boy text at arg0. Returns arg0. */
u8 *GbText_EncodeName(void *arg0, void *arg1) {
    char sp1C[11];
    return GbText_EncodeString(arg0, (s8 *)func_80060F68(sp1C, arg1));
}

/**
 * Copies an 8-byte Game Boy text field, appends the 0x50 terminator and decodes it with GbText_DecodeString.
 * Called by GbSave_GetBoxName (//@src/585D0.c).
 * pret pokecrystal box names are BOX_NAME_LENGTH 9 bytes, 8 characters plus the terminator.
 */
void GbText_DecodeName8(void *arg0, void *arg1) {
    u8 sp1C[9];
    _bcopy(arg1, sp1C, 8);
    sp1C[8] = 0x50;
    GbText_DecodeString(arg0, sp1C);
}

extern char * func_80060F68(char *arg0, char *arg1);
/* Copies N64 string `arg1` into a 19-byte buffer and encodes it into Game Boy text at `arg0` with GbText_EncodeString.
 * GbSave_WriteGen2BoxName uses it to write a PC box name into a Gold/Silver/Crystal save buffer (9-byte box name entries, //@src/585D0.c). */
void GbText_EncodeBoxName(void *arg0, void *arg1) {
    char sp1C[19];
    GbText_EncodeString(arg0, func_80060F68(sp1C, arg1));
}

extern s8 *HAL_Strcpy(s8 *, s8 *);
#ifdef VERSION_JP
/* Copies string arg1 to arg0. The katakana he, be, pe and ri, which the Game Boy games do not have, become hiragana. */
char *func_80060F68(char *arg0, char *arg1) {
    char *result;
    u16 code;

    result = arg0;
    while (*(s8 *)arg1 != 0) {
        if (*(s8 *)arg1 & 0x80) {
            code = (((u8 *)arg1)[0] << 8) | ((u8 *)arg1)[1];
            if (code == 0xA5EA || (code >= 0xA5D8 && code < 0xA5DB)) {
                *arg0++ = *(s8 *)arg1++ & 0xFE;
            } else {
                *arg0++ = *(s8 *)arg1++;
            }
        }
        *arg0++ = *(s8 *)arg1++;
    }
    *arg0 = 0;
    return result;
}
#else
char *func_80060F68(char *arg0, char *arg1) { return (char *)HAL_Strcpy((s8 *)arg0, (s8 *)arg1); }
#endif

/**
 * Returns 70, the starting friendship GbMon_UnpackGen1Box stores in unk_1C when converting a Game Boy Gen 1 Pokemon
 * (unk_1C is written to offset 0x1B, the friendship byte, by GbMon_PackGen2Box).
 * Called by GbMon_UnpackGen1Box (//@src/615D0.c).
 * Same as pret pokecrystal's Time Capsule conversion (engine/link/link.asm), which gives Gen 1 Pokemon BASE_HAPPINESS,
 * 70.
 */
s32 GbData_GetDefaultFriendship(void) { return 0x46; }

/**
 * Returns 0, the Pokerus byte GbMon_UnpackGen1Box stores in unk_20 when converting a Gen 1 Pokemon (unk_20 is written
 * to offset 0x1C, the Pokerus byte, by GbMon_PackGen2Box).
 * Called by GbMon_UnpackGen1Box (//@src/615D0.c).
 * Same as pret pokecrystal's Time Capsule conversion (engine/link/link.asm), which clears PokerusStatus.
 */
s32 GbData_GetDefaultPokerus(void) { return 0; }

/**
 * Converts the Gen 1 box struct's byte 7 (catch rate) to a held item id by looking it up in the pair table D_80097684
 * (0 stays 0, unlisted values pass through). Used by GbMon_UnpackGen1Box.
 * Called by GbMon_UnpackGen1Box (//@src/615D0.c).
 * D_80097684 in pj64 RAM is exactly pret pokecrystal TimeCapsule_CatchRateItems (data/items/catch_rate_items.asm):
 * 0x19 gives LEFTOVERS, 0x2D BITTER_BERRY, 0x32 GOLD_BERRY, and nine values give BERRY. pret
 * TimeCapsule_ReplaceTeruSama passes unlisted values through the same way.
 */
u8 GbData_ConvertCatchRateToItem(u8 arg0) {
    u8 *entry;
    entry = D_80097684;
    if (arg0 == 0) {
        return 0;
    }
    while (entry[0] != 0) {
        if (arg0 == entry[0]) {
            return entry[1];
        }
        entry += 2;
    }
    return arg0;
}

extern s32 Species_FromInternalIndex(s32);
/* Unpacks a 0x21-byte Gen 1 box Pokemon (big-endian fields) into the working Pokemon record arg0. */
void GbMon_UnpackGen1Box(unk_func_80060FF8 *arg0, u8 *arg1) {
    s32 i;
    u8 *src;
    u8 *dst;
    u8 value;
    arg0->unk_00 = Species_FromInternalIndex(arg1[0]);
    arg0->unk_01 = GbData_ConvertCatchRateToItem(arg1[7]);
    arg0->unk_26 = GbData_ReadU16BE(arg1 + 1);
    arg0->unk_24 = arg1[4];
    arg0->unk_06 = GbData_ReadU16BE(arg1 + 0xC);
    arg0->unk_08 = GbData_ReadU24BE(arg1 + 0xE);
    arg0->unk_0C = GbData_ReadU16BE(arg1 + 0x11);
    arg0->unk_0E = GbData_ReadU16BE(arg1 + 0x13);
    arg0->unk_10 = GbData_ReadU16BE(arg1 + 0x15);
    arg0->unk_12 = GbData_ReadU16BE(arg1 + 0x17);
    arg0->unk_14 = GbData_ReadU16BE(arg1 + 0x19);
    arg0->unk_16 = GbData_ReadU16BE(arg1 + 0x1B);
    for (i = 0; i < 4; i++) {
        if (arg1[i + 8] == 0) {
            break;
        }
        arg0->unk_02[i] = arg1[i + 8];
        arg0->unk_18[i] = arg1[i + 0x1D];
    }
    for (; i < 4; i++) {
        arg0->unk_02[i] = 0;
        arg0->unk_18[i] = 0;
    }
    arg0->unk_1C = GbData_GetDefaultFriendship();
    arg0->unk_20 = GbData_GetDefaultPokerus();
    arg0->unk_21 = 0;
    arg0->unk_22 = 0;
}

extern s32 GbData_ValidateSpeciesId(s32);
/* Unpacks a 0x20-byte Gen 2 box Pokemon (big-endian fields) into the working Pokemon record arg0. */
void GbMon_UnpackGen2Box(unk_func_80060FF8 *arg0, u8 *arg1) {
    s32 i;
    u8 *src;
    u8 *dst;
    u8 value;
    arg0->unk_00 = GbData_ValidateSpeciesId(arg1[0]);
    arg0->unk_01 = arg1[1];
    arg0->unk_24 = 0;
    arg0->unk_06 = GbData_ReadU16BE(arg1 + 6);
    arg0->unk_08 = GbData_ReadU24BE(arg1 + 8);
    arg0->unk_0C = GbData_ReadU16BE(arg1 + 0xB);
    arg0->unk_0E = GbData_ReadU16BE(arg1 + 0xD);
    arg0->unk_10 = GbData_ReadU16BE(arg1 + 0xF);
    arg0->unk_12 = GbData_ReadU16BE(arg1 + 0x11);
    arg0->unk_14 = GbData_ReadU16BE(arg1 + 0x13);
    arg0->unk_16 = GbData_ReadU16BE(arg1 + 0x15);
    for (i = 0; i < 4; i++) {
        if (arg1[i + 2] == 0) {
            break;
        }
        arg0->unk_02[i] = arg1[i + 2];
        arg0->unk_18[i] = arg1[i + 0x17];
    }
    for (; i < 4; i++) {
        arg0->unk_02[i] = 0;
        arg0->unk_18[i] = 0;
    }
    arg0->unk_1C = arg1[0x1B];
    arg0->unk_1D = arg1[0x1F];
    arg0->unk_20 = arg1[0x1C];
    arg0->unk_21 = arg1[0x1D];
    arg0->unk_22 = arg1[0x1E];
}

/**
 * Unpacks a 0x3C-byte save Pokemon record (Game Boy box struct fields plus nickname at 0x24 and OT name at 0x30) into
 * the in-memory Pokemon: copies the first 0x24 bytes and the raw OT name (to +0x4C), and decodes the nickname to +0x34
 * and OT name to +0x40.
 * Inverse of Pokemon_PackSaveRecord (via func_80051864).
 * Called by func_80051830 (//@src/517E0.c).
 * Reached from Deck_ReadSaveEntry through func_80051830. Not seen at runtime itself.
 */
void Pokemon_UnpackSaveRecord(u8 *arg0, u8 *arg1) {
    _bcopy(arg1, arg0, 0x24);
    _bcopy(arg1 + 0x30, arg0 + 0x4C, US_JP(0xB, 6));
    GbText_DecodeTrainerName10(arg0 + 0x34, arg1 + 0x24);
    GbText_DecodeTrainerName10(arg0 + 0x40, arg1 + 0x30);
    arg0[0x24] = 0;
}

extern u32 Pokemon_CalculateStat(s32, s32, u16, u16, u16);
/* Unpacks a 0x2C-byte Gen 1 party Pokemon: the box fields plus level, HP and stats; Special Defense
 * is recalculated because Gen 1 has a single Special stat. */
void GbMon_UnpackGen1Party(unk_func_80060FF8 *arg0, u8 *arg1) {
    GbMon_UnpackGen1Box(arg0, arg1);
    arg0->unk_1D = arg1[0x21];
    arg0->unk_28 = GbData_ReadU16BE(arg1 + 0x22);
    arg0->unk_26 = GbData_ReadU16BE(arg1 + 1);
    arg0->unk_2A = GbData_ReadU16BE(arg1 + 0x24);
    arg0->unk_2C = GbData_ReadU16BE(arg1 + 0x26);
    arg0->unk_2E = GbData_ReadU16BE(arg1 + 0x28);
    arg0->unk_30 = Pokemon_CalculateStat(4, arg0->unk_00, arg0->unk_14, arg0->unk_1D, arg0->unk_16);
    arg0->unk_32 = Pokemon_CalculateStat(5, arg0->unk_00, arg0->unk_14, arg0->unk_1D, arg0->unk_16);
}

/* Unpacks a 0x30-byte Gen 2 party Pokemon: the box fields plus status, HP and stats. */
void GbMon_UnpackGen2Party(unk_func_80060FF8 *arg0, u8 *arg1) {
    GbMon_UnpackGen2Box(arg0, arg1);
    arg0->unk_24 = arg1[0x20];
    arg0->unk_28 = GbData_ReadU16BE(arg1 + 0x24);
    arg0->unk_26 = GbData_ReadU16BE(arg1 + 0x22);
    arg0->unk_2A = GbData_ReadU16BE(arg1 + 0x26);
    arg0->unk_2C = GbData_ReadU16BE(arg1 + 0x28);
    arg0->unk_2E = GbData_ReadU16BE(arg1 + 0x2A);
    arg0->unk_30 = GbData_ReadU16BE(arg1 + 0x2C);
    arg0->unk_32 = GbData_ReadU16BE(arg1 + 0x2E);
}

extern s32 Species_ToInternalIndex(s32);
/* Packs working Pokemon record arg1 into a 0x21-byte Gen 1 box Pokemon, converting the species to
 * its Gen 1 internal index. */
void GbMon_PackGen1Box(u8 *arg0, unk_func_80060FF8 *arg1) {
    arg0[0] = Species_ToInternalIndex(arg1->unk_00);
    GbData_WriteU16BE(arg0 + 1, arg1->unk_26);
    arg0[3] = arg1->unk_1D;
    arg0[4] = arg1->unk_24;
    arg0[5] = Pokemon_GetType1(arg1->unk_00);
    arg0[6] = Pokemon_GetType2(arg1->unk_00);
    arg0[7] = arg1->unk_01;
    GbData_WriteU16BE(arg0 + 0xC, arg1->unk_06);
    GbData_WriteU24BE(arg0 + 0xE, arg1->unk_08);
    GbData_WriteU16BE(arg0 + 0x11, arg1->unk_0C);
    GbData_WriteU16BE(arg0 + 0x13, arg1->unk_0E);
    GbData_WriteU16BE(arg0 + 0x15, arg1->unk_10);
    GbData_WriteU16BE(arg0 + 0x17, arg1->unk_12);
    GbData_WriteU16BE(arg0 + 0x19, arg1->unk_14);
    GbData_WriteU16BE(arg0 + 0x1B, arg1->unk_16);
    memcpy(arg0 + 8, arg1->unk_02, 4);
    memcpy(arg0 + 0x1D, arg1->unk_18, 4);
}

/* Packs working Pokemon record arg1 into a 0x20-byte Gen 2 box Pokemon. */
void GbMon_PackGen2Box(u8 *arg0, unk_func_80060FF8 *arg1) {
    arg0[0] = arg1->unk_00;
    arg0[1] = arg1->unk_01;
    GbData_WriteU16BE(arg0 + 6, arg1->unk_06);
    GbData_WriteU24BE(arg0 + 8, arg1->unk_08);
    GbData_WriteU16BE(arg0 + 0xB, arg1->unk_0C);
    GbData_WriteU16BE(arg0 + 0xD, arg1->unk_0E);
    GbData_WriteU16BE(arg0 + 0xF, arg1->unk_10);
    GbData_WriteU16BE(arg0 + 0x11, arg1->unk_12);
    GbData_WriteU16BE(arg0 + 0x13, arg1->unk_14);
    GbData_WriteU16BE(arg0 + 0x15, arg1->unk_16);
    arg0[0x1B] = arg1->unk_1C;
    arg0[0x1C] = arg1->unk_20;
    arg0[0x1D] = arg1->unk_21;
    arg0[0x1E] = arg1->unk_22;
    arg0[0x1F] = arg1->unk_1D;
    memcpy(arg0 + 2, arg1->unk_02, 4);
    memcpy(arg0 + 0x17, arg1->unk_18, 4);
}

/**
 * Packs an in-memory Pokemon into a 0x3C-byte save record: copies the first 0x24 bytes and the raw OT name (from
 * +0x4C), and encodes the nickname at +0x34 to Game Boy text with GbText_EncodeName. Inverse of
 * Pokemon_UnpackSaveRecord.
 * Called by func_80051864 (//@src/517E0.c), whose argument order is swapped.
 * Seen at runtime called from func_80051864 on the save write path.
 */
void Pokemon_PackSaveRecord(void *arg0, void *arg1) {
    _bcopy(arg1, arg0, 0x24);
    _bcopy((u8 *)arg1 + 0x4C, (u8 *)arg0 + 0x30, US_JP(0xB, 6));
    GbText_EncodeName((u8 *)arg0 + 0x24, (u8 *)arg1 + 0x34);
}

/* Packs working Pokemon record arg1 into a 0x2C-byte Gen 1 party Pokemon; the Special stat
 * written at +0x2A is recalculated. */
void GbMon_PackGen1Party(u8 *arg0, unk_func_80060FF8 *arg1) {
    GbMon_PackGen1Box(arg0, arg1);
    arg0[0x21] = arg1->unk_1D;
    GbData_WriteU16BE(arg0 + 0x22, arg1->unk_28);
    GbData_WriteU16BE(arg0 + 0x24, arg1->unk_2A);
    GbData_WriteU16BE(arg0 + 0x26, arg1->unk_2C);
    GbData_WriteU16BE(arg0 + 0x28, arg1->unk_2E);
    GbData_WriteU16BE(arg0 + 0x2A, Pokemon_CalculateStat(6, arg1->unk_00, arg1->unk_14, arg1->unk_1D, arg1->unk_16));
}

/**
 * Writes an in-memory Pokemon as a Game Boy Gen 2 party struct (0x30 bytes): the 0x20-byte box fields via
 * GbMon_PackGen2Box, status at 0x20, then current HP at 0x22 (0 when unk_1E bit 0 is set) and max HP, Attack, Defense,
 * Speed, Sp. Atk and Sp. Def at 0x24-0x2E. Reverse of GbMon_UnpackGen2Party.
 * Called by GbSave_WriteGsPartyPokemon (//@src/585D0.c), GbSave_WriteCrystalPartyPokemon (//@src/585D0.c).
 * Same layout as pret pokecrystal party_struct (macros/ram.asm): status at 0x20, HP at 0x22, then max HP and the five
 * stats.
 */
void GbData_WriteGen2PartyMon(u8 *arg0, unk_func_80060FF8 *arg1) {
    GbMon_PackGen2Box(arg0, arg1);
    arg0[0x20] = arg1->unk_24;
    if (arg1->unk_1E & 1) {
        arg1->unk_26 = 0;
    }
    GbData_WriteU16BE(arg0 + 0x22, arg1->unk_26);
    GbData_WriteU16BE(arg0 + 0x24, arg1->unk_28);
    GbData_WriteU16BE(arg0 + 0x26, arg1->unk_2A);
    GbData_WriteU16BE(arg0 + 0x28, arg1->unk_2C);
    GbData_WriteU16BE(arg0 + 0x2A, arg1->unk_2E);
    GbData_WriteU16BE(arg0 + 0x2C, arg1->unk_30);
    GbData_WriteU16BE(arg0 + 0x2E, arg1->unk_32);
}

u16 StatExpSqrt(u16 arg0) { u16 i; for (i = 1; i < 255; i++) { if ((i * i) >= arg0) break; } return i; }

u16 Pokemon_GetDVForStat(s32 stat, u16 dvs) {
    //!bug: stat values outside 0..6 leave result uninitialized.
    u16 result;
    switch (stat) {
    case 0:
        result = ((dvs & 0x1000) >> 9) | ((dvs & 0x100) >> 6) | ((dvs & 0x10) >> 3) | (dvs & 1);
        break;
    case 1:
        result = (dvs >> 12) & 0xF;
        break;
    case 2:
        result = (dvs >> 8) & 0xF;
        break;
    case 3:
        result = (dvs >> 4) & 0xF;
        break;
    case 4:
    case 5:
    case 6:
        result = dvs & 0xF;
        break;
    }
    return result;
}

extern u8 func_80063838(u8, u8);
u32 Pokemon_CalculateStat(s32 stat, s32 species, u16 stat_exp, u16 level, u16 dvs) {
    u16 result;
    u16 base;
    u16 dv;
    s32 effort;
    base = func_80063838((u8)species, (u8)stat);
    dv = Pokemon_GetDVForStat(stat, dvs);
    effort = StatExpSqrt(stat_exp);
    if (stat == 0) {
        result = (((effort / 4) + (base + dv) * 2) * level) / 100;
        result += level + 10;
    } else {
        result = ((((effort / 4) + (base + dv) * 2) * level) / 100) + 5;
    }
    if (result >= 1000) {
        result = 999;
    }
    return result;
}

u16 Pokemon_ClampCurrentStat(s32 stat, s32 species, u16 stat_exp, u16 level, u16 dvs, u16 current) {
    struct {
        u16 minimum;
        s32 maximum;
    } limits;

    func_80063838((u8)species, (u8)stat);
    Pokemon_GetDVForStat(stat, dvs);
    limits.minimum = Pokemon_CalculateStat(stat, species, 0, level, dvs);
    limits.maximum = Pokemon_CalculateStat(stat, species, stat_exp, level, dvs);
    if (limits.maximum < current) {
        current = limits.maximum;
    }
    if (current < limits.minimum) {
        current = limits.minimum;
    }
    return current;
}

extern u16 Pokemon_LevelFromExp(s32, s32);
/* Sets the level from the experience points, then recalculates HP and the five other stats. */
void Pokemon_RecalcStats(unk_func_80060FF8 *arg0) {
    arg0->unk_1D = Pokemon_LevelFromExp(arg0->unk_00, (s32)arg0->unk_08);
    arg0->unk_28 = Pokemon_CalculateStat(0, (s32)arg0->unk_00, (s32)arg0->unk_0C, arg0->unk_1D, (s32)arg0->unk_16);
    arg0->unk_2A = Pokemon_CalculateStat(1, (s32)arg0->unk_00, (s32)arg0->unk_0E, (s32)arg0->unk_1D, (s32)arg0->unk_16);
    arg0->unk_2C = Pokemon_CalculateStat(2, (s32)arg0->unk_00, (s32)arg0->unk_10, (s32)arg0->unk_1D, (s32)arg0->unk_16);
    arg0->unk_2E = Pokemon_CalculateStat(3, (s32)arg0->unk_00, (s32)arg0->unk_12, (s32)arg0->unk_1D, (s32)arg0->unk_16);
    arg0->unk_30 = Pokemon_CalculateStat(4, (s32)arg0->unk_00, (s32)arg0->unk_14, (s32)arg0->unk_1D, (s32)arg0->unk_16);
    arg0->unk_32 = Pokemon_CalculateStat(5, (s32)arg0->unk_00, (s32)arg0->unk_14, (s32)arg0->unk_1D, (s32)arg0->unk_16);
}

u16 Pokemon_StatExpForTarget(s32 stat, s32 species, u16 target, u16 level, u16 dvs) {
    s32 i;
    s32 value;
    for (i = 1; i < 0xFFFF; i += 2) {
        value = Pokemon_CalculateStat(stat, species, (u16)(i + 2), level, dvs);
        if (target < value) {
            break;
        }
    }
    return i;
}

/* Returns the experience needed for level arg1 with species arg0's growth rate (medium fast, the
 * three cubic curves, fast, slow). */
s32 Pokemon_ExpForLevel(s32 arg0, u16 arg1) {
    s32 sp1C;
    u8 temp_v0;
    temp_v0 = Pokemon_GetGrowthRate(arg0 & 0xFF);
    switch (temp_v0) {
    case 0: sp1C = arg1 * arg1 * arg1; break;
    case 1: sp1C = (((s32)(arg1 * arg1 * arg1 * 3) / 4) + (arg1 * 0xA * arg1)) - 0x1E; break;
    case 2: sp1C = (((s32)(arg1 * arg1 * arg1 * 3) / 4) + (arg1 * 0x14 * arg1)) - 0x46; break;
    case 3: sp1C = ((((s32)(arg1 * arg1 * arg1 * 6) / 5) - (arg1 * 0xF * arg1)) + (arg1 * 0x64)) - 0x8C; break;
    case 4: sp1C = (s32)(arg1 * arg1 * arg1 * 4) / 5; break;
    case 5: sp1C = (s32)(arg1 * arg1 * arg1 * 5) / 4; break;
    }
    return sp1C;
}

u32 Pokemon_LevelFromExpWithHint(s32 species, u32 experience, u8 level) {
    u8 lower = 2;
    u8 upper = 101;
    u32 current_exp;
    u32 next_exp;
    if (level < 2) {
        level = 2;
    }
    if (level > 100) {
        level = 100;
    }
    while (1) {
        current_exp = Pokemon_ExpForLevel(species, level);
        next_exp = Pokemon_ExpForLevel(species, level + 1);
        if (experience < current_exp) {
            upper = level;
            level = (level + lower) / 2;
            if (level < 3) {
                level = 2;
                break;
            }
        } else if (next_exp < experience) {
            lower = level;
            level = (upper + level) / 2;
            if (level >= 100) {
                level = 100;
                break;
            }
        } else {
            if (experience == next_exp) {
                level++;
                if (level > 100) {
                    level = 100;
                }
            }
            break;
        }
    }
    return level;
}

u16 Pokemon_LevelFromExp(s32 species, s32 experience) {
    s32 i;
    for (i = 2; i < 100; i++) {
        if ((u32)experience < (u32)Pokemon_ExpForLevel(species, (u16)(i + 1))) {
            break;
        }
    }
    return i;
}

/* Restores HP to the maximum, clears the status condition and refills each move's PP. */
void Pokemon_HealFully(unk_func_80060FF8 *arg0) {
    s32 i;
    u8 *p;

    arg0->unk_26 = arg0->unk_28;
    arg0->unk_24 = 0;
    p = arg0;
    i = 0;
    do {
        if (p[2] != 0) {
            p[0x18] = Move_GetMaxPp(p[2], p[0x18]);
        }
        i++;
        p++;
    } while (i != 4);
}

extern s32 _bcmp(const void *, const void *, s32); s32 GbSave_PlayerIdentityMatches(const void *a, const void *b) { return _bcmp(a, b, 0xD) == 0; }

extern u8 D_800976A0[]; u8 func_80061FD0(s32 index) { return D_800976A0[index]; }

s32 Species_ToInternalIndex(s32 index) { if (index <= 0 || index >= 0x98) return 0; return D_800976D7[index]; }

/**
 * Converts a Gen 1 internal species index (1..0xBE) to the species id through table D_8009776F; anything else gives
 * 0xFC. Inverse of Species_ToInternalIndex.
 * Called by GbSave_MarkSpeciesInBitmap (//@src/585D0.c), GbMon_UnpackGen1Box (//@src/615D0.c).
 * D_8009776F in pj64 RAM equals pret pokecrystal Pokered_MonIndices (data/pokemon/gen1_order.asm) for all 151 Gen 1
 * species; the 39 unused (MissingNo) indices give 152.
 */
s32 Species_FromInternalIndex(s32 index) { if (index <= 0 || index >= 0xBF) return 0xFC; return D_8009776F[index]; }

/**
 * Returns the species id unchanged if it is 1..0xFB, otherwise 0xFC (invalid). Used by GbMon_UnpackGen2Box when
 * reading Gen 2 box structs.
 * Called by GbMon_UnpackGen2Box (//@src/615D0.c).
 */
s32 GbData_ValidateSpeciesId(s32 value) { if (value > 0 && value < 0xFC) return value; return 0xFC; }

/* Opens a Stadium save deck (types 0x10-0x1F): clears it in mode 1, then reads its entry count,
 * capacity and record size; mode 2 appends after the existing entries. */
void Deck_InitializeSaveBackend(S1_DeckHandle *arg0) {
    S1_DeckHandle *s0;
    s0 = arg0;
    if (s0->mode == 1) {
        s0->dirty = s0->dirty | 1;
        Save_SetRecordEntryCount(s0->deckType, s0->slot, 0);
    }
    s0->count = Save_GetRecordEntrySize(s0->deckType);
    s0->capacity = Save_GetRecordCapacity(s0->deckType);
    s0->recordSize = Save_GetRecordEntryCount(s0->deckType, s0->slot);
    if (s0->mode == 2) {
        s0->cursor = s0->recordSize;
    } else {
        s0->cursor = 0;
    }
}

extern s32 func_8005CBA0(s32);
extern s32 func_8005CAA4(s32);
extern s32 GbSave_GetRecordCount(s32, s32, s32);
/* Opens a Game Boy save deck (types 0x20-0x2F) on the handle's port: clears it in mode 1 and marks
 * it dirty unless read-only, then reads its counts; mode 2 appends after the existing entries. */
void Deck_InitializeBoxBackend(S1_DeckHandle *arg0) {
    S1_DeckHandle *s0;
    s0 = arg0;
    if (s0->mode == 1) {
        GbSave_TruncateRecordCount(s0->deckType, s0->port, s0->slot, 0);
    }
    if (s0->mode != 0) {
        s0->dirty = s0->dirty | 1;
    }
    s0->count = func_8005CBA0(s0->deckType);
    s0->capacity = func_8005CAA4(s0->deckType);
    s0->recordSize = GbSave_GetRecordCount(s0->deckType, s0->port, s0->slot);
    if (s0->mode == 2) {
        s0->cursor = s0->recordSize;
    } else {
        s0->cursor = 0;
    }
}

extern void *Util_Malloc(s32);
/* Allocates a 12-byte deck handle for deck type arg0 on port arg1, slot arg2 and mode arg3
 * (0 read, 1 overwrite, 2 append) and initializes the backend for the type. Returns NULL on failure. */
u8 *Deck_Open(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_v1;
    u8 *temp_v0;
    u8 *var_s0;
    var_s0 = NULL;
    if ((arg1 >= 0) && (arg1 < 4)) {
        temp_v0 = Util_Malloc(0xC);
        var_s0 = temp_v0;
        if (temp_v0 != NULL) {
            temp_v0[0] = arg3;
            temp_v0[1] = arg0;
            temp_v0[2] = arg1;
            temp_v0[3] = arg2;
            temp_v1 = arg0 & 0xF0;
            temp_v0[4] = 0;
            switch (temp_v1) {
            case 16:
                Deck_InitializeSaveBackend(var_s0);
                break;
            case 32:
                Deck_InitializeBoxBackend(var_s0);
                break;
            }
        }
    }
    return var_s0;
}

S1_DeckHandle* Deck_OpenAndSetName(s32 arg0, s32 arg1, s32 arg2, s32 arg3, char* arg4, u16 arg5) {
    S1_DeckHandle* sp24;
    S1_DeckHandle* temp_v0;
    S1_DeckHandle* var_v1;

    sp24 = Deck_Open(arg0, arg1, arg2, 1);
    if ((sp24 != NULL) && (arg0 & 0xF0)) {
        Save_SetEntryTrainerInfo(arg0, arg2, arg3, arg4, arg5);
    }
    return sp24;
}

extern void Save_InvalidateTypedRecord(s32, s32); extern void Util_Free(void *);
/* Frees deck handle `arg0`. When the handle is a typed Stadium save record (flag 0x10) that was written through it (dirty bit 1), first calls
 * Save_InvalidateTypedRecord, which (if the record itself is dirty) writes the invalid footer "XXXX" with an inverted checksum and marks its save bank dirty.
 * The written data stay in RAM. Deck_Close is the same with Save_CommitTypedRecord. Returns 1 when it invalidated.
 * The Lab fragments close their record handles with it (//@src/fragments/lab_common_support/fragment39_1DA9F0.c). */
s32 Deck_CloseAndInvalidate(u8 *arg0) { s32 result = 0; if ((arg0[1] & 0x10) && (arg0[4] & 1)) { Save_InvalidateTypedRecord(arg0[1], arg0[3]); result = 1; } Util_Free(arg0); return result; }

extern s32 Save_CommitTypedRecord(s32, s32);
extern void Util_Free(void *);
/* Commits a dirty Stadium save deck and frees the handle. Returns 1 if it committed. */
s32 Deck_Close(u8 *arg0) { s32 result = 0; if ((arg0[1] & 0x10) && (arg0[4] & 1)) { Save_CommitTypedRecord(arg0[1], arg0[3]); result = 1; } Util_Free(arg0); return result; }

/**
 * Sets the deck cursor to the given offset if it is within the record size (S1_DeckHandle fields recordSize and
 * cursor); returns 1 on success. Named Deck_SetCursor in the Stadium 1 decomp.
 * Called by func_8130785C (//@src/fragments/team_entry/fragment14_FF070.c), func_87F0F234
 * (//@src/fragments/minigame_shared_library/fragment64_3312D0.c).
 * Stadium 2 use: team_entry's func_8130785C calls it with an entry index and then Deck_ReadEntries, which reads the
 * entry at the cursor, so the cursor is the next entry index rather than a byte offset.
 */
s32 Deck_SetCursor(S1_DeckHandle *arg0, s32 arg1) { s32 result = 0; if (arg0->recordSize >= arg1) { arg0->cursor = arg1; result = 1; } return result; }

extern s32 Deck_ReadSaveEntry(s32, s32, s32, u8 *);
extern s32 func_8005D698(s32, s32, s32, s32, u8 *);
s32 Deck_ReadEntries(u8 *buffer, s32 remaining, S1_DeckHandle *handle) {
    s32 cursor;
    s32 success;
    s32 transferred = 0;
    while (remaining-- > 0 && ((cursor = handle->cursor) < handle->recordSize)) {
        success = 0;
        switch (handle->deckType & 0xF0) {
        case 0x10:
            success = Deck_ReadSaveEntry(handle->deckType, handle->slot, cursor, buffer);
            break;
        case 0x20:
            success = func_8005D698(handle->deckType, handle->port, handle->slot, cursor, buffer);
            break;
        }
        if (success == 0) {
            break;
        }
        handle->cursor++;
        transferred++;
        buffer += handle->count;
    }
    return transferred;
}

extern s32 Save_WriteRecordEntry(s32, s32, s32, u8 *);
extern s32 func_8005D778(s32, s32, s32, s32, u8 *);
extern s32 GbSave_GetRecordCount(s32, s32, s32);
s32 Deck_WriteEntries(u8 *buffer, s32 remaining, S1_DeckHandle *handle) {
    s32 cursor;
    s32 success;
    s32 transferred = 0;
    while (remaining-- > 0 && ((cursor = handle->cursor) < handle->capacity)) {
        success = 0;
        switch (handle->deckType & 0xF0) {
        case 0x10:
            success = Save_WriteRecordEntry(handle->deckType, handle->slot, cursor, buffer);
            handle->recordSize = Save_GetRecordEntryCount(handle->deckType, handle->slot);
            break;
        case 0x20:
            success = func_8005D778(handle->deckType, handle->port, handle->slot, cursor, buffer);
            handle->recordSize = GbSave_GetRecordCount(handle->deckType, handle->port, handle->slot);
            break;
        }
        if (success == 0) {
            break;
        }
        handle->cursor++;
        transferred++;
        buffer += handle->count;
        handle->dirty |= 1;
    }
    return transferred;
}

/* Copies the name of species `arg1` (text table 0, via Species_GetName) into `arg0` and returns `arg0`.
 * The nickname hue functions compare it with the nickname; the battle engine and minigames use it for default names. Stadium 1 twin: Text_CopySpeciesName. */
s32 Text_CopySpeciesName(s32 arg0, s32 arg1) {
    extern char *func_80060F68(char *, char *);
    func_80060F68(arg0, Species_GetName(arg1));
    return arg0;
}

extern void _bcopy(const void *, void *, s32);
#ifdef VERSION_JP
void GbMail_ImportRecord(u8 *dest, u8 *src) {
    _bcopy(src, dest + 0x44, 33);
    dest[0x65] = 0x50;
    if (GbText_IsValid(dest + 0x44)) {
        GbText_Decode((s8 *)dest, dest + 0x44);
    } else {
        HAL_Strcpy((s8 *)dest, (s8 *)Text_GetString(0x41, 5));
    }
    GbText_DecodeName(dest + 0x66, src + 0x21);
    ((unk_func_8006276C_arg1 *)dest)->unk_72 = GbData_ReadU16BE(((unk_func_8006276C_arg0 *)src)->unk_2B);
    ((unk_func_8006276C_arg1 *)dest)->unk_74 = ((unk_func_8006276C_arg0 *)src)->unk_2D;
    if (((unk_func_8006276C_arg1 *)dest)->unk_74 == 0 || ((unk_func_8006276C_arg1 *)dest)->unk_74 >= 252) {
        ((unk_func_8006276C_arg1 *)dest)->unk_74 = 132;
    }
    ((unk_func_8006276C_arg1 *)dest)->unk_75 = ((unk_func_8006276C_arg0 *)src)->unk_2E;
    if (!Item_IsMail(((unk_func_8006276C_arg1 *)dest)->unk_75)) {
        ((unk_func_8006276C_arg1 *)dest)->unk_75 = 186;
    }
}
#else
void GbMail_ImportRecord(u8 *dest, u8 *src) {
    s32 language = 1;
    _bcopy(src, dest + 0x44, 33);
    dest[0x65] = 0x50;
    _bcopy(src + 0x29, dest + 0x42, 2);
    if (src[0x29] == 0x84) {
        switch (src[0x2A]) {
        case 0x85:
            language = 2;
            break;
        case 0x86:
            language = 3;
            break;
        case 0x88:
            language = 4;
            break;
        case 0x92:
            language = 5;
            break;
        }
    }
    if (GbText_IsValid((s32)(dest + 0x44))) {
        GbText_Decode((s8 *)dest, dest + 0x44, language);
    } else {
        HAL_Strcpy((s8 *)dest, (s8 *)Text_GetString(0x41, 5));
    }
    GbText_DecodeName(dest + 0x66, src + 0x21);
    ((unk_func_8006276C_arg1 *)dest)->unk_72 = GbData_ReadU16BE(src + 0x2B);
    ((unk_func_8006276C_arg1 *)dest)->unk_74 = ((unk_func_8006276C_arg0 *)src)->unk_2D;
    if (((unk_func_8006276C_arg1 *)dest)->unk_74 == 0 || ((unk_func_8006276C_arg1 *)dest)->unk_74 >= 252) {
        ((unk_func_8006276C_arg1 *)dest)->unk_74 = 132;
    }
    ((unk_func_8006276C_arg1 *)dest)->unk_75 = ((unk_func_8006276C_arg0 *)src)->unk_2E;
    if (!Item_IsMail(((unk_func_8006276C_arg1 *)dest)->unk_75)) {
        ((unk_func_8006276C_arg1 *)dest)->unk_75 = 186;
    }
}
#endif

/**
 * Writes a mail record (0x2F bytes in the Game Boy save: message 0x21, author name 8 at 0x21, 2-byte nationality code at 0x29, author id at 0x2B, species at 0x2D, mail type at 0x2E) from the in-memory form; inverse of GbMail_ImportRecord.
 * Called by GbSave_WriteMailboxMail (//@src/585D0.c), GbSave_WritePartyMail (//@src/585D0.c).
 * Same layout as pret pokecrystal mailmsg (macros/ram.asm).
 */
#ifdef VERSION_JP
void GbMail_ExportRecord(s32 arg0, s32 arg1) {
    u8 name[8];

    GbText_EncodeName(name, ((unk_func_8006276C_arg1 *)arg1)->unk_66);
    _bcopy(((unk_func_8006276C_arg1 *)arg1)->unk_44, (void *) arg0, 0x21);
    _bcopy(name, ((unk_func_8006276C_arg0 *)arg0)->unk_21, 5);
    GbData_WriteU16BE(((unk_func_8006276C_arg0 *)arg0)->unk_2B, (s32) ((unk_func_8006276C_arg1 *)arg1)->unk_72);
    ((unk_func_8006276C_arg0 *)arg0)->unk_2D = ((unk_func_8006276C_arg1 *)arg1)->unk_74;
    ((unk_func_8006276C_arg0 *)arg0)->unk_2E = ((unk_func_8006276C_arg1 *)arg1)->unk_75;
}
#else
void GbMail_ExportRecord(s32 arg0, s32 arg1) {
    s32 pad_frame[2];
    s32 sp24;

    GbText_EncodeName(&sp24, ((unk_func_8006276C_arg1 *)arg1)->unk_66);
    _bcopy(((unk_func_8006276C_arg1 *)arg1)->unk_44, (void *) arg0, 0x21);
    _bcopy(&sp24, ((unk_func_8006276C_arg0 *)arg0)->unk_21, 8);
    _bcopy(((unk_func_8006276C_arg1 *)arg1)->unk_42, &((unk_func_8006276C_arg0 *)arg0)->unk_29, 2);
    GbData_WriteU16BE(((unk_func_8006276C_arg0 *)arg0)->unk_2B, (s32) ((unk_func_8006276C_arg1 *)arg1)->unk_72);
    ((unk_func_8006276C_arg0 *)arg0)->unk_2D = ((unk_func_8006276C_arg1 *)arg1)->unk_74;
    ((unk_func_8006276C_arg0 *)arg0)->unk_2E = ((unk_func_8006276C_arg1 *)arg1)->unk_75;
}
#endif

/**
 * Empty function.
 * No caller in code or data found statically.
 */
#ifdef VERSION_JP
/* Unpacks the Game Boy party record arg1 (trainer ID at 0x6, Gen 2 party Pokemon from 0x50) into the team arg0. */
void func_800627F0(GbTeam *arg0, u8 *arg1) {
    s32 i;

    arg0->trainerId = GbData_ReadU16BE(arg1 + 6);
    for (i = 0; i < 6; i++) {
        if (arg1[0x50 + i * 0x30] == 0) {
            break;
        }
        GbMon_UnpackGen2Party((unk_func_80060FF8 *)arg0->pokemon[i], arg1 + 0x50 + i * 0x30);
    }
}
#else
void func_800627F0(s32 arg0, s32 arg1) {}
#endif

/**
 * Empty function.
 * No caller in code or data found statically.
 */
#ifdef VERSION_JP
/* Packs the team arg1 into the Game Boy party record arg0: trainer name, trainer ID, the names and trainer names of
 * the Pokemon and the Gen 2 party Pokemon. */
void func_800627FC(u8 *arg0, GbTeam *arg1) {
    s32 i;

    GbText_EncodeName(arg0, arg1);
    GbData_WriteU16BE(arg0 + 6, arg1->trainerId);
    for (i = 0; i < 6; i++) {
        GbData_WriteGen2PartyMon(arg0 + 0x50 + i * 0x30, (unk_func_80060FF8 *)arg1->pokemon[i]);
        GbText_EncodeName(arg0 + 8 + i * 6, arg1->pokemon[i] + 0x34);
        GbText_EncodeName(arg0 + 0x2C + i * 6, arg1->pokemon[i] + 0x40);
    }
}
#else
void func_800627FC(s32 arg0, s32 arg1) {}
#endif

extern s32 GbSave_IsGen1Cartridge(s32);
void Pokemon_ValidateSpeciesForGbPort(void *record, u8 port) {
    u8 *mon = record;
    s32 limit;
    s32 species;
    s32 i;
    if (GbSave_IsGen1Cartridge(port)) {
        limit = 151;
    } else {
        limit = 251;
    }
    species = mon[0];
    if (species <= 0 || limit < species) {
        mon[0] = 132;
        for (i = 0; i < 4; i++) {
            mon[2 + i] = 0;
            mon[0x18 + i] = 0;
        }
    }
}

void Pokemon_ValidateMovesForGbPort(void *record, u8 port) {
    u8 *mon = record;
    u8 *p;
    s32 i;
    s32 limit;
    u8 old_pp;
    u8 max_pp;
    if (GbSave_IsGen1Cartridge(port)) {
        limit = 165;
    } else {
        limit = 251;
    }
    i = 0;
    p = mon;
    for (; i < 4; i++, p++) {
        if (p[2] == 0 || limit < p[2]) {
            break;
        }
        old_pp = p[0x18];
        max_pp = Move_GetMaxPp(p[2], old_pp);
        if ((max_pp & 0x3F) < (old_pp & 0x3F)) {
            p[0x18] = max_pp;
        }
    }
    for (; i < 4; i++, p++) {
        p[2] = 0;
    }
    if (mon[2] == 0) {
        mon[2] = ((u8 *)Pokemon_GetLearnset(mon[0]))[1];
        mon[0x18] = Move_GetBasePp(mon[2]);
    }
}

/* Recalculates the level from experience (snapping experience to the level when they disagree)
 * and the stats. Mode 1 only lowers stats above their maximum; other modes recalculate them and,
 * except in mode 2 or with flag 1 set, restore full HP. */
void Pokemon_FixLevelAndStats(void *record, s32 mode) {
    unk_func_80060FF8 *mon = record;
    u8 level;
    s32 value;
    u8 species;
    u16 dvs;
    level = mon->unk_1D;
    mon->unk_1D = Pokemon_LevelFromExpWithHint(mon->unk_00, mon->unk_08, level);
    value = mon->unk_1D;
    if (value != level) {
        mon->unk_08 = Pokemon_ExpForLevel(mon->unk_00, value);
        value = mon->unk_1D;
        level = value;
    }
    if (mon->unk_01 == 0xFF) {
        mon->unk_01 = 0;
    }
    species = mon->unk_00;
    value = species;
    dvs = mon->unk_16;
    if (mode != 1) {
        mon->unk_28 = Pokemon_CalculateStat(0, species, mon->unk_0C, level, dvs);
        mon->unk_2A = Pokemon_CalculateStat(1, value, mon->unk_0E, level, dvs);
        mon->unk_2C = Pokemon_CalculateStat(2, value, mon->unk_10, level, dvs);
        mon->unk_2E = Pokemon_CalculateStat(3, value, mon->unk_12, level, dvs);
        mon->unk_30 = Pokemon_CalculateStat(4, value, mon->unk_14, level, dvs);
        mon->unk_32 = Pokemon_CalculateStat(5, value, mon->unk_14, level, dvs);
        if (!(mon->unk_1E & 1) && mode != 2) {
            mon->unk_26 = mon->unk_28;
        }
    } else {
        mon->unk_28 = Pokemon_ClampCurrentStat(0, species, mon->unk_0C, level, dvs, mon->unk_28);
        mon->unk_2A = Pokemon_ClampCurrentStat(1, value, mon->unk_0E, level, dvs, mon->unk_2A);
        mon->unk_2C = Pokemon_ClampCurrentStat(2, value, mon->unk_10, level, dvs, mon->unk_2C);
        mon->unk_2E = Pokemon_ClampCurrentStat(3, value, mon->unk_12, level, dvs, mon->unk_2E);
        mon->unk_30 = Pokemon_ClampCurrentStat(4, value, mon->unk_14, level, dvs, mon->unk_30);
        mon->unk_32 = Pokemon_ClampCurrentStat(5, value, mon->unk_14, level, dvs, mon->unk_32);
        if (mon->unk_28 < mon->unk_26) {
            mon->unk_26 = mon->unk_28;
        }
    }
}

extern void Pokemon_FixLevelAndStats(void *, s32);
/* Validates the species and moves of a Pokemon read from port arg1 and fixes its level and stats
 * with mode arg2. */
void Pokemon_SanitizeImported(void *arg0, s32 arg1, s32 arg2) {
    Pokemon_ValidateSpeciesForGbPort(arg0, arg1);
    Pokemon_ValidateMovesForGbPort(arg0, arg1);
    Pokemon_FixLevelAndStats(arg0, arg2);
}

/**
 * Always returns 1 (argument unused). Sibling of GbText_IsValid, which also returns 1 and is called as a validity check on Game Boy text.
 * No caller in code or data found statically.
 */
#ifdef VERSION_JP
/* Returns 1 if arg0 is a character that Game Boy text can contain, else 0. */
s32 func_80062C18(u8 arg0) {
    if (arg0 == 0) {
        return 1;
    }
    if (arg0 >= 0x61) {
        return 1;
    }
    if (arg0 == 0x4E) {
        return 1;
    }
    if (arg0 == 0x50) {
        return 1;
    }
    if (arg0 == 0x5D) {
        return 1;
    }
    if (arg0 < 5) {
        return 0;
    }
    if (arg0 < 0x14) {
        return 1;
    }
    if (arg0 < 0x19) {
        return 0;
    }
    if (arg0 < 0x20) {
        return 1;
    }
    if (arg0 < 0x22) {
        return 0;
    }
    if (arg0 < 0x38) {
        return 1;
    }
    if (arg0 < 0x3A) {
        return 0;
    }
    if (arg0 < 0x3F) {
        return 1;
    }
    if (arg0 < 0x40) {
        return 0;
    }
    if (arg0 < 0x49) {
        return 1;
    }
    return 0;
}
#else
s32 func_80062C18(s32 arg0) { return 1; }
#endif

/* Always returns 1. Validity check on Game Boy text before decoding: GbSave_ImportName (nicknames, OT
 * names), GbSave_ReadMailboxMail and GbSave_ReadPartyMail (sender names) and GbMail_ImportRecord call it. */
#ifdef VERSION_JP
s32 GbText_IsValid(u8 *arg0) {
    while (*arg0 != 0x50) {
        if (func_80062C18(*arg0++) == 0) {
            return 0;
        }
    }
    return 1;
}
#else
s32 GbText_IsValid(s32 arg0) { return 1; }
#endif

#ifndef VERSION_JP
/**
 * Writes the two-byte mail nationality code at +0x42 for the game's language (Game_GetLanguageMode: 1 = 0x84 0x84, 2 =
 * 0x84 0x85, 3 = 0x84 0x86, 4 = 0x84 0x88, 5 = 0x84 0x92). The same table is read back by GbMail_ImportRecord to pick
 * the language.
 * Called by func_88220BDC (//@src/fragments/lab_pc/fragment31_193D50.c).
 * In the pret charmap these are "EE", "EF", "EG", "EI" and "ES", which pret pokecrystal ParseMailLanguage
 * (engine/pokemon/european_mail.asm) reads from the mail Nationality field as English, French, German, Italian and
 * Spanish.
 * pj64 (Dec 20 hunt on a382167): hit composing new Flower Mail in Gold Lab PC, called from func_88220BDC+0xF0.
 */
void GbMail_SetNationalityForLanguage(u8 *arg0) {
    s32 temp_v0 = Game_GetLanguageMode();

    switch (temp_v0) {
    case 1:
        arg0[0x42] = 0x84;
        arg0[0x43] = 0x84;
        break;
    case 2:
        arg0[0x42] = 0x84;
        arg0[0x43] = 0x85;
        break;
    case 3:
        arg0[0x42] = 0x84;
        arg0[0x43] = 0x86;
        break;
    case 4:
        arg0[0x42] = 0x84;
        arg0[0x43] = 0x88;
        break;
    case 5:
        arg0[0x42] = 0x84;
        arg0[0x43] = 0x92;
        break;
    }
}
#endif
