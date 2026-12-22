#include "global.h"
#include "fragment81.h"
#include "615D0.h"
#include "638E0.h"
#include "6AA80.h"
#include "36300.h"
#include "types.h"
#include "items.h"


/* Original debug strings preceding the trainer name and jump tables. */
const char D_84302A80[] = "ChkTasteWaza\n";
const char D_84302A90[] = "SetupPokeMonList\n";
const char D_84302AA4[] = "SetPokeMon\n";
const char D_84302AB0[] = "SetWaza1\n";
const char D_84302ABC[] = "SetWaza2\n";
const char D_84302AC8[] = "SetWaza3\n";
const char D_84302AD4[] = "SetWaza4\n";
const char D_84302AE0[] = "SetItem\n";
const char D_84302AEC[] = "SetupLearnWaza\n";
const char D_84302AFC[] = "ShuffleWaza\n";
#ifndef VERSION_JP
const char D_84302B0C[] = "SetPP\n";
#endif
const char D_84302B14[] = "ShufflePokeMon\n";
const char D_84302B24[] = "SetPokeMonData\n";
// The five-byte species name template func_84301DEC copies into each party record. Its
// nonmatchings .s carried these bytes in its .rodata section; this definition keeps the
// object's .rodata (the [0x4201D0, .rodata, fragments/81/fragment81_code] subsegment)
// byte-identical now that the function is C.
#ifdef VERSION_JP
const u8 D_84302B34[] = "\xA4\xC0\xA4\xA4\xA4\xCF\xA4\xC1";
#else
const u8 D_84302B34[] = "DAI8";
#endif

u8 HeldItem_ForSpecies_fragment81(u8 species) {
    u8 item = 0;

    switch (species) {
    case 113:
        item = 30;
        break;
    case 83:
        item = 105;
        break;
    case 104:
    case 105:
        item = 118;
        break;
    case 25:
        item = 163;
        break;
    case 132:
        item = 35;
        break;
    }
    return item;
}

extern u8 D_843023A8[]; u8 func_8430009C(void) { return D_843023A8[(Math_NextLcg() & 3)]; }

u8 HeldItem_ForMoveType_fragment81(u8 type) {
    u8 item = 0;

    switch (type) {
    case 0:
        if (Math_NextLcg() & 1) {
            item = 104;
        } else {
            item = 170;
        }
        break;
    case 1:
        item = 98;
        break;
    case 2:
        item = 77;
        break;
    case 3:
        item = 81;
        break;
    case 4:
        item = 76;
        break;
    case 5:
        item = 125;
        break;
    case 7:
        item = 88;
        break;
    case 8:
        item = 113;
        break;
    case 20:
        item = 138;
        break;
    case 21:
        item = 95;
        break;
    case 22:
        item = 117;
        break;
    case 23:
        item = 108;
        break;
    case 24:
        item = 96;
        break;
    case 25:
        item = 107;
        break;
    case 26:
        if (Math_NextLcg() & 1) {
            item = 144;
        } else {
            item = 151;
        }
        break;
    case 27:
        item = 102;
        break;
    case 9:
        item = 143;
        break;
    }
    return item;
}

extern u8 D_843023AC[]; u8 func_843001CC(void) { u32 value = Math_NextLcg(); u32 remainder = value % 10; return D_843023AC[remainder]; }

void func_84300200(u8 *arg0, u8 arg1) {
    if (arg0 != 0) {
        arg0[(u8)++arg0[0]] = arg1;
    }
}

u8 ByteList_ChooseRandom_fragment81(u8 *list) {
    u32 count;
    f32 fraction;
    u8 index;
    u32 offset;

    fraction = (f32)((f64)Math_NextLcg() / 4294967296.0);
    //!bug The count is read before the null-pointer guard.
    count = list[0];
    offset = (u32)((f32)count * fraction);
    index = offset + 1;
    if (count == 0 || list == NULL) {
        return 0;
    }
    return list[index];
}

u8 func_84300348(u8 *arg0) {
    return *arg0;
}

void ByteList_RemoveFirst_fragment81(u8 *list, u8 value) {
    s32 i;
    s32 j;

    if (list[0] > 0) {
        for (i = 1; i <= list[0]; i++) {
            if (list[i] == value) {
                list[i] = 0;
                list[0]--;
                break;
            }
        }
        for (j = i; j <= list[0]; j++) {
            list[j] = list[j + 1];
        }
    }
}

