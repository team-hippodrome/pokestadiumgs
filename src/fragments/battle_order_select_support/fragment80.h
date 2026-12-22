#ifndef _FRAGMENT80_H_
#define _FRAGMENT80_H_

#include "global.h"

typedef struct unk_func_84201620 {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02[18];
    u32* unk_14;
} unk_func_84201620;

typedef struct {
    u8 flags;
    u8 rank;
    u8 unk02[2];
    s32 unk04;
    s32 score;
} F84202744Entry;

typedef struct {
    u8 unk00;
    u8 unk01;
    u8 count;
    u8 indices[9];
    s32 total;
} F84202744State;

typedef struct F842029A8State {
    u8 active;
    u8 pad01[4];
    u8 selected;
    u8 count;
    u8 indices[9];
    s32 total;
    F84202744State other_entries[7];
} F842029A8State;

typedef struct F842029A8Record {
    u8 unk00[7];
    u8 roster_count;
    u8 count;
    u8 unk09[0x43];
    u8 mons[6][US_JP(0x58, 0x54)];
    u8 unk25C[US_JP(0x284, 0x26C)];
} F842029A8Record;

typedef struct F80BattleParameters {
    u32 flags;
    u8 unk04[4];
    u8 damage_weight, threat_weight, special_weight;
    u8 unk0B[35];
    u8 move_weight;
    u8 unk2F[21];
} F80BattleParameters;

typedef char F80BattleParametersSize[sizeof(F80BattleParameters)==0x44 ? 1 : -1];

typedef struct Fragment80CandidateList {
    u8 count, unk01[3];
    F84202744State entries[8];
} Fragment80CandidateList;

typedef char Fragment80CandidateListSizeCheck[sizeof(Fragment80CandidateList)==132 ? 1 : -1];

typedef struct Fragment80MatchupRecord { u32 words[US_JP(22, 21)]; } Fragment80MatchupRecord;

typedef struct Fragment80MatchupTeam {
    u8 unk00[0x18];
    Fragment80MatchupRecord members[6];
    u8 unk228[US_JP(0x2B8, 0x2A0)];
} Fragment80MatchupTeam;

typedef char Fragment80MatchupTeamSize[sizeof(Fragment80MatchupTeam)==US_JP(0x4E0, 0x4B0) ? 1 : -1];

typedef char F80SelectionRecordSizes[(sizeof(F84202744Entry)==12 && sizeof(F842029A8Record)==US_JP(0x4E0, 0x4B0) && sizeof(F842029A8State)==132) ? 1 : -1];

typedef struct Fragment80BattleRecord {
    u8 species, item, moves[4], unk_06[22], unk_1C, level;
    u16 unk_1E;
    u32 unk_20[US_JP(14, 13)];
} Fragment80BattleRecord;

typedef struct Fragment80BattleTeam {
    u8 unk_00[7], roster_count, unk_08[16];
    Fragment80BattleRecord members[6];
    u8 unk_228[US_JP(696, 672)];
} Fragment80BattleTeam;

typedef char Fragment80BattleRecordSizes[(sizeof(Fragment80BattleRecord)==US_JP(88, 84) && sizeof(Fragment80BattleTeam)==US_JP(1248, 1200)) ? 1 : -1];

typedef char Fragment80WeaknessTeamSize[sizeof(Fragment80MatchupTeam)==US_JP(0x4E0, 0x4B0) ? 1 : -1];

