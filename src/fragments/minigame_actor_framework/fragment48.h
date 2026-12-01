#ifndef _FRAGMENT48_H_
#define _FRAGMENT48_H_

#include "global.h"

typedef u8 *(*Func87C01730Callback)(s32, s32);

typedef struct {
    s16 unk_00;
    u8 unk_02[2];
    s32 unk_04;
    f32 unk_08;
} unk_func_87C01910;

typedef struct unk_func_87C02488 {
    f64 unk_00[3];
} unk_func_87C02488;

struct Block32 {
    s32 words[8];
};

typedef union F48MtxF {
    f32 mf[4][4];
    struct {
        f32 xx, yx, zx, wx,
            xy, yy, zy, wy,
            xz, yz, zz, wz,
            xw, yw, zw, ww;
    };
} F48MtxF;

typedef struct F48Projection {
    Mtx *projection;
    u16 perspective_norm;
    f32 fovy;
    f32 aspect;
    f32 near_plane;
    f32 far_plane;
    f32 perspective_scale;
} F48Projection;

typedef struct F48Viewport {
    Vp *viewport;
    s16 x, y, width, height;
} F48Viewport;

typedef struct F48CameraView {
    f32 (*view_matrix)[4];
    f32 view[4][4];
    LookAt *look_at;
    Vec3f eye;
    Vec3f at;
    Vec3f up;
} F48CameraView;

typedef struct F48Camera {
    u8 pad[0x18];
    F48Viewport viewport;
    F48Projection projection;
    Mtx *ortho;
    f32 left, right, bottom, top, ortho_near, ortho_far, ortho_scale;
    F48CameraView camera;
} F48Camera;

