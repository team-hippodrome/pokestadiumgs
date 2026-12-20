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
u8 * func_80046980(void);
s32 Font_StackSetFont(u8 *arg0, s32 arg1, s32 arg2);
void Font_StackPopFont(u8 *arg0);
s32 Font_StackSetEnvColor(u8 *arg0, s32 arg1, u8 *arg2);
void func_80046C18(u8 *arg0);
s32 Font_StackSetPrimColor(u8 *arg0, s32 arg1, u8 *arg2);
void func_80046DD4(u8 *arg0);
s32 func_80046F34(u16 arg0);
s32 Font_GetGlyphIndex(u16 arg0);
s32 Font_GetGlyphAdvance(u8 *font, s32 unused, u16 glyph);
s32 func_800472B8(s32 arg0);
s32 func_800472E0(u8 *arg0);
void Font_OnStateFreed(s32 arg0, s32 arg1);
void func_80047444(s32 arg0);
void * func_80047524(void);
u8 * func_80047588(s32 flags, s32 side);
void Font_SetFlags(u16 arg0);
void Font_DisableLineBreak(void);
void Font_EnableLineBreak(void);
void func_800476A0(u8 *arg0, s32 arg1);
s32 func_800476FC(s32 arg0, s32 arg1);
s32 Font_IsTagSeparator(s32 arg0);
u8 * Font_NextTagToken(u8 *dest, u8 *input);
s32 func_80047864(const s8 * arg0);
s32 func_80047B4C(const s8 *arg0);
s32 Font_ParseTagInt(u8 *arg0);
void Font_TagFont(u8 *arg0, u8 *arg1);
void Font_TagEnvColor(u8 *arg0, u8 *arg1);
void func_80047EC4(u8 *arg0, u8 *arg1);
void func_8004803C(u8 *state, u8 *input, s32 *x, s32 y, s32 append);
void Font_TagLineHeight(u8 *arg0, u8 *arg1);
s32 Font_TagLetterSpacing(u8 *arg0, u8 *arg1);
void func_80048234(u8 *text);
void func_800482C0(u8 *text);
void Font_TagStatusIcon(u8 *arg0);
void Font_DrawAlignedText(s32 x, s32 y, s32 mode, const char *text);
s32 func_80049148(s32 font, s32 flags, const char *format, ...);
void func_800495BC(s32 arg0, s32 arg1, const char *arg2, ...);
void func_800495F8(s32 x, s32 y, s32 mode, const char *format, ...);
void func_80049628(s32 arg0, s32 arg1, s32 arg2);
void func_800496A4(s32 a0, s32 a1);
void Font_SetEnvColor(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void func_800497E4(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8004989C(s32 arg0);
void func_800498C4(void);
void func_800499EC(void);
void Font_EnableTwoCycleTexturing(void);
void Font_DisableTwoCycleTexturing(void);
void func_80049BDC(void);
void Font_EndTexturedTextRendering(void);
void func_80049C70(s32 *first, s32 *second, u8 *text);
void func_80049D9C(u8 *first, u8 *second, u8 *third, u8 *text);


s32 Font_SelectLoadedFont(u8 *state, s32 mode, s32 font);
s32 func_80046CA8(u8 *state, s32 mode, s32 r, s32 g, s32 b, s32 a);
s32 func_80046E64(u8 *state, s32 mode, s32 r, s32 g, s32 b, s32 a);
void Font_StateSetLineHeight(u8 *arg0, s32 arg1);
s32 func_80047058(u16 arg0);
s32 Font_IdToSlot(s32 arg0);
s32 Font_SizeToId(s32 arg0);
s32 Font_GetFontHeight(u8 *state, s32 font);
void func_80047398(s32 font, s32 width, s32 height);
u8 * Font_GetFontAsset(s32 arg0, s32 arg1);
s32 func_80047738(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 Font_StateSetLetterSpacing(u8 *arg0, s32 value);
u8 * func_80048390(u8 *state, u8 *input, s32 *x, s32 y, s32 draw);
s32 func_80048830(u8 *state, s32 x, s32 y, s32 character, s32 draw);
void Font_SelectFont(s32 arg0, s32 arg1);

void func_8004972C(s32 a0, s32 a1, s32 a2, s32 a3);

#endif // _47580_H_
