#ifndef _FRAGMENT88_H_
#define _FRAGMENT88_H_

#include "global.h"

#ifdef VERSION_US

typedef struct Fragment88GiftPokemon {
    u8 level;
    u8 species;
    u8 moves[4];
} Fragment88GiftPokemon;

typedef struct Fragment88GiftTeam {
    u8 name[11];
    u8 version;
    Fragment88GiftPokemon pokemon[6];
    u8 marker;
    u8 unk_31;
} Fragment88GiftTeam;

#endif


/* Function prototypes */
#ifdef VERSION_US
u16 fragment88_main(u8 arg0);
u8 MysteryGift_RollItemIndex_fragment88(u8 first_bits, u8 second_bits);
u8 MysteryGift_RollDecorationIndex_fragment88(u8 first_bits, u8 second_bits, u8 rare_choice);
void func_81C002E4(void *arg0, void *arg1, u8 arg2);
s32 MysteryGift_TryPrepareSelections_fragment88(u8 slot, u8 allow_special);
u16 MysteryGift_ReceiveReward_fragment88(u8 slot);
u16 MysteryGift_SelectReward_fragment88(s32 decoration_flags_addr);
void MysteryGift_BuildTeam_fragment88(u8 slot);
void func_81C00740(u8 arg0, s16 *arg1, s16 *arg2, s32 arg3, u8 arg4);
void func_81C007A4(u8 arg0, u16 arg1);
#endif

#endif // _FRAGMENT88_H_
