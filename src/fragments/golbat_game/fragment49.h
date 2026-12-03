#ifndef _FRAGMENT49_H_
#define _FRAGMENT49_H_

#include "global.h"
#include "geo.h"

typedef union { f32 f; s32 i; } Coord86100F1C;

typedef struct { u8 pad[0x48]; Coord86100F1C x; Coord86100F1C y; Coord86100F1C z; } Object86100F1C;

typedef struct {
    char pad0[0x10];
    f32 unk10;
    f32 unk14;
    f32 unk18;
    char pad1C[0x28];
    s16 unk44;
    char pad46[2];
    f32 unk48;
    f32 unk4C;
    f32 unk50;
    f32 unk54;
    f32 unk58;
    f32 unk5C;
} Struct861034A8;

typedef struct { u8 data[0x2C]; } E8610;

typedef struct { u8 pad[0x8DE0]; E8610 entries[4]; } C8610;

typedef struct { u32 b31 : 1; u32 b30 : 1; u32 b29 : 1; u32 b28 : 1; u32 rest : 28; } Bf8610;

typedef struct {
    u8 time;
    u8 param;
    u8 kind;
    u8 pad;
} Event86100418;

typedef struct {
    u8 unk_00[0xC];
    s32 flags;
    u8 unk_10[0x17C];
} Golbat49Slot; /* 0x18C bytes */

/* Game context that D_8610AD20 holds the address of (D_8610AD20 is an s32). */
typedef struct {
    /* 0x0000 */ s32 unk_00;
    /* 0x0004 */ u8 pad0004[0x34];
    /* 0x0038 */ s32 unk_38;
    /* 0x003C */ s32 mode;
    /* 0x0040 */ s32 unk_40;
    /* 0x0044 */ u8 pad0044[8];
    /* 0x004C */ s32 unk_4C;
    /* 0x0050 */ u8 pad0050[0x670];
    /* 0x06C0 */ s32 unk_6C0;
    /* 0x06C4 */ s32 unk_6C4;
    /* 0x06C8 */ s32 unk_6C8;
    /* 0x06CC */ u8 pad06CC[0x10];
    /* 0x06DC */ s32 unk_6DC;
    /* 0x06E0 */ s32 unk_6E0;
    /* 0x06E4 */ s32 unk_6E4;
    /* 0x06E8 */ u8 pad06E8[0x14];
    /* 0x06FC */ Golbat49Slot slots[4];
    /* 0x0D2C */ u8 pad0D2C[0x8DE0 - 0xD2C];
    /* 0x8DE0 */ E8610 entries[4];
    /* 0x8E90 */ u8 pad8E90[0x8F18 - 0x8E90];
    /* 0x8F18 */ s32 unk_8F18;
    /* 0x8F1C */ u8 pad8F1C[8];
    /* 0x8F24 */ f32 timer;
    /* 0x8F28 */ s32 sequence[42];
    /* 0x8FD0 */ Event86100418 *current;
    /* 0x8FD4 */ s32 index;
    /* 0x8FD8 */ u8 pad8FD8[0x96F4 - 0x8FD8];
    /* 0x96F4 */ s32 unk_96F4;
    /* 0x96F8 */ s32 unk_96F8;
    /* 0x96FC */ s32 unk_96FC;
    /* 0x9700 */ s32 unk_9700;
    /* 0x9704 */ u8 pad9704[0x9724 - 0x9704];
    /* 0x9724 */ s32 unk_9724;
    /* 0x9728 */ u8 pad9728[0x9768 - 0x9728];
    /* 0x9768 */ f32 f9768;
    f32 f976C;
    f32 f9770;
    f32 f9774;
    f32 f9778;
    f32 f977C;
    u8 s9780;
    s8 s9781;
    s8 s9782;
    s8 s9783;
    f32 f9784;
    f32 f9788;
    f32 f978C;
    f32 f9790;
    f32 f9794;
    f32 f9798;
    f32 f979C;
    f32 f97A0;
    f32 f97A4;
    f32 f97A8;
    f32 f97AC;
    f32 f97B0;
    s32 f97B4;
    s32 f97B8;
    s32 f97BC;
    f32 f97C0;
    f32 f97C4;
    f32 f97C8;
    f32 f97CC;
    f32 f97D0;
    f32 f97D4;
    s8 s97D8;
    u8 s97D9;
    u8 pad97DA[2];
    s32 unk_97DC;
    s32 unk_97E0;
    s8 s97E4;
    u8 pad97E5[3];
    s32 unk_97E8;
} Golbat49Context;

/* The two spellings differ only in IDO's view of the expression; which one a function
 * needs follows its original source, and mixing them in one function changes codegen. */
#define GOLBAT_CTX ((Golbat49Context *)D_8610AD20)
#define GOLBAT_CTX_U32 ((Golbat49Context *)(u32)D_8610AD20)


typedef struct {
    u8 prim_r;
    u8 prim_g;
    u8 prim_b;
    u8 prim_a;
    u8 env_r;
    u8 env_g;
    u8 env_b;
    u8 env_a;
} Func86109D64Color;

