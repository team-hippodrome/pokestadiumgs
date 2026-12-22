#include "global.h"
#include "74020.h"
extern void _bzero(void *dst, s32 size);


// Name orders: D_8009F87F holds the Pokemon in name order ([rank] = species, rank 1 first; 253 ranks: the 251
// Pokemon, "???" (252) last and the Egg (253) where its name falls), D_8009F97F each species' rank. Moves
// (D_8009FA7F / D_8009FB7B) and items (D_8009FC77 / D_8009FD73) follow; D_8009FE6F / D_8009FF6B is a second order of
// 250 ids (rank -> id and id -> rank, Item_GetByAlternateRank / Item_GetAlternateRank) that the Lab PC item sort selects as an alternate key. Each language's build has its own tables.

/**
 * Returns the species at name rank arg0 (1..0xFD; the order includes the Egg and the ??? entry), or 0 when out of
 * range. Table D_8009F87F.
 * Called by 7 functions: func_883064C8 in //@src/fragments/pokedex/; func_8F1008EC, func_8F102D98 in
 * //@src/fragments/debug_model_viewer/; func_8F800924, func_8F801988 in //@src/fragments/debug_pokemon_editor/;
 * func_8FB00E40, func_8FB011DC in //@src/fragments/debug_registered_pokemon_editor/.
 * Checked in pj64 RAM against pret pokecrystal species names: ranks 1-253 give ABRA, AERODACTYL, AIPOM ... ZAPDOS,
 * ZUBAT, then ???, in alphabetical order with EGG at rank 0x32.
 */
u8 Species_GetByNameRank(u8 arg0) { extern u8 D_8009F87F[]; if (arg0 > 0 && arg0 < 0xFE) return D_8009F87F[arg0]; return 0; }

/**
 * Returns the name rank of species arg0 (1..0xFD), or 0 when out of range. Table D_8009F97F.
 * Checked in pj64 RAM: the exact inverse of Species_GetByNameRank for all 253 ranks.
 */
u8 Species_GetNameRank(u8 arg0) { extern u8 D_8009F97F[]; if (arg0 > 0 && arg0 < 0xFE) return D_8009F97F[arg0]; return 0; }

// The species at name rank arg0 in the order without the Egg (the rules panel's and rule editor's species grids);
// 0x32 is the Egg's rank in the US tables.
extern u8 D_8009F87F[]; extern u8 D_8009F880[];
/* Returns the species at name rank arg0 (1-251) in the alphabetical Pokemon name order without the Egg: D_8009F87F is
 * the name order (rank 1 Abra, 2 Aerodactyl, ...) and holds the Egg (0xFD) at rank 0x32 in the US table, so ranks from
 * 0x32 on read one entry further. The rules viewer and rules editor build their species grids with it.
 * pj64 (Dec 20 hunt on a382167): hit sorting Qualifying Pokemon A-Z in Free Battle Rules Viewer, called from func_82C02834+0xD4. */
u8 NameOrder_SpeciesAtRankWithoutEgg(u8 arg0) {
    s32 index = arg0;
    if (arg0 > 0) {
        if (index < US_JP(0x32, 0x6A)) return D_8009F87F[index];
        if (arg0 < 0xFC) return D_8009F880[arg0];
    }
    return 0;
}

// The name rank of species arg0 in the order without the Egg (ranks after the Egg's US rank 0x32 move up one).
extern u8 D_8009F87F[];
extern u8 D_8009F880[];
// No caller in the US build: no C, asm or ROM-table reference (static scan of a382167).
u8 func_800734CC(u8 arg0) {
    s32 index = arg0;
    u8 result = 0;
    if ((arg0 > 0) && (arg0 < 0xFC)) {
        result = D_8009F97F[index];
        if (result >= US_JP(0x33, 0x6B)) result--;
    }
    return result;
}

/**
 * Returns the move at name rank arg0 (1..0xFB), or 0 when out of range. Table D_8009FA7F.
 * Called by 5 functions: func_882254B8 in //@src/fragments/lab_pc/; func_8F800924, func_8F801988 in
 * //@src/fragments/debug_pokemon_editor/; func_8FB00E40, func_8FB011DC in
 * //@src/fragments/debug_registered_pokemon_editor/.
 * Checked in pj64 RAM against pret pokecrystal move names: ranks 1-251 give ABSORB, ACID, ACID ARMOR ... WRAP, ZAP
 * CANNON in exact alphabetical order.
 */
