#include "global.h"
#include "6AA80.h"
#include "65820.h"
#include "71E10.h"
#include "73C80.h"
#include "517E0.h"
#include "3E40.h"
#include "4CC20.h"


extern void main_pool_push_state(s32);
extern void main_pool_pop_state(s32);
extern void Audio_RequestIfChanged(s32);
extern void Fragment_Load(s32, void *, void *);
extern s32 Fragment_LoadAndCall(s32, void *, void *, u32, u32);
extern u8 D_88000000;
extern u8 D_88B00000;
extern u8 fragment29_ROM_START;
extern u8 fragment30_ROM_START;
extern u8 fragment40_ROM_START;
extern u8 fragment41_ROM_START;
/* Loads the Pokemon Lab support library (fragment 29), runs the Mystery Gift
 * fragment (fragment 40) in its own pool state, then sets game state 2.
 * No caller in the US build: no C, asm or ROM-table reference (static scan of a382167). */
void MysteryGift_Run(void) {
    main_pool_push_state(0x70727374);
    Audio_RequestIfChanged(0x44);
    Fragment_Load(((u32) ((s32) &D_88000000 & 0x0FF00000) >> 20) - 0x10, &fragment29_ROM_START, &fragment30_ROM_START);
    Fragment_LoadAndCall(((u32) ((s32) &D_88B00000 & 0x0FF00000) >> 20) - 0x10, &fragment40_ROM_START, &fragment41_ROM_START, 0, 0);
    main_pool_pop_state(0x70727374);
    Game_SetState(2);
}

extern void main_pool_push_state(s32);
extern void main_pool_pop_state(s32);
extern void *main_pool_alloc(s32, s32);
extern void _bzero(void *, s32);
extern void Save_GetOptions(void *);
extern s32 Save_FlushBank(s32);
extern void Save_EnsureBankLoaded(s32);
extern void Save_ResetAndCommitTypedRecord(s32, s32);
extern s16 D_8009DF74;
extern s32 D_8009DF40;


void *func_80069F20(arg0, arg1, arg2)
s32 arg0;
s32 arg1;
s32 arg2;
{
  s32 spare;
  s32 local[4];
  s32 flag;
  unk_D_8009DF70 *obj;
  flag = 0;
  if ((arg0 != 0) || (arg1 != 0))
  {
    main_pool_push_state(0x5F62746C);
    Save_EnsureBankLoaded(3);
    if (arg0 != 0)
    {
      Save_GetOptions(local);
      if ((*((u16 *) (((u8 *) local) + 2))) & 1)
      {
        flag = 1;
      }
    }
    if (arg1 != 0)
    {
      Save_LoadSuspendRecord(arg1, arg2);
      if (D_8009DF74 != 0)
      {
        Save_ResetAndCommitTypedRecord(0x15, 0);
        Save_FlushBank(3);
      }
    }
    main_pool_pop_state(0x5F62746C);
  }
  obj = main_pool_alloc(0x80, 0);
  if (obj != NULL)
  {
    _bzero(obj, 0x80);
    obj->mode = 0xFFFF;
    obj->unk_02 = 0;
    obj->flags = 0;
    if (flag != 0)
    {
      obj->flags |= 1;
    }
    if (D_8009DF74 != 0)
    {
      D_8009DF74 = 0;
      obj->flags |= 4;
    }
    obj->rulesIndex = -1;
    if (obj) {}
    obj->unk_08[0] = -2;
    obj->unk_08[1] = -2;
    if ((D_8009DF74 && D_8009DF74) && D_8009DF74)
    {
    }
    obj->unk_08[2] = -2;
    obj->unk_08[3] = -2;
    obj->unk_0C = 0;
    obj->unk_10 = -1;
    obj->unk_12 = 0;
    obj->unk_14 = -1;
    obj->unk_1A = 0;
    obj->unk_1C = main_pool_alloc(US_JP(0x9DC, 0x97C), 0);
    if (obj->unk_1C != NULL)
    {
      _bzero(obj->unk_1C, US_JP(0x9DC, 0x97C));
      obj->unk_20 = main_pool_alloc(US_JP(0x490, 0x480), 0);
      if (obj->unk_20 != NULL)
      {
        _bzero(obj->unk_20, US_JP(0x490, 0x480));
      }
    }
    obj->unk_24 = main_pool_alloc(US_JP(0x958, 0x8F8), 0);
    if (obj->unk_24 != NULL)
    {
      _bzero(obj->unk_24, US_JP(0x958, 0x8F8));
      obj->unk_24->unk_93C[0] = -1;
      if ((((D_8009DF10 & D_8009DF20) + (D_8009DF10 | D_8009DF20)) + ((D_8009DF30 & D_8009DF40) + (D_8009DF30 | D_8009DF40)))) { }
      obj->unk_24->unk_93C[1] = -1;
      obj->unk_24->unk_93C[2] = -1;
      obj->unk_24->unk_93C[3] = -1;
    }
    obj->unk_28 = main_pool_alloc(US_JP(0x8A0, 0x840), 0);
    if (obj->unk_28 != NULL)
    {
      _bzero(obj->unk_28, US_JP(0x8A0, 0x840));
    }
    obj->unk_2C = main_pool_alloc(US_JP(0x904, 0x8A4), 0);
    if (obj->unk_2C != NULL)
    {
      _bzero(obj->unk_2C, US_JP(0x904, 0x8A4));
    }
    obj->unk_30 = NULL;
    obj->unk_34 = NULL;
    D_8009DF70 = (s32) obj;
  }
  return obj;
}

extern void *func_80069F20();
void *BattleScene_ResetParticipantModelFlags(s32 arg0) {
    return func_80069F20(arg0, 0, 0);
}

#ifdef CC_CHECK
extern void *func_80069F20(); void func_8006A160(void) { func_80069F20(0, 0, 0); }
#else
extern void *func_80069F20(); void func_8006A160(void) { func_80069F20(); }
#endif

extern void _bzero(void *, s32);
/* Clears the battle session's 0x958-byte team-entry block (D_8009DF70->unk_24, the block BattleSetup_BuildTeamEntryArgs hands to the team entry screen) and sets its four slot entries at +0x93C to -1.
 * Called by the cup, castle and Free Battle drivers before team entry. */
void BattleSetup_ResetTeamEntry(void) {
    unk_D_8009DF70_24 *ptr;
    if (D_8009DF70 != 0) {
        ptr = ((unk_D_8009DF70 *)D_8009DF70)->unk_24;
        if (ptr != NULL) {
            _bzero(ptr, US_JP(0x958, 0x8F8));
            ((unk_D_8009DF70 *)D_8009DF70)->unk_24->unk_93C[0] = -1;
            ((unk_D_8009DF70 *)D_8009DF70)->unk_24->unk_93C[1] = -1;
            ((unk_D_8009DF70 *)D_8009DF70)->unk_24->unk_93C[2] = -1;
            ((unk_D_8009DF70 *)D_8009DF70)->unk_24->unk_93C[3] = -1;
        }
    }
}

extern void *main_pool_alloc(s32, s32);
NodeA1FC *func_8006A1FC(s32 arg0) {
    NodeA1FC *result = NULL;
    if (D_8009DF70 != 0) {
        result = main_pool_alloc(0xC, 0);
        if (result != NULL) {
            _bzero(result, 0xC);
            result->next = (s32)((unk_D_8009DF70 *)D_8009DF70)->unk_1C;
            result->value = arg0;
            ((unk_D_8009DF70 *)D_8009DF70)->unk_30 = result;
        }
    }
    return result;
}

/* Allocates the 0x50-byte event battle block of the battle setup context with
 * its defaults (1, 15, 30). Returns NULL without a context. */
InitA278 *BattleSetup_CreateEventBattleBlock(void) {
    InitA278 *result = NULL;
    if (D_8009DF70 != 0) {
        result = main_pool_alloc(0x50, 0);
        if (result != NULL) {
            ((unk_D_8009DF70 *)D_8009DF70)->unk_34 = result;
            _bzero(result, 0x50);
            result->value4 = 1;
            result->value6 = 0xF;
            result->value8 = 0x1E;
        }
    }
    return result;
}

extern s32 D_8009DF70; void func_8006A2EC(void) { D_8009DF70 = 0; }

extern s32 D_8009DF70; s32 func_8006A2F8(u16 value){s32 result=0; unk_D_8009DF70 *ptr=(unk_D_8009DF70 *)D_8009DF70; if(ptr!=NULL){ptr->flags|=value; result=1;} return result;}

extern s32 D_8009DF70; s32 func_8006A328(u16 value){s32 result=0; unk_D_8009DF70 *ptr=(unk_D_8009DF70 *)D_8009DF70; if(ptr!=NULL){ptr->flags&=~value; result=1;} return result;}

/* Returns whether any of bits arg0 are set in the battle setup's flag word (D_8009DF70 offset 0x04; func_8006A2F8
 * sets bits, func_8006A328 clears them); 0 without a battle setup. pj64: BattleSetup_BuildPrepArgs tests 0x2 in
 * Battle Now and Game_State09_GymLeaderCastle tests 0x4 on Castle entry (both 0 on a new save). */
