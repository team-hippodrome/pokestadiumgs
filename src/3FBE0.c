#include "229E0.h"
#include "3FBE0.h"
#include "4C2E0.h"
#include "615D0.h"
#include "C180.h"


void ModelRenderer_InitDisplayRoots(void) {
    GeoNode_CreateContainer(0, D_80126420);
    GeoNode_CreateContainer(0, D_80126438);
}

void func_8003F018(s32 arg0) {
    func_8003F03C(arg0, D_80126420);
}

void func_8003F03C(s32 arg0, void *arg1) {
    S1_unk_D_86002F58_004_000 *obj = (S1_unk_D_86002F58_004_000 *)(u32)arg0;

    GeoNode_CreateModelPart(NULL, (void *) arg0, -1, &D_800948D0, &D_800948DC, (S1_Vec3f *) D_800948E4);
    func_80038F8C(arg1, (void *) arg0);
    obj->unk_000.unk_01 &= ~1;
}

void ModelRenderer_AttachSecondaryDisplayObject(void *arg0) {
    S1_unk_D_86002F58_004_000 *obj = (S1_unk_D_86002F58_004_000 *)arg0;

    GeoNode_CreateModelPart(NULL, arg0, 0, &D_800948D0, &D_800948DC, (S1_Vec3f *) D_800948E4);
    func_80038F8C(D_80126438, arg0);
    obj->unk_000.unk_01 &= ~1;
}

void func_8003F114(u8 *node, s16 animation, s16 model, void *data) {
    S1_unk_D_86002F58_004_000 *obj = (S1_unk_D_86002F58_004_000 *)node;

    func_80038F8C(node, data);
    MtxF_Identity((f32 *)&obj->unk_060);
    obj->animType = animation;
    obj->modelId = model;
    obj->materialAlpha = 0xFF;
    obj->textureMode = 0;
    obj->unk_000.unk_01 |= 1;
    obj->unk_000.unk_02 &= ~4;
    obj->unk_000.unk_02 |= 0x20;
    obj->unk_000.unk_02 |= 0x40;
    obj->unk_000.unk_02 &= ~2;
    obj->unk_0A0.rgba = 0xFFFFFF00U;
    obj->unk_03C.rgba = 0xFFFFFF00U;
    obj->poolIndex = 0;
    obj->unk_040.unk_00 = -1;
    obj->unk_040.unk_04 = NULL;
    obj->unk_054.unk_00 = -1;
    obj->unk_054.unk_04 = NULL;
    obj->unk_000.unk_02 &= ~8;
    if (model >= 0) func_8007074C(node);
    func_8006D430((s32)node);
}

void func_8003F1DC(void *arg0) {
    S1_unk_D_86002F58_004_000 *obj = (S1_unk_D_86002F58_004_000 *)arg0;

    func_8006D438();
    obj->unk_000.unk_0C = NULL;
    obj->unk_000.unk_01 &= ~1;
}

s32 ModelAnim_SetAnimation(S1_unk_D_86002F58_004_000 *object, s32 animation) {
    s32 result = 0;
    SceneAnimationBank *bank;
    if (object->unk_000.unk_0C != NULL) {
        if (((SceneAnimationAsset *)object->unk_000.unk_0C)->getAnimationBank != NULL) {
            bank = ((SceneAnimationAsset *)object->unk_000.unk_0C)->getAnimationBank(0, 0);
            if (bank != NULL) {
                if (animation == -1) {
                    ModelAnim_ClearTransformChannel((u8 *)object);
                } else if (animation < bank->transformCount) {
                    ModelAnim_BindTransformCurve(object, (s16)animation, bank->transformTracks[animation], 0x10000);
                    result = 1;
                }
            }
        }
    }
    return result;
}

s32 ModelAnim_SetResourceAnimation(SceneAnimationResource *resource, u8 *object, s32 animation) {
    s32 result = 0;
    SceneAnimationAsset *asset;
    SceneAnimationBank *bank;
    S1_unk_D_86002F58_004_000_040 *channel;
    asset = (SceneAnimationAsset *)((S1_unk_D_86002F58_004_000 *)object)->unk_000.unk_0C;
    bank = asset->getAnimationBank(0, 0);
    channel = &((S1_unk_D_86002F58_004_000 *)object)->unk_040;
    if (animation == -1) {
        ModelAnim_ClearTransformChannel((u8 *)object);
    } else if (animation < bank->transformCount) {
        if (channel->unk_04 != resource->loadedCurve || animation != channel->unk_00) {
            s32 format;
            format = func_80042ADC((u8 *)bank);
            if (format >= 0) {
                func_800422B4((u8 *)resource, format, *(u16 *)bank, ((SceneAnimationTransfer *)bank->transformTracks)[animation].second);
                func_80042968((s32)resource);
            }
        }
        ModelAnim_BindTransformCurve(object, (s16)animation, resource->loadedCurve, 0x10000);
        result = 1;
    }
    return result;
}