u8 Move_GetByNameRank(u8 arg0) { extern u8 D_8009FA7F[]; if (arg0 > 0 && arg0 < 0xFC) return D_8009FA7F[arg0]; return 0; }

/**
 * Returns the name rank of move arg0 (1..0xFB), or 0 when out of range. Table D_8009FB7B; inverse of
 * Move_GetByNameRank.
 * Called by func_8F8015A8 (//@src/fragments/debug_pokemon_editor/fragment77_code.c), func_8FB00C1C
 * (//@src/fragments/debug_registered_pokemon_editor/fragment9_code.c).
 * Checked in pj64 RAM: the exact inverse of Move_GetByNameRank for all 251 ranks.
 */
u8 Move_GetNameRank(u8 arg0) { extern u8 D_8009FB7B[]; if (arg0 > 0 && arg0 < 0xFC) return D_8009FB7B[arg0]; return 0; }

/**
 * Returns the item at name rank arg0 (1..0xFA), or 0 when out of range. Table D_8009FC77.
 * Called by 4 functions: func_8F800924, func_8F801988 in //@src/fragments/debug_pokemon_editor/; func_8FB00E40,
 * func_8FB011DC in //@src/fragments/debug_registered_pokemon_editor/.
 * Checked in pj64 RAM against pret pokecrystal item names: ranks give AMULET COIN, ANTIDOTE, AWAKENING, BASEMENT KEY,
 * BERRY ... in alphabetical order, with the TERU-SAMA placeholder ids last.
 */
#ifdef VERSION_JP
u8 Item_GetByNameRank(u8 arg0) { extern u8 D_8009FC77[]; if (arg0 > 0) return D_8009FC77[arg0]; return 0; }
#else
u8 Item_GetByNameRank(u8 arg0) { extern u8 D_8009FC77[]; if (arg0 > 0 && arg0 < 0xFB) return D_8009FC77[arg0]; return 0; }
#endif

/**
 * Returns the name rank of item arg0 (1..0xFA), or 0 when out of range. Table D_8009FD73; inverse of
 * Item_GetByNameRank. Also the sort key function the Lab PC installs for item sorting
 * (//@src/fragments/lab_pc/fragment31_1A03C0.c).
 * Called by func_8821CC0C (//@src/fragments/lab_pc/fragment31_18F6D0.c), func_8F8015A8
 * (//@src/fragments/debug_pokemon_editor/fragment77_code.c), func_8FB00C1C
 * (//@src/fragments/debug_registered_pokemon_editor/fragment9_code.c). Address taken by LabPC_ApplyBytePairSortOrder
 * (//@src/fragments/lab_pc/fragment31_1A03C0.c:119), func_88220050 (//@src/fragments/lab_pc/fragment31_190BB0.c:824).
 * Checked in pj64 RAM: the exact inverse of Item_GetByNameRank for all 250 ranks.
 */
#ifdef VERSION_JP
u8 Item_GetNameRank(u8 arg0) { extern u8 D_8009FD73[]; if (arg0 > 0) return D_8009FD73[arg0]; return 0; }
#else
u8 Item_GetNameRank(u8 arg0) { extern u8 D_8009FD73[]; if (arg0 > 0 && arg0 < 0xFB) return D_8009FD73[arg0]; return 0; }
#endif

/**
 * Returns the id at rank arg0 (1..0xFA) in the second 250-entry order, table D_8009FE6F; inverse of
 * Item_GetAlternateRank.
 * No caller in code or data found statically.
 * Checked in pj64 RAM: a permutation of the item ids (ICE HEAL, FULL RESTORE, TERU-SAMA ...), not the English
 * alphabetical order. What the order is based on is not known.
 */
u8 Item_GetByAlternateRank(u8 arg0) { extern u8 D_8009FE6F[]; if (arg0 > 0 && arg0 < 0xFB) return D_8009FE6F[arg0]; return 0; }

