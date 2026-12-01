#ifndef _FRAGMENT43_H_
#define _FRAGMENT43_H_

#include "global.h"

typedef struct unk_func_8AC049A8_State {
    u8 unk_00[0x24];
    u16 unk_24, unk_26;
    u8 unk_28[0x10];
    u8 *texture;
    Gfx *display_list;
    f32 scale_x, scale_y, x, y, initial_x, initial_y;
    s16 width, height, format, size, strip_height, flip_x, flip_y, strip_count, remainder;
    u8 unk_6A[2];
    union { u32 word; u8 bytes[4]; } color;
    s16 cached;
    u8 unk_72[2];
    s32 follow;
} unk_func_8AC049A8_State;

typedef struct unk_func_8AC049A8_Node {
    u8 unk_00, flags;
    u16 status;
    s32 unk_04;
    s16 x, y;
    u8 unk_0C[0x14];
    unk_func_8AC049A8_State *state;
} unk_func_8AC049A8_Node;

    struct Fragment43Quad3AFC {
        u8 pad00[8];
        s16 x, y, w, h;
        u8 pad10[0x18];
        Color_RGBA8 color;
    };

typedef struct unk_func_8AC0202C_draw {
    u8 prim[4];
    u8 env[4];
    void *texture;
    u16 mode;
} unk_func_8AC0202C_draw;

typedef struct unk_D_8AC099C8 {
    void *unk_00;
    u8 unk_04;
} unk_D_8AC099C8;

typedef struct {
    s32 tag_before;
    u8 active_before;
    s32 tag_after;
    u8 active_after;
} Fragment43PoolPopMark;

typedef struct unk_func_8AC01354 {
    u8 unk_00[8];
    s32 unk_08;
    s32 unk_0C;
    const char *unk_10;
    s16 unk_14;
    u8 unk_16[10];
} unk_func_8AC01354;

typedef struct F43RectDest16A8 { u8 pad[8]; s16 x; s16 y; } F43RectDest16A8;

typedef struct F43RectParent16A8 { u8 pad[0xE]; s16 x; s16 y; } F43RectParent16A8;

typedef struct F43RectOwner16A8 { F43RectDest16A8 *dest; u8 pad[0x10]; F43RectParent16A8 *parent; s16 x; s16 y; s16 left; s16 top; s16 right; s16 bottom; u8 r; u8 g; u8 b; u8 a; } F43RectOwner16A8;

typedef struct Render43Strip {
    F43RectParent16A8 *parent;
    s16 x, y;
    s16 left, top, right, bottom;
    u8 prim[4];
    u8 env[4];
    void *texture;
} Render43Strip;

typedef struct Render43StripOwner {
    void *output;
    u8 unk_04[10];
    s16 unk_0E;
    u8 unk_10[4];
    Render43Strip draw;
} Render43StripOwner;

typedef struct { F43RectParent16A8 *parent; s16 x, y, left, top, width, height; u8 prim[4]; u8 env[4]; void *texture; } F43_1B74Draw;

typedef struct { F43RectDest16A8 *node; u8 pad[0x10]; F43_1B74Draw draw; } F43_1B74Owner;

typedef struct F43D88COutput { u8 pad00[8]; s16 x; s16 y; } F43D88COutput;

typedef struct F43D88CParent { u8 pad00[14]; s16 x; s16 y; } F43D88CParent;

typedef struct F43D88CPayload { F43D88CParent *parent; u8 pad04[4]; s16 dx; s16 dy; s16 left; s16 top; s16 right; s16 bottom; void *texture; } F43D88CPayload;

typedef struct F43D88COwner { F43D88COutput *output; s16 ready; u8 pad06[14]; F43D88CPayload data; } F43D88COwner;

typedef struct {
    u8 unk_00[8];
    s16 x;
} unk_func_8AC01F8C_output;

typedef struct {
    unk_func_8AC01F8C_output *output;
    u8 unk_04[6];
    s16 base_x;
    u8 unk_0C[8];
    s16 amplitude;
    u16 counter;
    u16 step;
    u16 mask;
} unk_func_8AC01F8C;

typedef struct { u8 prim[4]; u8 env[4]; u8 *texture; u16 mode; } F43_202CDraw;

typedef struct { s32 *node; u8 unk_04[10]; u16 x; u16 y; F43_202CDraw draw; } F43_202COwner;

#pragma pack(1)
struct Fragment43PackedWord { s32 value; };
#pragma pack(0)

