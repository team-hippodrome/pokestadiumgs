#include "global.h"
#include "517E0.h"
#include "3280.h"
#include "4420.h"
#include "4CC20.h"
#include "35D60.h"
#include "26850.h"


extern void func_8004C594();
extern void Save_GetOptions();
extern void Announcer_SetEnabled();
extern s32 Save_EnsureBankLoaded(s32 arg0);
/* Boot-time save setup inside main pool state 'BKUP': formats the 14 default names (text 0x41
 * entry 1 with numbers 1-14) into D_801281F0, loads save bank 3 and applies the saved sound
 * output mode and the option bit 0 setting. */
void Save_InitAtBoot(void) {
    s32 i;
    struct { u8 a; u8 b; u16 pad[7]; } local;
    u8 *ptr;
    main_pool_push_state(0x424B5550);
    ptr = D_801281F0;
    for (i = 0; i < US_JP(14, 9); i++) {
        func_8004C594(2, i + 1);
        Text_FormatString(ptr, 0x20, 0x41, 1);
        ptr += 0x20;
    }
    Save_EnsureBankLoaded(3);
    Save_GetOptions(&local);
    Audio_SetSoundMode(func_80035160(local.a));
    if (local.b & 1) {
        Announcer_SetEnabled(1);
    } else {
        Announcer_SetEnabled(0);
    }
    main_pool_pop_state(0x424B5550);
}

/* Returns the in-memory copy of save bank arg0 from the per-bank table at D_801281C0: the working copy (+0x04) for
 * arg1 == 0, else the backup copy (+0x08); 0 when the bank is not loaded (flag bit 0 clear). Save_RestoreRecord copies
 * a record from the +0x08 buffer back over the +0x04 buffer, which fixes the two roles. No caller found in code, data
 * or the Dec 20 pj64 runs. */
s32 Save_GetBankBuffer(s32 arg0, s32 arg1) {
    Func80051780Entry *temp_v0;
    s32 var_v1 = 0;
    temp_v0 = (Func80051780Entry *)((u8 *)&D_801281C0 + (arg0 * 0xC));
    if ((temp_v0->unk0 & 1) != 0) {
        if (arg1 == 0) {
            var_v1 = temp_v0->unk4;
        } else {
            var_v1 = temp_v0->unk8;
        }
    }
    return var_v1;
}

extern s32 D_800972B0[]; s32 func_80050CF8(s32 arg0){s32 result=0;if(arg0>=0&&arg0<4)result=D_800972B0[arg0];return result;}

/* Returns which of the four 0x4000-byte FlashRAM banks holds save record type arg0 (0x10-0x1E): team records (0x10)
 * by team group arg1 (groups 0-3 in bank 0, 4-5 in bank 1), PC boxes (0x11) box 0 in bank 1 and the others in bank 2,
 * types 0x16/0x17 in bank 1, everything else in bank 3. This matches the record offsets pj64-pokestadium-debug's
 * Stadium 2 save editor checked in the US game (team groups at 0x0000-0x2D00 and 0x4000/0x4F00, box 1 at 0x5E00,
 * boxes 2-14 from 0x8000, progress record 0x14 at 0xC1A0). Called by every record accessor in this file. */
s32 Save_GetRecordBank(s32 arg0, s32 arg1) {
    s32 result = -1;
    switch (arg0) {
    case 0x10: result = arg1 / 4; break;
    case 0x11: result = (arg1 > 0) ? 2 : 1; break;
    case 0x12: result = 3; break;
    case 0x13: result = 3; break;
    case 0x14: result = 3; break;
    case 0x15: result = 3; break;
    case 0x16: result = 1; break;
    case 0x17: result = 1; break;
    case 0x18: result = 3; break;
    case 0x19: result = 3; break;
    case 0x1A: result = 3; break;
    case 0x1B: result = 3; break;
    case 0x1C: result = 3; break;
    case 0x1D: result = 3; break;
    case 0x1E: result = 3; break;
    }
    return result;
}

/* Returns the byte size of one save record of type arg0, footer included: team 0x180 and PC box 0x4D8 (the sizes
 * pj64-pokestadium-debug's Stadium 2 save editor reads and writes), progress (0x14) 0x60, suspend data (0x15) 0x1A0.
 * Called by Save_CommitTypedRecord, Save_InvalidateTypedRecord, Save_RestoreTypedRecord and Save_ResetTypedRecord. */
s32 Save_GetRecordSize(s32 arg0) {
    s32 result = 0;
    switch (arg0) {
    case 0x10: result = 0x180; break;
    case 0x11: result = US_JP(0x4D8, 0x730); break;
    case 0x12: result = 0x20C; break;
    case 0x13: result = 0x54; break;
    case 0x14: result = 0x60; break;
    case 0x15: result = 0x1A0; break;
    case 0x16: result = US_JP(0x936, 0x83C); break;
    case 0x17: result = US_JP(0x58A, 0x4F4); break;
    case 0x18: result = 0x250; break;
    case 0x19: result = 0x1B10; break;
    case 0x1A: result = 0x490; break;
    case 0x1B: result = 0xBD0; break;
    case 0x1C: result = 0x3F0; break;
    case 0x1D: result = 0x648; break;
    case 0x1E: result = 0x50; break;
    }
    return result;
}

extern s32 Save_GetRecordBank(s32, s32);
/* Returns registered team arg2 (0-9) of team group arg1 (save record type 0x10: 0x180-byte teams, ten per 0xF00-byte group, groups 0-3 in bank 0 and 4-5 in bank 1)
 * in the working copy (arg0 0) or the clean backup copy (otherwise) of its save bank.
 * A team holds a trainer ID (+2), a Game Boy-charset trainer name (+4), a Pokemon count (+1) and up to six 0x3C-byte Pokemon from +0x10
 * (Deck_ReadSaveEntry case 16); pj64-pokestadium-debug's Stadium 2 save editor writes this layout and the team appears in the Cup's registered teams. */
s32 Save_GetTeamRecord(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;
    s32 var_v1;
    temp_v0 = Save_GetRecordBank(0x10, arg1);
    if (arg0 != 0) {
        goto block_2;
    }
    var_v1 = ((unk_D_801281C4 *)D_801281C4)[temp_v0].unk_00 + ((arg1 % 4) * 0xF00) + (arg2 * 0x180);
    goto block_3;
block_2:
    var_v1 = ((unk_D_801281C4 *)D_801281C8)[temp_v0].unk_00 + ((arg1 % 4) * 0xF00) + (arg2 * 0x180);
block_3:
    return var_v1;
}

extern s32 Save_GetRecordBank(s32, s32);
s32 func_80050F60(arg0, arg1)
s32 arg0;
s32 arg1;
{
    s32 temp_v0;
    s32 var_a0;
    s32 var_a2;
    s32 var_v1;
    temp_v0 = Save_GetRecordBank(0x11, arg1);
    if (arg0 == 0) var_a2 = ((unk_D_801281C4 *)D_801281C4)[temp_v0].unk_00;
    else var_a2 = ((unk_D_801281C4 *)D_801281C8)[temp_v0].unk_00;
    if (arg1 > 0) {
        var_v1 = arg1 - 1;
    } else {
        var_v1 = arg1;
    }
    var_a0 = var_a2;
    if (temp_v0 == 2) var_a0 += var_v1 * US_JP(0x4D8, 0x730);
    else var_a0 += var_v1 * US_JP(0x4D8, 0x730) + 0x1E00;
    return var_a0;
}

extern s32 Save_GetRecordBank(s32, s32);
/* Returns item list arg1 (0 or 1) of save record type 0x12 (bank 3 + 0x200, 0x20C bytes per list) in the working copy (arg0 0) or the clean backup copy (otherwise).
 * Each list has an owner trainer ID (+2) and name (+4) (Save_GetEntryTrainerId/Name case 0x12), a count byte (+1) and up to 250 two-byte entries from +0x10.
 * The Pokemon Lab support fragment (//@src/fragments/lab_common_support/fragment39_1DA9F0.c, func_88A00D0C and func_88A01990) reads and writes lists 0 and 1
 * beside the Game Boy PC item list (GB type 0x22) and copies the same (item ID, quantity) pairs between them, so the lists are taken to be Stadium-side item storage.
 * pj64: besides the boot save check (Save_LoadWithRepair), it is read through Save_GetRecordEntryCount on the Lab PC item screen, where the type 0x12 handles show capacity 0xFA (250). */
void *Save_GetItemStorageRecord(s32 arg0, s32 arg1) {
    s32 idx = Save_GetRecordBank(0x12, -1);
    void *result;
    if (arg0 == 0) {
        result = (void *)(((unk_D_801281C4 *)D_801281C4)[idx].unk_00 + (arg1 * 0x20C) + 0x200);
    } else {
        result = (void *)(((unk_D_801281C4 *)D_801281C8)[idx].unk_00 + (arg1 * 0x20C) + 0x200);
    }
    return result;
}

extern s32 Save_GetRecordBank(s32, s32);

/* Returns save record type 0x13 (bank 3 + 0x618, 0x54 bytes) in the working copy (arg0 0) or the clean backup copy (otherwise). Its fields are read and written by Earl's Pokemon Academy:
 * 45 entry bytes from +2 whose bits 0-2 mark an item cleared in each of three courses (Save_GetAcademyEntry, Fragment43_TryGrantCompletionReward //@src/fragments/academy_shared_library/fragment43_1E5A10.c),
 * nine per-section clear flags at +0x3F (index 6 + course is set when every item of that course is cleared; func_8AC004E0 tests indices n, n+3, n+6),
 * a 16-byte array at +0x2F and byte +0x4B (fragment44 earls_pokemon_academy), byte +1 and a 3-byte array at +0x48 (Pokemon Quiz, mini-game select). */
void *Save_GetAcademyRecord(s32 arg0) {
    s32 idx = Save_GetRecordBank(0x13, -1);
    void *result;
    if (arg0 == 0) {
        result = (void *)(((unk_D_801281C4 *)D_801281C4)[idx].unk_00 + 0x618);
    } else {
        result = (void *)(((unk_D_801281C4 *)D_801281C8)[idx].unk_00 + 0x618);
    }
    return result;
}


/* Returns save record type 0x14 (bank 3 + 0x1A0, 0x60 bytes) in the working copy (arg0 0) or the clean backup copy (otherwise).
 * Fields: options at +0x4 (Save_GetOptions), Free Battle stage unlock bits at +0xC (Save_IsStageUnlocked), GB Tower settings at +0x14 (Save_GetGbTowerSettings),
 * each round's cup and Gym Leader Castle progress at +0x1C/+0x34 (Save_GetRoundProgress), an 8-byte block at +0x4C (mini-games) and two bytes at +0x54 (Pokemon Lab, Prize Pokemon).
 * The round layout was checked in the US game by pj64-pokestadium-debug's Stadium 2 save editor (trophies and opened Castle gyms follow edited bits). */
void *Save_GetProgressRecord(s32 arg0) {
    s32 idx = Save_GetRecordBank(0x14, -1);
    void *result;
    if (arg0 == 0) {
        result = (void *)(((unk_D_801281C4 *)D_801281C4)[idx].unk_00 + 0x1a0);
    } else {
        result = (void *)(((unk_D_801281C4 *)D_801281C8)[idx].unk_00 + 0x1a0);
    }
    return result;
}

/* Returns save record type 0x15 (bank 3, offset 0, 0x1A0 bytes), the suspend data of a cup or Gym Leader Castle run, in the working copy (arg0 0) or the clean backup copy (otherwise).
 * Layout: flag byte, a 0x20-byte header at +2 (mode code, room, round flag, battle index, ...), Pokemon count at +0x22 and up to six 0x3C-byte Pokemon from +0x24.
 * Written by Save_WriteSuspendData from BattleSetup_SaveSuspendData (//@src/6AA80.c) and read back by Save_LoadSuspendRecord, whose header BattleSetup_RestoreSuspendData restores. */
s32 Save_GetSuspendRecord(s32 arg0) {
    s32 idx = Save_GetRecordBank(0x15, -1);
    s32 result;
    if (arg0 == 0) {
        result = ((unk_D_801281C4 *)D_801281C4)[idx].unk_00;
    } else {
        result = ((unk_D_801281C4 *)D_801281C8)[idx].unk_00;
    }
    return result;
}


/* Returns save record type 0x16 (bank 1 + 0x22D8, 0x936 bytes) in the working copy (arg0 0) or the clean backup copy (otherwise): a counted list (count byte at +1) of up to 50 Game Boy mails,
 * stored from +2 as 0x2F-byte Gen 2 mail structs (message, author name, nationality, author ID, species, mail type) by GbMail_ExportRecord through func_80053DDC.
 * The Lab PC opens it as its fourth list (D_88233760 = 0x25 party mail, 0x24 mailbox, 0x17, 0x16; //@src/fragments/lab_pc/fragment31_1736F0.c). */
void *Save_GetMailListRecord(s32 arg0) {
    s32 idx = Save_GetRecordBank(0x16, -1);
    void *result;
    if (arg0 == 0) {
        result = (void *)(((unk_D_801281C4 *)D_801281C4)[idx].unk_00 + US_JP(0x22D8, 0x2530));
    } else {
        result = (void *)(((unk_D_801281C4 *)D_801281C8)[idx].unk_00 + US_JP(0x22D8, 0x2530));
    }
    return result;
}


/* Returns save record type 0x17 (bank 1 + 0x2C0E, 0x58A bytes) in the working copy (arg0 0) or the clean backup copy (otherwise): 30 fixed slots of 0x2F-byte Gen 2 mail structs from +2
 * (written by GbMail_ExportRecord through func_80053DDC). Unlike record 0x16 it has no count byte: Save_GetRecordEntryCount always reports 30.
 * The Lab PC opens it as its third list (D_88233760; //@src/fragments/lab_pc/fragment31_1736F0.c); which mails the game keeps here rather than in 0x16 is not established. */
void *Save_GetMailSlotsRecord(s32 arg0) {
    s32 idx = Save_GetRecordBank(0x17, -1);
    void *result;
    if (arg0 == 0) {
        result = (void *)(((unk_D_801281C4 *)D_801281C4)[idx].unk_00 + US_JP(0x2C0E, 0x2D6C));
    } else {
        result = (void *)(((unk_D_801281C4 *)D_801281C8)[idx].unk_00 + US_JP(0x2C0E, 0x2D6C));
    }
    return result;
}


/* Returns save record type 0x18 (bank 3 + 0x66C, 0x250 bytes) in the working copy (arg0 0) or the clean backup copy (otherwise): a counted list (count byte at +1) of up to eight custom rule sets,
 * stored from +4 as 0x48-byte entries that func_80051890 unpacks into the 0x44-byte rule block (with a 0x14-byte name) that BattleSetup_SetCustomRules selects as rule set 0xE.
 * Runtime trace (pj64-pokestadium-debug, US): the Options Rule Edit screen counts this record's entries and marks it dirty on exit; the Free Battle rule list
 * (//@src/fragments/free_battle_rules/fragment6_code.c func_83100584) loads up to eight entries from it. */
void *Save_GetCustomRulesRecord(s32 arg0) {
    s32 idx = Save_GetRecordBank(0x18, -1);
    void *result;
    if (arg0 == 0) {
        result = (void *)(((unk_D_801281C4 *)D_801281C4)[idx].unk_00 + 0x66c);
    } else {
        result = (void *)(((unk_D_801281C4 *)D_801281C8)[idx].unk_00 + 0x66c);
    }
    return result;
}