s32 BattleSetup_TestFlags(u16 value) { s32 result = 0; if (D_8009DF70 != 0) result = ((((unk_D_8009DF70 *)D_8009DF70)->flags & value) != 0); return result; }

/* Returns flag bit 0 of the battle setup. The mode drivers pass it as the round-2 argument of
 * BattleSetup_SetTrainerSet / BattleSetup_GetTrainerSetForRoom (diaulos debug_battle.c calls that lookup with its sRound2
 * for the same argument, and BattleSetup_RestoreSuspendData sets or clears the bit from the suspend data).
 * pj64: 0 in Battle Now on a new save (called from Game_State14_BattleNow). */
s32 BattleSetup_IsRound2(void) { s32 result = 0; if (D_8009DF70 != 0 && (((unk_D_8009DF70 *)D_8009DF70)->flags & 1) != 0) result = 1; return result; }

/* Stores mode code arg0 in the battle setup (offset 0x00); BattleSetup_GetModeCode reads it back. Families in the high
 * byte: 0x000 Stadium cups (low byte 0 Little, 1 Poke, 2 Challenge, 3 Prime, as diaulos debug_battle.c's MODE_*),
 * 0x200 Free Battle, 0x300 Gym Leader Castle, 0x400 Academy, 0x500 Battle Now, 0x600 Rival. pj64: Battle Now
 * (Game_State14_BattleNow) stores 0x500 and Castle entry (Game_State09_GymLeaderCastle) 0x300. */
s32 BattleSetup_SetModeCode(u16 arg0) { s32 result = 0; if (D_8009DF70 != 0) { ((unk_D_8009DF70 *)D_8009DF70)->mode = arg0; result = 1; } return result; }

/* Returns the mode code stored by BattleSetup_SetModeCode (0xFFFF without a setup). pj64: returned 0x500 right after
 * Battle Now stored it. Called by the mode drivers and the battle engine
 * (//@src/fragments/battle_engine/fragment79_381170.c). */
s32 BattleSetup_GetModeCode(void) { s32 result = 0xFFFF; if (D_8009DF70 != 0) result = ((unk_D_8009DF70 *)D_8009DF70)->mode; return result; }

/* Stores room arg0 (cup division, Castle room 5-24, Academy class 25-27; diaulos debug_battle.c CASTLE_FIRST_GYM and
 * ACADEMY_FIRST_ROOM) at offset 0x02 of the battle setup. Called by the mode drivers and
 * BattleSetup_RestoreSuspendData. */
s32 BattleSetup_SetRoom(s32 value) { s32 result = 0; if (D_8009DF70 != 0) { ((unk_D_8009DF70 *)D_8009DF70)->unk_02 = value; result = 1; } return result; }

/* Returns the battle session's room (D_8009DF70 offset 0x02), or 0 if no session exists: the cup division 1-4 (Poke, Great, Ultra, Master Ball), the Gym Leader Castle stop 5-24
 * (text archive 0x12 names, see BattleSetup_GetRoomNameTextId) or the Academy class 25-27. */
s32 BattleSetup_GetRoom(void) { s32 result = 0; unk_D_8009DF70 *ptr = (unk_D_8009DF70 *)D_8009DF70; if (ptr != NULL) result = ptr->unk_02; return result; }

/* Stores rule set arg0 at offset 0x06 of the battle setup and clears the 0x44-byte rule block at 0x3C. pj64: Battle Now
 * stores 0xC and Castle entry 6. Called by the mode drivers in 66DF0.c, 674D0.c, 67F00.c, 68F90.c, 69650.c and 69F70.c. */
s32 BattleSetup_SetRules(s32 value) { s32 result = 0; if (D_8009DF70 != 0) { ((unk_D_8009DF70 *)D_8009DF70)->rulesIndex = value; _bzero(&((unk_D_8009DF70 *)D_8009DF70)->unk_3C, 0x44); result = 1; } return result; }

/* Returns the battle session's rule set (D_8009DF70 offset 0x06; 0xE selects the custom rule block at +0x3C), or -1 if no session exists.
 * The mode drivers pass it through func_8006A51C to Audio_SetModeBlocking(8, ...), and the battle engine reads it. */
s32 BattleSetup_GetRules(void) { s32 result = -1; unk_D_8009DF70 *ptr = (unk_D_8009DF70 *)D_8009DF70; if (ptr != NULL) result = ptr->rulesIndex; return result; }

/* Copies the 0x44-byte custom rule block arg0 into the battle session (+0x3C) and selects it (rule set 0xE). Free Battle (//@src/69650.c func_80068B78) passes a rule set
 * from the custom rules record (Save_GetCustomRulesRecord); Event Battle (//@src/68F90.c) passes its own. Returns 0 if no session exists or arg0 is NULL. */
s32 BattleSetup_SetCustomRules(void *arg0) {
    s32 result = 0;
    if ((D_8009DF70 != 0) && (arg0 != NULL)) {
        ((unk_D_8009DF70 *)D_8009DF70)->rulesIndex = 0xE;
        ((unk_D_8009DF70 *)D_8009DF70)->unk_3C = *(CopyA4AC *)arg0;
        result = 1;
    }
    return result;
}

/* mkdraft:func_8006A51C begin */
/* Maps a rule set id (BattleSetup_GetRules) to the value the battle passes to Audio_SetModeBlocking(8, ...).
 * Called by the mode drivers in 674D0.c, 68F90.c, 69650.c and 69F70.c. */
s32 func_8006A51C(s32 arg0) {
    s32 result = 0;
    switch (arg0) {
    case 0:
        result = 9;
        break;
    case 1:
        result = 4;
        break;
    case 2:
        result = 5;
        break;
    case 3:
        result = 6;
        break;
    case 4:
        result = 7;
        break;
    case 5:
        result = 16;
        break;
    case 8:
        result = 1;
        break;
    case 9:
        result = 2;
        break;
    case 10:
        result = 3;
        break;
    case 11:
        result = 15;
        break;
    case 12:
        result = 8;
        break;
    case 13:
        result = 8;
        break;
    case 14:
        result = 17;
        break;
    }
    return result;
}
/* mkdraft:func_8006A51C end */

/* Maps a cup division 1-4 to index 0-3 (-1 otherwise). Called by BattleSetup_GetRulesForRoom. */
s32 func_8006A5AC(s32 arg0) {
    s32 result = -1;
    switch (arg0) {
    case 1: result = 0; break;
    case 2: result = 1; break;
    case 3: result = 2; break;
    case 4: result = 3; break;
    }
    return result;
}

extern s32 func_8006A5AC(s32);
/* Returns the rule set for mode code arg0 (family in the high byte, cup in the low byte), room arg1 and round (arg2 nonzero = round 2), or -1 for an unknown combination;
 * division-dependent cups use D_8009DF78/D_8009DF88. The mode drivers pass the result to BattleSetup_SetRules. */
s32 BattleSetup_GetRulesForRoom(u16 code, s32 arg1, s32 arg2) {
    s32 result = -1;
    s32 index;

    switch (code & 0xFF00) {
    case 0x000:
    case 0x100:
    case 0x200:
        switch (code & 0xFF) {
        case 0:
            result = 0;
            break;
        case 1:
            index = func_8006A5AC(arg1);
            if (index >= 0) {
                result = D_8009DF78[index];
            }
            break;
        case 2:
            index = func_8006A5AC(arg1);
            if (index >= 0) {
                result = D_8009DF88[index];
            }
            break;
        case 3:
            if (arg2 != 0) {
                result = 13;
            } else {
                result = 12;
            }
            break;
        case 32:
            result = 5;
            break;
        case 16:
            result = 14;
            break;
        }
        break;
    case 0x300:
        result = 6;
        break;
    case 0x400:
        result = 12;
        break;
    case 0x500:
        if (arg2 != 0) {
            result = 13;
        } else {
            result = 12;
        }
        break;
    case 0x600:
        result = 11;
        break;
    }
    return result;
}

/* mkdraft:BattleSetup_GetTrainerSetForRoom begin */

/* Returns the trainer set (battle-prep table file in ROM archive 0xB) for mode code arg0, room arg1 and
 * round arg2: 5/6 Free Battle, 7-12 cups, 13-32 Gym Leader Castle rooms, 33 Rival, 34-60 their round 2
 * sets, 61-68 Challenge Cup, 69-71 Academy classes. Called by BattleSetup_SetTrainerSet and func_8006AB68. */