s32 func_843003E0(u8 *arg0, u8 arg1) {
    s32 i;

    for (i = 1; i <= arg0[0]; i++) {
        if (arg0[i] == arg1) {
            return (u8)i;
        }
    }
    return 0;
}

extern void func_84300200(u8 *, u8);
extern s32 func_843003E0(u8 *, u8);
void func_8430042C(u8 *arg0, u8 *arg1) {
    s32 i;

    if (func_843003E0(arg0, arg1[1]) != 0) {
        i = 0;
        if (arg1[2] > 0) {
            do {
                func_84300200(arg0, arg1[1]);
                i++;
            } while (i < arg1[2]);
        }
    }
}

// The move-selection routines pass their chosen move before selecting the next slot.
void MoveLists_ApplySelectionWeights_fragment81(u8 selected_move) {
    Fragment81MoveWeight *record = (Fragment81MoveWeight *)D_843029DC;

    for (; record->selected_move != 0; record++) {
        if (record->selected_move == selected_move) {
            break;
        }
    }
    if (record->move > 0) {
        func_8430042C(D_84302CA2, (u8 *)record);
        func_8430042C(D_84302D06, (u8 *)record);
        func_8430042C(D_84302D56, (u8 *)record);
        func_8430042C(D_84302DA6, (u8 *)record);
        func_8430042C(D_84302DF6, (u8 *)record);
        func_8430042C(D_84302E46, (u8 *)record);
        func_8430042C(D_84302EA0, (u8 *)record);
        func_8430042C(D_84302EFA, (u8 *)record);
        func_8430042C(D_84302F54, (u8 *)record);
        func_8430042C(D_84302FAE, (u8 *)record);
        func_8430042C(D_84302FD2, (u8 *)record);
    }
}


extern Fragment81RulePrefix *D_84302C9C;
s32 MoveRules_MatchesEffect_fragment81(u8 move) {
    u8 *effects = D_84302C9C->effects;

    if (effects == NULL) {
        return 0;
    }
    while (*effects != 0xFF) {
        if (*effects == Move_GetEffect(move)) {
            return 1;
        }
        effects++;
    }
    return 0;
}

extern u8 func_80063838(u8, u8);
s32 func_84300648(u8 arg0) {
    u16 result = 0;
    s32 index;

    for (index = 0; index < 6; index++) {
        result += func_80063838(arg0, index);
    }
    return result;
}

extern u8 Pokemon_GetType1(u8);
extern u8 Pokemon_GetType2(u8);
u8 HeldItem_IsRedundantForType_fragment81(u8 species, u8 held_item) {
    switch (held_item) {
    case PSNCUREBERRY: // reject for Poison or Steel typing.
        if (Pokemon_GetType1(species) == POISON || Pokemon_GetType2(species) == POISON) {
            return 1;
        }
        if (Pokemon_GetType1(species) == STEEL || Pokemon_GetType2(species) == STEEL) {
            return 1;
        }
        break;
    case ICE_BERRY: // reject for Fire typing.
        if (Pokemon_GetType1(species) == FIRE || Pokemon_GetType2(species) == FIRE) {
            return 1;
        }
        break;
    case BURNT_BERRY: // reject for Ice typing.
        if (Pokemon_GetType1(species) == ICE || Pokemon_GetType2(species) == ICE) {
            return 1;
        }
        break;
    }
    return 0;
}

extern u8 HeldItem_IsRedundantForType_fragment81(u8, u8);
// The initializer clears this 24-byte N64 state. Its caller passes the
// rule-table flag as 0/1; see func_82601298.
//@src/fragments/20/fragment20_128B10.c

u8 func_843007BC(u8 arg0, u8 arg1) {
    s32 i;
    u8 *p;

    if (arg1 == 0) {
        return 1;
    }
    if (HeldItem_IsRedundantForType_fragment81(arg0, arg1) != 0) {
        return 1;
    }
    p = D_84302C80;
    for (i = 0; i < D_84302C88.count; i++) {
        if (p[0] != 0 && p[1] == arg1) {
            return 1;
        }
        p += US_JP(0x58, 0x54);
    }
    return 0;
}

s32 func_84300858(u8 arg0) {
    u8 *p;
    s32 i;

    p = D_84302C80;
    i = 0;
    while (i < D_84302C88.count) {
        if (*p != 0 && *p == arg0) {
            return 0;
        }
        i++;
        p += US_JP(0x58, 0x54);
    }
    return 1;
}

