#ifndef _7A50_H_
#define _7A50_H_

#include "global.h"

#ifdef VERSION_US

typedef struct S1_unk_D_800A7440 {
	/* 0x00 */ s16 x1;
	/* 0x02 */ s16 y1;
	/* 0x04 */ s16 x2;
	/* 0x06 */ s16 y2;
} S1_unk_D_800A7440;

typedef struct S1_unk_D_80068BB0 {
	/* 0x00 */ u16 fmt;
	/* 0x02 */ u16 size;
	/* 0x04 */ u16 width;
	/* 0x06 */ u16 height;
	/* 0x08 */ u8* img_p;
	/* 0x0C */ struct S1_unk_D_80068BB0* depth_p;
} S1_unk_D_80068BB0;

typedef struct { u16 fmt; u16 size; u16 width; u16 height; u8 *img_p; void *depth_p; } GfxImage;

#endif


/* Function prototypes */
#ifdef VERSION_US
S1_unk_D_800A7440* GfxRect_SetBounds(S1_unk_D_800A7440* arg0, s16 x1, s16 y1, s16 x2, s16 y2);
s32 GfxRect_ClipToScissor(S1_unk_D_800A7440 *arg0);
void Gfx_SetScissorRect(Gfx **displayList, s16 x, s16 y, s16 width, s16 height);
void GfxImage_Initialize(GfxImage *arg0, s32 fmt, s32 size, s32 width, s32 height, u32 img_p);
void * func_800071A4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void GfxImage_AttachDepthBuffer(u8 *arg0, u8 *arg1);
void GfxImage_ResetCurrent(void);
s32 func_8000731C(void);
void GfxImage_SetRenderTarget(Gfx **displayList, GfxImage *image);
void GfxImage_FillCurrent(void *arg0, u16 arg1);
#endif

#endif // _7A50_H_
