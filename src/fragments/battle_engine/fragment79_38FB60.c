#include "global.h"
#include "fragment79.h"
#include "3EA20.h"
#include "36300.h"

extern void func_8411FEE8(u16);
extern void func_841125F4(s32, s32);

f32 *func_841202D0(f32 *arg0, f32 *arg1) {
    arg0[0] = arg1[0];
    arg0[1] = arg1[1];
    arg0[2] = arg1[2];
    return arg0;
}

s16 *func_841202F0(s16 *arg0, s16 *arg1) {
    arg0[0] = arg1[0];
    arg0[1] = arg1[1];
    arg0[2] = arg1[2];
    return arg0;
}

s32 BattleAnim_StepToS16(s16* arg0, s16 arg1, s16 arg2) {
    s16 temp_v0 = arg1 - *arg0;

    if (arg2 < 0) {
        arg2 *= -1;
    }

    if (temp_v0 > 0) {
        temp_v0 -= arg2;
        if (temp_v0 >= 0) {
            *arg0 = arg1 - temp_v0;
        } else {
            *arg0 = arg1;
        }
    } else {
        temp_v0 += arg2;
        if (temp_v0 <= 0) {
            *arg0 = arg1 - temp_v0;
        } else {
            *arg0 = arg1;
        }
    }

    if (arg1 == *arg0) {
        return 0;
    }

    return 1;
}

void func_841203B4(f32 *arg0, f32 arg1, f32 arg2) {
    *arg0 = *arg0 + (arg1 - *arg0) * arg2;
    if (*arg0 < D_84189C30 && *arg0 > D_84189C38) {
        *arg0 = 0.0f;
    }
}

void BattleAnim_Vec3fSetPolarXZ(void *arg0, f32 arg1, s16 arg2) {
    s32 index;

    index = ((u16) arg2) >> 4;
    (*(f32 *)((u8 *)(arg0) + (0))) = D_80088E50[index] * arg1;
    (*(f32 *)((u8 *)(arg0) + (8))) = D_80087E50[index] * arg1;
}

void BattleAnim_InitSwayOffset(void *arg0, f32 arg1, s16 arg2) {
    (*(f32 *)((u8 *)(arg0) + (0x608))) = arg1;
    (*(f32 *)((u8 *)(arg0) + (0x5F8))) = D_80088E50[(u16) arg2 >> 4] * arg1;
    (*(f32 *)((u8 *)(arg0) + (0x5F4))) = D_80087E50[(u16) arg2 >> 4] * arg1;
    (*(f32 *)((u8 *)(arg0) + (0x610))) = D_84189C40;
}
// Close to Pokemon Stadium's BattleAnim_UpdateSwayPhysicsToTarget; GS takes the downward
// pull as arg4 instead of a 20.0f constant and steers along rotationY + 0x4000 instead of
// an angle argument.
// The callers in this file declare arg1 (target speed) and arg2 (step) as s32 and pass
// IEEE float bit patterns, so both are read back here as f32.
// Field names follow the Pokemon Stadium twin's BattlePlayerEntity (launchSpeed, swayDamping).
void func_841204BC(void *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4) {
    f32 sp54;
    f32 sp50;
    UNUSED f32 sp4C;
    UNUSED s32 pad;
    Vec3f sp3C;
    UNUSED s32 pad2;
    f32 temp_fa1;
    f32 temp_fa2;
    f32 var_fa0;

    sp54 = ((ActivePokemon *)arg0)->swayDamping;
    sp50 = ((ActivePokemon *)arg0)->launchSpeed;
    ((ActivePokemon *)arg0)->launchSpeed = Math_StepToF(sp50, *(f32 *)&arg1, *(f32 *)&arg2, *(f32 *)&arg2);

    var_fa0 = ((ActivePokemon *)arg0)->launchSpeed;
    if (*(f32 *)&arg1 <= var_fa0) {
        if (&((ActivePokemon *)arg0)->unk_5F0) {} // FAKE: removing this empty address test gives diff score 1433
        var_fa0 = 0.0f;
    }

    sp3C.z = D_80088E50[(u16)arg3 >> 4] * var_fa0;
    sp3C.y = D_80087E50[(u16)arg3 >> 4] * var_fa0;

    temp_fa1 = -sp54 * ((sp50 * ((ActivePokemon *)arg0)->unk_5F0.z) + sp3C.z);
    temp_fa2 = -arg4 - (sp54 * ((sp50 * ((ActivePokemon *)arg0)->unk_5F0.y) + sp3C.y));

    ((ActivePokemon *)arg0)->unk_5F0.z = ((ActivePokemon *)arg0)->unk_5F0.z + sp3C.z + (temp_fa1 * D_84189C44);
    ((ActivePokemon *)arg0)->unk_5F0.y = ((ActivePokemon *)arg0)->unk_5F0.y + sp3C.y + (temp_fa2 * D_84189C48);
    sp3C.y = ((ActivePokemon *)arg0)->unk_5F0.y;
    ((ActivePokemon *)arg0)->unk_5F0.x = 0.0f;

    BattleAnim_Vec3fSetPolarXZ(&sp3C, ((ActivePokemon *)arg0)->unk_5F0.z, ((ActivePokemon *)arg0)->displayObject.unk_01E.y + DEG_TO_BINANG(90));
    Vec3f_AddInPlace((f32 *)&((ActivePokemon *)arg0)->displayObject.unk_024, (f32 *)&sp3C);
}

void func_8412060C(u8 *arg0) {
    s32 i;

    for (i = 0; i < 2; i++) {
        arg0[i * 0x170 + 0x2D9] &= ~1;
    }
}

extern void Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);
extern void func_8411EFE4(s32);
void func_8412063C(void *arg0) {
    func_8411EFE4((s32) arg0);
    Vec3f_SetComponentsDuplicate((f32 *)((u8 *)(*(void **)D_841911E0) + 0xC0), 0.0f, 1.0f, 0.0f);
    Vec3f_SetComponentsDuplicate((f32 *)((u8 *)(arg0) + 0x30), 1.0f, 1.0f, 1.0f);
    (*(u8 *)((u8 *)(arg0) + (0x2))) &= 0xFFFD;
    func_8412060C(arg0);
    (*(u8 *)((u8 *)(arg0) + (0x1C))) = 0;
    (*(u8 *)((u8 *)(arg0) + (0x61F))) = 0xFF;
}

void func_841206D0(void *arg0)
{
  *((u8 *) (((u8 *) arg0) + 2)) = (u8) ((*((u8 *) (((u8 *) arg0) + 2))) & 0xFFFD);
  *(((u8 *) arg0) + 0x61F) = 0xFF;
  func_8412060C(arg0);
}

extern s32 func_8411E1F8(s32);
extern void func_8411EFE4(s32);
extern void func_84108F88(u8 *, s32);
extern void func_84108E00(u8 *, s32);
extern void Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);
void BattleAnim_InitActorFromActionFlags(u8 *arg0) {
    func_8411EFE4((s32)arg0);
    Vec3f_SetComponentsDuplicate((f32 *)(arg0 + 48), 1.0f, 1.0f, 1.0f);
    if ((((unk_D_84193DD0 *)D_84193DD0)->unk_10[func_8411E1F8((s32)arg0)].unk_02 & BATTLE_SNAPSHOT_SIDE_FLAG_FLYING) != 0 || (((ActivePokemon *)arg0)->unk_7F4 & 8) != 0) {
        ((ActivePokemon *)arg0)->displayObject.unk_024.y = ((ActivePokemon *)arg0)->unk_650 + 200.0f;
    }
    if ((((unk_D_84193DD0 *)D_84193DD0)->unk_10[func_8411E1F8((s32)arg0)].unk_02 & BATTLE_SNAPSHOT_SIDE_FLAG_UNDERGROUND) != 0) {
        if (((ActivePokemon *)arg0)->displayObject.modelId != 50 && ((ActivePokemon *)arg0)->displayObject.modelId != 51) func_8411EE74(arg0);
    }
    arg0[28] = 0;
    if ((((unk_D_84193DD0 *)D_84193DD0)->unk_10[func_8411E1F8((s32)arg0)].unk_00 & 7) != 0 && ((ActivePokemon *)arg0)->displayObject.modelId != 252) func_84108F88(arg0, 2);
    if (((unk_D_84193DD0 *)D_84193DD0)->unk_10[func_8411E1F8((s32)arg0)].unk_00 == 32 && ((ActivePokemon *)arg0)->displayObject.modelId != 252) func_84108F88(arg0, 1);
    if ((((ActivePokemon *)arg0)->unk_7F4 & 4) != 0) func_8411EE74(arg0);
    if ((*(u16 *)(arg0 + 86) & 1) != 0 && (((ActivePokemon *)arg0)->unk_7F4 & 2) == 0 && (((ActivePokemon *)arg0)->unk_7F4 & 1) == 0) func_84112290(arg0);
    if (((u16 (*)[8])(D_84193DD0 + 14))[func_8411E1F8((s32)arg0)][0] == 0) func_8411EE74(arg0);
    if ((((unk_D_84193DD0 *)D_84193DD0)->unk_10[func_8411E1F8((s32)arg0)].unk_00 & 7) != 0 && (arg0[1] & 1) == 0) func_84108E00(arg0, 2);
    if (((unk_D_84193DD0 *)D_84193DD0)->unk_10[func_8411E1F8((s32)arg0)].unk_00 == 32 && (arg0[1] & 1) == 0) func_84108E00(arg0, 1);
}

extern void Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);
void func_84120960(void *arg0, void *arg1) {
    f32 f1;
    (*(s16 *)((u8 *)(arg1) + (0x7EA))) = 0;
    Vec3f_SetComponentsDuplicate((f32 *)((u8 *)(arg0) + (0xC0)), 0.0f, 1.0f, 0.0f);
    func_8411EF08((u8 *) D_84191208);
    func_8411EF08((u8 *) D_8419120C);
    BattleAnim_InitActorFromActionFlags(D_84191208);
    BattleAnim_InitActorFromActionFlags(D_8419120C);
    if (((unk_D_84193DD0 *)D_84193DD0)->unk_10[0].unk_02 & BATTLE_SNAPSHOT_SIDE_FLAG_MINIMIZED) {
        Vec3f_SetComponentsDuplicate((f32 *)((u8 *)D_84191208 + 0x30), D_84189C4C, D_84189C4C, D_84189C4C);
    }
    f1 = D_84189C54;
    if (((unk_D_84193DD0 *)D_84193DD0)->unk_10[1].unk_02 & BATTLE_SNAPSHOT_SIDE_FLAG_MINIMIZED) {
        Vec3f_SetComponentsDuplicate((f32 *)((u8 *)D_8419120C + 0x30), f1, f1, f1);
    }
    func_8410B578(0.0f);
}

