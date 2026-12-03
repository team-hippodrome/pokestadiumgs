#include "global.h"
#include "fragment79.h"
#include "dp_intro.h"
#include "3280.h"

void func_8410AE50(u8 *arg0, s16 a1, s16 a2, s16 a3, s16 a4) {
    *(s16 *)(arg0 + 0x9A) = a1;
    *(s16 *)(arg0 + 0x9C) = a2;
    *(s16 *)(arg0 + 0x9E) = a3;
    *(s16 *)(arg0 + 0xA0) = a4;
}
extern void GeoCamera_SetViewport(u8 *, s16, s16, s16, s16);
extern void GeoCamera_SetPerspective(u8 *, s32, f32, f32);
extern void func_80038E14(u8 *, s32, s32, s32, f32, f32, f32, s32);
void func_8410AE8C(u8 *arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4) {
    GeoCamera_SetViewport(arg0, arg1, arg2, arg3, *(s16 *)((u8 *)&arg4 + 2));
    GeoCamera_SetPerspective(arg0, *(s32 *)(arg0 + 0x2C), 20.0f, 6400.0f);
    func_80038E14(arg0, *(s32 *)(arg0 + 0xA8), *(s32 *)(arg0 + 0xAC), *(s32 *)(arg0 + 0xB0),
                  ((S1_unk_D_86002F34_00C *)arg0)->unk_60.at.x, ((S1_unk_D_86002F34_00C *)arg0)->unk_60.at.y,
                  ((S1_unk_D_86002F34_00C *)arg0)->unk_60.at.z, 0);
}

extern void func_8410AE8C(u8 *, s16, s16, s16, s32);
void func_8410AF1C(void) {
    extern void func_8410AE8C(u8 *, s16, s16, s16, s32);

    func_8410AE50(D_841911E0, 0, 0, 0x140, 0x78);
    func_8410AE8C(D_84190428, ((unk_D_841911E0 *)D_841911E0)->unk_9A, ((unk_D_841911E0 *)D_841911E0)->unk_9C,
                  ((unk_D_841911E0 *)D_841911E0)->unk_9E, (s32)((unk_D_841911E0 *)D_841911E0)->unk_A0);
    func_8410AE50(D_841911E4, 0, 0x78, 0x140, 0x78);
    func_8410AE8C(D_841910E0, ((unk_D_841911E0 *)D_841911E4)->unk_9A, ((unk_D_841911E0 *)D_841911E4)->unk_9C,
                  ((unk_D_841911E0 *)D_841911E4)->unk_9E, (s32)((unk_D_841911E0 *)D_841911E4)->unk_A0);
    D_841910E0[1] = (u8)(D_841910E0[1] | 0x10);
}
extern void func_8410AE8C(u8 *, s16, s16, s16, s32);
void func_8410AFD4(void) {
    func_8410AE50(D_841911E0, 0, 0, 0xA0, 0xF0);
    func_8410AE8C(D_84190428, ((unk_D_841911E0 *)D_841911E0)->unk_9A, ((unk_D_841911E0 *)D_841911E0)->unk_9C,
                  ((unk_D_841911E0 *)D_841911E0)->unk_9E, (s32)((unk_D_841911E0 *)D_841911E0)->unk_A0);
    func_8410AE50(D_841911E4, 0xA0, 0, 0xA0, 0xF0);
    func_8410AE8C(D_841910E0, ((unk_D_841911E0 *)D_841911E4)->unk_9A, ((unk_D_841911E0 *)D_841911E4)->unk_9C,
                  ((unk_D_841911E0 *)D_841911E4)->unk_9E, (s32)((unk_D_841911E0 *)D_841911E4)->unk_A0);
    D_841910E0[1] = (u8)(D_841910E0[1] | 0x10);
}
void func_8410B08C(void) {
    extern void func_8410AE8C(u8 *, s16, s16, s16, s32);
    func_8410AE8C(D_84190428, ((unk_D_841911E0 *)D_841911E0)->unk_9A, ((unk_D_841911E0 *)D_841911E0)->unk_9C,
                  ((unk_D_841911E0 *)D_841911E0)->unk_9E, (s32)((unk_D_841911E0 *)D_841911E0)->unk_A0);
    func_8410AE8C(D_841910E0, ((unk_D_841911E0 *)D_841911E4)->unk_9A, ((unk_D_841911E0 *)D_841911E4)->unk_9C,
                  ((unk_D_841911E0 *)D_841911E4)->unk_9E, (s32)((unk_D_841911E0 *)D_841911E4)->unk_A0);
    D_841910E0[1] = (u8)(D_841910E0[1] | 0x10);
}
extern void func_8411EF18(u8 *);
extern void func_8410AE8C(u8 *, s16, s16, s16, s32);
extern void func_841112C8(void);
void func_8410B104(void) {
    if (D_841910E0[1] & 0x10) {
        ((unk_D_841911E0 *)D_841911E0)->unk_9A = 0;
        ((unk_D_841911E0 *)D_841911E0)->unk_9C = 0;
        ((unk_D_841911E0 *)D_841911E0)->unk_9E = 0x140;
        ((unk_D_841911E0 *)D_841911E0)->unk_A0 = 0xF0;
        func_8410AE8C(D_84190428, ((unk_D_841911E0 *)D_841911E0)->unk_9A, ((unk_D_841911E0 *)D_841911E0)->unk_9C,
                      ((unk_D_841911E0 *)D_841911E0)->unk_9E, (s32)((unk_D_841911E0 *)D_841911E0)->unk_A0);
        D_841910E0[1] &= 0xFFEF;
        D_84190428[1] |= 0x10;
    }
    func_841112C8();
    func_8411EF18((u8 *)D_84191208);
    func_8411EF18((u8 *)D_8419120C);
}
extern void func_8410AE8C(u8 *, s16, s16, s16, s32);
extern void func_84111248();
void func_8410B1CC(void) {
    func_8410AE8C(D_841910E0, *(s16 *)((u8 *)(D_841911E4) + (0x9A)), *(s16 *)((u8 *)(D_841911E4) + (0x9C)),
                  *(s16 *)((u8 *)(D_841911E4) + (0x9E)), (s32)(*(s16 *)((u8 *)(D_841911E4) + (0xA0))));
    *(u8 *)((u8 *)(D_84190428) + (1)) = (u8)(*(u8 *)((u8 *)(D_84190428) + (1)) & 0xFFEF);
    func_84111248();
}
extern void func_841112C8();
void func_8410B224(void) {
    func_8410AE8C(D_84190428, *(s16 *)((u8 *)(D_841911E0) + (0x9A)), *(s16 *)((u8 *)(D_841911E0) + (0x9C)),
                  *(s16 *)((u8 *)(D_841911E0) + (0x9E)), (s32)(*(s16 *)((u8 *)(D_841911E0) + (0xA0))));
    *(u8 *)((u8 *)(D_841910E0) + (1)) = (u8)(*(u8 *)((u8 *)(D_841910E0) + (1)) & 0xFFEF);
    func_841112C8();
}

void func_8410B27C(u8 *arg0, u8 *arg1) {
    D_841911E0 = main_pool_alloc(0xA4, 0);
    *(u8 **)D_841911E0 = arg0;
    D_841911E4 = main_pool_alloc(0xA4, 0);
    *(u8 **)D_841911E4 = arg1;
}

extern void func_84111248();
void func_8410B2DC(u8 *arg0, u8 *arg1) {
    ((S1_unk_D_86002F34_00C *)arg0)->unk_24.near = 20.0f;
    ((S1_unk_D_86002F34_00C *)arg0)->unk_24.far = 6400.0f;
    ((S1_unk_D_86002F34_00C *)arg0)->unk_24.fovy = 45.0f;
    *(f32 *)(arg1 + 0x34) = 20.0f;
    *(f32 *)(arg1 + 0x38) = 6400.0f;
    *(f32 *)(arg1 + 0x2C) = 45.0f;
    func_84111248();
    func_841112C8();
}
u8 *func_8410B330(u8 *arg0) {
    if (arg0 == *(u8 **)D_841911E0)
        return D_841911E0;
    return D_841911E4;
}
extern f32 *Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);

void func_8410B35C(u8 *arg0, void *arg1, s16 arg2) {
    D_841911E8 = func_8410B330(arg0);
    ((unk_D_841911E0 *)D_841911E8)->unk_84 = ((unk_D_84191200 *)arg1)->unk_644;
    ((unk_D_841911E0 *)D_841911E8)->unk_80 = ((unk_D_84191200 *)arg1)->unk_640;
    ((unk_D_841911E0 *)D_841911E8)->unk_7C = ((unk_D_84191200 *)arg1)->unk_654;
    ((unk_D_841911E0 *)D_841911E8)->unk_74 = ((unk_D_84191200 *)arg1)->unk_64C;
    Vec3f_SetComponentsDuplicate((f32 *)(D_841911E8 + 0x5C), ((unk_D_84191200 *)arg1)->unk_634,
                                 ((unk_D_84191200 *)arg1)->unk_638, ((unk_D_84191200 *)arg1)->unk_63C);
    Vec3f_SetComponentsDuplicate((f32 *)(D_841911E8 + 0x50), ((unk_D_84191200 *)arg1)->unk_634,
                                 ((unk_D_84191200 *)arg1)->unk_638, ((unk_D_84191200 *)arg1)->unk_63C);
    Vec3f_SetComponentsDuplicate((f32 *)(arg0 + 0xB4), ((unk_D_841911E0 *)D_841911E8)->unk_5C,
                                 ((unk_D_841911E0 *)D_841911E8)->unk_60, ((unk_D_841911E0 *)D_841911E8)->unk_64);
}
/* mkdraft:func_8410B420 begin */
extern u8 D_8418455C;
extern s32 func_8411DC80(u16, s32 *, s32);
extern s32 func_8411E140(s32);
extern void func_8410B35C(u8 *, void *, s16);
extern void func_800371B4(u8 *, u8 *, f32, s16, s16);
extern f32 *Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);

void func_8410B420(u8 *arg0, void *arg1, s16 arg2) {
    s16 var_s2;
    s16 var_t6 = 1;
    u8 *temp_v1;

    D_841911E8 = func_8410B330(arg0);
    if (func_8411DC80(((unk_D_84191200 *)arg1)->unk_61F, (s32 *)&D_8418393C, 8) != 0) {
        var_s2 = (s16)func_8411E140((s32)arg1);
    } else {
        var_s2 = ((unk_D_84191200 *)arg1)->unk_000.unk_01E.y;
    }
    if (var_s2 < 0) {
        var_t6 = -1;
    }
    func_8410B35C(arg0, arg1, var_s2);
    temp_v1 = (u8 *)&D_8418455C + (*(s32 *)((u8 *)&arg2 - 2) * 0x1C);
    ((unk_D_841911E0 *)D_841911E8)->unk_90 = *(s16 *)temp_v1;
    ((unk_D_841911E0 *)D_841911E8)->unk_92 = (*(s16 *)(temp_v1 + 2) * var_t6) + var_s2;
    ((unk_D_841911E0 *)D_841911E8)->unk_74 *= *(f32 *)(temp_v1 + 4);
    ((unk_D_841911E0 *)D_841911E8)->unk_88 = *(f32 *)(temp_v1 + 0x10);
    ((S1_unk_D_86002F34_00C *)arg0)->unk_24.fovy = 45.0f;
    ((unk_D_841911E0 *)D_841911E8)->unk_88 = 45.0f;
    func_800371B4(D_841911E8 + 0x50, arg0 + 0xA8, ((unk_D_841911E0 *)D_841911E8)->unk_74,
                  ((unk_D_841911E0 *)D_841911E8)->unk_90, (s32)((unk_D_841911E0 *)D_841911E8)->unk_92);
    Vec3f_SetComponentsDuplicate((f32 *)(D_841911E8 + 0x68), ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.x,
                                 ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.y,
                                 ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.z);
}
/* mkdraft:func_8410B420 end */