struct Fragment43RenderState { u8 pad0[2]; u16 flags; u8 pad4[4]; s16 x; s16 y; u8 padC[0x14]; s32 callback; u16 mode; s8 shade; u8 alpha; struct Fragment43PackedWord color0; struct Fragment43PackedWord color1; };

typedef struct DualTexture43State {
    u8 unk_00[8];
    s16 left, top, x, y;
    u8 *image, *second;
    s32 format, size, width, second_width, height;
} DualTexture43State;

typedef struct DualTexture43Node {
    u16 unk_00, flags;
    u8 unk_04[4];
    s16 x, y;
    u8 unk_0C[20];
    DualTexture43State *state;
    u16 id, index;
} DualTexture43Node;

typedef struct Growth43Output { u16 unk_00; u16 flags; } Growth43Output;

typedef struct Growth43State { Growth43Output *output; s16 x, y, width, height, finished; } Growth43State;

typedef struct Growth43Node {
    u8 unk_00[8];
    s16 x, y, width, height;
    u8 unk_10[16];
    Growth43State *state;
    u8 unk_24[4];
    s16 inner_width, inner_height;
} Growth43Node;

typedef struct Sprite43Tile {
    u8 *image;
    s16 x, y;
    s16 left, top;
    s16 dx, dy;
    s16 dleft, dtop;
    u8 primR, primG, primB, primA;
    u8 level;
    u8 envR, envG, envB, envA;
    u8 shiftS0, shiftT0;
    u8 shiftS1, shiftT1;
    u8 mode;
    u8 unk_22[2];
    s32 cms0, cmt0;
    s32 cms1, cmt1;
} Sprite43Tile;

typedef struct Sprite43Quad {
    u8 unk_00[8];
    s16 x, y;
    s16 width, height;
    u8 unk_10[0x10];
    Sprite43Tile *tile;
} Sprite43Quad;

typedef struct {
    s32 value;
} Fragment43Word;

typedef struct F43D24State {
    u8 pad00[2];
    u16 flags;
    u8 pad04[4];
    s16 x, y, w, h;
    u8 pad10[0x14];
    u16 id, index;
    u8 pad28[4];
    Color_RGBA8 prim, env;
} F43D24State;

typedef struct Fragment43Color { u8 bytes[4]; } Fragment43Color;

typedef struct {
    u8 unk_00[8];
    s16 x;
    s16 y;
} F43_49A8Node;

typedef struct {
    u8 unk_00[0x24];
    u16 id;
    u16 index;
    u8 unk_28[0x10];
    u8 *image;
} F43_49A8Src;

typedef struct {
    u8 unk_00[0x38];
    u8 *tex;
    Gfx *dl;
    f32 scaleX;
    f32 scaleY;
    f32 x;
    f32 y;
    f32 x2;
    f32 y2;
    s16 width;
    s16 height;
    s16 format;
    s16 size;
    s16 sliceH;
    s16 flipX;
    s16 flipY;
    s16 nSlices;
    s16 rem;
    u8 unk_6A[2];
    u8 colR; u8 colG; u8 colB; u8 colA;
    s16 useDl;
    u8 unk_72[2];
    s32 reinit;
} F43_49A8State;

typedef struct Fragment43Motion602C { u8 pad00[0x40]; f32 unk40; f32 unk44; f32 unk48; f32 unk4C; f32 unk50; f32 unk54; s16 unk58; s16 unk5A; } Fragment43Motion602C;

typedef struct MenuScrollState {
    /* 0x0 */ s16 scroll_y;
    /* 0x2 */ s16 first_row;
    /* 0x4 */ s16 direction;
    /* 0x6 */ s16 last_row;
    /* 0x8 */ s16 row_height;
    /* 0xA */ s16 visible_rows;
    /* 0xC */ s16 step;
} MenuScrollState;

typedef struct F43A94Node {
    u16 unused00;
    u16 flags;
    u8 unused04[4];
    s16 y;
    u8 unused0A[0x1A];
    u16 id;
    u16 index;
    u8 unused28[8];
    u16 id30;
    u16 id32;
} F43A94Node;

typedef struct F43A94Owner {
    F43A94Node *node;
    s16 unused04;
    s16 offset;
    s16 unused08;
    s16 center;
} F43A94Owner;

typedef struct F43A94Sub {
    F43A94Owner *owner;
    s16 target;
    s16 step;
    s16 current;
    s16 zeroA;
    s16 base;
    s16 zeroE;
    s16 zero10;
    s16 limit;
    void *data;
} F43A94Sub;

typedef struct F43A94State {
    u8 unused00[4];
    s16 state;
    s16 offset;
    u8 unused08[10];
    s16 kind;
    F43A94Sub sub;
} F43A94State;

