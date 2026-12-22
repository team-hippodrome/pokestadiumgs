#ifndef _FRAGMENT77_H_
#define _FRAGMENT77_H_

#include "global.h"


typedef union {
    u16 halfwords[18];
    s32 words[9];
    s8 bytes[36];
    struct {
        u16 geometry[4];
        s16 selected;
        u16 last;
        s8 digits[8];
        s32 value;
    } numeric;
    struct {
        u16 fields[6];
        s16 cursor;
        s8 buffer[18];
        u16 capacity;
    } text;
} F77EditorState;


/* Function prototypes */
s32 func_8F8006B0(void);
void func_8F800924(void);
void func_8F800E50(void);
void func_8F800F7C(void);
void func_8F8010E4(void);
void func_8F8014E4(void);
void func_8F8015A8(void);
void func_8F801988(void);
void func_8F801F44(void);
s32 func_8F801FC4(void);
s32 func_8F8021E8(void);
void func_8F8022B4(void);
#ifdef VERSION_JP
void func_8F802324(u16 character);
#else
void func_8F802324(u8 character);
#endif
s32 func_8F802670(void);
void func_8F8026DC(void);
s32 func_8F8027C4(void);
s32 func_8F80299C(void);
void func_8F802A68(void);
s32 func_8F802B40(void);
s32 func_8F802D0C(void);
s32 func_8F802DD8(void);
s32 func_8F802ECC(void);
void func_8F803130(void);
s32 fragment77_main(s32 arg0, s32 arg1);


void func_8F800020(s32 arg0, s32 arg1, s32 arg2);
void func_8F8000D0(void *arg0, s32 arg1);
void func_8F8012C0(u8 slot);
void func_8F8013FC(u8 arg0);
s32 func_8F8023B8(void);
void func_8F8031F8(s32 id);


extern u16 D_8F8034CC[][17];
#ifdef VERSION_JP
extern u16 D_jp_8F803CBC[][15]; /* Kana keyboard, 9 rows of 15 cells, EUC-JP codes. */
extern u16 D_jp_8F803DCC[]; /* The 40 kana that can take a voiced sound mark. */
extern u16 D_jp_8F803E1C[]; /* The 10 kana that can take a semi-voiced sound mark. */
extern char D_jp_8F803F5C[];
#endif
extern u8 D_8F803E08;
extern F77EditorState D_8F809FC0;
extern s32 D_8F809FEC;
extern u16 D_8F809FF0;

/* Accessed through D_8F809FB0 in fragment debug_pokemon_editor; fields are the offsets those accesses use. */
typedef struct unk_D_8F809FB0 {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ char unk_02[0x4];
    /* 0x06 */ u16 unk_06;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u16 unk_0C;
    /* 0x0E */ u16 unk_0E;
    /* 0x10 */ u16 unk_10;
    /* 0x12 */ u16 unk_12;
    /* 0x14 */ u16 unk_14;
    /* 0x16 */ u16 unk_16;
    /* 0x18 */ char unk_18[0x4];
    /* 0x1C */ u8 unk_1C;
    /* 0x1D */ u8 unk_1D;
    /* 0x1E */ char unk_1E[0x2];
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ char unk_21[0x5];
    /* 0x26 */ u16 unk_26;
    /* 0x28 */ u16 unk_28;
    /* 0x2A */ u16 unk_2A;
    /* 0x2C */ u16 unk_2C;
    /* 0x2E */ u16 unk_2E;
    /* 0x30 */ u16 unk_30;
    /* 0x32 */ u16 unk_32;
} unk_D_8F809FB0;
extern unk_D_8F809FB0 *D_8F809FB0;

#endif // _FRAGMENT77_H_
