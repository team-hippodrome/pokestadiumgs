#ifndef _4CC20_H_
#define _4CC20_H_

#include "global.h"


typedef struct TextureSelectionState {
    /* 0x00 */ s16 index;
    /* 0x02 */ s16 spacing;
    /* 0x04 */ u8* texture;
} TextureSelectionState;

typedef struct unk_func_8004C3B0_entry {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
} unk_func_8004C3B0_entry;

typedef struct unk_func_8004C3B0 {
    /* 0x00 */ u8 pad_00[4];
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u8 pad_08[4];
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ unk_func_8004C3B0_entry unk_10[1];
} unk_func_8004C3B0;

typedef struct unk_D_80097120 {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u8 pad_02[2];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C[128];
} unk_D_80097120;

typedef struct unk_func_8004C7A0 {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04[1];
} unk_func_8004C7A0;

typedef struct unk_func_8004D878 {
    /* 0x00 */ u8 pad_00[0x16];
    /* 0x16 */ u16 unk_16;
} unk_func_8004D878;

typedef struct unk_func_8004DA18 {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ u16 unk_18;
    /* 0x1A */ u8 pad_1A[2];
    /* 0x1C */ u16 unk_1C;
    /* 0x1E */ u8 pad_1E[2];
    /* 0x20 */ u16 unk_20;
    /* 0x22 */ u8 pad_22[2];
    /* 0x24 */ u16 unk_24;
} unk_func_8004DA18;

typedef struct unk_func_8004DA8C {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ u16 unk_10;
    /* 0x12 */ u16 unk_12;
    /* 0x14 */ u8 pad_14[1];
    /* 0x15 */ u8 unk_15;
} unk_func_8004DA8C;

typedef struct unk_func_8004DAF0 {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 pad_14[0xC];
    /* 0x20 */ u16 unk_20;
} unk_func_8004DAF0;

typedef struct unk_func_8004DF38 {
    /* 0x00 */ u8 pad_00[0x2C];
    /* 0x2C */ s32 unk_2C;
} unk_func_8004DF38;


/* Function prototypes */
void ResourceManager_LoadBootText(void);
void func_8004C088(s32 arg0, s32 arg1);
s32 ResourceManager_Init(u16 flags);
void func_8004C3A4(s32 unused, u8 *arg1);
void Text_ExpandVariables(s8* output, s32 capacity, s8* input);
void * Text_GetString(s32 arg0, s32 arg1);
void * Text_FormatString(void *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 ResourceManager_LoadTextureFile(u16 arg0);


s32 BinArchive_GetLoadedFile(s32 arg0, s32 arg1);
s32 ResourceManager_LoadFile(s32 arg0, s32 arg1, s32 arg2);
s32 ResourceManager_FreeFile(s32 arg0, s32 arg1);
void* Text_LookupString(void* destination, s32 capacity, s32 archiveId, s32 entryId);
s32 func_8004C948(s32 arg0);
s32 Texture_GetFormat(u8 *arg0);
s32 Texture_GetSize(u8 *arg0);
s32 Texture_GetPixelDataSize(u8 *arg0);
s32 Texture_DrawChunked(s32 arg0, s32 arg1, s32 arg2, s32 arg3, TextureRenderHeader *arg4, s32 arg5, s32 arg6, s32 arg7);
s32 Texture_DrawFlipped(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void func_8004D1C4(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6);
s32 Texture_LoadMultiBlock(u8 *arg0, s32 arg1, s32 arg2);
s32 TextureFont_Begin(s32 archive, s32 entry);
void TextureFont_SetSpacing(s32 arg0);
void TextureFont_DrawString(s32 x, s32 y, u8* text);
void TextureFont_Printf(s32 x, s32 y, s32 alignment, const char* format, ...);
s32 ResourceManager_LoadImage(s32 value);
s32 ResourceManager_GetCachedTiledImage(s32 arg0);
s32 ModelLibrary_Load(s32 arg0);
s32 func_8004DE3C(s32 arg0, s32 arg1);
void ModelLibrary_GetFirstLayout(s32 arg0);
s32 WidgetTree_RunMessagePanelSilent(s32 arg0, s32 arg1);
u8* ModelLibrary_BuildModel(s32 pool, s32 id, s32 index);

s32 func_8004C54C(s32 index, s32 value);
s32 ResourceManager_GetTexture(s32 arg0, s32 arg1);
u8 *Texture_GetData(u8 *arg0);
s32 Texture_Draw(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);
s32 Texture_LoadBlock(u8 *arg0);

#endif // _4CC20_H_
