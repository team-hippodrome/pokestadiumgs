#include "229E0.h"
#include "3D630.h"


/* Packs a descriptor's sixteen color and alpha mux selectors into one
 * gDPSetCombine command. Same as Stadium 1's GeoRender_SetCombineMode. */
void GeoRender_SetCombineMode(Gfx* arg0, S1_arg1_func_81407874_014_000_010* arg1) {
    gDPSetCombine(arg0++,
                  GCCc0w0(arg1->unk_00, arg1->unk_02, arg1->unk_04, arg1->unk_06) | GCCc1w0(arg1->unk_08, arg1->unk_0A),

                  GCCc0w1(arg1->unk_01, arg1->unk_03, arg1->unk_05, arg1->unk_07) |
                      GCCc1w1(arg1->unk_09, arg1->unk_0C, arg1->unk_0E, arg1->unk_0B, arg1->unk_0D, arg1->unk_0F));
}

/* Emits the color combiner for material combine mode arg1 from the table D_80094AAC through GeoRender_SetCombineMode.
 * When the primitive level arg2 is 0xFF the second cycle's alpha inputs become (0 - 0) * 0 + COMBINED. Called by
 * GeoRender_ApplyMaterialState. Operation fully determined by the body. */
void GeoRender_SetCombineModeFromTable(Gfx *arg0, u8 arg1, u8 arg2) {
    S1_arg1_func_81407874_014_000_010 local;
    local = D_80094AAC[arg1];
    if (arg2 == 0xFF) {
        local.unk_0C = 7; local.unk_0D = 7; local.unk_0E = 7; local.unk_0F = 0;
    }
    GeoRender_SetCombineMode(arg0, &local);
}

/* Emits one gDPPipeSync per material change: only the first call after the
 * sync flag D_801261A8 was cleared writes it. Same as Stadium 1's
 * GeoRender_SyncMaterialState. */
void GeoRender_SyncMaterialState(void) {
    Gfx *command;
    if (D_801261A8 == 0) {
        D_801261A8 = 1;
        command = D_800D0510++;
        command->words.w1 = 0;
        command->words.w0 = 0xE7000000;
    }
}

void GeoRender_SetRenderMode(void) {
    s32 mode = D_800949A4[D_801261A0][D_801263A8->unknown24];
    D_801261A8 = 1;
    gDPPipeSync(D_800D0510++);
    D_801263A8->fogColor.rgba = 0;
    gDPSetColor(D_800D0510++, G_SETFOGCOLOR, D_80094910->unk_20);
    if ((D_801261A4 & 1) && D_801261A0 == 1 && (D_801263A8->unknown24 == 6 || D_801263A8->unknown24 == 8)) {
        mode = 0x107A58;
    }
    if (D_80094910->unk_1D != 0) {
        gDPSetRenderMode(D_800D0510++, mode, 0xC8000000);
    } else {
        gDPSetRenderMode(D_800D0510++, mode, 0x0C080000);
    }
}

/* Returns 1 for the material modes drawn without a texture (0, 5 and 10).
 * GeoRender_SubmitMaterial skips GeoRender_BindTexture for them. */
s32 GeoRender_IsUntexturedMode(s32 arg0) { s32 var_v1; if ((arg0 != 0) && (arg0 != 5) && (arg0 != 0xA)) { var_v1 = 0; } else { var_v1 = 1; } return var_v1; }

