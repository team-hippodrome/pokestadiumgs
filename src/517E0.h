#ifndef _517E0_H_
#define _517E0_H_

#include "global.h"

typedef struct Func80051780Entry {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Func80051780Entry;

typedef struct {
    u8 unk_0;
    u8 unk_1;
} unk_func_80051028_Entry;

struct pair { u8 a; u8 b; };

typedef struct { s32 a, b; } Pair80054210;

typedef struct { u8 bytes[0x20]; } Header54B7C;

typedef struct {
    u8 leading[3];
    u8 value;
    u8 padding[8];
} Temp80055DC4;

/* Function prototypes */
void func_80050BE0(void);
s32 func_80050CAC(s32 arg0, s32 arg1);
s32 func_80050DE4(s32 arg0);
s32 func_80050E88(s32 arg0, s32 arg1, s32 arg2);
void * func_80051028(s32 arg0, s32 arg1);
void * func_800510CC(s32 arg0);
s32 func_800511A4(s32 arg0);
void * func_80051208(s32 arg0);
void * func_80051274(s32 arg0);
void * func_800512E0(s32 arg0);
void * func_8005134C(s32 arg0);
void * func_800513B8(s32 arg0);
void * func_80051424(s32 arg0);
void * func_80051490(s32 arg0);
void * func_800514FC(s32 arg0);
void * func_80051568(s32 arg0);
u16 Save_Checksum(u8* arg0, s32 arg1);
void Save_WriteRecord(void *arg0, void *arg1, s32 arg2, s32 arg3);
void Save_CommitRecord(u8 *arg0, s32 arg1, s32 arg2);
void Save_InvalidateRecord(u8 *arg0, s32 arg1, s32 arg2);
void Save_RestoreRecord(s32 arg0, s32 arg1, s32 arg2);
void Save_ClearRecord(u8 *arg0, s32 arg1, s32 arg2);
void func_80051830(void *arg0, void *arg1);
void func_80051890(u8 *arg0, u8 *arg1);
void func_800519AC(u8 *arg0, u8 *arg1);
s32 func_80051A8C(u32 arg0, s32 arg1, s16 arg2);
void func_80051D5C(void);
void func_80052150(s32 arg0, s32 arg1);
void func_8005253C(s32 arg0, s32 arg1);
void func_80052928(s32 arg0, s32 arg1);
void func_800530DC(void);
void func_8005314C(void);
s32 func_80053230(s32 arg0);
s32 func_800532C4(s32 arg0);
s32 func_800532F0(s32 arg0);
s32 Deck_IsSaveEntryPresent(void *arg0, void *arg1);
s32 func_800533A4(s32 arg0, s32 arg1);
s32 func_80053440(s32 arg0, s32 arg1, u8 *arg2);
s32 func_80053524(s32 arg0, u8 *arg1);
void func_80053584(void *arg0, s32 arg1);
s32 func_800535D4(s32 arg0, s32 arg1, void *arg2, u8 *arg3, u16 arg4);
u8 func_8005370C(s32 arg0, s32 arg1);
void func_80053808(s32 arg0, s32 arg1, s32 arg2);
void func_80053908(s32 arg0, s32 arg1);
void func_80053A30(void);
void func_80053A50(u8 *arg0, u8 *arg1);
void func_80053AC8(u16 *a0,u16 *a1);
void func_80053B04(u16 *a0,u16 *a1);
void func_80053E08(u8 *arg0, u8 *arg1);
void func_80053E8C(u8 *arg0, u8 *arg1);
void func_80053ECC(u8 *arg0, u8 *arg1);
void func_80054210(Pair80054210 *arg0);
void func_80054248(Pair80054210 *arg0);
u8 func_800542B0(s32 arg0);
void func_800542E4(s32 arg0, u8 arg1);
u8 func_8005431C(void);
s32 func_8005437C(u8 arg0);
u8 func_80054410(s32 arg0);
s32 func_80054488(s32 arg0, u8 arg1);
u8 func_8005453C(s32 arg0);
s32 func_800545B4(s32 arg0, u8 arg1);
u8 func_80054668(s32 arg0);
s32 func_800546E0(s32 arg0, u8 arg1);
u8 func_80054794(void);
u8 func_800547F4(u8 arg0);
void func_800548C4(Quad800548C4 *arg0);
void func_8005493C(Pair80054210 *arg0);
void func_80054974(Pair80054210 *arg0);
u8 func_800549DC(s32 arg0);
void func_80054A24(s32 arg0, u8 arg1);
s32 func_80054AA0(s32 arg0);
void func_80054AF4(s32 arg0);
void func_80054B7C(u8 *arg0, u8 *arg1, s32 arg2);
s32 func_80054CC4(u8 *arg0, u8 *arg1);
s32 func_80055028(void);
void Save_ResetBank(s32 arg0, u32 arg1);
s32 func_800550E8(s32 arg0);
s32 func_800551EC(u8 *arg0, s32 arg1);
void func_8005577C(s32 arg0);
void func_800557E4(s32 arg0);
void func_80055A34(void);
s32 func_80055A74(s32 arg0);
s32 Deck_FindFirstFreeTeamSlot(void);
void func_80055BF8(void);
u8 func_80055CCC(s32 arg0);
void func_80055DC4(s32 arg0, u8 arg1);
void func_80055F6C(void *arg0, s32 arg1);
s32 func_80056024(s32 arg0);
s32 func_800560F0(s32 arg0);
s32 func_80056184(void *arg0);
s32 func_800561E4(void);
s32 func_8005633C(void);


s32 func_80050D20(s32 arg0, s32 arg1);
void * func_80051138(s32 arg0);
void func_80051610(void *arg0, s32 arg1, s32 arg2);
s32 func_80051BF0(u32 arg0, void *arg1, s16 arg2);
void func_80052ECC(s32 arg0);
s32 func_80053B38(s32 arg0, s32 arg1, s32 arg2, u8 *arg3);
s32 func_80053F04(s32 arg0, s32 arg1, s32 arg2, u8 *arg3);
s32 func_80054E10(u16 *arg0);
void func_80055260(s32 arg0, s32 arg1);
void func_800555B4(s32 arg0);
void func_8005565C(s32 arg0);
s32 func_80055A9C(void *arg0, s32 arg1);
s32 func_80055B14(void *arg0, s32 arg1);
void func_80055EF0(void *arg0, s32 arg1);
s32 func_800562B8(s32 arg0);

#endif // _517E0_H_
