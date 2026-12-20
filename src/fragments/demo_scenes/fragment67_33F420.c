#include "global.h"
#include "fragment67.h"
#include "44E70.h"
#include "4CC20.h"


s32 ResourceManager_GetTexture(s32, s32);
void func_82902920(void) {
    ResourceManager_LoadTextureFile(2);
    D_829188F8 = ResourceManager_GetTexture(2, 0);
    D_829188FC = ResourceManager_GetTexture(2, 1);
    D_82918900 = ResourceManager_GetTexture(2, 5);
    D_82918904 = ResourceManager_GetTexture(2, 6);
}

void func_8290298C(void) {}
void func_8290298C_padding(void) {}


extern unk_D_82911E50 D_82911E50[];
extern unk_D_82911E50_Bytes D_82918964;
extern unk_D_82911E50_Bytes D_82918968;
extern unk_D_82911E50_Pair D_82918980;
// Clears D_829188F0-D_829188F3 and copies record arg0 of D_82911E50 into the
// globals D_82918960-D_82918980.
void func_8290299C(u8 arg0) {
    unk_D_82911E50 *record;

    D_829188F3 = 0;
    D_829188F2 = D_829188F3;
    D_829188F1 = D_829188F2;
    D_829188F0 = D_829188F1;
    record = &D_82911E50[arg0];
    D_82918980.unk_00 = record->unk_20->unk_00;
    D_82918980.unk_04 = record->unk_20->unk_04;
    D_82918960 = record->unk_04;
    D_82918964 = record->unk_05;
    D_82918968 = record->unk_09;
    D_8291896C = record->unk_0D[0];
    D_8291896D = record->unk_0D[1];
    D_8291896E = record->unk_0D[2];
    D_8291896F = record->unk_0D[3];
    D_82918970 = record->unk_0D[4];
    D_82918971 = record->unk_0D[5];
    D_82918972 = record->unk_0D[6];
    D_82918973 = record->unk_0D[7];
    D_82918974 = record->unk_18;
    D_82918978 = record->unk_1C;
}

extern void Gfx_LoadTextureBlock(s32, s32, s32, u32, u32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void Gfx_LoadMultiBlock(s32, s32, s32, s32, s32, u32, u32, s32, s32, s32, s32, s32, s32, s32, s32);


void func_82902AC0(u8 arg0) {
    s32 combine_mode;
    u8 i;

    gSPDisplayList(D_800D0510++, D_82911F70);
    gDPSetRenderMode(D_800D0510++, G_RM_PASS, G_RM_CLD_SURF2);
    combine_mode = *(s32 *)D_82911E50[arg0].unk_00;
    switch (combine_mode) {
    case 0:
        gDPSetCombineLERP(D_800D0510++, TEXEL0, TEXEL1, PRIM_LOD_FRAC, TEXEL1, 1, 0, PRIMITIVE, 0,
                          PRIMITIVE, ENVIRONMENT, COMBINED, ENVIRONMENT, 0, 0, 0, COMBINED);
        break;
    case 1:
        gDPSetCombineLERP(D_800D0510++, NOISE, SHADE, PRIM_LOD_FRAC, TEXEL1, 1, 0, PRIMITIVE, 0,
                          PRIMITIVE, ENVIRONMENT, COMBINED, ENVIRONMENT, 0, 0, 0, COMBINED);
        break;
    }
    gDPSetPrimColor(D_800D0510++, 0, D_82918960, ((Color_RGBA8 *)&D_82918964)->r,
                    ((Color_RGBA8 *)&D_82918964)->g, ((Color_RGBA8 *)&D_82918964)->b,
                    ((Color_RGBA8 *)&D_82918964)->a);
    gDPSetEnvColor(D_800D0510++, ((Color_RGBA8 *)&D_82918968)->r, ((Color_RGBA8 *)&D_82918968)->g,
                   ((Color_RGBA8 *)&D_82918968)->b, ((Color_RGBA8 *)&D_82918968)->a);
    D_829188F0 += D_8291896C;
    D_829188F1 += D_8291896D;
    D_829188F2 += D_8291896E;
    D_829188F3 += D_8291896F;
    for (i = 0; i < 4; i++) {
        if (*D_82911E40[i] < 0) {
            *D_82911E40[i] = *D_82911E40[i] + 128;
        } else if (*D_82911E40[i] >= 128) {
            *D_82911E40[i] = *D_82911E40[i] - 128;
        }
    }
    Gfx_LoadTextureBlock((s32)Texture_GetData((u8 *)D_82918980.unk_00),
                  ((TextureRenderHeader *)D_82918980.unk_00)->format,
                  ((TextureRenderHeader *)D_82918980.unk_00)->size,
                  ((TextureRenderHeader *)D_82918980.unk_00)->width,
                  ((TextureRenderHeader *)D_82918980.unk_00)->height, 1, 0, 0, 0, 5, 5,
                  D_82918970, D_82918971);
    Gfx_LoadMultiBlock((s32)Texture_GetData((u8 *)D_82918984), 256, 1,
                  ((TextureRenderHeader *)D_82918984)->format,
                  ((TextureRenderHeader *)D_82918984)->size,
                  ((TextureRenderHeader *)D_82918984)->width,
                  ((TextureRenderHeader *)D_82918984)->height, 1, 0, 0, 0, 5, 5, D_82918972,
                  D_82918973);
    gDPSetTileSize(D_800D0510++, 0, D_829188F0, D_829188F1, D_829188F0 + 124, D_829188F1 + 124);
    gDPSetTileSize(D_800D0510++, 1, D_829188F2, D_829188F3, D_829188F2 + 124, D_829188F3 + 124);
}

/* mkdraft:func_82902EC0 begin */


void func_82902EC0(u8 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {
    func_82902AC0(arg0);
    GfxRect_DrawTextured(arg1, arg2, arg3, arg4, 0, 0, (s16) (s32) (((D_82918974 * 1024.0f * 32.0f) / (f32) arg3) + ((((D_82918974 * 1024.0f * 32.0f) / (f32) arg3) > 0.0f) ? 0.5f : -0.5f)), (s16) (s32) (((D_82918978 * 1024.0f * 32.0f) / (f32) arg4) + ((((D_82918978 * 1024.0f * 32.0f) / (f32) arg4) > 0.0f) ? 0.5f : -0.5f)), 0);
}
/* mkdraft:func_82902EC0 end */