extern void Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);
extern s32 func_8411E164(s32 arg0);
void func_84120A50(void *arg0, void *arg1) {
    (*(s16 *)((u8 *)(arg1) + (0x7EA))) = 0;
    Vec3f_SetComponentsDuplicate((f32 *)((u8 *)(arg0) + (0xC0)), 0.0f, 1.0f, 0.0f);
    func_8411EF08((u8 *) D_84191208);
    func_8411EF08((u8 *) D_8419120C);
    BattleAnim_InitActorFromActionFlags(func_8411E164((s32) arg1));
    func_8410B578(0.0f);
}

extern void Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);
void func_84120AC4(void *arg0, void *arg1) {
    f32 f1;
    (*(s16 *)((u8 *)(arg1) + (0x7EA))) = 0;
    Vec3f_SetComponentsDuplicate((f32 *)((u8 *)(arg0) + (0xC0)), 0.0f, 1.0f, 0.0f);
    func_8411EF08((u8 *) D_84191208);
    func_8411EF08((u8 *) D_8419120C);
    BattleAnim_InitActorFromActionFlags(D_84191208);
    BattleAnim_InitActorFromActionFlags(D_8419120C);
    if (((unk_D_84193DD0 *)D_84193DD0)->unk_10[0].unk_02 & BATTLE_SNAPSHOT_SIDE_FLAG_MINIMIZED) {
        Vec3f_SetComponentsDuplicate((f32 *)((u8 *)D_84191208 + 0x30), D_84189C58, D_84189C58, D_84189C58);
    }
    f1 = D_84189C60;
    if (((unk_D_84193DD0 *)D_84193DD0)->unk_10[1].unk_02 & BATTLE_SNAPSHOT_SIDE_FLAG_MINIMIZED) {
        Vec3f_SetComponentsDuplicate((f32 *)((u8 *)D_8419120C + 0x30), f1, f1, f1);
    }
    func_8410B578(0.0f);
}

extern void Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);
void func_8411EF2C(s32 arg0);
void func_8410B578(f32 arg0);
void func_84120BB4(u8 *arg0, s32 arg1) {
    (*(s16 *)((u8 *)(arg1) + (0x7EA))) = 0;
    Vec3f_SetComponentsDuplicate((f32 *) (arg0 + 0xC0), 0.0f, 1.0f, 0.0f);
    func_8411EF2C(arg1);
    BattleAnim_InitActorFromActionFlags(D_84191208);
    BattleAnim_InitActorFromActionFlags(D_8419120C);
    func_8410B578(0.0f);
}

extern void Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);
extern void func_8411EFE4(s32);
void func_84120C20(void *arg0, void *arg1) {
    (*(s16 *)((u8 *)(arg1) + (0x7EA))) = 0;
    Vec3f_SetComponentsDuplicate((f32 *)((u8 *)(arg0) + (0xC0)), 0.0f, 1.0f, 0.0f);
    func_8411EFE4((s32) arg1);
    Vec3f_SetComponentsDuplicate((f32 *)((u8 *)(arg1) + (0x30)), 1.0f, 1.0f, 1.0f);
    func_8411EF2C((s32) arg1);
    (*(u8 *)((u8 *)(arg1) + (0x1C))) = 0;
    func_8410B578(0.0f);
}

extern void Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);
extern s32 func_8411E164(s32 arg0);
extern void func_841125F4(s32, s32);
void func_84120CA4(void *arg0, void *arg1) {
    (*(s16 *)((u8 *)(arg1) + (0x7EA))) = 0;
    Vec3f_SetComponentsDuplicate((f32 *)((u8 *)(arg0) + (0xC0)), 0.0f, 1.0f, 0.0f);
    func_8411EF08((u8 *) D_84191208);
    func_8411EF08((u8 *) D_8419120C);
    BattleAnim_InitActorFromActionFlags(D_84191208);
    BattleAnim_InitActorFromActionFlags(D_8419120C);
    func_841125F4(func_8411E164((s32) arg1), 0);
    func_8410B578(0.0f);
}

extern void func_8411EFE4(s32);
extern s32 func_8411E164(s32);
extern void func_841125F4(s32, s32);
extern void Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);
void func_84120D34(void *arg0, void *arg1)
{
  s32 temp_v1;
  *((s16 *) (((u8 *) arg1) + 0x7EA)) = 0;
  func_8411EFE4(D_84191208);
  func_8411EFE4(D_8419120C);
  func_8411EF08((u8 *) D_84191208);
  func_8411EF08((u8 *) D_8419120C);
  temp_v1 = (s32) arg1;
  BattleAnim_InitActorFromActionFlags(D_84191208);
  BattleAnim_InitActorFromActionFlags(D_8419120C);
  func_841125F4(func_8411E164(temp_v1), 0);
  Vec3f_SetComponentsDuplicate((f32 *) (((u8 *) arg0) + 0xC0), 0.0f, 1.0f, 0.0f);
  temp_v1 = *((s16 *) (((u8 *) arg1) + 0x1A));
  if ((temp_v1 != 0x32) && ((*((s16 *) (((u8 *) arg1) + 0x1A))) != 0x33))
  {
    *((u8 *) (((u8 *) arg1) + 1)) &= 0xFFFE;
    *((f32 *) (((u8 *) arg1) + 0x28)) = 30.0f;
    if (arg1)
    {
    }
  }
  func_8410B578(0.0f);
}

extern void func_8411EFE4(s32);
s32 func_8411E164(s32 arg0);
void func_8411EE74(u8 *arg0);
void func_8411EF08(u8 *arg0);
void func_8410B578(f32 arg0);
void func_8411EF2C(s32 arg0);
s32 func_8411E164(s32 arg0);
void func_8411EE74(u8 *arg0);
void func_8411EF08(u8 *arg0);
void func_8410B578(f32 arg0);
void func_84120E14(s32 arg0) {
    (*(s16 *)((u8 *)(arg0) + (0x7EA))) = 0;
    func_8411EFE4(func_8411E164(arg0));
    func_8411EE74((u8 *) arg0);
    func_8411EF08(func_8411E164(arg0));
    BattleAnim_InitActorFromActionFlags(func_8411E164(arg0));
    func_8410B578(0.0f);
}

void func_84120E7C(u8 *arg0) {
    s32 var_s1;
    u8 *var_s0;
    u8 *var_s2;
    u8 *var_s3;
    u8 *var_s4;
    var_s0 = arg0;
    var_s1 = 0;
    var_s2 = arg0 + 0x2FC;
    var_s3 = arg0 + 0x2F6;
    var_s4 = arg0 + 0x308;
    do {
        *(s16 *)(var_s0 + 0x444) = 0;
        var_s0[0x2F5] = 0x80;
        var_s0[0x2D9] |= 1;
        func_841202D0((f32 *)var_s2, (f32 *)(arg0 + 0x24));
        func_841202F0((s16 *)var_s3, (s16 *)(arg0 + 0x1E));
        func_841202D0((f32 *)var_s4, (f32 *)(arg0 + 0x30));
        var_s1 += 1;
        var_s0 += 0x170;
        var_s2 += 0x170;
        var_s3 += 0x170;
        var_s4 += 0x170;
        *(s16 *)(var_s0 + 0x188) = ((ActivePokemon *)arg0)->displayObject.unk_01E.y;
    } while (var_s1 != 2);
}

/* mkdraft:func_84120F5C begin */
extern Vec3f D_84183C98;
extern Vec3s D_84183CA4;
extern void Vec3f_CalculateDistanceAngles(u8 *, u8 *, f32 *, s16 *, s16 *);
extern void func_800371B4(u8 *, u8 *, f32, s16, s16);
extern void func_8003F2C4(u8 *, u8 *, s16);

// Places each of the two attached objects on the line from arg0->unk_024 to its own
// unk_024, at a fraction of that distance, and steps its unk_020 rotation toward
// arg0->unk_020 by the caller's step minus that object's reduction.

void func_84120F5C(u8 *arg0, s16 step) {
    s32 i;
    f32 distance;
    s16 rotationX;
    s16 rotationY;
    s16 target;
    Vec3f ratio = D_84183C98;
    Vec3s reduction = D_84183CA4;

    target = step;
    for (i = 0; i < 2; i++) {
        func_8003F2C4(*(u8 **)(arg0 + 0x5C0), arg0 + 0x2D8 + i * 368,
                      *(s16 *)(arg0 + 0x40));
        ModelAnim_SetFrame(arg0 + 0x2D8 + i * 368, (s16)(*(s32 *)(arg0 + 0x48) >> 16));
        Vec3f_CalculateDistanceAngles(arg0 + 0x24, arg0 + 0x2FC + i * 368, &distance, &rotationX,
                      &rotationY);
        func_800371B4(arg0 + 0x24, arg0 + 0x2FC + i * 368, distance * ((f32 *)&ratio)[i],
                      rotationX, rotationY);
        BattleAnim_StepToS16((s16 *)(arg0 + 0x2F8 + i * 368), ((ActivePokemon *)arg0)->displayObject.unk_01E.y,
                             target - ((s16 *)&reduction)[i]);
    }
}
/* mkdraft:func_84120F5C end */

void func_841210CC(s32 arg0) {
    Vec3f_SetComponentsDuplicate(arg0 + 0x5E4, 0.0f, 0.0f, 0.0f);
    Vec3f_SetComponentsDuplicate(arg0 + 0x5F0, 0.0f, 0.0f, 0.0f);
    BattleAnim_InitSwayOffset((void *)arg0, D_84183C90, 0x4000);
}

void func_84121130(void *arg0) {
    f32 d = ((ActivePokemon *)arg0)->displayObject.unk_024.y - ((ActivePokemon *)arg0)->unk_650;
    if (((((ActivePokemon *)arg0)->displayObject.unk_024.y - ((ActivePokemon *)arg0)->unk_650)) >= 200.0f) {
        ((ActivePokemon *)arg0)->displayObject.unk_024.y = ((ActivePokemon *)arg0)->unk_650 + 200.0f;
        return;
    }
    func_841204BC(arg0, 0x3FB9999A, 0x3C75C28F, 0x4000, 18.0f);
    if (((((ActivePokemon *)arg0)->displayObject.unk_024.y - ((ActivePokemon *)arg0)->unk_650)) >= 200.0f) {
        ((ActivePokemon *)arg0)->displayObject.unk_024.y = ((ActivePokemon *)arg0)->unk_650 + 200.0f;
    }
}

