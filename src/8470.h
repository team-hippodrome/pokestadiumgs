#ifndef _8470_H_
#define _8470_H_

#include "global.h"


typedef struct {
    /* 0x00 */ s16 width;
    /* 0x02 */ s16 height;
    /* 0x04 */ s16 left;
    /* 0x06 */ s16 right;
    /* 0x08 */ s16 top;
    /* 0x0A */ s16 bottom;
    /* 0x0C */ s8 resolution;
    /* 0x0D */ s8 mode;
    /* 0x0E */ s8 imageCount;
    /* 0x0F */ s8 depthFlag;
    /* 0x10 */ s8 type;
    /* 0x11 */ u8 fadeMode;
    /* 0x12 */ u8 duration;
    /* 0x13 */ u8 progress;
    /* 0x14 */ u16 clearColor;
    /* 0x16 */ s8 currentImage;
    /* 0x17 */ s8 status;
    /* 0x18 */ s32 images[3];
} StageContextRecord;

typedef struct {
    /* 0x00 */ s8 unk_00;
    /* 0x01 */ s8 unk_01;
    /* 0x02 */ s8 unk_02;
    /* 0x03 */ s8 unk_03;
    /* 0x04 */ void *unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
} unk_D_800D0540;


/* Function prototypes */
void StageFade_Update(void);
s32 StageFade_Start(s32 duration);
s32 StageFade_StartFromOpaque(s32 duration);
s32 StageFade_StartFromTransparent(s32 duration);
void StageFade_SetMode(s32 arg0);
void Profiler_SetDisplayModes(s32 arg0, s32 arg1);
void Gfx_SetDefaultRenderState(void);
void Gfx_SetDefaultGeometryState(void);
void StageLoader_ResetGraphicsState(void);
void StageLoader_SetupFrame(void);
void StageLoader_SwapDisplayListAndReset(void);
void StageLoader_BeginFrame(void);
void StageLoader_FillFrame(void);
StageContextRecord * StageContext_Allocate(s8 resolution, s8 mode, s8 imageCount, s8 depthFlag, s8 type, s32 allocate);
u8 StageContext_GetFadeMode(void);
void StageContext_SaveAndSwitch(void *arg0);
void StageContext_Activate(s32 arg0);
void StageContext_Deactivate(void);
void StageLoader_WaitForRetrace(void);
s32 BgStage_AdvanceFrame(void);
void StageLoader_RunFrames(s32 frames);
void StageContext_SetClearColor(u16 arg0);
void BgStage_DrawFrame(void);
s32 StageContext_GetCurrentImage(void);
s32 func_80008970(void);
s32 StageContext_IsHighResolution(void);


s32 StageContext_GetCurrent(void);

#endif // _8470_H_
