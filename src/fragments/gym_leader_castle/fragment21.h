#ifndef _FRAGMENT21_H_
#define _FRAGMENT21_H_

#include "global.h"

typedef struct {
    s32 value;
} Fragment21Word; // copied as a struct (one lw/sw pair per field)

typedef struct unk_func_82501034 {
    /* 0x00 */ u32 unk_00;
} unk_func_82501034; // size = 0x4

typedef struct Fragment21Fade {
    /* 0x00 */ u16 id;
    /* 0x02 */ u16 flags;
    /* 0x04 */ s16 mode;
    /* 0x06 */ s16 timer;
    /* 0x08 */ s16 state;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s16 alpha;
    /* 0x0E */ s16 width;
    /* 0x10 */ s16 height;
    /* 0x12 */ u8 unk_12[0x34 - 0x12];
    /* 0x34 */ s16 windWidth[2];
    /* 0x38 */ s16 windHeight[2];
} Fragment21Fade;

typedef struct { u8 pad[3]; u8 id; u8 rest[0x94]; } MsgEntry;

typedef struct { u8 count; u8 pad[3]; MsgEntry e[8]; } MsgTable;

typedef struct F21State8FF0 {
    s16 state;
    s16 unk_02;
    s16 unk_04;
    u16 flags;
    s16 unk_08;
} F21State8FF0;

typedef struct F21Pair9004 {
    s16 unk_00;
    s16 unk_02;
} F21Pair9004;

typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s16 cursor_index;
    s16 result_index;
} Fragment21SelectionState;

#pragma pack(1)
struct Fragment21PackedWord { s32 value; };
#pragma pack(0)

typedef struct {
    u8 bytes[4];
} Fragment21UnalignedWord;

typedef struct { u32 rgba; } Fragment21Rgba;

typedef struct {
    u16 width;
    u16 height;
} Fragment21TextureHeader;

typedef struct {
    s16 state;
    s16 unk_02;
    s16 unk_04;
    u16 flags;
    s16 unk_08;
    s16 primary_record_count;
    s16 secondary_record_count;
    s16 unk_0E;
    s16 unk_10;
    s16 unk_12;
} Fragment21Header;

typedef struct {
    s16 kind;
    s16 id;
    s16 variant;
    s16 unk_06;
    s16 phase;
    s16 unk_0A;
    s16 timer;
    s16 frame;
    s16 offset_x, offset_y;
    s16 transition_offset_x, transition_offset_y;
    s16 x, y;
    s16 start_x, start_y, target_x, target_y;
    s16 width, height;
    s16 opacity;
    s16 unk_2A, unk_2C, unk_2E, unk_30, unk_32;
    s32 image;
    s32 images[4];
    u8 color[4];
    s16 start_width, target_width;
    u8 start_color[4];
    u8 target_color[4];
    s16 unk_58, unk_5A, unk_5C, unk_5E;
    s32 next_image;
} Fragment21PoolNode;

typedef struct {
    Fragment21Header header;
    u8 unk_14[40];
    s16 image_positions[4][2];
    Fragment21PoolNode nodes[16];
} Fragment21Context;

typedef struct F21TextOffsets {
    s16 x0, y0, x1, y1;
} F21TextOffsets;

typedef struct F21Transition9680 {
    s16 state;
    s16 unk_02;
    u16 flags;
} F21Transition9680;

