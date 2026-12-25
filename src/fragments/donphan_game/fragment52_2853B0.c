#include "global.h"
#include "fragment52.h"
#include "fragments/minigame_actor_framework/fragment48.h"
#include "fragments/minigame_shared_library/fragment64.h"
#include "36300.h"
#include "3EA20.h"


/* mkdraft:func_86406EF0 begin */
#include "fragment64_shared.h"
extern void ModelAnim_SetAnimation(void *, s32);
extern void Audio_PlaySoundForPlayer(s32, u8, void *);


void func_86406EF0(void) {
    u8 *node;

    node = ((u8 *)D_87F119DC->unk_20);
    switch (*(s32 *)((u8 *)D_86416C00 + 0x10)) {
    case 1:
        break;
    case 2:
        if (D_87F119DC->unk_64 != 1) {
            ModelAnim_SetAnimation(((u8 *)D_87F119DC) + 0x24, 1);
            ModelAnim_SetFrame(((u8 *)D_87F119DC) + 0x24, (s16)(Math_NextLcg() % 7U));
        }
        *(f32 *)(node + 0x18) += 3.5f;
        D_87F119DC->unk_48.x += D_87F119DC->unk_10.x * *(f32 *)(node + 0x18);
        D_87F119DC->unk_48.y += D_87F119DC->unk_10.y * *(f32 *)(node + 0x18);
        D_87F119DC->unk_48.z += D_87F119DC->unk_10.z * *(f32 *)(node + 0x18);
        if (ModelAnim_HasCrossedFrame(((u8 *)D_87F119DC) + 0x24, 1) != 0) {
            func_87C03B60((u8 *)D_86416C00 + 0xCEC8, ((u8 *)D_87F119DC) + 0x48, node + 0x58);
            Audio_PlaySoundForPlayer(0x5F00, *(u8 *)(node + 3), node + 0x58);
        }
        break;
    }
}
/* mkdraft:func_86406EF0 end */

extern void func_87F026E8(void *, void *);
void func_86407034(void) {
    u8 *entry = *(u8 **)((u8 *)D_86416C00 + 0xEC);

    if (entry != NULL) {
        do {
            func_87F026E8((u8 *)D_86416C00 + 0xE0, entry);
            entry = *(u8 **)(entry + 4);
        } while (entry != NULL);
    }
}

extern u8 *func_87F025B8(void *, void *);
void func_8640708C(void) {
    s32 i;
    u8 *node;
    u8 *rec;

    for (i = 0; i < *(s32 *)((u8 *)D_86416C00 + 0xE0); i++) {
        node = func_87F025B8((u8 *)D_86416C00 + 0xE0, func_86406EF0);
        if (node != NULL) {
            ModelRenderer_ClearDisplayObject(node + 0x24);
            Model_InitDisplayObject(node + 0x24, 0, -1, *(void **)((u8 *)D_86416C00 + 0x788 + i * 4));
            ModelAnim_SetAnimation(node + 0x24, 0);
            ModelAnim_SetFrame(node + 0x24, (s16)(Math_NextLcg() & 0xF));
            rec = (u8 *)D_86416C00 + 0xCB8C + i * 0x5C;
            *(u8 **)(node + 0x20) = rec;
            func_87F06430(node + 0x48, i);
            *(f32 *)(node + 0x5C) = 0.04f;
            *(f32 *)(node + 0x58) = 0.04f;
            *(f32 *)(node + 0x54) = 0.04f;
            *(f32 *)(node + 0x4C) -= 17.0f;
            *(s16 *)(node + 0x42) = 0x71C;
            *(f32 *)(node + 0x10) = 0.0f - D_80088014 / D_80089014 * 1000.0f * 1.3333334f * -0.465625f;
            *(f32 *)(node + 0x14) = -100.0f - *(f32 *)(node + 0x4C);
            *(f32 *)(node + 0x18) = 1000.0f - *(f32 *)(node + 0x50);
            Vec3f_Normalize((void *)(node + 0x10));
            *(f32 *)(rec + 0x18) = 0.0f;
        }
    }
}