s32 Type_IdToChartIndex(s32);
u8 Pokemon_GetType1(u8 arg0);
u8 Pokemon_GetType2(u8 arg0);
s32 func_843008B0(u8 arg0) {
    s32 var_v1;

    var_v1 = ((1 << Type_IdToChartIndex(Pokemon_GetType1(arg0) & 0xFF)) & D_84302C98) != 0;
    if (var_v1 == 0) {
        var_v1 = ((1 << Type_IdToChartIndex(Pokemon_GetType2(arg0) & 0xFF)) & D_84302C98) != 0;
    }
    return var_v1;
}

s32 func_84300928(u8 arg0) {
    u8 *p;
    u8 *q;
    s32 i;
    s32 j;
    p = D_84302C80;
    i = 0;
    while (i < D_84302C88.count) {
        j = 0;
        q = p;
        while (j < 4) {
            if (q[2] == 0) { break; }
            if (q[2] == arg0) { return 0; }
            j++;
            q++;
        }
        i++;
        p += US_JP(0x58, 0x54);
    }
    return 1;
}

extern s32 func_84300648(u8);
extern void func_84300200(u8 *, u8);
void func_843009A4(u8 arg0) {
    s32 result;
    s32 first;
    s32 limit;

    if (arg0 > 0 && arg0 < 0xFC) {
        result = func_84300648(arg0);
        first = ((Fragment81Row *)D_84302566)[D_84302C88.selector].value;
        limit = D_84302C88.stat_limit;
        if ((first < limit && result < limit) || (first >= limit && result >= limit)) {
            func_84300200(D_84303008, arg0);
        } else {
            func_84300200(D_84303108, arg0);
        }
    }
}

extern Fragment81TypeRow D_84302564[];
void SpeciesCandidates_AddType_fragment81(u8 type, s32 force) {
    Fragment81TypeRow *row = &D_84302564[D_84302C88.selector];
    s32 i;
    u8 species;

    if (row->types[type].species != NULL) {
        for (i = 0; i < row->types[type].count; i++) {
            species = row->types[type].species[i];
            if (func_84300858(species) && (force || !func_843008B0(species))) {
                func_843009A4(species);
            }
        }
    }
}

void SpeciesCandidates_PopulateTypes_fragment81(u8 species) {
    s32 type;
    u8 mapped_type;

    for (type = 0; type != 18; type++) {
        if (D_84302C88.rules->types != NULL && (mapped_type = D_84302C88.rules->types[species]) != 0xFF) {
            if (mapped_type == type) {
                SpeciesCandidates_AddType_fragment81(type, 1);
            }
        } else if (!(D_84302C88.used_types & (1 << type))) {
            SpeciesCandidates_AddType_fragment81(type, 0);
        }
    }
}

// Count-prefixed move pools follow the selected species' base-stat total.
extern Fragment81MovePoolsPrefix D_84302CA0;
extern s32 Type_IdToChartIndex(s32);
extern u8 Pokemon_GetType1(u8 arg0);
extern u8 Pokemon_GetType2(u8 arg0);
extern s32 func_84300648(u8);
u8 func_84300BE8(void) {
    u8 result;
    result = 0;
    if (func_84300348(D_84303008) > 0) result = ByteList_ChooseRandom_fragment81(D_84303008);
    else if (func_84300348(D_84303108) > 0) result = ByteList_ChooseRandom_fragment81(D_84303108);
    if (result != 0) {
        D_84302CA0.base_stat_total = func_84300648(result);
        D_84302C88.used_types |= 1 << Type_IdToChartIndex(Pokemon_GetType1(result) & 0xFF);
        D_84302C88.used_types |= 1 << Type_IdToChartIndex(Pokemon_GetType2(result) & 0xFF);
    }
    return result;
}

