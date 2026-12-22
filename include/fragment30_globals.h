#ifndef FRAGMENT30_GLOBALS_H
#define FRAGMENT30_GLOBALS_H

#include "global.h"

/*
 * Shared globals of the Pokemon Lab fragment group: fragment 30 (loaded at 0x88000000 while
 * fragments 29-42 run), plus cross-fragment globals owned by fragments 38 (0x8890xxxx) and
 * 39 (0x88A0xxxx).
 */

extern s32 D_880068B4;
extern s32 D_880068B8;

/* GB Tower port byte of fragment 30's small 5-byte block (port at +0, trainer id word at +2,
 * a byte at +4; the name array D_8800686D follows at +5): fragment30_16D4F0.c writes D_88006868,
 * an s16 at +2 and byte +4, and fragment42_code.c writes the same three fields. */
extern s8 D_88006868;

/* Text handle passed to Font_DrawString, pointer, and handles passed to Texture_LoadMultiBlock and friends. */
extern u8 *D_8800687C;
extern void *D_8800EF54; // alias of D_8800EF50.data (offset +0x04 of F29Callbacks)
extern u8 *D_8800ECC0;
extern u8 *D_8800ECC4;
extern u8 *D_8800ECC8;

/* Player-name string that follows D_88006868's 5-byte block; every use passes it to string
 * routines as a char pointer (HAL_Strcmp/HAL_Strcpy/Font_DrawString/func_8004C54C/GbSave_GetPlayerName). */
extern s8 D_8800686D[];

/* Fragment-30 byte read as a scalar by fragments 29-40 (passed to func_88000808/func_88000578/
 * fragment29_main and used in switches). */
extern u8 D_8800686C;

/* Fragment 29's callback table; fragment 31 reads the same object through its fields. */
typedef struct {
    s32 mode;
    void *data;
    s16 count, limit;
    void (*update)(void), (*tick)(void), (*done)(void);
} F29Callbacks;
extern F29Callbacks D_8800EF50;

/* Fragment 30's text-mask byte buffer: passed (or &D_88006020) to func_88002720/func_88002AA8
 * and friends; some files read its first bytes as small structs. */
extern u8 D_88006020[];

/* 0x4C-byte node entries allocated by fragment 30; fragments 29-38 reach them by byte offset. */
typedef struct {
    u8 unk_00[0x4C];
} unk_D_8800ED50;
extern unk_D_8800ED50 D_8800ED50[];

/* Bytes fragment 30 copies the GB Tower port D_88006868 into (D_8800EF41) and its neighbor. */
extern s8 D_8800EF41;
extern s8 D_8800EF40;
/* Text-block x/y origin set to (320, 240) / (380, 287) in fragments 29/31. */
extern s16 D_8800EF42;
extern s16 D_8800EF44;

/* Window-handle pointers fragment 30 stores (assigned from ResourceManager_GetTexture, passed to
 * Texture_LoadBlock/Texture_LoadMultiBlock in fragments 31/32). */
extern u8 *D_8800ECFC;
extern u8 *D_8800ED04;

/* RGB color fragment 30 stores for the current row (red/green/blue). */
typedef struct Color88217F70 {
    u8 red;
    u8 green;
    u8 blue;
} Color88217F70;
extern Color88217F70 D_88005FA0;

typedef struct {
    s32 enabled;
    u8 *flags;
} unk_func_881035C0;

typedef struct {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ u16 count;
    /* 0x06 */ s16 cursor;
    /* 0x08 */ u8 unk_08[8];
} unk_D_88104EA0_list; // size = 0x10

typedef struct {
    /* 0x00 */ u8 unk_00[16];
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ u8 unk_11[19];
    /* 0x24 */ u8 unk_24;
} unk_D_88A01C30;
extern unk_D_88A01C30 *D_88A01C30;
extern u8 *D_88A01C64;
extern u8 D_889041B8;

typedef struct unk_func_88103D30 unk_func_88103D30;

typedef struct {
    unk_func_88103D30 *owner;
    u8 index;
    u8 unk_05[US_JP(91, 87)];
} unk_func_88103D30_entry;

struct unk_func_88103D30 {
    u8 unk_00[12];
    s32 unk_0C;
    unk_func_88103D30_entry **entries;
    u8 unk_14;
    u8 count;
};
extern unk_func_88103D30 *D_88A01C34;
void D_88000E4C(void);
extern s8 D_889041A0;
extern u8 *D_8800ECF4;
/* Window handle read as s16 words at +0/+2 in fragment31_189760.c. */
extern u8 *D_8800ECF8;
/* Window buffer passed to Font_ClearItemGroups/Font_SetItemGroups in fragments 30/31/34. */
extern u8 D_8800ED08[];
extern s16 *D_8800ED00;
#endif // FRAGMENT30_GLOBALS_H