s32 ModelAnim_SetEventTrack(void *arg0, s32 arg1) {
    S1_unk_D_86002F58_004_000 *obj = (S1_unk_D_86002F58_004_000 *)arg0;
    SceneAnimationAsset *data;
    SceneAnimationBank *result;

    data = (SceneAnimationAsset *)obj->unk_000.unk_0C;
    result = data->getAnimationBank(0, 0);
    if (arg1 == -1) {
        ModelAnim_ClearEventTrack(arg0);
    } else if (arg1 < result->eventCount) {
        ModelAnim_BindEventTrack(arg0, (s16)arg1, (s32)result->eventTracks[arg1]);
        return 1;
    }
    return 0;
}

void func_8003F454(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4) {
    Color_SetRGBA((Color_RGBA8 *)&((S1_unk_D_86002F58_004_000 *)(u32)arg0)->unk_0A0, arg1 & 0xFF, arg2 & 0xFF, arg3 & 0xFF, (u8) (s32) arg4);
}

void func_8003F498(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4) {
    Color_SetRGBA((Color_RGBA8 *)&((S1_unk_D_86002F58_004_000 *)(u32)arg0)->unk_0A0, arg1 & 0xFF, arg2 & 0xFF, arg3 & 0xFF, (u8) (s32) arg4);
}

void func_8003F4DC(u8 *arg0, u8 value) { ((S1_unk_D_86002F58_004_000 *)arg0)->materialAlpha = value; }

void func_8003F4E8(u8 *arg0, u8 value) { ((S1_unk_D_86002F58_004_000 *)arg0)->textureMode = value; }

s32 func_8003F4F4(void *arg0, s32 arg1) {
    s32 result = 0;
    SceneAnimationAsset *entry;
    if (arg0 == NULL) arg0 = D_8009491C;
    if (arg0 != NULL) {
        entry = (SceneAnimationAsset *)((S1_unk_D_86002F58_004_000 *)arg0)->unk_000.unk_0C;
        result = (s32)entry->getAnimationBank(arg1, 0);
    }
    return result;
}

void *func_8003F54C(void *arg0) {
    void *result = NULL;
    SceneAnimationAsset *entry;
    SceneAnimationBank *value;

    entry = (SceneAnimationAsset *)((S1_unk_D_86002F58_004_000 *)arg0)->unk_000.unk_0C;
    if (entry != NULL) {
        value = entry->getAnimationBank(0, 0);
        if (value->unknown18 != NULL) {
            result = func_80003240(value->unknown18);
        }
    }
    return result;
}

/* mkdraft:func_8003F5AC begin */
extern char *func_80060F68(char *arg0, char *arg1);


ColorAdjustment *func_8003F5AC(ColorAdjustment *arg0, unk_func_8003F5AC_arg1 *arg1) {
    char sp50[0x10];
    char sp40[0x10];
    ColorAdjustment sp3C;
    s16 sp3A;
    s16 sp38;
    u8 var_a0;
    UNUSED s32 pad; // FAKE: 4-byte hole between var_a0 and var_v1 keeps the frame at 0x60; without it: 120.
    s8 *var_v1;

    sp3A = func_8004B920(arg1->species, 0);
    sp38 = func_8004B920(arg1->species, 1);
    sp3C.raw = 0;
    func_800625E0((s32)sp50, arg1->species);
    func_80060F68(sp40, (char *)arg1->unk_34);
    if (arg1->species != 0xEB && HAL_Strcmp((const s8 *)sp40, (const s8 *)sp50) != 0) {
        var_a0 = ((arg1->unk_06 >> 8) & 0xFF) + (arg1->unk_06 & 0xFF);
        if (1) {} // FAKE: empty statement closes the sum before the pointers go live, which is what
                  // keeps var_a0 in a0 and var_v1 in v1; without it the two swap registers: 110.

        var_v1 = arg1->unk_34;
        while (*var_v1) {
            var_a0 += *var_v1++ & 0xFF;
            var_a0 += 0; // FAKE: no-op add; places `andi a0,a0,0xFF` in the loop delay slot. Without it: 120.
        }
        var_v1 = arg1->unk_40;
        while (*var_v1) {
            var_a0 += *var_v1++ & 0xFF;
            var_a0 += 0; // FAKE: same delay-slot filler for the second loop. Without both: 240.
        }
        sp3C.unk_00 = ((((sp38 - sp3A) << 6) * var_a0) / 255) + (sp3A << 6);
    }
    *arg0 = sp3C;
    return arg0;
}
/* mkdraft:func_8003F5AC end */