s32 BattleSetup_GetTrainerSetForRoom(u16 arg0, s32 arg1, s32 arg2) {
 u16 high; s32 value; s32 low; s32 result; u16 *home=&arg0;
 /* arg0's address is taken only to reproduce the 0(sp) store IDO emits in the prologue;
    no statement reads through home. Same declaration shape as BattleSetup_GetModeNameTextId. */
 high=arg0;
 value=high;
 result=-1;
 high&=0xFF00;
 switch(high){
 case 0:
  low=(u16)value; low&=0xFF;
  switch(low){
   case 0: if(arg2!=0){result=38;}else{result=11;} break;
   case 2:
    switch(arg1){
     case 1: if(arg2!=0){result=65;}else{result=61;} break;
     case 2: if(arg2!=0){result=66;}else{result=62;} break;
     case 3: if(arg2!=0){result=67;}else{result=63;} break;
     case 4: if(arg2!=0){result=68;}else{result=64;} break;
    }
    break;
   case 1:
    switch(arg1){
     case 1: if(arg2!=0){result=34;}else{result=7;} break;
     case 2: if(arg2!=0){result=35;}else{result=8;} break;
     case 3: if(arg2!=0){result=36;}else{result=9;} break;
     case 4: if(arg2!=0){result=37;}else{result=10;} break;
    }
    break;
   case 3: if(arg2!=0){result=39;}else{result=12;} break;
  }
  break;
 case 0x300:
  switch(arg1){
   case 5: if(arg2!=0){result=40;}else{result=13;} break;
   case 6: if(arg2!=0){result=41;}else{result=14;} break;
   case 7: if(arg2!=0){result=42;}else{result=15;} break;
   case 8: if(arg2!=0){result=43;}else{result=16;} break;
   case 9: if(arg2!=0){result=44;}else{result=17;} break;
   case 10: if(arg2!=0){result=45;}else{result=18;} break;
   case 11: if(arg2!=0){result=46;}else{result=19;} break;
   case 12: if(arg2!=0){result=47;}else{result=20;} break;
   case 13: if(arg2!=0){result=48;}else{result=21;} break;
   case 14: if(arg2!=0){result=49;}else{result=22;} break;
   case 15: if(arg2!=0){result=50;}else{result=23;} break;
   case 16: if(arg2!=0){result=51;}else{result=24;} break;
   case 17: if(arg2!=0){result=52;}else{result=25;} break;
   case 18: if(arg2!=0){result=53;}else{result=26;} break;
   case 19: if(arg2!=0){result=54;}else{result=27;} break;
   case 20: if(arg2!=0){result=55;}else{result=28;} break;
   case 21: if(arg2!=0){result=56;}else{result=29;} break;
   case 22: if(arg2!=0){result=57;}else{result=30;} break;
   case 23: if(arg2!=0){result=58;}else{result=31;} break;
   case 24: if(arg2!=0){result=59;}else{result=32;} break;
  }
  break;
 case 0x600: if(arg2!=0){result=60;}else{result=33;} break;
 case 0x400:
  switch(arg1){
   case 25: result=69; break;
   case 26: result=70; break;
   case 27: result=71; break;
  }
  break;
 case 0x200:
 case 0x500:
  if(arg2!=0){result=6;}else{result=5;}
  break;
 }
 return result;
}
/* mkdraft:BattleSetup_GetTrainerSetForRoom end */

extern s32 BattleSetup_GetTrainerSetForRoom(u16, s32, s32);
/* Calls BattleSetup_GetTrainerSetForRoom and discards the result. Called by func_82502634 in the Gym Leader Castle
 * (//@src/fragments/gym_leader_castle/fragment21_140B40.c). */
void func_8006AB68(s32 arg0, s32 arg1, s32 arg2) { s32 *p = &arg0; BattleSetup_GetTrainerSetForRoom(arg0 & 0xFFFF, arg1, arg2); }

/* Stores BattleSetup_GetTrainerSetForRoom(arg0, arg1, arg2) at offset 0x10 of the battle setup. Called by the mode drivers. */
s32 BattleSetup_SetTrainerSet(u16 arg0, s32 arg1, s32 arg2) {
    s32 result = 0;
    s32 value;
    if (D_8009DF70 != 0) {
        value = BattleSetup_GetTrainerSetForRoom(arg0, arg1, arg2);
        ((unk_D_8009DF70 *)D_8009DF70)->unk_10 = value;
        result = 1;
    }
    return result;
}

/* Copies the low bytes of the four words at arg0 to offset 0x08 of the battle setup (the mode drivers pass their
 * scene config). Called by the mode drivers in 66DF0.c, 674D0.c, 67F00.c, 68F90.c, 69650.c and 69F70.c. */
s32 func_8006ABD8(void *arg0) {
    s32 var_v1;

    var_v1 = 0;
    if (D_8009DF70 != 0) {
        var_v1 = 1;
        ((unk_D_8009DF70 *)D_8009DF70)->unk_08[0] = (s8) ((s32 *)arg0)[0];
        ((unk_D_8009DF70 *)D_8009DF70)->unk_08[1] = (s8) ((s32 *)arg0)[1];
        ((unk_D_8009DF70 *)D_8009DF70)->unk_08[2] = (s8) ((s32 *)arg0)[2];
        ((unk_D_8009DF70 *)D_8009DF70)->unk_08[3] = (s8) ((s32 *)arg0)[3];
    }
    return var_v1;
}

/* Stores arg0 at offset 0x0C of the battle setup. Called by the mode drivers (the Battle Debug port sets 0). */
s32 func_8006AC28(s32 value) { s32 result = 0; if (D_8009DF70 != 0) { ((unk_D_8009DF70 *)D_8009DF70)->unk_0C = value; result = 1; } return result; }

/* Sets the index of the next battle of the session (offset 0x12 of the battle setup), read by
 * BattleSetup_GetBattleIndex. Called by the mode drivers and BattleSetup_RestoreSuspendData. */
s32 BattleSetup_SetBattleIndex(s32 value) { s32 result = 0; if (D_8009DF70 != 0) { ((unk_D_8009DF70 *)D_8009DF70)->unk_12 = value; result = 1; } return result; }

/* Returns the index of the current battle within the cup or castle run (D_8009DF70 offset 0x12), or -1 if no session exists.
 * BattleSetup_IsFinalBattle compares it with the run's battle count; the drivers use it to pick the stage and battle music. */
s32 BattleSetup_GetBattleIndex(void) { s32 result = -1; unk_D_8009DF70 *ptr = (unk_D_8009DF70 *)D_8009DF70; if (ptr != NULL) result = ptr->unk_12; return result; }

extern s32 BattleSetup_IsLastBattleIndex(s32, s32);
/* Returns 1 if the session's battle count (offset 0x16) equals the current battle index (offset 0x12) + 1, i.e. this is the last battle of the run; 0 otherwise or without a session. */
s32 BattleSetup_IsFinalBattle(void) { s32 result = 0; unk_D_8009DF70 *ptr = (unk_D_8009DF70 *)D_8009DF70; if (ptr != NULL) result = BattleSetup_IsLastBattleIndex(ptr->unk_12, ptr->unk_16); return result; }

/* Stores the number of battles of the current room at offset 0x16; BattleSetup_IsFinalBattle compares it with the
 * battle index. pj64: Battle Now stores 1, and Falkner's Castle room (Bird Keeper Matt, then Falkner) stores 2.
 * Called by the mode drivers. */
s32 BattleSetup_SetBattleCount(s32 value) { s32 result = 0; if (D_8009DF70 != 0) { ((unk_D_8009DF70 *)D_8009DF70)->unk_16 = value; result = 1; } return result; }

/* Returns the number of battles in the current run (D_8009DF70 offset 0x16, set by BattleSetup_SetBattleCount), or 0 if no session exists. No caller found in code or data. */
s32 BattleSetup_GetBattleCount(void) { s32 result = 0; unk_D_8009DF70 *ptr = (unk_D_8009DF70 *)D_8009DF70; if (ptr != NULL) result = ptr->unk_16; return result; }

/* mkdraft:BattleSetup_GetStageForRoom begin */


/* Returns the battle stage for mode code arg0 and room arg1: Castle rooms map to stages 0-22 (room 14, the Elite Four,
 * picks its member's stage by arg2), cups to 23-26, Academy 27, Free Battle and Battle Now 28, Rival 29. These are the
 * bit numbers of Save_IsStageUnlocked. pj64: (0x500) gives 28 in Battle Now; (0x300, 5) gives 0 for Falkner's room,
 * which func_826028E0 then unlocks with Save_UnlockStage(0). Called by the mode drivers and func_826028E0
 * (//@src/fragments/battle_prep/fragment20_128B10.c). */
s32 BattleSetup_GetStageForRoom(u16 code, s32 kind, s32 level) {
    s32 result = -1;
    // FAKE: `code` is already u16, so this mask is an arithmetic nop; it keeps a
    // zero-extended copy of `code` alive in a second register for the default
    // path's low-byte read below. Score as `s32 value = code;`: 460.
    s32 value = code & 0xFFFF;
    u16 group = code & 0xFF00;

    switch (group) {
    case 0x300:
        switch (kind - 5) {
        case 0:
            result = 0;
            break;
        case 1:
            result = 1;
            break;
        case 2:
            result = 2;
            break;
        case 3:
            result = 3;
            break;
        case 4:
            result = 5;
            break;
        case 5:
            result = 4;
            break;
        case 6:
            result = 8;
            break;
        case 7:
            result = 6;
            break;
        case 8:
            result = 7;
            break;
        case 9:
            if ((level >= 0) && (level < 4)) {
                result = level + 9;
            } else {
                result = 9;
            }
            break;
        case 10:
            result = 13;
            break;
        case 11:
            result = 14;
            break;
        case 12:
            result = 15;
            break;
        case 13:
            result = 18;
            break;
        case 14:
            result = 16;
            break;
        case 15:
            result = 17;
            break;
        case 16:
            result = 19;
            break;
        case 17:
            result = 20;
            break;
        case 18:
            result = 21;
            break;
        case 19:
            result = 22;
            break;
        }
        break;
    case 0x400:
        result = 27;
        break;
    case 0x500:
        result = 28;
        break;
    case 0x600:
        result = 29;
        break;
    default:
        result = value & 0xFF;
        switch (result) {
        case 0:
            result = 23;
            break;
        case 1:
            result = 25;
            break;
        case 2:
            result = 24;
            break;
        case 3:
            result = 26;
            break;
        default:
            result = 28;
            break;
        }
        break;
    }
    return result;
}
/* mkdraft:BattleSetup_GetStageForRoom end */

