#ifndef _4CC20_H_
#define _4CC20_H_

#include "global.h"


typedef struct TextureSelectionState {
    /* 0x00 */ s16 index;
    /* 0x02 */ s16 spacing;
    /* 0x04 */ u8* texture;
} TextureSelectionState;


/* Function prototypes */
void func_8004C020(void);
void func_8004C088(s32 arg0, s32 arg1);
s32 func_8004C09C(u16 flags);
void func_8004C3A4(s32 unused, u8 *arg1);
void func_8004C5E0(s8* output, s32 capacity, s8* input);
void * func_8004C874(s32 arg0, s32 arg1);
void * func_8004C8A0(void *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_8004C8C0(u16 arg0);


s32 func_8004C3B0(s32 arg0, s32 arg1);
s32 func_8004C3EC(s32 arg0, s32 arg1, s32 arg2);
s32 func_8004C468(s32 arg0, s32 arg1);
void* func_8004C7A0(void* destination, s32 capacity, s32 archiveId, s32 entryId);
s32 func_8004C948(s32 arg0);
s32 func_8004CA38(u8 *arg0);
s32 func_8004CA4C(u8 *arg0);
s32 func_8004CA74(u8 *arg0);
s32 func_8004CB7C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, TextureRenderHeader *arg4, s32 arg5, s32 arg6, s32 arg7);
s32 func_8004D150(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void func_8004D1C4(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6);
s32 func_8004D27C(u8 *arg0, s32 arg1, s32 arg2);
s32 func_8004D334(s32 archive, s32 entry);
void func_8004D40C(s32 arg0);
void func_8004D488(s32 x, s32 y, u8* text);
void func_8004D5B8(s32 x, s32 y, s32 alignment, const char* format, ...);
s32 func_8004D690(s32 value);
s32 func_8004DDAC(s32 arg0);
s32 func_8004DDF4(s32 arg0);
s32 func_8004DE3C(s32 arg0, s32 arg1);
void func_8004DEF8(s32 arg0);
s32 WidgetTree_RunMessagePanelSilent(s32 arg0, s32 arg1);
u8* func_8004DF38(s32 pool, s32 id, s32 index);

s32 func_8004C54C(s32 index, s32 value);
s32 func_8004C990(s32 arg0, s32 arg1);
u8 *func_8004CA60(u8 *arg0);
s32 func_8004D19C(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);
s32 func_8004D1FC(u8 *arg0);

#endif // _4CC20_H_
