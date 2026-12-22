#include "global.h"
#include "fragment79.h"
#include "fragments/battle_engine_support/fragment27.h"
#include "36300.h"
#include "BF50.h"

extern Vec3f *Vec3f_Normalize(Vec3f *);
Vec3f *func_84105880(Vec3f *arg0, Vec3f arg1, Vec3f arg2) {
    arg0->x = arg2.x - arg1.x;
    arg0->y = arg2.y - arg1.y;
    arg0->z = arg2.z - arg1.z;
    if (arg2.x == arg1.x && arg0->y == 0.0f && arg0->z == 0.0f) {
        arg0->x = 0.0f;
        arg0->y = 0.0f;
        arg0->z = 1.0f;
    } else {
        Vec3f_Normalize(arg0);
    }
    return arg0;
}

void BattleAnim_GetPointAlongCameraRay(u8 *arg0, f32 arg1) {
    *(f32 *)(arg0 + 0) = arg1 * *(f32 *)(D_84190114 + 0x58) + *(f32 *)(D_84190114 + 0x40);
    *(f32 *)(arg0 + 4) = arg1 * *(f32 *)(D_84190114 + 0x5C) + *(f32 *)(D_84190114 + 0x44);
    *(f32 *)(arg0 + 8) = arg1 * *(f32 *)(D_84190114 + 0x60) + *(f32 *)(D_84190114 + 0x48);
}

extern u8 *D_84190090;
void func_84105988(u8 *arg0, u8 *arg1) {
    f32 x = ((S1_unk_D_86002F34_00C *)D_84190090)->unk_60.eye.x - ((S1_unk_D_86002F34_00C *)D_84190090)->unk_60.at.x;
    f32 y = ((S1_unk_D_86002F34_00C *)D_84190090)->unk_60.eye.y - ((S1_unk_D_86002F34_00C *)D_84190090)->unk_60.at.y;
    f32 z = ((S1_unk_D_86002F34_00C *)D_84190090)->unk_60.eye.z - ((S1_unk_D_86002F34_00C *)D_84190090)->unk_60.at.z;
    *(s16 *)arg0 = MathUtil_Atan2s(sqrtf(x * x + z * z), y);
    *(s16 *)arg1 = MathUtil_Atan2s(z, x);
}

void func_84105A0C(u8 *arg0) {
    f32 x = ((S1_unk_D_86002F34_00C *)D_84190090)->unk_60.eye.x - ((S1_unk_D_86002F34_00C *)D_84190090)->unk_60.at.x;
    f32 z = ((S1_unk_D_86002F34_00C *)D_84190090)->unk_60.eye.z - ((S1_unk_D_86002F34_00C *)D_84190090)->unk_60.at.z;
    *(s16 *)arg0 = MathUtil_Atan2s(z, x);
}

void func_84105A54(u8 *arg0, u8 *arg1) {
    f32 x = ((S1_unk_D_86002F34_00C *)D_84190090)->unk_60.at.x - ((S1_unk_D_86002F34_00C *)D_84190090)->unk_60.eye.x;
    f32 y = ((S1_unk_D_86002F34_00C *)D_84190090)->unk_60.at.y - ((S1_unk_D_86002F34_00C *)D_84190090)->unk_60.eye.y;
    f32 z = ((S1_unk_D_86002F34_00C *)D_84190090)->unk_60.at.z - ((S1_unk_D_86002F34_00C *)D_84190090)->unk_60.eye.z;
    *(s16 *)arg0 = MathUtil_Atan2s(sqrtf(x * x + z * z), y);
    *(s16 *)arg1 = MathUtil_Atan2s(z, x);
}

void func_84105AD8(u8 *arg0) {
    f32 x = ((S1_unk_D_86002F34_00C *)D_84190090)->unk_60.at.x - ((S1_unk_D_86002F34_00C *)D_84190090)->unk_60.eye.x;
    f32 z = ((S1_unk_D_86002F34_00C *)D_84190090)->unk_60.at.z - ((S1_unk_D_86002F34_00C *)D_84190090)->unk_60.eye.z;
    *(s16 *)arg0 = MathUtil_Atan2s(z, x);
}

void func_84105B20(u8 *arg0, u8 *arg1) {
    *(s16 *)arg0 = *(s16 *)(D_84190114 + 0x76);
    *(s16 *)arg1 = *(s16 *)(D_84190114 + 0x78);
}

void func_84105B44(u8 *arg0) {
    *(s16 *)arg0 = *(s16 *)(D_84190114 + 0x78);
}

void func_84105B58(u8 *arg0, u8 *arg1) {
    *(s16 *)arg0 = *(s16 *)(*(u8 **)&D_84190114 + 0x70);
    *(s16 *)arg1 = *(s16 *)(*(u8 **)&D_84190114 + 0x72);
}

void func_84105B7C(u8 *arg0) {
    *(s16 *)arg0 = *(s16 *)(D_84190114 + 0x72);
}

void func_84105B90(S1_unk_D_86002F34_00C *arg0) {
    u8 *var_s0;

    D_84190090 = arg0;
    D_84190114 = D_84190098;
    MtxF_Copy((u32 *)D_84190114, (u32 *) &arg0->unk_60.mtxf);
    ParticleMath_CopyVec3f((f32 *)(D_84190114 + 64), &arg0->unk_60.eye.x);
    ParticleMath_CopyVec3f((f32 *)(D_84190114 + 76), &arg0->unk_60.at.x);
    var_s0 = D_84190114;
    func_84105A54(var_s0 + 112, var_s0 + 114);
    var_s0 = D_84190114;
    func_84105988(var_s0 + 118, var_s0 + 120);
    var_s0 = D_84190114;
    func_84105880((Vec3f *)(var_s0 + 88),
                  *(Vec3f *)(var_s0 + 64), *(Vec3f *)(var_s0 + 76));
    var_s0 = D_84190114;
    func_84105880((Vec3f *)(var_s0 + 100),
                  *(Vec3f *)(var_s0 + 76), *(Vec3f *)(var_s0 + 64));
}