/* Function prototypes */
s32 func_82500020(s32 arg0, void *arg1);
s32 func_82500064(s32 arg0, s32 arg1);
s32 func_8250008C(s32 arg0, u8 *arg1);
s32 func_82500120(s32 arg0, u8 *arg1);
s32 func_825001B4(s32 arg0, void *arg1);
f32 func_825003DC(u32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 *arg5);
void func_825004A4(s32 arg0, s32 arg1, u16 *arg2, f32 arg3, u8 *arg4, u8 *arg5, s32 arg6);
s32 func_82500BC0(s32 arg0, u8 *arg1);
s32 func_82500CF0(s32 arg0, void *arg1);
s32 func_82500D24(s32 arg0, void *arg1);
s32 func_82500D68(s32 arg0, u8 *arg1);
s32 func_82501034(s32 arg0, u8 *arg1);
s32 func_825010F8(s32 arg0, u8 *arg1);
s32 func_82501244(s32 arg0, void *arg1);
void func_825012B4(void);
void func_82501754(u16 *arg0);
void func_82501814(u16 *arg0_);
void func_82501CDC(void *arg0);
void func_82501D18(Fragment21Fade *fade);
void func_8250202C(void);
s32 func_82502104(void);
s32 func_82502114(void);
s32 func_82502404(s16 *arg0, s16 *arg1, s32 arg2, u16 arg3, u8 arg4, s32 arg5, s32 arg6);
void func_82502528(void);
void func_82502634(s32 arg0, u16 arg1, u8 arg2, void *arg3, u8 *arg4, s32 arg5);
s16 func_82502924(u8 *arg0);
void func_82502960(void);
void func_82503748(void);
void func_82503840(void);
void func_825038A4(u8 *arg0);
s32 func_82503988(void);
s32 func_82503E50(void);
s32 func_82503E98(void);
s32 func_82503EC8(void);
s32 func_82503EF8(void);
s32 func_825043AC(s32 arg0, s32 arg1);
void func_825044D0(void);
void func_82504524(void);
s32 func_825045EC(void);
void func_82504628(s32 arg0, u8 *arg1);
void func_82504810(void);
void func_8250498C(void);
s32 Fragment21_UpdateSelectionInput(void);
void func_82504D40(void *arg0, void *arg1);
void func_82504D94(void *arg0, s32 arg1);
void func_82504E38(void *arg0, void *arg1);
void func_82504FB4(void *arg0, void *arg1);
void func_825050EC(void *arg0, void *arg1);
void func_825052A0(void *arg0, void *arg1);
void Fragment21_DrawTexturedBorder(s32 x, s32 y, s32 width, s32 height);
void func_8250610C(Fragment21PoolNode *arg0);
void func_825064A4(Fragment21PoolNode *arg0);
void func_8250684C(void);
void * Fragment21_FindFreeRecord(void);
void func_825069F0(void *arg0, s32 arg1, s32 arg2, void *arg3, void *arg4, void *arg5, void *arg6, void *arg7);
void func_82506AA4(s16 *arg0, s32 arg1, s32 arg2);
void func_82507000(s16 *arg0);
void Fragment21_UpdateLayoutTransition(void *context);
void func_82507250(void *arg0);
void Fragment21_UpdateCloseTransition(void *context);
void Fragment21_UpdateContextAndRecords(void);
void func_82507B18(void);
s32 func_82507B58(void);
s32 func_82507BBC(void);
void func_82507BD0(void);
void func_82507BFC(void);
void func_82507C48(void);
void Fragment21_RequestClose(void);
void func_82507D90(void);
void CellularTransition_SeedCells(s16 *arg0);
s32 CellularTransition_FindEmptyNeighbors(s32 *arg0, u8 *arg1, s32 arg2, s16 *arg3);
void func_82508014(s16 *arg0);
void func_82508268(void);
void func_825082C8(s16 *arg0);
void CellularTransition_Draw(void);
s32 func_82508670(void);


s32 func_82501490(s32 mode, s32 kind, void *config, u8 flags, s32 counter);
void func_825015D8(u16 arg0);
void func_825020A8(void);
void func_82502120(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4);
void func_82502854(s32 arg0);
s32 func_82502DDC(void *arg0, s32 arg1, u16 arg2);
s32 func_82502E20(void *arg0, s32 arg1, s32 arg2);
s32 func_82502E60(s32 arg0, s32 arg1, s32 arg2, void *arg3, u16 arg4);
void func_82502EBC(s32 arg0, s32 arg1);
void func_82503750(void);
s32 func_82503954(s32 arg0);
s32 func_82503F28(s32 arg0, s32 arg1);
void func_8250483C(void);
s32 func_82504BA0(s32 *arg0, s32 arg1);
void func_82504C50(void *arg0, s32 arg1);
void func_82504CC8(void *arg0, s32 arg1);
void func_82505420(void *arg0);
void * Fragment21_FindRecord(s32 kind, s32 id);
void func_82506FB8(s32 arg0);
void func_8250771C(void);
s32 func_82507CF4(void);
s32 Fragment21_SetRecordColorTransition(s32 record_id, void *target_color, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s32 arg6);
s32 func_8250865C(void);


extern s32 D_82508F80;

/* Accessed through D_82508680 in fragment gym_leader_castle; fields are the offsets those accesses use. */
typedef struct unk_D_82508680 {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ u16 unk_04;
    /* 0x06 */ char unk_06[0x2];
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
} unk_D_82508680;
extern unk_D_82508680 *D_82508680;

#endif // _FRAGMENT21_H_