/* Returns save record type 0x19 (bank 3 + 0x8BC, 0x1B10 bytes) in the working copy (arg0 0) or the clean backup copy (otherwise): a counted list (count byte at +1) of up to six 0x480-byte entries from +8.
 * The in-memory entry is 0x490 bytes, the size of the battle session's block at D_8009DF70->unk_20 (two 0x1DC-byte sides with names at +0x00 and +0x0D, see func_8006BA74).
 * Written by the debug_making_vs fragment (//@src/fragments/debug_making_vs/fragment84_code.c) and read and written by fragment 7 (//@src/fragments/mobile_stadium/fragment7_C4C10.c); what the entries are to the player is not established.
 * pj64: read only by the save loader check (Save_LoadWithRepair) at boot and on screen changes. */
void *Save_GetRecordType19(s32 arg0) {
    s32 idx = Save_GetRecordBank(0x19, -1);
    void *result;
    if (arg0 == 0) {
        result = (void *)(((unk_D_801281C4 *)D_801281C4)[idx].unk_00 + 0x8bc);
    } else {
        result = (void *)(((unk_D_801281C4 *)D_801281C8)[idx].unk_00 + 0x8bc);
    }
    return result;
}


/* Returns save record type 0x1A (bank 3 + 0x23CC, 0x490 bytes) in the working copy (arg0 0) or the clean backup copy (otherwise): one 0x480-byte entry from +8 (count byte at +1, capacity 1).
 * func_80068464 in the Event Battle state (//@src/68F90.c) stores the mode code and room in the battle session's 0x490-byte block (D_8009DF70->unk_20) and writes that block here
 * when the block's flag at +0x423 is set. No reader outside the generic Deck_* code was found; what the saved block is used for is not established.
 * pj64: read only by the save loader check (Save_LoadWithRepair) at boot and on screen changes; the Event Battle use is untested. */
void *Save_GetRecordType1A(s32 arg0) {
    s32 idx = Save_GetRecordBank(0x1a, -1);
    void *result;
    if (arg0 == 0) {
        result = (void *)(((unk_D_801281C4 *)D_801281C4)[idx].unk_00 + 0x23cc);
    } else {
        result = (void *)(((unk_D_801281C4 *)D_801281C8)[idx].unk_00 + 0x23cc);
    }
    return result;
}


/* Returns save record type 0x1B (bank 3 + 0x285C, 0xBD0 bytes) in the working copy (arg0 0) or the clean backup copy (otherwise): a counted list (count byte at +1) of up to eight 0x178-byte entries from +4.
 * Each entry is a Game Boy-charset name, a byte at +0xC and six stored Pokemon from +0x10 (unpacked by func_80053A50, packed by func_80053E08).
 * Only fragment 7 (//@src/fragments/mobile_stadium/fragment7_C4C10.c) opens it; its role for the player is not established.
 * pj64: read only by the save loader check (Save_LoadWithRepair) at boot and on screen changes. */
void *Save_GetRecordType1B(s32 arg0) {
    s32 idx = Save_GetRecordBank(0x1b, -1);
    void *result;
    if (arg0 == 0) {
        result = (void *)(((unk_D_801281C4 *)D_801281C4)[idx].unk_00 + 0x285c);
    } else {
        result = (void *)(((unk_D_801281C4 *)D_801281C8)[idx].unk_00 + 0x285c);
    }
    return result;
}

/* Returns save record type 0x1C (bank 3 + 0x342C, 0x3F0 bytes) in the working copy (arg0 0) or the clean backup copy (otherwise): 50 fixed 0x14-byte entries from +2
 * (gift ID, use count, trainer ID, Game Boy-charset trainer name; func_80053AC8 / func_80053E8C).
 * Mystery Gift (//@src/fragments/mystery_gift/fragment40_1E0550.c func_88B052B0) keeps one entry per Game Boy trainer it gave to: it reuses the entry with the same ID and name,
 * else takes a free one or the least-used one, stores the gift ID and increments the count.
 * pj64 (Dec 20 hunt on a382167): func_80053E8C, which packs an entry of this record for Save_WriteRecordEntry, was hit during a Mystery Gift exchange. */
void *Save_GetGiftRecipientRecord(s32 arg0) {
    s32 idx = Save_GetRecordBank(0x1c, -1);
    void *result;
    if (arg0 == 0) {
        result = (void *)(((unk_D_801281C4 *)D_801281C4)[idx].unk_00 + 0x342c);
    } else {
        result = (void *)(((unk_D_801281C4 *)D_801281C8)[idx].unk_00 + 0x342c);
    }
    return result;
}

/* Returns save record type 0x1D (bank 3 + 0x381C, 0x648 bytes) in the working copy (arg0 0) or the clean backup copy (otherwise): 100 fixed 0x10-byte entries from +2
 * (gift ID, trainer ID, Game Boy-charset name; func_80053B04 / func_80053ECC).
 * Mystery Gift (//@src/fragments/mystery_gift/fragment40_1E0550.c func_88B04FB0) appends one entry per gift and shifts the list down once all 100 are used.
 * pj64 (Dec 20 hunt on a382167): func_80053ECC, which packs an entry of this record for Save_WriteRecordEntry, was hit during a Mystery Gift exchange. */
void *Save_GetGiftHistoryRecord(s32 arg0) {
    s32 idx = Save_GetRecordBank(0x1d, -1);
    void *result;
    if (arg0 == 0) {
        result = (void *)(((unk_D_801281C4 *)D_801281C4)[idx].unk_00 + 0x381c);
    } else {
        result = (void *)(((unk_D_801281C4 *)D_801281C8)[idx].unk_00 + 0x381c);
    }
    return result;
}

/* Returns save record type 0x1E (bank 3 + 0x3E64, 0x50 bytes) in the working copy (arg0 0) or the clean backup copy (otherwise): 70 one-byte entries from +4.
 * Entries 0-33 belong to item gifts and 34-69 to decoration gifts (func_80055CCC/func_80055D44 read them, func_80055DC4/func_80055E54 write them);
 * Mystery Gift (//@src/fragments/mystery_gift/fragment40_1E0550.c func_88B05494) sets an entry to 1 the first time that gift is handed out.
 * pj64 (Dec 20 hunt on a382167): func_80055CCC, func_80055D44 and func_80055DC4 were hit from fragment 40 (func_88B04724, func_88B05494) during a Mystery Gift exchange. */
void *Save_GetGiftGivenFlagsRecord(s32 arg0) {
    s32 idx = Save_GetRecordBank(0x1e, -1);
    void *result;
    if (arg0 == 0) {
        result = (void *)(((unk_D_801281C4 *)D_801281C4)[idx].unk_00 + 0x3e64);
    } else {
        result = (void *)(((unk_D_801281C4 *)D_801281C8)[idx].unk_00 + 0x3e64);
    }
    return result;
}

u16 Save_Checksum(u8* arg0, s32 arg1) {
    u16 var_v1 = 0;

    while (arg1-- > 2) {
        var_v1 += *arg0++;
    }
    return var_v1;
}

/* Writes the footer in the last 6 bytes of an arg1-byte record: "P3" "v0" and the checksum when
 * arg2 is set, otherwise "XXXX" and the inverted checksum, which marks the record invalid. */
void Save_WriteFooter(void *arg0, s32 arg1, s32 arg2) {
    u16 *entry;

    entry = (u16 *)((u8 *)arg0 + arg1);
    entry -= 3;
    if (arg2) {
        entry[0] = 0x5033; // "P3"
        entry[1] = 0x7630; // "v0"
        entry[2] = Save_Checksum(arg0, arg1);
    } else {
        entry[0] = 0x5858; // "XX"
        entry[1] = 0x5858; // "XX"
        entry[2] = Save_Checksum(arg0, arg1) ^ 0xFF;
    }
}

extern void _bcopy(void *, void *, s32);
void Save_WriteRecord(void *arg0, void *arg1, s32 arg2, s32 arg3) {
    s32 *temp_v0;

    _bcopy(arg0, arg1, arg2);
    temp_v0 = (s32 *)((u8 *)&D_801281C0 + (arg3 * 0xC));
    *temp_v0 |= 2;
}

extern void Save_WriteFooter(void *, s32, s32);
void Save_CommitRecord(u8 *arg0, s32 arg1, s32 arg2) {
    s32 *temp_v0;

    if ((*arg0 & 2) != 0) {
        *arg0 &= 0xFFFD;
        Save_WriteFooter(arg0, arg1, 1);
        temp_v0 = (s32 *)((u8 *)&D_801281C0 + (arg2 * 0xC));
        *temp_v0 |= 2;
    }
}

void Save_InvalidateRecord(u8 *arg0, s32 arg1, s32 arg2) {
    s32 *temp_v0;

    if ((*arg0 & 2) != 0) {
        Save_WriteFooter(arg0, arg1, 0);
        temp_v0 = (s32 *)((u8 *)&D_801281C0 + (arg2 * 0xC));
        *temp_v0 |= 2;
    }
}

void Save_RestoreRecord(s32 arg0, s32 arg1, s32 arg2) {
    Func80051780Entry *temp_v0 = (Func80051780Entry *)((u8 *)&D_801281C0 + arg2 * 0xC);
    s32 v1 = arg0 - temp_v0->unk4;
    _bcopy(temp_v0->unk8 + v1, arg0, arg1);
}

extern void _bzero(void *, s32);
void Save_ClearRecord(u8 *arg0, s32 arg1, s32 arg2) {
    s32 *temp_v0;

    _bzero(arg0, arg1);
    *arg0 |= 2;
    temp_v0 = (s32 *)((u8 *)&D_801281C0 + (arg2 * 0xC));
    *temp_v0 |= 2;
}

extern void Pokemon_UnpackSaveRecord(u8 *, u8 *);
extern void Pokemon_RecalcStats(void *);

/* Expands the 0x3C-byte stored Pokemon at arg1 into the 0x58-byte in-memory form at arg0 (Pokemon_UnpackSaveRecord), recalculates
 * its stats (Pokemon_RecalcStats) and sets field 0x26 to field 0x28. Called by Deck_ReadSaveEntry and func_80053A50 when reading
 * team and box entries, and by the team, widget and debug editor fragments. */
void func_80051830(void *arg0, void *arg1) {
    Pokemon_UnpackSaveRecord((u8 *)arg0, (u8 *)arg1);
    Pokemon_RecalcStats(arg0);
    ((unk_func_80051830 *)arg0)->unk_26 = ((unk_func_80051830 *)arg0)->unk_28;
}

extern void Pokemon_PackSaveRecord(s32,s32); void func_80051864(s32 a0,s32 a1){Pokemon_PackSaveRecord(a1,a0);}

extern void _bcopy(void *, void *, s32);
extern void _bzero(void *, s32);
/* Unpacks a stored 0x48-byte record 0x18 entry (arg1) into the 0x44-byte in-memory layout (arg0): three bytes,
 * six flag bits packed into a bitfield at 0x40, a 0x20-byte block and a 0x14-byte block. Called by Deck_ReadSaveEntry.
 * pj64 (Dec 20 hunt on a382167): hit in scene "lab pc list", called from Deck_ReadSaveEntry+0x180. */
void func_80051890(u8 *arg0, u8 *arg1) {
    unk_func_80051890_arg0 *temp_a3 = (unk_func_80051890_arg0 *)arg0;
    unk_func_80051890_arg1 *src = (unk_func_80051890_arg1 *)arg1;
    struct Flags { u8 pad[0x40]; unsigned char f4:1; unsigned char f5:1; unsigned char f6:1; unsigned char f7:1; unsigned char f8:1; unsigned char f9:1; unsigned char reserved:2; };
    _bzero(arg0, 0x44);
    temp_a3->unk_36 = src->unk_00;
    temp_a3->unk_37 = src->unk_01;
    temp_a3->unk_38 = src->unk_02;
    temp_a3->unk_3A = 0x17;
    temp_a3->unk_3C = -1;
    temp_a3->unk_3E = -1;
    ((struct Flags *)temp_a3)->f4 = src->unk_04;
    ((struct Flags *)temp_a3)->f5 = src->unk_05;
    ((struct Flags *)temp_a3)->f6 = src->unk_06;
    ((struct Flags *)temp_a3)->f7 = src->unk_07;
    ((struct Flags *)temp_a3)->f8 = src->unk_08;
    ((struct Flags *)temp_a3)->f9 = src->unk_09;
    temp_a3->unk_34 = src->unk_0B;
    _bcopy(src->unk_14, temp_a3->unk_14, 0x20);
    _bcopy(src->unk_34, temp_a3->unk_00, 0x14);
}

/* Packs a 0x44-byte in-memory record 0x18 entry (arg0) into its 0x48-byte stored layout (arg1); inverse of
 * func_80051890. Called by Save_WriteRecordEntry.
 * pj64 (Dec 20 hunt on a382167): hit in scene "custom rules commit", called from Save_WriteRecordEntry+0x1B0. */
void func_800519AC(u8 *arg0, u8 *arg1) {
    unk_func_80051890_arg1 *temp_a3 = (unk_func_80051890_arg1 *)arg1;
    unk_func_80051890_arg0 *src = (unk_func_80051890_arg0 *)arg0;
    _bzero(arg1, 0x48);
    temp_a3->unk_00 = src->unk_36;
    temp_a3->unk_01 = src->unk_37;
    temp_a3->unk_02 = src->unk_38;
    temp_a3->unk_04 = src->unk_40 >> 31;
    temp_a3->unk_05 = (src->unk_40 << 1) >> 31;
    temp_a3->unk_06 = (src->unk_40 << 2) >> 31;
    temp_a3->unk_07 = (src->unk_40 << 3) >> 31;
    temp_a3->unk_08 = (src->unk_40 << 4) >> 31;
    temp_a3->unk_09 = (src->unk_40 << 5) >> 31;
    temp_a3->unk_0B = src->unk_34;
    _bcopy(src->unk_14, temp_a3->unk_14, 0x20);
    _bcopy(src->unk_00, temp_a3->unk_34, 0x14);
}

/* Returns whether the bits arg2 are set in the first byte of entry arg1 of save record type arg0
 * (0x10-0x1B). */
s32 Save_IsTypedRecordFlagSet(u32 arg0, s32 arg1, s16 arg2) {
    u8 *entry = NULL;

    switch (arg0) {
        case 16: entry = (u8 *)Save_GetTeamRecord(0, D_800972C0, arg1); break;
        case 17: entry = (u8 *)func_80050F60(0, arg1); break;
        case 18: entry = (u8 *)Save_GetItemStorageRecord(0, arg1); break;
        case 19: entry = (u8 *)Save_GetAcademyRecord(0); break;
        case 20: entry = (u8 *)Save_GetProgressRecord(0); break;
        case 21: entry = (u8 *)Save_GetSuspendRecord(0); break;
        case 22: entry = (u8 *)Save_GetMailListRecord(0); break;
        case 23: entry = (u8 *)Save_GetMailSlotsRecord(0); break;
        case 24: entry = (u8 *)Save_GetCustomRulesRecord(0); break;
        case 25: entry = (u8 *)Save_GetRecordType19(0); break;
        case 26: entry = (u8 *)Save_GetRecordType1A(0); break;
        case 27: entry = (u8 *)Save_GetRecordType1B(0); break;
        case 28: entry = (u8 *)Save_GetGiftRecipientRecord(0); break;
        case 29: entry = (u8 *)Save_GetGiftHistoryRecord(0); break;
        case 30: entry = (u8 *)Save_GetGiftGivenFlagsRecord(0); break;
    }
    return (entry != NULL) ? ((*entry & arg2) != 0) : 0;
}

