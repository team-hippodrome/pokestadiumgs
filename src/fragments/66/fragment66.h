#ifndef _FRAGMENT66_H_
#define _FRAGMENT66_H_

#include "global.h"

typedef struct F66DimensionPair { s32 width, height; } F66DimensionPair;

typedef struct F66OutputBounds {
    s32 left, right, top, bottom;
    F66DimensionPair dimensions;
} F66OutputBounds;

typedef struct F66ViewState {
    s32 value;
    s32 x;
    s32 y;
    s32 unused0C;
    s32 secondX;
    s32 secondY;
} F66ViewState;

typedef struct F66OwnedViewPrefix {
    F66ViewState state;
    s32 dimensions[2];
} F66OwnedViewPrefix;

typedef struct F66RecView {
    s32 state;
    s32 x;
    s32 adjusted;
    s32 old;
    s32 source;
} F66RecView;

typedef struct F66Timer {
    s32 unk0;
    void *owner;
    s32 time;
} F66Timer;

typedef struct F66TimerTable {
    F66Timer timers[100];
    s32 unk4B0;
    s32 unk4B4;
} F66TimerTable;

typedef struct F66Phase { s32 start, rise, hold, fall, w10, w14; } F66Phase;

/* Function prototypes */
s32 func_82E00020(s32 arg0, u8 *arg1);
s32 func_82E0048C(s32 phase, u8 *memory);
s32 func_82E00700(s32 kind, u8* event);
s32 func_82E007F0(s32 arg0, u8 *arg1);
s32 func_82E00868(s32 kind, void *data);
s32 func_82E017E0(s32 kind, u8* event);
s32 func_82E01898(s32 kind, u8* event);
s32 func_82E019B0(s32 arg0, u8 *arg1);
s32 func_82E01CE8(s32 kind, u8 *event);
s32 func_82E02378(s32 arg0, u8 *arg1);
s32 func_82E0248C(s32 arg0, u8 *arg1);
void func_82E02508(void);
void func_82E028D0(void);
s32 func_82E0292C(s32 arg0, s16 *arg1);
void func_82E02A9C(void);
void func_82E02EB0_padding(void);
void func_82E02EB0_padding2(void);
void func_82E02EB0_padding3(void);
void func_82E030B0(void);
void func_82E0393C(void);
void func_82E04734(void);
s32 func_82E04AE4(s32 arg0, s32 arg1);
s32 func_82E04E60(s32 arg0, s32 arg1);


s32 func_82E00E5C(s32 kind, u8 *event);
void func_82E02658(void);
void Font_EndTexturedTextRendering_fragment66(void);
void func_82E02AA4(s32 arg0);
void func_82E02CA4(s32 arg0);
void func_82E02CCC(s32 arg0, s32 arg1, s32 arg2);
void func_82E02EB0(s32 arg0, s32 arg1, s32 arg2);
void func_82E02F00(s32 x, s32 y, u8 opacity);
void func_82E04040(s32 scene);
void func_82E0424C(s32 arg0);
void func_82E047C4(s32 arg0);
void func_82E04B28(s32 arg0);


extern s32 D_82E05650;
extern F66RecView D_82E05968[100];
extern F66ViewState D_82E06138;

#endif // _FRAGMENT66_H_
