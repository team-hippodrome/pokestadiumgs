#include "global.h"
#include "geo.h"


Gfx *DisplayList_BuildSelectedTextureSegment(Gfx *gfx, u32 *textures, s32 index) {
    gDPLoadTextureBlock(gfx++, textures[index + 1], G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 32, 0,
        G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
        G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD, G_TX_NOLOD);
    gSPEndDisplayList(gfx++);
    return gfx;
}

typedef struct {
    unsigned char pad[0x14];
    u32 *textures;
    Gfx *gfx;
} TextureState81003B78h2;
extern void *Gfx_AllocDisplayList();
void DisplayList_InitSelectedTextureSegment(s32 arg0, TextureState81003B78h2 *state) {
    s32 index;
    u32 *textures;
    if (arg0 == 2) {
        textures = state->textures;
        state->gfx = (Gfx *)Gfx_AllocDisplayList(0x50);
        if (D_8009491C->modelId == 0x58) {
            index = D_8009491C->unk_040.unk_08 >> 16;
            if (index >= 0x42) index -= 0x42; else index = 0;
            if (index >= 8) index = 0;
            if (D_8009491C->unk_040.unk_00 >= 2) index = 0;
        } else {
            index = D_80094904 & 7;
        }
        DisplayList_BuildSelectedTextureSegment(state->gfx, textures, index);
    }
}
