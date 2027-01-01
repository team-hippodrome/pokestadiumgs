#include "global.h"
#include "641E0.h"
#include "4C2E0.h"
#include "638E0.h"
#include "4CC20.h"
#include "moves.h"
#include "pokemon.h"


/* Original read-only fallback records, including their measured zero words. */
const u32 D_800A5150[] = { 0 };
const u32 D_800A5154[] = { 0, 0, 0 };
const u32 D_800A5160[] = { 0 };
/* Returns the name of item `arg0` from text bank 8, or a placeholder string when
 * it has none. */
s32 *Item_GetName(u8 arg0) {
    s32 *temp_v0;
    s32 *var_v1;

    temp_v0 = (s32 *)Text_GetString(8, arg0 - 1);
    if (temp_v0 != NULL) {
        var_v1 = temp_v0;
    } else {
        var_v1 = (s32 *)&D_800A5150;
    }
    return var_v1;
}

/* Returns the name of Red/Blue/Yellow item `arg0` from text file 0xA (MASTER BALL, ULTRA BALL, GREAT BALL, POKe BALL, TOWN MAP, ...), or the empty string D_800A5154. Gen 1 counterpart of Item_GetName (text file 8).
 * Called by the Lab support code (//@src/fragments/lab_common_support/fragment39_1DA9F0.c).
 * pj64 (Dec 20 hunt on a382167): hit browsing items in Gen 1 Red Lab PC, called from func_88A00938+0x18. */
s32 *Item_GetGen1Name(u8 arg0) {
    s32 *temp_v0;
    s32 *var_v1;

    temp_v0 = (s32 *)Text_GetString(0xA, arg0 - 1);
    if (temp_v0 != NULL) {
        var_v1 = temp_v0;
    } else {
        var_v1 = (s32 *)&D_800A5154;
    }
    return var_v1;
}

/* Returns the held-item effect id of item `arg0` (0 for no item). Quick Claw's
 * effect is 74. */
u8 Item_GetEffect(u8 arg0) { return arg0 == 0 ? 0 : D_80097FED[arg0 * 3]; }

/* Returns the effect parameter of item `arg0` (0 for no item), such as the
 * amount a berry restores. */
u8 Item_GetEffectParam(u8 arg0) { return arg0 == 0 ? 0 : D_80097FEE[arg0 * 3]; }

/* Returns 1 if item `arg0` has a type-boosting effect for type `arg1`, from
 * the 0xFF-terminated (effect, type) table D_800982F0. */
s32 Item_BoostsType(u8 arg0, u8 arg1) {
    u8 *p = D_800982F0;
    while (*p != 0xFF) {
        if (p[0] == Item_GetEffect(arg0) && arg1 == p[1]) {
            return 1;
        }
        p += 2;
    }
    return 0;
}

/* Returns 1 for the mail items: FLOWER MAIL (0x9E) and 0xB5..0xBD. */
s32 Item_IsMail(s32 arg0) { s32 *value = &arg0; arg0 &= 0xFF; if (arg0 == 0x9E || (arg0 >= 0xB5 && arg0 < 0xBE)) return 1; return 0; }

/**
 * Returns byte 2 of a 3-byte per-species record in D_80097FED (species 0 gives 1). Callers use it as the argument of func_88A00FD4 to choose a table row in //@src/fragments/lab_common_support/fragment39_1DA9F0.c. What the byte encodes is not identified.
 * Called by 12 functions: func_88202104, func_8820C800, func_8820C8A0 (+8 more) in //@src/fragments/lab_pc/; func_88A00938 in //@src/fragments/lab_common_support/. Address taken by func_8820ED44 (//@src/fragments/lab_pc/fragment31_17F280.c:1024).
 * pj64 (Dec 20 hunt on a382167): hit in scene "lab pc item", called from func_8820ED44+0x5AC. */
u8 func_8006378C(u8 arg0) { return arg0 == 0 ? 1 : D_80097FEF[arg0 * 3]; }

