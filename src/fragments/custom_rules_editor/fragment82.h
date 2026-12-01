#ifndef _FRAGMENT82_H_
#define _FRAGMENT82_H_

#include "global.h"

typedef struct Fragment82DeckEntryFlags {
    u8 bit7 : 1;
    u8 bit6 : 1;
    u8 bit5 : 1;
    u8 bit4 : 1;
    u8 bit3 : 1;
    u8 bit2 : 1;
    u8 bits1_0 : 2;
} Fragment82DeckEntryFlags;

typedef struct Fragment82DeckEntry {
    u8 unk_00[20];
    u8 species_mask[32];
    u16 unk_34;
    u8 unk_36, unk_37;
    u16 unk_38;
    u8 unk_3A[6];
    Fragment82DeckEntryFlags flags;
    u8 unk_41[3];
} Fragment82DeckEntry;

typedef struct Fragment82StoredDeck {
    s8 name[20];
    u8 species_mask[32];
    u16 unk_34;
    u8 unk_36, unk_37;
    u16 unk_38;
    u8 unk_3A[6];
    u32 flags;
} Fragment82StoredDeck;

typedef struct Fragment82StoredDecks {
    u8 count, unk_01[3];
    Fragment82StoredDeck entries[8];
} Fragment82StoredDecks;

typedef struct Fragment82NameState {
    u8 kind;
    s8 selection, digit, secondary_selection;
    u8 unk_04[2], name_index, name_count;
    s8 names[9][20];
} Fragment82NameState;

typedef struct Fragment82SettingsFlagWord {
    u32 bits31_27 : 5;
    u32 flag26 : 1;
    u32 bits25_0 : 26;
} Fragment82SettingsFlagWord;

typedef char Fragment82SettingsFlagsSizeCheck[(sizeof(Fragment82SettingsFlagWord) == 4) ? 1 : -1];

typedef struct Fragment82SettingsFlagsToggle {
    u32 bits31_30 : 2;
    u32 flag29 : 1;
    u32 bits28_27 : 2;
    u32 flag26 : 1;
    u32 bits25_0 : 26;
} Fragment82SettingsFlagsToggle;

typedef struct Fragment82DeckMenuState {
    u8 kind;
    u8 selection;
    s8 digit, secondary_selection;
    u8 unk_04[2], name_index, name_count;
    s8 names[9][20];
    u8 unk_BC[4];
    s8 edit_name[0x40];
    Fragment82SettingsFlagsToggle settings;
} Fragment82DeckMenuState;

typedef struct Fragment82MenuLabels { u8 kind, selection, first_text, second_text; } Fragment82MenuLabels;

typedef struct Fragment82Rectangle { s16 x, y, width, height; } Fragment82Rectangle;

typedef struct Fragment82GlobalState {
    s16 x, y;
    u16 width, height;
} Fragment82GlobalState;

typedef struct Fragment82MenuRow {
    u8 kind, index;
    s16 start_x, start_y, delta_x, delta_y;
    u8 flags, phase, timer, unk_0D[3];
    void *data;
    s16 x, y;
    u16 width, height;
    u8 unk_1C[4];
    Color_RGBA8 primary, secondary;
} Fragment82MenuRow;

typedef struct {
    u32 a : 2;
    u32 bit29 : 1;
    u32 b : 2;
    u32 bit26 : 1;
    u32 rest : 26;
} Fragment82Flags;

typedef struct G82Group {
    s32 active;
    u8 flags;
    u8 present[6];
    u8 pad0B;
    u16 ids[6];
    u16 prev[6];
    u8 pad24[4];
    u8 img[6][0xC80];
} G82Group;

typedef struct G82Data {
    s16 scroll;
    u8 pad2[2];
    u16 value4;
    u8 pad6[6];
    s8 col;
    s8 row;
    s8 top;
    u8 padF[0x10E - 0xF];
    u8 start;
    u8 pad10F;
    G82Group groups[6];
} G82Data;

typedef struct { u8 pad0[2]; s16 value2; u8 pad4[2]; s16 value6; u8 pad8[2]; u8 flagsA; u8 valueB; u8 countC; u8 padD[7]; s16 output14; } Fragment82BaseRateState;

typedef struct { u8 pad0[6]; s16 value6; u8 pad8[2]; u8 flagsA; u8 valueB; u8 countC; u8 padD[7]; s16 output14; } Fragment82State;

typedef struct { u8 pad0[6]; s16 value6; u8 pad8[2]; u8 flagsA; u8 valueB; u8 countC; u8 padD[0x16]; u8 output23; } Fragment82RateState;

typedef struct { u8 pad0[2]; s16 value2; u8 pad4[2]; s16 value6; u8 pad8[2]; u8 flagsA; u8 valueB; u8 countC; u8 padD[7]; s16 output14; u8 pad16[2]; s16 value18; } Fragment82OffsetState;