void func_8410B578(f32 arg0) {
    ((unk_D_841911E0 *)D_841911E0)->unk_8C = arg0;
    *(u16 *)(D_841911E0 + 0x96) = 0;
}
void func_8410B594(u8 *arg0) {
    extern void func_8411E084(u8 *, f32 *);
    extern f32 *Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);
    f32 values[3];

    func_8411E084(arg0, values);
    Vec3f_SetComponentsDuplicate(&((unk_D_841911E0 *)D_841911E0)->unk_5C, values[0],
                                 values[1] + *(f32 *)(D_841911E0 + 0x7C), values[2]);
    Vec3f_SetComponentsDuplicate(&((unk_D_841911E0 *)D_841911E0)->unk_50, values[0],
                                 values[1] + *(f32 *)(D_841911E0 + 0x7C), values[2]);
}
extern void func_80037120(void *, void *, f32 *, s16 *, s16 *);
extern void func_841203B4(u8 *, f32, f32);
void func_8410B60C(u8 *arg0, void *arg1, u8 *arg2, u8 *arg3) {
    f32 target[3];
    f32 pos[3];
    f32 distance;
    s16 angle1;
    s16 angle0;

    func_841203B4(arg2 + 0x44, 0.15f, 0.03f);
    func_800371B4(arg3, (u8 *)target, ((unk_D_841911E0 *)arg2)->unk_40 * 1.3f, ((unk_D_841911E0 *)arg2)->unk_3C,
                  ((unk_D_841911E0 *)arg2)->unk_3E);
    Vec3f_SetComponentsDuplicate(pos, ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.x,
                                 ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.y,
                                 ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.z);
    func_80037120(pos, target, &distance, &angle0, &angle1);
    func_800371B4((u8 *)pos, arg0 + 0xA8, ((unk_D_841911E0 *)arg2)->unk_44 * distance, angle0, angle1);
    if (((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.y <= 10.0f) {
        ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.y = 10.0f;
    }
}
extern f32 *Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);
extern void func_80037120(void *, void *, f32 *, s16 *, s16 *);
extern void Camera_ComputeEyeFromAngles(u8 *, u8 *, f32, s16, s32);
extern s32 func_8411DC80(u16, s32 *, s32);
extern void func_841203B4(u8 *, f32, f32);
void func_8410B704(u8 *arg0, void *arg1, u8 *arg2, u8 *arg3) {
    extern s32 D_84183930[];
    f32 target[3];
    f32 pos[3];
    f32 distance;
    s16 angle1;
    s16 angle0;
    f32 padding[2];
    f32 scaled;
    if (func_8411DC80(*(u16 *)(arg2 + 0x98), D_84183930, 12) != 0) {
        Camera_ComputeEyeFromAngles(arg3, (u8 *)target, ((unk_D_841911E0 *)arg2)->unk_40,
                                    ((unk_D_841911E0 *)arg2)->unk_3C, ((unk_D_841911E0 *)arg2)->unk_3E);
        Vec3f_SetComponentsDuplicate(pos, ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.x,
                                     ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.y,
                                     ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.z);
        func_80037120((s32)pos, (s32)target, (s32 *)&distance, &angle0, &angle1);
        Camera_ComputeEyeFromAngles((u8 *)pos, arg0 + 0xA8, distance, angle0, angle1);
        if (((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.y <= 10.0f) {
            ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.y = 10.0f;
        }
    } else {
        func_841203B4(arg2 + 0x44, ((unk_D_841911E0 *)arg2)->unk_4C, ((unk_D_841911E0 *)arg2)->unk_48);
        Camera_ComputeEyeFromAngles(arg3, (u8 *)target, ((unk_D_841911E0 *)arg2)->unk_40,
                                    ((unk_D_841911E0 *)arg2)->unk_3C, ((unk_D_841911E0 *)arg2)->unk_3E);
        Vec3f_SetComponentsDuplicate(pos, ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.x,
                                     ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.y,
                                     ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.z);
        func_80037120((s32)pos, (s32)target, (s32 *)&distance, &angle0, &angle1);
        Camera_ComputeEyeFromAngles((u8 *)pos, arg0 + 0xA8, ((unk_D_841911E0 *)arg2)->unk_44 * distance, angle0,
                                    angle1);
        if (((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.y <= 10.0f) {
            ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.y = 10.0f;
        }
    }
}

extern u8 D_8418455C;
void func_8410B884(u8 *arg0, void *arg1, u8 *arg2, s16 arg3) {
    s32 var_v0;
    void *temp_v1;

    var_v0 = 1;
    if (arg3 < 0) {
        var_v0 = -1;
    }
    temp_v1 = ((((unk_D_841911E0 *)arg2)->unk_98 * 0x1C) + &D_8418455C);
    ((unk_D_841911E0 *)arg2)->unk_3C = *(s16 *)((u8 *)temp_v1 + 8);
    ((unk_D_841911E0 *)arg2)->unk_3E = (*(s16 *)((u8 *)temp_v1 + 0xA) * var_v0) + arg3;
    ((unk_D_841911E0 *)arg2)->unk_40 = ((unk_D_84191200 *)arg1)->unk_64C * *(f32 *)((u8 *)temp_v1 + 0xC);
    ((unk_D_841911E0 *)arg2)->unk_4C = *(f32 *)((u8 *)temp_v1 + 0x14);
    ((unk_D_841911E0 *)arg2)->unk_48 = *(f32 *)((u8 *)temp_v1 + 0x18);
}

void func_8410B8FC(f32 *arg0, f32 *arg1, s16 arg2) {
    s32 index;

    index = (u16)arg2 >> 4;
    arg0[0] = arg1[0] * D_80088E50[index] + arg1[2] * D_80087E50[index];
    arg0[2] = -arg1[0] * D_80087E50[index] + arg1[2] * D_80088E50[index];
}
/* mkdraft:func_8410B974 begin */
extern s32 func_8411DC80(u16, s32 *, s32);
extern f32 func_8411E1CC(u8 *);
extern void func_8410B8FC(f32 *, f32 *, s16);
extern void func_8411E0A4(void *, void *, void *);
extern s32 func_8411E1F8(void *);
extern void func_80037120(void *, void *, f32 *, s16 *, s16 *);

extern f32 *Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);

// Sets the model target point at D_841911E8 + 0x5C and + 0x50 from position, which
// func_8410B8FC fills from arg1 + 0x634 and the yaw tables at D_80087E50/D_80088E50.
// Height is arg1 + 0x638 plus a 200 unit base with species offsets from arg1 + 0x1A.
// The result is copied to the eye at arg0 + 0xB4. While the arg1 + 0x7EA flag is set,
// func_8411E0A4 supplies an alternate position whose distance is compared against the
// radius at D_841911E8 + 0x80 before the eye is refreshed.

void func_8410B974(u8 *arg0, void *arg1, s16 arg2, s32 arg3, s32 arg4) {
    f32 position[3];
    s16 species;
    f32 height;
    f32 offset;
    f32 distance;
    s16 angle1;
    s16 angle2;
    s32 unused0; // FAKE: unused local preserves the original 0x58 byte stack frame; diff score 256 without it.

    D_841911E8 = func_8410B330(arg0);
    ((unk_D_841911E0 *)D_841911E8)->unk_84 = ((unk_D_84191200 *)arg1)->unk_644;
    ((unk_D_841911E0 *)D_841911E8)->unk_80 = ((unk_D_84191200 *)arg1)->unk_640;
    ((unk_D_841911E0 *)D_841911E8)->unk_7C = ((unk_D_84191200 *)arg1)->unk_654;
    ((unk_D_841911E0 *)D_841911E8)->unk_74 = ((unk_D_84191200 *)arg1)->unk_64C;
    if (func_8411DC80((u16)arg3, (s32 *)&D_84183970, 24) != 0) {
        if (((unk_D_84191200 *)arg1)->unk_000.modelId == 95) {
            ((unk_D_841911E0 *)D_841911E8)->unk_78 = func_8411E1CC((s32)arg1) * 0.2f;
        } else {
            ((unk_D_841911E0 *)D_841911E8)->unk_78 = func_8411E1CC((s32)arg1) * 0.6f;
        }
    } else {
        ((unk_D_841911E0 *)D_841911E8)->unk_78 = 0.0f;
    }
    func_8410B8FC(position, (f32 *)((u8 *)arg1 + 0x634), arg2);
    position[0] += ((unk_D_84191200 *)arg1)->unk_000.unk_024.x;
    position[2] += ((unk_D_84191200 *)arg1)->unk_000.unk_024.z;
    position[0] += ((unk_D_841911E0 *)D_841911E8)->unk_78 * D_80087E50[(u16)arg2 >> 4];
    position[2] += ((unk_D_841911E0 *)D_841911E8)->unk_78 * D_80088E50[(u16)arg2 >> 4];
    Vec3f_SetComponentsDuplicate((f32 *)(D_841911E8 + 0x5C), position[0], ((unk_D_84191200 *)arg1)->unk_638,
                                 position[2]);
    Vec3f_SetComponentsDuplicate((f32 *)(D_841911E8 + 0x50), position[0], ((unk_D_84191200 *)arg1)->unk_638,
                                 position[2]);
    if (((*(u16 *)(((u8(*)[16])(u8 *)D_84193DD0)[func_8411E1F8((s32)arg1)] + 0x12) & 2) != 0) ||
        ((((unk_D_84191200 *)arg1)->unk_7F4 & 8) != 0)) {
        offset = 200.0f + ((unk_D_84191200 *)arg1)->unk_638;
        height = offset;
        species = ((unk_D_84191200 *)arg1)->unk_000.modelId;
        if (species == 163) {
            height = offset + 30.0f;
        }
        if (species == 84) {
            height = offset + 50.0f;
        }
        if (species == 85) {
            height = offset + 50.0f;
        }
        Vec3f_SetComponentsDuplicate((f32 *)(D_841911E8 + 0x5C), position[0], height, position[2]);
        Vec3f_SetComponentsDuplicate((f32 *)(D_841911E8 + 0x50), position[0], height, position[2]);
    }
    if ((((unk_D_84193DD0 *)D_84193DD0)->unk_04 == 8) || (((unk_D_84193DD0 *)D_84193DD0)->unk_04 == 4)) {
        if ((*(u16 *)(((u8(*)[16])(u8 *)D_84193DD0)[func_8411E1F8((s32)arg1)] + 0x12) & 4) != 0) {
            ((unk_D_841911E0 *)D_841911E8)->unk_60 = 30.0f;
            ((unk_D_841911E0 *)D_841911E8)->unk_54 = 30.0f;
        }
    } else {
        if (((*(u16 *)(((u8(*)[16])(u8 *)D_84193DD0)[func_8411E1F8((s32)arg1)] + 0x12) & 4) != 0) ||
            ((((unk_D_84191200 *)arg1)->unk_7F4 & 0x10) != 0)) {
            ((unk_D_841911E0 *)D_841911E8)->unk_60 = 30.0f;
            ((unk_D_841911E0 *)D_841911E8)->unk_54 = 30.0f;
        }
    }
    if (*(u16 *)(((u8(*)[16])(u8 *)D_84193DD0)[func_8411E1F8((s32)arg1)] + 0xE) == 0) {
        if (arg4 == 1) {
            ((unk_D_841911E0 *)D_841911E8)->unk_60 = 50.0f;
            ((unk_D_841911E0 *)D_841911E8)->unk_54 = 50.0f;
        }
    }
    Vec3f_SetComponentsDuplicate((f32 *)(arg0 + 0xB4), ((unk_D_841911E0 *)D_841911E8)->unk_5C,
                                 ((unk_D_841911E0 *)D_841911E8)->unk_60, ((unk_D_841911E0 *)D_841911E8)->unk_64);
    if (((unk_D_84191200 *)arg1)->unk_7EA != 0) {
        if (*(u16 *)(((u8(*)[16])(u8 *)D_84193DD0)[func_8411E1F8((s32)arg1)] + 0x10) != 0x20) {
            func_8411E0A4(arg1, position, D_841911E8);
            func_80037120(position, (u8 *)D_841911E8 + 0x50, &distance, &angle1, &angle2);
            if (((unk_D_841911E0 *)D_841911E8)->unk_80 < distance) {
                Vec3f_SetComponentsDuplicate((f32 *)(D_841911E8 + 0x5C), position[0], position[1], position[2]);
                Vec3f_SetComponentsDuplicate((f32 *)(arg0 + 0xB4), ((unk_D_841911E0 *)D_841911E8)->unk_5C,
                                             ((unk_D_841911E0 *)D_841911E8)->unk_60,
                                             ((unk_D_841911E0 *)D_841911E8)->unk_64);
            }
        }
    }
}
/* mkdraft:func_8410B974 end */

extern s16 D_84190520[];

extern s16 func_8411E1D4(void *);

extern void func_8410BDA0(u8 *, s32);

void func_8410BDA0(u8 *arg0, s32 arg1) {
    f32 scale;
    s16 side;
    D_841911E8 = func_8410B330(arg0);
    side = func_8411E1D4((void *)arg1);
    if (D_841911F9 == 5)
        scale = 0.085f;
    else
        scale = 0.1f;
    ((unk_D_841911E0 *)D_841911E8)->unk_68 += 1.0f;
    if (((unk_D_841911E0 *)D_841911E8)->unk_68 >= D_841851BC[D_841911F9][0]) {
        ((unk_D_841911E0 *)D_841911E8)->unk_68 = D_841851BC[D_841911F9][0];
    }
    ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.z =
        ((f32)(&D_84190520[D_841851BC[D_841911F9][6]])[(s16)((unk_D_841911E0 *)D_841911E8)->unk_68] * scale) *
        (D_80088E50[(u16)(*(s16 *)((u8 *)arg1 + 0x20) + 0x4000) >> 4] * side);
    ((unk_D_841911E0 *)D_841911E8)->unk_6C += 1.0f;
    if (((unk_D_841911E0 *)D_841911E8)->unk_6C >= D_841851BC[D_841911F9][1]) {
        ((unk_D_841911E0 *)D_841911E8)->unk_6C = D_841851BC[D_841911F9][1];
    }
    ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.y =
        (f32)(&D_84190520[D_841851BC[D_841911F9][7]])[(s16)((unk_D_841911E0 *)D_841911E8)->unk_6C] * 0.1f;
    ((unk_D_841911E0 *)D_841911E8)->unk_70 += 1.0f;
    if (((unk_D_841911E0 *)D_841911E8)->unk_70 >= D_841851BC[D_841911F9][2]) {
        ((unk_D_841911E0 *)D_841911E8)->unk_70 = D_841851BC[D_841911F9][2];
    }
    ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.x =
        ((f32)(&D_84190520[D_841851BC[D_841911F9][8]])[(s16)((unk_D_841911E0 *)D_841911E8)->unk_70] * scale) * side +
        (side * -150);
    ((unk_D_841911E0 *)D_841911E8)->unk_5C += 1.0f;
    if (((unk_D_841911E0 *)D_841911E8)->unk_5C >= D_841851BC[D_841911F9][3]) {
        ((unk_D_841911E0 *)D_841911E8)->unk_5C = D_841851BC[D_841911F9][3];
    }
    ((S1_unk_D_86002F34_00C *)arg0)->unk_60.at.z =
        ((f32)(&D_84190520[D_841851BC[D_841911F9][9]])[(s16)((unk_D_841911E0 *)D_841911E8)->unk_5C] * scale) *
        (D_80088E50[(u16)(*(s16 *)((u8 *)arg1 + 0x20) + 0x4000) >> 4] * side);
    ((unk_D_841911E0 *)D_841911E8)->unk_60 += 1.0f;
    if (((unk_D_841911E0 *)D_841911E8)->unk_60 >= D_841851BC[D_841911F9][4]) {
        ((unk_D_841911E0 *)D_841911E8)->unk_60 = D_841851BC[D_841911F9][4];
    }
    ((S1_unk_D_86002F34_00C *)arg0)->unk_60.at.y =
        (f32)(&D_84190520[D_841851BC[D_841911F9][10]])[(s16)((unk_D_841911E0 *)D_841911E8)->unk_60] * 0.1f;
    ((unk_D_841911E0 *)D_841911E8)->unk_64 += 1.0f;
    if (((unk_D_841911E0 *)D_841911E8)->unk_64 >= D_841851BC[D_841911F9][5]) {
        ((unk_D_841911E0 *)D_841911E8)->unk_64 = D_841851BC[D_841911F9][5];
    }
    ((S1_unk_D_86002F34_00C *)arg0)->unk_60.at.x =
        ((f32)(&D_84190520[D_841851BC[D_841911F9][11]])[(s16)((unk_D_841911E0 *)D_841911E8)->unk_64] * scale) * side +
        (side * -150);
}

extern void func_8410BDA0(u8 *, s32);
extern f32 *Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);
extern void func_84120BB4(u8 *, s32);
void func_8410C304(u8 *arg0, s32 arg1, s32 arg2) {
    u8 *temp_v0;
    temp_v0 = func_8410B330(arg0);
    D_841911E8 = temp_v0;
    func_84120BB4(arg0, arg1);
    ((unk_D_841911E0 *)D_841911E8)->unk_50 = func_8411E1D4(arg1) * -150.0f;
    ((unk_D_841911E0 *)D_841911E8)->unk_54 = 20.0f;
    ((unk_D_841911E0 *)D_841911E8)->unk_58 = 0.0f;
    ((unk_D_841911E0 *)D_841911E8)->unk_74 = 180.0f;
    ((S1_unk_D_86002F34_00C *)arg0)->unk_24.fovy = 45.0f;
    ((unk_D_841911E0 *)D_841911E8)->unk_88 = 45.0f;
    Vec3f_SetComponentsDuplicate((f32 *)(D_841911E8 + 0x68), -1.0f, -1.0f, -1.0f);
    Vec3f_SetComponentsDuplicate((f32 *)(D_841911E8 + 0x5C), -1.0f, -1.0f, -1.0f);
    func_8410BDA0(arg0, arg1);
}
/* mkdraft:func_8410C400 begin */
extern s32 BattleAnim_StepToS16(s16 *, s16, s16);

void func_8410C400(u8 *arg0, u8 *arg1, f32 arg2, f32 arg3, f32 arg4, s16 arg5) {
    f32 target[3];
    f32 pos[3];
    f32 pad1[3]; // FAKE: never referenced; the original frame leaves 12 unused bytes between pos and distance (score
                 // without it: 134).
    f32 distance;
    s16 angle1;
    s16 angle0;
    s32 pad2[2]; // FAKE: never referenced; restores the original 0x60-byte frame (score without it: 146).

    D_841911E8 = func_8410B330(arg0);
    if (arg4 != 0.0f) {
        BattleAnim_StepToS16((s16 *)(D_841911E8 + 0x3C), -0xFA4, arg5);
        func_841203B4(D_841911E8 + 0x44, 0.15f, 0.03f);
        func_841203B4(arg0 + 0xB8, arg3, ((unk_D_841911E0 *)D_841911E8)->unk_44 * arg4);
        ((unk_D_841911E0 *)D_841911E8)->unk_54 = ((S1_unk_D_86002F34_00C *)arg0)->unk_60.at.y;
        func_800371B4(D_841911E8 + 0x50, (u8 *)target, arg2, ((unk_D_841911E0 *)D_841911E8)->unk_3C,
                      ((unk_D_841911E0 *)D_841911E8)->unk_3E);
        Vec3f_SetComponentsDuplicate(pos, ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.x,
                                     ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.y,
                                     ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.z);
        func_80037120(pos, (u8 *)target, &distance, &angle0, &angle1);
        func_800371B4((u8 *)pos, arg0 + 0xA8, ((unk_D_841911E0 *)D_841911E8)->unk_44 * distance, angle0, angle1);
        return;
    }
    func_8410BDA0(arg0, arg1);
}
/* mkdraft:func_8410C400 end */

/* mkdraft:func_8410C544 begin */
// func_8410C544 battle-camera setter; sibling of func_8410B420 (same store pairs).
// The func_800371B4 first argument must be spelled arg0 + 0xB4, not D_841911E8 + 0x10
// (a different address: D_841911E8 = func_8410B330(arg0) = arg0 + 0x64, so +0x10 is
// arg0 + 0x74): the target hoists `addiu a0, s0, 0xB4` out of arg0 across the
// multu/mflo pair, which only schedules when a0 is arg0-relative.
extern u8 D_8418455C;
extern s32 func_8411DC80(u16, s32 *, s32);
extern s32 func_8411E140(s32);
extern void func_84120BB4(u8 *, s32);
extern void func_8410B974(u8 *, void *, s16, s32, s32);
extern void func_800371B4(u8 *, u8 *, f32, s16, s16);
extern f32 *Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);

void func_8410C544(u8 *arg0, void *arg1, s32 arg2) {
    s16 angle;
    s16 side;
    u8 *record;
    f32 speed;
    record = &D_8418455C;
    side = 1;
    D_841911E8 = func_8410B330(arg0);
    func_84120BB4(arg0, (s32)arg1);
    if (func_8411DC80(((unk_D_84191200 *)arg1)->unk_61F, (s32 *)&D_8418393C, 8)) {
        angle = func_8411E140((s32)arg1);
    } else {
        angle = ((unk_D_84191200 *)arg1)->unk_000.unk_01E.y;
    }
    if (angle < 0) {
        side = -1;
    }
    ((unk_D_841911E0 *)D_841911E8)->unk_44 = 0.0f;
    func_8410B974(arg0, arg1, angle, arg2, 1);
    ((unk_D_841911E0 *)D_841911E8)->unk_90 = *(s16 *)(record + arg2 * 0x1C);
    ((unk_D_841911E0 *)D_841911E8)->unk_92 = (*(s16 *)(record + arg2 * 0x1C + 2) * side) + angle;
    ((unk_D_841911E0 *)D_841911E8)->unk_74 *= *(f32 *)(record + arg2 * 0x1C + 4);
    ((unk_D_841911E0 *)D_841911E8)->unk_88 = *(f32 *)(record + arg2 * 0x1C + 0x10);
    ((S1_unk_D_86002F34_00C *)arg0)->unk_24.fovy = 45.0f;
    ((unk_D_841911E0 *)D_841911E8)->unk_88 = 45.0f;
    speed = (f32)side * -150.0f;
    ((S1_unk_D_86002F34_00C *)arg0)->unk_60.at.x = speed;
    ((unk_D_841911E0 *)D_841911E8)->unk_50 = speed;
    ((S1_unk_D_86002F34_00C *)arg0)->unk_60.at.y = 20.0f;
    ((unk_D_841911E0 *)D_841911E8)->unk_54 = 20.0f;
    ((S1_unk_D_86002F34_00C *)arg0)->unk_60.at.z = 0.0f;
    ((unk_D_841911E0 *)D_841911E8)->unk_58 = 0.0f;
    ((unk_D_841911E0 *)D_841911E8)->unk_74 = 50.0f;
    func_800371B4(arg0 + 0xB4, arg0 + 0xA8, ((unk_D_841911E0 *)D_841911E8)->unk_74,
                  ((unk_D_841911E0 *)D_841911E8)->unk_90, (s32)((unk_D_841911E0 *)D_841911E8)->unk_92);
    Vec3f_SetComponentsDuplicate((f32 *)(D_841911E8 + 0x68), ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.x,
                                 ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.y,
                                 ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.z);
}
/* mkdraft:func_8410C544 end */

extern s32 BattleAnim_StepToS16(s16 *, s16, s16);
extern void func_841203B4(u8 *, f32, f32);
extern void func_800371B4(u8 *, u8 *, f32, s16, s16);
extern f32 *Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);
extern void func_80037120(void *, void *, f32 *, s16 *, s16 *);

void func_8410C720(u8 *arg0, u8 *arg1, f32 arg2, f32 arg3, f32 arg4, s32 arg5) {
    f32 target[3];
    f32 pos[3];
    f32 distance;
    s16 angle1;
    s16 angle0;

    D_841911E8 = func_8410B330(arg0);
    BattleAnim_StepToS16((s16 *)(D_841911E8 + 0x3C), -0xE38, *(s16 *)((u8 *)&arg5 + 2));
    func_841203B4(arg0 + 0xB8, arg3, ((unk_D_841911E0 *)D_841911E8)->unk_44 * arg4);
    ((unk_D_841911E0 *)D_841911E8)->unk_54 = ((S1_unk_D_86002F34_00C *)arg0)->unk_60.at.y;
    func_841203B4(D_841911E8 + 0x44, 0.15f, 0.03f);
    func_800371B4(D_841911E8 + 0x50, (u8 *)target, arg2, ((unk_D_841911E0 *)D_841911E8)->unk_3C,
                  ((unk_D_841911E0 *)D_841911E8)->unk_3E);
    Vec3f_SetComponentsDuplicate(pos, ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.x,
                                 ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.y,
                                 ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.z);
    func_80037120((s32)pos, (s32)target, (s32 *)&distance, &angle0, &angle1);
    func_800371B4((u8 *)pos, arg0 + 0xA8, ((unk_D_841911E0 *)D_841911E8)->unk_44 * distance, angle0, angle1);
}
void func_8410C840(u8 *arg0, void *arg1, u8 *arg2, u8 *arg3) {
    f32 target[3];
    f32 pos[3];
    f32 distance;
    s16 angle1;
    s16 angle0;
    s32 pad[2]; // FAKE: unused; restores the original 0x50-byte frame.

    BattleAnim_StepToS16((s16 *)(arg2 + 0x3C), 0xAAA, 100);
    func_841203B4(arg2 + 0x44, 0.2f, 0.06f);
    func_800371B4(arg3, (u8 *)target, ((unk_D_841911E0 *)arg2)->unk_40, ((unk_D_841911E0 *)arg2)->unk_3C,
                  ((unk_D_841911E0 *)arg2)->unk_3E);
    Vec3f_SetComponentsDuplicate(pos, ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.x,
                                 ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.y,
                                 ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.z);
    func_80037120(pos, target, &distance, &angle0, &angle1);
    func_800371B4((u8 *)pos, arg0 + 0xA8, ((unk_D_841911E0 *)arg2)->unk_44 * distance, angle0, angle1);
    if (((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.y <= 5.0f) {
        ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.y = 5.0f;
    }
}
extern u8 D_8418455C;
extern s32 func_8411DC80(u16, s32 *, s32);
extern s32 func_8411E140(s32);
extern void func_8410B974(u8 *, void *, s16, s32, s32);
extern void Camera_ComputeEyeFromAngles(u8 *, u8 *, f32, s16, s32);
extern f32 *Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);
void func_8410C934(u8 *arg0, s32 arg1, s16 arg2) {
    s16 var_a2;
    s16 var_t6 = 1;
    u8 *temp_v1;
    u8 *arg1_ptr = (u8 *)(u32)arg1;

    D_841911E8 = func_8410B330(arg0);
    if (func_8411DC80(arg1_ptr[0x61F], (s32 *)&D_8418393C, 8) != 0) {
        var_a2 = (s16)func_8411E140(arg1);
    } else {
        var_a2 = *(s16 *)(arg1_ptr + 0x20);
    }
    if (var_a2 < 0) {
        var_t6 = -1;
    }
    ((unk_D_841911E0 *)D_841911E8)->unk_44 = 0.0f;
    func_8410B974(arg0, arg1_ptr, var_a2, *(s32 *)((u8 *)&arg2 - 2), 1);
    temp_v1 = (u8 *)&D_8418455C + (*(s32 *)((u8 *)&arg2 - 2) * 0x1C);
    ((unk_D_841911E0 *)D_841911E8)->unk_90 = *(s16 *)temp_v1;
    ((unk_D_841911E0 *)D_841911E8)->unk_92 = (*(s16 *)(temp_v1 + 2) * var_t6) + var_a2;
    ((unk_D_841911E0 *)D_841911E8)->unk_74 *= *(f32 *)(temp_v1 + 4);
    ((unk_D_841911E0 *)D_841911E8)->unk_88 = *(f32 *)(temp_v1 + 0x10);
    if ((*(s32 *)((u8 *)&arg2 - 2) == 0x24) || (temp_v1 == (u8 *)&D_84184968) || (temp_v1 == (u8 *)&D_84184984)) {
        ((S1_unk_D_86002F34_00C *)arg0)->unk_24.fovy = 80.0f;
        ((unk_D_841911E0 *)D_841911E8)->unk_88 = 80.0f;
    } else {
        ((S1_unk_D_86002F34_00C *)arg0)->unk_24.fovy = 45.0f;
        ((unk_D_841911E0 *)D_841911E8)->unk_88 = 45.0f;
    }
    Camera_ComputeEyeFromAngles(D_841911E8 + 0x50, arg0 + 0xA8, ((unk_D_841911E0 *)D_841911E8)->unk_74,
                                ((unk_D_841911E0 *)D_841911E8)->unk_90, (s32)((unk_D_841911E0 *)D_841911E8)->unk_92);
    Vec3f_SetComponentsDuplicate((f32 *)(D_841911E8 + 0x68), ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.x,
                                 ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.y,
                                 ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.z);
}
extern void Camera_ComputeEyeFromAngles(u8 *, u8 *, f32, s16, s32);
extern void func_8410B974(u8 *, void *, s16, s32, s32);
extern s32 func_8411DC80(u16, s32 *, s32);
extern s32 func_8411E140(s32);
void func_8410CAE4(u8 *arg0, s32 arg1, s16 arg2) {
    s16 var_a2;
    s16 var_t6 = 1;
    u8 *temp_v1;
    u8 *arg1_ptr = (u8 *)(u32)arg1;

    D_841911E8 = func_8410B330(arg0);
    if (func_8411DC80(arg1_ptr[0x61F], (s32 *)&D_8418393C, 8) != 0) {
        var_a2 = (s16)func_8411E140(arg1);
    } else {
        var_a2 = *(s16 *)(arg1_ptr + 0x20);
    }
    if (var_a2 < 0) {
        var_t6 = -1;
    }
    ((unk_D_841911E0 *)D_841911E8)->unk_44 = 0.0f;
    func_8410B974(arg0, arg1_ptr, var_a2, *(s32 *)((u8 *)&arg2 - 2), 0);
    temp_v1 = (u8 *)&D_8418455C + (*(s32 *)((u8 *)&arg2 - 2) * 0x1C);
    ((unk_D_841911E0 *)D_841911E8)->unk_90 = *(s16 *)temp_v1;
    ((unk_D_841911E0 *)D_841911E8)->unk_92 = (*(s16 *)(temp_v1 + 2) * var_t6) + var_a2;
    ((unk_D_841911E0 *)D_841911E8)->unk_74 *= *(f32 *)(temp_v1 + 4);
    ((unk_D_841911E0 *)D_841911E8)->unk_88 = *(f32 *)(temp_v1 + 0x10);
    if ((*(s32 *)((u8 *)&arg2 - 2) == 0x24) || (temp_v1 == (u8 *)&D_84184968) || (temp_v1 == (u8 *)&D_84184984)) {
        ((S1_unk_D_86002F34_00C *)arg0)->unk_24.fovy = 80.0f;
        ((unk_D_841911E0 *)D_841911E8)->unk_88 = 80.0f;
    } else {
        ((S1_unk_D_86002F34_00C *)arg0)->unk_24.fovy = 45.0f;
        ((unk_D_841911E0 *)D_841911E8)->unk_88 = 45.0f;
    }
    Camera_ComputeEyeFromAngles(D_841911E8 + 0x50, arg0 + 0xA8, ((unk_D_841911E0 *)D_841911E8)->unk_74,
                                ((unk_D_841911E0 *)D_841911E8)->unk_90, (s32)((unk_D_841911E0 *)D_841911E8)->unk_92);
    Vec3f_SetComponentsDuplicate((f32 *)(D_841911E8 + 0x68), ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.x,
                                 ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.y,
                                 ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.z);
}
/* mkdraft:func_8410CC90 begin */
extern s32 func_8411DC80(u16, s32 *, s32);
extern s32 func_8411E140(s32);
extern f32 *Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);

void func_8410CC90(u8 *arg0, s32 arg1, s16 arg2) {
    s16 var_a2;
    u8 *arg1_ptr = (u8 *)(u32)arg1;

    D_841911E8 = func_8410B330(arg0);
    var_a2 = arg1_ptr[0x61F];
    if (func_8411DC80(var_a2, (s32 *)&D_8418393C, 8) != 0) {
        func_8411E140(arg1);
    } else {
        var_a2 = *(s16 *)(arg1_ptr + 0x20);
        // FAKE: self-assign keeps var_a2 live across the branch, which forces the D_841911E8 `la` temp into t0 on both
        // paths
        var_a2 = var_a2;
    }
    ((unk_D_841911E0 *)D_841911E8)->unk_44 = 0.0f;
    ((S1_unk_D_86002F34_00C *)arg0)->unk_24.fovy = 45.0f;
    ((unk_D_841911E0 *)D_841911E8)->unk_88 = 45.0f;
    Vec3f_SetComponentsDuplicate((f32 *)(D_841911E8 + 0x68), ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.x,
                                 ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.y,
                                 ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.z);
}
/* mkdraft:func_8410CC90 end */

extern u8 D_8418455C;
extern s32 func_8411DC80(u16, s32 *, s32);
extern s32 func_8411E140(s32);
extern void func_8410B8FC(f32 *, f32 *, s16);
extern void func_8411E0A4(void *, void *, void *);
extern void func_800371B4(u8 *, u8 *, f32, s16, s16);
extern f32 *Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);