s32 func_841211CC(void *arg0, s16 arg1, s16 arg2) {
    if ((s32)arg0 != (s32)D_84191208) {
        arg2 = -arg2;
    }
    ((ActivePokemon *)arg0)->unk_604 -= arg1;
    if (arg1 > 0) {
        if ((((ActivePokemon *)arg0)->unk_604 <= arg2) && (((ActivePokemon *)arg0)->unk_604 > arg2 - arg1)) {
            return 1;
        }
    } else {
        if ((((ActivePokemon *)arg0)->unk_604 >= arg2) && (((ActivePokemon *)arg0)->unk_604 < arg2 - arg1)) {
            return 1;
        }
    }
    return 0;
}

void func_84121260(void *arg0) {
    (*(s16 *)((u8 *)(arg0) + (0x5FE))) = 0;
    (*(s16 *)((u8 *)(arg0) + (0x5FC))) = 0;
    (*(s8 *)((u8 *)(arg0) + (0x623))) = 0;
    (*(s8 *)((u8 *)(arg0) + (0x624))) = 0;
    (*(s16 *)((u8 *)(arg0) + (0x604))) = (s16) (*(s16 *)((u8 *)(arg0) + (0x20)));
    BattleAnim_InitSwayOffset(arg0, D_84183C90, 0x4000);
}

extern s32 func_8411E1D4(s32);
void BattleAnim_UpdateStagedTurn(u8 *arg0) {
    f32 remaining;
    f32 fraction;
    s16 step;
    if (((ActivePokemon *)arg0)->unk_623 < 3) {
        ((ActivePokemon *)arg0)->unk_5FE = Math_StepToS32(((ActivePokemon *)arg0)->unk_5FE, 13104, 364, 364);
        if (func_841211CC(arg0, ((ActivePokemon *)arg0)->unk_5FE, (s16)(func_8411E1D4((s32)arg0) * 16384)) != 0) {
            ((ActivePokemon *)arg0)->unk_623 += 1;
        }
    }
    if (((ActivePokemon *)arg0)->unk_623 >= 3 && ((ActivePokemon *)arg0)->unk_624 == 0) {
        remaining = 16384 - ((ActivePokemon *)arg0)->unk_604;
        fraction = (131072.0 - remaining) / 131072.0;
        if (fraction >= 1.0f) fraction -= 1.0f;
        step = (s16)(((ActivePokemon *)arg0)->unk_5FE * fraction * D_84189C68);
        if (step < 3640) step = 3640;
        ((ActivePokemon *)arg0)->unk_624 = func_841211CC(arg0, step, (s16)(func_8411E1D4((s32)arg0) * 16384));
        if (((ActivePokemon *)arg0)->unk_624 != 0) {
            if ((s32)arg0 == (s32)D_84191208) ((ActivePokemon *)arg0)->unk_604 = 16384;
            else ((ActivePokemon *)arg0)->unk_604 = -16384;
        }
    }
    ((ActivePokemon *)arg0)->displayObject.unk_01E.y = ((ActivePokemon *)arg0)->unk_604;
}

#ifndef M2C_FIELD /* sweep: m2c --valid-syntax helpers (mirrors mkdraft.py) */
#define M2C_UNK s32
#define M2C_UNK8 s8
#define M2C_UNK16 s16
#define M2C_UNK32 s32
#define M2C_UNK64 s64
#define M2C_FIELD(expr, type, offset) (*(type)((u8*)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) 0
#define M2C_TRAP_IF(cond) ((void)0)
#define M2C_BREAK() ((void)0)
#define M2C_SYNC() ((void)0)
#define M2C_CARRY 0
#define M2C_STRUCT_COPY(dst, src) ((dst) = (src))
#endif

void func_8412142C(u8 *arg0) {
    f32 *temp_a0;

    M2C_FIELD(arg0, s16 *, 0x5FE) = 0;
    M2C_FIELD(arg0, s16 *, 0x5FC) = 0;
    M2C_FIELD(arg0, s8 *, 0x623) = 0;
    M2C_FIELD(arg0, s8 *, 0x624) = 0;
    M2C_FIELD(arg0, s16 *, 0x604) = (s16) M2C_FIELD(arg0, s16 *, 0x20);
    temp_a0 = arg0 + 0x5E4;
    M2C_FIELD(temp_a0, f32 *, 0x28) = (f32) (M2C_FIELD(arg0, f32 *, 0x34) * D_84189C70);
    Vec3f_SetComponentsDuplicate(temp_a0, 0.0f, 0.0f, 0.0f);
    Vec3f_SetComponentsDuplicate(arg0 + 0x5F0, 0.0f, 0.0f, 0.0f);
    BattleAnim_InitSwayOffset(arg0, 1.0f, 0x4000);
}
/* mkdraft:func_841214C0 begin */
extern s32 func_8411E1D4(s32);
extern void func_841203B4(f32 *, f32, f32);

void func_841214C0(u8 *arg0) {
    f32 remaining;
    f32 fraction;
    s16 step;
    if (((ActivePokemon *)arg0)->unk_623 >= 4) {
        func_841204BC(arg0, 0x3F9EB852, 0x3C1374BC, 0x4000, 18.0f);
        if (((ActivePokemon *)arg0)->unk_650 > ((ActivePokemon *)arg0)->displayObject.unk_024.y) {
            ((ActivePokemon *)arg0)->displayObject.unk_024.y = ((ActivePokemon *)arg0)->unk_650;
        }
    }
    if (((ActivePokemon *)arg0)->unk_623 < 13) {
        if (((ActivePokemon *)arg0)->unk_623 >= 4) {
            func_841203B4((f32 *)(arg0 + 0x34), ((ActivePokemon *)arg0)->unk_60C, 0.2f);
        }
        ((ActivePokemon *)arg0)->unk_5FE = Math_StepToS32(((ActivePokemon *)arg0)->unk_5FE, 0x3A4C, 0x2D8, 0x2D8);
        if (func_841211CC(arg0, -(s16)((ActivePokemon *)arg0)->unk_5FE, (s16)(func_8411E1D4((s32)arg0) << 14)) != 0) {
            ((ActivePokemon *)arg0)->unk_623 += 1;
        }
    }
    if (((ActivePokemon *)arg0)->unk_623 >= 13 && ((ActivePokemon *)arg0)->unk_624 == 0) {
        func_841203B4((f32 *)(arg0 + 0x34), ((ActivePokemon *)arg0)->unk_60C / D_84189C74, 0.2f);
        remaining = 16384 - ((ActivePokemon *)arg0)->unk_604;
        fraction = (131072.0 - remaining) / 131072.0;
        if (fraction >= 1.0f) {
            fraction -= 1.0f;
        }
        step = (s16)(((ActivePokemon *)arg0)->unk_5FE * fraction * D_84189C78);
        if (step < 0x1554) {
            step = 0x1554;
        }
        ((ActivePokemon *)arg0)->unk_624 = func_841211CC(arg0, -step, (s16)(func_8411E1D4((s32)arg0) << 14));
        if (((ActivePokemon *)arg0)->unk_624 != 0) {
            if ((s32)arg0 == (s32)D_84191208) {
                ((ActivePokemon *)arg0)->unk_604 = 0x4000;
            } else {
                ((ActivePokemon *)arg0)->unk_604 = -0x4000;
            }
            ((ActivePokemon *)arg0)->displayObject.unk_030.y = ((ActivePokemon *)arg0)->unk_60C / D_84189C80;
        }
    }
    ((ActivePokemon *)arg0)->displayObject.unk_01E.y = ((ActivePokemon *)arg0)->unk_604;
}
/* mkdraft:func_841214C0 end */

void func_84121708(u8 *arg0) {
    ((ActivePokemon *)arg0)->unk_5FE = 0;
    ((ActivePokemon *)arg0)->unk_5FC = 0;
    *(u8 *)(arg0 + 0x623) = 0;
    *(u8 *)(arg0 + 0x624) = 0;
    ((ActivePokemon *)arg0)->unk_604 = ((ActivePokemon *)arg0)->displayObject.unk_01E.y;
}

s32 func_841211CC(void *, s16, s16);
void func_84121724(void *arg0) {
    extern s32 func_8411E1D4(s32);
    if ((*(s8 *)((u8 *)(arg0) + (0x623))) == 0) {
        (*(s16 *)((u8 *)(arg0) + (0x5FE))) = Math_StepToS32((s32) (*(s16 *)((u8 *)(arg0) + (0x5FE))), 0x2C14, 0xB6, 0xB6);
        if (func_841211CC(arg0, (*(s16 *)((u8 *)(arg0) + (0x5FE))), (s16) (func_8411E1D4((s32) arg0) * -0x4000)) != 0) {
            (*(s8 *)((u8 *)(arg0) + (0x623))) = (s8) ((*(s8 *)((u8 *)(arg0) + (0x623))) + 1);
        }
    }
    if ((*(s8 *)((u8 *)(arg0) + (0x623))) == 1) {
        (*(s16 *)((u8 *)(arg0) + (0x604))) = (s16) (func_8411E1D4((s32) arg0) * -0x4000);
    }
    (*(s16 *)((u8 *)(arg0) + (0x20))) = (s16) (*(s16 *)((u8 *)(arg0) + (0x604)));
}

void func_841217C8(u8 *arg0) {
    ((ActivePokemon *)arg0)->unk_5FE = 0;
    ((ActivePokemon *)arg0)->unk_5FC = 0;
    *(u8 *)(arg0 + 0x623) = 0;
    *(u8 *)(arg0 + 0x624) = 0;
    ((ActivePokemon *)arg0)->unk_604 = ((ActivePokemon *)arg0)->displayObject.unk_01E.y;
}

void func_841217E4(u8 *arg0) {
    extern s32 func_8411E1D4(s32);
    if (((ActivePokemon *)arg0)->unk_623 < 3) {
        ((ActivePokemon *)arg0)->unk_5FE = Math_StepToS32(((ActivePokemon *)arg0)->unk_5FE, 0x3FFC, 0x16C, 0x16C);
        if (func_841211CC(arg0, ((ActivePokemon *)arg0)->unk_5FE, (s16)(func_8411E1D4((s32)arg0) << 14)) != 0) {
            ((ActivePokemon *)arg0)->unk_623 = ((ActivePokemon *)arg0)->unk_623 + 1;
        }
    }
    if (((ActivePokemon *)arg0)->unk_623 >= 3) {
        func_841211CC(arg0, ((ActivePokemon *)arg0)->unk_5FE, (s16)(func_8411E1D4((s32)arg0) << 14));
        ((ActivePokemon *)arg0)->displayObject.unk_024.y = (f32)Math_StepToS32((s32)((ActivePokemon *)arg0)->displayObject.unk_024.y, (s32)((f64)(-func_8411E1B4(arg0)) * 3.5), 5, 5);
    }
    ((ActivePokemon *)arg0)->displayObject.unk_01E.y = ((ActivePokemon *)arg0)->unk_604;
}

