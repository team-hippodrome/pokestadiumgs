#ifndef _FRAGMENT84_H_
#define _FRAGMENT84_H_

#include "global.h"


typedef struct {
    u16 x;
    u16 y;
    s16 unk_04;
    s16 unk_06;
    s16 column;
    s16 row;
    s16 cursor;
    s8 text[32];
    u16 cap;
} Fragment84TextEntryState;


/* Function prototypes */
void ParticleGfx_SetPrimColor_fragment84(u8 r, u8 g, u8 b, u8 a);
void func_8FC00078(u16 arg0, u16 arg1, u16 arg2, u16 arg3);
void func_8FC000F4(s32 arg0, s32 arg1);
void func_8FC000F4_padding(void);
void func_8FC00138(s32 arg0, s32 arg1, s32 arg2);
void func_8FC001E8(void);
void func_8FC001E8_padding(void);
void func_8FC001E8_padding2(void);
void func_8FC001E8_padding3(void);
void func_8FC001E8_padding4(void);
void func_8FC001E8_padding5(void);
void Gfx_DrawTexturedFrame16(s16 x, s16 y, u16 width, u16 height);
void func_8FC00558(void);
void func_8FC0069C(void);
void func_8FC00774(void);
void func_8FC007E0(void);
void func_8FC0082C(u8 *item);
void func_8FC009C4(void);
void func_8FC00AC4(void);
void func_8FC00B68(void);
void func_8FC00F34(u8 *arg0, s32 arg1);
void func_8FC00F88(void);
void func_8FC00FD0(void);
void func_8FC00FF8(void *dst, volatile u8 index);
void func_8FC01068(void);
void func_8FC01408(void);
void func_8FC01530(void);
void func_8FC015AC(void);
s32 func_8FC019B8(void);
s32 func_8FC01E28(void);
void func_8FC01FBC(void);
void func_8FC01FC4(u8 *arg0);
void func_8FC02248(void);
void func_8FC0229C(void);
void func_8FC022F4(void);
void func_8FC0231C(s32 arg0);
s32 fragment84_main(s32 arg0, s32 arg1);


void func_8FC003F8(s16 x, s16 y, u16 width, u16 height, u8 r, u8 g, u8 b);
void func_8FC00E90(void);
void func_8FC0117C(void);
void func_8FC01288(void);
void func_8FC0135C(void);
void func_8FC01480(void);
void func_8FC015F8(u16 arg1);
void func_8FC01E9C(void);
void func_8FC02074(void);
void func_8FC02168(void);
void func_8FC021D0(void);


extern u8 D_8FC0C6FB;
extern Fragment84TextEntryState D_8FC0C768;

#endif // _FRAGMENT84_H_