typedef struct F43C10NodeCandidate {
    s16 pad00[4];
    s16 unk08;
} F43C10NodeCandidate;

typedef struct F43C10LinkCandidate {
    F43C10NodeCandidate *unk00;
    s16 unk04;
    s16 unk06;
    s16 unk08;
    s16 unk0A;
} F43C10LinkCandidate;

typedef struct F43C10StateCandidate {
    u8 pad00[4];
    s16 unk04;
    s16 unk06;
    u8 pad08[10];
    s16 unk12;
    F43C10LinkCandidate *unk14;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} F43C10StateCandidate;

typedef struct F43LookupFailure {
    s32 id;
    u8 unk_04;
} F43LookupFailure;

typedef struct {
    f32 unk_00;
    f32 unk_04;
    f32 unk_08;
    f32 unk_0C;
    f32 unk_10;
    f32 unk_14;
} unk_func_8220B248_018;

typedef struct {
    s16 unk_00;
    s16 unk_02;
    s16 unk_04;
    s16 unk_06;
    s16 unk_08;
    u8 unk_0A[14];
    unk_func_8220B248_018 unk_18[16];
} unk_func_8220B248;

typedef struct {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 scale_x;
    /* 0x0C */ f32 scale_y;
    /* 0x10 */ f32 vel_x;
    /* 0x14 */ f32 vel_y;
} Particle_8AC075A8; // size = 0x18

typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
} unk_func_8AC07AF4_00C;

typedef struct {
    s16 state;
    s16 unk_02;
    s16 unk_04;
    s16 unk_06;
    s16 unk_08;
    u8 unk_0A[2];
    unk_func_8AC07AF4_00C unk_0C;
    unk_func_8AC07AF4_00C unk_0F;
    u8 unk_12[2];
    s32 resource;
    Particle_8AC075A8 particles[16];
} Entry_8AC07A8C;

