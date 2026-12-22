#ifndef _FRAGMENT81_H_
#define _FRAGMENT81_H_

#include "global.h"


typedef struct Fragment81MoveWeight {
    u8 selected_move;
    u8 move;
    u8 copies;
} Fragment81MoveWeight;

typedef struct Fragment81RulePrefix {
    u8 *types;
    u8 *effects;
} Fragment81RulePrefix;

typedef struct Fragment81SelectionState {
    u8 count;
    u8 selector;
    u8 unk_02;
    u8 unk_03;
    s32 unk_04;
    s32 use_rule_table;
    u16 unk_0C;
    u16 stat_limit;
    u32 used_types;
    Fragment81RulePrefix *rules;
} Fragment81SelectionState;

typedef struct {
    u16 value;
    u8 tail[0x92];
} Fragment81Row;

typedef struct Fragment81TypeEntry {
    u8 count;
    u8 *species;
} Fragment81TypeEntry;

typedef struct Fragment81TypeRow {
    u8 level;
    u8 unk_01;
    u16 stat_cutoff;
    Fragment81TypeEntry types[18];
} Fragment81TypeRow;

typedef struct Fragment81MovePoolsPrefix {
    u16 base_stat_total;
    u8 effects[100];
    u8 primary[80];
    u8 secondary[80];
    u8 physical[80];
    u8 special[80];
    u8 group2_primary[90];
    u8 group2_secondary[90];
    u8 group2_physical[90];
    u8 group2_special[90];
} Fragment81MovePoolsPrefix;

typedef struct Fragment81PokemonRecord {
    u32 words[US_JP(22, 21)];
} Fragment81PokemonRecord;

typedef struct {
    u8 name[US_JP(5, 9)];
} Fragment81PokemonName;


/* Function prototypes */
u8 HeldItem_ForSpecies_fragment81(u8 species);
u8 HeldItem_ForMoveType_fragment81(u8 type);
u8 ByteList_ChooseRandom_fragment81(u8 *list);
u8 func_84300348(u8 *arg0);
void func_8430042C(u8 *arg0, u8 *arg1);
s32 MoveRules_MatchesEffect_fragment81(u8 move);
u8 func_843007BC(u8 arg0, u8 arg1);
s32 func_84300858(u8 arg0);
s32 func_843008B0(u8 arg0);
s32 func_84300928(u8 arg0);
void func_843009A4(u8 arg0);
void SpeciesCandidates_AddType_fragment81(u8 type, s32 force);
u8 func_84300BE8(void);
u8 MoveSelection_ChooseFirst_fragment81(void);
u8 MoveSelection_ChooseSecond_fragment81(u8 *mon);
u8 func_843013A4(u8 *arg0);
u8 MoveSelection_ChooseFourth_fragment81(u8 *mon);
u8 func_843016CC(u8 *arg0);
s32 func_84301838(u8 arg0, u8 arg1, u8 arg2);
void Pokemon_ShuffleMoves_fragment81(u8 *mon);
void func_84301BA4(u8 *arg0);
void func_84301C58(u8 *arg0);
void TeamRoster_Shuffle_fragment81(void);
void func_84301DEC(void *arg0);
s32 func_843020F0(void);
void func_84302148(u8 *arg0, u8 arg1, s32 arg2);


void func_84300200(u8 *arg0, u8 arg1);
void ByteList_RemoveFirst_fragment81(u8 *list, u8 value);
s32 func_843003E0(u8 *arg0, u8 arg1);
void MoveLists_ApplySelectionWeights_fragment81(u8 selected_move);
s32 func_84300648(u8 arg0);
u8 HeldItem_IsRedundantForType_fragment81(u8 species, u8 held_item);
void SpeciesCandidates_PopulateTypes_fragment81(u8 species);
void MovePools_ClassifyLearnable_fragment81(u8 species);


extern Fragment81SelectionState D_84302C88;

#endif // _FRAGMENT81_H_