/* arg2 is an index into the 0x1C-byte camera parameter table at D_8418455C.
   The retail code reads it as a full word (lw at 0x48(sp), no sign extension),
   so the definition takes s32 even though callers pass an s16. */

void func_8410CD3C(u8 *arg0, s32 arg1, s32 arg2) {
    s16 var_s2;
    s16 var_t6 = 1;
    f32 sp30[3];

    D_841911E8 = func_8410B330(arg0);
    if (func_8411DC80(((unk_D_84191200 *)arg1)->unk_61F, (s32 *)&D_8418393C, 8) != 0) {
        var_s2 = (s16)func_8411E140(arg1);
    } else {
        var_s2 = ((unk_D_84191200 *)arg1)->unk_000.unk_01E.y;
    }
    ((unk_D_841911E0 *)D_841911E8)->unk_78 = 0.0f;
    if (var_s2 < 0) {
        var_t6 = -1;
    }
    ((unk_D_841911E0 *)D_841911E8)->unk_44 = 0.0f;
    ((unk_D_841911E0 *)D_841911E8)->unk_84 = ((unk_D_84191200 *)arg1)->unk_644;
    ((unk_D_841911E0 *)D_841911E8)->unk_80 = ((unk_D_84191200 *)arg1)->unk_640;
    ((unk_D_841911E0 *)D_841911E8)->unk_7C = ((unk_D_84191200 *)arg1)->unk_654;
    ((unk_D_841911E0 *)D_841911E8)->unk_74 = ((unk_D_84191200 *)arg1)->unk_64C;
    func_8410B8FC(sp30, (f32 *)((u8 *)arg1 + 0x634), var_s2);
    sp30[0] += ((unk_D_84191200 *)arg1)->unk_000.unk_024.x;
    sp30[2] += ((unk_D_84191200 *)arg1)->unk_000.unk_024.z;
    Vec3f_SetComponentsDuplicate((f32 *)(D_841911E8 + 0x5C), sp30[0], ((unk_D_84191200 *)arg1)->unk_638, sp30[2]);
    Vec3f_SetComponentsDuplicate((f32 *)(D_841911E8 + 0x50), sp30[0], ((unk_D_84191200 *)arg1)->unk_638, sp30[2]);
    func_8411E0A4((void *)arg1, sp30, D_841911E8);
    Vec3f_SetComponentsDuplicate((f32 *)(D_841911E8 + 0x5C), sp30[0], sp30[1], sp30[2]);
    Vec3f_SetComponentsDuplicate((f32 *)(D_841911E8 + 0x50), sp30[0], sp30[1], sp30[2]);
    Vec3f_SetComponentsDuplicate((f32 *)(arg0 + 0xB4), sp30[0], sp30[1], sp30[2]);
    ((unk_D_841911E0 *)D_841911E8)->unk_90 = *(s16 *)((u8 *)&D_8418455C + (arg2 * 0x1C));
    ((unk_D_841911E0 *)D_841911E8)->unk_92 = (*(s16 *)((u8 *)&D_8418455C + (arg2 * 0x1C) + 2) * var_t6) + var_s2;
    ((unk_D_841911E0 *)D_841911E8)->unk_74 *= *(f32 *)((u8 *)&D_8418455C + (arg2 * 0x1C) + 4);
    ((unk_D_841911E0 *)D_841911E8)->unk_88 = *(f32 *)((u8 *)&D_8418455C + (arg2 * 0x1C) + 0x10);
    ((S1_unk_D_86002F34_00C *)arg0)->unk_24.fovy = 45.0f;
    ((unk_D_841911E0 *)D_841911E8)->unk_88 = 45.0f;
    func_800371B4(D_841911E8 + 0x50, arg0 + 0xA8, ((unk_D_841911E0 *)D_841911E8)->unk_74,
                  ((unk_D_841911E0 *)D_841911E8)->unk_90, (s32)((unk_D_841911E0 *)D_841911E8)->unk_92);
    Vec3f_SetComponentsDuplicate((f32 *)(D_841911E8 + 0x68), ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.x,
                                 ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.y,
                                 ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.z);
}