/* Stores stage arg0 (BattleSetup_GetStageForRoom numbering) at offset 0x14 of the battle setup; BattleSetup_GetStage
 * returns it and the battle fragment receives it. pj64: 28 in Battle Now, 0 in Falkner's Castle room.
 * Called by the mode drivers. */
s32 BattleSetup_SetStage(s32 value) { s32 result = 0; if (D_8009DF70 != 0) { ((unk_D_8009DF70 *)D_8009DF70)->unk_14 = value; result = 1; } return result; }

/* Returns the battle session's stage (D_8009DF70 offset 0x14, BattleSetup_GetStageForRoom numbering), or -1 if no session exists. The mode drivers pass it to the battle fragment. */
s32 BattleSetup_GetStage(void) { s32 result = -1; unk_D_8009DF70 *ptr = (unk_D_8009DF70 *)D_8009DF70; if (ptr != NULL) result = ptr->unk_14; return result; }

/* Copies the 4-byte header of a COM trainer row into side `arg0` of the battle record (+0x498): +0x49A is
 * the BattleAi table index and +0x49B the text bank of the trainer's lines (read by
 * BattleDialogue_CollectEntriesForSide). Returns 1 on success. */
s32 BattleSetup_SetSideComHeader(s32 arg0, void *arg1) {
    unk_D_8009DF70_1C *base;
    s32 result = 0;
    if (D_8009DF70 != 0) {
        base = ((unk_D_8009DF70 *)D_8009DF70)->unk_1C;
        if (base != NULL) {
            base->unk_000[arg0].unk_498 = *(U4A *)arg1;
            result = 1;
        }
    }
    return result;
}

/* Copies the 4-byte trainer header at arg1 into side arg0 of the battle argument (D_8009DF70->unk_1C entry +0x498, the field BattleSetup_SetSideComHeader also writes) and sets
 * that side's byte +0x11 to 1. Only caller: func_82601824 in battle prep (//@src/fragments/battle_prep/fragment20_128B10.c), for side 1. What +0x11 changes is not established.
 * pj64: not called by Poke Cup battle prep.
 * JP Mobile Stadium only: gated on (mode & 0xFF00) == 0x700. */
s32 func_8006AF28(s32 arg0, void *arg1) {
    unk_D_8009DF70_1C *base;
    s32 result = 0;
    unk_D_8009DF70_1C_entry *dst;
    if (D_8009DF70 != 0) {
        base = ((unk_D_8009DF70 *)D_8009DF70)->unk_1C;
        if (base != NULL) {
            dst = &base->unk_000[arg0];
            dst->unk_498 = *(U4A *)arg1;
            dst->unk_011 = 1;
            result = 1;
        }
    }
    return result;
}


/* Returns the battle setup's team buffer pointer (offset 0x1C). No caller found in code or data. */
s32 func_8006AF84(void) {
    return (s32)((unk_D_8009DF70 *)D_8009DF70)->unk_1C;
}

/* Returns the trainer set of the session (D_8009DF70->unk_10, written by BattleSetup_SetTrainerSet), or
 * -1 if no session exists.
 * No caller in the US build: no C, asm or ROM-table reference (static scan of a382167). */
s32 BattleSetup_GetTrainerSet(void) { s32 result = -1; unk_D_8009DF70 *ptr = (unk_D_8009DF70 *)D_8009DF70; if (ptr != NULL) result = ptr->unk_10; return result; }

/* Returns 1 for trainer sets 69-71, the sets BattleSetup_GetTrainerSetForRoom returns for mode 0x400 rooms 25-27 (the Academy
 * classes). The battle prep (func_82600020) then takes every second row of the set as the opponent, since Academy rows
 * come in pairs. pj64: returns 0 for set 5 (Battle Now) and 13 (Falkner's room).
 * Called by func_82600020 (//@src/fragments/battle_prep/fragment20_1280F0.c). */
s32 BattleSetup_IsAcademyTrainerSet(s32 arg0) {
    s32 result;
    s32 value = 1;
    if ((arg0 != 0x45) && (arg0 != 0x46) && (arg0 != 0x47)) {
        result = 0;
    } else {
        result = value;
    }
    return result;
}

/* Builds a four-slot index map in arg0 from the four slot numbers in arg1: each listed slot maps to itself, the rest
 * are -2, and when arg1 holds -1 the first unused slot becomes -1. Called by BattleSetup_ApplyPrepTeams, BattleSetup_LoadTeamEntrySides,
 * BattleSetup_BuildTeamEntryArgs and BattleSetup_BuildPrepArgs. */
void func_8006AFE4(s8 *arg0, s8 *arg1) {
    s32 found = 0;
    s32 i = 0;
    s8 *ptr = arg0;
    s8 value;
    do {
        i++;
        *ptr = -2;
        ptr++;
    } while (i < 4);
    i = 0;
    ptr = arg1;
    do {
        value = *ptr;
        i++;
        if (value >= 0) {
            arg0[value] = value;
        } else if (value == -1) {
            found = 1;
        }
        ptr++;
    } while (i < 4);
    i = 0;
    if (found != 0) {
        ptr = arg0;
loop:
        i++;
        if (*ptr == -2) {
            *ptr = -1;
            return;
        }
        ptr++;
        if (i != 4) goto loop;
    }
}

/* Returns the first of four slots in arg0 that holds -1, or -1. Called by BattleSetup_ApplyPrepTeams, BattleSetup_LoadTeamEntrySides and BattleSetup_BuildPrepArgs. */
s32 func_8006B07C(s8 *arg0) {
    s32 result = -1;
    s32 sentinel = -1;
    s32 i = 0;
    for (i = 0; i < 4; i++) {
        if (arg0[i] == sentinel) {
            result = i;
            break;
        }
    }
    return result;
}


// Destination block: four slots of six entries, the slot map built by func_8006AFE4 and one
// 12-byte record per slot.

// Source block: four groups of six entries and one 12-byte record per group, indexed like unk_08.


extern void _bcopy(void *, void *, s32);

// For each of the four unk_08 entries, copies source group i (its 12-byte record and its six
// 0x58-byte entries) from unk_2C into the unk_24 slot that unk_08[i] names; -1 selects the slot
// func_8006B07C reports as free, and other negative values skip the group. Returns 1 when
// D_8009DF70 is set, else 0.
/* Copies the teams battle prep built (D_8009DF70->unk_2C: a 12-byte trainer record and six Pokemon per side) into the team-entry block's slots, putting sides marked -1
 * in the first free slot. Used where the player does not enter a team (Academy, Challenge Cup, Battle Now). */
s32 BattleSetup_ApplyPrepTeams(void) {
    s32 result = 0;
    s32 free_slot;
    s32 i;
    s32 j;
    s32 slot;

    // D_8009DF70 is declared s32 for this file's offset-based accessors. Comparing it as a
    // pointer is needed for the match (s32 compare: diff score 385).
    if ((unk_D_8009DF70 *)D_8009DF70 != NULL) {
        result = 1;
        func_8006AFE4(((unk_D_8009DF70 *)D_8009DF70)->unk_24->unk_900, ((unk_D_8009DF70 *)D_8009DF70)->unk_08);
        free_slot = func_8006B07C(((unk_D_8009DF70 *)D_8009DF70)->unk_24->unk_900);
        for (i = 0; i < 4; i++) {
            slot = ((unk_D_8009DF70 *)D_8009DF70)->unk_08[i];
            if (slot == -1) {
                slot = free_slot;
            }
            if (slot >= 0) {
                _bcopy(&((unk_D_8009DF70 *)D_8009DF70)->unk_2C->unk_8D0[i],
                       &((unk_D_8009DF70 *)D_8009DF70)->unk_24->unk_904[slot], 12);
                for (j = 0; j < 6; j++) {
                    ((unk_D_8009DF70 *)D_8009DF70)->unk_24->unk_000[slot][j].unk_00 =
                        ((unk_D_8009DF70 *)D_8009DF70)->unk_2C->unk_90[i][j];
                }
            }
        }
    }
    return result;
}


/* mkdraft:BattleSetup_LoadTeamEntrySides begin */
extern void _bcopy(void *, void *, s32);


