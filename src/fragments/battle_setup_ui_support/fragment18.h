#ifndef _FRAGMENT18_H_
#define _FRAGMENT18_H_

#include "global.h"

typedef struct unk_D_81700DB0 {
    s16 unk_00, unk_02, unk_04, font;
    const char *text;
    u16 flags;
    s16 unk_0E, unk_10, width, width_with_margin, unk_16, unk_18, unk_1A, unk_1C;
    u8 unk_1E[6];
} unk_D_81700DB0;


/* Function prototypes */
void fragment18_main(u8 *arg0);
s32 func_817000A4(void);
void func_81700190(void *arg0);
s32 func_8170031C(u8 *arg0);
s32 func_81700AF4(s32 arg0, void *arg1);
s32 func_81700B2C(s32 arg0);
s32 func_81700B58(s32 arg0);
s32 func_81700B8C(s32 arg0, const char *arg1);
s32 func_81700C0C(s32 arg0);
s32 func_81700C70(s32 arg0);
s32 func_81700CDC(s32 arg0);
s32 func_81700D44(s32 arg0);


s32 func_8170024C(void);
s32 func_81700908(void);
s32 func_81700974(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u8 *arg5, u8 *arg6, s32 arg7);

#endif // _FRAGMENT18_H_