void func_841218EC(u8 *arg0) {
    ((ActivePokemon *)arg0)->unk_5FE = 0;
    ((ActivePokemon *)arg0)->unk_5FC = 0;
    arg0[0x623] = 0;
    arg0[0x624] = 0;
    ((ActivePokemon *)arg0)->unk_60C = 0.0f;
    func_84120E7C(arg0);
}

extern Vec3f D_84183CAC;
extern Vec3f D_84183D3C;

extern void func_8411EFE4(s32);
extern void func_841203B4(f32 *arg0, f32 arg1, f32 arg2);
void BattleAnim_UpdateWideOscillation(u8 *arg0) {
    f32 distance;
    Vec3f offset = D_84183CAC;
    switch (((ActivePokemon *)arg0)->unk_624) {
    case 0:
        func_841203B4((f32 *)(arg0 + 1548), 50.0f, 0.1f);
        ((ActivePokemon *)arg0)->unk_5FE += 3640;
        distance = ((ActivePokemon *)arg0)->unk_60C * D_80087E50[(u16)((ActivePokemon *)arg0)->unk_5FE >> 4];
        BattleAnim_Vec3fSetPolarXZ((f32 *)&offset, distance, ((ActivePokemon *)arg0)->displayObject.unk_01E.y);
        func_8411EFE4((s32)arg0);
        Vec3f_AddInPlace((f32 *)(arg0 + 36), (f32 *)&offset);
        if (((ActivePokemon *)arg0)->unk_60C > 49.0f) ((ActivePokemon *)arg0)->unk_624 = 1;
        func_84120F5C(arg0, 0);
        break;
    case 1:
        func_841203B4((f32 *)(arg0 + 1548), 0.0f, 0.1f);
        ((ActivePokemon *)arg0)->unk_5FE += 3640;
        distance = ((ActivePokemon *)arg0)->unk_60C * D_80087E50[(u16)((ActivePokemon *)arg0)->unk_5FE >> 4];
        BattleAnim_Vec3fSetPolarXZ((f32 *)&offset, distance, ((ActivePokemon *)arg0)->displayObject.unk_01E.y);
        func_8411EFE4((s32)arg0);
        Vec3f_AddInPlace((f32 *)(arg0 + 36), (f32 *)&offset);
        if (((ActivePokemon *)arg0)->unk_60C <= 0.5f) func_8411EFE4((s32)arg0);
        func_84120F5C(arg0, 0);
        break;
    }

}

extern void Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);

void func_84121AB8(void *arg0) {
    Vec3f_SetComponentsDuplicate((f32 *)((u8 *)(*(void **)D_841911E0) + 0xC0), 0.0f, 1.0f, 0.0f);
    (*(s16 *)((u8 *)(arg0) + (0x5FE))) = 0;
    (*(s16 *)((u8 *)(arg0) + (0x600))) = 0;
    (*(s16 *)((u8 *)(arg0) + (0x5FC))) = 0;
    (*(u8 *)((u8 *)(arg0) + (0x623))) = 0;
    (*(f32 *)((u8 *)(arg0) + (0x60C))) = 0.0f;
}

/* mkdraft:func_84121B18 begin */

extern f32 sqrtf(f32);
#define COSS(x) D_80088E50[(u16)(x) >> 4]
#define SINS(x) D_80087E50[(u16)(x) >> 4]

// Rotates the camera up axis at 0xC0 by the facing angle at 0x600 about the axis
// perpendicular to the eye(0xA8)->look-at(0xB4) view direction (func_84105A54 takes the
// view yaw from the same 0xB4 - 0xA8 difference).

void func_84121B18(u8 *arg0) {
    f32 dx;
    f32 dy;
    f32 dz;
    f32 distance;
    f32 dirX;
    f32 dirY;
    f32 dirZ;
    f32 oneMinusCos;

    BattleAnim_StepToS16((s16 *)(arg0 + 0x5FC), 0x5B0, 0x3C);
    BattleAnim_StepToS16((s16 *)(arg0 + 0x600), -0x8000, ((ActivePokemon *)arg0)->unk_5FC);

    dx = ((BattleCameraController *)D_841911E0)->camera->unk_60.at.x - ((BattleCameraController *)D_841911E0)->camera->unk_60.eye.x;
    dy = ((BattleCameraController *)D_841911E0)->camera->unk_60.at.y - ((BattleCameraController *)D_841911E0)->camera->unk_60.eye.y;
    dz = ((BattleCameraController *)D_841911E0)->camera->unk_60.at.z - ((BattleCameraController *)D_841911E0)->camera->unk_60.eye.z;

    distance = sqrtf(dx * dx + dy * dy + dz * dz);

    dirX = dx / distance;
    dirY = dy / distance;
    dirZ = dz / distance;

    oneMinusCos = 1.0 - COSS(*(u16 *)(arg0 + 0x600));

    ((BattleCameraController *)D_841911E0)->camera->unk_60.up.x = (oneMinusCos * dirX * dirY) - (SINS(*(u16 *)(arg0 + 0x600)) * dirZ);
    ((BattleCameraController *)D_841911E0)->camera->unk_60.up.y = COSS(*(u16 *)(arg0 + 0x600)) + ((oneMinusCos * dirY) * dirY);
    ((BattleCameraController *)D_841911E0)->camera->unk_60.up.z = (SINS(*(u16 *)(arg0 + 0x600)) * dirX) + ((oneMinusCos * dirY) * dirZ);
    if (((ActivePokemon *)arg0)->displayObject.unk_024.y < 0.0f) {
        ((ActivePokemon *)arg0)->displayObject.unk_024.y = 0.0f;
    }
}
/* mkdraft:func_84121B18 end */

extern ActorOscillationStep D_84183CB8;
extern void Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);

void func_84121CAC(u8 *arg0) {
    s32 i;
    ActorOscillationStep angles = D_84183CB8;
    for (i = 0; i < 2; i++) {
        u8 *node = arg0 + i * 0x170;
        *(s16 *)(node + 0x444) = 0;
        *(s16 *)(node + 0x442) = ((s16 *)(&angles))[i];
        node[0x2F5] = 0;
        node[0x2D9] |= 1;
        func_841202D0((f32 *)(arg0 + 0x2FC + i * 0x170), (f32 *)(arg0 + 0x24));
        func_841202F0((s16 *)(arg0 + 0x2F6 + i * 0x170), (s16 *)(arg0 + 0x1E));
        Vec3f_SetComponentsDuplicate((f32 *)(arg0 + 0x308 + i * 0x170), 1.0f, 1.0f, 1.0f);
        ModelAnim_SetFrame((u8 *)(arg0 + 0x2D8 + i * 0x170), (s16)((*(s32 *)(arg0 + 0x48)) >> 16));
        func_8003F2C4(((ActivePokemon *)arg0)->unk_5C0, (s32)(arg0 + 0x2D8 + i * 0x170), *(s16 *)(arg0 + 0x40));
    }
}

void func_84121DE8(u8 *arg0) {
    typedef struct {
        f32 v[4];
    } BA_Vec4_L;

    s32 i;
    f32 tmp;
    Vec3f sp5C;
    f32 sp4C[4];

    *(Vec3f *)&sp5C = *(Vec3f *)D_84183CC0;
    *(BA_Vec4_L *)sp4C = *(BA_Vec4_L *)D_84183CCC;
    for (i = 0; i < 2; i++) {
        *(u8 *)(arg0 + i * 0x170 + 0x2F5) = Math_StepToS32(*(u8 *)(arg0 + i * 0x170 + 0x2F5), 0x80, 0xF, 0xF);
        *(s16 *)(arg0 + i * 0x170 + 0x444) = Math_StepToS32(*(s16 *)(arg0 + i * 0x170 + 0x444), 0x222, 0x64, 0x64);
        *(s16 *)(arg0 + i * 0x170 + 0x442) += *(s16 *)(arg0 + i * 0x170 + 0x444);
        tmp = (D_80087E50[(u16)*(s16 *)(arg0 + i * 0x170 + 0x442) >> 4] * ((ActivePokemon *)arg0)->unk_64C / 4) * sp4C[i];
        BattleAnim_Vec3fSetPolarXZ(&sp5C, tmp, ((ActivePokemon *)arg0)->displayObject.unk_01E.y);
        *(f32 *)(arg0 + i * 0x170 + 0x2FC) = ((ActivePokemon *)arg0)->displayObject.unk_024.x + sp5C.x;
        *(f32 *)(arg0 + i * 0x170 + 0x300) = ((ActivePokemon *)arg0)->displayObject.unk_024.y + sp5C.y;
        *(f32 *)(arg0 + i * 0x170 + 0x304) = ((ActivePokemon *)arg0)->displayObject.unk_024.z + sp5C.z;
        ModelAnim_SetFrame(arg0 + i * 0x170 + 0x2D8, *(s32 *)(arg0 + 0x48) >> 0x10);
        func_8003F2C4(*(void **)(arg0 + 0x5C0), arg0 + i * 0x170 + 0x2D8, *(s16 *)(arg0 + 0x40));
    }

    if (*(s16 *)(arg0 + 0x442) >= 0 && *(s16 *)(arg0 + 0x442) < 0x4000) {
        ((ActivePokemon *)arg0)->displayObject.materialAlpha = ((D_80088E50[(u16)*(s16 *)(arg0 + 0x442) >> 4] * D_84189C84 + 1.0f) * 255.0f);
    } else if (*(s16 *)(arg0 + 0x442) >= 0x4000 && *(s16 *)(arg0 + 0x442) < 0x8000) {
        ((ActivePokemon *)arg0)->displayObject.materialAlpha = ((D_80088E50[(u16)(*(s16 *)(arg0 + 0x442) + 0x8000) >> 4] * D_84189C88 + 1.0f) * 255.0f);
    } else if (*(s16 *)(arg0 + 0x442) >= -0x8000 && *(s16 *)(arg0 + 0x442) < -0x4000) {
        ((ActivePokemon *)arg0)->displayObject.materialAlpha = ((D_80087E50[(u16)*(s16 *)(arg0 + 0x442) >> 4] * D_84189C8C + 1.0f) * 255.0f);
    } else if (*(s16 *)(arg0 + 0x442) >= -0x4000 && *(s16 *)(arg0 + 0x442) < 0) {
        ((ActivePokemon *)arg0)->displayObject.materialAlpha = ((D_80087E50[(u16)*(s16 *)(arg0 + 0x442) >> 4] * D_84189C90 + 1.0f) * 255.0f);
    }
    if (((ActivePokemon *)arg0)->displayObject.materialAlpha < 0x81) {
        ((ActivePokemon *)arg0)->displayObject.materialAlpha = 0x80;
    }
}
// Three-angle rotation table copied from the fragment data blob; the retail
// function copies all six bytes to a stack local before the record loop.
extern AfterimageRotation D_84183CDC;