/* Function prototypes */
void fragment43_main(void);
void Fragment43_CopyMenuColors(void);
void func_8AC0011C(u8 *bias);
s32 func_8AC00334(s16 arg0, s16 arg1);
s32 Fragment43_TryGrantCompletionReward(s16 arg0);
s32 func_8AC004E0(s16 arg0);
void func_8AC006B8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8AC006F4(void);
void func_8AC00738(void);
void func_8AC007B8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8AC007FC(void);
void func_8AC0080C(s16 arg0);
void func_8AC00824(void);
void func_8AC00830(void);
s32 func_8AC00840(void);
s32 func_8AC008E4(void);
void func_8AC00DE8(void);
void func_8AC00DF4(s32 arg0);
void func_8AC00F04(s32 arg0);
s32 func_8AC00FAC(u8 arg0);
void func_8AC00FEC(void);
void func_8AC00FFC(s32 arg0);
void func_8AC01064(s32 arg0);
s32 func_8AC010D4(u8 *arg0, u16 arg1, u16 arg2);
void Fragment43_DrawDarkOverlayRect(s16 arg0, s16 arg1, s16 arg2, s16 arg3);
s16 func_8AC01354(unk_func_8AC01354 *arg0, s32 arg1);
void func_8AC01574(s16 arg0, s16 arg1, s32 arg2, s32 arg3, s16 arg4);
void func_8AC015B0(s16 arg0, s16 arg1, s32 arg2, s32 arg3, s16 arg4);
void func_8AC01634(void *arg0);
void Fragment43_DrawForwardTextureStrip(void *arg0);
void Fragment43_DrawReverseTextureStrip(void *arg0);
void func_8AC01F20(void *arg0);
void func_8AC01F8C(unk_func_8AC01F8C *arg0);
void func_8AC0202C(void *arg0);
void func_8AC02770(s32 arg0, s32 arg1, void *arg2, s16 arg3);
void func_8AC027D0(s32 arg0, s32 arg1, void *arg2, s32 arg3);
void func_8AC02830(s32 arg0, s32 arg1, void *arg2, s32 arg3, s32 arg4);
s32 func_8AC02898(s32 arg0, struct Fragment43RenderState *arg1);
void func_8AC02C80(s32 arg0, s32 arg1, s32 arg2, void *arg3);
void func_8AC02FCC(s32 arg0, s32 arg1, s32 arg2, void *arg3);
void func_8AC03334(s32 arg0, s32 arg1, s32 arg2, void *arg3);
s32 func_8AC033B8(s32 arg0, void *arg1);
s32 Fragment43_FillRectangleCallback(s32 arg0, void *arg1);
s32 func_8AC03AFC(s32 arg0, void *arg1);
s32 func_8AC03C28(s32 arg0, void *arg1);
void func_8AC0405C(s32 arg0, s32 arg1, s32 arg2, Color_RGBA8 color);
void func_8AC043E0(s32 arg0, s32 arg1, s32 arg2);
void func_8AC04418(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_8AC0444C(s32 arg0, void *arg1);
s32 func_8AC044DC(s32 arg0, void *arg1);
s32 func_8AC0456C(s32 arg0, void *arg1);
s32 func_8AC04604(s32 arg0, void *arg1);
void func_8AC04744(s32 *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8AC05ED4(s32 arg0, s32 arg1, s32 arg2);
void func_8AC05F00(void *arg0);
void func_8AC05F38(Fragment43Motion602C *arg0);
void func_8AC0602C(Fragment43Motion602C *arg0, u16 arg1, s32 arg2);
void func_8AC060E4(Fragment43Motion602C *arg0, u16 arg1, s32 arg2);
void func_8AC0619C(Fragment43Motion602C *arg0, u16 arg1);
void func_8AC06220(Fragment43Motion602C *arg0, u16 arg1);
void func_8AC062A4(Fragment43Motion602C *arg0, u16 arg1);
void func_8AC06328(Fragment43Motion602C *arg0, u16 arg1);
void func_8AC063AC(Fragment43Motion602C *arg0, u16 arg1);
void func_8AC06400(void *arg0, void *arg1);
s32 func_8AC06464(s16 arg0, void *arg1);
s32 func_8AC064C4(s16 arg0, s16 *arg1);
s32 func_8AC064F0(s16 arg0, s16 *arg1);
void func_8AC0651C(void *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4);
void func_8AC06570(void *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5);
s32 func_8AC0660C(s16 arg0);
s32 func_8AC06630(s16 arg0, void *arg1);
s32 func_8AC0665C(s16 *arg0, s16 arg1);
s32 func_8AC06800(void *arg0, s16 arg1);
void func_8AC0686C(MenuScrollState *scroll, s16 cursor_row);
void func_8AC0695C(void *arg0, s32 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s32 arg8, s32 arg9, s32 arg10);
void func_8AC069C4(void *arg0, s32 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s32 arg8, s32 arg9, s32 arg10);
void func_8AC06A2C(void *arg0, s32 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s32 arg8, s32 arg9, s32 arg10);
void func_8AC06D70(void *arg0, s32 arg1, s32 arg2, u16 arg3);
void func_8AC06DC8(void *arg0, void *arg1);
void func_8AC06E98(void *arg0);
void func_8AC06F28(void);
void func_8AC06F48(s32 arg0, s32 arg1);
void func_8AC06F60(unk_func_8220B248 *arg0);
void func_8AC07378(unk_func_8220B248 *arg0);
void func_8AC075A8(void);
void func_8AC07A8C(void);
s32 func_8AC07AF4(s32 arg0, s32 arg1, u8 *arg2, u8 *arg3);


void func_8AC002D8(s16 arg0, s16 arg1, u8 arg2);
void func_8AC005D8(void);
void func_8AC0077C(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8AC00908(s32 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4);
s32 Fragment43_DrawTextEntries(s16 arg0, s16 arg1, s32 arg2, s32 arg3, s16 arg4);
s32 func_8AC02564(s32 arg0, void *arg1);
s32 func_8AC02998(s32 arg0, void *arg1);
s32 Fragment43_SecondaryTextureCallback(s32 arg0, void *arg1);
s32 func_8AC02D04(s32 arg0, void *arg1);
s32 Fragment43_DualTextureCallback(s32 arg0, void *arg1);
s32 func_8AC03050(s32 arg0, void *arg1);
s32 Fragment43_ClippedTextureCallback(s32 arg0, void *arg1);
void func_8AC03F64(s32 arg0, s32 arg1, s32 arg2, Color_RGBA8 color);
void func_8AC04154(s32 arg0, s32 arg1, s32 arg2, s32 arg3, Color_RGBA8 color);
void func_8AC043A8(s32 arg0, s32 arg1, s32 arg2);
s32 Fragment43_GrowthRectCallback(s32 arg0, void *arg1);
s32 func_8AC049A8(s32 arg0, void *arg1);
s32 func_8AC0672C(void *arg0, s16 arg1);
void func_8AC06A94(F43A94State *a, F43A94Owner *b, F43A94Node *c, void *arg3);


extern s16 D_8AC08514;
extern s16 D_8AC08516;
extern s16 D_8AC08518;
extern s16 D_8AC0851A;

#endif // _FRAGMENT43_H_
