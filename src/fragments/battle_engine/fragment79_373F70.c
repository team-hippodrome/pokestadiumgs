#include "global.h"
#include "fragment79.h"
#include "fragments/battle_engine_support/fragment27.h"
#include "3FBE0.h"
#include "38A00.h"
#include "3EA20.h"

extern void GeoNode_CreateModelPart(s32, u8 *, s32, u8 *, u8 *, u8 *);
extern u8 D_800948E4[];
void func_841046E0(u8 *arg0) {
    GeoNode_CreateModelPart(0, arg0, -1, (u8 *)&D_800948D0, (u8 *)&D_800948DC, D_800948E4);
    GraphNode_AppendChild(D_84190030, arg0);
    arg0[1] &= 0xFFFE;
}

void func_8410474C(void) {
    s32 i;

    func_80037E9C(0, D_84190030);
    for (i = 0; i < 32; i++) {
        func_841046E0(&D_8418D2A0[i * 0x16C]);
        *(u32 *)&D_8418D2A0[i * 0x16C + 0x168] = 0;
    }
}

s32 func_841047A4(u8 *arg0) {
    return *(s32 *)(arg0 + 0x14);
}

// Claims the first 0x16C-byte entry of D_8418D2A0 whose word at +0x168 is 0
// and sets that word to 1; func_84104818 clears it again. When every entry up
// to D_84190020 is in use, passes "Can't Alloc Hms Effect Dynamic"
// to func_84105CA0 and returns NULL.
S1_unk_D_86002F58_004_000 *func_841047AC(void) {
    s32 i;
    S1_unk_D_86002F58_004_000 *entry;

    entry = NULL;
    i = 0;
    do {
        if (*(s32 *)(D_8418D2A0 + i * 0x16C + 0x168) == 0) {
            *(s32 *)(D_8418D2A0 + i * 0x16C + 0x168) = 1;
            entry = D_8418D2A0 + i * 0x16C;
            break;
        }
        i++;
    } while (D_84190020 != D_8418D2A0 + i * 0x16C);
    if (entry == NULL) {
        func_84105CA0("Can't Alloc Hms Effect Dynamic");
    }
    return entry;
}