extern void func_80037120(void *, void *, f32 *, s16 *, s16 *);
extern void func_8411E0A4(void *, void *, void *);
extern void func_841203B4(u8 *, f32, f32);
void BattleAnim_UpdateCameraHeightTarget(u8 *arg0, u8 *arg1) {
    f32 position[3];
    f64 separation;
    f32 distance;
    s16 angle_x;
    s16 angle_y;
    D_841911E8 = func_8410B330(arg0);
    func_8411E0A4(arg1, position, D_841911E8);
    func_80037120(position, D_841911E8 + 80, &distance, &angle_x, &angle_y);
    separation = distance;
    if (((unk_D_841911E0 *)D_841911E8)->unk_80 * 0.6 < separation) {
        func_841203B4(D_841911E8 + 96, position[1], 0.3f);
    }
    ((S1_unk_D_86002F34_00C *)arg0)->unk_60.at.y = ((unk_D_841911E0 *)D_841911E8)->unk_60;
}

void BattleAnim_ModelDispatch_024(u8 *arg0, s32 arg1) {
    extern void func_841203B4(u8 *, f32, f32);
    if (((S1_unk_D_86002F34_00C *)arg0)->unk_60.at.y <= ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.y) {
        return;
    }
    func_841203B4(arg0 + 0xAC, ((S1_unk_D_86002F34_00C *)arg0)->unk_60.at.y, 0.02f);
}
void func_8410D088(u8 *arg0, void *arg1) {
    f32 target[3];
    f32 pos[3]; // FAKE: unused; restores the original 0x50-byte frame.
    f32 distance;
    s16 angle0;
    s16 angle1;

    D_841911E8 = func_8410B330(arg0);
    if (((unk_D_841911E0 *)D_841911E8)->unk_60 <= 0.0f) {
        return;
    }
    func_8411E0A4(arg1, target, D_841911E8);
    func_80037120(target, D_841911E8 + 0x50, &distance, &angle0, &angle1);
    if (((unk_D_841911E0 *)D_841911E8)->unk_80 < distance) {
        func_800371B4((u8 *)target, D_841911E8 + 0x5C, ((unk_D_841911E0 *)D_841911E8)->unk_84 * 0.9f * distance, angle0,
                      angle1);
        ((S1_unk_D_86002F34_00C *)arg0)->unk_60.at.y = ((unk_D_841911E0 *)D_841911E8)->unk_60;
    }
}
/* mkdraft:func_8410D174 begin */
extern void func_8411E0A4(void *, void *, void *);
extern f32 *Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);
extern void func_80037120(void *, void *, f32 *, s16 *, s16 *);
extern s32 func_8411DC80(u16, s32 *, s32);
extern void func_800371B4(u8 *, u8 *, f32, s16, s16);

void func_8410D174(u8 *arg0, void *arg1) {
    f32 target[3];
    f32 pos[3]; // FAKE: unused; restores the original 0x58-byte frame.
    f32 distance;
    f32 offset;
    s16 angle0;
    s16 angle1;

    offset = 0.0f;
    D_841911E8 = func_8410B330(arg0);
    if (((unk_D_84191200 *)arg1)->unk_7EA == 1) {
        func_8411E0A4(arg1, target, D_841911E8);
    } else {
        Vec3f_SetComponentsDuplicate(target, ((unk_D_841911E0 *)D_841911E8)->unk_50,
                                     ((unk_D_841911E0 *)D_841911E8)->unk_54, ((unk_D_841911E0 *)D_841911E8)->unk_58);
    }
    ((unk_D_84191200 *)arg1)->unk_7EA = 1;
    func_80037120(target, arg0 + 0xB4, &distance, &angle0, &angle1);
    if (func_8411DC80(*(u16 *)((u8 *)arg1 + 0x1A), (s32 *)&D_84183988, 0x38) != 0) {
        return;
    }
    if (((unk_D_84191200 *)arg1)->unk_000.modelId == 0xA1) {
        offset = 2.0f;
    }
    if (distance > ((unk_D_841911E0 *)D_841911E8)->unk_80) {
        func_800371B4((u8 *)target, arg0 + 0xB4, distance * 0.2f + offset, angle0, angle1);
    } else if (distance > ((unk_D_841911E0 *)D_841911E8)->unk_80 * 0.9f) {
        func_800371B4((u8 *)target, arg0 + 0xB4, distance * 0.3f + offset, angle0, angle1);
    } else if (distance > ((unk_D_841911E0 *)D_841911E8)->unk_80 * 0.8f) {
        func_800371B4((u8 *)target, arg0 + 0xB4, distance * 0.4f + offset, angle0, angle1);
    } else if (distance > ((unk_D_841911E0 *)D_841911E8)->unk_80 * 0.7f) {
        func_800371B4((u8 *)target, arg0 + 0xB4, distance * 0.5f + offset, angle0, angle1);
    } else if (distance > ((unk_D_841911E0 *)D_841911E8)->unk_80 * 0.6f) {
        func_800371B4((u8 *)target, arg0 + 0xB4, distance * 0.6f + offset, angle0, angle1);
    } else if (distance > ((unk_D_841911E0 *)D_841911E8)->unk_80 * 0.5f) {
        func_800371B4((u8 *)target, arg0 + 0xB4, distance * 0.7f + offset, angle0, angle1);
    } else if (distance > ((unk_D_841911E0 *)D_841911E8)->unk_80 * 0.4f) {
        func_800371B4((u8 *)target, arg0 + 0xB4, distance * 0.8f, angle0, angle1);
    } else if (distance > ((unk_D_841911E0 *)D_841911E8)->unk_80 * 0.3f) {
        func_800371B4((u8 *)target, arg0 + 0xB4, distance * 0.9f, angle0, angle1);
    } else if (distance > ((unk_D_841911E0 *)D_841911E8)->unk_80 * 0.2f) {
        func_800371B4((u8 *)target, arg0 + 0xB4, distance * 0.9f, angle0, angle1);
    } else if (distance > ((unk_D_841911E0 *)D_841911E8)->unk_80 * 0.1f) {
        func_800371B4((u8 *)target, arg0 + 0xB4, distance * 0.9f, angle0, angle1);
    } else {
        func_800371B4((u8 *)target, arg0 + 0xB4, distance * 0.9f, angle0, angle1);
    }
}
/* mkdraft:func_8410D174 end */

extern void func_800371B4(u8 *, u8 *, f32, s16, s16);
void BattleAnim_AdjustCameraDistanceMild(u8 *arg0, f32 distance, s16 angle_x, s16 angle_y, u8 *origin, u8 *target) {
    if (distance > *(f32 *)(arg0 + 128) * 1.5f) {
        func_800371B4(origin, target, distance * 0.68f, angle_x, angle_y);
    } else if (distance > *(f32 *)(arg0 + 128) * 1.4f) {
        func_800371B4(origin, target, distance * 0.71f, angle_x, angle_y);
    } else if (distance > *(f32 *)(arg0 + 128) * 1.3f) {
        func_800371B4(origin, target, distance * 0.72f, angle_x, angle_y);
    } else if (distance > *(f32 *)(arg0 + 128) * 1.2f) {
        func_800371B4(origin, target, distance * 0.73f, angle_x, angle_y);
    } else if (distance > *(f32 *)(arg0 + 128) * 1.1f) {
        func_800371B4(origin, target, distance * 0.74f, angle_x, angle_y);
    } else if (distance > *(f32 *)(arg0 + 128) * 1.0f) {
        func_800371B4(origin, target, distance * 0.75f, angle_x, angle_y);
    } else if (distance > *(f32 *)(arg0 + 128) * 0.9f) {
        func_800371B4(origin, target, distance * 0.76f, angle_x, angle_y);
    } else if (distance > *(f32 *)(arg0 + 128) * 0.8f) {
        func_800371B4(origin, target, distance * 0.78f, angle_x, angle_y);
    } else if (distance > *(f32 *)(arg0 + 128) * 0.7f) {
        func_800371B4(origin, target, distance * 0.80f, angle_x, angle_y);
    } else if (distance > *(f32 *)(arg0 + 128) * 0.6f) {
        func_800371B4(origin, target, distance * 0.86f, angle_x, angle_y);
    } else if (distance > *(f32 *)(arg0 + 128) * 0.5f) {
        func_800371B4(origin, target, distance * 0.95f, angle_x, angle_y);
    } else if (distance > *(f32 *)(arg0 + 128) * 0.4f) {
        func_800371B4(origin, target, distance * 0.99f, angle_x, angle_y);
    }
}
extern void func_800371B4(u8 *, u8 *, f32, s16, s16);
void BattleAnim_AdjustCameraDistanceLowerBands(u8 *arg0, f32 distance, s16 angle_x, s16 angle_y, u8 *origin,
                                               u8 *target) {
    if (distance > *(f32 *)(arg0 + 128) * 1.6f) {
        func_800371B4(origin, target, distance * 0.6f, angle_x, angle_y);
    } else if (distance > *(f32 *)(arg0 + 128) * 1.5f) {
        func_800371B4(origin, target, distance * 0.75f, angle_x, angle_y);
    } else if (distance > *(f32 *)(arg0 + 128) * 1.4f) {
        func_800371B4(origin, target, distance * 0.85f, angle_x, angle_y);
    }
}

extern void func_800371B4(u8 *, u8 *, f32, s16, s16);
void BattleAnim_AdjustCameraDistanceStrong(u8 *arg0, f32 distance, s16 angle_x, s16 angle_y, u8 *origin, u8 *target) {
    if (distance > *(f32 *)(arg0 + 128) * 1.5f) {
        func_800371B4(origin, target, distance * 0.3f, angle_x, angle_y);
    } else if (distance > *(f32 *)(arg0 + 128) * 1.4f) {
        func_800371B4(origin, target, distance * 0.41f, angle_x, angle_y);
    } else if (distance > *(f32 *)(arg0 + 128) * 1.3f) {
        func_800371B4(origin, target, distance * 0.42f, angle_x, angle_y);
    } else if (distance > *(f32 *)(arg0 + 128) * 1.2f) {
        func_800371B4(origin, target, distance * 0.43f, angle_x, angle_y);
    } else if (distance > *(f32 *)(arg0 + 128) * 1.1f) {
        func_800371B4(origin, target, distance * 0.44f, angle_x, angle_y);
    } else if (distance > *(f32 *)(arg0 + 128) * 1.0f) {
        func_800371B4(origin, target, distance * 0.45f, angle_x, angle_y);
    } else if (distance > *(f32 *)(arg0 + 128) * 0.9f) {
        func_800371B4(origin, target, distance * 0.56f, angle_x, angle_y);
    } else if (distance > *(f32 *)(arg0 + 128) * 0.8f) {
        func_800371B4(origin, target, distance * 0.58f, angle_x, angle_y);
    } else if (distance > *(f32 *)(arg0 + 128) * 0.7f) {
        func_800371B4(origin, target, distance * 0.6f, angle_x, angle_y);
    } else if (distance > *(f32 *)(arg0 + 128) * 0.6f) {
        func_800371B4(origin, target, distance * 0.66f, angle_x, angle_y);
    } else if (distance > *(f32 *)(arg0 + 128) * 0.5f) {
        func_800371B4(origin, target, distance * 0.75f, angle_x, angle_y);
    } else if (distance > *(f32 *)(arg0 + 128) * 0.4f) {
        func_800371B4(origin, target, distance * 0.89f, angle_x, angle_y);
    }
}