void func_8412230C(u8 *arg0) {
    s32 i;
    AfterimageRotation rotations = D_84183CDC;
    for (i = 0; i < 2; i++) {
        *(s16 *)(arg0 + i * 0x170 + 0x444) = 0;
        *(s16 *)(arg0 + i * 0x170 + 0x442) = rotations.v[i];
        *(u8 *)(arg0 + i * 0x170 + 0x2F5) = 0;
        *(u8 *)(arg0 + i * 0x170 + 0x2D9) |= 1;
        func_841202D0((f32 *)(arg0 + i * 0x170 + 0x2FC), (f32 *)(arg0 + 0x24));
        func_841202F0((s16 *)(arg0 + i * 0x170 + 0x2F6), (s16 *)(arg0 + 0x1E));
        Vec3f_SetComponentsDuplicate((f32 *)(arg0 + i * 0x170 + 0x308), 1.0f, 1.0f, 1.0f);
        ModelAnim_SetFrame((f32 *)(arg0 + i * 0x170 + 0x2D8), *(s32 *)(arg0 + 0x48) >> 16);
        func_8003F2C4(*(u8 **)(arg0 + 0x5C0), (f32 *)(arg0 + i * 0x170 + 0x2D8), *(s16 *)(arg0 + 0x40));
    }
}

void func_84122448(u8 *arg0) {
    s32 i;
    f32 tmp;
    Vec3f sp64;
    f32 sp54[4];
    s16 angle;
    s16 fangle;

    *(Vec3f *)&sp64 = *(Vec3f *)D_84183CE4;
    *(BA_Vec4 *)sp54 = *(BA_Vec4 *)D_84183CF0;
    for (i = 0; i < 2; i++) {
        *(u8 *)(arg0 + i * 0x170 + 0x2F5) = Math_StepToS32(*(u8 *)(arg0 + i * 0x170 + 0x2F5), 0x80, 0xF, 0xF);
        *(s16 *)(arg0 + i * 0x170 + 0x444) = Math_StepToS32(*(s16 *)(arg0 + i * 0x170 + 0x444), 0x222, 0x64, 0x64);
        *(s16 *)(arg0 + i * 0x170 + 0x442) = *(s16 *)(arg0 + i * 0x170 + 0x444) + *(s16 *)(arg0 + i * 0x170 + 0x442);
        angle = *(s16 *)(arg0 + i * 0x170 + 0x442);
        if (angle >= DEG_TO_BINANG(90)) {
            *(s16 *)(arg0 + i * 0x170 + 0x442) = 0x3F46;
            angle = *(s16 *)(arg0 + i * 0x170 + 0x442);
        }
        tmp = (D_80087E50[(u16)angle >> 4] * ((ActivePokemon *)arg0)->unk_64C / 4) * sp54[i];
        BattleAnim_Vec3fSetPolarXZ(&sp64, tmp, ((ActivePokemon *)arg0)->displayObject.unk_01E.y);
        *(f32 *)(arg0 + i * 0x170 + 0x2FC) = ((ActivePokemon *)arg0)->displayObject.unk_024.x + sp64.x;
        *(f32 *)(arg0 + i * 0x170 + 0x300) = ((ActivePokemon *)arg0)->displayObject.unk_024.y + sp64.y;
        *(f32 *)(arg0 + i * 0x170 + 0x304) = ((ActivePokemon *)arg0)->displayObject.unk_024.z + sp64.z;
        ModelAnim_SetFrame(arg0 + i * 0x170 + 0x2D8, *(s32 *)(arg0 + 0x48) >> 0x10);
        func_8003F2C4(*(void **)(arg0 + 0x5C0), arg0 + i * 0x170 + 0x2D8, *(s16 *)(arg0 + 0x40));
    }

    fangle = *(s16 *)(arg0 + 0x442);
    if (fangle >= 0 && fangle < DEG_TO_BINANG(90)) {
        ((ActivePokemon *)arg0)->displayObject.materialAlpha = ((D_80088E50[(u16)fangle >> 4] * D_84189C94 + 1.0f) * 255.0f);
    } else if (fangle >= DEG_TO_BINANG(90) && fangle < DEG_TO_BINANG(180)) {
        ((ActivePokemon *)arg0)->displayObject.materialAlpha = ((D_80088E50[(u16)(fangle + DEG_TO_BINANG(180)) >> 4] * D_84189C98 + 1.0f) * 255.0f);
    } else if (fangle >= -DEG_TO_BINANG(180) && fangle < -DEG_TO_BINANG(90)) {
        ((ActivePokemon *)arg0)->displayObject.materialAlpha = ((D_80087E50[(u16)fangle >> 4] * D_84189C9C + 1.0f) * 255.0f);
    } else if (fangle >= -DEG_TO_BINANG(90) && fangle < 0) {
        ((ActivePokemon *)arg0)->displayObject.materialAlpha = ((D_80087E50[(u16)fangle >> 4] * D_84189CA0 + 1.0f) * 255.0f);
    }
    if (((ActivePokemon *)arg0)->displayObject.materialAlpha < 0x81) {
        ((ActivePokemon *)arg0)->displayObject.materialAlpha = 0x80;
    }
}

void func_84122990(u8 *arg0) {}

void func_84122998(void *arg0) {
    f32 rate;
    f32 result;
    if (D_84189CA8 == ((ActivePokemon *)arg0)->displayObject.unk_030.y) {
        return;
    }
    rate = D_84189CB0;
    result = Math_StepToF(((ActivePokemon *)arg0)->displayObject.unk_030.x, D_84189CB4, rate, rate);
    ((ActivePokemon *)arg0)->displayObject.unk_030.x = result;
    ((ActivePokemon *)arg0)->displayObject.unk_030.y = result;
    ((ActivePokemon *)arg0)->displayObject.unk_030.z = result;
}

void func_84122A04(u8 *arg0) {
    arg0[0x623] = 0;
}

void BattleAnim_UpdateTerrainPose(u8 *arg0) {
    f32 slope;
    ((ActivePokemon *)arg0)->displayObject.unk_024.y = ((ActivePokemon *)arg0)->unk_650 + BattleAnim_SampleTerrainHeightAndSlope(((ActivePokemon *)arg0)->displayObject.unk_024.x, ((ActivePokemon *)arg0)->displayObject.unk_024.z, &slope);
    ((ActivePokemon *)arg0)->displayObject.unk_01E.x = (s16)slope * 182;
}

void func_84122A78(void *arg0) {
    (((ActivePokemon *)arg0)->unk_5FC) = 0x16C;
    (((ActivePokemon *)arg0)->unk_5FE) = 0;
    (((ActivePokemon *)arg0)->unk_600) = 0;
    (((ActivePokemon *)arg0)->unk_60C) = D_84189CB8;
    (((ActivePokemon *)arg0)->unk_5F0.x) = ((ActivePokemon *)arg0)->displayObject.unk_030.x;
    (((ActivePokemon *)arg0)->unk_5E4.x) = ((ActivePokemon *)arg0)->displayObject.unk_030.x;
    (((ActivePokemon *)arg0)->unk_5F0.y) = ((ActivePokemon *)arg0)->displayObject.unk_030.y;
    (((ActivePokemon *)arg0)->unk_5F0.z) = ((ActivePokemon *)arg0)->displayObject.unk_030.z;
    (*(u8 *)((u8 *)arg0 + 0x624)) = 0;
}

/* mkdraft:func_84122AB8 begin */

void func_84122AB8(u8 *arg0) {
    f32 distance;
    f32 base;
    f32 limit;
    switch (((ActivePokemon *)arg0)->unk_624) {
    case 0:
        if ((((ActivePokemon *)arg0)->unk_5FC >= 0) && (((ActivePokemon *)arg0)->unk_5FC < 0x8001)) {
            ((ActivePokemon *)arg0)->unk_5FC += 0x2D;
        }
        ((ActivePokemon *)arg0)->unk_600 = D_80087E50[(u16)(((ActivePokemon *)arg0)->unk_5FC) >> 4] * 182.0f * 15.0f;
        if ((((ActivePokemon *)arg0)->unk_5FE >= 0) && (((ActivePokemon *)arg0)->unk_5FE < 0x4001)) {
            ((ActivePokemon *)arg0)->unk_5FE += ((ActivePokemon *)arg0)->unk_600;
        }
        base = ((ActivePokemon *)arg0)->unk_5E4.x;
        ((ActivePokemon *)arg0)->displayObject.unk_030.x = base - (((ActivePokemon *)arg0)->unk_60C * D_80087E50[(u16)(((ActivePokemon *)arg0)->unk_5FE) >> 4]);
        ((ActivePokemon *)arg0)->displayObject.unk_030.y = (((ActivePokemon *)arg0)->unk_60C * D_80087E50[(u16)(((ActivePokemon *)arg0)->unk_5FE) >> 4]) + base;
        ((ActivePokemon *)arg0)->displayObject.unk_030.z = base - (((ActivePokemon *)arg0)->unk_60C * D_80087E50[(u16)(((ActivePokemon *)arg0)->unk_5FE) >> 4]);
        if (((ActivePokemon *)arg0)->unk_5FE >= 0x4000) if (((ActivePokemon *)arg0)->unk_5FE >= 0x4000) {
            ((ActivePokemon *)arg0)->unk_600 = 0x1554;
            *(u8 *)(arg0 + 0x624) = 1;
        }
        return;
    case 1:
        limit = D_84189CBC;
        ((ActivePokemon *)arg0)->unk_5FE += ((ActivePokemon *)arg0)->unk_600;
        distance = ((ActivePokemon *)arg0)->unk_60C * D_80087E50[(u16)(((ActivePokemon *)arg0)->unk_5FE) >> 4];
        if (distance <= limit) {
            ((ActivePokemon *)arg0)->unk_600 += 0x444;
            ((ActivePokemon *)arg0)->unk_60C *= D_84189CC0;
        }
        base = ((ActivePokemon *)arg0)->unk_5E4.x;
        ((ActivePokemon *)arg0)->displayObject.unk_030.x = base - (((ActivePokemon *)arg0)->unk_60C * D_80087E50[(u16)(((ActivePokemon *)arg0)->unk_5FE) >> 4]);
        ((ActivePokemon *)arg0)->displayObject.unk_030.y = (((ActivePokemon *)arg0)->unk_60C * D_80087E50[(u16)(((ActivePokemon *)arg0)->unk_5FE) >> 4]) + base;
        ((ActivePokemon *)arg0)->displayObject.unk_030.z = base - (((ActivePokemon *)arg0)->unk_60C * D_80087E50[(u16)(((ActivePokemon *)arg0)->unk_5FE) >> 4]);
        if (((ActivePokemon *)arg0)->unk_60C <= limit) {
            ((ActivePokemon *)arg0)->displayObject.unk_030.x = base;
            ((ActivePokemon *)arg0)->displayObject.unk_030.y = base;
            ((ActivePokemon *)arg0)->displayObject.unk_030.z = base;
        }
        break;
    }
}
/* mkdraft:func_84122AB8 end */