/* Function prototypes */
f64 func_87C00090(f64 arg0, f64 arg1, f64 arg4);
void func_87C000E4(f64 arg0, f64 arg1);
void * func_87C00144(void *arg0);
void * func_87C00160(void *arg0, void *arg1, void *arg2);
void * func_87C00198(void *arg0, void *arg1, void *arg2);
void * func_87C001D0(void *arg0, void *arg1, void *arg2);
f64 func_87C00208(void *a, void *b);
void * func_87C00238(void *arg0, void *arg1, void *arg2);
void * func_87C002DC(void *arg0, void *arg1);
void * func_87C00308(void *arg0, void *arg1, void *arg2, f64 arg3);
void * func_87C0035C(void *arg0, void *arg1, void *arg2);
void func_87C003BC(void *arg0, void *arg1, void *arg2);
void * func_87C004C4(void *arg0, void *arg1, void *arg2);
f64 func_87C00664(void *arg0);
f64 func_87C0068C(void *arg0);
f64 func_87C006B4(void *arg0, void *arg1);
f64 func_87C006F0(void *arg0, void *arg1);
f32 * func_87C007B0(f32 *arg0, f64 *arg1);
f64 func_87C007DC(const f64 *arg0, const f64 *arg1);
void func_87C00814(void *arg0, void *arg1, void *arg2);
void func_87C00884(f64 *arg0, f64 arg1, f64 arg2, f64 arg3, f64 arg4);
void * func_87C008B0(void *arg0);
void * func_87C008DC(void *arg0, f64 arg1, f64 arg2, f64 arg3, f64 arg4);
void func_87C00908(void *arg0, f64 arg1, f64 arg2, f64 arg3);
void * func_87C00944(void *arg0, void *arg1, void *arg2);
void func_87C00A14(void *arg0, void *arg1, void *arg2);
void * func_87C00A78(void *arg0, void *arg1, void *arg2);
void* func_87C00AE4(void* arg0, void* arg1);
f64 func_87C00B58(u8 *arg0);
void * func_87C00B94(void *arg0, void *arg1);
void * func_87C00C80(void *arg0, void *arg1);
void func_87C010AC(void *arg0, void *arg1, void *arg2);
void * func_87C010D8(void *arg0, void *arg1);
f64 func_87C01100(void *arg0, void *arg1);
void * func_87C01140(void *arg0, void *arg1, void *arg2, f64 weight);
void * func_87C01278(void *arg0, void *arg1);
void func_87C013CC(void *arg0, void *arg1);
void func_87C01540(void *arg0, void *arg1);
void func_87C015E4(void *arg0, void *arg1);
void func_87C01684(void *arg0, void *arg1);
u8 * func_87C01730(void **arg0);
s32 func_87C0177C(s16 *arg0);
void func_87C01888(void *arg0, s32 arg1, s32 arg2);
f32 func_87C018C8(void);
void func_87C01910(void *arg0);
void func_87C019B0(u8 *arg0, s16 arg1);
s32 func_87C019DC(void *arg0);
void func_87C01A90(u8 *arg0);
void func_87C01CBC(u8 *player);
void func_87C01DB8(u8 *arg0, s32 arg1, s32 arg2);
s16 func_87C01E28(u8 *arg0);
void func_87C01E30(void *arg0, void *arg1, s32 arg2);
void func_87C01E98(u8 *arg0, f32 arg1, f32 arg2);
void func_87C01F6C(u8 *arg0, f32 arg1);
f32 func_87C01F78(u8 *arg0);
s32 func_87C01F80(void **arg0);
s32 func_87C01FB0(void **arg0);
s32 func_87C01FE0(void **arg0, s32 arg1);
s32 func_87C02010(void **arg0, s32 arg1);
s32 func_87C02040(void **arg0, s32 arg1);
void func_87C02138(u8 *arg0, f64 arg3, f64 arg4);
void func_87C021A4(u8 *arg0, s32 arg1, u8 *arg2);
void func_87C02488(void* arg0, s32 arg1, void* arg2);
void func_87C02508(s32 arg0);
void func_87C02538(u8 *arg0);
void func_87C02594(u8 *arg0, s32 arg1, s32 arg2);
f64 func_87C025FC(u8 *arg0, u8 *arg1, u8 *arg2);
f64 func_87C02690(u8 *arg0, u8 *arg1, f64 arg2, u8 *arg3, u8 *arg4, f64 arg5);
f64 func_87C02764(u8 *arg0, u8 *arg1, u8 *arg2, u8 *arg3, f64 arg4, f64 arg6, f64 arg8);
void* func_87C0288C(void* arg0, f64* arg1, f64* arg2, f64* arg3);
void func_87C02924(f64 *arg0, f64 *arg1, f64 *arg2, f64 *arg3, f64 arg4);
void func_87C02ADC(u8 *arg0, u8 *arg1, f64 arg2);
void func_87C02C30(u8 *arg0, void *arg1, void *arg2);
void func_87C02D1C(u8 *arg0, u8 *arg1);
s32 func_87C02D80(s32 arg0, void *camera);
void func_87C02DF0(u8 *arg0, s32 arg1, void *arg2, f32 arg3);
void func_87C02E24(u8 *arg0, void *arg1, void *arg2, void *arg3);
void func_87C02F74(u8 *arg0, s32 mode);
void func_87C02F74_padding(void);
void func_87C02FEC(void *arg0, void *arg1, f64 arg2);
s32 func_87C03178(s32 arg0, u8 *arg1);
void func_87C031B8(u8 *arg0);
void * func_87C03370(s32 arg0, s32 arg1);
s32 func_87C0379C(u8 *arg0);
void func_87C037B0(void);
void func_87C037B0_padding(void);
f32 func_87C039D4(u8 *arg0, Vec3f *arg1, f32 *arg2);
f32 func_87C03B10(u8 *arg0, f32 *arg1);
void func_87C03B60(u8 *arg0, Vec3f *arg1, s8 *arg2);


f64 fragment48_main(f64 arg0);
void * func_87C002A8(void *arg0, void *arg1, f64 arg2);
void func_87C00628(s32 arg0, s32 arg1, s32 arg2);
void * func_87C00718(void *arg0, void *arg1, f64 arg2);
void func_87C00BC8(void *arg0, void *arg1);
void* func_87C00BF4(void* arg0, void* arg1, f64 arg2);
f64 MathUtil_Atan2d_fragment48(f64 arg0, f64 arg1);
f64 func_87C00F9C(f64 arg0);
void func_87C01048(void *arg0, void *arg1, void *arg2, f64 arg3);
u8 * func_87C017D0(void **arg0, s32 arg1);
u8 * func_87C0182C(void **arg0, s32 arg1);
void func_87C02080(u8 *arg0, f64 arg3, u8 *arg4);
f64 func_87C022A0(void *arg0, void *arg1, void *arg2, f64 arg3, f64 arg4, f64 arg5, f64 arg6);


extern u8 D_87C04168[];

#endif // _FRAGMENT48_H_
