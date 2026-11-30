#ifndef _6DEC0_H_
#define _6DEC0_H_

#include "global.h"

#ifdef VERSION_US

typedef struct {
    s32 state;
    u8 pad[3];
    u8 controller;
} LocalState;

#endif


/* Function prototypes */
#ifdef VERSION_US
s32 func_8006D424(void);
void func_8006D440(void);
void Game_State19_Run(void);
#endif

#endif // _6DEC0_H_