/* Function prototypes */
void SpeciesMask_Invert_fragment82(u8 *mask);
s32 func_82D00158(u8 *arg0);
s32 func_82D002CC(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void DeckMenu_LoadEntries_fragment82(void);
void func_82D00444(void);
void func_82D00444_padding(void);
void func_82D0049C(void);
void func_82D006B8(void);
void DeckEntry_InitDefaults_fragment82(Fragment82DeckEntry *entry);
s32 MenuName_HasNonspace_fragment82(char *text);
void DeckName_CommitEdit_fragment82(void);
void DeckMenu_HandleSettingsInput_fragment82(void);
void func_82D00C34(void);
s32 func_82D010F4(void);
void func_82D01590(void);
void DeckMenu_EditBoundedValue_fragment82(void);
void func_82D019D8(void);
void func_82D01AAC(void);
void func_82D01D68(void);
void func_82D01E4C(void);
void func_82D01EB8(void);
void func_82D0201C(void);
void DeckMenu_SwapEntries_fragment82(void);
void func_82D022D0(void);
void func_82D023AC(void);
void func_82D0265C(void);
void DeckMenu_DispatchState_fragment82(void);
void func_82D0284C(void);
void func_82D028B8(void);
s32 fragment82_main(s32 arg0, s32 arg1);
void ParticleGfx_SetPrimColor_fragment82(u8 r, u8 g, u8 b, u8 a);
void func_82D02AC8(u16 arg0, u16 arg1, u16 arg2, u16 arg3);
void func_82D02C98(void);
void func_82D02D00(void);
void func_82D02DA8(void *arg0);
void func_82D02F78(s16 x, s16 y, u16 width, u16 height);
void func_82D03144(s16 x, s16 y, u16 width, u16 height);
void func_82D03324(s16 arg0, s16 arg1, s32 arg2);
void func_82D03380(s16 x, s16 y, u16 width);
void func_82D03598(s16 x, s16 y, u16 width, u16 height);
void func_82D03778(s16 x, s16 y, u16 width, u16 height);
void func_82D0396C(s16 arg0, s16 arg1, u16 arg2, u16 arg3);
void func_82D039E4(s16 arg0, s16 arg1, u16 arg2, u16 arg3);
void func_82D03A5C(s16 arg0, s16 arg1, u16 arg2, f32 arg3);
void func_82D03CC0(Fragment82MenuRow *row);
void func_82D049A0(void *arg0);
void func_82D04B84(void *arg0);
void func_82D04C44(void *arg0);
void func_82D04DC8(Fragment82MenuRow *row);
void func_82D0599C(void *arg0);
void func_82D05BD8(u8 *row);
void func_82D05CF4(Fragment82BaseRateState *arg0);
void func_82D05D74(u8 *arg0);
void func_82D05E38(Fragment82State *arg0);
void func_82D05EB4(Fragment82RateState *arg0);
void func_82D05F30(u8 *arg0);
void func_82D06040(u8 *arg0);
void func_82D06150(u8 *arg0, Fragment82Rectangle *from, Fragment82Rectangle *to, u8 duration);
void func_82D062CC(u8 *arg0);
void func_82D06300(u8 *arg0);
void func_82D06334(u8 *arg0);
void func_82D06368(u8 *arg0);
void func_82D0639C(u8 *arg0);
void func_82D06488(Fragment82OffsetState *arg0);
void func_82D06514(u8 *arg0);
void func_82D065C0(u8 *arg0);
void func_82D067A0(u8 *row);
void func_82D068F0(Fragment82MenuRow *row, s32 delay);
void func_82D0697C(Fragment82MenuRow *row, s32 delay);
void func_82D06CC0(Fragment82MenuRow *row);
void func_82D06D50(void);


void func_82D00020(u8 arg0);
s32 func_82D00030(u8 *arg0, u8 arg1);
void func_82D000A0(u8 *arg0, u8 arg1);
void MenuSelection_StepSkipping_fragment82(s8 *selection, u8 first, u8 last, u8 skip);
void func_82D00590(u8 arg0);
void func_82D0087C(void);
void func_82D0125C(void);
void func_82D023EC(void);
void func_82D027D4(void);
void func_82D02B44(s16 x, s16 y, u16 width, u16 height);
void func_82D02D5C(s16 arg0, s16 arg1, u16 arg2, u16 arg3);
void func_82D03830(s16 arg0, s16 arg1, u16 arg2, u16 arg3);
void func_82D03BEC(s16 arg0, s16 arg1, u16 arg2);
void func_82D05C90(void);
void func_82D068A0(void);
void func_82D06B34(u8 index, u8 phase, s32 delay);


extern u8 D_82D2382A;
extern u8 D_82D23D84;
extern u16 D_82D23D88;

#endif // _FRAGMENT82_H_