void func_84122C94(void *arg0) {
    f32 temp_fv0;

    (*(s16 *)((u8 *)(arg0) + (0x5FE))) = 0;
    (*(s16 *)((u8 *)(arg0) + (0x600))) = 0xAAA;
    temp_fv0 = (*(f32 *)((u8 *)(arg0) + (0x30)));
    (*(f32 *)((u8 *)(arg0) + (0x60C))) = (f32) D_84189CC4;
    (*(f32 *)((u8 *)(arg0) + (0x5F0))) = temp_fv0;
    (*(f32 *)((u8 *)(arg0) + (0x5E4))) = temp_fv0;
    (*(f32 *)((u8 *)(arg0) + (0x5F4))) = (f32) (*(f32 *)((u8 *)(arg0) + (0x34)));
    (*(f32 *)((u8 *)(arg0) + (0x5F8))) = (f32) (*(f32 *)((u8 *)(arg0) + (0x38)));
}

void func_84122CCC(void *arg0)
{
  f32 *sample;
  f32 base;
  f32 amplitude;
  s16 velocity;
  velocity = *((s16 *) (((u8 *) arg0) + 0x600));
  do { *((s16 *) (((u8 *) arg0) + 0x5FE)) += velocity; *((s16 *) (((u8 *) arg0) + 0x600)) = velocity + 0x4FA; sample = &D_80087E50[((u16) (*((s16 *) (((u8 *) arg0) + 0x5FE)))) >> 4]; *((f32 *) (((u8 *) arg0) + 0x60C)) *= D_84189CC8; amplitude = *((f32 *) (((u8 *) arg0) + 0x60C)); base = *((f32 *) (((u8 *) arg0) + 0x5E4)); *((f32 *) (((u8 *) arg0) + 0x30)) = base - ((*sample) * amplitude); *((f32 *) (((u8 *) arg0) + 0x34)) = ((*sample) * amplitude) + base; } while (0);
  *((f32 *) (((u8 *) arg0) + 0x38)) = base - ((*sample) * amplitude);
  if (amplitude <= D_84189CCC)
  {
    *((f32 *) (((u8 *) arg0) + 0x30)) = base;
    *((f32 *) (((u8 *) arg0) + 0x34)) = base;
    *((f32 *) (((u8 *) arg0) + 0x38)) = base;
  }
}

void func_84122D74(s32 arg0) {
    Vec3f_SetComponentsDuplicate(arg0 + 0x5E4, 0.0f, 0.0f, 0.0f);
    Vec3f_SetComponentsDuplicate(arg0 + 0x5F0, 0.0f, 0.0f, 0.0f);
    BattleAnim_InitSwayOffset((void *)arg0, D_84183C90, 0x4000);
}

void func_84122DD8(void *arg0) {
    if (((ActivePokemon *)arg0)->displayObject.unk_024.y - ((ActivePokemon *)arg0)->unk_650 >= 90.0f) {
        ((ActivePokemon *)arg0)->displayObject.unk_024.y = ((ActivePokemon *)arg0)->unk_650 + 90.0f;
        return;
    }
    func_841204BC(arg0, 0x40000000, 0x3B03126F, 0x4000, 18.0f);
    if (((ActivePokemon *)arg0)->displayObject.unk_024.y - ((ActivePokemon *)arg0)->unk_650 >= 90.0f) {
        ((ActivePokemon *)arg0)->displayObject.unk_024.y = ((ActivePokemon *)arg0)->unk_650 + 90.0f;
    }
}

void GalleryCamera_RotateVecByMatrix(S1_Vec3f* arg0, MtxF* arg1) {
    f32 x = (arg1->mf[0][0] * arg0->x) + (arg1->mf[0][1] * arg0->y) + (arg1->mf[0][2] * arg0->z);
    f32 y = (arg1->mf[1][0] * arg0->x) + (arg1->mf[1][1] * arg0->y) + (arg1->mf[1][2] * arg0->z);
    f32 z = (arg1->mf[2][0] * arg0->x) + (arg1->mf[2][1] * arg0->y) + (arg1->mf[2][2] * arg0->z);

    arg0->x = x;
    arg0->y = y;
    arg0->z = z;
}

extern S1_Vec3f D_84183D00;
extern S1_Vec3f D_84183D14;
extern Vec3s D_84183D0C;
extern Vec3s D_84183D20;
extern s32 func_8411E1D4(s32);
extern void Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);
void BattleAnim_InitSignedRotatedMotion(u8 *arg0) {
    MtxF matrix;
    S1_Vec3f translation = D_84183D00;
    Vec3s rotation = D_84183D0C;
    S1_Vec3f position;
    D_84193F90 = D_84189CD0;
    D_84193F94 = 29.5f;
    D_84193F98 = D_84189CD4;
    D_84193F9C = 0.75f;
    rotation.y = ((ActivePokemon *)arg0)->displayObject.unk_01E.y;
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = (f32)func_8411E1D4((s32)arg0) * D_84193F94;
    Vec3f_SetComponentsDuplicate((f32 *)(arg0 + 1508), 0.0f, 0.0f, 0.0f);
    Vec3f_SetComponentsDuplicate((f32 *)(arg0 + 1520), 0.0f, 0.0f, 0.0f);
    MtxF_SetRotationTranslationF(&matrix, &translation, &rotation);
    GalleryCamera_RotateVecByMatrix(&position, &matrix);
    ((ActivePokemon *)arg0)->unk_5E4.x = -position.x;
    ((ActivePokemon *)arg0)->unk_5E4.y = -position.y;
    ((ActivePokemon *)arg0)->unk_5E4.z = -position.z;
}

void func_84123034(u8 *arg0) {
    ((ActivePokemon *)arg0)->unk_5F0.x *= D_84193F90;
    ((ActivePokemon *)arg0)->unk_5F0.z *= D_84193F90;
    ((ActivePokemon *)arg0)->unk_5E4.x *= D_84193F9C;
    ((ActivePokemon *)arg0)->unk_5E4.y *= D_84193F9C;
    ((ActivePokemon *)arg0)->unk_5E4.z *= D_84193F9C;
    ((ActivePokemon *)arg0)->unk_5F0.x += ((ActivePokemon *)arg0)->unk_5E4.x;
    ((ActivePokemon *)arg0)->unk_5F0.y += ((ActivePokemon *)arg0)->unk_5E4.y;
    ((ActivePokemon *)arg0)->unk_5F0.z += ((ActivePokemon *)arg0)->unk_5E4.z;
    ((ActivePokemon *)arg0)->unk_5F0.x *= D_84193F98;
    ((ActivePokemon *)arg0)->unk_5F0.y *= D_84193F98;
    ((ActivePokemon *)arg0)->unk_5F0.z *= D_84193F98;
    ((ActivePokemon *)arg0)->unk_5F0.x *= D_84193F9C;
    ((ActivePokemon *)arg0)->unk_5F0.y *= D_84193F9C;
    ((ActivePokemon *)arg0)->unk_5F0.z *= D_84193F9C;
    ((ActivePokemon *)arg0)->displayObject.unk_024.x += ((ActivePokemon *)arg0)->unk_5F0.x;
    ((ActivePokemon *)arg0)->displayObject.unk_024.z += ((ActivePokemon *)arg0)->unk_5F0.z;
}

void BattleAnim_InitRotatedMotion(u8 *arg0) {
    MtxF matrix;
    S1_Vec3f translation = D_84183D14;
    Vec3s rotation = D_84183D20;
    S1_Vec3f position;
    D_84193F90 = 0.5f;
    D_84193F94 = 50.0f;
    D_84193F98 = D_84189CD8;
    D_84193F9C = D_84189CDC;
    rotation.y = ((ActivePokemon *)arg0)->displayObject.unk_01E.y;
    position.z = -D_84193F94;
    position.x = 0.0f;
    position.y = 0.0f;
    Vec3f_SetComponentsDuplicate((f32 *)(arg0 + 1508), 0.0f, 0.0f, 0.0f);
    Vec3f_SetComponentsDuplicate((f32 *)(arg0 + 1520), 0.0f, 0.0f, 0.0f);
    MtxF_SetRotationTranslationF(&matrix, &translation, &rotation);
    GalleryCamera_RotateVecByMatrix(&position, &matrix);
    ((ActivePokemon *)arg0)->unk_5E4.x = -position.x;
    ((ActivePokemon *)arg0)->unk_5E4.y = -position.y;
    ((ActivePokemon *)arg0)->unk_5E4.z = -position.z;
    *(u8 *)(arg0 + 1571) = 0;
}

