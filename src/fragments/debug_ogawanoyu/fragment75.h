#ifndef _FRAGMENT75_H_
#define _FRAGMENT75_H_

#include "global.h"

#ifdef VERSION_US

typedef struct { s16 x, y, z; } V3s;

typedef struct { s32 w; } F75Arg4;

#endif


/* Function prototypes */
#ifdef VERSION_US
void func_8FA00380(void);
s32 func_8FA004CC(s32 arg0, void *arg1);
s32 func_8FA00534(s32 arg0, void *arg1);
void func_8FA00694_padding(void);
void func_8FA0069C(void);
#endif
void func_8FA0071C(void);
#ifdef VERSION_US
void func_8FA00724(void);
#endif
void func_8FA00AC0(void);
#ifdef VERSION_US
void func_8FA00AC8(void);
void func_8FA00E2C(void);
s32 func_8FA0125C(void);
void func_8FA017B0(void);
void func_8FA017B8(void);
s32 fragment75_main(s32 arg0, s32 arg1);
#endif

#endif // _FRAGMENT75_H_