void BattleAnim_AdjustCameraDistance(u8 *arg0, f32 distance, s16 pitch, s16 angle, u8 *from, u8 *to) {
    if (distance > *(f32 *)(arg0 + 128) * 1.7f) {
        func_800371B4(from, to, distance * 0.6f, pitch, angle);
    } else if (distance > *(f32 *)(arg0 + 128) * 1.6f) {
        func_800371B4(from, to, distance * 0.75f, pitch, angle);
    } else if (distance > *(f32 *)(arg0 + 128) * 1.5f) {
        func_800371B4(from, to, distance * 0.85f, pitch, angle);
    }
}
/* mkdraft:func_8410DFC4 begin */
extern void func_80037120(void *, void *, f32 *, s16 *, s16 *);
extern void func_841203B4(u8 *, f32, f32);
extern f32 *Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);
extern void func_800371B4(u8 *, u8 *, f32, s16, s16);
extern s32 func_8411E1F8(void *);
extern void func_8411E0A4(void *, void *, void *);
// Camera placement for the model behind arg0 (D_841911E8 = func_8410B330(arg0)) during
// a move (arg1). Four early returns skip frames where the table entry selected by
// func_8411E1F8(arg1) out of D_84193DD0 has 0x4 set at +0x12 or 0x20 at +0x10, where
// arg1->unk7F4 has 0x10 set, or where the arg1->unk34 timer is at or below 0.1.
//
// pos is filled by func_8411E0A4 on the first frame (arg1->unk7EA != 1) and from
// D_841911E8->unk50/54/58 on later frames; arg1->unk7EA is then set to 1. Beyond
// unk80 of the model the target is arg0->unkB4 and func_80037120 measures pos against
// it; otherwise the target is unk5C, func_80037120 measures unk50 against it, and
// func_800371B4 pulls target 0.9 of the way toward unk50. Both paths copy the target
// back into D_841911E8->unk5C/unk64 and arg0->unkB4/unkBC.
//
// `height` is D_841911E8->unk54 for move 0xE8 and in the near path, and the previous
// pos[1] otherwise. One of the BattleAnim_AdjustCameraDistance variants is picked from
// the |height - unk60| error against the unk80 distance bands, and
// func_841203B4(D_841911E8 + 0x60, height, rate) moves unk60 by that fraction.
//
// The arg1->unk1A move table: 0xE8, 0x24 and 0xE2 use AdjustCameraDistanceLowerBands,
// 0x57, 0x9C, 0x49 and 0x71 use AdjustCameraDistanceStrong, 0x9B uses
// AdjustCameraDistance (and the 1.2f/1.1f rate pair), everything else
// AdjustCameraDistanceMild.

void func_8410DFC4(u8 *arg0, void *arg1) {
    f32 pos[3];
    f32 target[3];
    f32 height;
    f32 distance;
    s16 angle0;
    s16 angle1;
    f32 var_fv0;
    D_841911E8 = func_8410B330(arg0);
    if ((*((u16 *)(((u8 *)((u8(*)[0x10])D_84193DD0)[func_8411E1F8(arg1)]) + 0x12))) & 4) {
        return;
    }
    if ((*((u16 *)(((u8 *)arg1) + 0x7F4))) & 0x10) {
        return;
    }
    if ((*((u16 *)(((u8 *)((u8(*)[0x10])D_84193DD0)[func_8411E1F8(arg1)]) + 0x10))) == 0x20) {
        return;
    }
    if ((*((f32 *)(((u8 *)arg1) + 0x34))) <= 0.1f) {
        return;
    }
    {
        if ((*((s16 *)(((u8 *)arg1) + 0x7EA))) == 1) {
            func_8411E0A4(arg1, pos, D_841911E8);
        } else {
            Vec3f_SetComponentsDuplicate(pos, *((f32 *)(((u8 *)D_841911E8) + 0x50)),
                                         *((f32 *)(((u8 *)D_841911E8) + 0x54)), *((f32 *)(((u8 *)D_841911E8) + 0x58)));
        }
        *((s16 *)(((u8 *)arg1) + 0x7EA)) = 1;
        func_80037120(pos, D_841911E8 + 0x50, &distance, &angle0, &angle1);
        if ((*((f32 *)(((u8 *)D_841911E8) + 0x80))) < distance) {
            func_80037120(pos, arg0 + 0xB4, &distance, &angle0, &angle1);
            if ((*((s16 *)(((u8 *)arg1) + 0x1A))) == 0xE8) {
                var_fv0 = *((f32 *)(((u8 *)D_841911E8) + 0x54));
                height = var_fv0;
            } else {
                height = pos[1];
                var_fv0 = *((f32 *)(((u8 *)D_841911E8) + 0x54));
            }
            pos[1] = var_fv0;
            Vec3f_SetComponentsDuplicate(target, *((f32 *)(((u8 *)D_841911E8) + 0x5C)), pos[1],
                                         *((f32 *)(((u8 *)D_841911E8) + 0x64)));
            if ((*((s16 *)(((u8 *)arg1) + 0x1A))) == 0xE8) {
                BattleAnim_AdjustCameraDistanceLowerBands(D_841911E8, distance, angle0, angle1, (u8 *)pos,
                                                          (u8 *)target);
            } else if ((*((s16 *)(((u8 *)arg1) + 0x1A))) == 0x24) {
                BattleAnim_AdjustCameraDistanceLowerBands(D_841911E8, distance, angle0, angle1, (u8 *)pos,
                                                          (u8 *)target);
            } else if ((*((s16 *)(((u8 *)arg1) + 0x1A))) == 0x57) {
                BattleAnim_AdjustCameraDistanceStrong(D_841911E8, distance, angle0, angle1, (u8 *)pos, (u8 *)target);
            } else if ((*((s16 *)(((u8 *)arg1) + 0x1A))) == 0x9C) {
                BattleAnim_AdjustCameraDistanceStrong(D_841911E8, distance, angle0, angle1, (u8 *)pos, (u8 *)target);
            } else if ((*((s16 *)(((u8 *)arg1) + 0x1A))) == 0x49) {
                BattleAnim_AdjustCameraDistanceStrong(D_841911E8, distance, angle0, angle1, (u8 *)pos, (u8 *)target);
            } else if ((*((s16 *)(((u8 *)arg1) + 0x1A))) == 0xE2) {
                BattleAnim_AdjustCameraDistanceLowerBands(D_841911E8, distance, angle0, angle1, (u8 *)pos,
                                                          (u8 *)target);
            } else if ((*((s16 *)(((u8 *)arg1) + 0x1A))) == 0x9B) {
                BattleAnim_AdjustCameraDistance(D_841911E8, distance, angle0, angle1, (u8 *)pos, (u8 *)target);
            } else if ((*((s16 *)(((u8 *)arg1) + 0x1A))) == 0x71) {
                BattleAnim_AdjustCameraDistanceStrong(D_841911E8, distance, angle0, angle1, (u8 *)pos, (u8 *)target);
            } else {
                BattleAnim_AdjustCameraDistanceMild(D_841911E8, distance, angle0, angle1, (u8 *)pos, (u8 *)target);
            }
            *((f32 *)(((u8 *)D_841911E8) + 0x5C)) = target[0];
            *((f32 *)(((u8 *)arg0) + 0xB4)) = *((f32 *)(((u8 *)D_841911E8) + 0x5C));
            *((f32 *)(((u8 *)D_841911E8) + 0x64)) = target[2];
            *((f32 *)(((u8 *)arg0) + 0xBC)) = *((f32 *)(((u8 *)D_841911E8) + 0x64));
            distance = height - (*((f32 *)(((u8 *)D_841911E8) + 0x60)));
            if (distance < 0.0f) {
                distance *= -1.0f;
            }
            if ((*((s16 *)(((u8 *)arg1) + 0x1A))) == 0x9B) {
                if (((*((f32 *)(((u8 *)D_841911E8) + 0x80))) * 1.2f) < distance) {
                    func_841203B4(D_841911E8 + 0x60, height, 0.05f);
                } else if (((*((f32 *)(((u8 *)D_841911E8) + 0x80))) * 1.1f) < distance) {
                    func_841203B4(D_841911E8 + 0x60, height, 0.04f);
                }
            } else if ((*((f32 *)(((u8 *)D_841911E8) + 0x80))) < distance) {
                func_841203B4(D_841911E8 + 0x60, height, 0.18f);
            } else if (((*((f32 *)(((u8 *)D_841911E8) + 0x80))) * 0.9f) < distance) {
                func_841203B4(D_841911E8 + 0x60, height, 0.15f);
            } else if (((*((f32 *)(((u8 *)D_841911E8) + 0x80))) * 0.8f) < distance) {
                func_841203B4(D_841911E8 + 0x60, height, 0.13f);
            } else if (((*((f32 *)(((u8 *)D_841911E8) + 0x80))) * 0.7f) < distance) {
                func_841203B4(D_841911E8 + 0x60, height, 0.1f);
            } else if (((*((f32 *)(((u8 *)D_841911E8) + 0x80))) * 0.6f) < distance) {
                func_841203B4(D_841911E8 + 0x60, height, 0.08f);
            } else if (((*((f32 *)(((u8 *)D_841911E8) + 0x80))) * 0.5f) < distance) {
                func_841203B4(D_841911E8 + 0x60, height, 0.06f);
            }
            *((f32 *)(((u8 *)arg0) + 0xB8)) = *((f32 *)(((u8 *)D_841911E8) + 0x60));
            return;
        }
        func_80037120(D_841911E8 + 0x50, D_841911E8 + 0x5C, &distance, &angle0, &angle1);
        var_fv0 = *((f32 *)(((u8 *)D_841911E8) + 0x54));
        height = *((f32 *)(((u8 *)D_841911E8) + 0x54));
        Vec3f_SetComponentsDuplicate(target, *((f32 *)(((u8 *)D_841911E8) + 0x5C)), var_fv0,
                                     *((f32 *)(((u8 *)D_841911E8) + 0x64)));
        func_800371B4(D_841911E8 + 0x50, (u8 *)target, distance * 0.9f, angle0, angle1);
        *((f32 *)(((u8 *)D_841911E8) + 0x5C)) = target[0];
        *((f32 *)(((u8 *)arg0) + 0xB4)) = *((f32 *)(((u8 *)D_841911E8) + 0x5C));
        *((f32 *)(((u8 *)D_841911E8) + 0x64)) = target[2];
        *((f32 *)(((u8 *)arg0) + 0xBC)) = *((f32 *)(((u8 *)D_841911E8) + 0x64));
        func_841203B4(D_841911E8 + 0x60, height, 0.15f);
        *((f32 *)(((u8 *)arg0) + 0xB8)) = *((f32 *)(((u8 *)D_841911E8) + 0x60));
    }
}
/* mkdraft:func_8410DFC4 end */

extern void func_8410B884(u8 *, void *, u8 *, s16);
extern void func_8410DFC4(u8 *, void *);
s32 func_8411DC80(u16, s32 *, s32);
s32 func_8411E140(s32 arg0);
void func_8410E688(u8 *arg0, void *arg1) {
    s16 var_a3;

    D_841911E8 = func_8410B330(arg0);
    if (func_8411DC80(*(u8 *)((u8 *)(arg1) + (0x61F)), &D_8418393C, 8) != 0) {
        if (*(u8 *)((u8 *)(arg1) + (0x61F)) == 4) {
            func_8410DFC4(arg0, arg1);
        }
        var_a3 = func_8411E140((s32)arg1);
    } else {
        var_a3 = *(s16 *)((u8 *)(arg1) + (0x20));
    }
    func_8410B884(arg0, arg1, D_841911E8, var_a3);
    func_8410B704(arg0, arg1, D_841911E8, arg0 + 0xB4);
}
extern void func_8410B884(u8 *arg0, void *arg1, u8 *arg2, s16 arg3);
extern s32 func_8411DC80(u16, s32 *, s32);
extern s32 func_8411E140(s32 arg0);
void func_8410E73C(u8 *arg0, void *arg1) {
    s16 var_a3;

    D_841911E8 = func_8410B330(arg0);
    if (func_8411DC80(*(u8 *)((u8 *)(arg1) + (0x61F)), &D_8418393C, 8) != 0) {
        var_a3 = func_8411E140((s32)arg1);
    } else {
        var_a3 = *(s16 *)((u8 *)(arg1) + (0x20));
    }
    func_8410B884(arg0, arg1, D_841911E8, var_a3);
    func_8410B704(arg0, arg1, D_841911E8, D_841911E8 + 0x50);
}
s32 func_8411DC80(u16, s32 *, s32);
s32 func_8411E140(s32 arg0);
void func_8410E7D0(u8 *arg0, void *arg1) {
    s16 var_a3;

    D_841911E8 = func_8410B330(arg0);
    if (*(u16 *)((u8 *)(D_84193DD0) + (4)) != 0x11) {
        if (func_8411DC80(*(u8 *)((u8 *)(arg1) + (0x61F)), &D_8418393C, 8) != 0) {
            var_a3 = func_8411E140((s32)arg1);
        } else {
            var_a3 = *(s16 *)((u8 *)(arg1) + (0x20));
        }
        func_8410B884(arg0, arg1, D_841911E8, var_a3);
        func_8410B704(arg0, arg1, D_841911E8, D_841911E8 + 0x50);
    }
}
void func_8410E878(u8 *arg0, s32 arg1) {
    D_841911E8 = func_8410B330(arg0);
    func_8410B884(arg0, arg1, D_841911E8, (s16)(func_8411E1D4(arg1) << 0xE));
    func_8410B704(arg0, arg1, D_841911E8, D_841911E8 + 0x50);
}
/* mkdraft:func_8410E8E4 begin */

extern f32 *Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);
extern void func_84120BB4(u8 *, s32);
extern void func_800371B4(u8 *, u8 *, f32, s16, s16);

void func_8410E8E4(u8 *arg0, u8 *arg1) {
    f32 sp44;
    f32 sp40;
    f32 zf; // FAKE: 4th Vec3f argument kept in a named local; diff score 20 when inlined into the call
    f32 sp38;
    s16 sp36;
    s16 sp34; // FAKE: the s16 assignment truncates func_8411E1D4's product in place; diff score 368 with an s32 local

    func_84120BB4(arg0, arg1);
    ((S1_unk_D_86002F34_00C *)arg0)->unk_24.fovy = 80.0f;
    sp44 = *(f32 *)(*(u8 **)((u8 *)arg1 + 0x678) + 4) + *(f32 *)((u8 *)arg1 + 0x28);
    sp40 = (*(f32 *)((u8 *)arg1 + 0x24) + (*(f32 *)(*(u8 **)((u8 *)arg1 + 0x678)) * (f32)func_8411E1D4((s32)arg1) *
                                           D_80088E50[*(u16 *)(arg1 + 0x20) >> 4])) -
           (*(f32 *)(*(u8 **)((u8 *)arg1 + 0x678) + 8) * D_80087E50[*(u16 *)(arg1 + 0x20) >> 4]);
    zf = (*(f32 *)((u8 *)arg1 + 0x2c) + (*(f32 *)(*(u8 **)((u8 *)arg1 + 0x678)) * (f32)func_8411E1D4((s32)arg1) *
                                         D_80087E50[*(u16 *)(arg1 + 0x20) >> 4])) +
         (*(f32 *)(*(u8 **)((u8 *)arg1 + 0x678) + 8) * D_80088E50[*(u16 *)(arg1 + 0x20) >> 4]);
    Vec3f_SetComponentsDuplicate((f32 *)(arg0 + 0xB4), sp40, sp44, zf);
    sp38 = *(f32 *)(*(u8 **)((u8 *)arg1 + 0x678) + 0xC);
    sp36 = *(s16 *)(*(u8 **)((u8 *)arg1 + 0x678) + 0x10);
    sp34 = *(s16 *)(*(u8 **)((u8 *)arg1 + 0x678) + 0x12) * func_8411E1D4((s32)arg1);
    func_800371B4((u8 *)(arg0 + 0xB4), arg0 + 0xA8, sp38, sp36, sp34);
}
/* mkdraft:func_8410E8E4 end */