/**
 * Returns byte 0 of the species record (22 bytes per species id from D_8009830A, 0 for ids outside 1..0xFB): the Johto
 * Pokedex number (Chikorita 1, Pikachu 22, Bulbasaur 226, Mew 250). Used as the sort key for Pokedex-order listings.
 * Called by func_8821C820 (//@src/fragments/lab_pc/fragment31_18F6D0.c), func_88306D00
 * (//@src/fragments/pokedex/fragment32_1B8010.c). Address taken by func_8130A88C
 * (//@src/fragments/team_entry/fragment14_FF070.c).
 * Checked against pret pokecrystal: decoding the 22-byte records at D_8009830A for all 251 species, byte 0 equals the
 * species' rank in pret data/pokemon/dex_order_new.asm for every species.
 */
u8 Pokemon_GetJohtoDexNumber(u8 arg0) { s32 index = arg0; if ((arg0 > 0) && (arg0 < 0xFC)) return D_8009830A[index * 22]; return 0; }

/**
 * Inverse of Pokemon_GetJohtoDexNumber: returns the species id at a given Johto Pokedex rank through table D_80099E03
 * (rank 1 gives Chikorita, 152). Used to build the Pokedex-order species lists (func_82C02834 mode 1,
 * //@src/fragments/earls_pokemon_academy/fragment44_204950.c).
 * The range check is written with || so it is always true.
 * Called by 12 functions: func_82D00590 in //@src/fragments/custom_rules_editor/; func_883064C8, func_88308080 in
 * //@src/fragments/pokedex/; func_8AF0145C, func_8AF14648, func_8AF166E0 (+6 more) in
 * //@src/fragments/earls_pokemon_academy/.
 * Checked in pj64 RAM: for every rank 1-251 the species from D_80099E03 has that rank in byte 0 of its species record.
 */
//!bug: || makes the rank check always true; rank 0 and ranks >= 0xFC index outside the table
u8 Pokemon_GetSpeciesByJohtoDexNumber(u8 arg0) { s32 index = arg0; if ((arg0 > 0) || (arg0 < 0xFC)) return D_80099E03[index]; return 0; }

u8 Pokemon_GetBaseStat(u8 species, u8 stat) {
    s32 index = species;
    if (species > 0 && species < 252) {
        switch (stat) {
        case 0:
            return D_8009830B[index * 22];
        case 1:
            return D_8009830C[index * 22];
        case 2:
            return D_8009830D[index * 22];
        case 3:
            return D_8009830E[index * 22];
        case 4:
            return D_8009830F[index * 22];
        case 5:
            return D_80098310[index * 22];
        case 6:
            if (index < 152) {
                return D_800998AB[index * 9];
            }
            break;
        }
    }
    return 0;
}

/* Returns the first type of species `arg0` from the base stats table, or 0 for
 * an invalid species. */
u8 Pokemon_GetType1(u8 arg0) { s32 index = arg0; if ((arg0 > 0) && (arg0 < 0xFC)) return D_80098311[index * 22]; return 0; }

/* Returns the second type of species `arg0` from the base stats table, or 0 for
 * an invalid species. */
u8 Pokemon_GetType2(u8 arg0) { s32 index = arg0; if ((arg0 > 0) && (arg0 < 0xFC)) return D_80098312[index * 22]; return 0; }

/**
 * Returns the growth rate id from the species record (byte 12; 0 = medium fast, 3 = medium slow, ...).
 * Pokemon_ExpForLevel selects its experience curve formula from it.
 * Called by Pokemon_ExpForLevel (//@src/615D0.c).
 * Checked against pret pokecrystal: decoding the 22-byte records at D_8009830A for all 251 species, byte 12 equals the
 * GROWTH_* value of pret data/pokemon/base_stats for every species. Called by Pokemon_ExpForLevel at runtime.
 */
u8 Pokemon_GetGrowthRate(u8 arg0) { s32 index = arg0; if ((arg0 > 0) && (arg0 < 0xFC)) return D_80098316[index * 22]; return 0; }