u8 MoveSelection_ChooseFirst_fragment81(void) {
    u8 move = 0;

    if (func_84300348(D_84302D06) > 0 && (Math_NextLcg() & 1)) {
        move = ByteList_ChooseRandom_fragment81(D_84302D06);
        ByteList_RemoveFirst_fragment81(D_84302D06, move);
        ByteList_RemoveFirst_fragment81(D_84302E46, move);
    } else if (func_84300348(D_84302D56) > 0) {
        move = ByteList_ChooseRandom_fragment81(D_84302D56);
        ByteList_RemoveFirst_fragment81(D_84302D56, move);
        ByteList_RemoveFirst_fragment81(D_84302EA0, move);
    } else if (func_84300348(D_84302D06) > 0) {
        move = ByteList_ChooseRandom_fragment81(D_84302D06);
        ByteList_RemoveFirst_fragment81(D_84302D06, move);
        ByteList_RemoveFirst_fragment81(D_84302E46, move);
    } else if (func_84300348(D_84302E46) > 0 && (Math_NextLcg() & 1)) {
        move = ByteList_ChooseRandom_fragment81(D_84302E46);
        ByteList_RemoveFirst_fragment81(D_84302D06, move);
        ByteList_RemoveFirst_fragment81(D_84302E46, move);
    } else if (func_84300348(D_84302EA0) > 0) {
        move = ByteList_ChooseRandom_fragment81(D_84302EA0);
        ByteList_RemoveFirst_fragment81(D_84302D56, move);
        ByteList_RemoveFirst_fragment81(D_84302EA0, move);
    } else if (func_84300348(D_84302E46) > 0) {
        move = ByteList_ChooseRandom_fragment81(D_84302E46);
        ByteList_RemoveFirst_fragment81(D_84302D06, move);
        ByteList_RemoveFirst_fragment81(D_84302E46, move);
    } else if (func_84300348(D_84302DA6) > 0 && (Math_NextLcg() & 1)) {
        move = ByteList_ChooseRandom_fragment81(D_84302DA6);
        ByteList_RemoveFirst_fragment81(D_84302DA6, move);
        ByteList_RemoveFirst_fragment81(D_84302EFA, move);
    } else if (func_84300348(D_84302DF6) > 0) {
        move = ByteList_ChooseRandom_fragment81(D_84302DF6);
        ByteList_RemoveFirst_fragment81(D_84302DF6, move);
        ByteList_RemoveFirst_fragment81(D_84302F54, move);
    } else if (func_84300348(D_84302DA6) > 0) {
        move = ByteList_ChooseRandom_fragment81(D_84302DA6);
        ByteList_RemoveFirst_fragment81(D_84302DA6, move);
        ByteList_RemoveFirst_fragment81(D_84302EFA, move);
    } else if (func_84300348(D_84302EFA) > 0 && (Math_NextLcg() & 1)) {
        move = ByteList_ChooseRandom_fragment81(D_84302EFA);
        ByteList_RemoveFirst_fragment81(D_84302DA6, move);
        ByteList_RemoveFirst_fragment81(D_84302EFA, move);
    } else if (func_84300348(D_84302F54) > 0) {
        move = ByteList_ChooseRandom_fragment81(D_84302F54);
        ByteList_RemoveFirst_fragment81(D_84302DF6, move);
        ByteList_RemoveFirst_fragment81(D_84302F54, move);
    } else if (func_84300348(D_84302EFA) > 0) {
        move = ByteList_ChooseRandom_fragment81(D_84302EFA);
        ByteList_RemoveFirst_fragment81(D_84302DA6, move);
        ByteList_RemoveFirst_fragment81(D_84302EFA, move);
    }
    MoveLists_ApplySelectionWeights_fragment81(move);
    return move;
}

u8 MoveSelection_ChooseSecond_fragment81(u8 *mon) {
    s32 i;
    u8 chosen;
    u8 first_type;
    u8 species;
    u8 candidates[256];

    chosen = 0;
    first_type = Move_GetType(mon[2]);
    species = mon[0];
    if (Pokemon_GetType1(species) != Pokemon_GetType2(species)) {
        if (Move_GetType(mon[2]) == Pokemon_GetType2(species)) {
            if (func_84300348(D_84302E46) > 0) {
                chosen = ByteList_ChooseRandom_fragment81(D_84302E46);
                ByteList_RemoveFirst_fragment81(D_84302D06, chosen);
                ByteList_RemoveFirst_fragment81(D_84302E46, chosen);
            }
        } else if (Move_GetType(mon[2]) == Pokemon_GetType1(species) && func_84300348(D_84302EA0) > 0) {
            chosen = ByteList_ChooseRandom_fragment81(D_84302EA0);
            ByteList_RemoveFirst_fragment81(D_84302D56, chosen);
            ByteList_RemoveFirst_fragment81(D_84302EA0, chosen);
        }
    }
    if (chosen == 0) {
        candidates[0] = 0;
        for (i = 1; i <= func_84300348(D_84302DA6); i++) {
            if (first_type != Move_GetType(D_84302CA0.physical[i])) {
                func_84300200(candidates, D_84302CA0.physical[i]);
            }
        }
        for (i = 1; i <= func_84300348(D_84302DF6); i++) {
            if (first_type != Move_GetType(D_84302CA0.special[i])) {
                func_84300200(candidates, D_84302CA0.special[i]);
            }
        }
        if (func_84300348(candidates) > 0) {
            chosen = ByteList_ChooseRandom_fragment81(candidates);
        } else if ((Math_NextLcg() & 1) && func_84300348(D_84302DA6) > 0) {
            chosen = ByteList_ChooseRandom_fragment81(D_84302DA6);
            ByteList_RemoveFirst_fragment81(D_84302DA6, chosen);
            ByteList_RemoveFirst_fragment81(D_84302EFA, chosen);
        }
        if (chosen == 0) {
            if (func_84300348(D_84302DF6) > 0) {
                chosen = ByteList_ChooseRandom_fragment81(D_84302DF6);
                ByteList_RemoveFirst_fragment81(D_84302DF6, chosen);
                ByteList_RemoveFirst_fragment81(D_84302F54, chosen);
            } else if (func_84300348(D_84302DA6) > 0) {
                chosen = ByteList_ChooseRandom_fragment81(D_84302DA6);
                ByteList_RemoveFirst_fragment81(D_84302DA6, chosen);
                ByteList_RemoveFirst_fragment81(D_84302EFA, chosen);
            }
        }
    }
    MoveLists_ApplySelectionWeights_fragment81(chosen);
    return chosen;
}

