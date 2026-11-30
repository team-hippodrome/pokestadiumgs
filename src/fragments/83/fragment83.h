#ifndef _FRAGMENT83_H_
#define _FRAGMENT83_H_

#include "global.h"

typedef struct Fragment83OrderState {
    /* 0x000 */ u8 unk_000;
    /* 0x001 */ u8 unk_001;
    /* 0x002 */ u8 unk_002;
    /* 0x003 */ u8 unk_003;
    /* 0x004 */ s16 unk_004;
    /* 0x006 */ s16 unk_006;
    /* 0x008 */ s16 unk_008;
    /* 0x00A */ u8 unk_00A[0x42];
    /* 0x04C */ u8 order[0xFC];
    /* 0x148 */ u8 unk_148[4];
} Fragment83OrderState; // size = 0x14C

#ifdef VERSION_US

typedef struct unk_D_82C04C38_rect {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
    /* 0x4 */ s16 width;
    /* 0x6 */ s16 height;
} unk_D_82C04C38_rect; // size = 0x8

typedef struct unk_D_82C04C38_entry {
    /* 0x000 */ unk_D_82C04C38_rect rect;
    /* 0x008 */ u8 unk_008[452];
} unk_D_82C04C38_entry; // size = 0x1CC

typedef struct unk_D_82C04C38 {
    /* 0x000 */ u8 unk_000;
    /* 0x001 */ u8 mode;
    /* 0x002 */ s8 row;
    /* 0x003 */ u8 unk_003[9];
    /* 0x00C */ unk_D_82C04C38_rect panelRect;
    /* 0x014 */ u8 unk_014[0x200];
    /* 0x214 */ unk_D_82C04C38_entry entries[1];
} unk_D_82C04C38;

typedef struct Fragment83GridPage {
    /* 0x0000 */ u32 used;      // zero: the page's cell images and labels are skipped
    /* 0x0004 */ u8 mask;       // bit n set: column n uses fill color D_82C04918 (if slot[n] != 0)
    /* 0x0005 */ u8 slot[6];    // passed to func_800647C8 for each column's label
    /* 0x000B */ u8 unk_00B;
    /* 0x000C */ u16 ids[6];    // per-column image id, loaded into tex[n] by func_8004D878
    /* 0x0018 */ u16 loaded[6]; // id currently held in tex[n]
    /* 0x0024 */ u8 unk_024[4];
    /* 0x0028 */ u8 tex[6][0xC80];
} Fragment83GridPage; // size = 0x4B28

typedef struct { s32 a; s32 b; } Blob8;

typedef struct { u8 pad[0x40]; s32 unk40; } Unk82C03F40;

#endif


/* Function prototypes */
#ifdef VERSION_US
void ParticleGfx_SetPrimColor_fragment83(u8 r, u8 g, u8 b, u8 a);
void func_82C00078(u8 *arg0, u8 arg1);
void func_82C0012C(s32 arg0);
void func_82C002B8(u8 *arg0);
void func_82C002EC(s16 arg0, s16 arg1, u16 arg2, u16 arg3);
#endif
void func_82C003B4(void);
#ifdef VERSION_US
void func_82C003BC(u16 arg0, u16 arg1);
void func_82C003F8(s16 arg0, s16 arg1, u16 arg2, u16 arg3);
void func_82C00444(s16 arg0, s16 arg1, u16 arg2, u16 arg3);
void func_82C009F8(s16 arg0, s16 arg1, u16 arg2, u16 arg3);
void func_82C00A70(s16 arg0, s16 arg1, u16 arg2, u16 arg3);
void func_82C00AE8(s16 arg0, s16 arg1, u16 arg2, f32 arg3);
void func_82C02328(void);
void func_82C02390(void *arg0, void *arg1, s8 arg2);
void func_82C0273C(void);
void func_82C02950(void);
void func_82C0298C(void);
void func_82C02B30(void);
void func_82C02B84(void);
u16 func_82C03134(void);
void func_82C034C8(void);
void func_82C03524(void);
void func_82C03574(void);
void func_82C0423C(void);
void func_82C04350(void);
void func_82C0458C(void);
void func_82C04778(void);
s32 fragment83_main(void *arg0, s32 arg1);
#endif

#endif // _FRAGMENT83_H_