void func_8410EA58(u8 *arg0, void *arg1, s16 arg2) {
    u8 *entry;
    f32 *pos;
    u8 *eye;
    f32 **pp;

    eye = arg0 + 0xB4; // FAKE
    D_841911E8 = func_8410B330(arg0);
    func_84120AC4(arg0, arg1);
    ((unk_D_841911E0 *)D_841911E8)->unk_44 = 0.0f;
    entry = D_841844D0 + *(s32 *)((u8 *)&arg2 - 2) * 0x1C; // FAKE
    ((unk_D_841911E0 *)D_841911E8)->unk_90 = *(s16 *)entry;
    ((unk_D_841911E0 *)D_841911E8)->unk_92 = *(s16 *)(entry + 2);
    ((unk_D_841911E0 *)D_841911E8)->unk_74 = *(f32 *)(entry + 4) * 50.0f;
    ((S1_unk_D_86002F34_00C *)arg0)->unk_24.fovy = ((unk_D_841911E0 *)D_841911E8)->unk_88 = *(f32 *)(entry + 0x10);
    pos = (f32 *)eye;
    Vec3f_SetComponentsDuplicate(pos, 0.0f, 40.0f, 0.0f);
    func_800371B4((u8 *)pos, arg0 + 0xA8, ((unk_D_841911E0 *)D_841911E8)->unk_74,
                  ((unk_D_841911E0 *)D_841911E8)->unk_90, ((unk_D_841911E0 *)D_841911E8)->unk_92);
    pp = &pos; // FAKE
}
extern void func_841203B4(u8 *, f32, f32);
extern void func_800371B4(u8 *, u8 *, f32, s16, s16);
extern f32 *Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);
extern void func_80037120(void *, void *, f32 *, s16 *, s16 *);

#ifdef CC_CHECK
static u8 *arg0;
static s32 arg1;
#define FUNC_8410EB50_PARAMS
#else
#define FUNC_8410EB50_PARAMS arg0, arg1
#endif

f32 func_8410EB50(FUNC_8410EB50_PARAMS) {
    f32 target[3];
    f32 pos[3];
    f32 distance;
    s16 angle1;
    s16 angle0;

    D_841911E8 = func_8410B330(arg0);
    ((unk_D_841911E0 *)D_841911E8)->unk_3C =
        ((unk_D_841844D0 *)D_841844D0)[((unk_D_841911E0 *)D_841911E8)->unk_98].unk8;
    ((unk_D_841911E0 *)D_841911E8)->unk_3E =
        ((unk_D_841844D0 *)D_841844D0)[((unk_D_841911E0 *)D_841911E8)->unk_98].unkA;
    ((unk_D_841911E0 *)D_841911E8)->unk_40 =
        ((unk_D_841844D0 *)D_841844D0)[((unk_D_841911E0 *)D_841911E8)->unk_98].unkC * 50.0f;
    if (func_80001FF0() == 0x32) {
        ((unk_D_841911E0 *)D_841911E8)->unk_4C =
            ((unk_D_841844D0 *)D_841844D0)[((unk_D_841911E0 *)D_841911E8)->unk_98].unk14 * 1.1f;
        ((unk_D_841911E0 *)D_841911E8)->unk_48 =
            ((unk_D_841844D0 *)D_841844D0)[((unk_D_841911E0 *)D_841911E8)->unk_98].unk18 * 1.3f;
    } else {
        ((unk_D_841911E0 *)D_841911E8)->unk_4C =
            ((unk_D_841844D0 *)D_841844D0)[((unk_D_841911E0 *)D_841911E8)->unk_98].unk14;
        ((unk_D_841911E0 *)D_841911E8)->unk_48 =
            ((unk_D_841844D0 *)D_841844D0)[((unk_D_841911E0 *)D_841911E8)->unk_98].unk18;
    }
    func_841203B4(D_841911E8 + 0x44, ((unk_D_841911E0 *)D_841911E8)->unk_4C, ((unk_D_841911E0 *)D_841911E8)->unk_48);
    func_800371B4(arg0 + 0xB4, (u8 *)target, ((unk_D_841911E0 *)D_841911E8)->unk_40,
                  ((unk_D_841911E0 *)D_841911E8)->unk_3C, ((unk_D_841911E0 *)D_841911E8)->unk_3E);
    Vec3f_SetComponentsDuplicate(pos, ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.x,
                                 ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.y,
                                 ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.z);
    func_80037120(pos, target, &distance, &angle0, &angle1);
    func_800371B4((u8 *)pos, arg0 + 0xA8, ((unk_D_841911E0 *)D_841911E8)->unk_44 * distance, angle0, angle1);
    return distance;
}
f32 func_8410EB50();
extern void func_8411FEE8(s32);
void BattleAnim_ModelDispatch_072(void) {
    if (func_8410EB50() <= 1.75f) {
        func_8411FEE8(0);
        *(s32 *)((u8 *)((D_841911E8 + (D_841911EC * 8))) + (8)) = (s32)D_84184148;
    }
}
extern void func_8410B8FC(f32 *, f32 *, s16);
extern u8 *func_8411E164(u8 *);
extern f32 *Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);
extern void func_80037120(void *, void *, f32 *, s16 *, s16 *);

// Aims the battle camera arg0 at the model obj = func_8411E164(arg1) of the
// actor arg1. arg0 is a S1_unk_D_86002F34_00C camera: 0xA8 is unk_60.eye and
// 0xB4 is unk_60.at (0x60 + 0x48/0x54), while 0x2C is unk_24.fovy, here set to
// 35 through D_841911E8 + 0x88, the fov target that func_841203B4 steps 0x2C
// toward.
//@include/229E0.h
// The eye is arg1's offset 0x634 rotated about Y by arg1's 0x20
// (func_8410B8FC), with x replaced by func_8411E1D4(arg1) * -160, z cleared,
// and y taken from arg1's height offset 0x638. The at point reuses that
// rotation with obj's 0x20 and adds obj's 0x24/0x2C. Its height depends on
// dist = (arg1 0x28 + 0x638) - (obj 0x28 + 0x638), where obj's height is 0 when
// the D_84193DD0 record's +0x12 bit 4 is set:
//   dist <= -20: arg1 0x28 - 0x638 clamped to 10 is written to arg0 + 0xB4, and
//                the camera height is obj 0x28 + 0x638 - 0x650 plus 10% of 0x638;
//   dist >=  20: arg1 0x28 + 150% of 0x638 goes to arg0 + 0xB4, and the camera
//                height is obj 0x28 + 0x638 - 0x650 minus 10% of 0x638, plus 70%
//                of 0x638 when arg1's 0x1A is 0xD0;
//   otherwise:   obj 0x28 + 0x638 - 0x650 supplies both; func_84121130 bounds
//                0x28 against 0x650, which is obj's base height.
//@src/fragments/79/fragment79_38EFE0.c
// A set bit 4 forces the camera height to 10. The final point is copied to the
// camera state at D_841911E8 + 0x50, and func_80037120 writes its distance and
// two rotation angles from the eye into that state at 0x40, 0x3C and 0x3E.

void func_8410ED98(u8 *arg0, s32 arg1, s32 arg2) {
    f32 vec[3];
    u8 *obj;
    f32 y1;
    f32 pad_48; // FAKE: unused local; the three pad_* declarations give retail's slots vec 0x54, y1 0x4C, y2 0x40; diff
                // score 369 without this one.
    f32 pad_44; // FAKE: unused local; diff score 369 without it.
    f32 y2;
    f32 dist;
    s32 index;
    f32 pad_34; // FAKE: unused local; diff score 377 without it.

    obj = func_8411E164(arg1);
    D_841911E8 = func_8410B330(arg0);
    ((unk_D_841911E0 *)D_841911E8)->unk_88 = 35.0f;
    ((S1_unk_D_86002F34_00C *)arg0)->unk_24.fovy = ((unk_D_841911E0 *)D_841911E8)->unk_88;
    ((unk_D_841911E0 *)D_841911E8)->unk_44 = 0.0f;
    func_8410B8FC(vec, (f32 *)(arg1 + 0x634), *(s16 *)((u8 *)arg1 + 0x20));
    vec[0] = func_8411E1D4(arg1) * -160.0f;
    vec[2] = 0.0f;
    Vec3f_SetComponentsDuplicate((f32 *)(arg0 + 0xA8), vec[0], *(f32 *)((u8 *)arg1 + 0x638), 0.0f);
    func_8410B8FC(vec, (f32 *)(arg1 + 0x634), *(s16 *)(obj + 0x20));
    vec[0] += *(f32 *)(obj + 0x24);
    vec[2] += *(f32 *)(obj + 0x2C);
    y1 = *(f32 *)((u8 *)arg1 + 0x28) + *(f32 *)((u8 *)arg1 + 0x638);
    y2 = *(f32 *)(obj + 0x28) + *(f32 *)(obj + 0x638);
    index = func_8411E1F8(obj);
    if ((((unk_D_84193DD0 *)D_84193DD0)->unk_10[index].unk_02 & 4) != 0) {
        y2 = 0.0f;
    }
    dist = y1 - y2;
    if (dist <= -20.0f) {
        vec[1] = *(f32 *)((u8 *)arg1 + 0x28) - *(f32 *)((u8 *)arg1 + 0x638);
        if (vec[1] < 10.0f) {
            vec[1] = 10.0f;
        }
        Vec3f_SetComponentsDuplicate((f32 *)(arg0 + 0xB4), vec[0], vec[1], vec[2]);
        // FAKE: the multiplied height offset is written first; diff score 10 with the sum first.
        vec[1] = *(f32 *)(obj + 0x638) * 0.1f + (*(f32 *)(obj + 0x638) + *(f32 *)(obj + 0x28));
        vec[1] = vec[1] - *(f32 *)(obj + 0x650);
    } else if (dist >= 20.0f) {
        vec[1] = *(f32 *)((u8 *)arg1 + 0x638) * 1.5f + *(f32 *)((u8 *)arg1 + 0x28);
        Vec3f_SetComponentsDuplicate((f32 *)(arg0 + 0xB4), vec[0], vec[1], vec[2]);
        vec[1] = (*(f32 *)(obj + 0x28) + *(f32 *)(obj + 0x638)) - *(f32 *)(obj + 0x638) * 0.1f - *(f32 *)(obj + 0x650);
        if (*(s16 *)((u8 *)arg1 + 0x1a) == 0xD0) {
            vec[1] = vec[1] + *(f32 *)(obj + 0x638) * 0.7f;
        }
    } else {
        // FAKE: obj's height offset is added before its height; diff score 15 the other way around.
        vec[1] = *(f32 *)(obj + 0x638) + *(f32 *)(obj + 0x28);
        vec[1] = vec[1] - *(f32 *)(obj + 0x650);
        Vec3f_SetComponentsDuplicate((f32 *)(arg0 + 0xB4), vec[0], vec[1], vec[2]);
    }
    index = func_8411E1F8(obj);
    if ((((unk_D_84193DD0 *)D_84193DD0)->unk_10[index].unk_02 & 4) != 0) {
        vec[1] = 10.0f;
    }
    Vec3f_SetComponentsDuplicate((f32 *)(D_841911E8 + 0x50), vec[0], vec[1], vec[2]);
    func_80037120(arg0 + 0xA8, vec, (f32 *)(D_841911E8 + 0x40), (s16 *)(D_841911E8 + 0x3C), (s16 *)(D_841911E8 + 0x3E));
}
void func_8410F0D0(u8 *arg0, u8 *arg1) {
    f32 distance;

    D_841911E8 = func_8410B330(arg0);
    // FAKE: empty test of distance before it is assigned grows the stack frame; diff score 42 without it.
    if (!distance) {
    }
    func_841203B4(D_841911E8 + 0x44, 0.3f, 0.005f);
    func_841203B4(arg0 + 0xB8, ((unk_D_841911E0 *)D_841911E8)->unk_54, ((unk_D_841911E0 *)D_841911E8)->unk_44);
    distance = ((S1_unk_D_86002F34_00C *)arg0)->unk_60.at.y - ((unk_D_841911E0 *)D_841911E8)->unk_54;
    if ((((unk_D_84193DD0 *)D_84193DD0)->unk_06 < 41) && (distance < 0.1)) {
        func_8411FEE8(0);
        ((unk_D_841911E0 *)D_841911E8)->unk_04[D_841911EC].update = (void (*)(u8 *, s32))D_84184148;
    }
}
extern void func_8410B8FC(f32 *, f32 *, s16);
extern void func_8411E0A4(void *, void *, void *);
void BattleAnim_ModelDispatch_127(u8 *arg0, u8 *arg1) {
    f32 sp3C[3];
    f32 sp30[3];
    f32 sp24[3];
    s32 index;

    D_841911E8 = func_8410B330(arg0);
    ((unk_D_841911E0 *)D_841911E8)->unk_94 = 0;
    ((unk_D_841911E0 *)D_841911E8)->unk_A2 = 0;
    index = func_8411E1F8(arg1);
    if (((unk_D_84193DD0 *)D_84193DD0)->unk_10[index].unk_00 == 0x20) {
        ((unk_D_841911E0 *)D_841911E8)->unk_98 = 0x26;
    } else {
        ((unk_D_841911E0 *)D_841911E8)->unk_98 = 0x24;
    }
    ((unk_D_841911E0 *)D_841911E8)->unk_44 = 0.0f;
    ((unk_D_841911E0 *)D_841911E8)->unk_48 = 0.0f;
    ((unk_D_841911E0 *)D_841911E8)->unk_84 = ((unk_D_84191200 *)arg1)->unk_644;
    ((unk_D_841911E0 *)D_841911E8)->unk_80 = ((unk_D_84191200 *)arg1)->unk_640;
    ((unk_D_841911E0 *)D_841911E8)->unk_7C = ((unk_D_84191200 *)arg1)->unk_654;
    ((unk_D_841911E0 *)D_841911E8)->unk_74 = ((unk_D_84191200 *)arg1)->unk_64C;
    ((unk_D_841911E0 *)D_841911E8)->unk_78 = 0.0f;
    func_8410B8FC(sp3C, (f32 *)(arg1 + 0x634), ((unk_D_84191200 *)arg1)->unk_000.unk_01E.y);
    sp3C[0] += ((unk_D_84191200 *)arg1)->unk_000.unk_024.x;
    sp3C[2] += ((unk_D_84191200 *)arg1)->unk_000.unk_024.z;
    Vec3f_SetComponentsDuplicate((f32 *)(D_841911E8 + 0x5C), sp3C[0], ((unk_D_84191200 *)arg1)->unk_638, sp3C[2]);
    Vec3f_SetComponentsDuplicate((f32 *)(D_841911E8 + 0x50), sp3C[0], ((unk_D_84191200 *)arg1)->unk_638, sp3C[2]);
    index = func_8411E1F8(arg1);
    if ((((unk_D_84193DD0 *)D_84193DD0)->unk_10[index].unk_02 & 2) != 0) {
        func_8411E0A4(arg1, sp30, D_841911E8);
        Vec3f_SetComponentsDuplicate((f32 *)(D_841911E8 + 0x5C), sp3C[0], sp30[1], sp3C[2]);
        Vec3f_SetComponentsDuplicate((f32 *)(D_841911E8 + 0x50), sp3C[0], sp30[1], sp3C[2]);
    }
    index = func_8411E1F8(arg1);
    if (((((unk_D_84193DD0 *)D_84193DD0)->unk_10[index].unk_02 & 4) != 0) ||
        ((((unk_D_84191200 *)arg1)->unk_7F4 & 0x10) != 0)) {
        ((unk_D_841911E0 *)D_841911E8)->unk_60 = 30.0f;
        ((unk_D_841911E0 *)D_841911E8)->unk_54 = 30.0f;
    }
    Vec3f_SetComponentsDuplicate((f32 *)(D_841911E8 + 0x68), ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.x,
                                 ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.y,
                                 ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.z);
    ((unk_D_841911E0 *)D_841911E8)->unk_04[D_841911EC].update = (void (*)(u8 *, s32))D_84184148;
    ((unk_D_841911E0 *)D_841911E8)->unk_88 = 80.0f;
}
/* mkdraft:func_8410F3E8 begin */

