#include "global.h"
#include "fragment79.h"
#include "geo.h"

/* Returns the Particle record stored in a display object's node callback argument. */
Particle *BattleAnim_GetDisplayObjectParticle(S1_unk_D_86002F58_004_000 *arg0) {
    return arg0->unk_000.unk_14;
}

/* Emits a gDPLoadTextureTile command loading frame index frame of the active particle owner's RGBA16 offscreen portrait GfxImage. */
Gfx *BattleAnim_LoadOwnerPortraitTexture(Gfx *gfx, s32 frame) {
    GfxImage *tex = BattleActor_GetThumbnailImage(BattleAnim_GetDisplayObjectParticle(D_8009491C)->unk_08);
    u32 width = tex->width;
    u32 height = tex->height;

    gDPLoadTextureTile(gfx++, (u16 *)tex->img_p + frame * width * height, G_IM_FMT_RGBA, G_IM_SIZ_16b, width,
                       height, 0, 0, width - 1, height - 1, 0, G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK,
                       G_TX_NOLOD, G_TX_NOLOD);
    return gfx;
}

/* Geo layout render callback that loads the owning Pokemon's RGBA16 portrait texture tile on render event 5. */
void BattleAnim_OwnerPortraitGeoCallback(s32 arg0, S1_GraphNode *arg1) {
    if (arg0 == 5) {
        D_800D0510 = BattleAnim_LoadOwnerPortraitTexture(D_800D0510, ((s32)arg1->unk_14));
    }
}
