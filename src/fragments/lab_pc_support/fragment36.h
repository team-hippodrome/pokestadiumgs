#ifndef _FRAGMENT36_H_
#define _FRAGMENT36_H_

#include "global.h"


typedef struct Fragment36Envelope {
    s16 tick, value, start, end;
    u8 delay, rise, hold, fall;
} Fragment36Envelope;

typedef struct Fragment36NameEntry {
    s32 mode;
    u8 *output;
    u32 unk_08;
    s16 panel_x, panel_y;
    s16 entry_x, entry_y;
    u8 capacity;
    u8 unk_15;
    s16 cursor;
    u16 characters[32];
    s16 keyboard_column, keyboard_row;
#ifndef VERSION_JP
    s16 keyboard_y;
    u8 keyboard_rows, unk_5F;
    u16 *keyboard;
    s16 slide_offset;
    s16 label_x, indicator_x;
#endif
    Fragment36Envelope pulse;
    u8 error_flash, unk_77;
    s32 unk_78;
    s32 insert_sound, delete_sound, invalid_sound;
    s32 confirm_sound;
#ifndef VERSION_JP
    u16 keyboard_copy[135];
#endif
} Fragment36NameEntry;


/* Function prototypes */
void func_88700020(s32 x, s32 y, s32 character);
s16 func_88700080(Fragment36Envelope *envelope);
void func_88700288(void *arg0, s16 arg1, s16 arg2, s16 arg3, u8 arg4, u8 arg5, u8 arg6, u8 arg7);
s32 func_887002F4(void);
s32 func_8870032C(void);
void func_88700364(u32 mode, u8 *output, u32 callback);
void func_887009A0(void);
void func_887009F0(void);
void func_88700A10(u16 character);
void func_88700B58(void);
void func_88700C34(void);
void func_88700CE4(void);
s16 func_8870118C(s16 arg0);
void func_88701240(void);


extern Fragment36NameEntry *D_88701E00;
#ifdef VERSION_JP
extern u16 D_jp_88701A70[][15]; /* Kana keyboard, 9 rows of 15 cells, EUC-JP codes. */
extern u16 D_jp_88701B80[]; /* The 40 kana that can take a voiced sound mark. */
extern u16 D_jp_88701BD0[]; /* The 10 kana that can take a semi-voiced sound mark. */
#endif

#endif // _FRAGMENT36_H_