// sp40 receives the three floats Vec3f_SetComponentsDuplicate writes, and its 12-byte
// home is what places sp4C at sp+0x4C; sp4C is only reached through its address.

void func_8410F3E8(u8 *arg0, void *arg1) {
    s16 temp_a0;
    u8 *sp28;
    s32 sp4C;
    f32 sp40[3];
    s32 sp3C;
    s16 sp3A;
    s16 sp38;
    s16 temp_v0_2;
    s16 sp34;
    s16 sp36;

    sp34 = 1;
    D_841911E8 = func_8410B330(arg0);
    temp_a0 = ((unk_D_841911E0 *)D_841911E8)->unk_A2;
    switch (temp_a0) {
    case 0:
        func_841203B4(arg0 + 0x2C, ((unk_D_841911E0 *)D_841911E8)->unk_88, 0.02f);
        temp_v0_2 = *(s16 *)((u8 *)arg1 + 0x20);
        if (temp_v0_2 < 0) {
            sp34 = -1;
        }
        sp36 = temp_v0_2;
        func_841203B4(D_841911E8 + 0x44, ((unk_D_841911E0 *)D_841911E8)->unk_4C,
                      ((unk_D_841911E0 *)D_841911E8)->unk_48);
        sp28 = arg0 + 0xB4;
        func_80037120(D_841911E8 + 0x50, sp28, &sp3C, &sp38, &sp3A);
        Vec3f_SetComponentsDuplicate(sp40, ((S1_unk_D_86002F34_00C *)arg0)->unk_60.at.x,
                                     ((S1_unk_D_86002F34_00C *)arg0)->unk_60.at.y,
                                     ((S1_unk_D_86002F34_00C *)arg0)->unk_60.at.z);
        func_80037120(sp40, D_841911E8 + 0x50, &sp3C, &sp38, &sp3A);
        func_800371B4((u8 *)sp40, sp28, *(f32 *)&sp3C * *(f32 *)(D_841911E8 + 0x44), sp38, (s32)sp3A);
        func_8410B884(arg0, arg1, D_841911E8, sp36);
        if (func_80001FF0() == 0x32) {
            ((unk_D_841911E0 *)D_841911E8)->unk_48 *= 1.3f;
        }
        if (((unk_D_84193DD0 *)D_84193DD0)->unk_10[func_8411E1F8(arg1)].unk_02 & 2) {
            ((unk_D_841911E0 *)D_841911E8)->unk_40 *= 1.3f;
            ((unk_D_841911E0 *)D_841911E8)->unk_3E = sp34 * 0x1555;
        }
        func_800371B4(D_841911E8 + 0x50, &sp4C, ((unk_D_841911E0 *)D_841911E8)->unk_40,
                      ((unk_D_841911E0 *)D_841911E8)->unk_3C, ((unk_D_841911E0 *)D_841911E8)->unk_3E);
        Vec3f_SetComponentsDuplicate(sp40, ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.x,
                                     ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.y,
                                     ((S1_unk_D_86002F34_00C *)arg0)->unk_60.eye.z);
        func_80037120((s32)sp40, (s32)&sp4C, &sp3C, &sp38, &sp3A);
        func_800371B4((u8 *)sp40, arg0 + 0xA8, *(f32 *)&sp3C * *(f32 *)(D_841911E8 + 0x44), sp38, (s32)sp3A);
        if (*(f32 *)&sp3C <= 1.75f) {
            ((unk_D_841911E0 *)D_841911E8)->unk_A2 = 1;
        }
        ((unk_D_841911E0 *)D_841911E8)->unk_94 = 0;
        break;
    case 1:
        ((unk_D_841911E0 *)D_841911E8)->unk_94 = ((unk_D_841911E0 *)D_841911E8)->unk_94 + 1;
        if (((unk_D_841911E0 *)D_841911E8)->unk_94 == 0x14) {
            func_8411FEE8(0);
            ((unk_D_841911E0 *)D_841911E8)->unk_04[D_841911EC].update = (void (*)(u8 *, s32))D_84184148;
        }
        break;
    }
}
/* mkdraft:func_8410F3E8 end */

extern void func_80037120(void *, void *, f32 *, s16 *, s16 *);
void BattleAnim_ModelDispatch_148(u8 *arg0, s32 arg1) {
    u8 *temp_v0;
    temp_v0 = func_8410B330(arg0);
    D_841911E8 = temp_v0;
    func_80037120((s32)(arg0 + 0xA8), (s32)(arg0 + 0xB4), (s32 *)(D_841911E8 + 0x74), (s16 *)(D_841911E8 + 0x90),
                  (s16 *)(D_841911E8 + 0x92));
    ((unk_D_841911E0 *)D_841911E8)->unk_04[D_841911EC].update = (void (*)(u8 *, s32))D_84184148;
}
extern void Camera_ComputeEyeFromAngles(u8 *, u8 *, f32, s16, s32);
void BattleAnim_ModelDispatch_149(u8 *arg0, s32 arg1) {
    extern s32 BattleAnim_StepToS16(s16 *, s16, s16);
    extern void Camera_ComputeEyeFromAngles(u8 *, u8 *, f32, s16, s32);
    D_841911E8 = func_8410B330(arg0);
    BattleAnim_StepToS16((s16 *)(D_841911E8 + 0x92), -0x8000, 0x71C);
    Camera_ComputeEyeFromAngles(arg0 + 0xA8, arg0 + 0xB4, ((unk_D_841911E0 *)D_841911E8)->unk_74,
                                ((unk_D_841911E0 *)D_841911E8)->unk_90, (s32)((unk_D_841911E0 *)D_841911E8)->unk_92);
}
extern void Camera_ComputeEyeFromAngles(u8 *, u8 *, f32, s16, s32);
void func_8410F78C(u8 *arg0, s32 arg1) {
    D_841911E8 = func_8410B330(arg0);
    func_80037120((s32)(arg0 + 0xA8), (s32)(arg0 + 0xB4), (s32 *)(D_841911E8 + 0x74), (s16 *)(D_841911E8 + 0x90),
                  (s16 *)(D_841911E8 + 0x92));
    ((unk_D_841911E0 *)D_841911E8)->unk_92 += 0x5555;
    Camera_ComputeEyeFromAngles(arg0 + 0xA8, arg0 + 0xB4, ((unk_D_841911E0 *)D_841911E8)->unk_74,
                                ((unk_D_841911E0 *)D_841911E8)->unk_90, (s32)((unk_D_841911E0 *)D_841911E8)->unk_92);
    ((unk_D_841911E0 *)D_841911E8)->unk_04[D_841911EC].update = (void (*)(u8 *, s32))D_84184148;
}
extern void Camera_ComputeEyeFromAngles(u8 *, u8 *, f32, s16, s32);
void BattleAnim_ModelDispatch_156(u8 *arg0, s32 arg1) {
    extern s32 BattleAnim_StepToS16(s16 *, s16, s16);
    extern void Camera_ComputeEyeFromAngles(u8 *, u8 *, f32, s16, s32);
    D_841911E8 = func_8410B330(arg0);
    BattleAnim_StepToS16((s16 *)(D_841911E8 + 0x92), 0x4000, 0x71C);
    Camera_ComputeEyeFromAngles(arg0 + 0xA8, arg0 + 0xB4, ((unk_D_841911E0 *)D_841911E8)->unk_74,
                                ((unk_D_841911E0 *)D_841911E8)->unk_90, (s32)((unk_D_841911E0 *)D_841911E8)->unk_92);
}

void BattleAnim_ModelDispatch_134(u8 *arg0, s32 arg1) {

    D_841911E8 = func_8410B330(arg0);
    ((S1_unk_D_86002F34_00C *)arg0)->unk_24.fovy = 30.0f;
    if (D_841911E8 == D_841911E0) {
        func_8410AF1C();
    }
    *(s32 *)((u8 *)D_841911E8 + (D_841911EC * 8) + 8) = D_84184148;
}

void func_8410F92C(u8 *arg0, f32 arg1) {
    u8 *value;

    value = D_841911E8 = func_8410B330(arg0);
    // FAKE: the multiply by one keeps 30.0f out of the register the later calls reuse;
    // diff score 255 without it.
    ((S1_unk_D_86002F34_00C *)arg0)->unk_24.fovy = 30.0f * 1.0f;
    Vec3f_SetComponentsDuplicate((f32 *)(*(u8 **)D_841911E8 + 0xB4), 0.0f, 30.0f, 0.0f);
    if (D_841911E8 == D_841911E0) {
        // FAKE: reloading through value selects $v1; diff score 30 without it.
        value = D_841911E8;
        Vec3f_SetComponentsDuplicate((f32 *)(*(u8 **)value + 0xA8), 100.0f, 30.0f, 0.0f);
    } else {
        Vec3f_SetComponentsDuplicate((f32 *)(*(u8 **)D_841911E8 + 0xA8), -100.0f, 30.0f, 0.0f);
    }
}

void BattleAnim_ModelDispatch_162(u8 *arg0, s32 arg1) {}

void BattleAnim_ModelDispatch_163(u8 *arg0, s32 arg1) {}

extern void func_8410C934(u8 *arg0, s32 arg1, s16 arg2);
void func_8410F9FC(u8 *arg0, s32 arg1) {
    D_841911E8 = func_8410B330(arg0);
    if (*(s16 *)(arg1 + 0x1A) == 0x5F) {
        ((unk_D_841911E0 *)D_841911E8)->unk_98 = 0x23;
    } else if (*(s16 *)(arg1 + 0x1A) == 0xF9) {
        ((unk_D_841911E0 *)D_841911E8)->unk_98 = 0x23;
    } else {
        ((unk_D_841911E0 *)D_841911E8)->unk_98 = 0x22;
    }
    func_8410C934(arg0, arg1, ((unk_D_841911E0 *)D_841911E8)->unk_98);
    ((S1_unk_D_86002F34_00C *)arg0)->unk_24.fovy = 70.0f;
    ((unk_D_841911E0 *)D_841911E8)->unk_04[D_841911EC].update = (void (*)(u8 *, s32))D_84184148;
}

