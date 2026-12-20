#ifndef _65820_H_
#define _65820_H_

#include "global.h"


typedef s32 (*S1_FragmentEntry)(s32, s32);


/* Function prototypes */
s32 GbSave_GetActivePort(void);
s32 GbSave_SetActivePort(s32 value);
void func_80064CB8(s32 arg0);
s16 func_80064CC4(void);
void func_80064CD0(s32 arg0);
s16 func_80064CDC(void);
void Game_ReadInputs(void);
void Game_ShutdownAndLoadFragment(s32 arg0, s32 arg1);
void func_80064DF4(void);
s32 Game_SetState(s32 value);
s32 Game_GetState(void);
s32 Game_GetPreviousState(void);
void Game_State11_Options(void);
void Game_ThreadInit(void);
void Game_InitSavesOnce(void);
void Game_Thread(s32 arg0);
void func_80065210(s32 arg0);


s32 Game_CheckRomSignature(s32 arg0);

#endif // _65820_H_
