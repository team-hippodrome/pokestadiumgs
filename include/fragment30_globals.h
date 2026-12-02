#ifndef FRAGMENT30_GLOBALS_H
#define FRAGMENT30_GLOBALS_H

#include "global.h"

/*
 * Globals of fragment 30, which stays loaded at 0x88000000 while fragments 29-42 run; those fragments
 * read and write them directly.
 */

extern s32 D_880068B4;
extern s32 D_880068B8;

/* GB Tower port byte of fragment 30's small 5-byte block (port at +0, trainer id word at +2,
 * a byte at +4; the name array D_8800686D follows at +5): fragment30_16D4F0.c writes D_88006868,
 * an s16 at +2 and byte +4, and fragment42_code.c writes the same three fields. */
extern s8 D_88006868;

/* Text handle passed to func_80048E30, pointer, and handles passed to func_8004D27C and friends. */
extern u8 *D_8800687C;
extern void *D_8800EF54; // alias of D_8800EF50.data (offset +0x04 of F29Callbacks)
extern u8 *D_8800ECC0;
extern u8 *D_8800ECC4;
extern u8 *D_8800ECC8;

/* Player-name string that follows D_88006868's 5-byte block; every use passes it to string
 * routines as a char pointer (HAL_Strcmp/HAL_Strcpy/func_80048E30/func_8004C54C/func_8005DC48). */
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

/* Window-handle pointers fragment 30 stores (assigned from func_8004C990, passed to
 * func_8004D1FC/func_8004D27C in fragments 31/32). */
extern u8 *D_8800ECFC;
extern u8 *D_8800ED04;

/* RGB color fragment 30 stores for the current row (red/green/blue). */
typedef struct Color88217F70 {
    u8 red;
    u8 green;
    u8 blue;
} Color88217F70;
extern Color88217F70 D_88005FA0;
#endif // FRAGMENT30_GLOBALS_H
