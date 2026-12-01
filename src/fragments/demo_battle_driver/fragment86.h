#ifndef _FRAGMENT86_H_
#define _FRAGMENT86_H_

#include "global.h"


typedef struct Fragment86TrainerPrefix {
    u8 bytes[7];
} Fragment86TrainerPrefix;


/* Function prototypes */
s32 fragment86_main(u8 arg0);
s32 func_84400058(u8 arg0);
void func_84400090(u8 *arg0);
void func_84400098(u8 *arg0, u8 arg1);
u8 ByteList_ChooseRandom_fragment86(u8 *list);
u8 func_844001E0(u8 *list);
u8 func_84400338(u8 *arg0);
void func_84400340(void);
s32 ByteList_FindIndex_fragment86(u8 *list, u8 value);
void MovePools_ClassifyCandidate_fragment86(u8 move, u8 *mon);
void MoveSelection_AssignThree_fragment86(u8 *mon, u8 *other);
void Pokemon_GenerateLevel100_fragment86(u8 *mon, u8 group);
void Teams_GenerateLevel100_fragment86(u8 *teams, u32 selector);


s32 func_84400394(u32 arg0);
u8 MoveSelection_ChooseSlot_fragment86(u8 *mon, u8 *other, u8 slot);

#endif // _FRAGMENT86_H_