/**
 * Returns the egg group byte from the species record (byte 13; two nibbles, e.g. Bulbasaur 0x17 = Monster and Plant,
 * Mew 0xFF = undiscovered). func_8AF01654 compares the nibbles against 0xD and 0xF.
 * Called by func_8AF01654 (//@src/fragments/earls_pokemon_academy/fragment44_1EE290.c).
 * Checked against pret pokecrystal: decoding the 22-byte records at D_8009830A for all 251 species, byte 13 equals the
 * two egg-group nibbles of pret data/pokemon/base_stats for every species.
 */
u8 Pokemon_GetEggGroups(u8 arg0) { s32 index = arg0; if ((arg0 > 0) && (arg0 < 0xFC)) return D_80098317[index * 22]; return 0; }

u8 Pokemon_FindEvolutionMethod(u8 species, u8 target, u8 level) {
    s32 species_index = species;
    s32 target_index = target;
    s32 current_level = level;
    u8 *record;

    if (species <= 0 || species >= 252) {
        return 0;
    }
    if (target <= 0 || target >= 252) {
        return 0;
    }
    if (level <= 0 || level >= 101) {
        return 0;
    }
    record = *(u8 **)(D_8009D27C + species_index * 12);
    if (record == NULL) {
        return 0;
    }
    while (record[0] != 0) {
        if (target_index == record[2]) {
            if (record[0] == 1) {
                if (current_level >= record[1]) {
                    return 1;
                }
            } else {
                return record[0];
            }
        }
        record += 3;
    }
    return 0;
}

/**
 * Returns the species this one evolves from (byte 0 of the 12-byte evolution record at D_8009D278), or 0 for a base
 * form. func_8AC00FAC follows it repeatedly to find the first evolution stage.
 * Called by func_8AC00FAC (//@src/fragments/academy_shared_library/fragment43_1E5A10.c).
 * Checked against pret pokecrystal data/pokemon/evos_attacks.asm: byte 0 of each record is the species that evolves
 * into it (0 for none) for every species.
 */
u8 Pokemon_GetPreEvolution(u8 arg0) { s32 index = arg0; if ((arg0 > 0) && (arg0 < 0xFC)) return D_8009D278[index * 12]; return 0; }

/* Returns species `arg0`'s evolution list pointer (word +4 of its 12-byte D_8009D278 row; 3-byte {method, parameter, target} records ending with method 0, method 1 = level), or 0 for an invalid species. Bulbasaur's list is {1, 16, Ivysaur}.
 * Read by Pokemon_FindEvolutionMethod, the Lab evolution check (which ignores it for a held Everstone) and the Academy. */
s32 Pokemon_GetEvolutions(u8 arg0) { s32 index = arg0; if ((arg0 > 0) && (arg0 < 0xFC)) return *(s32 *)(D_8009D27C + index * 12); return 0; }

/**
 * Tests the Gen 2 TM/HM compatibility bit for a species: bit (machine - 1) of the 8 bytes at species record offset 14
 * (D_80098318), for machine numbers 1..57 (50 TMs and 7 HMs). Used by Pokemon_IsMoveLegal's helper
 * Pokemon_CanLearnGen2MachineMove.
 * Called by Pokemon_CanLearnGen2MachineMove (//@src/641E0.c), func_8AF0D398
 * (//@src/fragments/earls_pokemon_academy/fragment44_1F9DB0.c), func_8AF141E8
 * (//@src/fragments/earls_pokemon_academy/fragment44_201DA0.c).
 * Checked against pret pokecrystal: decoding the 22-byte records at D_8009830A for all 251 species, bytes 14-21 equal
 * the tmhm bits of pret data/pokemon/base_stats (TM01-TM50 then HM01-HM07) for every species.
 */
s32 Pokemon_CanLearnGen2Machine(u8 arg0, u8 arg1) { s32 index = arg0; s32 bit_index; if ((arg0 > 0) && (arg0 < 0xFC) && (arg1 > 0) && (arg1 < 0x3A)) { bit_index = arg1 - 1; return (D_80098318[index * 22 + (bit_index / 8)] & (1 << (bit_index % 8))) != 0; } return 0; }