extern void func_841203B4(u8 *, f32, f32);
extern void func_8410E73C();
void BattleAnim_ModelDispatch_170(u8 *arg0, s32 arg1) {
    D_841911E8 = func_8410B330(arg0);
    func_841203B4(arg0 + 0x2C, 45.0f, 0.02f);
    func_8410E73C(arg0, arg1);
}
extern void func_84120960(u8 *, s32);
void BattleAnim_ModelDispatch_204(u8 *arg0, s32 arg1) {
    D_841911E8 = func_8410B330(arg0);
    ((S1_unk_D_86002F34_00C *)arg0)->unk_24.fovy = 45.0f;
    func_84120960(arg0, arg1);
    ((unk_D_841911E0 *)D_841911E8)->unk_90 = 0x222;
    ((unk_D_841911E0 *)D_841911E8)->unk_92 = 0;
    ((unk_D_841911E0 *)D_841911E8)->unk_74 = 500.0f;
    if ((((unk_D_84193DD0 *)D_84193DD0)->unk_10[0].unk_02 & 2) != 0 ||
        (((unk_D_84193DD0 *)D_84193DD0)->unk_10[1].unk_02 & 2) != 0) {
        Vec3f_SetComponentsDuplicate((f32 *)(arg0 + 0xB4), 0.0f, 180.0f, 0.0f);
    } else {
        Vec3f_SetComponentsDuplicate((f32 *)(arg0 + 0xB4), 0.0f, 40.0f, 0.0f);
    }
    Vec3f_SetComponentsDuplicate((f32 *)(arg0 + 0xA8), -323.0f, 394.0f, 268.0f);
    ((unk_D_841911E0 *)D_841911E8)->unk_04[D_841911EC].update = (void (*)(u8 *, s32))D_84184148;
}
extern void func_84120960(u8 *, s32);
extern f32 *Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);
extern void Camera_ComputeEyeFromAngles(u8 *, u8 *, f32, s16, s32);
void BattleAnim_ModelDispatch_029(u8 *arg0, s32 arg1) {
    D_841911E8 = func_8410B330(arg0);
    ((S1_unk_D_86002F34_00C *)arg0)->unk_24.fovy = 45.0f;
    func_84120960(arg0, arg1);
    ((unk_D_841911E0 *)D_841911E8)->unk_90 = 0x222;
    ((unk_D_841911E0 *)D_841911E8)->unk_92 = 0;
    ((unk_D_841911E0 *)D_841911E8)->unk_74 = 500.0f;
    if ((((unk_D_84193DD0 *)D_84193DD0)->unk_10[0].unk_02 & 2) ||
        (((unk_D_84193DD0 *)D_84193DD0)->unk_10[1].unk_02 & 2)) {
        Vec3f_SetComponentsDuplicate((f32 *)(arg0 + 0xB4), 0.0f, 180.0f, 0.0f);
        ((unk_D_841911E0 *)D_841911E8)->unk_90 = (s16)-0x888;
    } else {
        Vec3f_SetComponentsDuplicate((f32 *)(arg0 + 0xB4), 0.0f, 40.0f, 0.0f);
    }
    Camera_ComputeEyeFromAngles(arg0 + 0xB4, arg0 + 0xA8, ((unk_D_841911E0 *)D_841911E8)->unk_74,
                                ((unk_D_841911E0 *)D_841911E8)->unk_90, (s32)((unk_D_841911E0 *)D_841911E8)->unk_92);
    *(s32 *)((u8 *)(D_841911E8 + (D_841911EC * 8)) + 8) = D_84184148;
}
extern void Camera_ComputeEyeFromAngles(u8 *, u8 *, f32, s16, s32);
void BattleAnim_ModelDispatch_030(u8 *arg0, s32 arg1) {
    u8 *temp_v0;

    temp_v0 = func_8410B330(arg0);
    D_841911E8 = temp_v0;
    *(s16 *)((u8 *)(temp_v0) + (0x92)) = (s16)(*(s16 *)((u8 *)(temp_v0) + (0x92)) + 0xE8);
    Camera_ComputeEyeFromAngles(arg0 + 0xB4, arg0 + 0xA8, *(f32 *)((u8 *)(D_841911E8) + (0x74)),
                                *(s16 *)((u8 *)(D_841911E8) + (0x90)), (s32)(*(s16 *)((u8 *)(D_841911E8) + (0x92))));
    if ((f64)(*(f32 *)((u8 *)(arg0) + (0xAC))) <= 10.0) {
        *(f32 *)((u8 *)(arg0) + (0xAC)) = 10.0f;
    }
}
void BattleAnim_ModelDispatch_057(u8 *arg0, s32 arg1) {
    D_841911E8 = func_8410B330(arg0);
    ((S1_unk_D_86002F34_00C *)arg0)->unk_24.fovy = 45.0f;
    func_84120960(arg0, arg1);
    ((unk_D_841911E0 *)D_841911E8)->unk_90 = 0x1C70;
    ((unk_D_841911E0 *)D_841911E8)->unk_92 = 0;
    ((unk_D_841911E0 *)D_841911E8)->unk_74 = 550.0f;
    if ((((unk_D_84193DD0 *)D_84193DD0)->unk_10[0].unk_02 & 2) ||
        (((unk_D_84193DD0 *)D_84193DD0)->unk_10[1].unk_02 & 2)) {
        Vec3f_SetComponentsDuplicate((f32 *)(arg0 + 0xB4), 0.0f, 180.0f, 0.0f);
    } else {
        Vec3f_SetComponentsDuplicate((f32 *)(arg0 + 0xB4), 0.0f, 40.0f, 0.0f);
    }
    Camera_ComputeEyeFromAngles(arg0 + 0xB4, arg0 + 0xA8, ((unk_D_841911E0 *)D_841911E8)->unk_74,
                                ((unk_D_841911E0 *)D_841911E8)->unk_90, (s32)((unk_D_841911E0 *)D_841911E8)->unk_92);
    *(s32 *)((u8 *)(D_841911E8 + (D_841911EC * 8)) + 8) = D_84184148;
}
void BattleAnim_ModelDispatch_058(u8 *arg0, s32 arg1) {
    u8 *temp_v0;

    temp_v0 = func_8410B330(arg0);
    D_841911E8 = temp_v0;
    *(s16 *)((u8 *)(temp_v0) + (0x92)) = (s16)(*(s16 *)((u8 *)(temp_v0) + (0x92)) + 0xE8);
    Camera_ComputeEyeFromAngles(arg0 + 0xB4, arg0 + 0xA8, *(f32 *)((u8 *)(D_841911E8) + (0x74)),
                                *(s16 *)((u8 *)(D_841911E8) + (0x90)), (s32)(*(s16 *)((u8 *)(D_841911E8) + (0x92))));
}
void BattleAnim_ModelDispatch_064(u8 *arg0, s32 arg1) {
    D_841911E8 = func_8410B330(arg0);
    ((S1_unk_D_86002F34_00C *)arg0)->unk_24.fovy = 45.0f;
    func_84120960(arg0, arg1);
    ((unk_D_841911E0 *)D_841911E8)->unk_90 = 0x9F4;
    ((unk_D_841911E0 *)D_841911E8)->unk_92 = 0;
    ((unk_D_841911E0 *)D_841911E8)->unk_74 = 550.0f;
    if ((((unk_D_84193DD0 *)D_84193DD0)->unk_10[0].unk_02 & 2) ||
        (((unk_D_84193DD0 *)D_84193DD0)->unk_10[1].unk_02 & 2)) {
        Vec3f_SetComponentsDuplicate((f32 *)(arg0 + 0xB4), 0.0f, 180.0f, 0.0f);
        ((unk_D_841911E0 *)D_841911E8)->unk_90 = (s16)-0x9F4;
    } else {
        Vec3f_SetComponentsDuplicate((f32 *)(arg0 + 0xB4), 0.0f, 40.0f, 0.0f);
    }
    Camera_ComputeEyeFromAngles(arg0 + 0xB4, arg0 + 0xA8, ((unk_D_841911E0 *)D_841911E8)->unk_74,
                                ((unk_D_841911E0 *)D_841911E8)->unk_90, (s32)((unk_D_841911E0 *)D_841911E8)->unk_92);
    *(s32 *)((u8 *)(D_841911E8 + (D_841911EC * 8)) + 8) = D_84184148;
}
void BattleAnim_ModelDispatch_065(u8 *arg0, s32 arg1) {
    u8 *temp_v0;

    temp_v0 = func_8410B330(arg0);
    D_841911E8 = temp_v0;
    *(s16 *)((u8 *)(temp_v0) + (0x92)) = (s16)(*(s16 *)((u8 *)(temp_v0) + (0x92)) + 0xE8);
    Camera_ComputeEyeFromAngles(arg0 + 0xB4, arg0 + 0xA8, *(f32 *)((u8 *)(D_841911E8) + (0x74)),
                                *(s16 *)((u8 *)(D_841911E8) + (0x90)), (s32)(*(s16 *)((u8 *)(D_841911E8) + (0x92))));
    *(f32 *)((u8 *)(arg0) + (0xB0)) = (f32)((f64)(*(f32 *)((u8 *)(arg0) + (0xB0))) * 0.599999999999999978);
}
/* mkdraft:func_84110118 begin */
void func_84110118(u8 *arg0, s32 arg1) {
    D_841911E8 = func_8410B330(arg0);
    ((S1_unk_D_86002F34_00C *)arg0)->unk_24.fovy = (f32) * (s16 *)((u8 *)&D_84185264 + D_841910D8 * 0xE);
    func_84120960(arg0, arg1);
    Vec3f_SetComponentsDuplicate((f32 *)(arg0 + 0xB4), (f32) * (s16 *)((u8 *)&D_84185258 + D_841910D8 * 0xE),
                                 (f32) * (s16 *)((u8 *)&D_84185258 + D_841910D8 * 0xE + 2),
                                 (f32) * (s16 *)((u8 *)&D_84185258 + D_841910D8 * 0xE + 4));
    Vec3f_SetComponentsDuplicate((f32 *)(arg0 + 0xA8), (f32) * (s16 *)((u8 *)&D_84185258 + D_841910D8 * 0xE + 6),
                                 (f32) * (s16 *)((u8 *)&D_84185258 + D_841910D8 * 0xE + 8),
                                 (f32) * (s16 *)((u8 *)&D_84185258 + D_841910D8 * 0xE + 0xA));
    *(s32 *)((u8 *)(D_841911E8 + (D_841911EC * 8)) + 8) = D_84184148;
}
/* mkdraft:func_84110118 end */

extern void Camera_ComputeEyeFromAngles(u8 *, u8 *, f32, s16, s32);
extern void func_8410B884(u8 *arg0, void *arg1, u8 *arg2, s16 arg3);
extern void func_8410C934(u8 *arg0, s32 arg1, s16 arg2);
void func_84110264(u8 *arg0, s32 arg1) {
    func_8410C934(arg0, arg1, *(s16 *)((D_841911E8 = func_8410B330(arg0)) + 0x98));
    func_8410B884(arg0, (void *)(u32)arg1, D_841911E8, *(s16 *)((u8 *)(u32)arg1 + 0x20));
    Camera_ComputeEyeFromAngles(D_841911E8 + 0x50, arg0 + 0xA8, ((unk_D_841911E0 *)D_841911E8)->unk_74 / (f32)2, 0,
                                ((unk_D_841911E0 *)D_841911E8)->unk_92);
    ((unk_D_841911E0 *)D_841911E8)->unk_3C = 0;
    ((unk_D_841911E0 *)D_841911E8)->unk_04[D_841911EC].update = (void (*)(u8 *, s32))D_84184148;
}
extern void func_8410CC90(u8 *, s32, s16);
extern void func_84120BB4(u8 *, s32);
void BattleAnim_ModelDispatch_190(u8 *arg0, s32 arg1) {
    D_841911E8 = func_8410B330(arg0);
    func_84120BB4(arg0, arg1);
    func_8410CC90(arg0, arg1, *(s16 *)((u8 *)(D_841911E8) + (0x98)));
    *(s32 *)((u8 *)((D_841911E8 + (D_841911EC * 8))) + (8)) = (s32)D_84184148;
}
extern void func_8410C934(u8 *, s32, s16);
void BattleAnim_ModelDispatch_001(u8 *arg0, s32 arg1) {
    D_841911E8 = func_8410B330(arg0);
    func_84120BB4(arg0, arg1);
    func_8410C934(arg0, arg1, *(s16 *)((u8 *)(D_841911E8) + (0x98)));
    *(s32 *)((u8 *)((D_841911E8 + (D_841911EC * 8))) + (8)) = (s32)D_84184148;
}
extern void func_8410CAE4(u8 *, s32, s16);
extern void func_84120C20(u8 *, s32);
void BattleAnim_ModelDispatch_078(u8 *arg0, s32 arg1) {
    D_841911E8 = func_8410B330(arg0);
    func_84120C20(arg0, arg1);
    func_8410CAE4(arg0, arg1, *(s16 *)((u8 *)(D_841911E8) + (0x98)));
    *(s32 *)((u8 *)((D_841911E8 + (D_841911EC * 8))) + (8)) = (s32)D_84184148;
}
extern void func_8410ED98(u8 *, s32, s32);
extern void func_84120E14(s32);
void BattleAnim_ModelDispatch_099(u8 *arg0, s32 arg1) {
    D_841911E8 = func_8410B330(arg0);
    func_84120E14(arg1);
    func_8410ED98(arg0, arg1, 0);
    *(s32 *)((u8 *)((D_841911E8 + (D_841911EC * 8))) + (8)) = (s32)D_84184148;
}
extern void func_84120960(u8 *, s32);
void BattleAnim_ModelDispatch_085(u8 *arg0, s32 arg1) {
    D_841911E8 = func_8410B330(arg0);
    func_84120960(arg0, arg1);
    func_8410C934(arg0, arg1, *(s16 *)((u8 *)(D_841911E8) + (0x98)));
    *(s32 *)((u8 *)((D_841911E8 + (D_841911EC * 8))) + (8)) = (s32)D_84184148;
}
extern void func_84120A50(u8 *, s32);
void BattleAnim_ModelDispatch_106(u8 *arg0, s32 arg1) {
    D_841911E8 = func_8410B330(arg0);
    func_84120A50(arg0, arg1);
    func_8410CD3C(arg0, arg1, *(s16 *)((u8 *)(D_841911E8) + (0x98)));
    *(s32 *)((u8 *)((D_841911E8 + (D_841911EC * 8))) + (8)) = (s32)D_84184148;
}
extern void func_84120CA4(u8 *, s32);
void BattleAnim_ModelDispatch_036(u8 *arg0, s32 arg1) {
    D_841911E8 = func_8410B330(arg0);
    func_84120CA4(arg0, arg1);
    func_8410CC90(arg0, arg1, *(s16 *)((u8 *)(D_841911E8) + (0x98)));
    *(s32 *)((u8 *)((D_841911E8 + (D_841911EC * 8))) + (8)) = (s32)D_84184148;
}
extern void func_84120D34(u8 *, s32);
void BattleAnim_ModelDispatch_043(u8 *arg0, s32 arg1) {
    D_841911E8 = func_8410B330(arg0);
    func_84120D34(arg0, arg1);
    func_8410CC90(arg0, arg1, *(s16 *)((u8 *)(D_841911E8) + (0x98)));
    *(s32 *)((u8 *)((D_841911E8 + (D_841911EC * 8))) + (8)) = (s32)D_84184148;
}

extern void func_8410B420(u8 *, void *, s16);
extern void func_8410EA58(u8 *, void *, s16);
void BattleAnim_ModelDispatch_218(u8 *arg0, void *arg1) {
    D_841911E8 = func_8410B330(arg0);
    func_8410B420(arg0, arg1, ((unk_D_841911E0 *)D_841911E8)->unk_98);
    ((unk_D_841911E0 *)D_841911E8)->unk_04[D_841911EC].update = (void (*)(u8 *, s32))D_84184148;
}

extern void func_8410DFC4(u8 *, void *);
extern void func_8410E73C(u8 *arg0, void *arg1);
extern void BattleAnim_UpdateCameraWave(u8 *, s32);
extern s32 func_8411DC80(u16, s32 *, s32);
extern void func_841203B4(u8 *, f32, f32);
void func_84110718(u8 *arg0, u8 *arg1) {
    D_841911E8 = func_8410B330(arg0);
    func_841203B4(arg0 + 0x2C, ((unk_D_841911E0 *)D_841911E8)->unk_88, 0.05f);
    if (func_8411DC80(arg1[0x61F], (s32 *)&D_8418393C, 8) == 0) {
        func_8410DFC4(arg0, arg1);
    }
    if (func_8411DC80(*(u16 *)(D_841911E8 + 0x98), (s32 *)D_84183944, 0x1C) != 0) {
        func_8410E688(arg0, arg1);
    } else {
        func_8410E73C(arg0, arg1);
    }
    BattleAnim_UpdateCameraWave(arg0, (s32)arg1);
}

extern void func_8410B884(u8 *, void *, u8 *, s16);

void BattleAnim_ModelDispatch_079(u8 *arg0, void *arg1) {
    D_841911E8 = func_8410B330(arg0);
    func_841203B4(arg0 + 0x2C, ((unk_D_841911E0 *)D_841911E8)->unk_88, 0.05f);
    func_8410D174(arg0, arg1);
    func_8410B884(arg0, arg1, D_841911E8, *(s16 *)((u8 *)arg1 + 0x20));
    func_8410B60C(arg0, arg1, D_841911E8, arg0 + 0xB4);
}

extern void func_8410B884(u8 *arg0, void *arg1, u8 *arg2, s16 arg3);
extern void func_8410DFC4(u8 *, void *);
extern void func_841203B4(u8 *, f32, f32);
void BattleAnim_ModelDispatch_191(u8 *arg0, void *arg1) {
    D_841911E8 = func_8410B330(arg0);
    func_841203B4(arg0 + 0x2C, ((unk_D_841911E0 *)D_841911E8)->unk_88, 0.05f);
    if (10.0f < ((S1_unk_D_86002F34_00C *)arg0)->unk_60.at.y) {
        func_8410DFC4(arg0, arg1);
    } else {
        ((S1_unk_D_86002F34_00C *)arg0)->unk_60.at.y = 10.0f;
    }
    func_8410B884(arg0, arg1, D_841911E8, *(s16 *)((u8 *)arg1 + 0x20));
    func_8410B60C(arg0, arg1, D_841911E8, arg0 + 0xB4);
}

extern void func_8410DFC4(u8 *, void *);
extern void func_841203B4(u8 *, f32, f32);
void BattleAnim_ModelDispatch_184(u8 *arg0, void *arg1) {
    D_841911E8 = func_8410B330(arg0);
    func_841203B4(arg0 + 0x2C, ((unk_D_841911E0 *)D_841911E8)->unk_88, 0.05f);
    func_8410DFC4(arg0, arg1);
    func_8410C840(arg0, arg1, D_841911E8, arg0 + 0xB4);
}
