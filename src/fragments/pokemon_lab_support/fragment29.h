#ifndef _FRAGMENT29_H_
#define _FRAGMENT29_H_

#include "global.h"

typedef struct { s16 tick, value, start, end; u8 delay, rise, hold, fall; } Fragment29Envelope;

typedef struct {
    u8 red;
    u8 green;
    u8 blue;
} Color_88000510;

typedef struct { u8 pad0[4]; s16 mode; u8 pad6[2]; s32 status; u8 padC[4]; u16 x; u16 alt; s16 out; } Fragment29Node;

typedef struct { u8 pad0[8]; u16 flags; } Fragment29Input;

typedef struct {
    s32 enabled;
    u8 *flags;
} F29TextMask;

typedef struct {
    u8 reserved[8];
    s16 x, y;
    u16 width, height;
    s32 anchor;
} F29Rect;

typedef struct {
    s16 x, y;
    s32 align;
    u8 **strings;
    u16 count, width;
    s32 font;
    s16 spacingX, spacingY, left, right, top, bottom;
    s32 constrain;
} F29TextLayout;

typedef struct {
    u8 **strings;
    u16 count;
    u8 unk_06[10];
} unk_func_880036CC_list;

typedef struct {
    s32 unk_00;
    unk_func_880036CC_list lists[2];
    s32 font;
    s16 spacingX, spacingY;
    u16 width, total_width;
} unk_func_880036CC;

typedef struct {
    s32 mode;
    void *data;
    s16 count, limit;
    void (*update)(void), (*tick)(void), (*done)(void);
} F29Callbacks;

/* Function prototypes */
s32 func_8800005C(void);
void func_880002F4(u8 *arg0, s16 arg1);
u8 * func_88000308(u8 *arg0, s16 arg1);
void func_88000488(s32 *arg0, s32 arg1);
Color_88000510 * func_88000510(Color_88000510 *dest, s8 arg0);
Color_88000510 * func_88000578(Color_88000510 *dest, u8 arg1);
void func_880006BC(u8 *arg0);
void func_880006E0(Color_88000510 *color);
s32 func_880007B0(u8 *arg0);
void func_88000808(u8 type, s16 x, s16 y, s32 arg3, s32 arg4);
void func_880008B0(s16 arg0, s16 arg1, s16 arg2);
void func_880009A8(s32 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6);
void func_88000A5C(s16 x, s16 y, u32 kind);
void func_88000C2C(u16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, u16 arg5, s16 arg6, s16 arg7, s16 arg8, s16 arg9);
u32 Credits_RandomRange(u32 arg0);
void func_88001144(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4);
u16 func_880014A4(s32 arg0, u16 arg1);
void func_88001900(void);
s16 func_8800191C(void *arg0);
void func_88001C24(void *arg0, u16 arg1, u8 arg2);
void func_88001C6C(void *arg0, u16 arg1, u8 arg2, s16 arg3, u8 arg4, s16 arg5, s16 arg6, s16 arg7, s16 arg8, s16 arg9, s32 arg10);
void func_88001D0C(void *arg0);
void func_88001EBC(void *arg0);
void func_8800225C(void* arg0, s16 arg1, s16 arg2);
void func_880022B4(void *arg0, s16 arg1, s32 arg2);
void func_880022F0(void);
s16 func_8800230C(Fragment29Node *node);
void func_8800254C(Fragment29Node *node);
void func_88002640(Fragment29Node *arg0);
void func_88002720(s16 *arg0, u16 arg1, s32 *arg2);
s32 func_88002A08(u8 **arg0, u16 arg1, s32 arg2, s16 arg3);
void func_88002EC0(s16 x, s16 y, u16 width, u16 height, u8 mode);
u8 func_880032C4(void);
u8 func_8800335C(void);
s32 func_88003430(u8 id);
void func_88003534(F29Rect *rect, F29TextLayout *text);
void func_880036CC(F29Rect *rect, u8 *data);
void func_88003858(F29Rect *rect, u8 *data);
void func_88003FBC(void *arg0);
void func_88004014(void);
void func_880040D4(void);
void func_88004990(u8 slot, u8 amount);
void PointerList_SwapRange(void** arg0, void** arg1, s32 arg2);
void func_88004EB0(void);
s32 func_88004EC0(void);
void func_88004FF0(s32 archive);
void func_88005048(void);
void func_8800528C(s32 mode);
void func_88005C7C(void);
s32 func_88005CC0(s32 mode, void *value);
void func_88005F08(void);


s32 fragment29_main(u8 arg0);
s32 func_88000770(u8 *arg0);
void func_88000EC0(s8 *arg0, s16 arg1, s32 arg2);
void func_88000FC4(s32 x, s32 y, s32 dx, s32 dy, s16 first, s16 second);
s32 func_88001234(s32 arg0, u16 arg1, s32 arg2);
void func_880024FC(Fragment29Node *node, s8 *selection, u8 count, u16 period, u16 step, u16 alternate, s16 enabled, s8 repeat, s32 sound);
void func_88002BA0(u8 arg0, u8 arg1, u8 arg2);
void func_88003480(s32 mode, u16 width, u16 height, s16 *x, s16 *y);
void func_88004180(void);
void func_880046EC(s32 payload, s32 mode, s16 x, s16 y, s32 a, s32 b, u8 r, u8 g, u8 blue, s32 *p0, s32 *p1, s32 *p2, s32 *p3, u8 delay, u8 kind, void *storage);
void func_88005714(void *arg0);
void func_88005740(void);
void func_88005B60(s32 mode, void (*update)(void), void (*tick)(void), void (*done)(void));

#endif // _FRAGMENT29_H_
