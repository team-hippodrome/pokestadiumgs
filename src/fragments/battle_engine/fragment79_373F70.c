#include "global.h"
#include "fragment79.h"
#include "fragments/battle_engine_support/fragment27.h"
#include "3FBE0.h"
#include "38A00.h"
#include "3EA20.h"

extern void GeoNode_CreateModelPart(s32, u8 *, s32, u8 *, u8 *, u8 *);
extern u8 D_800948E4[];
void func_841046E0(S1_unk_D_86002F58_004_000 *arg0) {
    GeoNode_CreateModelPart(0, arg0, -1, (u8 *)&D_800948D0, (u8 *)&D_800948DC, D_800948E4);
    GraphNode_AppendChild(D_84190030, arg0);
    arg0->unk_000.unk_01 &= ~1;
}

void func_8410474C(void) {
    s32 i;

    func_80037E9C(0, D_84190030);
    for (i = 0; i < 32; i++) {
        func_841046E0(&D_8418D2A0[i].unk_000);
        D_8418D2A0[i].unk_168 = 0;
    }
}

Particle *func_841047A4(S1_unk_D_86002F58_004_000 *arg0) {
    return arg0->unk_000.unk_14;
}

// Claims the first entry of D_8418D2A0 whose unk_168 is 0 and sets it to 1;
// func_84104818 clears it again. When all 32 entries are in use, passes
// "Can't Alloc Hms Effect Dynamic"
// to func_84105CA0 and returns NULL.
S1_unk_D_86002F58_004_000 *func_841047AC(void) {
    s32 i;
    S1_unk_D_86002F58_004_000 *entry;

    entry = NULL;
    for (i = 0; i < 32; i++) {
        if (D_8418D2A0[i].unk_168 == 0) {
            D_8418D2A0[i].unk_168 = 1;
            entry = &D_8418D2A0[i].unk_000;
            break;
        }
    }
    if (entry == NULL) {
        func_84105CA0("Can't Alloc Hms Effect Dynamic");
    }
    return entry;
}

void func_84104818(S1_unk_D_86002F58_004_000 *arg0) {
    s32 i;

    for (i = 0; i < 32; i++) {
        if (arg0 == &D_8418D2A0[i].unk_000) {
            break;
        }
    }
    if (i == 32) {
        func_84105CA0("Can't Remove Hms Shape");
    }
    D_8418D2A0[i].unk_168 = 0;
    D_8418D2A0[i].unk_000.unk_000.unk_02 &= ~2;
    ModelRenderer_ClearDisplayObject(&D_8418D2A0[i].unk_000);
}
void func_8410488C(Particle *arg0) {
    S1_unk_D_86002F58_004_000 *ptr = arg0->unk_0C;
    if (ptr != NULL) func_84104818(ptr);
}

void BattleAnim_SetModelAnimFrame(S1_unk_D_86002F58_004_000 *arg0, s16 arg1) {
    ModelAnim_SetFrame(arg0, arg1);
}

void func_841048E0(S1_unk_D_86002F58_004_000 *arg0, s16 arg1) {
    Model_InitDisplayObject(arg0, 0, -1, D_8418CA20[arg1]);
}

extern void ModelAnim_BindTransformCurve(u8 *, s32, s32, s32);
void BattleAnim_BindModelAnim(S1_unk_D_86002F58_004_000 *arg0, s16 arg1) {
    ModelAnim_BindTransformCurve(arg0, 0, D_8418CA20[arg1], 0x10000);
}

void BattleAnim_BindModelAnimReversed(S1_unk_D_86002F58_004_000 *arg0, s16 arg1) {
    ModelAnim_BindTransformCurve(arg0, 0, D_8418CA20[arg1], 0xFFFF0000);
    ModelAnim_SetFrame(arg0, (s16)((arg0->unk_040.unk_04)->unk_0A - 1));
}