extern void ByteList_RemoveFirst_fragment81(u8 *, u8);
extern void MoveLists_ApplySelectionWeights_fragment81(u8);
u8 func_843013A4(u8 *arg0) {
    u8 result;

    result = 0;
    if (func_84300348(D_84302CA2) > 0) {
        result = ByteList_ChooseRandom_fragment81(D_84302CA2);
        ByteList_RemoveFirst_fragment81(D_84302CA2, result);
    } else if (func_84300348(D_84302FAE) > 0) {
        result = ByteList_ChooseRandom_fragment81(D_84302FAE);
        if (func_84300928(result) == 0) {
            result = ByteList_ChooseRandom_fragment81(D_84302FAE);
        }
        ByteList_RemoveFirst_fragment81(D_84302FAE, result);
    } else if (func_84300348(D_84302FD2) > 0) {
        result = ByteList_ChooseRandom_fragment81(D_84302FD2);
        ByteList_RemoveFirst_fragment81(D_84302FD2, result);
    }
    MoveLists_ApplySelectionWeights_fragment81(result);
    return result;
}

extern u8 Pokemon_GetBaseStat(u8, u8);
u8 MoveSelection_ChooseFourth_fragment81(u8 *mon) {
    s32 i;
    u8 species;
    u8 chosen;
    u8 scanned_move;
    u8 current_type;
    u8 first_type;
    u8 second_type;
    u8 attack;
    u8 special_attack;
    u8 candidates[256];

    species = mon[0];
    chosen = 0;
    first_type = Move_GetType(mon[2]);
    second_type = Move_GetType(mon[3]);
    attack = Pokemon_GetBaseStat(species, 1);
    special_attack = Pokemon_GetBaseStat(species, 4);
    candidates[0] = 0;
    if (attack >= special_attack || func_84300348(D_84302F54) == 0) {
        for (i = 1; func_84300348(D_84302EFA) >= i; i++) {
            scanned_move = D_84302CA0.group2_physical[i];
            current_type = Move_GetType(scanned_move);
            if (current_type != first_type && current_type != second_type) {
                func_84300200(candidates, scanned_move);
            }
        }
    }
    if (special_attack >= attack || func_84300348(D_84302EFA) == 0) {
        for (i = 1; func_84300348(D_84302F54) >= i; i++) {
            scanned_move = D_84302CA0.group2_special[i];
            current_type = Move_GetType(scanned_move);
            if (current_type != first_type && current_type != second_type) {
                func_84300200(candidates, scanned_move);
            }
        }
    }
    if (func_84300348(candidates) > 0 && (Math_NextLcg() & 1)) {
        chosen = ByteList_ChooseRandom_fragment81(candidates);
    }
    if (chosen == 0) {
        if (func_84300348(D_84302FD2) > 0) {
            chosen = ByteList_ChooseRandom_fragment81(D_84302FD2);
            //!bug Removes the last scanned move instead of the choice; empty scans leave it unset.
            ByteList_RemoveFirst_fragment81(D_84302FD2, scanned_move);
        } else if (func_84300348(candidates) > 0) {
            chosen = ByteList_ChooseRandom_fragment81(candidates);
        }
    }
    return chosen;
}

