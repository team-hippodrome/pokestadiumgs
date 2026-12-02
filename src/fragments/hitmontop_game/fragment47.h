#ifndef _FRAGMENT47_H_
#define _FRAGMENT47_H_

#include "global.h"

typedef struct {
    f64 x;
    f64 y;
    f64 z;
} Fragment47SteeringVector;

typedef struct {
    f32 threshold;
    f32 probability;
    f32 speed;
    u32 flags;
} Fragment47SteeringConfig;

typedef struct Fragment47AnimRecord {
    s16 unk_00;
    s16 unk_02;
    s32 unk_04;
    f32 unk_08;
} Fragment47AnimRecord;

typedef struct unk_func_86000C6C {
    f32 unk_00;
    f32 unk_04;
    f32 unk_08;
} unk_func_86000C6C;

typedef struct {
    f32 x;
    f32 y;
    f32 depth;
    s32 color_index;
    f32 unk_10;
    f32 opacity;
} Fragment47TrailRecord;

typedef struct {
    Fragment47TrailRecord records[10];
    s32 index;
} Fragment47TrailBuffer;

typedef struct {
    u8 primitive[4];
    u8 environment[4];
} Fragment47TrailColorPair;

typedef struct {
    Fragment47TrailColorPair unk_00;
    Fragment47TrailColorPair colors[4];
} Fragment47TrailColorTable;

typedef struct { f64 x; f64 y; f64 z; f64 w; } V4;

typedef struct {
    u8 pad0[1];
    u8 flags;
    u8 pad2[0x166];
} Func860049B8Node;

typedef struct {
    u8 pad_0000[0x81D0];
    Func860049B8Node nodes[2][4][4];
    f32 values[2][4][4];
} Func860049B8Context;

typedef struct {
    u32 words[0x50 / 4];
} Fragment47ModelBlock;

typedef struct {
    u8 pad[0x7518];
    s32 value;
} Func86004E84State;

typedef struct Fragment47Vec3d {
    f64 v[3];
} Fragment47Vec3d;

typedef struct {
    u8 pad_0000[1];
    u8 flags;
    u8 pad_0002[0x166];
} Func8600520CNode;

typedef struct {
    u8 pad_0000[0x81D0];
    Func8600520CNode nodes[2][4][4];
} Func8600520CContext;

typedef struct Func860053F8Record {
    u8 pad_0000[0x1814];
    s32 value;
    u8 pad_1818[0x180];
} Func860053F8Record;

typedef struct {
    u32 bit_31 : 1;
    u32 bit_30 : 1;
    u32 bit_29 : 1;
    u32 bit_28 : 1;
    u32 bit_27 : 1;
    u32 bit_26 : 1;
    u32 bit_25 : 1;
    u32 bits_24_0 : 25;
} Fragment47Mode4Flags;

typedef struct {
    u32 bit_31 : 1;
    u32 bit_30 : 1;
    u32 bits_29_26 : 4;
    u32 bit_25 : 1;
    u32 bits_24_0 : 25;
} Fragment47DispatchFlags;

typedef struct Func8600734CRecord {
    u8 pad000[0x198];
    f64 value198;
    u8 pad1A0[0x118];
    f64 value2B8;
    u8 pad2C0[0x10];
    s32 value2D0;
    u8 pad2D4[4];
} Func8600734CRecord;

typedef struct Func8600734CContext {
    u8 pad0000[0x75C8];
    Func8600734CRecord records[4];
} Func8600734CContext;

typedef struct {
    f64 radius, unk_08, center_x, center_y, center_z;
    f64 unk_28, unk_30, unk_38, unk_40;
    s32 flag;
} Fragment47CurvePrefix;

typedef struct {
    Fragment47SteeringVector position;
    f64 unk_18[3];
    f64 unk_30[3];
    f64 unk_48[3];
    f64 unk_60[3];
    f64 unk_78[4];
    Fragment47SteeringVector unk_98;
    f64 unk_B0[3];
    f64 radius;
    f64 unk_D0;
    f64 unk_D8;
    f64 unk_E0;
} Fragment47MotionPrefix;

typedef struct {
    u32 active : 1;
    u32 unk_30 : 5;
    u32 skip : 1;
    u32 rest : 25;
} Fragment47StageFlags;

typedef struct {
    u32 active : 1;
    u32 unk_30 : 1;
    u32 unk_29 : 1;
    u32 unk_28 : 1;
    u32 unk_27 : 1;
    u32 unk_26 : 1;
    u32 skip : 1;
    u32 rest : 25;
} Fragment47StageFlagBits;

