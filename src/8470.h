#ifndef _8470_H_
#define _8470_H_

#include "global.h"

#ifdef VERSION_US

typedef struct {
    s16 width, height, left, right, top, bottom;
    s8 resolution, mode, imageCount, depthFlag, type;
    u8 fadeMode, duration, progress;
    u16 clearColor;
    s8 currentImage, status;
    s32 images[3];
} StageContextRecord;

typedef struct {
    u8 pad16[0x16];
    s8 index16;
} Func80008944State;

#endif


/* Function prototypes */
#ifdef VERSION_US
void StageFade_Update(void);
s32 StageFade_Start(s32 duration);
s32 StageFade_StartFromOpaque(s32 duration);
s32 StageFade_StartFromTransparent(s32 duration);
void StageFade_SetMode(s32 arg0);
void Profiler_SetDisplayModes(s32 arg0, s32 arg1);
void Gfx_SetDefaultRenderState(void);
void Gfx_SetDefaultGeometryState(void);
void func_80007E18(void);
void StageLoader_SetupFrame(void);
void StageLoader_SwapDisplayListAndReset(void);
void StageLoader_BeginFrame(void);
void func_80008188(void);
StageContextRecord * StageContext_Allocate(s8 resolution, s8 mode, s8 imageCount, s8 depthFlag, s8 type, s32 allocate);
u8 StageContext_GetFadeMode(void);
void StageContext_SaveAndSwitch(void *arg0);
void func_80008514(s32 arg0);
void func_80008574(void);
void StageLoader_WaitForRetrace(void);
s32 func_80008648(void);
void func_800086A4(s32 frames);
void StageContext_SetClearColor(u16 arg0);
void BgStage_DrawFrame(void);
s32 StageContext_GetCurrentImage(void);
s32 func_80008970(void);
s32 StageContext_IsHighResolution(void);
#endif

#endif // _8470_H_
