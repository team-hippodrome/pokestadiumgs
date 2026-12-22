#ifndef _FRAGMENT20_H_
#define _FRAGMENT20_H_

#include "global.h"

typedef struct {
    u8 unk_00[0x74];
    s8 sides[4];
    s8 members[8];
    s16 pairs[2][2];
    s16 selection;
} Func826002BCState;

typedef struct {
    s16 count;
    s8 owners[2];
    u8 unk_04[2];
    u8 flag;
    u8 unk_07[US_JP(0x421, 0x3F1)];
} Func826002BCDescriptor;

typedef struct {
    u8 unk_00[0x58];
    s16 defaults[22][2];
    Func826002BCDescriptor descs[2];
} Func826002BCContext;

typedef struct { u8 pad_00[4]; void *unk_04; } Func82615340StateX;

typedef struct {
    u8 species;
    u8 unk_01[7];
    u32 experience;
    u16 hp_stat_exp;
    u16 attack_stat_exp;
    u16 defense_stat_exp;
    u16 speed_stat_exp;
    u16 special_stat_exp;
    u16 dvs;
    u8 unk_18[5];
    u8 level;
    u8 unk_1E[8];
    u16 current_hp;
    u16 maximum_hp;
    u8 unk_2A[US_JP(46, 42)];
} RecordSelectionWorkingEntry;

typedef struct {
    s8 owners[4];
    u8 unk_04[2];
    s8 metadata_layout;
    u8 unk_07;
    u16 mode_flags;
    u8 unk_0A[126];
    s16 selection;
    u8 unk_8A[6];
    RecordSelectionWorkingEntry groups[4][6];
} RecordSelectionWorkingGrid;

typedef char RecordSelectionWorkingEntrySize[sizeof(RecordSelectionWorkingEntry) == US_JP(88, 84) ? 1 : -1];

typedef char RecordSelectionWorkingGridSize[sizeof(RecordSelectionWorkingGrid) == US_JP(2256, 2160) ? 1 : -1];

typedef struct {
    u8 bytes[24];
} RecordPartyPackedPokemon;

typedef struct {
    u8 metadata[4];
    u8 count;
    u8 unk_05[3];
    RecordPartyPackedPokemon pokemon[6];
} RecordPartyPackedRow;

typedef char RecordPartyPackedRowSize[sizeof(RecordPartyPackedRow) == 152 ? 1 : -1];

typedef struct {
    s16 count;
    s8 owners[2];
    s8 member_sizes[2];
    u8 unk_06[2];
    RecordSelectionWorkingEntry entries[12];
} RecordSelectionPartyDescriptor;

typedef char RecordSelectionPartyDescriptorSize[sizeof(RecordSelectionPartyDescriptor) == US_JP(1064, 1016) ? 1 : -1];

typedef struct {
    s8 owners[4];
    u8 unk_04[2];
    s8 metadata_layout;
    u8 unk_07;
    u16 mode_flags;
    u8 unk_0A[126];
    s16 selection;
    u8 unk_8A[6];
} RecordSelectedPartyHeader;

typedef char RecordSelectedPartyHeaderSize[sizeof(RecordSelectedPartyHeader) == 144 ? 1 : -1];

typedef struct {
    s8 *owners;
    u8 unk_04[8];
    u8 *table;
} RecordTextCopyContext;

typedef struct {
    u8 unk_00[136];
    s16 selection;
} RecordTextSelectionView;

typedef struct {
    u8 unk_00[52];
    s8 text[12];
    u8 unk_40[US_JP(24, 20)];
} RecordTextEntry88;

typedef struct {
    u8 unk_00[144];
    RecordTextEntry88 groups[4][6];
} RecordTextGridState;

typedef char RecordTextEntrySizeCheck[sizeof(RecordTextEntry88) == US_JP(88, 84) ? 1 : -1];

typedef char RecordTextGridSizeCheck[sizeof(RecordTextGridState) == US_JP(2256, 2160) ? 1 : -1];

typedef struct PokeIconList44300 PokeIconList44300Extern;

typedef struct { s16 width; s16 height; } RecordSelectionTextSize;

typedef struct {
    u8 pad_00[8];
    u16 unk_08;
    s16 unk_0A;
    u8 pad_0C[0x7C];
    s16 unk_88;
} Func826028E0StateX;

typedef struct Mon_82602FE8 {
    /* 0x00 */ u8 unk_00[0x2E];
    /* 0x2E */ u16 hp;
    /* 0x30 */ u8 unk_30[US_JP(0x28, 0x24)];
} Mon_82602FE8; // size = 0x58