/**
 * Tests whether a species can learn a move from a Gen 2 TM/HM: converts the move id to its machine number with
 * func_80062F98 and then calls Pokemon_CanLearnGen2Machine.
 * Called by - (//@src/641E0.c), func_88202FD4 (//@src/fragments/lab_pc/fragment31_175260.c).
 * Seen at runtime called from func_80064248, the move legality check.
 */
s32 Pokemon_CanLearnGen2MachineMove(u8 arg0, u8 arg1) {
    u8 a = arg0;
    return Pokemon_CanLearnGen2Machine(a, func_80062F98(arg1));
}

/* Returns bit `arg1` - 1 of species `arg0`'s Red/Blue TM/HM bitfield (D_800998AC, 9 bytes per species, species 1-151, machines 1-55); Bulbasaur's row matches its Red/Blue TM/HM list.
 * Pokemon_CanLearnGen1Machine adds the per-species exceptions; also called by the Academy. */
s32 Pokemon_CheckGen1MachineTable(u8 arg0, u8 arg1) { s32 index = arg0; s32 bit_index; if ((arg0 > 0) && (arg0 < 0x98) && (arg1 > 0) && (arg1 < 0x38)) { bit_index = arg1 - 1; return (D_800998AC[index * 9 + (bit_index / 8)] & (1 << (bit_index % 8))) != 0; } return 0; }

s32 Pokemon_CanLearnGen1Machine(u8 species, u8 machine)
{
    if (species > 0 && species < 152) {
        switch (species) {
        case CHARIZARD: {
            s32 compatible;
            compatible = machine == 52;
            if (compatible == 0) {
                compatible = Pokemon_CheckGen1MachineTable(species, machine) != 0;
            }
            return compatible;
        }
        case BUTTERFREE: {
            s32 compatible;
            compatible = machine == 55;
            if (compatible == 0) {
                compatible = Pokemon_CheckGen1MachineTable(species, machine) != 0;
            }
            return compatible;
        }
        case VENONAT: {
            s32 compatible;
            compatible = machine == 55;
            if (compatible == 0) {
                compatible = Pokemon_CheckGen1MachineTable(species, machine) != 0;
            }
            return compatible;
        }
        case VENOMOTH: {
            s32 compatible;
            compatible = machine == 55;
            if (compatible == 0) {
                compatible = Pokemon_CheckGen1MachineTable(species, machine) != 0;
            }
            return compatible;
        }
        case DIGLETT: {
            s32 compatible;
            compatible = machine == 51;
            if (compatible == 0) {
                compatible = Pokemon_CheckGen1MachineTable(species, machine) != 0;
            }
            return compatible;
        }
        case DUGTRIO: {
            s32 compatible;
            compatible = machine == 51;
            if (compatible == 0) {
                compatible = Pokemon_CheckGen1MachineTable(species, machine) != 0;
            }
            return compatible;
        }
        case KABUTOPS: {
            s32 compatible;
            compatible = machine == 51;
            if (compatible == 0) {
                compatible = Pokemon_CheckGen1MachineTable(species, machine) != 0;
            }
            return compatible;
        }
        default:
            return Pokemon_CheckGen1MachineTable(species, machine);
        }
    }
    return 0;
}

/**
 * Converts the move id to a Gen 1 machine number (func_80063044) and calls Pokemon_CheckGen1MachineTable on the species, but the function returns void so the result is dropped; Pokemon_CanLearnMoveByGen1Machine is the same lookup returning its result.
 * Called by func_88202FD4 (//@src/fragments/lab_pc/fragment31_175260.c).
 * pj64 (Dec 20 hunt on a382167): hit checking TM compatibility via Use Item in Gen 1 Red Lab PC, called from func_88202FD4+0xA8.
 */
void func_80063EE4(u8 arg0, u8 arg1) {
    u8 a = arg0;
    Pokemon_CheckGen1MachineTable(a, func_80063044(arg1));
}

