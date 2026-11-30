#ifndef _65820_H_
#define _65820_H_

#include "global.h"

#ifdef VERSION_US

typedef s32 (*S1_FragmentEntry)(s32, s32);

#endif


/* Function prototypes */
#ifdef VERSION_US
s32 func_80064C88(void);
s32 func_80064C94(s32 value);
void func_80064CB8(s32 arg0);
s16 func_80064CC4(void);
void func_80064CD0(s32 arg0);
s16 func_80064CDC(void);
void func_80064D28(void);
void Game_ShutdownAndLoadFragment(s32 arg0, s32 arg1);
#endif
void func_80064DF4(void);
#ifdef VERSION_US
s32 Game_SetState(s32 value);
s32 Game_GetState(void);
s32 func_80064E38(void);
void Game_State11_Options(void);
void Game_ThreadInit(void);
void func_80064F54(void);
void Game_Thread(s32 arg0);
void func_80065210(s32 arg0);
#endif

#endif // _65820_H_
