#ifndef _FRAGMENT24_H_
#define _FRAGMENT24_H_

#include "global.h"

typedef struct F82B00098_Entry {
    /* 0x0000 */ u8 unk_00; /* func_8005D8CC(port) */
    /* 0x0001 */ u8 unk_01; /* func_8005D92C(port) */
    /* 0x0002 */ u8 unk_02; /* func_8005D948(port); count of the 0x58-byte entries at 0x1C */
    /* 0x0003 */ u8 unk_03; /* func_8005DDD4(port) */
    /* 0x0004 */ u8 connected; /* bit `port` of func_800060E8's controller bits */
    /* 0x0005 */ u8 status; /* func_82B00020(entry) */
    /* 0x0006 */ u8 unk_06; /* func_800606F4(port) */
    /* 0x0007 */ u8 unk_07; /* never written by this function */
    /* 0x0008 */ u16 unk_08; /* first halfword of GbSave_GetTrainerIdAndName's buffer */
    /* 0x000A */ s8 name[0x12]; /* name string after that halfword, or a status message */
    /* 0x001C */ u8 unk_1C[US_JP(0x214, 0x1FC)]; /* deck entries, 0x58 bytes each, filled by Deck_ReadEntries */
    /* 0x0230 */ u8 unk_230[0x4B00]; /* per-deck copies, 0xC80 bytes each, filled by Icon_LoadForPokemon */
} F82B00098_Entry;

typedef struct F24State12450 {
    s16 state;
    s16 unk_02;
    u16 flags;
    s16 counter;
    s16 unk_08;
    s16 unk_0a;
    s16 unk_0c;
    s16 copied_values[3];
    s16 enabled[4];
} F24State12450;

typedef struct RuleFlag82B0128C {
    u32 unk_high : 5;
    u32 item_check : 1;
    u32 unk_low : 26;
} RuleFlag82B0128C;

typedef struct CupPanelFade { s16 active; s16 tick; } CupPanelFade;

typedef struct CupPanelInitState {
    s16 kind;
    s16 subtype;
    u16 flags;
    s16 state;
    u8 unknown_08[4];
    Vec2s slide_delta;
    Vec2s position;
    Vec2s entry_offset;
    Vec2s exit_offset;
    Vec2s entry_offsets[4];
    Vec2s exit_offsets[4];
    Vec2s base_position;
    u8 unknown_40[8];
    s16 width;
    s16 height;
    u8 unknown_4C[4];
    CupPanelFade fade;
} CupPanelInitState;

#pragma pack(1)
struct PackedWord82B01BB8 { s32 value; };
#pragma pack(0)

#pragma pack(1)
struct PackedUnsigned82B01BB8 { u32 value; };
#pragma pack(0)

typedef struct State02198 {
    s16 unk_00;
    s16 unk_02;
    u16 flags;
    s16 unk_06;
    u8 pad08[4];
    Vec2s delta;
    Vec2s pos;
    Vec2s a;
    Vec2s b;
    Vec2s a0[4];
    Vec2s b0[4];
    Vec2s poscopy;
    u8 pad40[8];
    s16 width;
    s16 height;
} State02198;

typedef struct unk_D_82B126A8 {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ u8 unk_04[0x6C];
} unk_D_82B126A8; // size = 0x70

#pragma pack(1)
#pragma pack(0)

#pragma pack(1)
#pragma pack(0)

typedef struct F24Menu {
    /* 0x000 */ s16 state;
    /* 0x002 */ s16 prevState;
    /* 0x004 */ u16 flags;
    /* 0x006 */ s16 counter;
    /* 0x008 */ s16 sel;
    /* 0x00A */ s16 unk_0A;
    /* 0x00C */ u8 unk_00C[0x250 - 0xC];
    /* 0x250 */ s16 listCount;
    /* 0x252 */ s16 itemCount;
    /* 0x254 */ u8 unk_254[0xB18 - 0x254];
    /* 0xB18 */ void *list[20];
    /* 0xB68 */ void *items[20];
} F24Menu;