/* Function prototypes */
f64 func_86000020(u8 *arg0, u8 *arg1, f64 horizon);
s32 func_86000170(u8 *object, s32 flag_a, s32 flag_b, f64 horizon);
void func_860002A0(void);
u8 * func_860002A8(u8 *arg0, s32 flag_a, s32 flag_b, f64 horizon);
u8 * func_860003DC(u8 *arg0, s32 flag_a, s32 flag_b);
f32 func_860004C8(void *arg0, void *arg1);
void func_860004C8_padding(void);
void func_860004C8_padding2(void);
void func_8600050C(u8 *arg0, void *arg1, void *arg2, f64 arg3, f32 arg4, f32 *arg5, f32 *arg6);
s32 func_86000AE0(u8 *arg0, f32 *arg1, f32 *arg2);
s32 func_86000B9C(u8 *arg0, s32 arg1, s32 arg2);
void func_86000BB0(u8 *arg0);
void func_860018A8(void *arg0);
void func_86001924(void *arg0);
void func_86001A58(u8 *arg0, s32 arg1);
void func_86001CE8(u8 *arg0, f32 *arg1, f32 *arg2);
void func_86001DBC(u8 *arg0);
void func_86001DCC(u8 *arg0);
void func_86001F44(u8 *arg0);
void func_86001FCC(void *arg0);
void func_86002234(u8 *arg0, s32 arg1, f32 arg2, void *arg3, void *arg4);
void func_860023CC(u8 *arg0, f64 arg1);
void func_86002444(u8 *arg0, s32 arg1);
void func_8600297C_padding(void);
void func_860029D0(u8 *arg0);
void func_86002A58(u8 *arg0);
void func_86002B20(u8 *arg0);
void func_86002BF0(u8 *arg0);
void func_86002DA8(u8 *arg0);
void func_86002F5C(u8 *arg0);
void func_86002FB4(u8 *arg0);
void func_86003080(u8 *arg0);
void func_86003124(u8 *arg0);
void func_860032DC(u8 *arg0);
void func_86003754(u8 *arg0);
void func_8600375C(u8 *arg0, u8 *arg1, f64 arg2);
void func_860037D8(u8 *arg0, u8 *arg1, s32 *arg2, f64 *arg3);
void func_86003A0C(u8 *arg0);
void func_86003A98(u8 *arg0);
void func_86003B10(u8 *arg0);
void func_86003C68(u8 *arg0);
void func_86003CFC(u8 *arg0);
void func_86003D54(u8 *arg0);
void func_86003DAC(u8 *arg0);
void func_86003DD0(u8 *arg0);
void func_86003E5C(u8 *arg0);
void func_86003FDC(u8 *arg0, u8 *arg1, f32 arg2);
void func_860041E8(u8 *arg0, u8 *arg1, f32 arg2);
void func_86004544(u8 *arg0);
s32 func_8600476C(u8 *arg0);
s32 func_860047AC(u8 *arg0);
s32 func_860047E8(u8 *arg0);
s32 func_86004840(s32 arg0, void *arg1);
void func_86004840_padding(void);
void func_860049B8(Func860049B8Context *arg0, f64 arg1);
void func_86004BC4(void);
void func_86004BC4_padding(void);
s32 func_86004E84(Func86004E84State *arg0);
s32 func_860053F8(Func860053F8Record *arg0);
s32 func_86005434(s32 arg0);
void func_86005A00(void *arg0, f32 *arg1, f32 *arg2);
void func_86005B3C(u8 *arg0, s32 arg1, s32 arg2, u8 *arg3, s32 arg4);
s32 func_860062E0(s32 arg0, u16 arg1);
void func_860062E0_padding(void);
void func_86006318(s32 arg0);
void func_86006448(s32 arg0);
void func_86006538(s32 arg0);
void func_8600666C(s32 state);
void func_86006774(s32 arg0);
void func_8600688C(u8 *arg0);
void func_86006964(s32 state);
void func_86006C30(s32 arg0);
void func_86006D24(s32 arg0);
void func_860075A8(void *arg0);
void func_860075E4(void *arg0);
void func_86007614(void *arg0);
void func_86007640(u8 *arg0);
void func_86007CB0(void *arg0, void *config, f64 angle, f64 scale);
void func_86007EB4(void *arg0);
f64 func_86007F50(void *arg0, s32 arg1, s32 arg2);
f64 func_86007F6C(void *arg0, void *arg1, f64 coefficient, void *arg4, s32 arg5, f64 arg6);
f64 func_86008038(u8 *arg0, u8 *arg1, void *arg2, s32 arg3, f64 arg4, f64 coefficient, f64 arg7);
f64 func_86008224(Fragment47MotionPrefix *first, Fragment47MotionPrefix *second, f64 divisor, Fragment47SteeringVector *point);
s32 func_86008820(f64 *arg0, f64 *arg1, void *arg2, void *arg3, void *arg4);
f64 func_86008904(Fragment47MotionPrefix *first, Fragment47MotionPrefix *second, f64 divisor, void *point);
f64 func_86008F4C(Fragment47MotionPrefix *object, s32 flag, f64 divisor, Fragment47CurvePrefix *config, f64 threshold, Fragment47SteeringVector *point);
void func_86009260(void *arg0, f64 arg1, void *arg2, s32 arg3, void *arg4);
void func_86009318(void *arg0, void *arg1, s32 arg2);
s32 func_860093AC(Fragment47MotionPrefix *object, Fragment47CurvePrefix *config, f64 threshold);
void func_860095B8(void* arg0, f64 arg1);
void* func_860095DC(void* arg0, f64* arg1, f64* arg2, f64* arg3);
f64 func_860098A8(u8 *arg0);
void func_86009934(Fragment47MotionPrefix *object, f64 parameter);
void func_86009A90(Fragment47CurvePrefix *config, f64 first_angle, f64 second_angle, f64 *destination);
s32 func_86009BE0(s32 arg0, s32 arg1);
s32 func_86009C08(void *arg0, void *arg1);
s32 func_86009EF8(void *arg0, f64 arg1);
s32 func_86009FB8(void *arg0, void *arg1, void *arg2);
s32 func_8600A04C(void *arg0, void *arg1, void *arg2);
f64 func_8600A0C8(void *arg0);
s32 func_8600A1C0(f32 arg0);
void func_8600A5B0(s16 arg0, s16 arg1, u16 arg2, u16 arg3, void *arg4);
void func_8600A650(f32 x, f32 y, f32 width, f32 height, s16 s, s16 t, f32 horizontal_scale, f32 vertical_scale);
u8 * func_8600AAA4(s32 arg0);
void func_8600AAD4(void);
void func_8600ACC4(void *arg0, s32 arg1, s32 arg2, void *arg3, void *arg4);
void func_8600AE6C(u8 *arg0);
void func_8600B100(u32 hold_animation);
void func_8600B328(u32 hold_animation);
void func_8600B468(u8 *arg0, s32 arg1);
void func_8600B51C(s32 arg0, s32 arg1);
void func_8600B610(void);
void func_8600BA50(void);
void func_8600CD10(void **arg0, s32 arg1);
void func_8600CDD0(s32 arg0);
void func_8600CE2C(s32 arg0);
void func_8600CF80(void);
s32 func_8600CFDC(s32 arg0, void *arg1);