typedef struct Hdr_82602FE8 {
    /* 0x00 */ s16 count;
    /* 0x02 */ u8 unk_02[2];
    /* 0x04 */ s8 sizes[1];
} Hdr_82602FE8;

typedef struct PokeIconList44300 PokeIconList44300;

typedef char RecordSelectionTextDimensionsSize[sizeof(RecordSelectionTextSize) == 4 ? 1 : -1];

typedef struct {
    s16 index;
    s16 unk_02;
    s16 count;
    s16 unk_06;
    f32 step;
    Vec2f velocity;
    Vec2f points[256];
} RecordTrail;

typedef char RecordTrailSize[sizeof(RecordTrail) == 2068 ? 1 : -1];

typedef struct Func82604D40Pair {
    s16 unk_00;
    s16 unk_02;
} Func82604D40Pair;

typedef struct unk_func_8260F108 {
    s16 state, alpha, timer, selection, stopped;
    u8 unk_0A[2];
    u32 phase, speed;
    Func82604D40Pair position, origin, target;
} unk_func_8260F108;

typedef struct unk_func_82604C98 {
    s16 unk_00;
    s16 unk_02;
    s16 unk_04;
} unk_func_82604C98;

typedef struct Func82604D40Desc {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ u16 unk_04;
    /* 0x06 */ u8 unk_06[0xA];
    /* 0x10 */ Func82604D40Pair unk_10;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ Func82604D40Pair unk_18;
    /* 0x1C */ u8 unk_1C[8];
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ s16 unk_26;
    /* 0x28 */ u8 unk_28[8];
    /* 0x30 */ s16 unk_30[2];
} Func82604D40Desc;

typedef struct unk_func_82605110 {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ u16 unk_04;
    /* 0x06 */ u8 unk_06[0xA];
    /* 0x10 */ Func82604D40Pair unk_10;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ Func82604D40Pair unk_18;
    /* 0x1C */ u8 unk_1C[8];
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ s16 unk_26;
    /* 0x28 */ u8 unk_28[8];
    /* 0x30 */ s16 unk_30[2];
    /* 0x34 */ s16 unk_34[2][2];
    /* 0x3C */ s16 unk_3C[2];
} unk_func_82605110;

typedef struct {
    s16 unk_00;
    s16 unk_02;
    u16 unk_04;
    u8 unk_06[0xA];
    Func82604D40Pair unk_10;
    s16 unk_14;
    s16 unk_16;
    Func82604D40Pair unk_18;
    u8 unk_1C[8];
    s16 unk_24;
    s16 unk_26;
    s16 unk_28;
    s16 unk_2A;
    s16 unk_2C;
    s16 unk_2E;
    s16 unk_30[2];
} unk_desc_826057A8;

typedef struct {
    s16 unk_00;
    s16 unk_02;
    s16 unk_04;
    s16 unk_06;
    u8 *unk_08;
} unk_out_826057A8;

typedef struct {
    u8 *unk_00;
    u8 unk_04[8];
    u8 *unk_0C;
    u8 unk_10[8];
    s16 unk_18[0x10];
    s16 unk_38[0x10];
} unk_res_826057A8;

typedef struct { u8 pad[0x1C]; u8 q[4][0x16]; } QT;    /* state + 0x1C, 4 x 0x16 */

typedef struct { u8 pad[0xB0]; u8 r[4][US_JP(0x428, 0x3F8)]; } RT;   /* root + 0xB0, 4 x 0x428, JP 0x3F8 */

typedef struct { u8 pad[4]; u8 e[8][0x98]; } VT;       /* tbl + 4, 8 x 0x98 */

typedef struct { u8 pad[0x18]; s16 v[8]; } NT;         /* root + 0x18, 8 x s16 */

typedef struct { u8 pad[0x74]; s8 f[4]; } ST;          /* state + 0x74, 4 x s8 */

typedef struct { s8 f[4]; } ZT;                        /* state + 0, 4 x s8 */

typedef struct { u8 pad[US_JP(0x8D0, 0x870)]; u8 m[4][12]; } MT;     /* state + 0x8D0, 4 x 12 */

typedef struct {
  s16 unk_00;
  s16 unk_02;
  s16 unk_04;
  s16 unk_06;
  s16 unk_08;
  s16 unk_0A;
} Entry5FE4;

typedef struct {
  u16 unk_00;
  s16 unk_02;
  s16 unk_04;
  s16 unk_06;
  Entry5FE4 *unk_08;
} Head5FE4;

