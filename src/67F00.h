#ifndef _67F00_H_
#define _67F00_H_

#include "global.h"

#ifdef VERSION_US

typedef struct unk_func_80067300 {
    s16 unk_00;
    s16 unk_02;
    s16 unk_04;
} unk_func_80067300;

typedef struct { s32 words[24]; } Func80067454Copy;

typedef struct Func800675A0Record {
    s32 words[24];
} Func800675A0Record;

typedef struct Func800675A0Source {
    Func800675A0Record records[6];
    u8 pad240[4];
    s8 index;
    s8 value245;
    u8 value246;
} Func800675A0Source;

typedef struct Func800675A0Dest {
    u16 value0;
    s16 value2;
    Func800675A0Record record;
} Func800675A0Dest;

typedef struct SceneConfig67B8C {
    s32 words[4];
} SceneConfig67B8C;

typedef struct SceneContext67B8C {
    u8 unk_00[0x24];
    u8 *unk_24;
    u8 unk_28[4];
    void *unk_2C;
} SceneContext67B8C;

typedef struct UnkCAE0 {
    u8 unk_00[8];
    s16 unk_08;
    s16 unk_0A;
    s16 unk_0C;
    s16 unk_0E;
} UnkCAE0;

#endif


/* Function prototypes */
#ifdef VERSION_US
s32 func_80067300(u8 *arg0);
void func_800675A0(Func800675A0Dest *arg0, Func800675A0Source *arg1);
void func_800675F8(void *arg0);
s32 func_800678CC(s32 arg0);
void func_80067AE0(s32 arg0, s32 *arg1, s32 *arg2);
s32 func_80067B48(s32 arg0);
void func_80067B8C(void);
#endif

#endif // _67F00_H_