void BattleAnim_UpdateRotatedMotion(u8 *arg0) {
    f32 step;
    f32 result;
    ((ActivePokemon *)arg0)->unk_5F0.x *= D_84193F90;
    ((ActivePokemon *)arg0)->unk_5F0.y *= D_84193F90;
    ((ActivePokemon *)arg0)->unk_5F0.z *= D_84193F90;
    ((ActivePokemon *)arg0)->unk_5E4.x *= D_84193F9C;
    ((ActivePokemon *)arg0)->unk_5E4.y *= D_84193F9C;
    ((ActivePokemon *)arg0)->unk_5E4.z *= D_84193F9C;
    ((ActivePokemon *)arg0)->unk_5F0.x += ((ActivePokemon *)arg0)->unk_5E4.x;
    ((ActivePokemon *)arg0)->unk_5F0.y += ((ActivePokemon *)arg0)->unk_5E4.y;
    ((ActivePokemon *)arg0)->unk_5F0.z += ((ActivePokemon *)arg0)->unk_5E4.z;
    ((ActivePokemon *)arg0)->unk_5F0.x *= D_84193F98;
    ((ActivePokemon *)arg0)->unk_5F0.y *= D_84193F98;
    ((ActivePokemon *)arg0)->unk_5F0.z *= D_84193F98;
    ((ActivePokemon *)arg0)->unk_5F0.x *= D_84193F9C;
    ((ActivePokemon *)arg0)->unk_5F0.y *= D_84193F9C;
    ((ActivePokemon *)arg0)->unk_5F0.z *= D_84193F9C;
    (((ActivePokemon *)arg0)->unk_623)++;
    ((ActivePokemon *)arg0)->displayObject.unk_024.x += ((ActivePokemon *)arg0)->unk_5F0.x;
    ((ActivePokemon *)arg0)->displayObject.unk_024.z += ((ActivePokemon *)arg0)->unk_5F0.z;
    ((ActivePokemon *)arg0)->unk_5E4.y = -3.0f;
    if (((ActivePokemon *)arg0)->unk_623 >= 5) {
        step = D_84189CE0;
        result = Math_StepToF(((ActivePokemon *)arg0)->displayObject.unk_030.x, D_84189CE4, step, step);
        step = D_84189CE8;
        ((ActivePokemon *)arg0)->displayObject.unk_030.x = result;
        result = Math_StepToF(((ActivePokemon *)arg0)->displayObject.unk_030.y, D_84189CEC, step, step);
        step = D_84189CF0;
        ((ActivePokemon *)arg0)->displayObject.unk_030.y = result;
        result = Math_StepToF(((ActivePokemon *)arg0)->displayObject.unk_030.z, D_84189CF4, step, step);
        ((ActivePokemon *)arg0)->displayObject.unk_030.z = result;
    }
}

extern S1_Vec3f D_84183D28;
extern Vec3s D_84183D34;
extern void Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);
extern s32 func_8411E1D4(s32);
void BattleAnim_InitAuxiliaryGravityMotion(u8 *arg0) {
    MtxF matrix;
    S1_Vec3f translation = D_84183D28;
    Vec3s rotation = D_84183D34;
    S1_Vec3f position;
    D_84193F90 = 0.5f;
    D_84193F94 = D_84189CF8;
    D_84193F98 = D_84189CFC;
    D_84193F9C = D_84189D00;
    rotation.y *= func_8411E1D4((s32)arg0);
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = D_84193F94;
    Vec3f_SetComponentsDuplicate((f32 *)(arg0 + 1508), 0.0f, 0.0f, 0.0f);
    Vec3f_SetComponentsDuplicate((f32 *)(arg0 + 1520), 0.0f, 0.0f, 0.0f);
    Vec3s_SetComponents((s16 *)(arg0 + 1694), 0, (s16)(func_8411E1D4((s32)arg0) * 16384), 0);
    if ((s32)arg0 == (s32)D_84191208) {
        Vec3f_SetComponentsDuplicate((f32 *)(arg0 + 1700), (f32)func_8411E1D4((s32)arg0) * D_84189D04, 20.0f, 0.0f);
    } else {
        Vec3f_SetComponentsDuplicate((f32 *)(arg0 + 1700), (f32)func_8411E1D4((s32)arg0) * D_84189D08, 20.0f, 0.0f);
    }
    ModelAnim_SetFrame(arg0 + 1664, 0);
    MtxF_SetRotationTranslationF(&matrix, &translation, &rotation);
    GalleryCamera_RotateVecByMatrix(&position, &matrix);
    ((ActivePokemon *)arg0)->unk_5E4.x = -position.x;
    ((ActivePokemon *)arg0)->unk_5E4.y = -position.y;
    ((ActivePokemon *)arg0)->unk_5E4.z = -position.z;
    ((ActivePokemon *)arg0)->unk_5F0.y = 50.0f;
}

extern void Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);
void BattleAnim_UpdateAuxiliaryGravityMotion(u8 *arg0) {
    ((ActivePokemon *)arg0)->unk_5E4.y = -1.0f;
    ((ActivePokemon *)arg0)->unk_5E4.x *= D_84193F9C;
    ((ActivePokemon *)arg0)->unk_5E4.y *= D_84193F9C;
    ((ActivePokemon *)arg0)->unk_5E4.z *= D_84193F9C;
    ((ActivePokemon *)arg0)->unk_5F0.x += ((ActivePokemon *)arg0)->unk_5E4.x;
    ((ActivePokemon *)arg0)->unk_5F0.y += ((ActivePokemon *)arg0)->unk_5E4.y;
    ((ActivePokemon *)arg0)->unk_5F0.z += ((ActivePokemon *)arg0)->unk_5E4.z;
    ((ActivePokemon *)arg0)->unk_5F0.x *= D_84193F98;
    ((ActivePokemon *)arg0)->unk_5F0.y *= D_84193F98;
    ((ActivePokemon *)arg0)->unk_5F0.z *= D_84193F98;
    ((ActivePokemon *)arg0)->unk_5F0.x *= D_84193F9C;
    ((ActivePokemon *)arg0)->unk_5F0.y *= D_84193F9C;
    ((ActivePokemon *)arg0)->unk_5F0.z *= D_84193F9C;
    ((ActivePokemon *)arg0)->pokeBall.unk_024.x += ((ActivePokemon *)arg0)->unk_5F0.x;
    ((ActivePokemon *)arg0)->pokeBall.unk_024.y += ((ActivePokemon *)arg0)->unk_5F0.y;
    ((ActivePokemon *)arg0)->pokeBall.unk_024.z += ((ActivePokemon *)arg0)->unk_5F0.z;
    if (((ActivePokemon *)arg0)->pokeBall.unk_024.y <= 5.0f) {
        Vec3s_SetComponents((s16 *)(arg0 + 1694), 0, 16384, 0);
        ((ActivePokemon *)arg0)->pokeBall.unk_024.y = 5.0f;
        Vec3f_SetComponentsDuplicate((f32 *)(arg0 + 1520), 0.0f, 0.0f, 0.0f);
        Vec3f_SetComponentsDuplicate((f32 *)(arg0 + 1508), 0.0f, 0.0f, 0.0f);
    } else {
        ((ActivePokemon *)arg0)->pokeBall.unk_01E.x += 10922;
        ((ActivePokemon *)arg0)->pokeBall.unk_01E.z += 7281;
        ((ActivePokemon *)arg0)->pokeBall.unk_01E.y += 10922;
    }
}

void func_84123828(void *arg0) {
    (*(s16 *)((u8 *)(arg0) + (0x600))) = 0x71C;
    (*(f32 *)((u8 *)(arg0) + (0x60C))) = (f32) D_84189D0C;
    (*(f32 *)((u8 *)(arg0) + (0x5F0))) = (f32) (*(f32 *)((u8 *)(arg0) + (0x30)));
    (*(f32 *)((u8 *)(arg0) + (0x5F4))) = (f32) (*(f32 *)((u8 *)(arg0) + (0x34)));
    (*(f32 *)((u8 *)(arg0) + (0x5F8))) = (f32) (*(f32 *)((u8 *)(arg0) + (0x38)));
}

/* mkdraft:func_84123858 begin */

void func_84123858(void *arg0) {
    s16 angle;
    f32 rate;

    rate = D_84189D10;
    ((ActivePokemon *)arg0)->unk_600 += 0xCCC;
    angle = ((ActivePokemon *)arg0)->unk_600;
    ((ActivePokemon *)arg0)->unk_60C = Math_StepToF(((ActivePokemon *)arg0)->unk_60C, 0.0f, rate, rate);
    if (angle > 0) {
        angle = -angle;
    }
    ((ActivePokemon *)arg0)->displayObject.unk_030.x = 1.0f - (((ActivePokemon *)arg0)->unk_60C * D_80087E50[((u16)angle) >> 4]);
    ((ActivePokemon *)arg0)->displayObject.unk_030.y = (((ActivePokemon *)arg0)->unk_60C * D_80087E50[((u16)angle) >> 4]) + 1.0f;
    ((ActivePokemon *)arg0)->displayObject.unk_030.z = 1.0f - (((ActivePokemon *)arg0)->unk_60C * D_80087E50[((u16)angle) >> 4]);
}
/* mkdraft:func_84123858 end */

void func_84123914(u8 *arg0) {}

extern void Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);
void func_8412391C(void *arg0) {
    extern f32 D_84189D14, D_84189D18, D_84189D1C, D_84189D28;
    extern f64 D_84189D20;
    f32 step;
    f32 result;
    step = D_84189D14;
    result = Math_StepToF(((ActivePokemon *)arg0)->displayObject.unk_030.x, 0.0f, step, step);
    step = D_84189D18;
    ((ActivePokemon *)arg0)->displayObject.unk_030.x = result;
    result = Math_StepToF(((ActivePokemon *)arg0)->displayObject.unk_030.y, 0.0f, step, step);
    step = D_84189D1C;
    ((ActivePokemon *)arg0)->displayObject.unk_030.y = result;
    result = Math_StepToF(((ActivePokemon *)arg0)->displayObject.unk_030.z, 0.0f, step, step);
    ((ActivePokemon *)arg0)->displayObject.unk_030.z = result;
    if (((ActivePokemon *)arg0)->displayObject.unk_030.y <= D_84189D20) {
        Vec3f_SetComponentsDuplicate((f32 *)((u8 *)arg0 + 0x30), D_84189D28, D_84189D28, D_84189D28);
    }
}

void func_841239E0(u8 *arg0) {}

extern void func_841203B4(f32 *arg0, f32 arg1, f32 arg2);
void func_841239E8(void *arg0)
{
  f32 sp1C;
  int new_var;
  sp1C = (1.0f - func_8415BCD8()) * D_84189D2C;
  func_841203B4((f32 *) (((u8 *) arg0) + 0x30), 1.0f - sp1C, 0.5f);
  func_841203B4((f32 *) (((u8 *) arg0) + 0x34), 1.0f + sp1C, 0.5f);
  new_var = 0x38;
  func_841203B4((f32 *) (((u8 *) arg0) + new_var), 1.f - sp1C, 0.5f);
}

extern void Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);
extern void func_8411EFE4(s32);
extern void func_8411FEE8(u16);
extern void func_841125F4(s32, s32);
void func_84123A90(void *arg0) {
    Vec3f_SetComponentsDuplicate((f32 *)((u8 *)(arg0) + (0x5E4)), 0.0f, 0.0f, 0.0f);
    Vec3f_SetComponentsDuplicate((f32 *)((u8 *)(arg0) + (0x5F0)), 0.0f, 0.0f, 0.0f);
    BattleAnim_InitSwayOffset(arg0, 0.9f, 0x4000);
    (*(s16 *)((u8 *)(arg0) + (0x606))) = 0;
    (*(s16 *)((u8 *)(arg0) + (0x602))) = 0;
    (*(u8 *)((u8 *)(arg0) + (0x623))) = 0;
}

