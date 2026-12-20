#ifndef _74020_H_
#define _74020_H_

#include "global.h"


/* Function prototypes */
u8 Species_GetByNameRank(u8 arg0);
u8 Species_GetNameRank(u8 arg0);
u8 NameOrder_SpeciesAtRankWithoutEgg(u8 arg0);
u8 func_800734CC(u8 arg0);
u8 Move_GetByNameRank(u8 arg0);
u8 Move_GetNameRank(u8 arg0);
u8 Item_GetByNameRank(u8 arg0);
u8 Item_GetNameRank(u8 arg0);
u8 Item_GetByAlternateRank(u8 arg0);
u8 Item_GetAlternateRank(u8 arg0);
void func_80073600_padding(void);
s32 Text_CompareNamesForSort(s8 *str1, s8 *str2);
s8 * Text_EucToShiftJis(u8 *arg0, s8 *arg1);

#endif // _74020_H_