u8 func_843016CC(u8 *arg0) {
    u8 species;
    u8 move_type;
    u8 item;
    u8 roll;

    species = arg0[0];
    move_type = arg0[2];
    do {
        roll = Math_NextLcg() & 0xFF;
        if (roll >= 243) {
            item = HeldItem_ForSpecies_fragment81(species);
            if (item == 0) {
                item = func_8430009C();
            }
        } else if (roll >= 205) {
            item = func_8430009C();
        } else if (roll >= 116) {
            switch (Move_GetEffect(move_type)) {
                case 40:
                case 41:
                case 87:
                case 88:
                case 89:
                case 91:
                case 144:
                    item = func_843001CC();
                    break;
                default:
                    item = Move_GetType(move_type);
                    item = HeldItem_ForMoveType_fragment81(item);
                    break;
            }
        } else {
            item = func_843001CC();
        }
    } while (func_843007BC(species, item) != 0);
    return item;
}

#ifdef VERSION_JP
extern s32 Pokemon_IsMoveLegalAnyVersion(s32, s32, s32);
#else
extern s32 Pokemon_IsMoveLegalAnyVersion(u8, u8, u8);
#endif
extern s32 Pokemon_IsMoveLegalGoldSilver(u8, u8, u8);
s32 func_84301838(u8 arg0, u8 arg1, u8 arg2) {
    if (D_84302C8C != 0) {
        return Pokemon_IsMoveLegalAnyVersion(arg0, arg1, arg2);
    } else {
        return Pokemon_IsMoveLegalGoldSilver(arg0, arg1, arg2);
    }
}

extern s32 func_800630C0(u8);
void MovePools_ClassifyLearnable_fragment81(u8 species) {
    u8 primary;
    u8 secondary;
    u8 move;
    u8 move_type;
    u8 level;
    s32 i;

    level = D_84302564[D_84302C88.selector].level;
    primary = Pokemon_GetType1(species);
    secondary = Pokemon_GetType2(species);
    for (i = 1; i != 252; i++) {
        move = i;
        if (func_843003E0(D_84302380, move) == 0 && func_84301838(species, move, level) != 0) {
            move_type = Move_GetType(move);
            if (MoveRules_MatchesEffect_fragment81(move)) {
                func_84300200(D_84302CA2, move);
            } else if (func_843003E0(D_8430232C, move)) {
                func_84300200(D_84302FAE, move);
            } else if (func_843003E0(D_84302350, move)) {
                func_84300200(D_84302FD2, move);
            } else {
                if (func_843003E0(D_84302280, move)) {
                    if (move_type == primary) {
                        func_84300200(D_84302D06, move);
                    } else if (move_type == secondary) {
                        func_84300200(D_84302D56, move);
                    } else if (func_800630C0(move)) {
                        func_84300200(D_84302DA6, move);
                    } else {
                        func_84300200(D_84302DF6, move);
                    }
                }
                if (func_843003E0(D_843022D0, move)) {
                    if (move_type == primary) {
                        func_84300200(D_84302E46, move);
                    } else if (move_type == secondary) {
                        func_84300200(D_84302EA0, move);
                    } else if (func_800630C0(move)) {
                        func_84300200(D_84302EFA, move);
                    } else {
                        func_84300200(D_84302F54, move);
                    }
                }
            }
        }
    }
}

void Pokemon_ShuffleMoves_fragment81(u8 *mon) {
    u8 count = 0;
    s32 i;
    u8 index;
    u8 temp;

    //!bug The move byte is read before the bound, including mon[6] at count 4.
    while ((mon + 2)[count] != 0 && count < 4) {
        count++;
    }
    if (count >= 2) {
        for (i = 0; i < 3; i++) {
            index = Math_NextLcg() % count;
            temp = (mon + 2)[index];
            (mon + 2)[index] = mon[2];
            mon[2] = temp;
        }
    }
}

extern void MovePools_ClassifyLearnable_fragment81(u8);
void func_84301BA4(u8 *arg0) {
    u8 value;

    value = arg0[0];
    switch (value) {
    case 0x84:
        arg0[2] = 0x90;
        arg0[3] = 0;
        arg0[4] = 0;
        arg0[5] = 0;
        return;
    case 0xCA:
        arg0[2] = 0x44;
        arg0[3] = 0xF3;
        arg0[4] = 0xDB;
        arg0[5] = 0xC2;
        return;
    default:
        MovePools_ClassifyLearnable_fragment81(value);
        arg0[2] = MoveSelection_ChooseFirst_fragment81();
        arg0[3] = MoveSelection_ChooseSecond_fragment81(arg0);
        arg0[4] = func_843013A4(arg0);
        arg0[5] = MoveSelection_ChooseFourth_fragment81(arg0);
        return;
    }
}