/* mkdraft:func_84123B08 begin */

extern void Vec3f_CalculateDistanceAngles(u8 *, u8 *, f32 *, s16 *, s16 *);
extern void func_841203B4(f32 *, f32, f32);

void func_84123B08(u8 *arg0) {
    f32 sp44[3];
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 radius;
    f32 sp34;
    s32 angle_step;
    s16 sp2E;
    s16 sp2C;

    radius = 12.0f;
    angle_step = DEG_TO_BINANG(10);
    ((ActivePokemon *)arg0)->unk_623 += 1;
    if (((ActivePokemon *)arg0)->unk_623 >= 0x13) {
        func_841203B4((f32 *)(arg0 + 0x38), 0.2f, 0.5f);
        BattleAnim_StepToS16((s16 *)(arg0 + 0x606), -0x4000, 0xAAA);
        if (((ActivePokemon *)arg0)->unk_606 == -0x4000) {
            Vec3f_CalculateDistanceAngles((*(u8 **)D_841911E0) + 0xB4, (*(u8 **)D_841911E0) + 0xA8, &sp34, &sp2E, &sp2C);
            func_8411F1AC(arg0, sp44);
            ((ActivePokemon *)arg0)->unk_602 = ((ActivePokemon *)arg0)->unk_602 + angle_step;
            temp_fv0 = D_80087E50[((u16)((ActivePokemon *)arg0)->unk_602) >> 4] * radius;
            ((ActivePokemon *)arg0)->displayObject.unk_024.x = sp44[0] + D_80087E50[((u16)(sp2C + 0x4000)) >> 4] * temp_fv0;
            ((ActivePokemon *)arg0)->displayObject.unk_024.z = sp44[2] + D_80088E50[((u16)(sp2C + 0x4000)) >> 4] * temp_fv0;
            func_841204BC(arg0, 0x3F71EB85, 0x3CCCCCCD, 0x4000, D_84189D30);
            sp2E = (s16)(s32)(D_80087E50[((u16)((ActivePokemon *)arg0)->unk_602) >> 4] * radius * 262.0f);
            temp_fv0_2 = ((ActivePokemon *)arg0)->unk_650 + 2.0f;
            if (((ActivePokemon *)arg0)->displayObject.unk_024.y < temp_fv0_2) {
                ((ActivePokemon *)arg0)->displayObject.unk_024.y = temp_fv0_2;
            }
        } else {
            ((ActivePokemon *)arg0)->displayObject.unk_01E.x = ((ActivePokemon *)arg0)->unk_606;
        }
    }
}
/* mkdraft:func_84123B08 end */

void func_84123CD8(u8 *arg0) {
    ((ActivePokemon *)arg0)->unk_5FE = 0;
    ((ActivePokemon *)arg0)->unk_5FC = 0;
    *(u8 *)(arg0 + 0x623) = 0;
    *(u8 *)(arg0 + 0x624) = 0;
    ((ActivePokemon *)arg0)->unk_60C = 0.0f;
}

extern void func_841203B4(f32 *arg0, f32 arg1, f32 arg2);
void BattleAnim_UpdateTimedOscillation(u8 *arg0) {
    f32 distance;
    Vec3f offset = D_84183D3C;
    switch (((ActivePokemon *)arg0)->unk_624) {
    case 0:
        ((ActivePokemon *)arg0)->unk_623 += 1;
        func_841203B4((f32 *)(arg0 + 1548), 0.6f, 0.4f);
        ((ActivePokemon *)arg0)->unk_5FE += 25486;
        distance = ((ActivePokemon *)arg0)->unk_60C * D_80087E50[(u16)((ActivePokemon *)arg0)->unk_5FE >> 4];
        BattleAnim_Vec3fSetPolarXZ((f32 *)&offset, distance, ((ActivePokemon *)arg0)->displayObject.unk_01E.y);
        func_8411EFE4((s32)arg0);
        Vec3f_AddInPlace((f32 *)(arg0 + 36), (f32 *)&offset);
        if (((ActivePokemon *)arg0)->unk_623 >= 31) ((ActivePokemon *)arg0)->unk_624 = 1;
        break;
    case 1:
        func_841203B4((f32 *)(arg0 + 1548), 0.0f, 0.1f);
        ((ActivePokemon *)arg0)->unk_5FE += 16384;
        distance = ((ActivePokemon *)arg0)->unk_60C * D_80087E50[(u16)((ActivePokemon *)arg0)->unk_5FE >> 4];
        BattleAnim_Vec3fSetPolarXZ((f32 *)&offset, distance, ((ActivePokemon *)arg0)->displayObject.unk_01E.y);
        func_8411EFE4((s32)arg0);
        Vec3f_AddInPlace((f32 *)(arg0 + 36), (f32 *)&offset);
        if (((ActivePokemon *)arg0)->unk_60C <= 0.5f) func_8411EFE4((s32)arg0);
        break;
    }

}

void func_84123E74(u8 *arg0) {
    f32 v = ((ActivePokemon *)arg0)->displayObject.unk_030.y;
    f32 s = D_84189D34;
    ((ActivePokemon *)arg0)->unk_5E4.y = v + v;
    ((ActivePokemon *)arg0)->unk_5E4.z = ((ActivePokemon *)arg0)->displayObject.unk_030.z * s;
    ((ActivePokemon *)arg0)->unk_5E4.x = ((ActivePokemon *)arg0)->displayObject.unk_030.x * s;
    *(u8 *)(arg0 + 0x623) = 0;
    ((ActivePokemon *)arg0)->unk_60C = 0.0f;
}

void func_84123EB0(u8 *arg0) {
    ((ActivePokemon *)arg0)->unk_623 = ((ActivePokemon *)arg0)->unk_623 + 1;
    if (((ActivePokemon *)arg0)->unk_623 >= 0xF) {
        f32 limit = D_84189D38;
        f32 step = D_84189D3C;
        f32 current = ((ActivePokemon *)arg0)->unk_60C;
        ((ActivePokemon *)arg0)->unk_60C = Math_StepToF(current, step, limit, limit);
        ((ActivePokemon *)arg0)->displayObject.unk_030.y = Math_StepToF(
            ((ActivePokemon *)arg0)->displayObject.unk_030.y, ((ActivePokemon *)arg0)->unk_5E4.y,
            ((ActivePokemon *)arg0)->unk_60C, ((ActivePokemon *)arg0)->unk_60C);
        ((ActivePokemon *)arg0)->displayObject.unk_030.z = Math_StepToF(
            ((ActivePokemon *)arg0)->displayObject.unk_030.z, ((ActivePokemon *)arg0)->unk_5E4.z,
            ((ActivePokemon *)arg0)->unk_60C, ((ActivePokemon *)arg0)->unk_60C);
        ((ActivePokemon *)arg0)->displayObject.unk_030.x = Math_StepToF(
            ((ActivePokemon *)arg0)->displayObject.unk_030.x, ((ActivePokemon *)arg0)->unk_5E4.x,
            ((ActivePokemon *)arg0)->unk_60C, ((ActivePokemon *)arg0)->unk_60C);
    }
}

void BattleAnim_InitMovementByType(u8 *arg0, s32 arg1) {
    switch (arg1) {
        case 3:
            func_841210CC((s32)arg0);
            break;
        case 4:
            func_84121260(arg0);
            break;
        case 5:
            func_841217C8(arg0);
            break;
        case 6:
            func_841218EC(arg0);
            break;
        case 7:
            func_84121CAC(arg0);
            break;
        case 8:
            func_84121AB8(arg0);
            break;
        case 9:
            func_84122990(arg0);
            break;
        case 10:
            func_84122A04(arg0);
            break;
        case 13:
            func_84122A78(arg0);
            break;
        case 14:
            func_84122D74((s32)arg0);
            break;
        case 15:
            func_84123828(arg0);
            break;
        case 12:
            func_84123914(arg0);
            break;
        case 16:
            func_841239E0(arg0);
            break;
        case 18:
            func_84123A90(arg0);
            break;
        case 19:
            func_8412142C(arg0);
            break;
        case 20:
            func_84121708(arg0);
            break;
        case 11:
            BattleAnim_InitSignedRotatedMotion(arg0);
            break;
        case 21:
            BattleAnim_InitRotatedMotion(arg0);
            break;
        case 22:
            BattleAnim_InitAuxiliaryGravityMotion(arg0);
            break;
        case 23:
            func_84123CD8(arg0);
            break;
        case 24:
            func_84123E74(arg0);
            break;
        case 25:
            func_8412230C(arg0);
            break;
        case 26:
            func_84122C94(arg0);
            break;
    }
}

void BattleAnim_UpdateMovementByType(u8 *arg0, s32 arg1) {
    switch (arg1) {
        case 3:
            func_84121130(arg0);
            break;
        case 4:
            BattleAnim_UpdateStagedTurn(arg0);
            break;
        case 5:
            func_841217E4(arg0);
            break;
        case 6:
            BattleAnim_UpdateWideOscillation(arg0);
            break;
        case 7:
            func_84121DE8(arg0);
            break;
        case 8:
            func_84121B18(arg0);
            break;
        case 9:
            func_84122998(arg0);
            break;
        case 10:
            BattleAnim_UpdateTerrainPose(arg0);
            break;
        case 13:
            func_84122AB8(arg0);
            break;
        case 14:
            func_84122DD8(arg0);
            break;
        case 15:
            func_84123858(arg0);
            break;
        case 12:
            func_8412391C(arg0);
            break;
        case 16:
            func_841239E8(arg0);
            break;
        case 18:
            func_84123B08(arg0);
            break;
        case 19:
            func_841214C0(arg0);
            break;
        case 20:
            func_84121724(arg0);
            break;
        case 11:
            func_84123034(arg0);
            break;
        case 21:
            BattleAnim_UpdateRotatedMotion(arg0);
            break;
        case 22:
            BattleAnim_UpdateAuxiliaryGravityMotion(arg0);
            break;
        case 23:
            BattleAnim_UpdateTimedOscillation(arg0);
            break;
        case 24:
            func_84123EB0(arg0);
            break;
        case 25:
            func_84122448(arg0);
            break;
        case 26:
            func_84122CCC(arg0);
            break;
    }
}