// D_8009DF70 holds the unk_D_8009DF70 base pointer; the pointer-typed test emits the
// beq/bne pair the target uses, while the file's s32 declaration adds a copy for it.


/* Copies two 0x220-byte side records from arg0 (12-byte trainer record at +4, the byte at +2 and, when arg1 is nonzero, six Pokemon from +0x10) into the team-entry block's slots,
 * and sets the slot bits of sides whose byte +1 is set. Called by the Event Battle state (//@src/68F90.c). */
s32 BattleSetup_LoadTeamEntrySides(u8 *arg0, s32 arg1) {
    s32 result = 0;
    s32 free_slot;
    s32 i;
    s32 j;
    s32 slot;
    unk_func_8006B428 *src;

    if ((unk_D_8009DF70 *)D_8009DF70 != NULL) {
        result = 1;
        func_8006AFE4(((unk_D_8009DF70 *)D_8009DF70)->unk_24->unk_900,
                      ((unk_D_8009DF70 *)D_8009DF70)->unk_08);
        free_slot = func_8006B07C(((unk_D_8009DF70 *)D_8009DF70)->unk_24->unk_900);
        ((unk_D_8009DF70 *)D_8009DF70)->unk_24->unk_955 = 0;
        for (i = 0; i < 2; i++) {
            src = (unk_func_8006B428 *)(arg0 + i * US_JP(0x220, 0x208));
            slot = ((unk_D_8009DF70 *)D_8009DF70)->unk_08[i];
            if (slot == -1) {
                slot = free_slot;
            }
            if (slot >= 0) {
                if (src->unk_01 != 0) {
                    ((unk_D_8009DF70 *)D_8009DF70)->unk_24->unk_955 |= 1 << slot;
                }
                _bcopy(&src->unk_04, &((unk_D_8009DF70 *)D_8009DF70)->unk_24->unk_904[slot], 12);
                ((unk_D_8009DF70 *)D_8009DF70)->unk_24->unk_934[slot] = src->unk_02;
                if (arg1 != 0) {
                    for (j = 0; j < 6; j++) {
                        ((unk_D_8009DF70 *)D_8009DF70)->unk_24->unk_000[slot][j].unk_00 = src->unk_10[j];
                    }
                }
            }
        }
    }
    return result;
}
/* mkdraft:BattleSetup_LoadTeamEntrySides end */

/* Stores arg0 at offset 0x1A of the battle setup. Called by Game_State13_EventBattle (//@src/68F90.c).
 * pj64 (Dec 20 hunt on a382167): hit in scene "mystery gift", called from Game_State13_EventBattle+0x70. */
s32 func_8006B790(s32 value) { s32 result = 0; if (D_8009DF70 != 0) { ((unk_D_8009DF70 *)D_8009DF70)->unk_1A = value; result = 1; } return result; }

/* Stores arg0 at offset 0x1B of the battle setup. No caller found in code or data. */
s32 func_8006B7B4(s32 value) { s32 result = 0; if (D_8009DF70 != 0) { ((unk_D_8009DF70 *)D_8009DF70)->unk_1B = value; result = 1; } return result; }

/* Stores arg0 at offset 0x18 of the battle setup (saved in the suspend data by BattleSetup_SaveSuspendData).
 * Called by the cup driver (//@src/674D0.c) and BattleSetup_RestoreSuspendData. */
s32 func_8006B7D8(s32 value) { s32 result = 0; if (D_8009DF70 != 0) { ((unk_D_8009DF70 *)D_8009DF70)->unk_18 = value; result = 1; } return result; }

/* Returns the mode code of registered-team group arg0: 0 Free Battle (0x220), 1 Little Cup (0x000), 2 Poke Cup
 * (0x001), 3 Prime Cup (0x003), 4 Gym Leader Castle (0x300), 5 Rival (0x600); inverse of
 * BattleSetup_GetTeamGroupForMode. Group 4 is the group the Castle's team entry selects (pj64, Save_SelectTeamGroup).
 * Called by func_8FB02418 in the debug registered Pokemon editor
 * (//@src/fragments/debug_registered_pokemon_editor/fragment9_code.c). */
s32 BattleSetup_GetModeForTeamGroup(s32 arg0) {
    s32 var_v1;

    var_v1 = 0xFFFF;
    switch (arg0) {
        case 0:
            var_v1 = 544;
            break;
        case 1:
            var_v1 = 0;
            break;
        case 2:
            var_v1 = 1;
            break;
        case 3:
            var_v1 = 3;
            break;
        case 4:
            var_v1 = 768;
            break;
        case 5:
            var_v1 = 1536;
            break;
    }

    return var_v1;
}

/* Returns the registered-team group (Save_SelectTeamGroup 0-5) used by mode code arg0: cups 0x000/0x100 by cup (Little
 * 1, Poke 2, Prime 3), Gym Leader Castle 4, Rival 5; Free Battle (0x200) uses group 0 when arg1 is 5, else its cup's
 * group. Called by BattleSetup_BuildTeamEntryArgs. */
s32 BattleSetup_GetTeamGroupForMode(s32 arg0, s32 arg1) {
    s32 high;
    s32 low;
    s32 result;

    high = arg0 & 0xFF00;
    result = -1;
    switch (high) {
    case 0x200:
        low = arg0 & 0xFF;
        if (arg1 == 5) {
            result = 0;
        } else {
            switch (low) {
            case 0:
                result = 1;
                break;
            case 1:
                result = 2;
                break;
            case 3:
                result = 3;
                break;
            }
        }
        break;
    case 0:
    case 0x100:
        low = arg0 & 0xFF;
        switch (low) {
        case 0:
            result = 1;
            break;
        case 1:
            result = 2;
            break;
        case 3:
            result = 3;
            break;
        }
        break;
    case 0x300:
        result = 4;
        break;
    case 0x600:
        result = 5;
        break;
    }
    return result;
}

/* mkdraft:BattleSetup_BuildTeamEntryArgs begin */


/* Fills the team-entry block's header (slot map, rule block, registered-team group from BattleSetup_GetTeamGroupForMode, session block pointer, round flag, mode code, room)
 * and returns it as the team entry screen's argument, or NULL without a session or block. */
u8 * BattleSetup_BuildTeamEntryArgs(void) {
    unk_D_8009DF70 *state;
    unk_D_8009DF70_24 *record = NULL;
    state = (unk_D_8009DF70 *)D_8009DF70;
    if (state != NULL) {
        if (state->unk_24 != NULL) {
            u16 mode = state->mode & 0xFF00;
            record = state->unk_24;
            func_8006AFE4(state->unk_24->unk_900, state->unk_08);
            if (mode != 0x200) {
                s32 i;
                for (i = 0; i < 4; i++) {
                    if (record->unk_900[i] == -1) {
                        record->unk_900[i] = -2;
                    }
                }
            }
            if (((unk_D_8009DF70 *)D_8009DF70)->rulesIndex != 0xE) {
                record->unk_940 = BattleRules_GetPreset(((unk_D_8009DF70 *)D_8009DF70)->rulesIndex);
            } else {
                record->unk_940 = (s32)&((unk_D_8009DF70 *)D_8009DF70)->unk_3C;
            }
            record->unk_944 = BattleSetup_GetTeamGroupForMode(((unk_D_8009DF70 *)D_8009DF70)->mode, ((unk_D_8009DF70 *)D_8009DF70)->rulesIndex);
            record->unk_948 = (s32)((unk_D_8009DF70 *)D_8009DF70)->unk_20;
            record->unk_94C = (((unk_D_8009DF70 *)D_8009DF70)->flags & 1) != 0;
            record->unk_950 = ((unk_D_8009DF70 *)D_8009DF70)->mode;
            record->unk_952 = ((unk_D_8009DF70 *)D_8009DF70)->unk_02;
        }
    }
    return (u8 *)record;
}
/* mkdraft:BattleSetup_BuildTeamEntryArgs end */

/* Clears the 0x490-byte buffer arg0 as two 0x1DC-byte entries whose names (offsets 0x00 and 0x0D) start with the 0x50
 * terminator. Called by BattleSetup_BuildOrderSelectArgs. */
void func_8006BA74(u8 *arg0) {
    s32 i;
    u8 *ptr;
    if (arg0 != NULL) {
        _bzero(arg0, US_JP(0x490, 0x480));
        ptr = arg0;
        i = 0;
        do {
            i++;
            ptr += US_JP(0x1DC, 0x1D4);
            ptr[-US_JP(0x1DC, 0x1D4)] = 0x50;
            ptr[-US_JP(0x1CF, 0x1CC)] = 0x50;
        } while (i != 2);
    }
}