// Same code as Save_IsTypedRecordFlagSet, but GS sets the arg2 bits in the entry's first byte
// instead of testing them, and returns whether an entry was found.
/* ORs arg2 into the flag byte (byte 0: bit 0 present, bit 1 dirty) of entry arg1 of save record type arg0 (0x10-0x1E) in the working copy.
 * Returns 1, or 0 for an unknown type. Callers pass 2 after changing a record (e.g. the Options Rule Edit screen for type 0x18) and 3 when creating an entry. */
s32 Save_SetTypedRecordFlags(u32 arg0, void *arg1, s16 arg2) {
    u8 *entry = NULL;
    s32 result;

    switch (arg0) {
        case 16: entry = (u8 *)Save_GetTeamRecord(0, D_800972C0, (s32)arg1); break;
        case 17: entry = (u8 *)func_80050F60(0, arg1); break;
        case 18: entry = (u8 *)Save_GetItemStorageRecord(0, (s32)arg1); break;
        case 19: entry = (u8 *)Save_GetAcademyRecord(0); break;
        case 20: entry = (u8 *)Save_GetProgressRecord(0); break;
        case 21: entry = (u8 *)Save_GetSuspendRecord(0); break;
        case 22: entry = (u8 *)Save_GetMailListRecord(0); break;
        case 23: entry = (u8 *)Save_GetMailSlotsRecord(0); break;
        case 24: entry = (u8 *)Save_GetCustomRulesRecord(0); break;
        case 25: entry = (u8 *)Save_GetRecordType19(0); break;
        case 26: entry = (u8 *)Save_GetRecordType1A(0); break;
        case 27: entry = (u8 *)Save_GetRecordType1B(0); break;
        case 28: entry = (u8 *)Save_GetGiftRecipientRecord(0); break;
        case 29: entry = (u8 *)Save_GetGiftHistoryRecord(0); break;
        case 30: entry = (u8 *)Save_GetGiftGivenFlagsRecord(0); break;
    }
    if (entry != NULL) {
        *entry |= arg2;
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

// Empty function at 0x80051D5C, inside the asm file of Save_SetTypedRecordFlags.
// No caller in the US build: no C, asm or ROM-table reference (static scan of a382167).
void func_80051D5C(void) {
}
/* Writes a valid footer into entry arg1 of save record type arg0 so the next bank flush saves it. */
void Save_CommitTypedRecord(s32 arg0, s32 arg1) {
    switch (arg0) {
        case 16:
            Save_CommitRecord((u8 *)Save_GetTeamRecord(0, D_800972C0, arg1), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, D_800972C0));
            break;
        case 17:
            Save_CommitRecord((u8 *)func_80050F60(0, arg1), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, arg1));
            break;
        case 18:
            Save_CommitRecord(Save_GetItemStorageRecord(0, arg1), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
            break;
        case 19:
            Save_CommitRecord(Save_GetAcademyRecord(0), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
            break;
        case 20:
            Save_CommitRecord(Save_GetProgressRecord(0), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
            break;
        case 21:
            Save_CommitRecord((u8 *)Save_GetSuspendRecord(0), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
            break;
        case 22:
            Save_CommitRecord(Save_GetMailListRecord(0), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
            break;
        case 23:
            Save_CommitRecord(Save_GetMailSlotsRecord(0), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
            break;
        case 24:
            Save_CommitRecord(Save_GetCustomRulesRecord(0), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
            break;
        case 25:
            Save_CommitRecord(Save_GetRecordType19(0), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
            break;
        case 26:
            Save_CommitRecord(Save_GetRecordType1A(0), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
            break;
        case 27:
            Save_CommitRecord(Save_GetRecordType1B(0), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
            break;
        case 28:
            Save_CommitRecord(Save_GetGiftRecipientRecord(0), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
            break;
        case 29:
            Save_CommitRecord(Save_GetGiftHistoryRecord(0), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
            break;
        case 30:
            Save_CommitRecord(Save_GetGiftGivenFlagsRecord(0), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
            break;
    }
}

/* Marks entry arg1 of save record type arg0 (0x10-0x1E) invalid: Save_InvalidateRecord, given the record's size and bank, writes the 'XXXX' footer with an inverted checksum
 * if the entry's dirty bit is set and flags its bank for writing. Called from //@src/615D0.c. */
void Save_InvalidateTypedRecord(s32 arg0, s32 arg1) {
    switch (arg0) {
        case 16:
            Save_InvalidateRecord((u8 *)Save_GetTeamRecord(0, D_800972C0, arg1), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, D_800972C0));
            break;
        case 17:
            Save_InvalidateRecord((u8 *)func_80050F60(0, arg1), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, arg1));
            break;
        case 18:
            Save_InvalidateRecord(Save_GetItemStorageRecord(0, arg1), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
            break;
        case 19:
            Save_InvalidateRecord(Save_GetAcademyRecord(0), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
            break;
        case 20:
            Save_InvalidateRecord(Save_GetProgressRecord(0), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
            break;
        case 21:
            Save_InvalidateRecord((u8 *)Save_GetSuspendRecord(0), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
            break;
        case 22:
            Save_InvalidateRecord(Save_GetMailListRecord(0), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
            break;
        case 23:
            Save_InvalidateRecord(Save_GetMailSlotsRecord(0), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
            break;
        case 24:
            Save_InvalidateRecord(Save_GetCustomRulesRecord(0), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
            break;
        case 25:
            Save_InvalidateRecord(Save_GetRecordType19(0), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
            break;
        case 26:
            Save_InvalidateRecord(Save_GetRecordType1A(0), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
            break;
        case 27:
            Save_InvalidateRecord(Save_GetRecordType1B(0), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
            break;
        case 28:
            Save_InvalidateRecord(Save_GetGiftRecipientRecord(0), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
            break;
        case 29:
            Save_InvalidateRecord(Save_GetGiftHistoryRecord(0), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
            break;
        case 30:
            Save_InvalidateRecord(Save_GetGiftGivenFlagsRecord(0), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
            break;
    }
}

/* Restores entry arg1 of save record type arg0 (0x10-0x1E) in the working copy from the bank's clean backup copy (Save_RestoreRecord copies the record's size from the same offset
 * of the backup buffer), discarding unsaved changes. No caller outside this file was found. */
void Save_RestoreTypedRecord(s32 arg0, s32 arg1) {
    switch (arg0) {
        case 16:
            Save_RestoreRecord(Save_GetTeamRecord(0, D_800972C0, arg1), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, D_800972C0));
            break;
        case 17:
            Save_RestoreRecord(func_80050F60(0, arg1), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, arg1));
            break;
        case 18:
            Save_RestoreRecord((s32)Save_GetItemStorageRecord(0, arg1), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
            break;
        case 19:
            Save_RestoreRecord((s32)Save_GetAcademyRecord(0), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
            break;
        case 20:
            Save_RestoreRecord((s32)Save_GetProgressRecord(0), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
            break;
        case 21:
            Save_RestoreRecord(Save_GetSuspendRecord(0), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
            break;
        case 22:
            Save_RestoreRecord((s32)Save_GetMailListRecord(0), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
            break;
        case 23:
            Save_RestoreRecord((s32)Save_GetMailSlotsRecord(0), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
            break;
        case 24:
            Save_RestoreRecord((s32)Save_GetCustomRulesRecord(0), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
            break;
        case 25:
            Save_RestoreRecord((s32)Save_GetRecordType19(0), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
            break;
        case 26:
            Save_RestoreRecord((s32)Save_GetRecordType1A(0), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
            break;
        case 27:
            Save_RestoreRecord((s32)Save_GetRecordType1B(0), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
            break;
        case 28:
            Save_RestoreRecord((s32)Save_GetGiftRecipientRecord(0), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
            break;
        case 29:
            Save_RestoreRecord((s32)Save_GetGiftHistoryRecord(0), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
            break;
        case 30:
            Save_RestoreRecord((s32)Save_GetGiftGivenFlagsRecord(0), Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
            break;
    }
}

/* mkdraft:Save_ResetTypedRecord begin */
extern void GbText_EncodeString(u8 *arg0, u8 *arg1);
extern void *Save_GetProgressRecord(s32 arg0);
extern s32 Save_GetRecordBank(s32 arg0, s32 arg1);


/* Writes the default contents of save record type arg0 (entry arg1) in the save bank, as on a
 * blank save; type 20 starts with the six default stages. */
void Save_ResetTypedRecord(s32 arg0, s32 arg1) {
    u8 *p16;
    u8 *p17;
    u8 *p18;
    u8 *p19;
    u8 *p20;
    u8 *p21;
    u8 *p22;
    u8 *p23;
    u8 *p24;
    u8 *p25;
    u8 *p26;
    s32 i;
    u8 *p27;
    u8 *walk27;
    s32 j;
    u8 *p28;
    u8 *walk28;
    s32 k;
    u8 *p29;
    u8 *walk29;
    u8 *p30;

    switch (arg0) {
    case 16:
        p16 = (u8 *)Save_GetTeamRecord(0, D_800972C0, arg1);
        Save_ClearRecord(p16, Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, D_800972C0));
        p16[4] = 0x50;
        return;
    case 17:
        p17 = (u8 *)func_80050F60(0, arg1);
        Save_ClearRecord(p17, Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, arg1));
        p17[4] = 0x50;
        GbText_EncodeString(p17 + 0x10, (arg1 << 5) + D_801281F0);
        p17[0] |= 1;
        return;
    case 18:
        p18 = (u8 *)Save_GetItemStorageRecord(0, arg1);
        Save_ClearRecord(p18, Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
        p18[4] = 0x50;
        return;
    case 19:
        p19 = (u8 *)Save_GetAcademyRecord(0);
        Save_ClearRecord(p19, Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
        p19[0] |= 1;
        p19[0x48] = 0x19;
        p19[0x49] = 0xF;
        p19[0x4A] = 5;
        return;
    case 20:
        p20 = (u8 *)Save_GetProgressRecord(0);
        Save_ClearRecord(p20, Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
        p20[5] |= 1;
        Save_UnlockStage(0x1C);
        Save_UnlockStage(0x19);
        Save_UnlockStage(0x18);
        Save_UnlockStage(0x17);
        Save_UnlockStage(0x1A);
        Save_UnlockStage(0x1B);
        p20[0] |= 1;
        return;
    case 21:
        p21 = (u8 *)Save_GetSuspendRecord(0);
        Save_ClearRecord(p21, Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
        ((unk_func_800535D4 *)p21)->unk_02 = 0xFFFF;
        p21[0] |= 1;
        return;
    case 22:
        p22 = (u8 *)Save_GetMailListRecord(0);
        Save_ClearRecord(p22, Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
        p22[0] |= 1;
        return;
    case 23:
        p23 = (u8 *)Save_GetMailSlotsRecord(0);
        Save_ClearRecord(p23, Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
        p23[0] |= 1;
        return;
    case 24:
        p24 = (u8 *)Save_GetCustomRulesRecord(0);
        Save_ClearRecord(p24, Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
        p24[0] |= 1;
        return;
    case 25:
        p25 = (u8 *)Save_GetRecordType19(0);
        Save_ClearRecord(p25, Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
        p25[0] |= 1;
        /* fallthrough */
    case 26:
        p26 = (u8 *)Save_GetRecordType1A(0);
        Save_ClearRecord(p26, Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
        p26[0] |= 1;
        return;
    case 27:
        p27 = (u8 *)Save_GetRecordType1B(0);
        Save_ClearRecord(p27, Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
        i = 0;
        walk27 = p27;
        do {
            i += 4;
            walk27[0x17C] = 0x50;
            walk27[0x2F4] = 0x50;
            walk27[0x46C] = 0x50;
            walk27 += 0x5E0;
            walk27[-0x5DC] = 0x50;
        } while (i != 8);
        p27[0] |= 1;
        return;
    case 28:
        p28 = (u8 *)Save_GetGiftRecipientRecord(0);
        Save_ClearRecord(p28, Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
        j = 2;
        p28[0xA] = 0x50;
        p28[0x1E] = 0x50;
        walk28 = p28 + 0x28;
        while (1) {
            j += 4;
            walk28[0x1E] = 0x50;
            walk28[0x32] = 0x50;
            walk28[0x46] = 0x50;
            walk28 += 0x50;
            walk28[-0x46] = 0x50;
            if (j == 0x32) break;
        }
        p28[0] |= 1;
        return;
    case 29:
        p29 = (u8 *)Save_GetGiftHistoryRecord(0);
        Save_ClearRecord(p29, Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
        k = 0;
        walk29 = p29;
        while (1) {
            k += 4;
            walk29[0x16] = 0x50;
            walk29[0x26] = 0x50;
            walk29[0x36] = 0x50;
            walk29 += 0x40;
            walk29[-0x3A] = 0x50;
            if (k == 0x64) break;
        }

        p29[0] |= 1;
        return;
    case 30:
        p30 = (u8 *)Save_GetGiftGivenFlagsRecord(0);
        Save_ClearRecord(p30, Save_GetRecordSize(arg0), Save_GetRecordBank(arg0, -1));
        p30[0] |= 1;
        return;
    default:
        return;
    }
}
/* mkdraft:Save_ResetTypedRecord end */

extern void Save_CommitTypedRecord(s32,s32);

/* If save bank `arg0` is loaded, rewrites the footer of every record it holds (Save_CommitTypedRecord):
 * bank 0 team groups 0-3; bank 1 groups 4-5, box 0, types 0x16/0x17; bank 2 boxes 1-13; bank 3 types
 * 0x12-0x15 and 0x18-0x1E. */
void Save_CommitBankRecords(s32 arg0) {
    s32 i;
    s32 saved;
    if ((((Func80051780Entry *)&D_801281C0)[arg0].unk0 & 1) != 0) {
        saved = D_800972C0;
        switch (arg0) {
        case 0:
            for (D_800972C0 = 0; D_800972C0 < 4; D_800972C0++) {
                for (i = 0; i != 10; i++) Save_CommitTypedRecord(0x10, i);
            }
            break;
        case 1:
            for (D_800972C0 = 4; D_800972C0 < 6; D_800972C0++) {
                for (i = 0; i != 10; i++) Save_CommitTypedRecord(0x10, i);
            }
            for (i = 0; i != 1; i++) Save_CommitTypedRecord(0x11, i);
            Save_CommitTypedRecord(0x16, 0);
            Save_CommitTypedRecord(0x17, 0);
            break;
        case 2:
            for (i = 1; i != US_JP(14, 9); i++) Save_CommitTypedRecord(0x11, i);
            break;
        case 3:
            Save_CommitTypedRecord(0x14, 0);
            Save_CommitTypedRecord(0x15, 0);
            Save_CommitTypedRecord(0x18, 0);
            Save_CommitTypedRecord(0x19, 0);
            Save_CommitTypedRecord(0x1A, 0);
            Save_CommitTypedRecord(0x1B, 0);
            Save_CommitTypedRecord(0x1C, 0);
            Save_CommitTypedRecord(0x1D, 0);
            Save_CommitTypedRecord(0x1E, 0);
            for (i = 0; i != 2; i++) Save_CommitTypedRecord(0x12, i);
            Save_CommitTypedRecord(0x13, 0);
            break;
        }
        D_800972C0 = saved;
    }
}

extern void Save_CommitBankRecords(s32);

/* Runs Save_CommitBankRecords on save banks 0-3. No caller found in code or data. */
void func_800530DC(void) {
    s32 var_s0;

    var_s0 = 0;
    do {
        Save_CommitBankRecords(var_s0);
        var_s0 += 1;
    } while (var_s0 != 4);
}

extern void Save_ResetTypedRecord(s32,s32); extern void Save_CommitTypedRecord(s32,s32); void Save_ResetAndCommitTypedRecord(s32 a0,s32 a1){Save_ResetTypedRecord(a0,a1);Save_CommitTypedRecord(a0,a1);}

extern void func_800555B4(s32);
extern void func_8005565C(s32);
/* Resets every record of each loaded save bank (0-3) to its blank-save default and commits it (the bank helpers called with 1 use Save_ResetAndCommitTypedRecord),
 * then selects team group 0 (D_800972C0). Called from the Options fragment (//@src/fragments/options/fragment22_14B090.c).
 * pj64 (Dec 20 hunt on a382167): hit deleting saved data in Options, called from func_827020F4+0x34. */
void Save_ResetLoadedBanks(void) {
    u8 *record = (u8 *)&D_801281C0;
    s32 i = 0;
    do {
        if ((*(s32 *)record & 1) != 0) {
            switch (i) {
            case 0: func_800555B4(1); break;
            case 1: func_8005565C(1); break;
            case 2: func_8005577C(1); break;
            case 3: func_800557E4(1); break;
            }
        }
        i += 1;
        record += 0xC;
    } while (i != 4);
    { extern s32 D_800972C0; D_800972C0 = 0; }
}

/* Returns how many entries save record type arg0 holds: 6 Pokemon per team (0x10) and 20 per PC box (0x11), the
 * counts the save editor in pj64-pokestadium-debug confirms in the US game. Called by Save_SetRecordEntryCount,
 * Save_IncrementRecordEntryCount, Save_WriteRecordEntry, the Lab PC and the Lab common code. */
s32 Save_GetRecordCapacity(s32 arg0) {
    s32 result = 0;
    switch (arg0) {
    case 0x10: result = 0x6; break;
    case 0x11: result = US_JP(0x14, 0x1E); break;
    case 0x13: result = 0x2D; break;
    case 0x12: result = 0xFA; break;
    case 0x16: result = 0x32; break;
    case 0x17: result = 0x1E; break;
    case 0x18: result = 0x8; break;
    case 0x19: result = 0x6; break;
    case 0x1A: result = 0x1; break;
    case 0x1B: result = 0x8; break;
    case 0x1C: result = 0x32; break;
    case 0x1D: result = 0x64; break;
    case 0x1E: result = 0x46; break;
    }
    return result;
}

/* Returns how many separate lists save record type arg0 has: 14 PC boxes for 0x11, 1 for team records (0x10), 0 for
 * other types. Stadium 2 counterpart of GbSave_GetRecordListCount; called by the Lab PC and Pokemon Lab fragments. */
s32 Save_GetRecordListCount(s32 arg0){s32 result=0;switch(arg0){case 0x10:result=1;break;case 0x11:result=US_JP(0xE, 9);break;}return result;}

/* Returns the in-memory size of one entry of save record type arg0: 0x58 for a team or box Pokemon, the size
 * func_80051830 expands each stored 0x3C-byte Pokemon to. Called by Deck_InitializeSaveBackend. */
s32 Save_GetRecordEntrySize(s32 arg0) {
    s32 result = 0;
    switch (arg0) {
    case 0x10: result = US_JP(0x58, 0x54); break;
    case 0x11: result = US_JP(0x58, 0x54); break;
    case 0x12: result = 0x2; break;
    case 0x13: result = 0x1; break;
    case 0x16: result = 0x76; break;
    case 0x17: result = 0x76; break;
    case 0x18: result = 0x44; break;
    case 0x19: result = US_JP(0x490, 0x480); break;
    case 0x1A: result = US_JP(0x490, 0x480); break;
    case 0x1B: result = US_JP(0x220, 0x208); break;
    case 0x1C: result = 0x14; break;
    case 0x1D: result = 0x10; break;
    case 0x1E: result = 0x1; break;
    }
    return result;
}

s32 Deck_IsSaveEntryPresent(void *arg0, void *arg1) { return Save_IsTypedRecordFlagSet(arg0, arg1, 1); }

/* Returns the owner trainer ID (u16 at +2) of entry arg1 of save record type 0x10 (team), 0x11 (PC box) or 0x12 (item list), or -1 if the entry is not present.
 * Called by the menu widget and debug registered Pokemon editor fragments. */
s32 Save_GetEntryTrainerId(s32 arg0, s32 arg1) {
    s32 result = -1;
    if (Deck_IsSaveEntryPresent((void *)arg0, (void *)arg1)) {
        switch (arg0) {
        case 0x10:
            result = ((u16 *)Save_GetTeamRecord(0, D_800972C0, arg1))[1];
            break;
        case 0x11:
            result = ((u16 *)func_80050F60(0, arg1))[1];
            break;
        case 0x12:
            result = ((u16 *)Save_GetItemStorageRecord(0, arg1))[1];
            break;
        default:
            break;
        }
    }
    return result;
}

extern s8 *GbText_DecodeString(s8 *, u8 *);
/* Decodes the owner trainer name (Game Boy charset at +4) of entry arg1 of save record type 0x10, 0x11 or 0x12 into arg2 with GbText_DecodeString (save to buffer);
 * arg2 is left empty if the entry is not present. */
s32 Save_GetEntryTrainerName(s32 arg0, s32 arg1, u8 *arg2) {
    u32 result = 0;
    u8 *next;
    *arg2 = 0;
    if (Deck_IsSaveEntryPresent((void *)arg0, (void *)arg1)) {
        next = 0;
        switch (arg0) {
        case 0x10: next = (u8 *)Save_GetTeamRecord(0, D_800972C0, arg1) + 4; break;
        case 0x11: next = (u8 *)func_80050F60(0, arg1) + 4; break;
        case 0x12: next = (u8 *)Save_GetItemStorageRecord(0, arg1) + 4; break;
        }
        if (next != 0) result = (s32)GbText_DecodeString((s8 *)arg2, next);
    }
    return result;
}

extern u8 D_801281F0[]; u8 *func_800534FC(s32 arg0){u8 *result=NULL;if(arg0>=0&&arg0<US_JP(0xE, 9))result=D_801281F0+arg0*0x20;return result;}

/* Decodes the name of Stadium PC box arg0 (save record type 0x11, Game Boy charset at +0x10) into arg1 (save to buffer); arg1 is left empty if the box record is not present.
 * Inverse of Save_SetBoxName. Called by the Lab PC and Pokemon Lab fragments. */
s32 Save_GetBoxName(s32 arg0, u8 *arg1) {
    s32 result = 0;
    s32 next;
    *arg1 = 0;
    if (Deck_IsSaveEntryPresent((void *)0x11, (void *)arg0) != 0) {
        next = func_80050F60(0, arg0);
        if (next != -0x10) {
            next += 0x10;
            result = (s32)GbText_DecodeString((s8 *)arg1, (u8 *)next);
        }
    }
    return result;
}

extern void GbText_EncodeString(u8 *, u8 *);
extern s32 Save_SetTypedRecordFlags(u32, void *, s16);

/* Writes string arg1 (converted to the Game Boy charset with a 0x50 terminator by GbText_EncodeString) as the name of
 * PC box arg0 at offset 0x10 of the box record (type 0x11), and marks the record dirty. Called by func_88200EDC in
 * the Lab PC (//@src/fragments/lab_pc/fragment31_1736F0.c). */
void Save_SetBoxName(void *arg0, s32 arg1) {
    u8 *v0;
    if (arg1 == 0) {
        return;
    }
    v0 = (u8 *)func_80050F60(0, arg0, arg1);
    GbText_EncodeString(v0 + 0x10, arg1);
    Save_SetTypedRecordFlags(0x11, arg0, 2);
}

extern s32 Save_SetTypedRecordFlags(u32, void *, s16);
extern void GbText_EncodeString(u8 *, u8 *);
/* Writes the owner trainer ID (arg4, at +2) and, when arg3 is not NULL, the name arg3 (encoded to the Game Boy charset at +4) into entry arg1 of save record type 0x10, 0x11 or 0x12,
 * and marks the entry present and dirty (flags 3). Returns 0. */
s32 Save_SetEntryTrainerInfo(s32 arg0, s32 arg1, void *arg2, u8 *arg3, u16 arg4) {
    unk_func_800535D4 *p;
    switch (arg0) {
    case 16:
        p = (unk_func_800535D4 *)Save_GetTeamRecord(0, D_800972C0, arg1);
        if (arg4 >= 0) p->unk_02 = arg4;
        if (arg3 != 0) GbText_EncodeString(p->unk_04, arg3);
        Save_SetTypedRecordFlags(arg0, (void *)arg1, 3);
        break;
    case 17:
        p = (unk_func_800535D4 *)func_80050F60(0, arg1);
        if (arg4 >= 0) p->unk_02 = arg4;
        if (arg3 != 0) GbText_EncodeString(p->unk_04, arg3);
        Save_SetTypedRecordFlags(arg0, (void *)arg1, 3);
        break;
    case 18:
        p = (unk_func_800535D4 *)Save_GetItemStorageRecord(0, arg1);
        if (arg4 >= 0) p->unk_02 = arg4;
        if (arg3 != 0) GbText_EncodeString(p->unk_04, arg3);
        Save_SetTypedRecordFlags(arg0, (void *)arg1, 3);
        break;
    }
    return 0;
}

#ifndef M2C_FIELD /* sweep: m2c --valid-syntax helpers (mirrors mkdraft.py) */
#define M2C_UNK s32
#define M2C_UNK8 s8
#define M2C_UNK16 s16
#define M2C_UNK32 s32
#define M2C_UNK64 s64
#define M2C_FIELD(expr, type, offset) (*(type)((u8*)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) 0
#define M2C_TRAP_IF(cond) ((void)0)
#define M2C_BREAK() ((void)0)
#define M2C_SYNC() ((void)0)
#define M2C_CARRY 0
#define M2C_STRUCT_COPY(dst, src) ((dst) = (src))
#endif

/* Returns how many entries entry arg1 of save record type arg0 holds: the count byte at +1 for list records (teams, boxes, 0x12, 0x16, 0x18-0x1B),
 * or a fixed count for fixed-slot records (0x13: 45, 0x17: 30, 0x1C: 50, 0x1D: 100, 0x1E: 70); 0 for 0x14 and 0x15. */
u8 Save_GetRecordEntryCount(s32 arg0, s32 arg1) {
    u8 var_v1;

    var_v1 = 0;
    switch (arg0) {
    case 16:
        var_v1 = M2C_FIELD(Save_GetTeamRecord(0, D_800972C0, arg1), u8 *, 1);
        break;
    case 17:
        var_v1 = M2C_FIELD(func_80050F60(0, arg1), u8 *, 1);
        break;
    case 18:
        var_v1 = M2C_FIELD(Save_GetItemStorageRecord(0, arg1), u8 *, 1);
        break;
    case 19:
        var_v1 = 0x2D;
        break;
    case 22:
        var_v1 = M2C_FIELD(Save_GetMailListRecord(0), u8 *, 1);
        break;
    case 23:
        var_v1 = 0x1E;
        break;
    case 24:
        var_v1 = M2C_FIELD(Save_GetCustomRulesRecord(0), u8 *, 1);
        break;
    case 25:
        var_v1 = M2C_FIELD(Save_GetRecordType19(0), u8 *, 1);
        break;
    case 26:
        var_v1 = M2C_FIELD(Save_GetRecordType1A(0), u8 *, 1);
        break;
    case 27:
        var_v1 = M2C_FIELD(Save_GetRecordType1B(0), u8 *, 1);
        break;
    case 28:
        var_v1 = 0x32;
        break;
    case 29:
        var_v1 = 0x64;
        break;
    case 30:
        var_v1 = 0x46;
        break;
    }
    return var_v1;
}
/* Sets the entry count (byte 1) of save record type arg0 / list arg1 to arg2 when arg2 is below the type's capacity
 * (Save_GetRecordCapacity), and marks the record dirty. Called by Deck_InitializeSaveBackend. */
void Save_SetRecordEntryCount(s32 arg0, s32 arg1, s32 arg2) {
    if (arg2 < Save_GetRecordCapacity(arg0)) {
        switch (arg0) {
            case 16:
                ((s8 *)Save_GetTeamRecord(0, D_800972C0, arg1))[1] = arg2;
                break;
            case 17:
                ((s8 *)func_80050F60(0, arg1))[1] = arg2;
                break;
            case 18:
                ((s8 *)Save_GetItemStorageRecord(0, arg1))[1] = arg2;
                break;
            case 22:
                ((s8 *)Save_GetMailListRecord(0))[1] = arg2;
                break;
            case 24:
                ((s8 *)Save_GetCustomRulesRecord(0))[1] = arg2;
                break;
            case 25:
                ((s8 *)Save_GetRecordType19(0))[1] = arg2;
                break;
            case 26:
                ((s8 *)Save_GetRecordType1A(0))[1] = arg2;
                break;
            case 27:
                ((s8 *)Save_GetRecordType1B(0))[1] = arg2;
                break;
        }
        Save_SetTypedRecordFlags(arg0, (u8 *)arg1, 2);
    }
}

#ifndef M2C_FIELD /* sweep: m2c --valid-syntax helpers (mirrors mkdraft.py) */
#define M2C_UNK s32
#define M2C_UNK8 s8
#define M2C_UNK16 s16
#define M2C_UNK32 s32
#define M2C_UNK64 s64
#define M2C_FIELD(expr, type, offset) (*(type)((u8*)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) 0
#define M2C_TRAP_IF(cond) ((void)0)
#define M2C_BREAK() ((void)0)
#define M2C_SYNC() ((void)0)
#define M2C_CARRY 0
#define M2C_STRUCT_COPY(dst, src) ((dst) = (src))
#endif


/* Adds one to the entry count (byte 1) of save record type arg0 / list arg1 when it is below the type's capacity, and
 * marks the record dirty. Called by Save_WriteRecordEntry. */
void Save_IncrementRecordEntryCount(s32 arg0, s32 arg1) {
    s32 temp_s0;

    temp_s0 = Save_GetRecordEntryCount(arg0, arg1);
    if (temp_s0 < Save_GetRecordCapacity(arg0)) {
        switch (arg0) {
        case 16:
            M2C_FIELD(Save_GetTeamRecord(0, D_800972C0, arg1), s8 *, 1) = (s8) (temp_s0 + 1);
            break;
        case 17:
            M2C_FIELD(func_80050F60(0, arg1), s8 *, 1) = (s8) (temp_s0 + 1);
            break;
        case 18:
            M2C_FIELD(Save_GetItemStorageRecord(0, arg1), s8 *, 1) = (s8) (temp_s0 + 1);
            break;
        case 22:
            M2C_FIELD(Save_GetMailListRecord(0), s8 *, 1) = (s8) (temp_s0 + 1);
            break;
        case 24:
            M2C_FIELD(Save_GetCustomRulesRecord(0), s8 *, 1) = (s8) (temp_s0 + 1);
            break;
        case 25:
            M2C_FIELD(Save_GetRecordType19(0), s8 *, 1) = (s8) (temp_s0 + 1);
            break;
        case 26:
            M2C_FIELD(Save_GetRecordType1A(0), s8 *, 1) = (s8) (temp_s0 + 1);
            break;
        case 27:
            M2C_FIELD(Save_GetRecordType1B(0), s8 *, 1) = (s8) (temp_s0 + 1);
            break;
        }
        Save_SetTypedRecordFlags(arg0, (u8 *) arg1, 2);
    }
}
extern void GbMail_ImportRecord(void);
/* Calls GbMail_ImportRecord; Deck_ReadSaveEntry calls it with two arguments it ignores for mail record entries (0x16, 0x17).
 * pj64 (Dec 20 hunt on a382167): hit in scene "lab pc list", called from Deck_ReadSaveEntry+0x154. */
void func_80053A30(void) {
    GbMail_ImportRecord();
}

/* Unpacks a stored record 0x1B entry (arg1) into arg0: its name (GbText_DecodeString), word 0x0C and six Pokemon expanded
 * from 0x3C to 0x58 bytes by func_80051830. Called by Deck_ReadSaveEntry.
 * JP Mobile Stadium only: record type 0x1B (27) is only opened by //@src/fragments/mobile_stadium/fragment7_C4C10.c. */
void func_80053A50(u8 *arg0, u8 *arg1) {
    u8 *destination;
    u8 *source;
    s32 offset;

    GbText_DecodeString((s8 *)arg0, arg1);
    destination = ((unk_func_80053A50 *)arg0)->unk_10;
    offset = 0;
    ((unk_func_80053A50 *)arg0)->unk_0C = ((unk_func_80053A50 *)arg1)->unk_0C;
    source = ((unk_func_80053A50 *)arg1)->unk_10;
    do {
        func_80051830(destination, source);
        offset += 0x3C;
        destination += US_JP(0x58, 0x54);
        source += 0x3C;
    } while (offset != 0x168);
}

/* Unpacks a record 0x1C entry: three halfwords and a Game Boy-charset name. Called by Deck_ReadSaveEntry.
 * pj64 (Dec 20 hunt on a382167): hit in scene "mystery gift", called from Deck_ReadSaveEntry+0x240. */
void func_80053AC8(u16 *a0,u16 *a1){a0[0]=a1[0];a0[1]=a1[1];a0[2]=a1[2];GbText_DecodeString((s8 *)(a0+4),(u8 *)(a1+4));}

/* Unpacks a record 0x1D entry: two halfwords and a Game Boy-charset name. Called by Deck_ReadSaveEntry.
 * pj64 (Dec 20 hunt on a382167): hit in scene "mystery gift", called from Deck_ReadSaveEntry+0x264. */
void func_80053B04(u16 *a0,u16 *a1){a0[0]=a1[0];a0[1]=a1[1];GbText_DecodeString((s8 *)(a0+2),(u8 *)(a1+2));}

extern void _bcopy(void *, void *, s32);

// One slot of the 0x20C-byte save record (Save_GetRecordSize(0x12)) that Save_GetItemStorageRecord
// returns: the slot array starts at record+0x10 and case 18 copies slot arg2 (stride 2)
// into arg3. Save_WriteRecordEntry writes a slot back with two separate `sb`, so the slot is a
// byte pair rather than a u16.


/* Copies Pokemon arg2 of entry arg1 of save deck type arg0 into arg3, converting the 0x3C-byte
 * saved record to the 0x58-byte Pokemon record. Returns 1 if the slot exists. */
s32 Deck_ReadSaveEntry(s32 arg0, s32 arg1, s32 arg2, u8 *arg3)
{
#ifndef CC_CHECK
  // func_80053A30 is defined above as `void func_80053A30(void)`; cases 22 and 23 pass
  // it two arguments that its body ignores. IDO accepts the extra arguments through
  // this unprototyped declaration, but the GCC-based cc-check keeps the prototype
  // from the definition, so its branch below calls through a cast instead.
  void func_80053A30();
#endif
  s32 result = 0;
  if (arg2 < Save_GetRecordEntryCount(arg0, arg1))
  {
    switch ((u32) arg0)
    {
      case 16:
        func_80051830(arg3, (((u8 *) Save_GetTeamRecord(0, D_800972C0, arg1)) + (arg2 * 0x3C)) + 0x10);
        break;

      case 17:
        func_80051830(arg3, (((u8 *) func_80050F60(0, arg1)) + (arg2 * 0x3C)) + 0x20);
        break;

      case 18:
        *(unk_func_80051028_Entry *) arg3 = *(unk_func_80051028_Entry *) (((u8 *) Save_GetItemStorageRecord(0, arg1)) + (arg2 * 2) + 0x10);
        break;

      case 19:
        *((u8 *) arg3) = *((((u8 *) Save_GetAcademyRecord(0)) + arg2) + 2);
        break;

      case 22:
#ifdef CC_CHECK
        ((void (*)()) func_80053A30)(arg3, (((u8 *) Save_GetMailListRecord(0)) + (arg2 * US_JP(0x2F, 0x2A))) + 2);
#else
        func_80053A30(arg3, (((u8 *) Save_GetMailListRecord(0)) + (arg2 * US_JP(0x2F, 0x2A))) + 2);
#endif
        break;

      case 23:
#ifdef CC_CHECK
        ((void (*)()) func_80053A30)(arg3, (((u8 *) Save_GetMailSlotsRecord(0)) + (arg2 * US_JP(0x2F, 0x2A))) + 2);
#else
        func_80053A30(arg3, (((u8 *) Save_GetMailSlotsRecord(0)) + (arg2 * US_JP(0x2F, 0x2A))) + 2);
#endif
        break;

      case 24:
        func_80051890(arg3, (((u8 *) Save_GetCustomRulesRecord(0)) + (arg2 * 0x48)) + 4);
        break;

      case 25:
        _bcopy((((u8 *) Save_GetRecordType19(0)) + (arg2 * 0x480)) + 8, arg3, 0x480);
        break;

      case 26:
        _bcopy((((u8 *) Save_GetRecordType1A(0)) + (arg2 * 0x480)) + 8, arg3, 0x480);
        break;

      case 27:
        func_80053A50(arg3, (((u8 *) Save_GetRecordType1B(0)) + (arg2 * 0x178)) + 4);
        break;

      case 28:
        func_80053AC8(arg3, (u16 *) ((((u8 *) Save_GetGiftRecipientRecord(0)) + (arg2 * 0x14)) + 2));
        break;

      case 29:
        func_80053B04(arg3, (u16 *) ((((u8 *) Save_GetGiftHistoryRecord(0)) + (arg2 * 0x10)) + 2));
        break;

      case 30:
        *((u8 *) arg3) = *((((u8 *) Save_GetGiftGivenFlagsRecord(0)) + arg2) + 4);
        break;

    }

    result = 1;
  }
  return result;
}

extern void GbMail_ExportRecord(s32,s32); void func_80053DDC(s32 a0,s32 a1){GbMail_ExportRecord(a1,a0);}

/* Packs an in-memory record 0x1B entry (arg0) into its stored layout (arg1); inverse of func_80053A50.
 * Called by Save_WriteRecordEntry.
 * JP Mobile Stadium only: record type 0x1B (27) is only opened by //@src/fragments/mobile_stadium/fragment7_C4C10.c. */
void func_80053E08(u8 *arg0, u8 *arg1) {
    u8 *var_s2;
    s32 var_s1;
    u8 *var_s0;
    GbText_EncodeString(arg1, arg0);
    var_s0 = ((unk_func_80053A50 *)arg0)->unk_10;
    var_s1 = 0;
    var_s2 = ((unk_func_80053A50 *)arg1)->unk_10;
    ((unk_func_80053A50 *)arg1)->unk_0C = ((unk_func_80053A50 *)arg0)->unk_0C;
    do {
        func_80051864((s32)var_s0, (s32)var_s2);
        var_s1 += 0x3C;
        var_s0 += US_JP(0x58, 0x54);
        var_s2 += 0x3C;
    } while (var_s1 != 0x168);
}

/* Packs a record 0x1C entry; inverse of func_80053AC8. Called by Save_WriteRecordEntry.
 * pj64 (Dec 20 hunt on a382167): hit in scene "mystery gift", called from Save_WriteRecordEntry+0x270. */
void func_80053E8C(u8 *arg0, u8 *arg1) {
    ((unk_func_80053E8C *)arg1)->unk_00 = ((unk_func_80053E8C *)arg0)->unk_00;
    ((unk_func_80053E8C *)arg1)->unk_02 = ((unk_func_80053E8C *)arg0)->unk_02;
    ((unk_func_80053E8C *)arg1)->unk_04 = ((unk_func_80053E8C *)arg0)->unk_04;
    GbText_EncodeString(((unk_func_80053E8C *)arg1)->unk_08, ((unk_func_80053E8C *)arg0)->unk_08);
}

/* Packs a record 0x1D entry; inverse of func_80053B04. Called by Save_WriteRecordEntry.
 * pj64 (Dec 20 hunt on a382167): hit in scene "mystery gift", called from Save_WriteRecordEntry+0x294. */
void func_80053ECC(u8 *arg0, u8 *arg1) {
    ((unk_func_80053ECC *)arg1)->unk_00 = ((unk_func_80053ECC *)arg0)->unk_00;
    ((unk_func_80053ECC *)arg1)->unk_02 = ((unk_func_80053ECC *)arg0)->unk_02;
    GbText_EncodeString(((unk_func_80053ECC *)arg1)->unk_04, ((unk_func_80053ECC *)arg0)->unk_04);
}

/* mkdraft:Save_WriteRecordEntry begin */

// Copy arg3 into entry arg2 of the table selected by arg0 for owner arg1, when arg2 is
// below that table's count, or equal to it and below its capacity. Only tables 0x10-0x13
// and 0x16-0x1E have a case; 0x14 and 0x15 copy nothing.
/* Writes list entry arg2 of save record arg0 (entry arg1 for teams, boxes and item lists) from arg3, converting to the stored layout (Pokemon packed to 0x3C bytes, mail with
 * GbMail_ExportRecord, rule sets, Game Boy-charset names). Writes only an existing entry or the next free one within Save_GetRecordCapacity;
 * appending increments the count, overwriting marks the entry dirty. Types 0x14 and 0x15 have no case. Returns 1 when written. */
s32 Save_WriteRecordEntry(s32 arg0, s32 arg1, s32 arg2, u8 *arg3) {
    s32 result = 0;
    s32 capacity = Save_GetRecordCapacity(arg0);
    s32 count = Save_GetRecordEntryCount(arg0, arg1);
    u8 *entry;

    if ((arg2 < count) || ((arg2 == count) && (arg2 < capacity))) {
        switch (arg0) {
        case 0x10:
            func_80051864((s32)arg3, (s32)((u8 *)Save_GetTeamRecord(0, D_800972C0, arg1) + arg2 * 0x3C + 0x10));
            break;
        case 0x11:
            func_80051864((s32)arg3, (s32)((u8 *)func_80050F60(0, arg1) + arg2 * 0x3C + 0x20));
            break;
        case 0x12:
            entry = (u8 *)Save_GetItemStorageRecord(0, arg1);
            // A two-byte struct copy; the single struct assignment makes one source
            // load per byte (lbu t4 / lbu t3), matching the retail register pair.
            *(struct pair *)&entry[arg2 * 2 + 0x10] = *(struct pair *)arg3;
            break;
        case 0x13:
            entry = (u8 *)Save_GetAcademyRecord(0);
            entry[arg2 + 2] = arg3[0];
            break;
        case 0x16:
            func_80053DDC((s32)arg3, (s32)((u8 *)Save_GetMailListRecord(0) + arg2 * US_JP(0x2F, 0x2A) + 2));
            break;
        case 0x17:
            func_80053DDC((s32)arg3, (s32)((u8 *)Save_GetMailSlotsRecord(0) + arg2 * US_JP(0x2F, 0x2A) + 2));
            break;
        case 0x18:
            func_800519AC(arg3, (u8 *)Save_GetCustomRulesRecord(0) + arg2 * 0x48 + 4);
            break;
        case 0x19:
            _bcopy(arg3, (u8 *)Save_GetRecordType19(0) + arg2 * 0x480 + 8, 0x480);
            break;
        case 0x1A:
            _bcopy(arg3, (u8 *)Save_GetRecordType1A(0) + arg2 * 0x480 + 8, 0x480);
            break;
        case 0x1B:
            func_80053E08(arg3, (u8 *)Save_GetRecordType1B(0) + arg2 * 0x178 + 4);
            break;
        case 0x1C:
            func_80053E8C(arg3, (u8 *)Save_GetGiftRecipientRecord(0) + arg2 * 0x14 + 2);
            break;
        case 0x1D:
            func_80053ECC(arg3, (u8 *)Save_GetGiftHistoryRecord(0) + arg2 * 0x10 + 2);
            break;
        case 0x1E:
            entry = (u8 *)Save_GetGiftGivenFlagsRecord(0);
            entry[arg2 + 4] = arg3[0];
            break;
        }
        if (arg2 == count) {
            Save_IncrementRecordEntryCount(arg0, arg1);
        } else {
            Save_SetTypedRecordFlags(arg0, (u8 *)arg1, 2);
        }
        result = 1;
    }
    return result;
}
/* mkdraft:Save_WriteRecordEntry end */

extern void *Save_GetProgressRecord(s32);

/* Copies the 8-byte GB Tower block at offset 0x14 of the progress record (type 0x14) into arg0.
 * Game_State04_GbTower (//@src/66B50.c) passes bytes 0 and 1, bit 0 of byte 2 and the halfword at 4 to GbTower_Start,
 * which stores them at 0x220A, 0x220B, 0x220C and 0x2208 (buttonBindings) of the emulator state; the emulator uses
 * 0x220A/0x220B as a 0-2 setting for Gen 1 and Gen 2 cartridges, then GbTower_Stop hands them back and this block is
 * saved again. Also read by the Stadium select, Transfer Pak select and demo scene fragments (pj64: called by
 * func_82100658 when the Stadium select hub loads). */
void Save_GetGbTowerSettings(Pair80054210 *arg0) {
    Pair80054210 *v0 = (Pair80054210 *)((u8 *)Save_GetProgressRecord(0) + 0x14);
    *arg0 = *v0;
}

extern s32 _bcmp(const void *, const void *, s32);
/* Stores the 8-byte GB Tower block arg0 (see Save_GetGbTowerSettings) at offset 0x14 of the progress record and marks
 * it dirty when it changed. Called by Game_State04_GbTower after a GB Tower session and by the Transfer Pak select,
 * demo scene (func_8290FDB0 sets byte 0) and debug backup editor fragments. */
void Save_SetGbTowerSettings(Pair80054210 *arg0) {
    Pair80054210 *temp_v0;
    if (_bcmp(arg0, (u8 *)Save_GetProgressRecord(0) + 0x14, sizeof(Pair80054210)) != 0) {
        temp_v0 = (Pair80054210 *)((u8 *)Save_GetProgressRecord(0) + 0x14);
        *temp_v0 = *arg0;
        Save_SetTypedRecordFlags(0x14, 0, 2);
    }
}

s32 Deck_ReadSaveEntry(s32 arg0, s32 arg1, s32 arg2, u8 *arg3);

/* Returns entry byte arg0 (0-44) of save record type 0x13 (the Academy record, +2 + arg0), read through Deck_ReadSaveEntry; 0 if unread.
 * Bit n of the byte marks that entry cleared in Academy course n (0-2): func_8AC00334 tests it, func_8AC002D8 sets it (from the Pokemon Quiz), and
 * Fragment43_TryGrantCompletionReward (//@src/fragments/academy_shared_library/fragment43_1E5A10.c) sets section flag 6 + n once entries 0-19 (course 0) or 0-10 (courses 1, 2) all have it. */
u8 Save_GetAcademyEntry(s32 arg0) {
    u8 sp1F;

    sp1F = 0;
    Deck_ReadSaveEntry(0x13, 0, arg0, &sp1F);
    return sp1F;
}

extern s32 Save_WriteRecordEntry(s32, s32, s32, u8 *);

/* Writes byte arg1 as entry arg0 of save record 0x13 through Save_WriteRecordEntry. Called by func_8AC002D8
 * (//@src/fragments/academy_shared_library/fragment43_1E5A10.c) and the debug_ogawanoyu fragment.
 * pj64 (Dec 20 hunt on a382167, debug menu patch): hit in scene "ogawanoyu", called from func_8FA010B0+0x48. */
void func_800542E4(s32 arg0, u8 arg1) {
    u8 sp1F;

    sp1F = arg1;
    Save_WriteRecordEntry(0x13, 0, arg0, &sp1F);
}

/* Returns the Academy Library item flags (byte 1 of save record 0x13, the Academy record), or 0 if the
 * record's bank is not loaded. Bits 0-5 unlock the hidden Library items (items 187, 189, 116, 70, 115,
 * 129 in fragment 44); debug_ogawanoyu prints it as "Item flag = 0x%02X". */
u8 Save_GetAcademyItemFlags(void) {
    u8 result = 0;
    if ((((Func80051780Entry *)&D_801281C0)[Save_GetRecordBank(0x13, -1)].unk0 & 1) != 0) {
        result = ((unk_func_800510CC *)Save_GetAcademyRecord(0))->unk_01;
    }
    return result;
}

extern s32 Save_SetTypedRecordFlags(u32, void *, s16);

/* Sets the Academy Library item flags (byte 1 of save record 0x13) to arg0 and marks the record dirty.
 * Returns 1 if it changed. Counterpart of Save_GetAcademyItemFlags. */
s32 Save_SetAcademyItemFlags(u8 arg0) {
    s32 result = 0;
    if ((((Func80051780Entry *)&D_801281C0)[Save_GetRecordBank(0x13, -1)].unk0 & 1) != 0) {
        if (arg0 != ((unk_func_800510CC *)Save_GetAcademyRecord(0))->unk_01) {
            ((unk_func_800510CC *)Save_GetAcademyRecord(0))->unk_01 = arg0;
            Save_SetTypedRecordFlags(0x13, 0, 2);
            result = 1;
        }
    }
    return result;
}

/* Returns byte arg0 (0-15) of the array at 0x2F in save record 0x13, or 0 when its bank is not loaded. Called by
 * Earl's Pokemon Academy (//@src/fragments/earls_pokemon_academy/fragment44_20F140.c) and the debug_ogawanoyu fragment.
 * pj64 (Dec 20 hunt on a382167): hit in scene "academy vs battle", called from func_8AF21D14+0x130. */
u8 func_80054410(s32 arg0) {
    u8 result = 0;
    if ((((Func80051780Entry *)&D_801281C0)[Save_GetRecordBank(0x13, -1)].unk0 & 1) != 0 && arg0 < 0x10) {
        result = ((unk_func_800510CC *)Save_GetAcademyRecord(0))->unk_2F[arg0];
    }
    return result;
}

extern s32 Save_SetTypedRecordFlags(u32, void *, s16);

/* Sets byte arg0 (0-15) of the array at 0x2F in save record 0x13 to arg1 and marks the record dirty; returns 1 when it
 * changed. Called by Earl's Pokemon Academy and the debug_ogawanoyu fragment.
 * pj64 (Dec 20 hunt on a382167, debug menu patch): hit in scene "ogawanoyu", called from func_8FA0125C+0x120. */
s32 func_80054488(s32 arg0, u8 arg1) {
    s32 result = 0;
    Func80051780Entry *record;
    record = &((Func80051780Entry *)&D_801281C0)[Save_GetRecordBank(0x13, -1)];
    if (arg0 < 0x10 && (record->unk0 & 1) != 0 &&
        arg1 != ((unk_func_800510CC *)Save_GetAcademyRecord(0))->unk_2F[arg0]) {
        ((unk_func_800510CC *)Save_GetAcademyRecord(0))->unk_2F[arg0] = arg1;
        Save_SetTypedRecordFlags(0x13, 0, 2);
        result = 1;
    }
    return result;
}

/* Returns the clear flag of Academy section `arg0` (0-8: three classes, each with battle 0-2, exam 3-5
 * and lecture 6-8; save record 0x13 + 0x3F), or 0 if the record's bank is not loaded. The medals are a
 * separate field (+0x4B, func_80054794). */
u8 Save_GetAcademySectionClearFlag(s32 arg0) {
    u8 result = 0;
    if ((((Func80051780Entry *)&D_801281C0)[Save_GetRecordBank(0x13, -1)].unk0 & 1) != 0 && arg0 < 9) {
        result = ((unk_func_800510CC *)Save_GetAcademyRecord(0))->unk_3F[arg0];
    }
    return result;
}

extern s32 Save_SetTypedRecordFlags(u32, void *, s16);

/* Sets the clear flag of Academy section `arg0` (0-8, record 0x13 + 0x3F) to `arg1` and marks the record
 * dirty if it changed. Returns 1 if it changed. */
s32 Save_SetAcademySectionClearFlag(s32 arg0, u8 arg1) {
    s32 result = 0;
    Func80051780Entry *record;
    record = &((Func80051780Entry *)&D_801281C0)[Save_GetRecordBank(0x13, -1)];
    if (arg0 < 9 && (record->unk0 & 1) != 0 &&
        arg1 != ((unk_func_800510CC *)Save_GetAcademyRecord(0))->unk_3F[arg0]) {
        ((unk_func_800510CC *)Save_GetAcademyRecord(0))->unk_3F[arg0] = arg1;
        Save_SetTypedRecordFlags(0x13, 0, 2);
        result = 1;
    }
    return result;
}

/* Returns the Pokemon Quiz best score for difficulty arg0 (0-2) from byte 0x48 + arg0 of save record 0x13. Called by
 * the mini-game select and the Pokemon Quiz (//@src/fragments/pokemon_quiz/fragment45_22FAD0.c).
 * pj64 (Dec 20 hunt on a382167): hit in scene "minigame 1p quiz", called from func_87E11BA4+0x70. */
u8 Save_GetQuizBestScore(s32 arg0) {
    u8 result = 0;
    if ((((Func80051780Entry *)&D_801281C0)[Save_GetRecordBank(0x13, -1)].unk0 & 1) != 0 && arg0 < 3) {
        result = ((unk_func_800510CC *)Save_GetAcademyRecord(0))->unk_48[arg0];
    }
    return result;
}

extern s32 Save_SetTypedRecordFlags(u32, void *, s16);

/* Stores a new Pokemon Quiz best score arg1 for difficulty arg0 (0-2) at byte 0x48 + arg0 of save record 0x13 and marks
 * it dirty; returns 1 when it changed. Called by func_8AB0D20C (//@src/fragments/pokemon_quiz/fragment45_22FAD0.c).
 * pj64 (Dec 20 hunt on a382167): hit setting a new 1P Quiz high score, called from func_8AB0D20C+0x64. */
s32 Save_SetQuizBestScore(s32 arg0, u8 arg1) {
    s32 result = 0;
    Func80051780Entry *record;
    record = &((Func80051780Entry *)&D_801281C0)[Save_GetRecordBank(0x13, -1)];
    if (arg0 < 3 && (record->unk0 & 1) != 0 &&
        arg1 != ((unk_func_800510CC *)Save_GetAcademyRecord(0))->unk_48[arg0]) {
        ((unk_func_800510CC *)Save_GetAcademyRecord(0))->unk_48[arg0] = arg1;
        Save_SetTypedRecordFlags(0x13, 0, 2);
        result = 1;
    }
    return result;
}

/* Returns byte 0x4B of save record 0x13. Called by Earl's Pokemon Academy and the debug_ogawanoyu fragment. */
u8 func_80054794(void) {
    u8 result = 0;
    if ((((Func80051780Entry *)&D_801281C0)[Save_GetRecordBank(0x13, -1)].unk0 & 1) != 0) {
        result = ((unk_func_800510CC *)Save_GetAcademyRecord(0))->unk_4B;
    }
    return result;
}

extern s32 Save_SetTypedRecordFlags(u32, void *, s16);

/* Stores arg0 as byte 0x4B of save record 0x13, marking the record dirty when it changed; returns arg0.
 * Called by Earl's Pokemon Academy and the debug_ogawanoyu fragment.
 * pj64 (Dec 20 hunt on a382167, debug menu patch): hit in scene "ogawanoyu", called from func_8FA00380+0x134. */
u8 func_800547F4(u8 arg0) {
    if ((((Func80051780Entry *)&D_801281C0)[Save_GetRecordBank(0x13, -1)].unk0 & 1) != 0 &&
        arg0 != ((unk_func_800510CC *)Save_GetAcademyRecord(0))->unk_4B) {
        ((unk_func_800510CC *)Save_GetAcademyRecord(0))->unk_4B = arg0;
        Save_SetTypedRecordFlags(0x13, 0, 2);
    }
    return arg0;
}


/* Copies the 16-byte options block (save record 0x14 + 4) into arg0. */
void Save_GetOptions(Quad800548C4 *arg0) {
    Quad800548C4 *v0 = (Quad800548C4 *)((u8 *)Save_GetProgressRecord(0) + 0x4);
    *arg0 = *v0;
}

extern s32 _bcmp(const void *, const void *, s32);
extern void * Save_GetProgressRecord(s32 arg0);
extern s32 Save_SetTypedRecordFlags(u32, void *, s16);


/* Writes the 16-byte options block from arg0 into save record 0x14 and marks it dirty if it changed. */
void Save_SetOptions(Quad800548C4 *arg0) {
    Quad800548C4 *dst;
    if (_bcmp(arg0, (u8 *)Save_GetProgressRecord(0) + 4, 0x10) != 0) {
        dst = (Quad800548C4 *)((u8 *)Save_GetProgressRecord(0) + 4);
        *dst = *arg0;
        Save_SetTypedRecordFlags(0x14, 0, 2);
    }
}


/* Copies the 8-byte block at 0x4C of the progress record (type 0x14) into arg0. Called by the mini-game select,
 * mini-game shared library, Delibird game and debug backup editor fragments. */
void func_8005493C(Pair80054210 *arg0) {
    *arg0 = ((unk_func_80051138 *)Save_GetProgressRecord(0))->unk_4C;
}

extern s32 _bcmp(const void *, const void *, s32);
/* Stores the 8-byte block arg0 at 0x4C of the progress record and marks it dirty when it changed. Called by the
 * mini-game select (//@src/fragments/minigame_select/fragment63_30B540.c) and debug backup editor fragments.
 * pj64 (Dec 20 hunt on a382167, debug menu patch): hit in scene "backup editor", called from func_8F3007B0+0x2D4. */
void func_80054974(Pair80054210 *arg0) {
    unk_func_80051138 *temp_v0;
    if (_bcmp(arg0, &((unk_func_80051138 *)Save_GetProgressRecord(0))->unk_4C, sizeof(Pair80054210)) != 0) {
        temp_v0 = (unk_func_80051138 *)Save_GetProgressRecord(0);
        temp_v0->unk_4C = *arg0;
        Save_SetTypedRecordFlags(0x14, 0, 2);
    }
}


/* Returns the pending Prize Pokemon flag for slot arg0 (0 = Farfetch'd 0x53, 1 = Gligar 0xCF) at offset 0x54 of the
 * progress record. Checked by func_881024F8 in the Pokemon Lab (//@src/fragments/pokemon_lab/fragment30_16D4F0.c).
 * pj64 (Dec 20 hunt on a382167): hit in scene "gen1 red lab inside", called from func_881024F8+0x260. */
u8 Save_GetPrizePokemonFlag(s32 arg0) {
    u8 result = 0;
    unk_func_80051138 *v0;
    if (arg0 >= 0 && arg0 < 2) {
        v0 = (unk_func_80051138 *)Save_GetProgressRecord(0);
        result = v0->unk_54[arg0];
    }
    return result;
}

/* Sets the pending Prize Pokemon flag for slot arg0 (0 = Farfetch'd 0x53, 1 = Gligar 0xCF) at offset 0x54 of the
 * progress record to arg1 and marks it dirty. Set to 1 by the Prize Pokemon award
 * (//@src/fragments/prize_pokemon_award/fragment58_code.c) and cleared to 0 when claimed in the Pokemon Lab
 * (//@src/fragments/pokemon_lab/fragment30_170D70.c).
 * pj64 (Dec 20 hunt on a382167): hit winning Baton Pass Farfetch'd after VS Rival, called from func_834034CC+0x3C. */
void Save_SetPrizePokemonFlag(s32 arg0, u8 arg1) {
    unk_func_80051138 *temp_v0;
    u8 current;
    if ((arg0 >= 0) && (arg0 < 2)) {
        temp_v0 = (unk_func_80051138 *)Save_GetProgressRecord(0);
        current = temp_v0->unk_54[arg0];
        if (current != arg1) {
            temp_v0 = (unk_func_80051138 *)Save_GetProgressRecord(0);
            temp_v0->unk_54[arg0] = arg1;
            Save_SetTypedRecordFlags(0x14, 0, 2);
        }
    }
}

/* Returns whether bit arg0 (0-31) of the stage unlock word (progress record offset 0x0C) is set. The Free Battle rules
 * screen (func_831000FC, //@src/fragments/free_battle_rules/fragment6_code.c) offers stages 0-2 always and the others
 * only when unlocked. pj64: entering Falkner's room in the Gym Leader Castle on a new save ran
 * BattleSetup_GetStageForRoom(0x300, 5) = 0, then this returned 0 and func_826028E0 called Save_UnlockStage(0). */
s32 Save_IsStageUnlocked(s32 arg0) {
    s32 result = 0;
    unk_func_80051138 *temp_v0;
    u32 flags;

    temp_v0 = (unk_func_80051138 *)Save_GetProgressRecord(0);
    flags = temp_v0->unk_0C;
    if ((arg0 >= 0) && (arg0 < 0x20)) {
        result = (flags & (1 << arg0)) != 0;
    }
    return result;
}

extern void * Save_GetProgressRecord(s32 arg0);
extern s32 Save_SetTypedRecordFlags(u32, void *, s16);
/* Sets bit arg0 (0-31) of the stage unlock word (progress record offset 0x0C) and marks the progress record dirty when
 * it changed. Save_ResetTypedRecord unlocks the default stages of a new save; func_826028E0
 * (//@src/fragments/battle_prep/fragment20_128B10.c) unlocks a Castle room's stage when the player enters it
 * (pj64: stage 0 on entering Falkner's room). */
void Save_UnlockStage(s32 arg0) {
    unk_func_80051138 *temp_v0;
    s32 flags;
    temp_v0 = (unk_func_80051138 *)Save_GetProgressRecord(0);
    flags = (s32)temp_v0->unk_0C;
    if ((arg0 >= 0) && (arg0 < 0x20)) {
        flags |= 1 << arg0;
        if (flags != (s32)((unk_func_80051138 *)Save_GetProgressRecord(0))->unk_0C) {
            temp_v0 = (unk_func_80051138 *)Save_GetProgressRecord(0);
            temp_v0->unk_0C = (u32)flags;
            Save_SetTypedRecordFlags(0x14, 0, 2);
        }
    }
}

extern s32 Save_GetRecordBank(s32 arg0, s32 arg1);
extern void func_80051864(s32 a0,s32 a1);
/* Fills save record 0x15 (0x1A0 bytes), the suspend data of a cup or castle run: a 0x20-byte header from arg0, Pokemon count arg2 and arg2 Pokemon packed from
 * 0x58 to 0x3C bytes, and marks it dirty. Called by BattleSetup_SaveSuspendData (//@src/6AA80.c). */
void Save_WriteSuspendData(u8 *arg0, u8 *arg1, s32 arg2) {
    unk_func_800511A4 *temp_v0;
    u8 *var_s0;
    u8 *var_s2;
    s32 var_s1;
    if ((((Func80051780Entry *)&D_801281C0)[Save_GetRecordBank(0x15, -1)].unk0 & 1) != 0) {
        temp_v0 = (unk_func_800511A4 *)Save_GetSuspendRecord(0);
        temp_v0->unk_00 |= 2;
        temp_v0->unk_02 = *(Header54B7C *)arg0;
        temp_v0->unk_22 = arg2;
        for (var_s1 = 0; var_s1 < arg2; var_s1++) {
            func_80051864((s32)(arg1 + var_s1 * US_JP(0x58, 0x54)), (s32)(temp_v0->unk_24 + var_s1 * 0x3C));
        }
    }
}

/* mkdraft:Save_LoadSuspendRecord begin */
extern s32 Save_GetRecordBank(s32 arg0, s32 arg1);


/* Copies the suspend data header (save record 0x15) into arg0 and its Pokemon, converted to 0x58-byte
 * records, into arg1 when not NULL. Returns the number of Pokemon, or 0 if the bank is not loaded. */
s32 Save_LoadSuspendRecord(u8 *arg0, u8 *arg1) {
    unk_func_800511A4 *temp_v0;
    s32 var_s1;
    s16 result = 0;
    if ((((Func80051780Entry *)&D_801281C0)[Save_GetRecordBank(0x15, -1)].unk0 & 1) != 0) {
        temp_v0 = (unk_func_800511A4 *)Save_GetSuspendRecord(0);
        *(Header54B7C *)arg0 = temp_v0->unk_02;
        result = (s16)temp_v0->unk_22;
        if (arg1 != NULL) {
            for (var_s1 = 0; var_s1 < result; var_s1++) {
                func_80051830(arg1 + var_s1 * US_JP(0x58, 0x54), temp_v0->unk_24 + var_s1 * 0x3C);
            }
        }
    }
    return result;
}
/* mkdraft:Save_LoadSuspendRecord end */

/* Returns 1 if suspend data header arg0 is in use (first halfword not 0xFFFF). */
s32 Save_SuspendHeaderIsValid(u16 *arg0)
{
  int new_var;
  Save_GetRecordBank(0x15, -1);
  new_var = (*arg0) != 0xFFFF;
  return new_var;
}

/* mkdraft:Save_FlushBank begin */
extern void _bcopy(void *, void *, s32);


/* If save bank arg0 is loaded and dirty, copies it over its clean copy and writes it to flash twice:
 * the primary pages and the backup 0x200 pages later, erasing each sector first (4 tries per step).
 * Returns 1 if written, 0 if not dirty, -1 on a flash error. */
s32 Save_FlushBank(s32 arg0) {
    Func80051780Entry *entry;
    s32 result;
    s32 temp;
    s32 count;
    s32 offset;
    entry = (Func80051780Entry *)((u8 *)&D_801281C0 + arg0 * 0xC);
    temp = (u32)D_800972B0[arg0] >> 7;
    result = 0;
    if ((entry->unk0 & 1) && (entry->unk0 & 2)) {
        result = 1;
        _bcopy((void *)entry->unk4, (void *)entry->unk8, (u32)D_800972B0[arg0]);
        count = 0;
        while (Flash_EraseSector(arg0) == -1) {
            count++;
            if (count == 4) {
                return -1;
            }
        }
        count = 0;
        offset = arg0 << 7;
        while (Flash_TransferPages(entry->unk4, offset, temp, 1) == -1) {
            count++;
            if (count == 4) {
                return -1;
            }
        }
        count = 0;
        while (Flash_EraseSector(arg0 + 4) == -1) {
            count++;
            if (count == 4) {
                return -1;
            }
        }
        count = 0;
        offset += 0x200;
        while (Flash_TransferPages(entry->unk8, offset, temp, 1) == -1) {
            count++;
            if (count == 4) {
                return -1;
            }
        }
        entry->unk0 &= ~2;
    }
    return result;
}
/* mkdraft:Save_FlushBank end */

extern s32 Save_FlushBank(s32);

/* Flushes the four save banks. Returns a bitmask of the banks that were written. */
s32 Save_FlushDirtyBanks(void) {
    s32 result = 0;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (Save_FlushBank(i)) {
            result |= 1 << i;
        }
    }
    return result;
}

void Save_ResetBank(s32 arg0, u32 arg1) {
    Func80051780Entry *temp_v0;

    if ((arg1 >= 0x424E4B30U) && (arg1 < 0x424E4B34U)) {
        temp_v0 = &((Func80051780Entry *)&D_801281C0)[arg1 - 0x424E4B30];
        temp_v0->unk4 = 0;
        temp_v0->unk0 &= ~3;
        temp_v0->unk8 = 0;
    }
}

extern void _bzero(void *, s32);
/* Allocates save bank arg0 with its clean copy (main pool tag 'BNK0' + bank) and reads both flash
 * copies into them. Returns 1 if allocated. */
s32 Save_AllocateBank(s32 arg0) {
    s32 result = 0;
    s32 size;
    void *data;
    size = D_800972B0[arg0];
    if (((Func80051780Entry *)((u8 *)&D_801281C0 + arg0 * 0xC))->unk4 == 0) {
        data = (void *)main_pool_alloc_with_func(size * 2, 0, arg0 + 0x424E4B30, (s32)Save_ResetBank);
        if (data != 0) {
            _bzero(data, size * 2);
            ((Func80051780Entry *)((u8 *)&D_801281C0 + arg0 * 0xC))->unk4 = (s32)data;
            ((Func80051780Entry *)((u8 *)&D_801281C0 + arg0 * 0xC))->unk8 = (s32)data + size;
            Flash_TransferPages((s32)data, arg0 << 7, (u32)size >> 7, 0);
            Flash_TransferPages(((Func80051780Entry *)((u8 *)&D_801281C0 + arg0 * 0xC))->unk8, (arg0 << 7) + 0x200, (u32)size >> 7, 0);
            result = 1;
        }
    }
    return result;
}

/* Returns 1 if the arg1-byte record at arg0 ends with the footer written by Save_WriteFooter: 'P3', 'v0' and the Save_Checksum sum of the bytes before it. Used by Save_LoadWithRepair to pick a valid copy. */
s32 Save_IsRecordFooterValid(u8 *arg0, s32 arg1) {
    struct Footer {
        u16 magic;
        u16 version;
        u16 checksum;
    } *footer;

    footer = (struct Footer *)(arg0 + arg1 - 6);
    if (footer->magic != 0x5033) {
        return 0;
    }
    if (footer->version != 0x7630) {
        return 0;
    }
    if (footer->checksum != Save_Checksum(arg0, arg1)) {
        return 0;
    }
    return 1;
}

// Reconciles the two copies of save record type arg0 (arg1 selects the entry for
// types 16-18): Save_IsRecordFooterValid checks each copy's footer, a copy with a valid
// footer is copied over one without, and the record is reset when neither is valid.
void Save_LoadWithRepair(s32 arg0, s32 arg1) {
    s32 slot;
    s32 size;
    u8 *backup;
    u8 *primary;

    slot = -1;
    primary = NULL;
    backup = NULL;
    switch (arg0) {
        case 16:
            size = 384;
            slot = D_800972C0;
            primary = (u8 *)Save_GetTeamRecord(0, D_800972C0, arg1);
            backup = (u8 *)Save_GetTeamRecord(1, D_800972C0, arg1);
            break;
        case 17:
            slot = arg1;
            size = US_JP(0x4D8, 0x730);
            primary = (u8 *)func_80050F60(0, arg1);
            backup = (u8 *)func_80050F60(1, arg1);
            break;
        case 18:
            size = 524;
            primary = Save_GetItemStorageRecord(0, arg1);
            backup = Save_GetItemStorageRecord(1, arg1);
            break;
        case 19:
            size = 84;
            primary = Save_GetAcademyRecord(0);
            backup = Save_GetAcademyRecord(1);
            break;
        case 22:
            size = US_JP(0x936, 0x83C);
            primary = Save_GetMailListRecord(0);
            backup = Save_GetMailListRecord(1);
            break;
        case 23:
            size = US_JP(0x58A, 0x4F4);
            primary = Save_GetMailSlotsRecord(0);
            backup = Save_GetMailSlotsRecord(1);
            break;
        case 20:
            size = 96;
            primary = Save_GetProgressRecord(0);
            backup = Save_GetProgressRecord(1);
            break;
        case 21:
            size = 416;
            primary = Save_GetSuspendRecord(0);
            backup = Save_GetSuspendRecord(1);
            break;
        case 24:
            size = 592;
            primary = Save_GetCustomRulesRecord(0);
            backup = Save_GetCustomRulesRecord(1);
            break;
        case 25:
            size = 6928;
            primary = Save_GetRecordType19(0);
            backup = Save_GetRecordType19(1);
            break;
        case 26:
            size = 1168;
            primary = Save_GetRecordType1A(0);
            backup = Save_GetRecordType1A(1);
            break;
        case 27:
            size = 3024;
            primary = Save_GetRecordType1B(0);
            backup = Save_GetRecordType1B(1);
            break;
        case 28:
            size = 1008;
            primary = Save_GetGiftRecipientRecord(0);
            backup = Save_GetGiftRecipientRecord(1);
            break;
        case 29:
            size = 1608;
            primary = Save_GetGiftHistoryRecord(0);
            backup = Save_GetGiftHistoryRecord(1);
            break;
        case 30:
            size = 80;
            primary = Save_GetGiftGivenFlagsRecord(0);
            backup = Save_GetGiftGivenFlagsRecord(1);
            break;
    }

    if ((primary != NULL) && (backup != NULL)) {
        s32 primary_valid = Save_IsRecordFooterValid(primary, size);
        s32 valid;

        valid = primary_valid;
        valid = (Save_IsRecordFooterValid(backup, size) * 2) | valid;
        switch (valid) {
            case 0:
                Save_ResetAndCommitTypedRecord(arg0, arg1);
                return;
            case 1:
                Save_WriteRecord(primary, backup, size, Save_GetRecordBank(arg0, slot));
                return;
            case 2:
                Save_WriteRecord(backup, primary, size, Save_GetRecordBank(arg0, slot));
                break;
        }
    }
}

extern void Save_ResetAndCommitTypedRecord(s32 a0,s32 a1);
extern void Save_LoadWithRepair(s32, s32);
/* For the team records in bank 0 (groups 0-3, 10 teams each): with arg0 0 reconciles each record's two copies
 * (Save_LoadWithRepair), otherwise resets and commits them. Called by Save_ResetLoadedBanks and Save_EnsureBankLoaded. */
void func_800555B4(s32 arg0) {
    s32 i;
    s32 saved;

    saved = D_800972C0;
    for (D_800972C0 = 0; D_800972C0 < 4; D_800972C0++) {
        for (i = 0; i <= 9; i++) {
            if (arg0 == 0) {
                Save_LoadWithRepair(0x10, i);
            } else {
                Save_ResetAndCommitTypedRecord(0x10, i);
            }
        }
    }
    D_800972C0 = saved;
}

extern void Save_ResetAndCommitTypedRecord(s32 a0,s32 a1);
extern void Save_LoadWithRepair(s32, s32);
/* Same as func_800555B4 for bank 1: team groups 4-5, PC box 0 and records 0x16 and 0x17.
 * Called by Save_ResetLoadedBanks and Save_EnsureBankLoaded. */
void func_8005565C(s32 arg0) {
    extern void Save_LoadWithRepair(s32, s32);
    s32 j;
    s32 old;
    old = D_800972C0;
    for (D_800972C0 = 4; D_800972C0 < 6; D_800972C0++) {
        j = 0;
        do {
            if (arg0 == 0) {
                Save_LoadWithRepair(0x10, j);
            } else {
                Save_ResetAndCommitTypedRecord(0x10, j);
            }
            j++;
        } while (j != 10);
    }
    D_800972C0 = old;
    j = 0;
    do {
        if (arg0 == 0) {
            Save_LoadWithRepair(0x11, j);
        } else {
            Save_ResetAndCommitTypedRecord(0x11, j);
        }
        j++;
    } while (j != 1);
    if (arg0 == 0) {
        Save_LoadWithRepair(0x16, 0);
        Save_LoadWithRepair(0x17, 0);
    } else {
        Save_ResetAndCommitTypedRecord(0x16, 0);
        Save_ResetAndCommitTypedRecord(0x17, 0);
    }
}

extern void Save_LoadWithRepair(s32, s32);
/* Same as func_800555B4 for bank 2: PC boxes 1-13. Called by Save_ResetLoadedBanks and Save_EnsureBankLoaded.
 * pj64 (Dec 20 hunt on a382167): hit in scene "lab pc enter", called from Save_EnsureBankLoaded+0xA8. */
void func_8005577C(s32 arg0) {
    s32 var_s0;

    var_s0 = 1;
    do {
        if (arg0 == 0) {
            Save_LoadWithRepair(0x11, var_s0);
        } else {
            Save_ResetAndCommitTypedRecord(0x11, var_s0);
        }
        var_s0 += 1;
    } while (var_s0 != US_JP(0xE, 9));
}

/* Same as func_800555B4 for bank 3: records 0x12-0x15 and 0x18-0x1E. Called by Save_ResetLoadedBanks and Save_EnsureBankLoaded. */
void func_800557E4(s32 arg0) {
    s32 var_s0;

    if (arg0 == 0) {
        Save_LoadWithRepair(0x14, 0);
        Save_LoadWithRepair(0x15, 0);
        Save_LoadWithRepair(0x13, 0);
        Save_LoadWithRepair(0x18, 0);
        Save_LoadWithRepair(0x19, 0);
        Save_LoadWithRepair(0x1A, 0);
        Save_LoadWithRepair(0x1B, 0);
        Save_LoadWithRepair(0x1C, 0);
        Save_LoadWithRepair(0x1D, 0);
        Save_LoadWithRepair(0x1E, 0);
    } else {
        Save_ResetAndCommitTypedRecord(0x14, 0);
        Save_ResetAndCommitTypedRecord(0x15, 0);
        Save_ResetAndCommitTypedRecord(0x13, 0);
        Save_ResetAndCommitTypedRecord(0x18, 0);
        Save_ResetAndCommitTypedRecord(0x19, 0);
        Save_ResetAndCommitTypedRecord(0x1A, 0);
        Save_ResetAndCommitTypedRecord(0x1B, 0);
        Save_ResetAndCommitTypedRecord(0x1C, 0);
        Save_ResetAndCommitTypedRecord(0x1D, 0);
        Save_ResetAndCommitTypedRecord(0x1E, 0);
    }
    var_s0 = 0;
    do {
        if (arg0 == 0) {
            Save_LoadWithRepair(0x12, var_s0);
        } else {
            Save_ResetAndCommitTypedRecord(0x12, var_s0);
        }
        var_s0 += 1;
    } while (var_s0 != 2);
}

extern void func_800555B4(s32);
extern void func_8005565C(s32);
/* Allocates and reads save bank arg0 (0-3) if it is not loaded yet, then validates its records.
 * Returns 1 if the bank was loaded by this call. */
s32 Save_EnsureBankLoaded(s32 arg0) {
    s32 var_v1 = 0;
    s32 *temp_v0;
    if (arg0 >= 0 && arg0 < 4) {
        temp_v0 = (s32 *)((u8 *)&D_801281C0 + arg0 * 0xC);
        if ((*temp_v0 & 1) == 0) {
            var_v1 = 0;
            if (Save_AllocateBank(arg0) != 0) {
                switch (arg0) {
                case 0: func_800555B4(0); break;
                case 1: func_8005565C(0); break;
                case 2: func_8005577C(0); break;
                case 3: func_800557E4(0); break;
                }
                *temp_v0 |= 1;
                var_v1 = 1;
            }
        } else {
            var_v1 = 1;
        }
    }
    return var_v1;
}

extern s32 Save_EnsureBankLoaded(s32);

/* Loads and validates all four save banks (Save_EnsureBankLoaded 0-3). Called by the Options and debug backup editor fragments. */
void Save_LoadAllBanks(void) {
    s32 var_s0;

    var_s0 = 0;
    do {
        Save_EnsureBankLoaded(var_s0);
        var_s0 += 1;
    } while (var_s0 != 4);
}

/* Selects registered-team group arg0 (0-5; out-of-range values keep the current one) for the team-record accessors and
 * returns the previously selected group. pj64: entering the Gym Leader Castle's team entry (header "Registered Pokemon /
 * Gym Leader Castle") selects group 4 from func_81300830 and func_81302290 (team entry fragment). */
s32 Save_SelectTeamGroup(s32 arg0) { extern s32 D_800972C0; s32 old = D_800972C0; if (arg0 >= 0 && arg0 < 6) D_800972C0 = arg0; return old; }

/* Copies team arg1 (0-9) of the selected team group (one 0x180-byte record) into arg0; returns 1 on success.
 * Called by Deck_CompactRegisteredTeams, the menu widget and the debug registered Pokemon editor fragments. */
s32 Save_ReadTeam(void *arg0, s32 arg1) {
    typedef struct { s32 words[96]; } Copy80055A9C;
    s32 result = 0;
    if ((arg1 >= 0) && (arg1 < 10)) {
        *(Copy80055A9C *)arg0 = *(Copy80055A9C *)Save_GetTeamRecord(0, D_800972C0, arg1);
        result = 1;
    }
    return result;
}

extern s32 Save_SetTypedRecordFlags(u32, void *, s16);
/* Copies arg0 over team arg1 (0-9) of the selected team group and marks that record dirty; returns 1 on success.
 * Called by Deck_CompactRegisteredTeams, the menu widget and the debug registered Pokemon editor fragments. */
s32 Save_WriteTeam(void *arg0, s32 arg1) {
    struct Payload80055B14 { s32 words[96]; };
    struct Payload80055B14 *temp_v0;
    s32 result = 0;
    if ((arg1 >= 0) && (arg1 < 10)) {
        temp_v0 = (struct Payload80055B14 *)Save_GetTeamRecord(0, D_800972C0, arg1);
        *temp_v0 = *(struct Payload80055B14 *)arg0;
        Save_SetTypedRecordFlags(0x10, (void *)arg1, 2);
        result = 1;
    }
    return result;
}

s32 Deck_FindFirstFreeTeamSlot(void) {
    s32 i;
    for (i = 0; i < 0xA; i++) {
        if (Deck_IsSaveEntryPresent((void *)0x10, (void *)i) == 0) {
            break;
        }
    }
    return i;
}

extern s32 Save_ReadTeam(void *, s32);
extern s32 Save_WriteTeam(void *, s32);
extern void Save_ResetAndCommitTypedRecord(s32 a0,s32 a1);
extern void Save_CommitTypedRecord(s32,s32);
/* Closes gaps in the selected registered-team group (Save_SelectTeamGroup): for each empty slot below the last present team it moves every later team down one slot
 * (Save_ReadTeam, Save_WriteTeam, Save_CommitTypedRecord) and resets and commits slot 9. Called by the Team Entry and debug registered Pokemon editor fragments. */
void Deck_CompactRegisteredTeams(void) {
s32 i; s32 j; s32 scan; u8 buf[0x180];
for (scan = 9; scan >= 0; scan--) { if (Deck_IsSaveEntryPresent((void *)0x10, (void *)scan)) break; }
for (j = scan - 1; j >= 0; j--) {
if (!Deck_IsSaveEntryPresent((void *)0x10, (void *)j)) {
for (i = j; i < 9; i++) {

Save_ReadTeam(buf + 12, i + 1);
Save_WriteTeam(buf + 12, i);
Save_CommitTypedRecord(0x10, i);
}
Save_ResetAndCommitTypedRecord(0x10, 9);
}
}
}

s32 Deck_ReadSaveEntry(s32 arg0, s32 arg1, s32 arg2, u8 *arg3);
/* Returns entry arg0 (0-33) of save record 0x1E, or 0 when its bank is not loaded. Called by func_88B04724 in
 * Mystery Gift (//@src/fragments/mystery_gift/fragment40_1E0550.c).
 * pj64 (Dec 20 hunt on a382167): hit in scene "mystery gift", called from func_88B04724+0x134. */
u8 func_80055CCC(s32 arg0) {
    u8 result;
    u8 padding[8];

    result = 0;
    if ((((Func80051780Entry *)&D_801281C0)[Save_GetRecordBank(0x1E, -1)].unk0 & 1) &&
        (arg0 >= 0) && (arg0 < 0x22)) {
        Deck_ReadSaveEntry(0x1E, 0, arg0, &result);
    }
    return result;
}

extern s32 Save_GetRecordBank(s32 arg0, s32 arg1);
s32 Deck_ReadSaveEntry(s32 arg0, s32 arg1, s32 arg2, u8 *arg3);
/* Returns entry 0x22 + arg0 (arg0 0-35) of save record 0x1E. Called by func_88B04724 in Mystery Gift.
 * pj64 (Dec 20 hunt on a382167): hit in scene "mystery gift", called from func_88B04724+0x168. */
u8 func_80055D44(s32 arg0)
{
    u8 result;
    s32 check;
    s32 idx;
    result = 0;
    check = arg0 + 0x22;
    idx = Save_GetRecordBank(0x1E, -1);
    if ((((Func80051780Entry *)&D_801281C0)[idx].unk0 & 1) && (arg0 + 0x22) >= 0x22 && (arg0 + 0x22) < 0x46) {
        Deck_ReadSaveEntry(0x1E, 0, check, &result);
    }
    return result;
}

s32 Deck_ReadSaveEntry(s32 arg0, s32 arg1, s32 arg2, u8 *arg3);
extern s32 Save_WriteRecordEntry(s32, s32, s32, u8 *);


/* Writes arg1 as entry arg0 (0-33) of save record 0x1E when it differs. Called by func_88B05494 in Mystery Gift.
 * pj64 (Dec 20 hunt on a382167): hit in scene "mystery gift", called from func_88B05494+0x80. */
void func_80055DC4(s32 arg0, u8 arg1) {
    Temp80055DC4 temp;
    if ((((Func80051780Entry *)&D_801281C0)[Save_GetRecordBank(0x1E, -1)].unk0 & 1) != 0 &&
        arg0 >= 0 && arg0 < 0x22) {
        Deck_ReadSaveEntry(0x1E, 0, arg0, &temp.value);
        if (temp.value != arg1) {
            Save_WriteRecordEntry(0x1E, 0, arg0, &arg1);
        }
    }
}

extern s32 Save_GetRecordBank(s32 arg0, s32 arg1);
s32 Deck_ReadSaveEntry(s32 arg0, s32 arg1, s32 arg2, u8 *arg3);
extern s32 Save_WriteRecordEntry(s32, s32, s32, u8 *);
/* Writes arg1 as entry 0x22 + arg0 (arg0 0-35) of save record 0x1E when it differs. Called by func_88B05494 in Mystery Gift.
 * pj64 (Dec 20 hunt on a382167): hit receiving a Mystery Gift room decoration, called from func_88B05494+0x44. */
void func_80055E54(s32 arg0, u8 arg1)
{
    s32 check;
    s32 idx;
    u8 value;
    check = arg0 + 0x22;
    idx = Save_GetRecordBank(0x1E, -1);
    if (((((Func80051780Entry *)&D_801281C0)[idx].unk0 & 1) != 0) && ((arg0 + 0x22) >= 0x22) && ((arg0 + 0x22) < 0x46)) {
        Deck_ReadSaveEntry(0x1E, 0, check, &value);
        if (value != arg1) {
            Save_WriteRecordEntry(0x1E, 0, check, &arg1);
        }
    }
}

extern void * Save_GetProgressRecord(s32 arg0);
/* Copies round arg1's (0 or 1) 0x18-byte cup and Gym Leader Castle progress block (save record type 0x14 + 0x1C + round * 0x18) into arg0: Johto, Elite Four and Kanto room-clear words,
 * cup and division bits and the Rival-beaten byte at +0x0A (layout checked in the US game with pj64-pokestadium-debug's Stadium 2 save editor). */
void Save_GetRoundProgress(void *arg0, s32 arg1) {
    unk_func_80055EF0 *temp_v0;
    if (arg1 >= 0 && arg1 < 2) {
        temp_v0 = &((unk_func_80051138 *)Save_GetProgressRecord(0))->unk_1C[arg1];
        *(unk_func_80055EF0 *)arg0 = *temp_v0;
    }
}

extern s32 _bcmp(const void *, const void *, s32);
extern void * Save_GetProgressRecord(s32 arg0);
extern s32 Save_SetTypedRecordFlags(u32, void *, s16);
/* Stores arg0 as round arg1's (0 or 1) progress block in save record type 0x14 and marks the record dirty if it changed. Inverse of Save_GetRoundProgress. */
void Save_SetRoundProgress(void *arg0, s32 arg1) {
    if (arg1 < 0 || arg1 >= 2) {
        return;
    }
    if (_bcmp(arg0, &((unk_func_80051138 *)Save_GetProgressRecord(0))->unk_1C[arg1], 0x18) == 0) {
        return;
    }
    ((unk_func_80051138 *)Save_GetProgressRecord(0))->unk_1C[arg1] = *(unk_func_80055EF0 *)arg0;
    Save_SetTypedRecordFlags(0x14, 0, 2);
}

/* Returns the bit a Gym Leader Castle room sets in its round's progress words: rooms 5-13 (Falkner to Clair with the
 * Team Rocket stop, diaulos debug_battle.c CASTLE_FIRST_GYM 5) map to bits 0-8 of the Johto word, 14-15 to bits 0-1 of
 * the Elite Four word and 16-24 (Lt. Surge onward, CASTLE_FIRST_KANTO 16) to bits 0-8 of the Kanto word; Red is Kanto
 * bit 8, which Save_IsRivalUnlocked tests. Called by func_826036DC (//@src/fragments/battle_prep/fragment20_128B10.c). */
s32 Save_GetCastleRoomClearBit(s32 arg0) { s32 result = 0; switch (arg0) { case 5: result = 1; break; case 6: result = 2; break; case 7: result = 4; break; case 8: result = 8; break; case 9: result = 0x10; break; case 10: result = 0x20; break; case 11: result = 0x40; break; case 12: result = 0x80; break; case 13: result = 0x100; break; case 14: result = 1; break; case 15: result = 2; break; case 16: result = 1; break; case 17: result = 2; break; case 18: result = 4; break; case 19: result = 8; break; case 20: result = 0x10; break; case 21: result = 0x20; break; case 22: result = 0x40; break; case 23: result = 0x80; break; case 24: result = 0x100; break; } return result; }

extern void Save_GetRoundProgress(void *, s32);
/* Returns 1 when round arg0's progress block has Little Cup (byte 6 bit 0), all four Poke Cup and Challenge Cup
 * divisions (bytes 7 and 8, low nibble) and Prime Cup (byte 9 bit 0) cleared plus Red (Kanto word bit 8).
 * pj64-pokestadium-debug's save editor confirmed in the US game that these bits open the Rival battle. pj64: the
 * Stadium select hub calls it (func_821008BC) and gets 0 on a new save. */
s32 Save_IsRivalUnlocked(s32 arg0) {
    s32 result = 1;
    u8 local[0x18];
    s32 mode;
    if (arg0 != 0) {
        mode = 1;
    } else {
        mode = 0;
    }
    Save_GetRoundProgress((u8 *)local - 4, mode);
    if ((((u8 *)local - 4)[6] & 1) != 1) result = 0;
    if ((((u8 *)local - 4)[7] & 0xF) != 0xF) result = 0;
    if ((((u8 *)local - 4)[8] & 0xF) != 0xF) result = 0;
    if ((((u8 *)local - 4)[9] & 1) != 1) result = 0;
    if ((*(u16 *)((u8 *)local - 2) & 0x100) == 0) result = 0;
    return result;
}

/* Returns 1 when the round progress block arg0 has Little Cup, all Poke Cup and Challenge Cup divisions and Prime Cup
 * cleared. Called by Save_GetGbTowerUnlockTier. */
s32 Save_AreAllCupsCleared(void *arg0) {
    s32 var_v1;

    var_v1 = 1;
    if (!(((unk_func_80055EF0 *)arg0)->unk_06 & 1)) {
        var_v1 = 0;
    }
    if (!(((unk_func_80055EF0 *)arg0)->unk_09 & 1)) {
        var_v1 = 0;
    }
    if ((((unk_func_80055EF0 *)arg0)->unk_07 & 0xF) != 0xF) {
        var_v1 = 0;
    }
    if ((((unk_func_80055EF0 *)arg0)->unk_08 & 0xF) != 0xF) {
        var_v1 = 0;
    }
    return var_v1;
}

extern s32 Save_GetRecordBank(s32 arg0, s32 arg1);
extern void Save_GetRoundProgress(void *arg0, s32 arg1);

/* Returns the GB Tower speed tier unlocked by Stadium progress (0-4): per round, 1 for all cups cleared
 * and 1 more for Red beaten (progress flag 0x100), plus 2 when it comes from round 2. Its only caller,
 * func_821008BC in stadium_select, turns it into the Doduo/Dodrio speed unlocks for GB and GBC. */
s32 Save_GetGbTowerUnlockTier(void) {
    s32 result = 0;
    s32 index;
    s32 slot;
    s32 score;
    u8 record[0x14];
    slot = Save_GetRecordBank(0x14, -1);
    index = 0;
    if ((((Func80051780Entry *)&D_801281C0)[slot].unk0 & 1) != 0) {
        do {
            Save_GetRoundProgress(record, index);
            score = 0;
            if (Save_AreAllCupsCleared(record) != 0) score = 1;
            if ((((unk_func_80055EF0 *)record)->unk_02 & 0x100) != 0) score++;
            if (score > 0) {
                if (index == 0) result = score;
                else result = score + 2;
            }
            index++;
        } while (index != 2);
    }
    return result;
}

extern s32 Save_GetRecordBank(s32 arg0, s32 arg1);
extern void Save_GetRoundProgress(void *arg0, s32 arg1);
/* Returns 1 if round arg0's (0 = round 1) progress block has the Rival-beaten byte (+0x0A) set; 0 otherwise or when the progress record's bank is not loaded.
 * Beating the round 1 Rival opens round 2 (checked in the US game with pj64-pokestadium-debug's save editor). */
s32 Save_IsRivalBeaten(s32 arg0)
{
    s32 padding;
    s32 idx;
    s32 result;
    u8 data[0x18];

    idx = Save_GetRecordBank(0x14, -1);
    result = 0;
    if ((((Func80051780Entry *)&D_801281C0)[idx].unk0 & 1) != 0) {
        Save_GetRoundProgress(data, arg0 ? 1 : 0);
        if (((unk_func_80055EF0 *)data)->unk_0A != 0) {
            result = 1;
        }
    }
    return result;
}

extern s32 Save_IsRivalBeaten(s32);
/* Returns 2 if the round 2 Rival is beaten, 1 if only the round 1 Rival is, else 0. Called by the title screen (//@src/fragments/title_screen/fragment16_code.c). */
s32 Save_GetRivalRoundsBeaten(void) { s32 var_v1 = 0; if (Save_IsRivalBeaten(0) != 0) { var_v1 = 1; } if (Save_IsRivalBeaten(1) != 0) { var_v1 = 2; } return var_v1; }
