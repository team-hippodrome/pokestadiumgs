#include "global.h"
#include "fragment79.h"
#include "40600.h"
#include "geo.h"

extern unk_D_841833E0 sBattleStageBaseLights[];

// Same code as func_82905830 in fragment67_3422F0.c, on this file's tables: copies the
// first color (bytes 0-2) of the 12-byte sBattleStageBaseLights row sBattleStageIndex into node bytes
// 0x18-0x1A, scaled by the first tint in sBattleStageLightTints unless that tint is white, and
// offsets the angles from Vec3f_CalculateDistanceAngles into node halfwords 0x1C/0x1E.
//@src/fragments/67/fragment67_3422F0.c
s32 BattleStage_PrimaryLightCallback(s32 arg0, SceneDirectionalLight *arg1) {
    s16 white = 0xFF;
    s16 pitch_bias = DEG_TO_BINANG(45);
    s16 yaw_bias = DEG_TO_BINANG(45);
    s16 sp30;
    s16 sp2E;
    s16 sp2C;

    if (arg0 == 0) {
        arg1->color.r = sBattleStageBaseLights[sBattleStageIndex].unk_00[0].r;
        arg1->color.g = sBattleStageBaseLights[sBattleStageIndex].unk_00[0].g;
        arg1->color.b = sBattleStageBaseLights[sBattleStageIndex].unk_00[0].b;
    }
    if (arg0 == 2) {
        if ((sBattleStageLightTints.tints->r & sBattleStageLightTints.tints->g & sBattleStageLightTints.tints->b) == white) {
            arg1->color.r = sBattleStageBaseLights[sBattleStageIndex].unk_00[0].r;
            arg1->color.g = sBattleStageBaseLights[sBattleStageIndex].unk_00[0].g;
            arg1->color.b = sBattleStageBaseLights[sBattleStageIndex].unk_00[0].b;
        } else {
            arg1->color.r = (sBattleStageLightTints.tints[0].r * sBattleStageBaseLights[sBattleStageIndex].unk_00[0].r) / 255;
            arg1->color.g = (sBattleStageLightTints.tints[0].g * sBattleStageBaseLights[sBattleStageIndex].unk_00[0].g) / 255;
            arg1->color.b = (sBattleStageLightTints.tints[0].b * sBattleStageBaseLights[sBattleStageIndex].unk_00[0].b) / 255;
        }
        Vec3f_CalculateDistanceAngles(&D_80094908->unk_60.at, &D_80094908->unk_60.eye, &sp30, &sp2E, &sp2C);
        arg1->pitch = sp2E + pitch_bias;
        arg1->yaw = sp2C - yaw_bias;
    }
    return 0;
}

// Same code as BattleStage_PrimaryLightCallback for the second color (row bytes 4-6) and the second tint;
// the halfword at 0x1C is -0x2000 minus the angle and the one at 0x1E adds 24576.
s32 BattleStage_SecondaryLightCallback(s32 arg0, SceneDirectionalLight *arg1) {
    s16 white = 0xFF;
    s16 pitch_bias = DEG_TO_BINANG(45);
    s16 yaw_bias = 24576;
    s16 sp30;
    s16 sp2E;
    s16 sp2C;

    if (arg0 == 0) {
        arg1->color.r = sBattleStageBaseLights[sBattleStageIndex].unk_00[1].r;
        arg1->color.g = sBattleStageBaseLights[sBattleStageIndex].unk_00[1].g;
        arg1->color.b = sBattleStageBaseLights[sBattleStageIndex].unk_00[1].b;
    }
    if (arg0 == 2) {
        if (((sBattleStageLightTints.tints + 1)->r & (sBattleStageLightTints.tints + 1)->g & (sBattleStageLightTints.tints + 1)->b) == white) {
            arg1->color.r = sBattleStageBaseLights[sBattleStageIndex].unk_00[1].r;
            arg1->color.g = sBattleStageBaseLights[sBattleStageIndex].unk_00[1].g;
            arg1->color.b = sBattleStageBaseLights[sBattleStageIndex].unk_00[1].b;
        } else {
            arg1->color.r = (sBattleStageLightTints.tints[1].r * sBattleStageBaseLights[sBattleStageIndex].unk_00[1].r) / 255;
            arg1->color.g = (sBattleStageLightTints.tints[1].g * sBattleStageBaseLights[sBattleStageIndex].unk_00[1].g) / 255;
            arg1->color.b = (sBattleStageLightTints.tints[1].b * sBattleStageBaseLights[sBattleStageIndex].unk_00[1].b) / 255;
        }
        Vec3f_CalculateDistanceAngles(&D_80094908->unk_60.at, &D_80094908->unk_60.eye, &sp30, &sp2E, &sp2C);
        arg1->pitch = -pitch_bias - sp2E;
        arg1->yaw = sp2C + yaw_bias;
    }
    return 0;
}

