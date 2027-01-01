#ifndef _44300_H_
#define _44300_H_

#include "global.h"

typedef struct { s32 x, y, z; } IconVector44300;

typedef struct unk_func_80043714 {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ void *unk_0C;
} unk_func_80043714;

typedef struct unk_func_80043C14_08_38 {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ void **unk_08;
} unk_func_80043C14_08_38;

typedef struct unk_func_80043C14_08 {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ unk_func_80043C14_08_38 *unk_38;
} unk_func_80043C14_08;

typedef struct unk_func_80043C14 {
    /* 0x00 */ u8 pad_00[0x2];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 pad_03[0x1D];
    /* 0x20 */ s16 unk_20;
    /* 0x22 */ u8 pad_22[0x2];
    /* 0x24 */ IconVector44300 unk_24;
    /* 0x30 */ f32 unk_30[3];
    /* 0x3C */ u8 pad_3C[0x6A];
    /* 0xA6 */ s8 unk_A6;
} unk_func_80043C14;

typedef struct unk_func_80043E70 {
    /* 0x00 */ u8 pad_00[0x16];
    /* 0x16 */ u16 unk_16;
} unk_func_80043E70;

typedef struct PokeIconSlot44300 {
    /* 0x00 */ u16 flags; // 1: render pending, 2: subject is a party record
    /* 0x02 */ s16 rotationY; // copied to the model (PokeIcon_SetSlotRotationY)
    /* 0x04 */ u16 fillColor; // clear color when there is no callback (PokeIcon_SetSlotFillColor)
    /* 0x06 */ u8 frame; // animation frame (PokeIcon_SetSlotAnimFrame)
    /* 0x07 */ u8 pad_07;
    /* 0x08 */ IconVector44300 position; // SpeciesModel_GetPosition / PokeIcon_SetSlotPosition
    /* 0x14 */ f32 scale;
    /* 0x18 */ GfxImage *image; // color image from GfxImage_Allocate
    /* 0x1C */ s32 subject; // species, or the party record when flags & 2
    /* 0x20 */ s32 callback;
} PokeIconSlot44300; // size = 0x24

typedef struct PokeIconList44300 {
    /* 0x00 */ u16 flags;
    /* 0x02 */ s16 count;
    /* 0x04 */ s16 current;
    /* 0x06 */ s16 delay;
    /* 0x08 */ void *loadContext;
    /* 0x0C */ PokeIconSlot44300 *slots;
    /* 0x10 */ u8 *depth; // shared depth image, made when arg0 is not NULL
    /* 0x14 */ unk_func_80043714 *geoRoot; // PokeIcon_InitRenderScene
    /* 0x18 */ unk_func_80043C14 *model; // D_80094CF0
} PokeIconList44300; // size = 0x1C

typedef struct { u32 words[3]; } CopyValue_80043AEC;

typedef struct {
    u8 unused[8];
    CopyValue_80043AEC value;
    u8 tail[0x10];
} CopyRow_80043AEC;

typedef struct {
    u8 unused[2];
    s16 count;
    u8 pad[8];
    CopyRow_80043AEC *rows;
} CopyState_80043AEC;

typedef struct { u8 pad0[2]; s16 count; u8 pad4[8]; PokeIconSlot44300 *base; } Func80043BD4State;

typedef struct unk_func_80044144 {
    u16 unk_00;
    u8 unk_02[34];
} unk_func_80044144;

typedef struct unk_func_80044144_arg0 {
    u8 unk_00[2];
    s16 unk_02;
    u8 unk_04[8];
    unk_func_80044144* unk_0C;
} unk_func_80044144_arg0;

/* Function prototypes */
void PokeIcon_InitRenderScene(void *arg0, s32 arg1, s32 arg2);
PokeIconList44300 * PokeIcon_CreateRenderList(void *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 PokeIcon_SetSlotSubject(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void PokeIcon_SetSlotSpecies(void* arg0, void* arg1, s32 arg2);
void PokeIcon_SetSlotPokemon(void* arg0, void* arg1, s32 arg2);
s32 PokeIcon_SetSlotAnimFrame(void *arg0, s32 arg1, s16 arg2);
s32 PokeIcon_SetSlotScale(void *arg0, s32 arg1, f32 arg2);
s32 PokeIcon_SetSlotFillColor(void *arg0, s32 arg1, u16 arg2);
s32 PokeIcon_SetSlotBackdropCallback(Func80043BD4State *arg0, s32 arg1, s32 arg2);
void PokeIcon_RenderSlot(PokeIconList44300 *arg0, s32 arg1);
s32 PokeIcon_UpdateListLoads(u8 *arg0, s32 arg1);
s32 PokeIcon_IsListIdle(unk_func_80044144_arg0* arg0);
s32 PokeIcon_SetSlotPose(void *arg0, s32 arg1, s32 arg2, s32 arg3);


s32 PokeIcon_SetSlotPosition(CopyState_80043AEC *arg0, s32 arg1, void *arg2);

#endif // _44300_H_
