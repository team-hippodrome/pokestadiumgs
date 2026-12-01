#ifndef _FRAGMENT5_H_
#define _FRAGMENT5_H_

#include "global.h"


typedef struct {
    s16 unk0;
    s16 unk2;
} WidgetTextureRef;

typedef struct {
    WidgetTextureRef refs[3];
} WidgetTextureRefList;

typedef struct {
    u8 pad00[0x1E];
    u8 active;
    u8 pad1F[0x19];
    void *resource0;
    void *resource1;
    u16 value;
    u8 width;
    u8 height;
    u8 flags;
} Frag5Resource;


/* Function prototypes */
void func_83200020(void);
void func_83200028(void *arg0, void *arg1, void *arg2);
void func_83200078(void *arg0, s32 arg1, s32 arg2, f32 arg3, s32 arg4);
void func_83200484(void *arg0, u8 *arg1, void *arg2);
void func_83200744(Frag5Resource *arg0, s32 arg1);
s32 func_832007D4(s32 arg0);
void func_832008F0(s32 arg0);
void func_83200A84(s32 arg0, s32 arg1);
s32 fragment5_main(s32 arg0, s32 arg1);


void func_8320092C(s32 arg0, s32 arg1);
void func_8320097C(s32 arg0, s32 arg1);

#endif // _FRAGMENT5_H_