/* Function prototypes */
void func_86100020(s8 *arg0, u8 arg1, f32 arg2, f32 arg3, f32 arg4);
void func_861000B8_padding(void);
void func_86100120(void);
void func_861003A4(void);
void func_86100418(void);
void func_8610068C(void);
void func_86100728(void);
void func_86100790(void);
void func_861007D8(void);
void func_86100874(void);
void func_861008E8(void);
void func_86100A58(void);
void func_86100A58_padding(void);
s32 func_86100ACC(s32 a, SceneDirectionalLight *p);
s32 func_86100B34(s32 arg0, SceneDirectionalLight *arg1);
s32 func_86100BA0(s32 arg0, void *arg1);
void func_86100BE0(void *arg0);
void func_86100CFC(void *arg0);
void func_86100DA8(void *arg0);
void func_86100F1C(Object86100F1C *arg0, void *arg1, s32 arg2);
void func_8610109C(void *arg0, void *arg1);
void func_86101558(f32 *arg0, f32 *arg1);
void func_86101558_padding(void);
void func_8610167C(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 *arg6, f32 *arg7);
void func_86101BD8(f32 *arg0, f32 *arg1);
void func_86101E04(f32 arg0, f32 arg1, s32 arg2);
void func_861021A8(f32 *arg0, f32 *arg1);
void func_861023D4(void);
void func_861024C8(void *arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4);
void func_86102908(void *arg0, void *arg1);
void func_86102B30(void *arg0, f32 *arg1, f32 *arg2);
void func_86102B64(void *arg0, f32 *arg1, f32 *arg2);
void func_86102D50(void *arg0);
s32 func_86102E8C(void *arg0);
void func_86102FF0(void);
void func_86103194(void);
s32 func_8610320C(void);
void func_861034A8(Struct861034A8 *arg0, s32 arg1);
void func_8610362C(void);
void func_86103B74(void);
void func_86103C48(void);
void func_861047CC(void *arg0);
void func_861048FC(void **p);
void func_86104948(void);
void func_861049C0(void);
void func_861049C0_padding(void);
void func_86104A3C(void);
void func_86104BEC(void *arg0);
void func_86104CAC(void);
void func_86105008(void);
void func_86105070(void *arg0, f32 *arg1);
void func_8610519C(void);
void func_86105204(void);
void func_861054B0(void);
void func_861056C0(void *arg0, void *arg1);
void func_86105928(f32 *arg0);
void func_86105950(void);
void func_86105AD8(s32 arg0, s32 arg1);
void func_86105CD8(void);
void func_86105F68(s32 arg0, s32 arg1);
s32 func_861060F8(void *arg0, void *arg1);
void func_86106710(void);
s32 func_86106C28(void);
void func_86106C54(void);
void func_86106E7C(s32 arg0, s32 arg1);
void func_86107150(s32 arg0);
void func_86107208(void);
void func_86107360(void);
void func_861075DC(void);
void func_86107A10(void);
void func_86107A10_padding(void);
void func_86107A20(void);
void func_86108018(void);
void func_8610880C(void);
s32 func_86108A50(s32 *arg0);
void func_86108B14(s32 *arg0, s32 *arg1);
void func_86108B28(u8 *arg0, s32 arg1);
void func_86108C90(void);
void func_86108EE4(void);
void func_8610916C(void);
void func_86109318(void);
void func_86109394(void);
void func_86109404(void);
void func_86109510(void);
void func_86109864(void);
s32 fragment49_main(s32 arg0, s32 arg1);
void func_86109AE0(s32 arg0, S1_unk_D_86002F58_004_000 *arg1);
void func_86109D64(s32 arg0, s32 arg1);
void func_86109F78(void *arg0, void *arg1);


void func_861000B8(void *arg0, u16 arg1);
void func_861001A0(void);
void func_86100E20(void *arg0, s32 arg1);
f32 func_861015AC(f32 arg0, f32 arg1);
f32 func_86101758(f32 arg0, f32 arg1);
s32 func_861018D8(f32 arg0, f32 arg1);
s32 func_86101964(f32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
f32 func_86101AEC(s32 arg0, f32 *arg1, f32 *arg2);
s32 func_86101F60(f32 *x_delta, f32 *y_delta, s32 clamp_y);
s32 * func_86102630(s32 arg0);
void func_86102720(void *arg0, void *arg1, f32 arg2);
s32 func_86102C08(void *arg0, s32 arg1);
s32 func_861044EC(void *arg0);
void func_86105508(void);
void func_86105C30(f32 arg0);
void func_86106044(f32 arg0);
void func_861061B0(s32 arg0);
s32 func_86106504(void *arg0);
void func_86106630(void *arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7);
s32 func_86106688(void);
void func_86107098(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7);
void func_861072AC(f32 arg0);
void func_861086AC(void);
void func_86108BE0(s32 arg0, u32 arg1);
void func_861094BC(s32 arg0);
void func_861095EC(void);
void func_86109EAC(void *arg0, s32 arg1, s32 arg2);

#endif // _FRAGMENT49_H_