s32 func_8600062C(u8 *arg0, f32 *arg1, f32 *arg2);
void func_86001838(s32 arg0, u8 *arg1);
void func_86001AFC(s32 arg0);
void func_86001BFC(u8 *arg0);
void func_86002070(void *arg0, s32 index, f32 radius, void *input_callback, void *context);
s32 func_86002780(s32 event, u8 *node);
s32 func_8600297C(s32 arg0, u8 *arg1);
void func_86003868(u8 *first, u8 *second, void *sound_context, f64 impact);
void func_86003EFC(void *arg0, s32 arg1);
void func_860043B4(register u8 *arg0, void *arg1);
s32 func_86004494(void *arg0, f64 arg1);
void func_86004968(void *arg0);
f64 func_86004EA8(void *arg0, void *arg1);
void func_860057D0(s32 arg0, f64 arg1);
void func_86005CB4(s32 state, f64 step, s32 enabled);
void func_86006364(s32 arg0);
s32 func_860065E8(s32 arg0);
void func_86007300(s32 arg0);
void func_8600734C(s32 arg0);
void func_86007428(s32 arg0);
void func_86007648(s32 arg0, s32 arg1);
void func_860076EC(s32 arg0);
void func_86007A80(void *arg0, f64 arg1);
void func_86007AF8(void *arg0, f64 arg1);
void func_86007B4C(void *arg0, f64 radius);
void func_86007BE4(void *arg0, s32 arg1);
void func_86007E4C(u8 *arg0, s32 arg1, s32 arg2);
f64 func_86008BB4(Fragment47MotionPrefix *object, s32 flag, u8 *point, void *normal, f64 divisor, f64 coefficient, f64 tangent_scale);
f64 func_86008D2C(Fragment47MotionPrefix *object, s32 flag, f64 *point, Fragment47SteeringVector *normal, f64 divisor, void *contact);
s32 func_86008E64(Fragment47MotionPrefix *object, s32 flag, f64 *point, Fragment47SteeringVector *normal);
f64 func_86009C98(void *arg0, f64 arg1, f64 arg2);
void func_86009D7C(void *arg0, f64 arg1, f64 arg2, f64 arg3, s32 arg4);
void func_86009E54(void *destination, void *config, f64 parameter, f64 angle, s32 flags);
void func_8600AB6C(s32 slot, s32 variant, void *context);


extern f64 D_8600E028;
/* f64 math constants; fragment47_251C30.c also passes their addresses to func_87F04314. */
extern f64 D_8600DEB0;
extern f64 D_8600DEE0;
extern f64 D_8600DF20;
/* Flag tested against 0 in fragment47_24AE60.c/2471D0.c. */
extern s32 D_8600E038;

#endif // _FRAGMENT47_H_