/* Fills the order-select block (D_8009DF70->unk_28) with each side's six Pokemon, the rule block, slot map, trainer records and mode, and returns it as the battle order select screen's argument. */
void *BattleSetup_BuildOrderSelectArgs(void) {
    s32 i;
    u16 mode;
    s32 copy_index;
    unk_D_8009DF70_28 *result = NULL;
    s32 j;
    s32 slot;
    if ((unk_D_8009DF70 *)D_8009DF70 != NULL) {
        if (((unk_D_8009DF70 *)D_8009DF70)->unk_28 != NULL) {
            result = ((unk_D_8009DF70 *)D_8009DF70)->unk_28;
            for (i = 0; i < 4; i++) {
                for (j = 0; j < 6; j++) {
                    result->unk_000[i][j] =
                        ((unk_D_8009DF70 *)D_8009DF70)->unk_2C->unk_90[i][j];
                }
            }
            result->unk_840 = (s32)((unk_D_8009DF70 *)D_8009DF70)->unk_1C;
            if (((unk_D_8009DF70 *)D_8009DF70)->rulesIndex != 14) {
                result->unk_844 = BattleRules_GetPreset(((unk_D_8009DF70 *)D_8009DF70)->rulesIndex);
            } else {
                result->unk_844 = (s32)&((unk_D_8009DF70 *)D_8009DF70)->unk_3C;
            }
            result->unk_848 = ((unk_D_8009DF70 *)D_8009DF70)->unk_0C;
            for (i = 0; i < 4; i++) {
                result->unk_84C[i] = ((unk_D_8009DF70 *)D_8009DF70)->unk_08[i];
            }
            for (i = 0; i != 4; i++) {
                _bzero(&result->unk_850[i], 12);
                result->unk_894[i] = 0;
            }
            for (copy_index = 0; copy_index != 2; copy_index++) {
                if (((unk_D_8009DF70 *)D_8009DF70)->unk_0C != 0) slot = copy_index * 2;
                else slot = copy_index;
                _bcopy(&((unk_D_8009DF70 *)D_8009DF70)->unk_2C->unk_8D0[copy_index],
                       &result->unk_850[slot], 12);
                result->unk_894[slot] =
                    ((unk_D_8009DF70 *)D_8009DF70)->unk_24->unk_934[slot];
            }
            if (((unk_D_8009DF70 *)D_8009DF70)->unk_0C == 0) {
                for (i = 0; i != 2; i++) {
                    result->unk_880[i][0] = ((unk_D_8009DF70 *)D_8009DF70)->unk_2C->unk_080[i][0];
                    result->unk_880[i][1] = ((unk_D_8009DF70 *)D_8009DF70)->unk_2C->unk_080[i][1];
                }
            }
            result->unk_888 = ((((unk_D_8009DF70 *)D_8009DF70)->mode & 0xFF00) == 0x400) ? 1 : 0;
            result->unk_890 = (((unk_D_8009DF70 *)D_8009DF70)->unk_1A == 2) ? 1 : 0;
            result->unk_88C = (s32)((unk_D_8009DF70 *)D_8009DF70)->unk_20;
            if (((((unk_D_8009DF70 *)D_8009DF70)->mode & 0xFF00) == 0x700) && (((unk_D_8009DF70 *)D_8009DF70)->unk_1B == 2)) {
                func_80073394(((unk_D_8009DF70 *)D_8009DF70)->unk_1C, ((unk_D_8009DF70 *)D_8009DF70)->unk_20, 1, 1);
            }
            switch (((unk_D_8009DF70 *)D_8009DF70)->unk_1A) {
            case 0:
            case 1:
                func_8006BA74(((unk_D_8009DF70 *)D_8009DF70)->unk_20);
                mode = ((unk_D_8009DF70 *)D_8009DF70)->mode;
                break;
            default:
                mode = ((unk_D_8009DF70 *)D_8009DF70)->mode;
                break;
            }
            result->unk_89C = mode;
            result->unk_89E = ((unk_D_8009DF70 *)D_8009DF70)->unk_02;
        }
    }
    return result;
}
/* Fills the battle-prep block (D_8009DF70->unk_2C) with the slot map, trainer set, mode code, room, flags, battle index and the sides' Pokemon, and returns it;
 * arg0 0 is before the battle (clears the 0x9DC-byte battle argument), 1 after it (copies results from the battle argument). */
void *BattleSetup_BuildPrepArgs(s32 arg0) {
    s32 k;
    s32 pad[3];
    s32 freeSlot;
    s8 slots[4];
    u8 *out;
    u8 *src;
    u8 *s3;
    s32 i;
    s32 j;
    s32 v;
    s32 sel;
    out = NULL;
    if (((u8 *)(u32)D_8009DF70) != NULL) {
        if (*(u8 **)(((u8 *)(u32)D_8009DF70) + 0x2C) != NULL) {
            s3 = *(u8 **)(((u8 *)(u32)D_8009DF70) + 0x1C);
            out = *(u8 **)(((u8 *)(u32)D_8009DF70) + 0x2C);
            func_8006AFE4(slots, (s8 *)((u8 *)(u32)D_8009DF70 + 8));
            freeSlot = func_8006B07C(slots);
            if (arg0 == 0) {
                _bzero(s3, US_JP(0x9DC, 0x97C));
            }
            for (i = 0; i < 4; i++) {
                out[i] = *(s8 *)((u8 *)(u32)D_8009DF70 + 8 + i);
            }
            *(s16 *)(out + 4) = *(s16 *)((u8 *)(u32)D_8009DF70 + 0x10);
            out[6] = *(s32 *)((u8 *)(u32)D_8009DF70 + 0xC);
            out[7] = 0;
            if (arg0 != 0 && s3 != NULL) {
                out[7] = s3[US_JP(0x9C6, 0x966)];
            }
            *(u16 *)(out + 8) = *(u16 *)(u8 *)(u32)D_8009DF70;
            *(s16 *)(out + 0xA) = *(s16 *)((u8 *)(u32)D_8009DF70 + 2);
            *(s16 *)(out + 0xC) = -1;
            switch (*(u16 *)(u8 *)(u32)D_8009DF70 & 0xFF00) {
            case 0x200:
            case 0x500:
                if (func_80064CC4() == 0) {
                    *(s16 *)(out + 0xC) = func_80064CDC();
                } else {
                    *(s16 *)(out + 0xC) = -1;
                }
                break;
            case 0x700:
                if (*((u8 *)(u32)D_8009DF70 + 0x1B) == 3) {
                    if (func_80064CC4() == 0) {
                        *(s16 *)(out + 0xC) = func_80064CDC();
                    } else {
                        *(s16 *)(out + 0xC) = -1;
                    }
                }
                break;
            }
            out[0xE] = BattleSetup_TestFlags(2);
            out[0xF] = (*(u16 *)((u8 *)(u32)D_8009DF70 + 4) & 1) != 0;
            for (i = 0; i < 12; i++) {
                if (arg0 != 0) {
                    out[0x10 + i] = (s3 + i)[US_JP(0x9C8, 0x968)];
                } else {
                    out[0x10 + i] = 0;
                }
            }
            for (i = 0; i < 4; i++) {
                _bzero(out + 0x1C + i * 0x16, 0x16);
                *(s8 *)(out + 0x74 + i) = -1;
                *(s8 *)(out + 0x78 + i) = -1;
            }
            out[0x7C] = *((u8 *)(u32)D_8009DF70 + 0x1B);
            out[0x7D] = (*(u16 *)((u8 *)(u32)D_8009DF70 + 4) & 4) != 0;
            out[0x7E] = 0;
            for (i = 0; i < 4; i++) {
                sel = *(s8 *)((u8 *)(u32)D_8009DF70 + 8 + i);
                if (sel == -1) {
                    sel = freeSlot;
                }
                if (sel >= 0) {
                    if ((*(u8 **)((u8 *)(u32)D_8009DF70 + 0x24))[US_JP(0x955, 0x8F5)] & (1 << sel)) {
                        out[0x7E] |= 1 << i;
                    }
                }
            }
            *(s16 *)(out + 0x88) = *(s16 *)((u8 *)(u32)D_8009DF70 + 0x12);
            if (arg0 != 0) {
                *(s16 *)(out + 0x8A) = *(s16 *)((u8 *)(u32)D_8009DF70 + 0x16);
            }
            *(s16 *)(out + 0x8C) = *(s16 *)((u8 *)(u32)D_8009DF70 + 0x18);
            if (arg0 != 0 && s3 != NULL) {
                if (*(s32 *)((u8 *)(u32)D_8009DF70 + 0xC) != 0) {
                    src = s3;
                    for (k = 0; k != 4; k += 2) {
                        for (j = 0; j < 12; j++) {
                            if (j < src[8]) {
                                sel = k; sel += j / 6;
                                ((S210b *)(out + 0x90))[sel].e[j % 6] = ((Struct58b *)(src + 0x18))[j];
                            } else {
                                sel = k; sel += j / 6;
                                _bzero(&((S210b *)(out + 0x90))[sel].e[j % 6], US_JP(0x58, 0x54));
                            }
                        }
                        src += US_JP(0x4E0, 0x4B0);
                    }
                } else {
                    for (i = 0; i < 2; i++) {
                        for (j = 0; j < 6; j++) {
                            if (j < (s3 + i * US_JP(0x4E0, 0x4B0))[8]) {
                                ((S210b *)(out + 0x90))[i].e[j] = ((Struct58b *)(s3 + i * US_JP(0x4E0, 0x4B0) + 0x18))[j];
                            } else {
                                _bzero(&((S210b *)(out + 0x90))[i].e[j], US_JP(0x58, 0x54));
                            }
                        }
                    }
                }
            } else {
                for (i = 0; i < 4U; i++) { v = *(s8 *)(*(u8 **)&D_8009DF70 + 8 + i); if (v == -1) { v = freeSlot; } for (j = 0; j < 6; j++) { if (v >= 0) { ((S210b *)(out + 0x90))[i].e[j] = *(Struct58b *)&((S60b (*)[6])*(u8 **)((u8 *)(u32)D_8009DF70 + 0x24))[v][j]; } else { _bzero(&((S210b *)(out + 0x90))[i].e[j], US_JP(0x58, 0x54)); } } } } for (j = 0; j < 0x30; j += 0xC) { _bcopy(*(u8 **)((u8 *)(u32)D_8009DF70 + 0x24) + j + US_JP(0x904, 0x8A4), out + US_JP(0x8D0, 0x870) + j, 0xC); } for (j = 0, i = 0; i < 2; i++) { *(u16 *)(out + US_JP(0x900, 0x8A0) + i * 2) = 0; } } }
    return out;
}

