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

/* Returns the name of Red/Blue/Yellow item `arg0` from text file 0xA (MASTER BALL, ULTRA BALL, GREAT
 * BALL, POKe BALL, TOWN MAP, ...), or the empty string D_800A5154. Gen 1 counterpart of Item_GetName. */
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

u8 func_8006378C(u8 arg0) { return arg0 == 0 ? 1 : D_80097FEF[arg0 * 3]; }

u8 func_800637C0(u8 arg0) { s32 index = arg0; if ((arg0 > 0) && (arg0 < 0xFC)) return D_8009830A[index * 22]; return 0; }

u8 func_80063804(u8 arg0) { s32 index = arg0; if ((arg0 > 0) || (arg0 < 0xFC)) return D_80099E03[index]; return 0; }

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

u8 func_80063A04(u8 arg0) { s32 index = arg0; if ((arg0 > 0) && (arg0 < 0xFC)) return D_80098316[index * 22]; return 0; }

u8 func_80063A48(u8 arg0) { s32 index = arg0; if ((arg0 > 0) && (arg0 < 0xFC)) return D_80098317[index * 22]; return 0; }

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

u8 func_80063B7C(u8 arg0) { s32 index = arg0; if ((arg0 > 0) && (arg0 < 0xFC)) return D_8009D278[index * 12]; return 0; }

/* Returns species `arg0`'s evolution list pointer (word +4 of its 12-byte D_8009D278 row; 3-byte
 * {method, parameter, target} records), or 0 for an invalid species. */
s32 Pokemon_GetEvolutions(u8 arg0) { s32 index = arg0; if ((arg0 > 0) && (arg0 < 0xFC)) return *(s32 *)(D_8009D27C + index * 12); return 0; }

s32 func_80063BF4(u8 arg0, u8 arg1) { s32 index = arg0; s32 bit_index; if ((arg0 > 0) && (arg0 < 0xFC) && (arg1 > 0) && (arg1 < 0x3A)) { bit_index = arg1 - 1; return (D_80098318[index * 22 + (bit_index / 8)] & (1 << (bit_index % 8))) != 0; } return 0; }

s32 func_80063C90(u8 arg0, u8 arg1) {
    u8 a = arg0;
    return func_80063BF4(a, func_80062F98(arg1));
}

/* Returns bit `arg1` - 1 of species `arg0`'s Red/Blue TM/HM bitfield (D_800998AC, 9 bytes per species,
 * species 1-151, machines 1-55). Pokemon_CanLearnGen1Machine adds the per-species exceptions. */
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

void func_80063EE4(u8 arg0, u8 arg1) {
    u8 a = arg0;
    Pokemon_CheckGen1MachineTable(a, func_80063044(arg1));
}

/* Returns Pokemon_CanLearnGen1Machine(`arg0`, func_80063044(`arg1`)): whether species `arg0` can learn
 * move `arg1` from a Red/Blue/Yellow TM or HM. */
s32 Pokemon_CanLearnMoveByGen1Machine(u8 arg0, u8 arg1) {
    u8 a = arg0;
    return Pokemon_CanLearnGen1Machine(a, func_80063044(arg1));
}


/* Returns the level at which `species` learns `move` by level-up up to `level`, from its {level, move,
 * version mask} learnset; an entry counts when its mask & `mask` has a bit in 0x7F, or 0x80 with
 * `level` >= its level. Mask bits from Pokemon_GetMoveLearnLevelForVersion: 1 RBY, 2 Yellow, 4 GS, 8 C. */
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

s32 func_80064070(u8 arg0, u8 arg1, u8 arg2) {
    return Pokemon_FindLevelUpMoveLevel(arg0, arg1, arg2, 0xF, 1) != 0;
}

s32 func_800640B4(u8 arg0, u8 arg1, u8 arg2) {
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
    if (func_80063C90(arg0, arg1) != 0)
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

/* Returns func_80064248(`arg0`, `arg1`, `arg2`, 0xFF): whether species `arg0` at level `arg2` can know
 * move `arg1` from any version's learnset, TM/HM, Sketch or a pre-evolution. Used for the battle
 * engine's illegal-move (pink name) check and random/demo team move picks. */
s32 Pokemon_IsMoveLegal(s32 arg0, s32 arg1, s32 arg2) {
    return func_80064248(arg0 & 0xFF, arg1 & 0xFF, arg2 & 0xFF, 0xFF);
}


s32 func_80064404(u8 arg0, u8 arg1, u8 arg2) {
    return func_80064248(arg0, arg1, arg2, 4);
}


s32 func_8006443C(u8 arg0, u8 arg1, u8 arg2) {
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

s32 func_80064590(u16 arg0, u16 arg1) { s32 value; if (arg0 == 0) return 3; value = ((s32)(arg0 * 0x30) / (s32)arg1) & 0xFFFF; if (value >= 0x18) return 0; if (value >= 0xA) return 1; return 2; }

/* Pokerus state from Pokemon byte +0x20 `arg0`: 1 when the low nibble (days left) is nonzero (shown as
 * POKeRUS, text 38 entry 20), 2 when only the strain nibble is set (cured), 0 for never infected. */
s32 Pokemon_GetPokerusState(s32 arg0) { s32 temp_v0 = arg0 & 0xFF; s32 *value = &arg0; if (temp_v0 & 0xF) return 1; if (temp_v0 & 0xF0) return 2; return 0; }

s32 func_80064650(arg0, arg1) u16 arg0; u8 arg1; { s32 value = arg1; if (arg0 == 0) return 1; if (value == 0) return 0; if (value & 7) return 2; if (value & 8) return 3; if (value & 0x10) return 4; if (value & 0x20) return 5; return 6; }

s32 func_80064650();
void func_800646C8(s32 arg0, s32 arg1) { s32 *p0 = &arg0; s32 *p1 = &arg1; Text_GetString(0xE, func_80064650((*p0) & 0xFFFF, (*p1) & 0xFF)); }

/* Display species of Unown letter `arg0`: 201 for A (1), else `arg0` + 252 (B = 254 ... Z = 278).
 * Called by Pokemon_GetDisplaySpecies. */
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

/* Returns the name of species `arg0` (func_8004B7A4, text file 0), or the empty string D_800A5160.
 * Callers compare it with a nickname to detect an unnamed Pokemon. */
s32 Pokemon_GetSpeciesName(u8 arg0) {
    void *v;
    v = SpeciesModel_GetName(arg0);
    if (v) {
        return (s32)v;
    }
    return (s32)&D_800A5160;
}

/* Returns species `arg0`'s level-up learnset pointer (word +8 of its 12-byte D_8009D278 row), or 0 for an
 * invalid species. Called by Pokemon_ValidateMovesForGbPort. */
s32 Pokemon_GetLearnset(u8 arg0) { s32 index = arg0; if ((arg0 > 0) && (arg0 < 0xFC)) return *(s32 *)(D_8009D280 + index * 12); return 0; }

s32 func_8006483C(u8 *arg0) { s32 value; if (!(arg0[0x1E] & 1)) return 0; value = arg0[0x1C]; if (value < 6) return 1; if (value < 0xB) return 2; if (value < 0x29) return 3; return 4; }
