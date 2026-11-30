#ifndef _66B50_H_
#define _66B50_H_

#include "global.h"

#ifdef VERSION_US

typedef struct {
    s16 unk0;
    s16 unk2;
    void *unk4;
} Struct_80065F50_sp30;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s32 unk4;
} Struct_80065F50_sp38;

typedef struct {
    s16 unk0;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    char unk5[11];
} Struct_80065F50_sp40;

#endif


/* Function prototypes */
#ifdef VERSION_US
void func_80065F50(void);
#endif

#endif // _66B50_H_