/* Returns Pokemon_CanLearnGen1Machine(`arg0`, func_80063044(`arg1`)): whether species `arg0` can learn move `arg1` from a Red/Blue/Yellow TM or HM.
 * Used by the move legality check func_80064248 and the Lab PC. */
s32 Pokemon_CanLearnMoveByGen1Machine(u8 arg0, u8 arg1) {
    u8 a = arg0;
    return Pokemon_CanLearnGen1Machine(a, func_80063044(arg1));
}


/* Returns the level at which `species` learns `move` by level-up up to `level` (100 when `flag` is set, `level` >= 5 and the row is the species' own), from its {level, move, version mask} learnset; an entry counts when its mask & `mask` has a bit in 0x7F, or 0x80 with `level` >= its level. Returns 0 if none.
 * Mask bits from Pokemon_GetMoveLearnLevelForVersion: 1 Red/Blue, 2 Yellow, 4 Gold/Silver, 8 Crystal (Bulbasaur's Growl is level 1 with mask 3 and level 4 with mask 0xC). */
s32 Pokemon_FindLevelUpMoveLevel(u8 species, u8 move, u8 level, u8 mask, u8 flag) {
    u8 limit = level;
    LearnEntry *p;
    s32 m;
    u32 result;
    u8 entryLevel;
    u8 *e;

    if (species > 0 && species < 0xFC && move > 0 && move < 0xFC && level > 0 && level < 0x65) {
        e = D_8009D284 + (species - 1) * 12;
        if (e[1] == species) {
            if (level >= 5 && flag) {
                limit = 0x64;
            }
        }
        p = *(LearnEntry **)(e + 8);
        while ((entryLevel = p->level) != 0) {
            result = entryLevel;
            if (entryLevel > limit) {
                break;
            }
            if (move == p->move) {
                m = p->mask & mask;
                if ((m & 0x7F) != 0) {
                    return result;
                }
                if ((m & 0x80) && level >= entryLevel) {
                    return result;
                }
            }
            p++;
        }
    }
    return 0;
}

/**
 * Returns nonzero if the species learns the move by level-up at or below the given level in any version's learnset
 * (mask 0xF, flag 1).
 * No caller in code or data found statically.
 * Mask bits checked against pret: entries with bit 4 set equal pokegold's level-up learnsets and bit 8 pokecrystal's
 * (249 of 251 species each), so 0xF covers every version.
 */
s32 Pokemon_CanLearnByLevelAnyVersion(u8 arg0, u8 arg1, u8 arg2) {
    return Pokemon_FindLevelUpMoveLevel(arg0, arg1, arg2, 0xF, 1) != 0;
}

/**
 * Returns nonzero if the species learns the move by level-up at or below the given level in the Gold/Silver learnset
 * (mask 4: Pokemon_GetMoveLearnLevelForVersion maps versions 5 and 6 to mask 4).
 * No caller in code or data found statically.
 * Mask 4 checked against pret: the entries with bit 4 set equal pokegold's level-up learnsets for 249 of 251 species,
 * while the 17 species Crystal changed (such as Suicune and Sneasel) match pokecrystal only under bit 8.
 */
s32 Pokemon_CanLearnByLevelGoldSilver(u8 arg0, u8 arg1, u8 arg2) {
    return Pokemon_FindLevelUpMoveLevel(arg0, arg1, arg2, 4, 1) != 0;
}

s32 Pokemon_GetMoveLearnLevelForVersion(u8 version, u8 species, u8 move, u8 level) {
    switch (version) {
    case 1:
    case 2:
    case 3:
        return Pokemon_FindLevelUpMoveLevel(species, move, level, 1, 0);
    case 4:
        return Pokemon_FindLevelUpMoveLevel(species, move, level, 2, 0);
    case 5:
    case 6:
        return Pokemon_FindLevelUpMoveLevel(species, move, level, 4, 0);
    case 7:
        return Pokemon_FindLevelUpMoveLevel(species, move, level, 8, 0);
    default:
        return 0;
    }
}