void func_841049B4(S1_unk_D_86002F58_004_000 *arg0) {
    ModelAnim_SetFrame(arg0, (s16)((arg0->unk_040.unk_04)->unk_0A - 1));
}

s32 BattleAnim_IsModelAnimComplete(S1_unk_D_86002F58_004_000 *arg0) {
    s32 result = 0;
    if (arg0->unk_040.unk_08 == 0) {
        result = 1;
    }
    return result;
}

void func_84104A00(Particle *arg0) {
    unk_Particle_10 *obj;
    s32 var;
    s32 index;

    // The vector at unk_38 is written and also passed by address; giving it a
    // named f32* local costs one more stack slot and grows the frame.
    obj = arg0->unk_10;
    if (obj->unk_10 != NULL && obj->unk_10->unk_10 != NULL && obj->unk_10->unk_10->unk_00 == 1) {
        arg0->unk_38.x = D_8418C958[obj->unk_10->unk_10->unk_02].x;
        arg0->unk_38.y = D_8418C958[obj->unk_10->unk_10->unk_02].y;
        arg0->unk_38.z = D_8418C958[obj->unk_10->unk_10->unk_02].z;
    } else {
        if (ParticleMath_HasBits(&obj->unk_04, 0x1000000)) {
            arg0->unk_38.x = 0.0f;
            arg0->unk_38.y = 0.0f;
            arg0->unk_38.z = 0.0f;
        } else if (ParticleMath_HasBits(&obj->unk_04, 0x4000000)) {
            arg0->unk_38.x = func_8411E1D4(arg0->unk_08) * -150.0f;
            arg0->unk_38.y = 0.0f;
            arg0->unk_38.z = 0.0f;
        } else if (ParticleMath_HasBits(&obj->unk_04, 0x100000)) {
            func_8411DCCC(arg0->unk_08, &arg0->unk_38);
            if (obj != NULL) {
                if (ParticleMath_HasBits(&obj->unk_04, 0x40000)) {
                    arg0->unk_38.y = 0.0f;
                } else if (ParticleMath_HasBits(&obj->unk_04, 0x80000)) {
                    arg0->unk_38.y = func_8411EF90(arg0->unk_08);
                }
            }
        } else {
            if (ParticleMath_HasBits(&obj->unk_04, 0x200000)) {
                var = 100;
            } else {
                var = arg0->unk_7E;
            }
            // The vector at unk_38 is the third argument (a2) of
            // GeoRender_FindAnchorPosition; func_8411DCCC rewrites it when the call returns 0.
            if (!GeoRender_FindAnchorPosition(&arg0->unk_08->displayObject, var, &arg0->unk_38)) {
                func_8411DCCC(arg0->unk_08, &arg0->unk_38);
            }
            if (obj != NULL) {
                if (ParticleMath_HasBits(&obj->unk_04, 0x40000)) {
                    arg0->unk_38.y = 0.0f;
                } else if (ParticleMath_HasBits(&obj->unk_04, 0x80000)) {
                    arg0->unk_38.y = func_8411EF90(arg0->unk_08);
                }
            }
        }
        index = func_8411E1F8(arg0->unk_08);
        if ((D_84193DD0->sides[index].flags & BATTLE_SNAPSHOT_SIDE_FLAG_UNDERGROUND) != 0) {
            if (!ParticleMath_HasBits(&obj->unk_08, 8)) {
                if (!ParticleMath_HasBits(&obj->unk_04, 0x40000)) {
                    arg0->unk_38.x = arg0->unk_08->displayObject.unk_024.x;
                    arg0->unk_38.z = arg0->unk_08->displayObject.unk_024.z;
                    arg0->unk_38.y = arg0->unk_08->displayObject.unk_024.y + func_8411E1BC(arg0->unk_08);
                    if (arg0->unk_38.y >= 30.0f) {
                        arg0->unk_38.y = 30.0f;
                    }
                    if (ParticleMath_HasBits(&obj->unk_04, 0x80000)) {
                        arg0->unk_38.y = 0.0f;
                    }
                }
            }
        }
        if (ParticleMath_HasBits(&obj->unk_08, 0x20)) {
            arg0->unk_2C.x = 0.0f;
            arg0->unk_2C.y = 0.0f;
            arg0->unk_2C.z = 0.0f;
            arg0->unk_38.x = D_84190020.x;
            arg0->unk_38.y = D_84190020.y;
            arg0->unk_38.z = D_84190020.z;
        }
    }
}

