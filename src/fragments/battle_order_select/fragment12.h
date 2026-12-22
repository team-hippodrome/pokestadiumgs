#ifndef _FRAGMENT12_H_
#define _FRAGMENT12_H_

#include "global.h"

typedef struct Fragment12Row {
    /* 0x000 */ f32 values[0x80];
    /* 0x200 */ f32 unk_200;
    /* 0x204 */ f32 unk_204;
    /* 0x208 */ s16 unk_208;
    /* 0x20A */ u8 unk_20A;
    /* 0x20B */ u8 unk_20B;
    /* 0x20C */ s32 unk_20C;
} Fragment12Row; // size = 0x210

typedef struct Fragment12Slot {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s16 unk_08;
} Fragment12Slot; // size = 0xC

typedef struct Fragment12Rows {
    /* 0x000 */ Fragment12Row rows[6];
    /* 0xC60 */ Fragment12Slot slots[6];
    /* 0xCA8 */ f32 unk_CA8;
    /* 0xCAC */ f32 unk_CAC;
    /* 0xCB0 */ s8 unk_CB0;
} Fragment12Rows;

typedef struct Fragment12SelectionEntry { s32 words[US_JP(22, 21)]; } Fragment12SelectionEntry;

typedef struct Fragment12SelectionPayloads {
    /* 0x0000 */ u8 header[0x40];
    /* 0x0040 */ u8 assets[6][3200];
    /* 0x4B40 */ Fragment12SelectionEntry entries[6];
} Fragment12SelectionPayloads;

typedef struct {
  u8 padding[US_JP(0x18F58, 0x18EF8)];
  s32 finished;
  s32 activated;
} F81406AACStoreView;

typedef struct {
  u8 padding[US_JP(0xF48, 0xEE8)];
  s32 active[4];
  s32 finished;
  s32 activated;
} F81406AACTailView;

/* Function prototypes */
void func_81400124(void);
void func_814002E8(void);
s32 func_81400398(void *arg0);
s32 fragment12_main(s32 arg0, s32 arg1);
void func_814005B0(void);
void Fragment12_DrawChoicePanel(s32 x, s32 y, s32 width, s32 height, f32 transition, s32 translucent, s32 selected_row, f32 *cursor_phase);
void Fragment12_DrawCompactChoicePanel(s32 x, s32 y, s32 width, s32 height, f32 transition, s32 translucent, s32 selected_row, f32 *cursor_phase);
void Fragment12_DrawMessagePanel(s32 x, s32 y, s32 width, s32 height, f32 transition, s32 translucent);
void Fragment12_DrawValueMessagePanel(s32 x, s32 y, s32 width, s32 height, s32 value, f32 transition, s32 translucent);
void Fragment12_DrawCompactValueMessagePanel(s32 x, s32 y, s32 width, s32 height, s32 value, f32 transition, s32 translucent);
void func_81401178(s32 arg0);
void func_81401394(void);
void func_81401404(s32 arg0, s32 arg1, f32 arg2);
void func_814014C8(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, u8 *arg6, u8 *arg7);
void func_8140225C(s32 x, s32 y, s32 mode, u8 type);
s32 func_814028F0(void);
void func_81402930(void *arg0, f32 arg1, s32 arg2, s32 arg3);
void func_81402978(void *arg0, f32 arg1, s32 arg2);
void Fragment12_RankActiveRows(Fragment12Row **output, Fragment12Row *rows, s32 sample_index);
void func_81402CD8(void *arg0, f32 arg1);
void func_81402D08(void *arg0);
void Fragment12_AssignActiveRowsToSlots(Fragment12Rows *state);
s32 func_81403710(void *arg0);
s32 Fragment12_GetInterpolatedPanelY(void *state);
void func_81403828(void *arg0, void *arg1);
void func_81403894(void *arg0, s32 arg1);
void func_814038D4(void *arg0, void *arg1);
void func_81403918(s32 arg0, s32 arg1, s32 arg2);
void func_81403A18(void *arg0);
s32 func_81403A64(u8 *arg0);
s32 func_81403A74(void *arg0);
s32 func_81403AE0(void *arg0);
s32 func_81403B18(void *arg0);
void func_81403CD0(void *arg0, void *arg1);
void func_81403E2C(void *arg0);
void func_81403E7C(void *arg0, s16 *arg1);
void * func_81403FAC(void *arg0);
void func_81403FDC(void *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_81404030(u8 *arg0);
s32 func_81404040(void *arg0);
s32 func_814040D8(void *arg0);
s32 func_81404334(void *arg0);
void func_8140438C(void *arg0, void *arg1);
void func_81404470(void *arg0, void *arg1);
s32 func_8140463C(void *arg0, s32 arg1, s32 arg2);
void func_814046C4(void *arg0);
s32 func_81404700(u8 *arg0);
void func_81404724(void *arg0, void *arg1);
void Fragment12_GetInterpolatedPanelRect(void *state, s16 *rect, s32 remap_mode);
void * func_814049CC(void *arg0);
void func_81404BEC(void *arg0);
s32 func_81404C2C(u8 *arg0);
s32 func_81404C3C(void *arg0);
s32 func_81404C94(u8 *arg0);
s32 func_81404D00(void *arg0);
s32 func_81404DE4(u16 arg0);
void func_81404DE4_padding(void);
s32 Fragment12_HandleSelectionInput(void *state);
s32 func_814050EC(void *arg0);
s32 func_81405208(void *arg0);
s32 func_814052F4(void *arg0);
void func_814053E4(void *arg0, void *arg1, void *arg2);
void func_81405514(void *arg0, void *arg1);
void func_814057CC(s32 arg0, s32 arg1, u8 *arg2, u8 *arg3);
void Fragment12_DrawImageAndLabelPanels(void *state, void *manager);
void Fragment12_DrawSelectionPanels(u8 *state, void *manager);
void func_81406A30(void *arg0);
s32 func_81406A74(u8 *arg0);
s32 func_81406A9C(u8 *arg0);
void func_814071C4(void *arg0);
void func_81407310(u8 *arg0);


void func_81400020(s32 arg0);
void func_81400098(s32 arg0);
void func_81400194(void);
void Fragment12_DrawUpperAnimatedPanel(s32 x, s32 y, u8 type_index, u8 *edge_color, u8 *fill_color, s32 ornament_count);
void Fragment12_DrawLowerAnimatedPanel(s32 x, s32 y, u8 type_index, u8 *edge_color, u8 *fill_color, s32 ornament_count);
void func_814024B4(s32 x, s32 y, s32 index);
void Fragment12_DrawScrollingFooter(s32 single_copy, s32 include_suffix);
void func_814029AC(void *arg0, f32 arg1);
void func_81403244(Fragment12Rows *arg0, s32 arg1, s32 arg2);
void func_81403400(void *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_81403938(s32 arg0);
void func_81403B7C(u8 *arg0, void *arg1);
void func_814047C0(void *arg0, void *arg1);
void func_81405CC4(u8 *arg0, s32 arg1, s32 arg2);

#endif // _FRAGMENT12_H_