// Geo layout callback (command 0x08 in sBattleMainGeoLayout): copies the RGB color of
// table entry sBattleStageIndex (set by BattleStage_InitMainSceneGraph) into the node.
// With arg0 == 2 the color is scaled by sBattleStageLightTints's color unless that is white.
s32 BattleStage_AmbientLightCallback(s32 arg0, unk_func_8410A074 *node) {
    if (arg0 == 0) {
        node->color.r = sBattleStageBaseLights[sBattleStageIndex].r;
        node->color.g = sBattleStageBaseLights[sBattleStageIndex].g;
        node->color.b = sBattleStageBaseLights[sBattleStageIndex].b;
    }
    if (arg0 == 2) {
        if ((sBattleStageLightTints.r & sBattleStageLightTints.g & sBattleStageLightTints.b) == 0xFF) {
            node->color.r = sBattleStageBaseLights[sBattleStageIndex].r;
            node->color.g = sBattleStageBaseLights[sBattleStageIndex].g;
            node->color.b = sBattleStageBaseLights[sBattleStageIndex].b;
        } else {
            node->color.r = (sBattleStageBaseLights[sBattleStageIndex].r * sBattleStageLightTints.r) / 255;
            node->color.g = (sBattleStageBaseLights[sBattleStageIndex].g * sBattleStageLightTints.g) / 255;
            node->color.b = (sBattleStageBaseLights[sBattleStageIndex].b * sBattleStageLightTints.b) / 255;
        }
    }
    return 0;
}
/* No-op geo layout callback returning 0 before stage geometry traversal. */
s32 BattleStage_GeoNoopCallback(u8 *arg0, s32 arg1) { return 0; }

/* Geo layout callback for the secondary split-screen camera that sets the active render layer D_80094910->unk_18 to 3 on event 2. */
s32 BattleStage_BeginSecondaryPassCallback(s32 arg0, s32 arg1) {
    S1_unk_D_86002F34_alt1 *ptr = D_80094910;
    if (arg0 == 2) {
        ptr->unk_18 = 3;
    }
    return 0;
}

/* Geo layout callback for the secondary split-screen camera that restores the active render layer D_80094910->unk_18 to 0 on event 2. */
s32 BattleStage_EndSecondaryPassCallback(s32 arg0, s32 arg1) {
    S1_unk_D_86002F34_alt1 *ptr = D_80094910;
    if (arg0 == 2) {
        ptr->unk_18 = 0;
    }
    return 0;
}

/* Alpha-blends an RGBA5551 backdrop fill color toward D_80128C5C by D_80128C5C.a and repacks it with alpha bit 1. */
s32 BattleStage_BlendBackdropColor16(u16 arg0) {
    u8 alpha;
    s32 r;
    s32 g;
    s32 b;
    r = (arg0 >> 11) & 0x1F;
    g = (arg0 >> 6) & 0x1F;
    b = (arg0 >> 1) & 0x1F;
    alpha = D_80128C5C.a;
    if (alpha) {
        r = (((((r * 8) + (r >> 2)) * (0xFF - alpha)) + (D_80128C5C.r * alpha)) / 255) >> 3;
        g = (((((g * 8) + (g >> 2)) * (0xFF - alpha)) + (D_80128C5C.g * alpha)) / 255) >> 3;
        b = (((((b * 8) + (b >> 2)) * (0xFF - alpha)) + (D_80128C5C.b * alpha)) / 255) >> 3;
    }
    return ((((r << 11) | (g << 6)) | (b << 1)) | 1) & 0xFFFF;
}

extern void GfxImage_ClearDepthRectangle(u8 *, s32, s32, s32, s32);
extern void GfxImage_FillCurrent(u8 *, s32);
/* Clears the battle viewport according to stage backdrop descriptor sBattleStageBackdrop: clears depth (0), fills black (-1 or >= 0x10000), or fills blended RGBA5551 color. */
void BattleStage_DrawBackdrop(void) {
    s32 value = sBattleStageBackdrop;
    if (value == 0) {
        GfxImage_ClearDepthRectangle(&D_800D0510, 0, 0, 0x140, 0xF0);
    } else if (value == -1) {
        GfxImage_FillCurrent(&D_800D0510, 1);
    } else if ((u32)value < 0x10000) {
        s32 converted = BattleStage_BlendBackdropColor16(value);
        GfxImage_FillCurrent(&D_800D0510, converted & 0xFFFF);
    } else {
        GfxImage_FillCurrent(&D_800D0510, 1);
    }
}
/* Sets the uniform stage geometry scale D_80128C54[1] (D_80128C58) applied by stage model callback func_81003768. */
void BattleStage_SetStageScale(f32 arg0) { D_80128C54[1] = arg0; }

/* Sets the RGBA stage fog/backdrop blend color D_80128C5C (at D_80128C54 + 8) used for backdrop tinting and stage model fog blending. */
void BattleStage_SetBackdropBlendColor(u8 arg0, u8 arg1, u8 arg2, u8 arg3) { volatile u8 *state; state = (volatile u8 *)D_80128C54; state += 8; state[0] = arg0; state[1] = arg1; state[2] = arg2; state[3] = arg3; }
/* Stores the stage index, resets backdrop blend color and stage scale, queries stage geometry and backdrop from callback arg2, and builds the primary scene graph sBattleMainSceneGraphRoot. */
void BattleStage_InitMainSceneGraph(s32 arg0, s32 arg1, s32 (*arg2)(s32, s32)) {
    sBattleStageIndex = arg0;
    BattleStage_SetBackdropBlendColor(0xFF, 0xFF, 0xFF, 0);
    BattleStage_SetStageScale(1.0f);
    sBattleStageGeoLayoutPtr = arg2(0, 0);
    sBattleMainSceneGraphRoot = process_geo_layout(arg1, sBattleMainGeoLayout);
    sBattleStageBackdrop = arg2(1, 0);
}

/* Builds the secondary split-screen battle scene graph sBattleSplitSceneGraphRoot from geo layout sBattleSplitGeoLayout. */
void BattleStage_InitSecondarySceneGraph(s32 arg0, s32 arg1, s32 arg2) {
    sBattleSplitSceneGraphRoot = process_geo_layout(arg1, sBattleSplitGeoLayout);
}