/**
 * Returns the rank of id arg0 (1..0xFA) in the second 250-entry order, table D_8009FF6B. The Lab PC uses it in place
 * of Item_GetNameRank as the sort key function (//@src/fragments/lab_pc/fragment31_1A03C0.c, func_88220050 in
 * //@src/fragments/lab_pc/fragment31_190BB0.c).
 * Address taken by LabPC_ApplyBytePairSortOrder (//@src/fragments/lab_pc/fragment31_1A03C0.c:119), func_88220050
 * (//@src/fragments/lab_pc/fragment31_190BB0.c:822).
 * Checked in pj64 RAM: the exact inverse of Item_GetByAlternateRank for all 250 ids. What the order is based on is not
 * known.
 * pj64 (Dec 20 hunt on a382167): hit sorting items in Gen 1 Red Lab PC, called from func_8821FFB4+0x20.
 */
u8 Item_GetAlternateRank(u8 arg0) {
    if (arg0 > 0 && arg0 < 0xFB) return D_8009FF6B[arg0];
    return 0;
}
#ifndef VERSION_JP
/**
 * Empty function that pads the gap after Item_GetAlternateRank; no references.
 * No caller in code or data found statically.
 */
void func_80073600_padding(void) {}
#endif


#ifdef VERSION_JP
extern u8 D_jp_800A1850[]; // second bytes of the voiced kana (dakuten); the plain kana is one less
extern u8 D_jp_800A1868[]; // semi-voiced kana (handakuten); the plain kana is two less
extern u8 D_jp_800A1870[]; // small kana; the full-size kana is one more
extern u8 D_jp_800A187C[]; // kana that end in a
extern u8 D_jp_800A1888[]; // kana that end in i
extern u8 D_jp_800A1894[]; // kana that end in u
extern u8 D_jp_800A18A0[]; // kana that end in e
extern u8 D_jp_800A18AC[]; // kana that end in o
extern s32 HAL_Strcmp(s8 *, s8 *);

/* Returns 1 if byte arg0 is in the list arg1, which ends with 0xFF, else 0. */
s32 func_jp_80074E30(u8 arg0, u8 *arg1) {
    s32 found;

    while (*arg1 != 0xFF) {
        found = arg0 == *arg1;
        arg1++;
        if (found) {
            return 1;
        }
    }
    return 0;
}

/**
 * Compares two EUC-JP names for sorting. Lowercase letters compare as uppercase, katakana as hiragana, voiced and small
 * kana as the plain kana, and the long vowel mark as the vowel of the kana before it. The first of these differences
 * decides only between names that are otherwise equal. An empty name sorts last. Returns a positive value if the second
 * name sorts first, a negative one if the first does, 0 if equal.
 */
