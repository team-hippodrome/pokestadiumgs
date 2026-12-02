#ifndef _FRAGMENT46_H_
#define _FRAGMENT46_H_

#include "global.h"
#include "geo.h"

typedef struct { s16 key; u8 pad2[2]; s32 value; u8 pad8[8]; } Fragment46LookupEntry;

typedef struct {
    u32 x;
    u32 y;
    u32 z;
} Triple32;

typedef struct { s16 unk0; s16 variant; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; u8 tail[4]; } Fragment46Record;

typedef struct {
    s16 unk0;
    u8 pad_2[2];
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    u8 pad_24[4];
} Record28;

typedef struct { u8 pad0[0x20]; void *unk20; u8 pad24[4]; u8 unk28; u8 pad29[3]; u32 unk2C; } Fragment46Owner028F8;

typedef struct { u16 unk0; u8 pad2[2]; void *unk4; } State028F8;

typedef struct {
    s32 unk0;
    s32 unk4;
} Fragment46Entry;

typedef struct {
    u8 pad0[2];
    s16 saved;
    u8 pad4[4];
    Fragment46Entry *result;
    u8 tail[4];
} Fragment46SearchLocals16;

/* Function prototypes */
void func_8AE00040(void);
void func_8AE000C8(void);
void func_8AE0014C(void);
void func_8AE001D4(void);
void func_8AE00230(s32 arg0);
s32 func_8AE002AC(s32 arg0, SceneDirectionalLight *arg1);
s32 func_8AE00314(s32 arg0, SceneDirectionalLight *arg1);
void func_8AE003F8(void);
void func_8AE0043C(void);
void Fragment46_BuildLookupMatrices(void);
void func_8AE00C94(u8 arg0, u8 arg1, u8 arg2);
void func_8AE00CBC(f32 arg0);
Fragment46LookupEntry * func_8AE00E54(s16 arg0);
s32 func_8AE00F24(void);
u8 * func_8AE00F84(u8 *arg0, u8 arg1);
s32 func_8AE01164(void *arg0, u8 *arg1, s32 arg2);
s32 func_8AE011E0(void *arg0, u8 *arg1);
s32 func_8AE01248(void *arg0, u8 *arg1);
s32 func_8AE012B0(s32 arg0, u8 *arg1);
s32 func_8AE01334(void *arg0, u8 *arg1);
void func_8AE01394(void);
s32 Fragment46_CollectRecordData(u8 *arg0, s16 arg1, s16 arg2);
s32 Fragment46_RefreshSavedSelection(void);
void func_8AE01EA4(void);
void func_8AE01F74(void);
s32 func_8AE02868(s32 arg0, void *arg1);
s32 func_8AE028B0(s32 arg0, void *arg1);
s32 func_8AE028F8(s32 arg0, Fragment46Owner028F8 *arg1);
void func_8AE029D0(void);
s32 func_8AE03214(s16 arg0);
void func_8AE038DC(s32 arg0, s32 arg1, void *arg2);
void func_8AE03D94(void);
void func_8AE04470_padding(void);
void func_8AE04478(void);
void func_8AE04EB8(s32 arg0, s32 arg1);
void func_8AE04FA8(s16 *arg0, s16 arg1, s16 arg2);
void func_8AE050AC(s32 arg0, s16 arg1, s16 arg2);
void func_8AE0575C(void *arg0);
void Fragment46_UpdateSelectionVisibility(void);
void func_8AE05910(s16 arg0);
void func_8AE05964(void);
void func_8AE059A8(void *arg0, void *arg1);
void func_8AE05B1C(void);
Fragment46LookupEntry * func_8AE05B24(void);
Fragment46Entry * func_8AE05BF0(void);
void func_8AE06118(void);
void * func_8AE06198(s32 arg0, s32 arg1, u16 arg2);
s32 func_8AE0626C(s32 arg0, s32 arg1);


void Fragment46_PlaySound(s32 sound);
void func_8AE00380(void);
void func_8AE004C0(Fragment46LookupEntry *arg0, Mtx *arg1, Mtx *arg2, u8 arg3);
s32 func_8AE00C1C(s32 arg0);
s32 func_8AE00CC8(s32 arg0);
s32 func_8AE00FC4(u8 *arg0, s32 arg1);
void * func_8AE01564(s16 arg0, s16 arg1);
s32 func_8AE015C4(s16 arg0, s16 arg1);
void Fragment46_FindNeighborVariants(s16 arg0, s16 arg1);
s16 func_8AE017A4(s16 arg0);
void func_8AE018C4(s16 arg0, s32 arg1);
void func_8AE019A0(s16 arg0, s32 arg1);
void func_8AE01A90(s16 arg0, s32 arg1);
void func_8AE01B88(s16 arg0, s32 arg1);
void func_8AE01CCC(s16 arg0, s32 arg1);
void func_8AE01DC0(s16 arg0, s32 arg1);
void Fragment46_InitializeSelection(void);
s32 func_8AE02398(s32 arg0, void *arg1);
s32 func_8AE02470(s32 arg0, void *arg1);
s32 func_8AE02568(s32 arg0, void *arg1);
s32 func_8AE026C8(s32 arg0, void *arg1);
void func_8AE027B0(s32 arg0, void *arg1, u16 *arg2, void *arg3, s32 arg4);
void Fragment46_DrawVariantDetails(s32 arg0, s32 arg1, u8 *arg2, s32 arg3);
void func_8AE035BC(s32 arg0, s32 arg1, u8 *arg2);
void Fragment46_DrawCategoryDetails(s32 arg0, s32 arg1, u8 *arg2);
void Fragment46_DrawRecordRange(s32 arg0, s32 arg1, u8 *arg2);
void func_8AE04618(s16 arg0, s16 arg1, s16 w, s16 h);
void func_8AE04BFC(s32 arg0, s32 arg1, u16 arg2);
void Fragment46_DrawSelectionFrame(void);
Fragment46LookupEntry * func_8AE0559C(s16 arg0);
s16 func_8AE0566C(s16 arg0);
void Fragment46_HandleSelectionInput(void);


extern Fragment46LookupEntry D_8AE08508[];
extern Triple32 D_8AE098B8;
extern Triple32 D_8AE098C8;
extern s32 D_8AE098E8;
extern s32 D_8AE098EC;
extern s32 D_8AE098F0;

/* Accessed through D_8AE084BC in fragment pokedex_area_map; fields are the offsets those accesses use. */
typedef struct unk_D_8AE084BC {
    /* 0x00 */ char unk_00[0x34];
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
} unk_D_8AE084BC;
extern unk_D_8AE084BC *D_8AE084BC;

#endif // _FRAGMENT46_H_
