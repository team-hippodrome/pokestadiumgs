#ifndef _95C0_H_
#define _95C0_H_

#include "global.h"


typedef struct {
    s32 next;
    s16 x;
    s16 y;
    s8 text[1];
} FlushTextQueueNode;

typedef struct {
    s32 next;
    s16 x;
    s16 y;
    u8 text[1];
} TextQueueNode;


/* Function prototypes */
void TextRenderer_SetupGlyphState(void);
void TextRenderer_RestoreState(void);
void TextRenderer_DrawGlyphSmall(s16 arg0, s16 arg1, s16 arg2);
void TextRenderer_DrawGlyphLarge(s16 arg0, s16 arg1, s16 arg2);
void TextRenderer_FlushQueuedStrings(Gfx **arg0, s32 arg1);
void TextRenderer_ClearQueuedStrings(void);
s32 HAL_Printf(s16 arg0, s16 arg1, const char *fmt, ...);
s32 TextRenderer_QueuePersistentString(s16 x, s16 y, const char *fmt, ...);


void TextRenderer_DrawString(s16 x, s16 y, s8 *text, s32 mode);

#endif // _95C0_H_
