#ifndef _47580_H_
#define _47580_H_

#include "global.h"


struct FontHeightRecord {
    s16 unk00;
    s16 height;
    u8 *data;
    s32 unk08;
};

struct FontTableHeader {
    u8 mode;
    u8 extraCount;
    u16 bitmapOffset;
    u32 tables[3];
};

struct FontTableBlob { u8 bytes[1]; };

#pragma pack(1)
struct PackedWord { s32 value; };
#pragma pack(0)

struct FontQueuedItem {
    s16 x;
    s16 y;
    u16 flags;
    struct FontQueuedItem *next;
};

struct FontItemGroup {
    struct FontQueuedItem *head;
    u16 *asset;
    void (*unk_08)(void *, void *);
    s32 unk_0C;
};

struct FontHeightState {
    /* 0x00 */ struct FontHeightRecord fonts[6];
    /* 0x48 */ void *unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ struct FontItemGroup *unk_50;
    /* 0x54 */ u32 unk_54[4];
    /* 0x64 */ u32 unk_64[4];
    /* 0x74 */ u8 fontStack[4];
    /* 0x78 */ u8 attributes[8];
};


/* Function prototypes */
u8 * Font_LoadAnkTables(void);
s32 Font_StackSetFont(u8 *arg0, s32 arg1, s32 arg2);
void Font_StackPopFont(u8 *arg0);
s32 Font_StackSetEnvColor(u8 *arg0, s32 arg1, u8 *arg2);
void Font_PopEnvColor(u8 *arg0);
s32 Font_StackSetPrimColor(u8 *arg0, s32 arg1, u8 *arg2);
void Font_PopPrimColor(u8 *arg0);
s32 Font_GetJisGlyphIndex(u16 arg0);
s32 Font_GetGlyphIndex(u16 arg0);
s32 Font_GetGlyphAdvance(u8 *font, s32 unused, u16 glyph);
s32 Font_GetHeight(s32 arg0);
s32 Text_CountLines(u8 *arg0);
void Font_OnStateFreed(s32 arg0, s32 arg1);
void Font_LoadSizes(s32 arg0);
void * Font_OpenArchive(void);
u8 * Font_Init(s32 flags, s32 side);
void Font_SetFlags(u16 arg0);
void Font_EnableGlyphClipping(void);
void Font_DisableGlyphClipping(void);
void Font_ClearItemGroups(u8 *arg0, s32 arg1);
s32 Font_SetItemGroups(s32 arg0, s32 arg1);
s32 Font_IsTagSeparator(s32 arg0);
u8 * Font_NextTagToken(u8 *dest, u8 *input);
s32 Text_LookupMarkupTag(const s8 * arg0);
s32 Text_LookupMarkupOperation(const s8 *arg0);
s32 Font_ParseTagInt(u8 *arg0);
void Font_TagFont(u8 *arg0, u8 *arg1);
void Font_TagEnvColor(u8 *arg0, u8 *arg1);
void Text_ApplyCol2Tag(u8 *arg0, u8 *arg1);
void Text_ApplyTexTag(u8 *state, u8 *input, s32 *x, s32 y, s32 append);
void Font_TagLineHeight(u8 *arg0, u8 *arg1);
s32 Font_TagLetterSpacing(u8 *arg0, u8 *arg1);
void Text_ParseFaceTagArgs(u8 *text);
void Text_ParseBattleTriggerTagArgs(u8 *text);
void Text_ParseStatusTriggerTagArg(u8 *arg0);
void Font_DrawAlignedText(s32 x, s32 y, s32 mode, const char *text);
s32 Font_MeasureTextExtent(s32 font, s32 flags, const char *format, ...);
void Font_Printf(s32 arg0, s32 arg1, const char *arg2, ...);
void Font_PrintfAligned(s32 x, s32 y, s32 mode, const char *format, ...);
void Font_DrawChar(s32 arg0, s32 arg1, s32 arg2);
void Font_SetActive(s32 a0, s32 a1);
void Font_SetEnvColorMode(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void Font_SetPrimColor(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Font_SetLineHeight(s32 arg0);
void Font_ResetDrawState(void);
void Font_EndDraw(void);
void Font_EnableTwoCycleTexturing(void);
void Font_DisableTwoCycleTexturing(void);
void Font_ResetPrimColorStack(void);
void Font_EndTexturedTextRendering(void);
void Text_GetFaceTagArgs(s32 *first, s32 *second, u8 *text);
void Text_GetBattleTriggerTagArgs(u8 *first, u8 *second, u8 *third, u8 *text);


s32 Font_SelectLoadedFont(u8 *state, s32 mode, s32 font);
s32 Font_StateSetEnvColor(u8 *state, s32 mode, s32 r, s32 g, s32 b, s32 a);
s32 Font_StateSetPrimColor(u8 *state, s32 mode, s32 r, s32 g, s32 b, s32 a);
void Font_StateSetLineHeight(u8 *arg0, s32 arg1);
s32 Font_GetAnkGlyphIndex(u16 arg0);
s32 Font_IdToSlot(s32 arg0);
s32 Font_SizeToId(s32 arg0);
s32 Font_GetFontHeight(u8 *state, s32 font);
void Font_LoadSet(s32 font, s32 width, s32 height);
u8 * Font_GetFontAsset(s32 arg0, s32 arg1);
s32 Font_SetItemGroupAsset(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 Font_StateSetLetterSpacing(u8 *arg0, s32 value);
u8 * Text_ProcessMarkupTag(u8 *state, u8 *input, s32 *x, s32 y, s32 draw);
s32 Font_DrawGlyph(u8 *state, s32 x, s32 y, s32 character, s32 draw);
void Font_SelectFont(s32 arg0, s32 arg1);

void Font_SetEnvColor(s32 a0, s32 a1, s32 a2, s32 a3);

#endif // _47580_H_
