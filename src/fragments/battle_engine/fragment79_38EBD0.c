#include "global.h"
#include "fragment79.h"
#include "7A50.h"
#include "3FBE0.h"
#include "3280.h"

/* mkdraft:func_8411F340 begin */
extern void func_80007328(Gfx **, void *);
extern void func_8003C6B8(u8 *);
void func_8411F340(u8 *arg0, void *arg1) {
    u8 *sub = *(u8 **)(arg0 + 0xC);
    UnkStruct8411F340 saved;

    if (sub[1] & 0x10) {
        saved = *(UnkStruct8411F340 *)(sub + 0x18);
        *(s16 *)(sub + 0x1C) = 0;
        *(s16 *)(sub + 0x1E) = 0;
        *(s16 *)(sub + 0x20) = 0x20;
        *(s16 *)(sub + 0x22) = 0x20;
        func_80007328(&D_800D0510, arg1);
        GfxImage_FillCurrent(&D_800D0510, 0x4A53);
        func_8003C6B8(arg0);
        sub[1] &= ~0x10;
        *(UnkStruct8411F340 *)(sub + 0x18) = saved;
    }
}
/* mkdraft:func_8411F340 end */

void func_8411F400(s32 arg0, ActivePokemon *arg1) {
    u8 *node;
    s32 animation;
    s32 index;

    if (arg1 == D_84191208) {
        node = D_84193F88;
        animation = 1;
    } else {
        node = D_84193F8C;
        animation = 2;
    }
    ModelRenderer_ClearDisplayObject(node);
    Model_InitDisplayObject(node, animation, arg1->unk_658,
                  **(void ***)(*(u8 **)(*(u8 **)((u8 *) &arg1->unk_5C0) + 0x38) + 8));
    index = func_8411E1F8(arg1);
    func_8003F9AC(node, arg1->displayObject.modelId, D_84193DD0->sides[index].dvs);
    func_8003F2C4(*(void **)((u8 *) &arg1->unk_5C0), node, 0);
    ModelAnim_SetFrame(node, arg1->unk_668->unk_10);
    node[2] &= ~0x40;
    Vec3f_SetComponentsDuplicate((f32 *)(node + 0x24), 0.0f, 0.0f, 0.0f);
}

void func_8411F4F4(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    Vec3f_SetComponentsDuplicate(&arg0->unk_60.at, arg1->unk_668->unk_08, arg1->unk_668->unk_0C, 0.0f);
    Camera_ComputeEyeFromAngles(&arg0->unk_60.at, &arg0->unk_60.eye, arg1->unk_668->unk_04, arg1->unk_668->unk_00, arg1->unk_668->unk_02);
}

void func_8411F558(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1) {
    func_8411F400(arg0, arg1);
    func_8411F4F4(arg0, arg1);
    arg0->unk_00.unk_01 |= 0x10;
}

void func_8411F598(void) {
    D_84193F80[0] = main_pool_alloc(0x19C, 0);
    D_84193F80[1] = main_pool_alloc(0x19C, 0);
    D_84193F88 = D_84193F80[0];
    D_84193F8C = D_84193F80[1];
}

void func_8411F5F4(S1_unk_D_86002F34_00C *arg0, S1_unk_D_86002F34_00C *arg1) {
    *(s32 *)((u8 *) &D_84193F88->camera) = arg0;
    ModelRenderer_AttachDisplayObject(D_84193F88);
    func_8411F400(arg0, D_84191208);
    func_8411F4F4(arg0, D_84191208);
    *(s32 *)((u8 *) &D_84193F8C->camera) = arg1;
    ModelRenderer_AttachDisplayObject(D_84193F8C);
    func_8411F400(arg1, D_8419120C);
    func_8411F4F4(arg1, D_8419120C);
}

void func_8411F688(S1_unk_D_86002F34_00C *arg0, S1_unk_D_86002F34_00C *arg1) {}

s32 func_8411F694(s32 arg0, S1_unk_D_86002F34_00C *arg1, S1_unk_D_86002F34_00C *arg2) {
    switch (arg0) {
    case 0: func_8411F598(); break;
    case 1:
    case 2: func_8411F688(arg1, arg2); break;
    case 3: func_8411F5F4(arg1, arg2); break;
    }
    return 0;
}