/* mkdraft:func_84104D28 begin */
// Allocates an effect object with func_841047AC (an entry of D_8418D2A0),
// cross-links it with the record arg1 and
// binds the model and animation named by model->unk_14. The object's position
// becomes the sum of the four vectors unk_38, unk_2C, unk_44 and unk_50 of
// arg1; when bit 0x10 of model->unk_08 is set, D_84190020 also receives the sum
// of the first two.

S1_unk_D_86002F58_004_000 *func_84104D28(unk_D_84190150 *arg0, Particle *arg1, s32 arg2) {
    S1_unk_D_86002F58_004_000 *obj;
    ActivePokemon *state;
    unk_Particle_10 *model;

    obj = func_841047AC();
    state = arg1->unk_08;
    model = arg0->unk_00;
    if (obj != NULL) {
        obj->unk_000.unk_14 = arg1;
        arg1->unk_0C = obj;
        arg1->unk_7E = arg2;
        if (ParticleMath_HasBits(&model->unk_04, 1)) {
            BattleAnim_GetPointAlongCameraRay(&arg1->unk_38, model->unk_14->unk_06);
        } else {
            func_84104A00(arg1);
        }
        obj->unk_024.x = arg1->unk_38.x + arg1->unk_2C.x + arg1->unk_44.x + arg1->unk_50.x;
        obj->unk_024.y = arg1->unk_38.y + arg1->unk_2C.y + arg1->unk_44.y + arg1->unk_50.y;
        obj->unk_024.z = arg1->unk_38.z + arg1->unk_2C.z + arg1->unk_44.z + arg1->unk_50.z;
        if (ParticleMath_HasBits(&model->unk_08, 0x10)) {
            D_84190020.x = arg1->unk_38.x + arg1->unk_2C.x;
            D_84190020.y = arg1->unk_38.y + arg1->unk_2C.y;
            D_84190020.z = arg1->unk_38.z + arg1->unk_2C.z;
        }
        func_84102750(arg1->unk_0C, model);
        if (model->unk_14->unk_00) {
            func_841048E0(obj, model->unk_14->unk_00);
            if (state->displayObject.unk_000.unk_02 & 2) {
                obj->unk_000.unk_02 |= 2;
            }
            if (ParticleMath_HasBits(&model->unk_08, 2)) {
                obj->animType = 3;
            }
        }
        if (model->unk_14->unk_02) {
            if (ParticleMath_HasBits(&model->unk_04, 0x4000)) {
                BattleAnim_BindModelAnimReversed(obj, model->unk_14->unk_02);
            } else {
                BattleAnim_BindModelAnim(obj, model->unk_14->unk_02);
            }
            if (ParticleMath_HasBits(&model->unk_04, 0x8000)) {
                func_841049B4(obj);
            }
        }
        obj->materialAlpha = arg1->unk_87;
    }
    return obj;
}
/* mkdraft:func_84104D28 end */

S1_unk_D_86002F58_004_000 *func_84104F54(Particle *arg0) {
    S1_unk_D_86002F58_004_000 *value;
    value = func_841047AC();
    if (value != NULL) {
        value->unk_000.unk_14 = arg0;
        arg0->unk_0C = value;
        BattleAnim_GetPointAlongCameraRay(&value->unk_024, 50.0f);
        func_841048E0(value, 0x130);
    }
    return value;
}