/* mkdraft:func_8003F6E0 begin */
extern char *func_80060F68(char *arg0, char *arg1);


SizeResult func_8003F6E0(u8 *arg1, s32 arg2)
{
    char speciesName[16];
    char nickname[16];
    SizeResult result;
    s16 low;
    s16 high;
    s8 *storedName;
    s8 *p;
    u8 sum;
    low = func_8004B920(arg2, 0);
    high = func_8004B920(arg2, 1);
    result.raw = 0;
    func_800625E0((s32)speciesName, ((unk_func_8003F5AC_arg1 *)arg1)->species);
    storedName = ((unk_func_8003F5AC_arg1 *)arg1)->unk_34;
    func_80060F68(nickname, (char *)storedName);
    if (((unk_func_8003F5AC_arg1 *)arg1)->species != 0xEB && HAL_Strcmp((const s8 *)nickname, (const s8 *)speciesName) != 0) {
        sum = ((u8)(((unk_func_8003F5AC_arg1 *)arg1)->unk_06 >> 8)) + ((u8)((unk_func_8003F5AC_arg1 *)arg1)->unk_06);
        for (p = ((unk_func_8003F5AC_arg1 *)arg1)->unk_34; *p; p++) {
            sum += *p & 0xff;
        }
        for (p = ((unk_func_8003F5AC_arg1 *)arg1)->unk_40; *p; p++) {
            sum += *p & 0xff;
        }
        result.value = (s16)(((high - low) << 6) * sum / 255 + (low << 6));
    }
    return result;
}
/* mkdraft:func_8003F6E0 end */

void func_8003F818(s32 *arg0, s32 arg1) {
    _bzero(arg0, 0x10);
    *arg0 = arg1;
}

void func_8003F84C(u8 *arg0, u32 value1, u32 value2) {
    SceneBackgroundRequest *req = (SceneBackgroundRequest *)arg0;

    req->flags |= 0x80;
    req->source = value1;
    req->background = value2;
}

void func_8003F864(u8 *arg0) {
    SceneBackgroundRequest *req = (SceneBackgroundRequest *)arg0;

    req->flags = (u8)(req->flags & ~0x10);
}

void PokeIcon_RequestBackgroundForObject(SceneBackgroundRequest *request) {
    if (!(request->flags & 0x40) && (request->flags & 0x80)) {
        func_800421E0(request->context, request->source, request->background);
        request->flags |= 0x40;
        request->flags &= ~0x10;
        if (request->flags & 0x20) {
            PokeIcon_WaitBackgroundLoad((s32)request->context);
            request->background = (s32)((SceneLoadContext *)request->context)->loadedBackground;
            request->flags &= ~0xE0;
        }
    }
}

void func_8003F904(u8 *arg0) {
    SceneBackgroundRequest *req = (SceneBackgroundRequest *)arg0;

    if (func_80042808((s32)req->context)) {
        req->background = (s32)((SceneLoadContext *)req->context)->loadedBackground;
        req->flags = (req->flags & ~0xE0);
        req->flags |= 0x10;
    }
}

s32 func_8003F954(u16 value) { return value % 9; }

s32 func_8003F970(s32 arg0, u16 arg1) {
    s32 result = 0;
    if (arg0 == 0xEB) {
        result = func_8003F954(arg1);
    }
    return result;
}

s32 SceneObject_SetModelVariant(u8 *object, s32 kind, u16 value) {
    s32 result = 0;
    if (object != NULL) {
        ((S1_unk_D_86002F58_004_000 *)object)->poolIndex = func_8003F970(kind, value);
        result = 1;
    }
    return result;
}