s32 Text_CompareNamesForSort(s8 *str1, s8 *str2) {
    s32 i;
    u8 high[2];
    u8 low[2];
    u8 previous[2];
    s8 variant[2];
    s8 result;
    s8 *cursor[2];

    result = 0;
    if (*str1 == 0 && *str2 != 0) {
        return 1;
    }
    if (*str1 != 0 && *str2 == 0) {
        return -1;
    }
    if (HAL_Strcmp(str1, str2) == 0) {
        return 0;
    }
    cursor[0] = str1;
    cursor[1] = str2;
    do {
        for (i = 0; i < 2; i++) {
            high[i] = *cursor[i]++;
            low[i] = 0;
            variant[i] = 0;
            if (high[i] >= 'a' && high[i] <= 'z') {
                high[i] -= 0x20;
                variant[i]++;
            } else if (high[i] >= 0x80) {
                low[i] = *cursor[i]++;
                if (high[i] == 0xA1 && low[i] == 0xBC) {
                    if (previous[i] == 0) {
                        high[i] = '-';
                        low[i] = 0;
                    } else if (func_jp_80074E30(previous[i], D_jp_800A187C)) {
                        high[i] = 0xA4;
                        low[i] = 0xA2;
                        variant[i]++;
                    } else if (func_jp_80074E30(previous[i], D_jp_800A1888)) {
                        high[i] = 0xA4;
                        low[i] = 0xA4;
                        variant[i]++;
                    } else if (func_jp_80074E30(previous[i], D_jp_800A1894)) {
                        high[i] = 0xA4;
                        low[i] = 0xA6;
                        variant[i]++;
                    } else if (func_jp_80074E30(previous[i], D_jp_800A18A0)) {
                        high[i] = 0xA4;
                        low[i] = 0xA8;
                        variant[i]++;
                    } else if (func_jp_80074E30(previous[i], D_jp_800A18AC)) {
                        high[i] = 0xA4;
                        low[i] = 0xAA;
                        variant[i]++;
                    } else if (previous[i] == 0xF3) {
                        high[i] = 0xA4;
                        low[i] = 0xF3;
                        variant[i]++;
                    }
                }
                if (high[i] == 0xA5) {
                    high[i] = 0xA4;
                    variant[i] += 0x10;
                }
                if (func_jp_80074E30(low[i], D_jp_800A1850)) {
                    low[i]--;
                    variant[i]++;
                } else if (func_jp_80074E30(low[i], D_jp_800A1868)) {
                    low[i] -= 2;
                    variant[i] += 2;
                } else if (func_jp_80074E30(low[i], D_jp_800A1870)) {
                    low[i]++;
                    variant[i] += 3;
                }
            }
            previous[i] = low[i];
        }
        if (result == 0) {
            result = variant[0] - variant[1];
        }
    } while (high[0] == high[1] && low[0] == low[1] && *cursor[0] != 0 && *cursor[1] != 0);

    if (high[0] > high[1]) {
        return 1;
    }
    if (high[0] < high[1]) {
        return -1;
    }
    if (low[0] > low[1]) {
        return 1;
    }
    if (low[0] < low[1]) {
        return -1;
    }
    if (*cursor[0] != 0 && *cursor[1] == 0) {
        return 1;
    }
    if (*cursor[0] == 0 && *cursor[1] != 0) {
        return -1;
    }
    return result;
}
#else
typedef struct SortKeyChar {
    /* 0x0 */ u8 base;
    /* 0x1 */ u8 accent : 7;
    /* 0x1 */ u8 lower : 1;
} SortKeyChar; /* size = 0x2 */

extern SortKeyChar D_800A0068;
extern SortKeyChar D_800A006C;
extern SortKeyChar D_800A0070;
extern SortKeyChar D_800A0074;
extern SortKeyChar D_800A0078;

/* Converts string arg0 into at most arg2 sort-key characters at arg1: lowercase letters become uppercase with the
 * lowercase bit set, umlauted letters become their base letter with accent 5, and 0xBC/0xBD/0xDF expand to two entries
 * from D_800A0068-D_800A0078. Text_CompareNamesForSort compares names with these keys. Operation fully determined by the
 * body. */
s32 Text_BuildSortKey(u8 *arg0, SortKeyChar *arg1, s32 arg2)
{
  s32 i = 0;
  s8 value = arg0[0];
  while ((value != 0) && (i < arg2))
  {
    if ((value >= 0x61) && (value < 0x7B))
    {
      arg1[i].base = value - 0x20;
      arg1[i].accent = 0;
      arg1[i].lower = 1;
      i++;
    }
    else
    {
#ifdef VERSION_EU
      switch ((u8)value)
#else
      switch (value) //!bug value is signed, so the cases above 0x7F never match
#endif
      {
        case 0xE4:
          arg1[i].lower = 1;
        case 0xC4:
          arg1[i].base = 0x41;
          arg1[i].accent = 5;
          i++;
          break;

        case 0xF6:
          arg1[i].lower = 1;
        case 0xD6:
          arg1[i].base = 0x4F;
          arg1[i].accent = 5;
          i++;
          break;

        case 0xFC:
          arg1[i].lower = 1;
        case 0xDC:
          arg1[i].base = 0x55;
          arg1[i].accent = 5;
          i++;
          break;

        case 0xDF:
          arg1[i] = D_800A0078;
          arg1[i + 1] = D_800A0078;
          i += 2;
          break;

        case 0xBC:
          arg1[i] = D_800A0068;
          arg1[i + 1] = D_800A006C;
          i += 2;
          break;

        case 0xBD:
          arg1[i] = D_800A0070;
          arg1[i + 1] = D_800A0074;
          i += 2;
          break;

        default:
          arg1[i].base = value;
          i++;
          break;
      }
    }
    value = arg0[1];
    arg0++;
  }
}

s32 Text_BuildSortKey(u8 *arg0, SortKeyChar *arg1, s32 arg2);

