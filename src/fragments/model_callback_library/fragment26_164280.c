#include "global.h"
#include "fragment26.h"
#include "6E850.h"
#include "geo.h"


#define Func810059D0_LoadTextureBlock(pkt, timg) { \
    gDPSetTextureImage((pkt), G_IM_FMT_IA, G_IM_SIZ_16b, 1, (timg)); \
    gDPSetTile((pkt), G_IM_FMT_IA, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD); \
    gDPLoadSync((pkt)); \
    gDPLoadBlock((pkt), G_TX_LOADTILE, 0, 0, 0x3FF, 0x200); \
    gDPPipeSync((pkt)); \
    gDPSetTile((pkt), G_IM_FMT_IA, G_IM_SIZ_8b, 4, 0, G_TX_RENDERTILE, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD); \
    gDPSetTileSize((pkt), G_TX_RENDERTILE, 0, 0, 0x7C, 0xFC); \
}
Gfx *DisplayList_BuildAnimatedModelTexture(Gfx *gfx, DisplayListAddresses26 *addresses, s32 index) {
    Func810059D0_LoadTextureBlock(gfx++, addresses->textures[index]);
    ModelRenderer_UpdateModel();
    gfx = ModelRenderer_Draw(gfx);
    gSPSetGeometryMode(gfx++, 0x00020000);
    gSPEndDisplayList(gfx++);
    return gfx;
}

typedef struct { u8 pad[0x14]; u8 *addresses; } Func810059D0Addresses;
typedef struct { u8 pad[0x14]; Func810059D0Addresses *addresses; Gfx *gfx; } AnimatedModelTextureState26;
extern void *ModelAnim_GetAnimatedModelState(void *); extern u32 Gfx_AllocDisplayList(s32);
void func_81005AC0(s32 phase, AnimatedModelTextureState26 *state) {
    Gfx *gfx;
    DisplayListAddresses26 *addresses;
    u16 index;
    if (phase == 2) {
        if (ModelAnim_GetAnimatedModelState(D_8009491C) != NULL) {
            index = D_80094904;
            addresses = state->addresses;
            gfx = (Gfx *)Gfx_AllocDisplayList(320);
            state->gfx = gfx;
            DisplayList_BuildAnimatedModelTexture(gfx, addresses, index % 8);
        }
    }
}