s32 Pokemon_IsSmeargleMoveAllowed(u8 move) {
    switch (move) {
    case MIMIC:
    case METRONOME:
    case MIRROR_MOVE:
    case TRANSFORM:
    case STRUGGLE:
    case SKETCH:
    case SLEEP_TALK:
    case BATON_PASS:
        return 0;
    default:
        return 1;
    }
}

extern s32 func_80064248(u8, u8, u8, u8);

s32 func_80064248(arg0, arg1, arg2, arg3)
u8 arg0;
u8 arg1;
u8 arg2;
u8 arg3;
{
  u8 *temp_s1;
  u8 temp_a0;
  s32 temp_v0;
  u8 cur;
  if ((arg0 > 0) && (arg0 < 252))
  {
    if (1) { }
    cur = arg0;
loop_3:
    if ((cur == 235) && (Pokemon_IsSmeargleMoveAllowed(arg1) != 0))
    {
      return 1;
    }

    if (Pokemon_FindLevelUpMoveLevel(arg0, arg1, arg2, arg3, 1) != 0)
    {
      return 1;
    }
    if (0)
    {
    }
    if (Pokemon_CanLearnGen2MachineMove(arg0, arg1) != 0)
    {
      return 1;
    }
    if ((arg3 & 2) && (Pokemon_CanLearnMoveByGen1Machine(arg0, arg1) != 0))
    {
      return 1;
    }
    temp_s1 = D_8009D284 + (cur * 12);
    temp_a0 = *(temp_s1 - 12);
    if (temp_a0 != 0)
    {
      switch (Pokemon_FindEvolutionMethod(temp_a0, arg0, arg2))
      {
        case 0:
          return 0;

        case 1:
          arg2--;

        default:
          break;
      }

      cur = (arg0 = *(temp_s1 - 12));
      goto loop_3;
    }
    return 0;
  }
  return 0;
}

/* Returns func_80064248(`arg0`, `arg1`, `arg2`, 0xFF): whether species `arg0` at level `arg2` can know move `arg1` from any version's learnset, a Gen 2 or Gen 1 TM/HM, Sketch, or a pre-evolution.
 * The battle engine (Battle_ScanIllegalPartyMoves) flags each brought Pokemon move that fails it (the illegal moveset check); also used by battle order selection, the Academy and the debug Pokemon editors. */
s32 Pokemon_IsMoveLegal(s32 arg0, s32 arg1, s32 arg2) {
    return func_80064248(arg0 & 0xFF, arg1 & 0xFF, arg2 & 0xFF, 0xFF);
}


/**
 * Move legality check (func_80064248) with mask 4 (the Gold/Silver learnset), also accepting machines and the
 * evolution chain.
 * Called by func_84301838 (//@src/fragments/battle_preview_ai/fragment81_code.c).
 * Mask 4 is the Gold/Silver learnset: the entries with bit 4 set equal pret pokegold's level-up learnsets for 249 of
 * 251 species.
 */
s32 Pokemon_IsMoveLegalGoldSilver(u8 arg0, u8 arg1, u8 arg2) {
    return func_80064248(arg0, arg1, arg2, 4);
}


/**
 * Move legality check (func_80064248) with mask 0x7F, accepting any version's learnset, machines and the evolution
 * chain.
 * Called by func_84301838 (//@src/fragments/battle_preview_ai/fragment81_code.c).
 * Mask bits 4 and 8 were checked against pret pokegold and pokecrystal learnsets, so 0x7F takes every version.
 * pj64 (Dec 20 hunt on a382167): hit in Free Battle Challenge Cup and Event Battle, called from func_84301838+0x2C.
 */
s32 Pokemon_IsMoveLegalAnyVersion(u8 arg0, u8 arg1, u8 arg2) {
    return func_80064248(arg0, arg1, arg2, 0x7F);
}