/**
 * Compares two names for sorting: expands each into per-character sort keys with Text_BuildSortKey (letters folded to uppercase, umlauts and ligature characters expanded), then orders by base characters first, then accents, then lowercase flags. Returns 1 if the second name sorts first, -1 if the first does, 0 if equal.
 * Called by func_8821CAFC (//@src/fragments/lab_pc/fragment31_18F6D0.c), func_8821CB48 (//@src/fragments/lab_pc/fragment31_18F6D0.c). Address taken by func_8821CB48 (//@src/fragments/lab_pc/fragment31_18F6D0.c:262).
 */
s32 Text_CompareNamesForSort(s8 *str1, s8 *str2) {
    s32 i;
    SortKeyChar buf1[0x80];
    SortKeyChar buf2[0x80];

    _bzero(buf1, sizeof(buf1));
    Text_BuildSortKey(str1, buf1, 0x80);
    _bzero(buf2, sizeof(buf2));
    Text_BuildSortKey(str2, buf2, 0x80);

#ifdef VERSION_EU
    for (i = 0; i < 0x80 && buf1[i].base != 0 && buf2[i].base != 0; i++) {
#else
    for (i = 0; i < 0x80 && buf1[i].base != 0; i++) {
#endif
        if (buf2[i].base < buf1[i].base) {
            return 1;
        }
        if (buf1[i].base < buf2[i].base) {
            return -1;
        }
    }

#ifdef VERSION_EU
    if (buf1[i].base == 0) {
        if (buf2[i].base != 0) {
            return -1;
        }
        return 0;
    }
    if (buf2[i].base == 0) {
        if (buf1[i].base != 0) {
            return 1;
        }
        return 0;
    }
#else
    if (buf2[i].base != 0) {
        return 1;
    }
#endif

#ifdef VERSION_EU
    for (i = 0; i < 0x80 && buf1[i].base != 0 && buf2[i].base != 0; i++) {
#else
    for (i = 0; i < 0x80 && buf1[i].base != 0; i++) {
#endif
        if (buf2[i].accent < buf1[i].accent) {
            return 1;
        }
        if (buf1[i].accent < buf2[i].accent) {
            return -1;
        }
    }

#ifdef VERSION_EU
    for (i = 0; i < 0x80 && buf1[i].base != 0 && buf2[i].base != 0; i++) {
#else
    for (i = 0; i < 0x80 && buf1[i].base != 0; i++) {
#endif
        if (buf2[i].lower < buf1[i].lower) {
            return 1;
        }
        if (buf1[i].lower < buf2[i].lower) {
            return -1;
        }
    }

    return 0;
}
#endif

/* mkdraft:Text_EucToShiftJis begin */

// Converts one EUC/JIS byte pair to Shift-JIS into arg1 (or D_8012B410 when arg1
// is NULL) and returns arg1. Bytes below 0x80 are copied through; a lead byte
// >= 0x80 with a zero trail byte ends the output.


/* Converts the EUC-JP string arg0 to Shift-JIS in arg1 (D_8012B410 when NULL) and returns arg1. Bytes below 0x80 copy
 * through; a lead byte followed by a zero byte ends the output. Operation fully determined by the body. No static caller. */
s8 *Text_EucToShiftJis(u8 *arg0, s8 *arg1) {
    s8 *p;
    u8 c;
    u8 d;
    s32 t;
    u8 base;

    if (arg1 == NULL) {
        arg1 = &D_8012B410;
    }
    c = *arg0;
    p = arg1;
    arg0++;
    while (c != 0) {
        if (c < 0x80) {
            *p = c;
            p++;
        } else {
            t = c;
            d = *arg0++;
            if (d == 0) {
                break;
            }
            c &= 0x7F;
            d &= 0x7F;
            t = (c & 1) ? ((d < 0x60) ? 0x1F : 0x20) : 0x7E;
            d += t;
            if (c < 0x5F) {
                base = 0x71;
            } else {
                base = 0xB1;
            }
            c = base + (c - 1) / 2;
            *p = c;
            p[1] = d;

            p += 2;
        }
        c = *arg0;
        arg0++;
    }
    *p = 0;
    return arg1;
}
/* mkdraft:Text_EucToShiftJis end */

