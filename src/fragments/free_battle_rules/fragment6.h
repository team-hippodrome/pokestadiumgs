#ifndef _FRAGMENT6_H_
#define _FRAGMENT6_H_

#include "global.h"


typedef struct Copy831005F0 { s32 words[17]; } Copy831005F0;

typedef struct Copy8310065C { u32 words[17]; } Copy8310065C;

typedef struct S9_8310065C { u8 x[9]; } S9_8310065C;

typedef struct Hdr8310065C {
    u8 pad0[0xC];
    u8 f0C;
    u8 pad1[0x54 - 0xD];
    u8 f54;
    s8 f55;
    s8 f56;
    s8 f57;
    u8 b2:5;
    u8 b1:2;
    u8 b0:1;
    u8 c7:1;
    u8 c0:7;
} Hdr8310065C;

typedef struct {
    s16 archive, entry, x, y;
    u8 settings[8];
    s32 blend;
    void *styles[3];
} Fragment6TextRecord;

typedef struct { Fragment6TextRecord records[3]; } Fragment6TextList;

typedef struct {
    u8 unk_00[63];
    u8 selected;
    u8 unk_40[140];
    char entries[8][68];
    u8 count;
} Fragment6SavedEntryListPrefix;

typedef struct {
    u8 bytes[9];
} Fragment6SelectionConfiguration;


/* Function prototypes */
s32 func_83100020(void);
void func_831000FC(void *arg0);
void func_831001A8(u8 *arg0);
void func_83100584(void *arg0);
void func_831005F0(void *arg0, void *arg1);
void func_83100A98(void *arg0, u8 *arg1, void *arg2);
s32 func_83100AE8(void *arg0, u8 *arg1);
void func_83100B2C(void *arg0, u8 *arg1, void *arg2);
s32 func_83100B8C(void *arg0, u8 *arg1);
void func_83100BF8(void *arg0, u8 *arg1, void *arg2);
s32 func_83100CA4(void *arg0, u8 *arg1);
void func_83100D10(void *arg0, u8 *arg1, void *arg2);
s32 Fragment6_HandleAvailableListScroll(void *definition, u8 *state);
s32 func_83100ED4(void *arg0, u8 *arg1);
s32 func_83100FA4(void *arg0, u8 *arg1);
void func_8310103C(void *arg0, s32 arg1);
void func_83101090(void *arg0, s32 arg1);
void func_83101104(void *arg0, s32 arg1);
void func_831011A0(void *arg0, s32 arg1);
void Fragment6_DrawSelectionControls(void *definition, u8 *state, u8 *origin);
void Fragment6_DrawAvailableEntryList(void *definition, u8 *state, s16 *origin);
void func_83101714(void *arg0, s32 arg1);
s32 func_83101764(void *arg0, u8 *arg1);
void Fragment6_DrawSavedEntryList(void *definition, u8 *state, s16 *origin);
void func_83101B04(void *arg0, u8 *arg1, void *arg2);
void func_83101B60(void *arg0, s32 arg1);
void func_83101BD4(void *arg0, s32 arg1);
void func_83101C24(void *arg0, u8 *arg1, void *arg2);
void func_83101D74(void *arg0);
void func_83101EB0(void);
void func_831021E8(s32 arg0, s32 arg1);
s32 fragment6_main(s32 arg0, s32 arg1);


void func_8310065C(void *arg0, s32 arg1);
void func_83100E98(u8 *arg0, s32 arg1);
void Fragment6_InitializeSelectionState(void *arg0, void *memory, s32 setup_address);
void func_83101FFC(s32 arg0);
void func_83102080(s32 arg0, s32 arg1);
void func_831020D0(s32 arg0, s32 arg1);

#endif // _FRAGMENT6_H_