typedef struct { s16 w; s16 h; } Extent063AC;

typedef struct { s16 a; s16 b; } Pair16_6548;

typedef struct {
    s16 f0; s16 f2; u16 f4; s16 f6; s16 f8; s16 fA; s16 fC; s16 fE;
    Pair16_6548 f10; Pair16_6548 f14; Pair16_6548 f18;
    s16 f1C; s16 f1E; s16 f20; s16 f22; s16 f24; s16 f26;
} Rec6548;

typedef struct List_82606B28 {
    s16 unk_0;
    s16 sel;
    s16 count;
    s16 limit;
    s16 active;
    s16 vals[1];
} List_82606B28;

typedef struct Self_82606B28 {
    s16 unk_0;
    s16 unk_2;
    s16 unk_4;
    s16 unk_6;
    s16 unk_8;
} Self_82606B28;

typedef struct unk_func_82607790 {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02[2];
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A[5];
    /* 0x14 */ Func82604D40Pair unk_14;
    /* 0x18 */ s16 unk_18[2];
    /* 0x1C */ Func82604D40Pair unk_1C;
    /* 0x20 */ Func82604D40Pair unk_20;
    /* 0x24 */ s16 unk_24[7];
    /* 0x32 */ s16 unk_32;
} unk_func_82607790;

typedef struct unk_func_8260850C {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ s16 unk_26;
} unk_func_8260850C;

typedef struct unk_func_8260DB98 {
    /* 0x00 */ u8 unk_00[0x04];
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ u8 unk_06[0x06];
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ u8 unk_0E[0x06];
    /* 0x14 */ s16 unk_14;
} unk_func_8260DB98;

typedef struct unk_func_8260DD84 {
    /* 0x00 */ u8 unk_00[0x16];
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ s16 unk_18;
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ s16 unk_1C;
    /* 0x1E */ s16 unk_1E;
    /* 0x20 */ Entry5FE4 unk_20[40];
} unk_func_8260DD84;

typedef struct {
    u8 unk_00[0x32];
    s16 unk_32;
} unk_func_8260E03C;

typedef struct LayoutEntry8261A490 {
    /* 0x0 */ s16 type;
    /* 0x2 */ s16 index;
    /* 0x4 */ s16 offset;
} LayoutEntry8261A490; // size = 0x6

typedef struct State8261A490 {
    /* 0x0000 */ s16 mode;
    /* 0x0002 */ s16 unk_02;
    /* 0x0004 */ u16 unk_04;
    /* 0x0006 */ u8 pad06[0x12 - 0x6];
    /* 0x0012 */ s16 unk_12;
    /* 0x0014 */ s16 unk_14;
    /* 0x0016 */ s16 unk_16;
    /* 0x0018 */ union { u8 pad18[0x38 - 0x18]; struct { s16 unk_18; s16 unk_1A; s16 unk_1C; }; };
    /* 0x0038 */ s16 unk_38[24];
    /* 0x0068 */ u8 *unk_68[24];
    /* 0x00C8 */ s32 unk_C8[2];
    /* 0x00D0 */ s32 unk_D0[16];
    /* 0x0110 */ u8 *unk_110;
    /* 0x0114 */ s16 unk_114[(0x3544 - 0x114) / 2];
    /* 0x3544 */ LayoutEntry8261A490 layout[8];
} State8261A490;

typedef struct Sub826 {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ u8 pad2[4];
    /* 0x06 */ u8 unk6;
    /* 0x07 */ u8 pad7;
    /* 0x08 */ u8 unk8;
    /* 0x09 */ u8 pad9[US_JP(0x58, 0x54) - 0x9];
} Sub826; // size = 0x58

typedef struct Rec826 {
    /* 0x000 */ Sub826 unk0[12];
    /* 0x420 */ u8 pad420[8];
} Rec826; // size = 0x428

typedef struct Root826 {
    /* 0x00 */ u8 *unk0;
    /* 0x04 */ u8 *unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ u8 pad16[0xB0 - 0x16];
    /* 0xB0 */ Rec826 unkB0[4];
} Root826;