void GeoRender_ApplyMaterialState(void) {
    S1_Color_RGBA8_u32 color;
    color.rgba = D_801263A8->primitiveColor.rgba;
    D_801263A8->unknown18 = NULL;
    D_801263A8->unknown1C = NULL;
    D_801263A8->unknown0C = NULL;
    D_801263A8->unknown27 = 0;
    D_801261A8 = 1;
    gDPPipeSync(D_800D0510++);
    gDPSetPrimColor(D_800D0510++, 0, D_801263A8->primitiveLevel, color.r, color.g, color.b, color.a);
    gDPSetTextureLUT(D_800D0510++, G_TT_NONE);
    if (GeoRender_IsUntexturedMode(D_801263A8->combineMode) != 0) {
        gSPTexture(D_800D0510++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_OFF);
    } else {
        gSPTexture(D_800D0510++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    }
    GeoRender_SetCombineModeFromTable(D_800D0510++, D_801263A8->combineMode, D_801263A8->primitiveLevel);
    gSPSetGeometryMode(D_800D0510++, G_SHADE | G_CULL_BACK | G_SHADING_SMOOTH);
    gSPClearGeometryMode(D_800D0510++, G_FOG | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR);
    gSPLookAt(D_800D0510++, (u32)((S1_unk_D_86002F34_00C *)D_80094908)->unk_60.lookat & 0x1FFFFFFF);
    if (D_80094910->unk_1D != 0) {
        gSPSetGeometryMode(D_800D0510++, G_FOG);
    }
}

void GeoRender_SetFogColor(SceneMaterialParameters *node) {
    if (node->fogColor.rgba != D_801263A8->fogColor.rgba) {
        GeoRender_SyncMaterialState();
        gDPSetColor(D_800D0510++, G_SETFOGCOLOR, node->fogColor.rgba);
        gDPSetRenderMode(D_800D0510++, D_800949A4[D_801261A0][D_801263A8->unknown24], 0xC4000000);
        D_801263A8->fogColor.rgba = node->fogColor.rgba;
    }
}

void GeoRender_RestoreRenderMode(s32 arg0) {
    if (D_801263A8->fogColor.rgba & 0xFF) {
        GeoRender_SetRenderMode();
    }
}

void GeoRender_SetPrimitiveColor(ScenePrimitiveColor *node) {
    if (node->color.rgba != D_801263A8->primitiveColor.rgba ||
        node->level != D_801263A8->primitiveLevel) {
        GeoRender_SyncMaterialState();
        gDPSetPrimColor(D_800D0510++, 0, node->level, node->color.r, node->color.g,
                       node->color.b, node->color.a);
        D_801263A8->primitiveColor.rgba = node->color.rgba;
        D_801263A8->primitiveLevel = node->level;
    }
}

/* Emits the combine mode from table D_80094AAC selected by the material, when it
 * differs from the current one. Same role as Stadium 1's
 * GeoRender_SetCombineTableEntry. */
void GeoRender_SetCombineTableEntry(u8 *arg0) {
    if (D_801263A8->combineMode != arg0[0]) {
        GeoRender_SyncMaterialState();
        GeoRender_SetCombineModeFromTable(D_800D0510++, arg0[0], arg0[1]);
        D_801263A8->combineMode = arg0[0];
    }
}

/* Turns texturing off (gSPTexture with G_OFF) when the previous combine mode
 * was textured, and forgets the bound textures. Stadium 1 has the same
 * GeoRender_DisableTexture. */
void GeoRender_DisableTexture(s32 arg0) { if (GeoRender_IsUntexturedMode(D_801263A8->combineMode) == 0) { Gfx *command = D_800D0510++; command->words.w0 = 0xD7000000; command->words.w1 = 0xFFFFFFFF; } D_801263A8->unknown18 = NULL; D_801263A8->unknown1C = NULL; D_801263A8->unknown20 = NULL; }

void GeoRender_BindTexture(SceneMaterialParameters *node) {
    SceneBoundTexture *texture;
    s32 imageSize;
    if (GeoRender_IsUntexturedMode(D_801263A8->combineMode)) {
        gSPTexture(D_800D0510++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    }
    if (node->texture != NULL && node->displayList != NULL) {
        if (node->texture != D_801263A8->unknown18 || node->displayList != D_801263A8->unknown20) {
            texture = node->texture;
            if (node->material != NULL) {
                gSPDisplayList(D_800D0510++, ((SceneBoundPalette *)node->material)->displayList);
            } else {
                gDPSetTextureLUT(D_800D0510++, G_TT_NONE);
            }
            if (texture->size == 0) {
                if ((texture->width % D_80094B9C[0]) == 0) {
                    gDPSetTextureImage(D_800D0510++, texture->format, G_IM_SIZ_16b, 1, texture->image);
                } else {
                    gDPSetTextureImage(D_800D0510++, texture->format, G_IM_SIZ_8b, texture->width >> 1, texture->image);
                }
            } else if ((texture->width % D_80094B9C[texture->size]) == 0) {
                if (texture->size == 3) {
                    imageSize = 3;
                } else {
                    imageSize = 2;
                }
                gDPSetTextureImage(D_800D0510++, texture->format, imageSize, 1, texture->image);
            } else {
                gDPSetTextureImage(D_800D0510++, texture->format, texture->size, texture->width, texture->image);
            }
            gSPDisplayList(D_800D0510++, node->displayList);
        }
        D_801263A8->unknown18 = node->texture;
        D_801263A8->unknown1C = node->material;
        D_801263A8->unknown20 = node->displayList;
    }
}

void GeoRender_EnableTextureGeneration(SceneMaterialParameters *node) {
    void *texture;
    if (D_801263A8->unknown27 == 0) {
        texture = D_1000000;
        switch (node->textureVariant) {
        case 1:
            break;
        case 2:
            texture = D_10019D0;
            break;
        }
        gDPLoadTextureBlock(D_800D0510++, texture, G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 32, 0,
                           G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, 5, 5, 1, 1);
        gSPTexture(D_800D0510++, 0x1194, 0x1194, 0, G_TX_RENDERTILE, G_ON);
        gSPSetGeometryMode(D_800D0510++, G_TEXTURE_GEN);
        gSPClearGeometryMode(D_800D0510++, G_TEXTURE_GEN_LINEAR);
        gDPSetCombineMode(D_800D0510++, G_CC_MODULATEIDECALA, G_CC_PASS2);
        D_801263A8->unknown27 = 1;
    }
}

void GeoRender_SelectMaterialSlot(s16 slot) {
    if (slot == D_801263AC) {
        return;
    }
    D_801263A8->unknown08 = D_800D0510;
    gSPBranchList(D_800D0510++, NULL);
    D_801263AC = slot;
    D_801263A8 = &D_801261C8[D_801263AC];
    if (D_801263A8->unknown04 == NULL) {
        D_801263A8->unknown04 = D_800D0510;
    } else if (D_801263A8->unknown08 != NULL) {
        gSPBranchList((Gfx *)D_801263A8->unknown08, D_800D0510);
    }
}

/* Selects the environment map of the material being submitted: sets D_801261B0.textureVariant to the material's byte
 * unknown02 for texture formats 1-3, 7 and 0x84, otherwise to 0. GeoRender_SubmitMaterial then draws a material with a
 * nonzero variant through GeoRender_EnableTextureGeneration, which loads the 32x32 reflection texture D_1000000 (variant 1)
 * or D_10019D0 (variant 2) and turns on G_TEXTURE_GEN. Stadium 1's GeoRender_SelectEnvMapVariant tests format 6 instead of 7. */
void GeoRender_SelectEnvMapVariant(s16 arg0) {
    if (((arg0 > 0) && (arg0 < 4)) || (arg0 == 0x84) || (arg0 == 7)) {
        D_801261B0.textureVariant = D_801261B0.unknown02;
        return;
    }
    D_801261B0.textureVariant = 0;
}

/* Maps an opaque render layer to its translucent counterpart (1 -> 5, 2 -> 7, 3 -> 8, 4 -> 6) while the
 * material alpha level is below 0xFF; otherwise returns arg0. */
s16 GeoRender_ResolveRenderLayer(s16 arg0) {
    s16 value = arg0 & 0xF;
    s16 result = value;
    if (D_801261B0.level < 0xFF) {
        switch (value) {
        case 1: result = 5; break;
        case 2: result = 7; break;
        case 3: result = 8; break;
        case 4: result = 6; break;
        }
    }
    return result;
}

void GeoRender_SubmitMaterial(s16 format, Mtx *matrix) {
    if (D_800949A0 != 0 && !(D_801261A4 & 2) && D_801261B0.level > 0) {
        GeoRender_SelectEnvMapVariant(format);
        GeoRender_SelectMaterialSlot(GeoRender_ResolveRenderLayer(format));
        D_801261A8 = 0;
        if (D_801263A8->unknown00 == 0) {
            GeoRender_SetRenderMode();
            GeoRender_ApplyMaterialState();
            D_801263A8->unknown00 = 1;
        }
        if (D_801261B0.fogColor.rgba & 0xFF) {
            GeoRender_SetFogColor((&D_801261B0));
        } else {
            GeoRender_RestoreRenderMode((s32)(&D_801261B0));
        }
        if (D_801261B0.textureVariant != 0) {
            GeoRender_EnableTextureGeneration((&D_801261B0));
        } else {
            if (D_801263A8->unknown27 == 1) {
                GeoRender_ApplyMaterialState();
            }
            if (GeoRender_IsUntexturedMode(D_801261B0.mode)) {
                GeoRender_DisableTexture((s32)(&D_801261B0));
            } else {
                GeoRender_BindTexture((&D_801261B0));
            }
            GeoRender_SetPrimitiveColor((ScenePrimitiveColor *)(&D_801261B0));
            GeoRender_SetCombineTableEntry((u8 *)(&D_801261B0));
        }
        if (matrix != D_801263A8->unknown0C) {
            D_801263A8->unknown0C = matrix;
            gSPMatrix(D_800D0510++, (u32)matrix & 0x1FFFFFFF, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        }
    }
}

/* Calls display list `arg0` (translating fragment addresses) when geometry is
 * being drawn, then reapplies the material state when `arg1` is set. Same as
 * Stadium 1's GeoRender_SubmitDisplayList. */
void GeoRender_SubmitDisplayList(s32 arg0, s32 arg1) {
    if (D_800949A0 != 0 && !(D_801261A4 & 2) && D_801261B0.level > 0) {
        if (arg0 != 0) {
            if ((u32)arg0 >= 0x81000000U && (u32)arg0 < 0x90000000U) {
                Gfx *command = D_800D0510++;
                command->words.w0 = 0xDE000000;
                command->words.w1 = Memmap_GetFragmentVaddr((Gfx **)arg0);
            } else {
                Gfx *command = D_800D0510++;
                command->words.w1 = arg0;
                command->words.w0 = 0xDE000000;
            }
        }
        if (arg1 != 0) GeoRender_ApplyMaterialState();
    }
}

void GeoRender_SetMaterialParams(S1_Color_RGBA8_u32 color, u8 level, u32 flags) {
    D_801261B0.fogColor.rgba = color.rgba;
    D_801261B0.level = level;
    D_801261B0.unknown02 = flags;
}

void GeoRender_SetMaterialTexture(s32 arg0, S1_Color_RGBA8_u32 arg1, void *arg2, void *arg3, s32 arg4) {
    D_801261B0.mode = arg0;
    D_801261B0.primitiveColor.rgba = arg1.rgba;
    D_801261B0.texture = arg2;
    D_801261B0.material = arg3;
    D_801261B0.displayList = arg4;
}

void GeoRender_InitMaterialState(s32 mode, s32 flags) {
    s32 index;
    SceneMaterialState *entry = D_801261C8;
    gDPPipeSync(D_800D0510++);
    gDPSetCycleType(D_800D0510++, G_CYC_2CYCLE);
    if (mode & 1) {
        gSPSetGeometryMode(D_800D0510++, G_ZBUFFER);
    } else {
        gSPClearGeometryMode(D_800D0510++, G_ZBUFFER);
    }
    for (index = 0; index < 12; index++, entry++) {
        entry->unknown04 = NULL;
        entry->unknown08 = NULL;
        entry->unknown00 = 0;
        entry->unknown0C = NULL;
        entry->primitiveColor.rgba = 0xFFFFFFFF;
        entry->fogColor.rgba = 0xFFFFFF00;
        entry->unknown18 = NULL;
        entry->unknown1C = NULL;
        entry->unknown20 = NULL;
        entry->unknown24 = index;
        entry->combineMode = 0;
        entry->unknown27 = 0;
        entry->primitiveLevel = 0xFF;
    }
    D_801261B0.mode = 0;
    D_801261B0.level = 0xFF;
    D_801261B0.unknown02 = 0;
    D_801261B0.textureVariant = 0;
    D_801261B0.primitiveColor.rgba = 0xFFFFFFFF;
    D_801261B0.fogColor.rgba = 0xFFFFFF00;
    D_801261B0.texture = NULL;
    D_801261B0.material = NULL;
    D_801261B0.displayList = NULL;
    D_801261A0 = mode;
    D_801261A4 = flags;
    D_801261C8[0].unknown04 = D_800D0510;
    D_801263AC = 0;
    D_801263A8 = D_801261C8;
    D_800949A0 = 1;
}

void GeoRender_FlushMaterialSlots(void) {
    s32 slot = 0;
    Gfx *branch;
    s32 next;
    GeoRender_SelectMaterialSlot(11);
    if (D_801261C8[0].unknown08 != NULL) {
        while (slot < 11) {
            next = slot + 1;
            branch = D_801261C8[slot].unknown08;
            slot++;
            while (D_801261C8[next].unknown04 == NULL) {
                next = slot + 1;
                slot++;
            }
            gSPBranchList(branch, D_801261C8[slot].unknown04);
        }
    }
    GeoRender_ApplyMaterialState();
    if (D_801261A0 & 1) {
        gSPClearGeometryMode(D_800D0510++, G_ZBUFFER);
    }
    D_800949A0 = 0;
}