extern void *BattleSetup_BuildPrepArgs(s32); void *func_8006C58C(void) { return BattleSetup_BuildPrepArgs(0); }

extern void _bcopy(void *, void *, s32);
/* Copies 0x16 bytes from arg1 into battle-prep slot arg0 (0-3) at D_8009DF70->unk_2C +0x1C and stores arg2 and arg3 in that slot's bytes at +0x74 and +0x78
 * (fields BattleSetup_BuildPrepArgs clears to 0, -1 and -1). No caller found in code or data; what the fields mean is not established.
 * pj64: never hit in a Poke Cup battle, minigames or the Lab PC. */
void func_8006C5AC(s32 arg0, void *arg1, s32 arg2, s32 arg3)
{
  unk_D_8009DF70_2C *base;
  u8 *temp;
  if (D_8009DF70 != 0)
  {
    base = ((unk_D_8009DF70 *)D_8009DF70)->unk_2C;
    temp = ((u8 *) base) + arg0;
    if (((base != NULL) && (arg0 >= 0)) && (arg0 < 4))
    {
      _bcopy(arg1, ((unk_D_8009DF70 *)D_8009DF70)->unk_2C->unk_01C[arg0], 0x16);
      temp = ((u8 *) base) + arg0;
      if (1)
      {
        ((unk_D_8009DF70_2C *) temp)->unk_074[0] = arg2;
      }
      ((unk_D_8009DF70_2C *) temp)->unk_078[0] = arg3;
    }
  }
}

extern void *BattleSetup_BuildPrepArgs(s32); void *func_8006C644(void) { return BattleSetup_BuildPrepArgs(1); }

/* Completes the battle argument (D_8009DF70->unk_1C: battle type from offset 0x1A, rule block, pointer into the session block) and returns it; the drivers call the battle fragment with it. */
void *BattleSetup_BuildBattleArgs(void) {
    unk_D_8009DF70_1C *result = NULL; volatile s32 *globalp = &D_8009DF70;
    u8 *linked; unk_D_8009DF70 *state; s16 kind;
    state = (unk_D_8009DF70 *)*globalp;
    if (state != NULL) {
        result = state->unk_1C;
        result->unk_9C2 = state->unk_1A;
        state = (unk_D_8009DF70 *)*globalp; linked = state->unk_20;
        if (linked != NULL) { result->unk_9D8 = (s32)(linked + US_JP(0x3B8, 0x3A8)); state = (unk_D_8009DF70 *)*globalp; }
        kind = state->rulesIndex;
        if (kind != 0xE) result->unk_9D4 = BattleRules_GetPreset(kind);
        else result->unk_9D4 = (s32)&state->unk_3C;
        if (result->unk_9C2 == 2) { func_80073208(result, (s32)((unk_D_8009DF70 *)*globalp)->unk_20); }
    }
    return result;
}

/* mkdraft:BattleSetup_CreateDemoSceneArgs begin */


/* Allocates the argument block for the demo scenes fragment (fragment 67) from
 * the battle setup context: its mode, flags and the player's six Pokemon.
 * pj64 (Dec 20 hunt on a382167): hit during the Poke Cup victory trophy parade demo, called from Game_State08_Stadium+0x510. */
void *BattleSetup_CreateDemoSceneArgs(void) {
    unk_8006C714_result *result;
    s32 i;

    result = (unk_8006C714_result *)main_pool_alloc(US_JP(0x218, 0x200), 0);
    if (result != NULL) {
        _bzero(result, US_JP(0x218, 0x200));
        if (D_8009DF70 != 0) {
            ((unk_D_8009DF70 *)D_8009DF70)->unk_38 = result;
            result->unk_00 = ((unk_D_8009DF70 *)D_8009DF70)->mode;
            result->unk_02 = ((unk_D_8009DF70 *)D_8009DF70)->unk_02;
            result->unk_04 = ((unk_D_8009DF70 *)D_8009DF70)->unk_14;
            if ((((unk_D_8009DF70 *)D_8009DF70)->flags & 1) != 0) {
                result->unk_06 = 1;
            } else {
                result->unk_06 = 0;
            }
            for (i = 0; i < 6; i++) {
                result->unk_08[i] = ((unk_D_8009DF70 *)D_8009DF70)->unk_24->unk_000[0][i].unk_00;
            }
        } else {
            result->unk_00 = 3;
            result->unk_02 = 4;
            result->unk_04 = 8;
            for (i = 0; i < 6; i++) {
                *(u8 *)&result->unk_08[i] = i + 25;
            }
        }
    }
    return result;
}
/* mkdraft:BattleSetup_CreateDemoSceneArgs end */

extern void main_pool_try_free(void);
/* Frees the block from BattleSetup_CreateDemoSceneArgs and clears the
 * context's pointer to it.
 * pj64 (Dec 20 hunt on a382167): hit exiting the Poke Cup victory trophy parade demo, called from Game_State08_Stadium+0x554. */
void BattleSetup_FreeDemoSceneArgs(void) { main_pool_try_free(); if (D_8009DF70 != 0) ((unk_D_8009DF70 *)D_8009DF70)->unk_38 = NULL; }

/* Allocates and zeroes a 0x440-byte block (two 0x220-byte side records) from the main pool; NULL if allocation fails. The Event Battle state (//@src/68F90.c) gives it to the
 * Event Battle fragment to fill and then passes it to BattleSetup_LoadTeamEntrySides. */
void *BattleSetup_AllocEventBattleSides(void) { void *result = main_pool_alloc(US_JP(0x440, 0x410), 0); if (result != NULL) _bzero(result, US_JP(0x440, 0x410)); return result; }

extern void main_pool_try_free(void); void func_8006CA34(void) { main_pool_try_free(); }

/* Allocates the 4-byte argument for the Cup select fragment (fragment 19). */
SmallCA54 *BattleSetup_CreateCupSelectArgs(s32 arg0) {
    SmallCA54 *result = main_pool_alloc(4, 0);
    if (result != NULL) {
        _bzero(result, 4);
        if (D_8009DF70 != 0) {
            result->flag = ((((unk_D_8009DF70 *)D_8009DF70)->flags & 1) != 0);
            result->value = arg0;
        }
    }
    return result;
}

extern void main_pool_try_free(void); void func_8006CAC0(void) { main_pool_try_free(); }

/* Allocates the 0x10-byte argument for the Gym Leader Castle fragment
 * (fragment 21). */
InitCAE0 *BattleSetup_CreateGymLeaderCastleArgs(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u16 arg5) {
    InitCAE0 *result = main_pool_alloc(0x10, 0);
    if (result != NULL) {
        _bzero(result, 0x10);
        if (D_8009DF70 != 0) {
            result->flag = ((((unk_D_8009DF70 *)D_8009DF70)->flags & 1) != 0);
            result->value4 = (s16)arg4;
            result->value5 = (u16)arg5;
            result->value0 = (s16)arg0;
            result->value1 = (s16)arg1;
            result->value2 = (s16)arg2;
            result->value3 = (s16)arg3;
        }
    }
    return result;
}

extern void main_pool_try_free(void); void func_8006CB80(void) { main_pool_try_free(); }

/* Returns 1 when battle count arg1 equals battle index arg0 + 1, i.e. arg0 is the last battle of the room.
 * BattleSetup_IsFinalBattle applies it to the setup's own index (0x12) and count (0x16); the battle prep calls it
 * with the copies at +0x88/+0x8A of its state (func_826036DC, func_826037BC and func_826101B4,
 * //@src/fragments/battle_prep/fragment20_128B10.c). */
s32 BattleSetup_IsLastBattleIndex(s32 a,s32 b){s32 result=0; s32 next=a+1; if(b==next)result=1; return result;}

/* Returns the Gym Leader Castle region of room arg0: 0 for the Johto stops 5-13 (eight gyms and Team Rocket), 1 for the Elite Four and Champion (14-15),
 * 2 for the Kanto gyms and Red (16-24), else -1. */
