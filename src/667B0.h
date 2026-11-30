#ifndef _667B0_H_
#define _667B0_H_

#include "global.h"


typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ u16 unk_08;
    /* 0x0A */ u8 pad_0A[0x1E];
} Unk667B0; /* size = 0x28 */


/* Function prototypes */
void Game_State02_Run(void);

#endif // _667B0_H_