s32 func_80064474(arg0, arg1) u8 arg0; u16 arg1; { s32 index = arg0; u8 value; s32 threshold; if ((arg0 > 0) && (arg0 < 0xFC)) { value = D_80098313[index * 22]; if (value == 0xFF) return 0; if (value == 0) return 1; if (value == 0xFE) return 2; threshold = (((arg1 & 0xF000) >> 8) | ((arg1 & 0xF0) >> 4)) & 0xFF; if (value < threshold) return 1; return 2; } return 0; }

/* Returns Unown's letter (1 = A .. 26 = Z) from its packed DVs, using the
 * middle two bits of each DV as in the Game Boy games. */
u8 Unown_GetLetter(u16 arg0) {
    u8 value = ((arg0 & 0x6000) >> 7) | ((arg0 & 0x600) >> 5) |
               ((arg0 & 0x60) >> 3) | ((arg0 & 6) >> 1);
    return value / 10 + 1;
}

/* Returns 1 for shiny DVs: Defense, Speed and Special 10 and Attack 2, 3, 6, 7,
 * 10, 11, 14 or 15, the Game Boy rule. */
s32 Pokemon_IsShinyDvs(s32 arg0) { s32 *value = &arg0; if (((*value) & 0x2FFF) == 0x2AAA) return 1; return 0; }

/**
 * Classifies an HP bar color from current HP (arg0) and max HP (arg1): scales to a 48-pixel bar; 0 HP gives 3, 24 or
 * more pixels gives 0, 10 or more gives 1, otherwise 2. Matches the Game Boy bar thresholds (green, yellow, red).
 * Called by func_8260BEF4 (//@src/fragments/battle_prep/fragment20_12C460.c), BattleUi_PreloadTeamMoveDescriptions
 * (//@src/fragments/battle_engine/fragment79_3ADCA0.c).
 * Same thresholds as pret pokecrystal GetHPPal (home/tilemap.asm, 48-pixel bar). Seen at runtime called from the
 * battle engine.
 */
s32 HpBar_GetColorClass(u16 arg0, u16 arg1) { s32 value; if (arg0 == 0) return 3; value = ((s32)(arg0 * 0x30) / (s32)arg1) & 0xFFFF; if (value >= 0x18) return 0; if (value >= 0xA) return 1; return 2; }

/* Pokerus state from Pokemon byte +0x20 `arg0`: 1 when the low nibble (days left) is nonzero, 2 when only the strain nibble is set (cured), 0 for never infected.
 * The Lab summary (//@src/fragments/lab_ui_support/fragment37_code.c) shows "POKeRUS" (text file 38 entry 20) for state 1. */
s32 Pokemon_GetPokerusState(s32 arg0) { s32 temp_v0 = arg0 & 0xFF; s32 *value = &arg0; if (temp_v0 & 0xF) return 1; if (temp_v0 & 0xF0) return 2; return 0; }

s32 func_80064650(arg0, arg1) u16 arg0; u8 arg1; { s32 value = arg1; if (arg0 == 0) return 1; if (value == 0) return 0; if (value & 7) return 2; if (value & 8) return 3; if (value & 0x10) return 4; if (value & 0x20) return 5; return 6; }

s32 func_80064650();
/**
 * Returns the status condition name for a Pokemon from its HP and status byte: func_80064650 maps HP == 0 to fainted,
 * bits 0-2 to sleep, 3 poison, 4 burn, 5 freeze, else paralysis (0 = OK), and the result indexes text bank 0xE through
 * Text_GetString. Declared void here, but the caller in lab_ui_support uses the returned string. The loaded status
 * strings in pj64 RAM are "OK", "FAINTED", "SLEEP", "POISON", "BURN", "ICE", "PARALYZE", in the order of
 * func_80064650's results 0-6.
 * Called by func_88801554 (//@src/fragments/lab_ui_support/fragment37_code.c).
 */
void Pokemon_GetStatusText(s32 arg0, s32 arg1) { s32 *p0 = &arg0; s32 *p1 = &arg1; Text_GetString(0xE, func_80064650((*p0) & 0xFFFF, (*p1) & 0xFF)); }