/* Function prototypes */
void func_82600020(u8 *arg0);
void func_826002BC(Func826002BCContext *arg0);
s32 func_826003BC(s32 arg0, void *arg1);
void func_826007E4(void);
s32 func_82600838(s32 arg0);
void func_826009A0(void);
void RecordSelection_ChooseSortedIndices(s32 *output, s32 draw_count, s32 pool_count);
void func_82600CF4(void *arg0);
void RecordSelection_PrepareTwoParties(u8 *context, s32 randomize);
void RecordSelection_LoadLevelMatchedParties(u8 *context);
void RecordSelection_InitializePartyRecords(u8 *context, s32 enabled, s32 suppress_unassigned_flag, s32 profile, s32 update_history);
void RecordSelection_LoadSelectedParties(u8 *context, s32 load_records);
void func_82601824(void *arg0);
void func_826018BC(void *arg0);
void RecordText_CopyUnassignedEntries(void *arg0);
void RecordNames_LoadFourSlots(u8 *context, s32 override_names);
void RecordNames_FormatTwoSlots(u8 *context);
void RecordNames_LoadTwoSlots(u8 *context);
void RecordNames_LoadSelectedOrDefaultSlots(u8 *context);
void RecordText_SelectAndMeasure(void *context, u8 records[][152]);
void func_82602888(void);
void func_826028E0(Func826028E0StateX *arg0);
s32 func_82602930(s32 arg0);
void func_82602A0C(void);
void RecordNames_LoadUnassignedFourSlots(u8 *context);
void RecordNames_LoadTwoSlotsOptionalDefaults(u8 *context, s32 use_defaults);
void RecordNames_LoadSelectedOrDefaultPair(u8 *context);
void func_82602E14(void *arg0);
s32 func_82602FE8(void *arg0);
void RecordSelection_InitializeDisplayContext(u8 *context);
void func_82603684(void);
void func_826036DC(void *arg0);
void func_826037BC(void *arg0);
s32 RecordOwners_AnyUnassigned(void);
void RecordSelection_RunPhaseLoop(void);
void func_82603A90(s16 *arg0);
s16 * func_82603A9C(s16 *arg0, s32 arg1);
void TrailEffect_Advance(RecordTrail *arg0, s32 arg1);
s32 TrailEffect_Initialize(void);
s32 TrailEffect_DrawAll(void);
s32 func_826046D0(s32 arg0, s32 arg1);
s32 func_82604720(s32 *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_826047C4(s32 arg0, s32 arg1);
s32 func_82604814(s32 *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_826049A0(s32 *arg0, s32 arg1);
s32 func_82604A78(s32 *arg0, s32 arg1, s32 arg2, s32 arg3);
void * func_82604C40(s32 arg0, s32 arg1, void *arg2, s32 arg3);
void func_82605110(void *arg0, void *arg1);
void func_82605218(void *arg0, void *arg1);
void func_826053A4(void *arg0, void *arg1);
void func_826057A8(void *arg0, void *arg1);
void func_82605908(void *arg0, void *arg1);
void func_82605E04(void *arg0, void *arg1);
void func_82605EF4(void *arg0, void *arg1);
void func_826063AC(void *arg0, void *arg1);
void func_82606548(void *arg0, void *arg1);
void func_8260675C(u8 *arg0);
void func_82606784(u8*a0,s32 a1,s32 a2,s32 a3);
void func_82606B28(Self_82606B28 *arg0);
void func_82606CE8(u8 *arg0);
Entry5FE4* func_82606E90(Entry5FE4* arg0);
void func_82606EC8(u8 *arg0);
void func_82607790(unk_func_82607790 *arg0);
void func_826078B4(void *arg0);
void func_82607AA0(s16 *arg0);
void func_82607B74(void *arg0);
void func_82608054(u8 *arg0, u8 *arg1, s32 arg2);
void func_82608270(Color_RGB8 *arg0, Color_RGB8 *arg1, s32 arg2);
void func_82609584(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_82609730(void *arg0, s32 arg1);
void func_82609938(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void func_8260BBA8(void *arg0, s32 arg1);
void func_8260BD50(u8 *arg0, s32 arg1);
void func_8260BE24(u8 *arg0, s32 arg1);
void func_8260C7D4(void *arg0, s32 arg1);
void func_8260C988(void *arg0, s32 arg1);
void func_8260CC24(u8 *arg0, s32 arg1, s32 arg2);
s32 func_8260D3F4(s32 arg0, s32 arg1, s32 arg2);
void func_8260D440(void *arg0, s32 arg1);
void func_8260E03C(u8 *arg0, s32 arg1);
void func_8260E140(u8 *arg0, s32 arg1);
void func_8260E1B4(void *arg0, s32 arg1, s32 *arg2, s32 *arg3, s32 arg4);
void func_8260E2C4(void *arg0, s32 arg1);
void func_8260E398(void *arg0, s32 arg1);
void func_8260F0DC(u8 *arg0);
void func_8260F108(unk_func_8260F108 *state);
void func_8260F4E4(void *arg0);
s32 func_8260F7FC(s32 arg0);
s32 func_82610D14(void);


void func_826005FC(void);
void func_82600A40(s32 *output, s32 draw_count, s32 pool_count);
s32 func_82603870(s32 arg0);
void func_82603D70(RecordTrail *arg0, s32 arg1, s32 arg2);
s32 func_82604390(s32 arg0);
void func_826043F8(s16 *arg0, s16 *arg1, s32 arg2, s32 arg3);
void func_82604628(s16 *arg0, s32 arg1, s32 arg2);
s16 * func_82604C08(s16 *arg0, s32 arg1);
s32 func_82604C98(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_82604CF0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_82604D40(void *arg0, void *arg1);
s32 func_826058CC(s32 arg0);
void func_82605FE4(void *arg0, void *arg1);
void func_826065B0(void *arg0, void *arg1, s32 arg2, s32 arg3);
void func_82607734(void *arg0, s32 arg1);
void func_82607BF4(s32 arg0, u8 *arg1, u8 *arg2, s32 arg3, s32 arg4);
void func_82607E40(u8 *arg0, u8 *arg1, u8 *arg2, u8 *arg3, s32 arg4);
void func_826082C0(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3);
void func_8260850C(u8 *arg0, s32 arg1);
void func_8260899C(u8 *arg0, s32 arg1);
void func_82608C1C(u8 *arg0, s32 arg1);
void func_82608EC4(u8 *arg0, s32 arg1);
void func_826090F4(u8 *arg0, s32 arg1);
void func_8260933C(u8 *arg0, s32 arg1);
void func_82609868(void *arg0, s32 arg1, s32 arg2);
void func_82609A88(void *arg0, s32 arg1);
void func_82609D84(void *arg0, s32 arg1);
void func_8260A0B8(void *arg0, s32 arg1);
void func_8260A6B4(void *arg0, s32 arg1);
void func_8260AF30(void *arg0, s32 arg1);
void func_8260B424(void *arg0, s32 arg1);
void func_8260B8CC(s32 x, s32 y, s32 width, s32 height);
void func_8260BEF4(u8 *arg0, s32 arg1);
void func_8260C2B0(u8 *arg0, s32 arg1);
void func_8260D820(u8 *arg0, s32 arg1);
void func_8260DB98(u8 *arg0, s32 arg1);
void func_8260DD84(u8 *arg0, s32 arg1);
void func_8260E4A8(void *arg0, s32 arg1);
void func_8260E684(void *arg0, s32 arg1);
void func_8260EA60(void *arg0, s32 arg1);
void func_8260ED40(void *arg0, s32 arg1);
void func_8260F084(void *arg0, s32 arg1);
s32 func_8260F49C(s32 arg0, s32 arg1);
s32 func_8260F6C8(void *arg0, void **arg1, s32 arg2);
s32 func_8260F7C4(s32 arg0, s32 arg1);
s32 func_826101B4(s32 arg0);
s32 func_82610C84(s32 arg0, s32 arg1);
void func_826119DC(void *arg0_);
void func_82611D44(u8 *a);
void func_826123B0(void *arg0);
void func_826127A4(void *arg0);
void func_826129AC(void *arg0);
void func_82612BD0(void *arg0);
void func_826132D8(void *arg0);
void func_826134DC(void *arg0);
void func_826139D4(void *arg0);
void func_82613A4C(void *arg0);
void func_82613AC4(void *arg0);
void func_82613B48(void *arg0);
void func_82613BE0(void *arg0);
void func_82613E20(void *arg0);
void func_82614088(void *arg0);
void func_8261410C(void *arg0);
void func_826143E4(void *arg0);
void func_82614468(void *arg0);
void func_826144EC(void *arg0);
void func_82614630(void *arg0);
void func_8261479C(void *arg0);
void func_826148D4(void *arg0);
void func_82614A0C(void *arg0);
s32 func_82614F0C(void);
void func_82614F40(u16 *arg0, u16 *arg1, u16 arg2, s32 arg3);
void func_826150A4(s8 *arg0, s32 arg1, u16 arg2, s32 arg3, s32 arg4, int arg5);


extern Func826002BCState *D_82615324;
extern Func82615340StateX *D_82615340;
extern s32 D_826153C4;
extern s16 D_82615504[];
extern s16 D_8261A490[];
extern s16 D_8261A492;
extern u16 D_8261A494;
extern u8 D_8261A5A4[];
extern s16 D_8261DA4C;

#endif // _FRAGMENT20_H_