void func_84301C58(u8 *arg0) {
    s32 i;
    u8 *p;
    u8 value;
    u8 result;

    p = arg0;
    i = 0;
    do {
        value = p[2];
        if (value == 0) {
            return;
        }
        result = Move_GetBasePp(value);
        i++;
        p++;
        p[0x17] = result;
    } while (i != 4);
}

void TeamRoster_Shuffle_fragment81(void) {
#ifndef VERSION_JP
    u32 value;
#endif
    u8 index;
#ifdef VERSION_JP
    s32 i;
#endif
    Fragment81PokemonRecord saved;
#ifndef VERSION_JP
    s32 i;
#endif

    i = 10;
    while (i-- > 0) {
#ifdef VERSION_JP
        index = Math_NextLcg() % 6;
#else
        value = Math_NextLcg();
#endif
        saved = ((Fragment81PokemonRecord *)D_84302C80)[0];
#ifndef VERSION_JP
        index = value % 6;
#endif
        ((Fragment81PokemonRecord *)D_84302C80)[0] = ((Fragment81PokemonRecord *)D_84302C80)[index];
        ((Fragment81PokemonRecord *)D_84302C80)[index] = saved;
    }
}

/* mkdraft:func_84301DEC begin */
extern void _bzero(void *, s32);
extern void SpeciesCandidates_PopulateTypes_fragment81(u8);

extern const u8 D_84302B34[];


// Writes a six-entry party, one 0x58-byte record per iteration.
//
// The loop steps arg0 itself instead of declaring `u8 *mon = arg0;`. IDO only copies the
// parameter into $s0 at entry (`or s0,a0,zero` before `sw ra,0x44(sp)`, 0x84301E24/0x84301E28)
// when the parameter is modified in the body; a separate pointer turns the same copy into a
// body instruction that the scheduler places after the ra save (diff score 60).


