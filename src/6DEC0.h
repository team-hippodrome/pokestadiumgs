#ifndef _6DEC0_H_
#define _6DEC0_H_

#include "global.h"


typedef struct {
    s32 state;
    u8 pad[3];
    u8 controller;
} LocalState;


/* Function prototypes */
s32 func_8006D424(void);
void Game_State05_Run(void);
void Game_State19_Run(void);


void FrameCounter_Update(void);

#endif // _6DEC0_H_