void func_84104818(S1_unk_D_86002F58_004_000 *arg0) {
    s32 i;

    for (i = 0; i < 32; i++) {
        if ((u8 *)arg0 == (u8 *)D_8418D2A0 + i * 0x16C) {
            break;
        }
    }
    if (D_84190020 == (u8 *)D_8418D2A0 + i * 0x16C) {
        func_84105CA0("Can't Remove Hms Shape");
    }
    *(s32 *)((u8 *)D_8418D2A0 + i * 0x16C + 0x168) = 0;
    ((u8 *)D_8418D2A0 + i * 0x16C)[2] &= 0xFFFD;
    ModelRenderer_ClearDisplayObject((u8 *)D_8418D2A0 + i * 0x16C);
}
void func_8410488C(u8 *arg0) {
    S1_unk_D_86002F58_004_000 *ptr = *(u8 **)(arg0 + 0xC);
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

s32 BattleAnim_IsModelAnimComplete(u8 *arg0) {
    s32 result = 0;
    if (*(s32 *)(arg0 + 0x48) == 0) {
        result = 1;
    }
    return result;
}

extern s32 func_8003C9B8();

void func_84104A00(Particle *arg0) {
    u8 *obj;
    s32 var;
    s32 index;

    // The vector at arg0+0x38 is written and also passed by address; giving it a
    // named f32* local costs one more stack slot and grows the frame.
    obj = arg0->unk_10;
    if (*(u8 **)(obj + 0x10) != NULL && *(u8 **)(*(u8 **)(obj + 0x10) + 0x10) != NULL && *(s16 *)(*(u8 **)(*(u8 **)(obj + 0x10) + 0x10) + 0) == 1) {
        // Three-float offsets from D_8418C958, indexed by the s16 at +2 of the
        // object reached through obj+0x10 -> +0x10.
        arg0->unk_38.x = ((f32 (*)[3])D_8418C958)[*(s16 *)(*(u8 **)(*(u8 **)(obj + 0x10) + 0x10) + 2)][0];
        arg0->unk_38.y = ((f32 (*)[3])D_8418C958)[*(s16 *)(*(u8 **)(*(u8 **)(obj + 0x10) + 0x10) + 2)][1];
        arg0->unk_38.z = ((f32 (*)[3])D_8418C958)[*(s16 *)(*(u8 **)(*(u8 **)(obj + 0x10) + 0x10) + 2)][2];
    } else {
        // obj+4 selects this branch chain; obj+8 carries the flags tested
        // further down.
        if (ParticleMath_HasBits((s32 *)(obj + 4), 0x1000000)) {
            arg0->unk_38.x = 0.0f;
            arg0->unk_38.y = 0.0f;
            arg0->unk_38.z = 0.0f;
        } else if (ParticleMath_HasBits((s32 *)(obj + 4), 0x4000000)) {
            arg0->unk_38.x = func_8411E1D4(*(s32 *)((u8 *) &arg0->unk_08)) * -150.0f;
            arg0->unk_38.y = 0.0f;
            arg0->unk_38.z = 0.0f;
        } else if (ParticleMath_HasBits((s32 *)(obj + 4), 0x100000)) {
            func_8411DCCC(arg0->unk_08, &arg0->unk_38.x);
            if (obj != NULL) {
                if (ParticleMath_HasBits((s32 *)(obj + 4), 0x40000)) {
                    arg0->unk_38.y = 0.0f;
                } else if (ParticleMath_HasBits((s32 *)(obj + 4), 0x80000)) {
                    arg0->unk_38.y = func_8411EF90(arg0->unk_08);
                }
            }
        } else {
            if (ParticleMath_HasBits((s32 *)(obj + 4), 0x200000)) {
                var = 100;
            } else {
                var = arg0->unk_7E;
            }
            // The vector at arg0+0x38 is the third argument (a2) of
            // func_8003C9B8; func_8411DCCC rewrites it when the call returns 0.
            if (!func_8003C9B8(arg0->unk_08, (s16)var, &arg0->unk_38.x)) {
                func_8411DCCC(arg0->unk_08, &arg0->unk_38.x);
            }
            if (obj != NULL) {
                if (ParticleMath_HasBits((s32 *)(obj + 4), 0x40000)) {
                    arg0->unk_38.y = 0.0f;
                } else if (ParticleMath_HasBits((s32 *)(obj + 4), 0x80000)) {
                    arg0->unk_38.y = func_8411EF90(arg0->unk_08);
                }
            }
        }
        // D_84193DD0 holds 16-byte records; bit 2 of the halfword at +0x12
        // enables the block below, which rebuilds the vector from the floats at
        // +0x24, +0x28 and +0x2C of the object at arg0+8.
        index = func_8411E1F8(arg0->unk_08);
        if ((D_84193DD0->sides[index].flags & BATTLE_SNAPSHOT_SIDE_FLAG_UNDERGROUND) != 0) {
            if (!ParticleMath_HasBits((s32 *)(obj + 8), 8)) {
                if (!ParticleMath_HasBits((s32 *)(obj + 4), 0x40000)) {
                    arg0->unk_38.x = (arg0->unk_08)->displayObject.unk_024.x;
                    arg0->unk_38.z = (arg0->unk_08)->displayObject.unk_024.z;
                    arg0->unk_38.y = (arg0->unk_08)->displayObject.unk_024.y + func_8411E1BC(arg0->unk_08);
                    if (arg0->unk_38.y >= 30.0f) {
                        arg0->unk_38.y = 30.0f;
                    }
                    if (ParticleMath_HasBits((s32 *)(obj + 4), 0x80000)) {
                        arg0->unk_38.y = 0.0f;
                    }
                }
            }
        }
        if (ParticleMath_HasBits((s32 *)(obj + 8), 0x20)) {
            arg0->unk_2C.x = 0.0f;
            arg0->unk_2C.y = 0.0f;
            arg0->unk_2C.z = 0.0f;
            arg0->unk_38.x = *(f32 *)(D_84190020 + 0);
            arg0->unk_38.y = *(f32 *)(D_84190020 + 4);
            arg0->unk_38.z = *(f32 *)(D_84190020 + 8);
        }
    }
}

/* mkdraft:func_84104D28 begin */
// func_84104D28 - matched in src/fragments/79/fragment79_373F70.c
// (replaces the GLOBAL_ASM pragma for asm/us/nonmatchings/fragments/79/
//  fragment79_373F70/func_84104D28.s).
//
// File-scope declarations already present in fragment79_373F70.c:
//   extern u8 D_84190020[];
//   extern u8 D_8418D2A0[];
// and the functions defined above the splice point:
//   func_841047AC, func_841048E0, BattleAnim_BindModelAnim,
//   BattleAnim_BindModelAnimReversed, func_841049B4.

// The four 3-float vectors summed by func_84104D28 at arg1+0x38, +0x2C, +0x44
// and +0x50. Reading their components through a struct pointer is what makes
// IDO emit the loads and adds in the retail object's order; the same sum over
// *(f32 *)(arg1 + n) casts orders the last add's operands differently.

// Allocates an effect object with func_841047AC (an entry of D_8418D2A0),
// cross-links it with the record arg1 (obj+0x14 = arg1, arg1+0xC = obj) and
// binds the animations named by the s16 indices at *(u8 **)(model + 0x14).
// obj+0x24, +0x28 and +0x2C become the component-wise sum of the four vectors
// at arg1+0x38, +0x2C, +0x44 and +0x50; when bit 0x10 of the word at model+8
// is set, D_84190020 also receives the sum of the first two.

S1_unk_D_86002F58_004_000 *func_84104D28(u8 *arg0, Particle *arg1, s32 arg2) {
    S1_unk_D_86002F58_004_000 *obj;
    ActivePokemon *state;
    u8 *model;

    obj = func_841047AC();
    state = arg1->unk_08;
    model = *(u8 **)arg0;
    if (obj != NULL) {
        obj->unk_000.unk_14 = arg1;
        arg1->unk_0C = obj;
        arg1->unk_7E = arg2;
        if (ParticleMath_HasBits(model + 4, 1)) {
            BattleAnim_GetPointAlongCameraRay((u8 *) &arg1->unk_38,
                *(s16 *)(*(u8 **)(model + 0x14) + 6));
        } else {
            func_84104A00(arg1);
        }
        obj->unk_024.x = arg1->unk_38.x +
            arg1->unk_2C.x +
            arg1->unk_44.x +
            arg1->unk_50.x;
        obj->unk_024.y = arg1->unk_38.y +
            arg1->unk_2C.y +
            arg1->unk_44.y +
            arg1->unk_50.y;
        obj->unk_024.z = arg1->unk_38.z +
            arg1->unk_2C.z +
            arg1->unk_44.z +
            arg1->unk_50.z;
        if (ParticleMath_HasBits(model + 8, 0x10)) {
            *(f32 *)(D_84190020 + 0) =
                arg1->unk_38.x +
                arg1->unk_2C.x;
            *(f32 *)(D_84190020 + 4) =
                arg1->unk_38.y +
                arg1->unk_2C.y;
            *(f32 *)(D_84190020 + 8) =
                arg1->unk_38.z +
                arg1->unk_2C.z;
        }
        func_84102750(arg1->unk_0C, model);
        if (*(s16 *)(*(u8 **)(model + 0x14))) {
            func_841048E0(obj, *(s16 *)(*(u8 **)(model + 0x14)));
            if (state->displayObject.unk_000.unk_02 & 2) {
                obj->unk_000.unk_02 |= 2;
            }
            if (ParticleMath_HasBits(model + 8, 2)) {
                obj->animType = 3;
            }
        }
        if (*(s16 *)(*(u8 **)(model + 0x14) + 2)) {
            if (ParticleMath_HasBits(model + 4, 0x4000)) {
                BattleAnim_BindModelAnimReversed(obj,
                    *(s16 *)(*(u8 **)(model + 0x14) + 2));
            } else {
                BattleAnim_BindModelAnim(obj,
                    *(s16 *)(*(u8 **)(model + 0x14) + 2));
            }
            if (ParticleMath_HasBits(model + 4, 0x8000)) {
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
        BattleAnim_GetPointAlongCameraRay((u8 *) &value->unk_024, 50.0f);
        func_841048E0(value, 0x130);
    }
    return value;
}