s32 BattleSetup_GetCastleRegion(s32 arg0) {
    s32 var_v1;

    var_v1 = -1;
    switch (arg0) {
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
            var_v1 = 0;
            break;
        case 14:
        case 15:
            var_v1 = 1;
            break;
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
        case 22:
        case 23:
        case 24:
            var_v1 = 2;
            break;
    }

    return var_v1;
}

extern s16 D_8009DF74; void func_8006CBFC(void) { D_8009DF74 = 1; }

extern s16 D_8009DF74; void func_8006CC0C(void) { D_8009DF74 = 0; }

extern void _bcopy(void *, void *, s32);
extern void Save_CommitTypedRecord(s32, s32);

/* Writes the suspend data (save record 0x15, Save_WriteSuspendData): mode, round and the player's entered
 * Pokemon. `arg0` counts the current battle as won. Called from the battle-prep Suspend prompt; read back
 * by BattleSetup_RestoreSuspendData. */
s32 BattleSetup_SaveSuspendData(s32 arg0, s32 arg1) {
    s32 result;
    u8 pad[8];
    PacketCC18B packet;
    unk_D_8009DF70_58 *buffer;
    s32 count;
    s32 i;
    unk_D_8009DF70_60 *src;
    result = 0;
    if (D_8009DF70 != 0) {
        buffer = Util_Malloc(US_JP(0x210, 0x1F8));
        result = 1;
        packet.value0 = ((unk_D_8009DF70 *)D_8009DF70)->mode;
        packet.value2 = ((unk_D_8009DF70 *)D_8009DF70)->unk_02;
        packet.flag4 = ((((unk_D_8009DF70 *)D_8009DF70)->flags & 1) != 0);
        if (arg0 != 0) packet.value5 = ((unk_D_8009DF70 *)D_8009DF70)->unk_12 + 1;
        else packet.value5 = ((unk_D_8009DF70 *)D_8009DF70)->unk_12;
        packet.value6 = arg1;
        packet.value7 = ((unk_D_8009DF70 *)D_8009DF70)->unk_16;
        packet.value8 = ((unk_D_8009DF70 *)D_8009DF70)->unk_24->unk_934[0];
        _bcopy(&((unk_D_8009DF70 *)D_8009DF70)->unk_24->unk_904[0], packet.copyA, 0xC);
        count = 0;
        i = 0;
        packet.tail16 = ((unk_D_8009DF70 *)D_8009DF70)->unk_24->unk_955;
        do {
            src = &((unk_D_8009DF70 *)D_8009DF70)->unk_24->unk_000[0][i];
            i++;
            if (*(u8 *)src != 0) {
                buffer[count] = src->unk_00;
                count++;
            }
        } while (i != 6);
        Save_WriteSuspendData(&packet, buffer, count);
        Save_CommitTypedRecord(0x15, 0);
        Util_Free(buffer);
    }
    return result;
}

/* Restores a suspended cup or castle run into the battle setup: mode code, room, round flag, trainer index, offset 0x18,
 * the player's battle values and six Pokemon from arg1. Inverse of BattleSetup_SaveSuspendData. Called by the cup and castle drivers
 * (//@src/674D0.c, //@src/67F00.c). */
s32 BattleSetup_RestoreSuspendData(u8 *arg0, u8 *arg1) {
    s32 result = 0;
    s32 i;
    unk_D_8009DF70_58 *src;
    unk_D_8009DF70_60 *dst;
    PacketCC18B *pkt = (PacketCC18B *)arg0;
    if (D_8009DF70 != 0) {
        result = 1;
        BattleSetup_SetModeCode(pkt->value0);
        BattleSetup_SetRoom(pkt->value2);
        if (pkt->flag4 != 0) func_8006A2F8(1); else func_8006A328(1);
        BattleSetup_SetBattleIndex(pkt->value5);
        func_8006B7D8(pkt->value6);
        ((unk_D_8009DF70 *)D_8009DF70)->unk_24->unk_934[0] = pkt->value8;
        _bcopy(pkt->copyA, &((unk_D_8009DF70 *)D_8009DF70)->unk_24->unk_904[0], 0xC);
        ((unk_D_8009DF70 *)D_8009DF70)->unk_24->unk_955 = pkt->tail16;
        src = (unk_D_8009DF70_58 *)arg1;
        for (i = 0; i != 6; i++) {
            dst = &((unk_D_8009DF70 *)D_8009DF70)->unk_24->unk_000[0][i];
            _bzero(dst, US_JP(0x60, 0x5C));
            dst->unk_00 = *src;
            src++;
        }
    }
    return result;
}

/* Returns the text archive 0x12 entry naming mode code arg0: Little Cup (0x55), Poke Cup (0x53), Challenge Cup (0x54), Prime Cup (0x56) for cups 0-3, Gym Leader Castle (0x5E) for 0x300, else -1.
 * The suspend data display (//@src/fragments/area_select/fragment17_11B210.c) prints it. */
s32 BattleSetup_GetModeNameTextId(u16 arg0) {
 u16 high; s32 value; s32 low; s32 result; u16 *home=&arg0;
 high=arg0;
 value=high;
 result=-1;
 high&=0xFF00;
 switch(high){
 case 0:
  low=(u16)value; low&=0xFF;
  switch(low){case 0:result=0x55;break;case 1:result=0x53;break;case 2:result=0x54;break;case 3:result=0x56;break;}
  break;
 case 0x300:result=0x5E;break;
 }
 return result;
}

/* Returns the text archive 0x12 entry naming room arg0, or -1: the Poke/Great/Ultra/Master Ball divisions for 1-4, the Johto gym battles and TEAM ROCKET for 5-13,
 * ELITE FOUR BATTLE (14), Champion (15), the Kanto gym battles (16-23) and '???' for Red (24). The suspend data display prints it. */
s32 BattleSetup_GetRoomNameTextId(s16 arg0) {
    s32 id = -1;

    switch (arg0) {
        case 1: id = 90; break;
        case 2: id = 91; break;
        case 3: id = 92; break;
        case 4: id = 93; break;
        case 5: id = 57; break;
        case 6: id = 58; break;
        case 7: id = 59; break;
        case 8: id = 60; break;
        case 9: id = 61; break;
        case 10: id = 62; break;
        case 11: id = 63; break;
        case 12: id = 64; break;
        case 13: id = 65; break;
        case 14: id = 66; break;
        case 15: id = 79; break;
        case 16: id = 69; break;
        case 17: id = 72; break;
        case 18: id = 68; break;
        case 19: id = 70; break;
        case 20: id = 71; break;
        case 21: id = 67; break;
        case 22: id = 73; break;
        case 23: id = 74; break;
        case 24: id = 82; break;
    }
    return id;
}

/* mkdraft:BattleSetup_FormatSuspendLabel begin */
extern s32 func_8004C594(s32, s32);


/* Formats into arg0 (arg1 bytes) the label of the suspended battle from text archive 0x12: for cups 'Final Battle' / 'Semifinal Battle' / 'Battle #n';
 * in the Gym Leader Castle 'Lance' (room 15), 'Red' (24), 'Trainer #n' (Team Rocket stop 11), 'Elite Four #n' (14), else 'Leader' for the room's last battle and 'Trainer #n' before it.
 * arg4 is the battle index, arg5 the battle count. Called by the suspend data display (//@src/fragments/area_select/fragment17_11B210.c). */
void BattleSetup_FormatSuspendLabel(s8 *arg0, s32 arg1, u16 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a2;
    s32 temp_v0;
    s32 var_s0;

    // FAKE: never read -- temp_a2 is reassigned before its only use in case 0 --
    // but the extra web advances uopt's colour walk so arg5 takes $v0 at the
    // case-0 and default compares. diff score 70 without it.
    temp_a2 = arg5;

    temp_v0 = arg2 & 0xFF00;
    var_s0 = -1;
    *arg0 = 0;
    switch (temp_v0) {
    case 0x0:
        temp_a1 = arg4 + 1;
        if (arg5 == temp_a1) {
            var_s0 = 0x57;
        } else {
            temp_a2 = arg4 + 2;
            if (arg5 == temp_a2) {
                var_s0 = 0x58;
            } else {
                func_8004C594(1, arg4 + 1);
                var_s0 = 0x4B;
            }
        }
        break;
    case 0x300:
        switch (arg3) {
        case 15:
            var_s0 = 0x50;
            break;
        case 11:
            func_8004C594(1, arg4 + 1);
            var_s0 = 0x4B;
            break;
        case 14:
            func_8004C594(1, arg4 + 1);
            var_s0 = 0x4E;
            break;
        case 24:
            var_s0 = 0x51;
            break;
        default:
            temp_a1_2 = arg4 + 1;
            if (arg5 == temp_a1_2) {
                var_s0 = 0x4D;
            } else {
                func_8004C594(1, arg4 + 1);
                var_s0 = 0x4C;
            }
            break;
        }
        break;
    }
    if (var_s0 >= 0) {
        Text_FormatString(arg0, arg1, 0x12, var_s0);
    }
}
/* mkdraft:BattleSetup_FormatSuspendLabel end */