void func_84301DEC(void *arg0) {
    s32 i;

    for (i = 0; i != 6; i++) {
        _bzero(&D_84302CA0, 0x362);
        _bzero(D_84303008, 0x200);
        SpeciesCandidates_PopulateTypes_fragment81(i);
        ((u8 *)arg0)[0] = func_84300BE8();
        ((u8 *)arg0)[0x1D] = D_84302564[D_84302C88.selector].level;
        func_84301BA4(((u8 *)arg0));
        ((u8 *)arg0)[1] = func_843016CC(((u8 *)arg0));
        // FAKE: the & 0xFFFF costs no instruction but one temp slot; it keeps the following
        // call's t-registers in the target's numbering (diff score 315 without the mask).
        *(u16 *)(((u8 *)arg0) + 6) = (u16)(Math_NextLcg() & 0xFFFF);
        Pokemon_ShuffleMoves_fragment81(((u8 *)arg0));
        func_84301C58(((u8 *)arg0));
        *(s32 *)(((u8 *)arg0) + 8) = Pokemon_ExpForLevel(((u8 *)arg0)[0], ((u8 *)arg0)[0x1D]);
        if (D_84302C88.use_rule_table == 0) {
            s32 cut = (s32)((0x2A8 - D_84302CA0.base_stat_total) * 0xFFFF) / 500;

            *(u16 *)(((u8 *)arg0) + 0xC) = cut;
            *(u16 *)(((u8 *)arg0) + 0xE) = cut;
            *(u16 *)(((u8 *)arg0) + 0x10) = cut;
            *(u16 *)(((u8 *)arg0) + 0x12) = cut;
            *(u16 *)(((u8 *)arg0) + 0x14) = cut;
        }
        // FAKE: temp slot from the & 0xFFFF as above; diff score 285 without the mask.
        *(u16 *)(((u8 *)arg0) + 0x16) = (u16)(Math_NextLcg() & 0xFFFF);
        // FAKE: temp slot from the & 0xFF as above; diff score 285 without the mask.
        ((u8 *)arg0)[0x1C] = (u8)(Math_NextLcg() & 0xFF);
        if (((u8 *)arg0)[0] == 0x19 && !(Math_NextLcg() & 0xFF)) {
            ((u8 *)arg0)[0x1E] |= 2;
        }
        *(u16 *)(((u8 *)arg0) + 0x26) = Pokemon_CalculateStat(0, ((u8 *)arg0)[0], *(u16 *)(((u8 *)arg0) + 0xC), ((u8 *)arg0)[0x1D], *(u16 *)(((u8 *)arg0) + 0x16));
        *(u16 *)(((u8 *)arg0) + 0x2A) = Pokemon_CalculateStat(1, ((u8 *)arg0)[0], *(u16 *)(((u8 *)arg0) + 0xE), ((u8 *)arg0)[0x1D], *(u16 *)(((u8 *)arg0) + 0x16));
        *(u16 *)(((u8 *)arg0) + 0x2C) = Pokemon_CalculateStat(2, ((u8 *)arg0)[0], *(u16 *)(((u8 *)arg0) + 0x10), ((u8 *)arg0)[0x1D], *(u16 *)(((u8 *)arg0) + 0x16));
        *(u16 *)(((u8 *)arg0) + 0x2E) = Pokemon_CalculateStat(3, ((u8 *)arg0)[0], *(u16 *)(((u8 *)arg0) + 0x12), ((u8 *)arg0)[0x1D], *(u16 *)(((u8 *)arg0) + 0x16));
        *(u16 *)(((u8 *)arg0) + 0x30) = Pokemon_CalculateStat(4, ((u8 *)arg0)[0], *(u16 *)(((u8 *)arg0) + 0x14), ((u8 *)arg0)[0x1D], *(u16 *)(((u8 *)arg0) + 0x16));
        *(u16 *)(((u8 *)arg0) + 0x32) = Pokemon_CalculateStat(5, ((u8 *)arg0)[0], *(u16 *)(((u8 *)arg0) + 0x14), ((u8 *)arg0)[0x1D], *(u16 *)(((u8 *)arg0) + 0x16));
        *(u16 *)(((u8 *)arg0) + 0x28) = *(u16 *)(((u8 *)arg0) + 0x26);
        *(Fragment81PokemonName *)(((u8 *)arg0) + 0x40) = *(Fragment81PokemonName *)D_84302B34;
        GbText_EncodeName(((u8 *)arg0) + 0x4C, ((u8 *)arg0) + 0x40);
        Text_CopySpeciesName((s32)(((u8 *)arg0) + 0x34), ((u8 *)arg0)[0]);
        arg0 = ((u8 *)arg0) + US_JP(0x58, 0x54);
        D_84302C88.count = D_84302C88.count + 1;
        D_84302C88.unk_0C = D_84302C88.unk_0C + D_84302CA0.base_stat_total;
        D_84302C88.stat_limit = (s32)D_84302C88.unk_0C / (s32)D_84302C88.count;
    }
    TeamRoster_Shuffle_fragment81();
}
/* mkdraft:func_84301DEC end */

s32 func_843020F0(void) {
    s32 mode;

    if (BattleSetup_IsRound2() != 0) {
        return 1;
    }
    mode = BattleSetup_GetModeCode() & 0xFF00;
    if ((mode == 0x100) || (mode == 0x200)) {
        return 1;
    }
    return 0;
}

extern void _bzero(void *, s32);
extern Fragment81RulePrefix D_843028DC[];
extern Fragment81RulePrefix D_84302A44[];
void func_84302148(u8 *arg0, u8 arg1, s32 arg2) {
    D_84302C80 = arg0;
    if (D_84302C80 != NULL) {
#ifdef VERSION_JP
        func_8004C4B0(6);
#endif
        _bzero(&D_84302C88, 24);
        Math_SeedLcg(osGetCount());
        D_84302C88.selector = BattleSetup_GetRoom() - 1;
        D_84302C88.unk_0C = 0;
        D_84302C88.stat_limit = 0;
        D_84302C88.count = 0;
        D_84302C88.unk_02 = arg1;
        D_84302C88.unk_03 = (arg2 != 0 ? 0 : 101 - D_84302C88.selector * 12) + 128;
        D_84302C88.unk_04 = func_843020F0();
        D_84302C88.used_types = 0;
        D_84302C88.use_rule_table = arg2;
        if (arg2 != 0) {
            D_84302C88.rules = &D_843028DC[(D_84302C88.selector & 3) * 8 + D_84302C88.unk_02];
        } else {
            D_84302C88.rules = &D_84302A44[Math_NextLcg() % 6];
        }
        func_84301DEC(arg0);
#ifdef VERSION_JP
        func_8004C504(6);
#endif
    }
}
