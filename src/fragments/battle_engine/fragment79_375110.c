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

void BattleAnim_GetPointAlongCameraRay(Vec3f *arg0, f32 arg1) {
    arg0->x = D_84190114->unk_40.x + (arg1 * D_84190114->unk_58.x);
    arg0->y = D_84190114->unk_40.y + (arg1 * D_84190114->unk_58.y);
    arg0->z = D_84190114->unk_40.z + (arg1 * D_84190114->unk_58.z);
}

void func_84105988(s16 *arg0, s16 *arg1) {
    f32 x = D_84190090->unk_60.eye.x - D_84190090->unk_60.at.x;
    f32 y = D_84190090->unk_60.eye.y - D_84190090->unk_60.at.y;
    f32 z = D_84190090->unk_60.eye.z - D_84190090->unk_60.at.z;
    *arg0 = MathUtil_Atan2s(sqrtf(x * x + z * z), y);
    *arg1 = MathUtil_Atan2s(z, x);
}

void func_84105A0C(s16 *arg0) {
    f32 x = D_84190090->unk_60.eye.x - D_84190090->unk_60.at.x;
    f32 z = D_84190090->unk_60.eye.z - D_84190090->unk_60.at.z;
    *arg0 = MathUtil_Atan2s(z, x);
}

void func_84105A54(s16 *arg0, s16 *arg1) {
    f32 x = D_84190090->unk_60.at.x - D_84190090->unk_60.eye.x;
    f32 y = D_84190090->unk_60.at.y - D_84190090->unk_60.eye.y;
    f32 z = D_84190090->unk_60.at.z - D_84190090->unk_60.eye.z;
    *arg0 = MathUtil_Atan2s(sqrtf(x * x + z * z), y);
    *arg1 = MathUtil_Atan2s(z, x);
}

void func_84105AD8(s16 *arg0) {
    f32 x = D_84190090->unk_60.at.x - D_84190090->unk_60.eye.x;
    f32 z = D_84190090->unk_60.at.z - D_84190090->unk_60.eye.z;
    *arg0 = MathUtil_Atan2s(z, x);
}

void func_84105B20(s16 *arg0, s16 *arg1) {
    *arg0 = D_84190114->unk_76;
    *arg1 = D_84190114->unk_78;
}

void func_84105B44(s16 *arg0) {
    *arg0 = D_84190114->unk_78;
}

void func_84105B58(s16 *arg0, s16 *arg1) {
    *arg0 = D_84190114->unk_70;
    *arg1 = D_84190114->unk_72;
}

void func_84105B7C(s16 *arg0) {
    *arg0 = D_84190114->unk_72;
}

void func_84105B90(S1_unk_D_86002F34_00C *arg0) {
    unk_D_84190098 *var_s0;

    D_84190090 = arg0;
    D_84190114 = &D_84190098;
    MtxF_Copy(&D_84190114->unk_00, &arg0->unk_60.mtxf);
    ParticleMath_CopyVec3f(&D_84190114->unk_40.x, &arg0->unk_60.eye.x);
    ParticleMath_CopyVec3f(&D_84190114->unk_4C.x, &arg0->unk_60.at.x);
    var_s0 = D_84190114;
    func_84105A54(&var_s0->unk_70, &var_s0->unk_72);
    var_s0 = D_84190114;
    func_84105988(&var_s0->unk_76, &var_s0->unk_78);
    var_s0 = D_84190114;
    func_84105880(&var_s0->unk_58, var_s0->unk_40, var_s0->unk_4C);
    var_s0 = D_84190114;
    func_84105880(&var_s0->unk_64, var_s0->unk_4C, var_s0->unk_40);
}