/* Function prototypes */
s32 func_82B00020(u8 *arg0);
void func_82B00098(void);
void func_82B004FC(s32 arg0);
s32 func_82B0052C(void);
s32 func_82B0069C(void);
s32 func_82B006D8(s32 arg0, s32 arg1);
u32 func_82B00B78(void);
u32 func_82B00BE0(u32 arg0, s32 arg1);
void func_82B00E10(void);
void func_82B00EA4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
s16 func_82B01088(void);
s32 func_82B010BC(void);
s32 func_82B01130(void);
s32 TeamRules_ValidateSelection(s16 *per_mon, s16 *team_error, u8 *rules, s32 count, u8 *records);
void * func_82B018CC(void *arg0, s32 arg1);
void Panel_InitCupSelection(void *context);
void func_82B01BB8(void *arg0);
void func_82B01E0C(void *arg0);
void func_82B01F14(void *arg0);
void Panel_InitializeAlternatingSlide(void *context);
void func_82B024B4(State02198 *p);
void func_82B025E0(void *arg0);
void func_82B026E8(State02198 *arg0, s32 arg1, s32 arg2);
void func_82B0284C(u8 *arg0, u8 *arg1);
s32 func_82B02870(void);
s32 func_82B028CC(void);
void func_82B02ABC(void *arg0);
void func_82B02BA4(void *arg0);
void func_82B02CA0(void *arg0);
void func_82B02D84(void *arg0);
void func_82B02E50(void *arg0);
void func_82B02EDC(void *arg0);
void func_82B02F78(u8 *arg0);
void func_82B03688(u8 *arg0);
void func_82B0373C(void *arg0);
void func_82B038BC(void *arg0);
void func_82B03978(u8 *arg0);
void func_82B041C8(s32 arg0, s32 arg1, u8 *arg2, s32 arg3, s32 arg4);
void func_82B04430(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void func_82B044B8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void func_82B04558(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void func_82B0504C(void *arg0);
void func_82B0556C(void);
void func_82B055A0(void);
void func_82B0560C(void);
void func_82B05EF0(s32 arg0, s32 arg1, u16 arg2, s32 arg3, s32 arg4, s32 arg5);
void func_82B062BC(void);
void func_82B062F8(void *arg0, s32 arg1);
void func_82B0671C(void);
void func_82B06C98(void);
void func_82B072DC(void);
void func_82B07454(void);
void func_82B0760C(void);
void func_82B07960(void);
void func_82B07A5C(void);
void func_82B07AB4(void);
s32 func_82B07ABC(void);
void func_82B07BEC(void);
void func_82B07C88(void);
void func_82B084AC(void);
s32 func_82B084CC(void);
s32 func_82B084FC(void);
s32 func_82B08508(void);
s32 func_82B08514(void);


void func_82B002B8(u32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_82B00914(s32 arg0);
s32 func_82B00E34(s32 arg0);
void * func_82B00F14(s32 arg0);
s32 func_82B00F68(s32 arg0);
void func_82B01054(s32 arg0);
s32 func_82B011C0(s32 arg0, s32 arg1);
s32 func_82B01254(void *arg0, s32 arg1);
s32 func_82B0173C(s32 arg0, s32 arg1);
void * func_82B02800(s32 arg0, s32 arg1);
void func_82B02924(void *arg0, s32 arg1);
void func_82B029B8(u8 *arg0, s32 arg1);
void func_82B02A34(void *arg0, s32 arg1);
void func_82B0341C(u8 *arg0, s32 arg1);
void Panel_DrawHeadingAndOptions(u8 *panel, s32 animate);
void func_82B03934(s32 arg0, s32 arg1);
void func_82B05494(void *arg0, s32 arg1);
void func_82B05E3C(s32 arg0);
void func_82B05F60(void);
s32 func_82B060A0(s32 arg0);
void func_82B06360(s32 arg0);
void func_82B070B8(s32 arg0, s32 arg1);
void ImageFade_UpdateAndDraw(s32 skip_background);
void func_82B07F84(s32 arg0);


extern u8 D_82B12450[];

#endif // _FRAGMENT24_H_
