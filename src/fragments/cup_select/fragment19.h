#ifndef _FRAGMENT19_H_
#define _FRAGMENT19_H_

#include "global.h"
#include "geo.h"

typedef struct F19WipeSetup {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02; // D_82305E6A
    /* 0x04 */ s16 unk_04; // D_82305E6C
    /* 0x06 */ s16 unk_06; // D_82305E6E
    /* 0x08 */ u8 unk_08[0x2C]; // D_82305E70..D_82305E98, written through their own symbols
    /* 0x34 */ s32 unk_34; // D_82305E9C
    /* 0x38 */ s32 unk_38; // D_82305EA0
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
} F19WipeSetup; // size = 0x48

typedef struct unk_D_82305EB0 {
    /* 0x00 */ u32 unk_00;
} unk_D_82305EB0; // size = 0x4

typedef struct F19TransitionHeader {
    unk_D_82305EB0 color;
    s16 state;
    s16 unk_06;
} F19TransitionHeader;

typedef struct F19TransitionRows {
    s16 unk_00;
    s16 x_offsets[4];
    s16 unk_0A[4];
    s16 unk_12[4];
    s16 unk_1A[4];
} F19TransitionRows;

typedef struct unk_D_82305A74 {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
    /* 0x10 */ s16 unk_10[4];
    /* 0x18 */ s16 unk_18;
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ s16 unk_1C[4];
} unk_D_82305A74; // size = 0x24

typedef struct F19State5EE4 {
    s16 state;
    s16 unk_02;
} F19State5EE4;

typedef struct unk_D_82305E68_entry {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ f32 unk_04;
} unk_D_82305E68_entry; // size = 0x8

typedef struct {
    s16 timer;
    s16 pad;
    f32 alpha;
} WipeCell_8230010C;

typedef struct {
    s16 state;
    s16 counter;
    s16 reverse;
    s16 pad;
    WipeCell_8230010C cells[15 * 20];
} Wipe_8230010C;

typedef struct unk_D_82305D88_entry {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ u16 state;
    /* 0x04 */ s16 x;
    /* 0x06 */ s16 y;
    /* 0x08 */ s16 size;
    /* 0x0A */ s16 phase;
    /* 0x0C */ s16 timer;
} unk_D_82305D88_entry;

typedef struct unk_func_82301B2C {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ u16 *unk_04;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s16 *unk_0C;
} unk_func_82301B2C;

typedef struct {
    u8 pad[0x28];
    Color_RGBA8 env;
    Color_RGBA8 prim;
} Node19;

typedef struct F19Node {
    s16 kind;
    s16 index;
    u8 *data;
    u8 unk_08[8];
} F19Node; // size = 0x10

typedef struct Rec_823053A8 {
    u8 obj[0x168];
    u8 obj2[0x168];
    void *unk_2D0;
    s16 unk_2D4;
    s16 unk_2D6;
    s16 unk_2D8;
    s16 unk_2DA;
    s16 unk_2DC;
    s16 unk_2DE;
    s16 unk_2E0;
    s16 unk_2E2;
    s16 unk_2E4;
    s16 unk_2E6;
    s16 unk_2E8;
    s16 unk_2EA;
    s16 unk_2EC;
    s16 unk_2EE;
} Rec_823053A8;

/* Function prototypes */
void func_8230009C(void);
s32 func_823000E8(void);
s32 func_823000F8(void);
void func_8230010C(Wipe_8230010C *w);
void func_82300368(void);
void func_823003B4(s16 *arg0);
void func_8230099C(void);
void func_82300A78(void);
s32 func_82300AB4(void);
s32 func_82300AD4(void);
void func_82300AF8(void);
void func_82300F00(void);
void func_82300F1C(void);
void func_82300F34(void);
s32 func_82300F4C(void);
void func_82300F6C(void);
void func_82301088(void);
void * func_823010EC(s32 arg0, s32 arg1, s16 arg2);
void func_82301140(s32 arg0, s32 arg1, s16 arg2);
s32 func_82301428(void);
s32 func_82301494(s32 value);
s32 func_82301D78(s32 arg0, s32 arg1);
void func_82301DA0(s32 x, s32 y, s32 width, s32 height);
void func_823020EC(u8 *arg0);
void func_82302258(u8 *arg0);
void func_82302320(s32 arg0, s32 arg1);
void func_82302B44(void);
void func_82302B8C(s32 x, s32 y, s32 width, s32 height, Color_RGB8 *color, s32 flip);
void func_82302D2C(s32 x, s32 y, s32 width, s32 height);
void func_82303038(void);
s32 func_823030A4(void);
s32 func_823030C4(void);
s32 func_82303488(void);
s32 func_82303508(void);
s32 func_8230362C(s32 arg0, s32 arg1);
s32 func_82303B5C(void);
void func_82303B94(s32 arg0, s8 *arg1);
void func_82303E14(u8 *arg0);
s32 func_82304260(s32 arg0, S1_unk_D_86002F58_004_000 *arg1);
s32 func_823043D8(s32 arg0, S1_unk_D_86002F58_004_000 *arg1);
s32 func_823049A8(s32 arg0, s32 arg1);
s32 func_82304C88(s32 arg0, s32 arg1);
s32 func_823052FC(s32 arg0, s32 arg1);
void func_823053A8(void);
void func_823055DC(u8 *arg0);
void func_82305914(void);
void func_82305988(u16 arg0, s32 arg1);
void func_823059D4(void);
void func_823059F0(void);
void func_82305A0C(void);
s32 func_82305A4C(void);


void func_82300020(s32 arg0);
void func_8230125C(void);
s32 func_82301434(s32 arg0, u8 *arg1);
s32 func_823014EC(s32 arg0, u8 *arg1);
s32 func_823015B0(s32 arg0, u8 *arg1);
s32 func_82301638(s32 arg0, u8 *arg1);
s32 func_823016B4(s32 arg0, u8 *arg1);
s32 func_82301814(s32 arg0, u8 *arg1);
s32 func_82301964(s32 arg0, u8 *arg1);
s32 func_823019F4(s32 arg0, u8 *arg1);
s32 func_82301B2C(s32 arg0, u8 *arg1);
s32 func_82301C80(s32 arg0, u8 *arg1);
s32 func_82301EF0(s32 arg0, s16 *arg1);
s32 func_82303A04(s32 arg0, s32 arg1);
void func_82303D60(Vec2s *arg0, Vec2s *arg1, Vec2s *arg2);
s32 func_82303D84(u32 arg0);
s32 func_82304520(s32 arg0, S1_unk_D_86002F58_004_000 *arg1);
void func_82304608(s32 x, s32 y, void *texture, u8 *colorTop, u8 *colorBottom, s32 alpha);
void func_82304F5C(s32 x, s32 y, void *texture, void *colorTop, void *colorBottom, s32 alpha);
void func_8230583C(u8 *arg0);


extern s16 D_82305E68[];
extern s32 D_82305EA8;
extern Vec2s D_82306AF4;

#endif // _FRAGMENT19_H_
