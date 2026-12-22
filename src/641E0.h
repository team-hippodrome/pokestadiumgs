#ifndef _641E0_H_
#define _641E0_H_

#include "global.h"


typedef struct LearnEntry {
    /* 0x0 */ u8 level;
    /* 0x1 */ u8 move;
    /* 0x2 */ u8 mask;
} LearnEntry; // size = 0x3

typedef struct unk_Pokemon_GetDisplaySpecies {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 pad_01[0x15];
    /* 0x16 */ u16 unk_16;
    /* 0x18 */ u8 pad_18[6];
    /* 0x1E */ u8 unk_1E;
} unk_Pokemon_GetDisplaySpecies;


/* Function prototypes */
s32 * Item_GetName(u8 arg0);
s32 * Item_GetGen1Name(u8 arg0);
u8 Item_GetEffectParam(u8 arg0);
s32 Item_BoostsType(u8 arg0, u8 arg1);
s32 Item_IsMail(s32 arg0);
u8 func_8006378C(u8 arg0);
u8 Pokemon_GetJohtoDexNumber(u8 arg0);
u8 Pokemon_GetSpeciesByJohtoDexNumber(u8 arg0);
u8 Pokemon_GetBaseStat(u8 species, u8 stat);
u8 Pokemon_GetType1(u8 arg0);
u8 Pokemon_GetType2(u8 arg0);
u8 Pokemon_GetGrowthRate(u8 arg0);
u8 Pokemon_GetEggGroups(u8 arg0);
u8 Pokemon_FindEvolutionMethod(u8 species, u8 target, u8 level);
u8 Pokemon_GetPreEvolution(u8 arg0);
s32 Pokemon_GetEvolutions(u8 arg0);
s32 Pokemon_CanLearnGen2Machine(u8 arg0, u8 arg1);
s32 Pokemon_CanLearnGen2MachineMove(u8 arg0, u8 arg1);
s32 Pokemon_CheckGen1MachineTable(u8 arg0, u8 arg1);
void func_80063EE4(u8 arg0, u8 arg1);
s32 Pokemon_CanLearnMoveByGen1Machine(u8 arg0, u8 arg1);
s32 Pokemon_CanLearnByLevelAnyVersion(u8 arg0, u8 arg1, u8 arg2);
s32 Pokemon_CanLearnByLevelGoldSilver(u8 arg0, u8 arg1, u8 arg2);
s32 Pokemon_GetMoveLearnLevelForVersion(u8 version, u8 species, u8 move, u8 level);
s32 Pokemon_IsSmeargleMoveAllowed(u8 move);
s32 Pokemon_IsMoveLegal(s32 arg0, s32 arg1, s32 arg2);
s32 Pokemon_IsMoveLegalGoldSilver(u8 arg0, u8 arg1, u8 arg2);
s32 Pokemon_IsMoveLegalAnyVersion(u8 arg0, u8 arg1, u8 arg2);
u8 Unown_GetLetter(u16 arg0);
s32 Pokemon_IsShinyDvs(s32 arg0);
s32 HpBar_GetColorClass(u16 arg0, u16 arg1);
s32 Pokemon_GetPokerusState(s32 arg0);
void Pokemon_GetStatusText(s32 arg0, s32 arg1);
s32 Unown_GetDisplaySpecies(s32 arg0);
u16 Pokemon_GetDisplaySpecies(u8 *mon);
s32 Pokemon_GetSpeciesName(u8 arg0);
s32 Pokemon_GetLearnset(u8 arg0);
s32 Pokemon_GetEggHatchCategory(u8 *arg0);


u8 Item_GetEffect(u8 arg0);
s32 Pokemon_CanLearnGen1Machine(u8 species, u8 machine);
s32 Pokemon_FindLevelUpMoveLevel(u8 species, u8 move, u8 level, u8 mask, u8 flag);

#endif // _641E0_H_
