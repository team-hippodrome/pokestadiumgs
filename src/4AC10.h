#ifndef _4AC10_H_
#define _4AC10_H_

#include "global.h"


/* Function prototypes */
void Ui_DrawTexturedRect8x8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, void *arg4);
void Ui_DrawBorderStyleA(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Ui_DrawBorderStyleB(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Ui_DrawBorderStyleC(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Ui_FillInsetRectangleA(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u16 arg4);
void Ui_FillInsetRectangleB(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u16 arg4);
void Ui_DrawGradientQuad(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 *arg4, u8 *arg5);
void Ui_DrawBorderedPanel(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u16 arg4);
void Ui_DrawGradientPanel(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void Ui_DrawBorderedPanelStyleB(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u16 arg4);
void Ui_DrawSelectionCorners(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, u8 arg5, u8 arg6, s32 arg7);
void Ui_DrawGoldCorners(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Ui_DrawMirroredTextureFrame(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 *arg4);


void Ui_DrawTextureMarker(s32 arg0, s32 arg1);
void Ui_DrawAnimatedTextureMarker(s16 arg0, s16 arg1);
s32 Ui_DrawPulsingCorners(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u16 *arg4, u8 arg5, u8 arg6, u8 arg7, s32 arg8);

#endif // _4AC10_H_