/* Display species of Unown letter `arg0` (1 = A ... 26 = Z): 201 for A, else `arg0` + 252 (B = 254 ... Z = 278), the Unown form ids that SpeciesTable_GetIndex maps to Unown's row.
 * Called by Pokemon_GetDisplaySpecies and the Pokedex. */
s32 Unown_GetDisplaySpecies(s32 arg0) {
    s32 *ptr = &arg0;
    s32 value = *ptr & 0xFF;
    if (value == 1) {
        value = 0xC9;
    } else {
        value = value + 0xFC;
    }
    return value & 0xFFFF;
}

// ModelPreview_RefreshSelection and Icon_LoadForPokemon use this ID for models and icons.
// Species 25 with unk_1E bit 1 (set by GbSave Gen 1 unpack for Pokemon Yellow's Partner Pikachu) returns 279 (0x117),
// selecting the Yellow Pikachu model/cry path (Audio_PlayYellowPikachuCry).
//@src/254A0.c
//@src/43700.c
//@src/4CC20.c
u16 Pokemon_GetDisplaySpecies(u8 *mon) {
    u16 result = 252;

    if (((unk_Pokemon_GetDisplaySpecies *)mon)->unk_1E & 1) {
        result = 253;
    } else {
        switch (((unk_Pokemon_GetDisplaySpecies *)mon)->unk_00) {
        case 201:
            result = Unown_GetDisplaySpecies(Unown_GetLetter(((unk_Pokemon_GetDisplaySpecies *)mon)->unk_16) & 0xFF);
            break;
        case 25:
            if (((unk_Pokemon_GetDisplaySpecies *)mon)->unk_1E & 2) {
                result = 279;
            } else {
                result = 25;
            }
            break;
        default:
            if (((unk_Pokemon_GetDisplaySpecies *)mon)->unk_00 > 0 && ((unk_Pokemon_GetDisplaySpecies *)mon)->unk_00 < 252) {
                result = ((unk_Pokemon_GetDisplaySpecies *)mon)->unk_00;
            }
            break;
        }
    }
    return result;
}

/* Returns the name of species `arg0` (Species_GetName: text file 0, entry `arg0` - 1), or the empty string D_800A5160.
 * Callers compare it with a nickname to detect an unnamed Pokemon or print it in battle and editor screens. */
s32 Pokemon_GetSpeciesName(u8 arg0) {
    void *v;
    v = Species_GetName(arg0);
    if (v) {
        return (s32)v;
    }
    return (s32)&D_800A5160;
}

/* Returns species `arg0`'s level-up learnset pointer (word +8 of its 12-byte D_8009D278 row; 3-byte {level, move, version mask} entries ending with level 0), or 0 for an invalid species.
 * Called by Pokemon_ValidateMovesForGbPort, the move relearner, the Lab and the Academy. */
s32 Pokemon_GetLearnset(u8 arg0) { s32 index = arg0; if ((arg0 > 0) && (arg0 < 0xFC)) return *(s32 *)(D_8009D280 + index * 12); return 0; }

/**
 * Egg hatch-time category from the Game Boy hatch counter (byte 0x1C of the in-memory Pokemon): 0 if the Pokemon is
 * not an egg (unk_1E bit 0), otherwise 1 for counters below 6, 2 below 11, 3 below 41, else 4.
 * Called by func_88801554 (//@src/fragments/lab_ui_support/fragment37_code.c).
 * Same thresholds as pret pokecrystal EggStatsScreen (engine/pokemon/stats_screen.asm), which picks "It's making
 * sounds inside", "It moves around inside", "Wonder what's inside?" or "This EGG needs a lot more time". The caller
 * draws text 38 entry category + 37.
 * pj64 (Dec 20 hunt on a382167): hit viewing an Egg's status screen in Gold Lab PC, called from func_88801554+0x10B4.
 */
s32 Pokemon_GetEggHatchCategory(u8 *arg0) { s32 value; if (!(arg0[0x1E] & 1)) return 0; value = arg0[0x1C]; if (value < 6) return 1; if (value < 0xB) return 2; if (value < 0x29) return 3; return 4; }