/* Function prototypes */
s32 fragment80_main(const u8 *arg0);
void func_84200150(u8 *arg0, u8 arg1);
void TypeScore_AddCoefficient0D_fragment80(u8 *arg0, u8 arg1);
void TypeScore_AddCoefficient0E_fragment80(u8 *arg0, u8 arg1);
void TypeScore_AddCoefficient0F_fragment80(u8 *arg0, u8 arg1);
void func_84200390(u8 *arg0, u8 arg1);
void func_84200418(u8 *arg0, u8 arg1, u8 arg2, u8 arg3);
void func_842004A8(u8 *arg0, u8 arg1, u8 arg2, u8 arg3);
void func_84200538(u8 *arg0);
void func_84200540(u8 *arg0);
void func_84200548(u8 *arg0);
void func_84200550(u8 *arg0);
void func_84200558(u8 *arg0, u8 arg1);
void func_842005D4(u8 *arg0);
void func_84200614(u8 *arg0);
void func_8420061C(u8 *arg0);
void func_84200624(u8 *arg0);
void func_84200664(u8 *arg0);
void func_842006A4(u8 *arg0, u8 arg1);
void func_84200710(u8 *arg0);
void func_84200718(u8 *arg0);
void func_84200758(u8 *arg0);
void func_84200760(u8 *arg0);
s32 func_84200768(u8 *arg0);
void func_8420078C(u8 *arg0);
void func_842007CC(u8 *arg0);
void func_842007D4(u8 *arg0);
void func_842007DC(u8 *arg0);
void func_842007E4(u8 *arg0);
void func_842007EC(u8 *arg0);
void func_842007F4(u8 *arg0);
void func_842007FC(u8 *arg0);
void func_84200804(u8 *arg0);
void func_8420080C(u8 *arg0);
s32 func_84200814(u8 *arg0);
void func_84200838(u8 *arg0);
void func_84200840(u8 *arg0);
void func_84200848(u8 *arg0);
void func_84200850(u8 *arg0);
void func_84200858(u8 *arg0);
void func_84200860(u8 *arg0);
void func_84200868(u8 *arg0);
void func_84200870(u8 *arg0);
void func_842008F8(u8 *arg0);
void func_84200900(u8 *arg0);
void func_84200940(u8 *arg0);
void func_84200948(u8 *arg0);
void func_84200950(u8 *arg0);
void func_84200958(u8 *arg0);
void func_84200960(u8 *arg0);
void func_84200968(u8 *arg0);
void MoveDamage_LoadStats_fragment80(void *arg0);
void MoveDamage_ComputeBase_fragment80(void *arg0);
void MoveDamage_ApplyTypeFactors_fragment80(void *arg0);
void MoveDamage_ApplyPowerEffect_fragment80(void *arg0);
void MoveDamage_ApplyEffect_fragment80(void *arg0);
void func_84201620(unk_func_84201620* arg0);
void func_8420168C(void *arg0);
void MoveAccuracy_AdjustLevelDifference_fragment80(u8 *arg0);
void func_84201794(u8 *arg0);
void TeamCandidates_Reset_fragment80(void);
u16 func_8420199C(u8 *arg0, u8 *arg1);
s32 TeamMember_ComputeMatchupValue_fragment80(u8 arg0, u8 arg1, u8 arg2, u8 arg3);
void func_84202294(void *arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4);
s32 TeamCandidate_PassesRules_fragment80(F84202744State *state);
void TeamCandidate_ApplySharedWeakness_fragment80(F84202744State *state);
void func_84202744(F84202744State *arg0);
void TeamCandidates_InsertRanked_fragment80(void *arg0);
void func_842029A8(u8 arg0);
void func_84202A20(u8 arg0);
void func_84202BD0(F84202744State *state);
u8 TeamCandidate_SelectLead_fragment80(F84202744State *state);
u8 func_84202FE4(void *arg0);
void TeamCandidate_PromoteChoice_fragment80(void *arg0);
void TeamRoster_ApplyCandidateOrder_fragment80(void *arg0);
void func_842032AC(void);
void func_84203360(u8 arg0);
void func_842033EC(F842029A8Record *arg0, void *arg1);
u8 func_84203440(void);
u8 func_8420344C(void);
u8 func_84203458(void);
u8 func_84203464(void);
u8 func_84203470(void);
u8 func_8420347C(void);
u8 func_84203488(void);
u8 func_84203494(void);
u8 func_842034A0(void);
u8 * func_842034B0(u8 *arg0, u8 *arg1);


s32 Species_HasType_fragment80(u8 *arg0, s32 arg1);
u8 func_84200094(u8 *arg0, u8 arg1);
u8 Ratio_ScaleToByte_fragment80(u16 value, u16 maximum);
s32 MoveEffect_UsesDamageSimulation_fragment80(u8 effect);
s32 TeamMember_SumMatchupValues_fragment80(u8 arg0, u8 arg1, u8 arg2);


extern F80BattleParameters D_84203A40;
extern F84202744Entry D_84203A88[];
extern F842029A8Record *D_84203B54;

#endif // _FRAGMENT80_H_
