#ifndef _FRAGMENT9_H_
#define _FRAGMENT9_H_

#include "global.h"


typedef struct {
    /* 0x00 */ u8 info[0xC];
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ u8 unk_0E[2];
    /* 0x10 */ u8 entries[6][US_JP(0x58, 0x54)];
} unk_func_8FB02108_row; // size = 0x220

typedef struct {
    /* 0x000 */ u8 unk_000[0x34];
    /* 0x034 */ s32 index;
    /* 0x038 */ u8 unk_038[0x14];
    /* 0x04C */ unk_func_8FB02108_row rows[US_JP(10, 5)];
} unk_func_8FB02108;

typedef struct NameEditBuffer {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ s16 pos;
    /* 0x0E */ s8 text[0x12];
    /* 0x20 */ u16 cap;
} NameEditBuffer;

typedef struct NameEditTextView {
    s16 unk_00[7];
    s8 text[18];
    u16 capacity;
} NameEditTextView;

typedef struct EditMon8FB {
    u8 species;
    u8 item;
    u8 moves[4];
} EditMon8FB;

struct MsgState { u8 pad[0x40]; u32 flags; };

typedef u8 Fragment9SelectionColumn[US_JP(0x220, 0x208)];

typedef struct unk_D_8FB03DF8 {
    /* 0x00 */ void *images[6];
    /* 0x18 */ s32 available[6];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 index;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 mode;
} unk_D_8FB03DF8;

typedef struct { u8 species; u8 item; u8 moves[4]; u8 pad6[0x12]; u8 pp[4]; } Mon8FB;


/* Function prototypes */
s32 func_8FB000D0(u8 *destination, u8 *context);
s32 func_8FB00170(void* arg0, void* arg1);
s32 func_8FB001C0(u8 *arg0, u8 *arg1);
void func_8FB002BC(NameEditBuffer *arg0, u16 arg1);
s32 func_8FB005E4(u8 *arg0);
void func_8FB009C0(void *arg0);
s32 func_8FB00E40(u8* arg0, u8* arg1);
s32 func_8FB00F78(void *arg0, void *arg1);
void func_8FB011DC(void *arg0, void *arg1);
s32 func_8FB01634(void *arg0_, void *arg1_);
void func_8FB01EC4(void *arg0);
void func_8FB01FCC(void *arg0);
void func_8FB02108(unk_func_8FB02108 *state);
void func_8FB021F8(unk_func_8FB02108 *state);
void * func_8FB02454(void *arg0);
s32 func_8FB02494(s32 arg0);
void Fragment9_UpdateSelectionPointers(void *state);
void func_8FB02560(unk_D_8FB03DF8 *state);
s32 func_8FB02608(void *arg0);
void func_8FB02698(void *arg0);
void func_8FB02878(void *arg0);
void func_8FB029B4(void *arg0);
void func_8FB03164(void *arg0);
void func_8FB031E0(void *arg0);
void func_8FB033F0(s32 arg0, s32 arg1);
s32 fragment9_main(s32 arg0, s32 arg1);


void func_8FB00020(s32 arg0, s32 arg1, s32 arg2);
s32 func_8FB00FE8(void *arg0);
s32 func_8FB01C14(void *arg0, void *arg1, s32 arg2);
s32 func_8FB01CF8(u8 *arg0, s32 arg1, s32 arg2);
void func_8FB02A10(void *arg0, s32 arg1);
void func_8FB032C4(s32 arg0, s32 arg1);
void func_8FB03328(s32 arg0, s32 arg1);



#endif // _FRAGMENT9_H_
