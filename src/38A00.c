#include "229E0.h"


void GeoNode_Init(S1_GraphNode* arg0, u8 arg1) {
    if (arg0 != NULL) {
        arg0->unk_00 = arg1;
        arg0->unk_01 = 0x11;
        arg0->unk_02 = 0;
        arg0->unk_03 = 0;
        arg0->unk_04 = arg0;
        arg0->unk_08 = arg0;
        arg0->unk_0C = NULL;
        arg0->unk_10 = NULL;
        arg0->unk_14 = NULL;
    }
}

/* Sets a node's callback (relocated to its loaded address) and user data, then
 * calls the callback with event 0. Same as Stadium 1's GeoNode_SetCallback. */
void GeoNode_SetCallback(S1_GraphNode* arg0, S1_func_D_86002F34_000_010 arg1, void* arg2) {
    if (arg1 != NULL) {
        arg1 = Util_ConvertAddrToVirtAddr(arg1);
    }

    if (arg0 != NULL) {
        arg0->unk_14 = arg2;
        arg0->unk_10 = arg1;
        if (arg1 != NULL) {
            arg1(0, arg0);
        }
    }
}

S1_GraphNode* GeoNode_CreateContainer(S1_MainPoolState* arg0, S1_GraphNode* arg1) { if (arg0 != NULL) { arg1 = MainPool_AllocAligned(arg0, sizeof(S1_GraphNode), 4); } if (arg1 != NULL) { GeoNode_Init(arg1, 0); } return arg1; }

S1_unk_D_86002F34_alt2* GeoNode_CreateWithReference(S1_MainPoolState* arg0, S1_unk_D_86002F34_alt2* arg1, S1_GraphNode* arg2) {
    if (arg0 != NULL) {
        arg1 = MainPool_AllocAligned(arg0, sizeof(S1_unk_D_86002F34_alt2), 4);
    }

    if (arg1 != NULL) {
        arg1->unk_18 = arg2;
        GeoNode_Init(arg1, 1);
    }

    return arg1;
}

S1_unk_D_86002F34_00C *GeoNode_CreateCamera(S1_MainPoolState *pool, S1_unk_D_86002F34_00C *node, s16 x, s16 y, s16 width, s16 height) {
    if (pool != NULL) {
        node = MainPool_AllocAligned(pool, sizeof(S1_unk_D_86002F34_00C), 4);
    }
    if (node != NULL) {
        GeoCamera_SetViewport(node, x, y, width, height);
        GeoCamera_SetPerspective(node, 30.0f, 100.0f, 12800.0f);
        GeoCamera_SetEyeAtUp(node, 0.0f, 512.0f, 4096.0f, 0.0f, 0.0f, 0.0f, 0);
        GeoCamera_SetBackground(node, 2, 0, 0, 0, 0);
        GeoNode_Init((void *)node, 2);
    }
    return node;
}

S1_unk_D_86002F34_alt13* GeoNode_CreateType3(S1_MemoryBlock* arg0, S1_unk_D_86002F34_alt13* arg1, s16 arg2) {
    if (arg0 != NULL) {
        arg1 = MainPool_AllocAligned(arg0, sizeof(S1_unk_D_86002F34_alt13), 4);
    }

    if (arg1 != NULL) {
        arg1->unk_18 = arg2;
        GeoNode_Init(arg1, 3);
    }

    return arg1;
}

S1_unk_D_86002F34_alt1* GeoNode_CreateType4(S1_MemoryBlock* arg0, S1_unk_D_86002F34_alt1* arg1, s16 arg2) {
    if (arg0 != NULL) {
        arg1 = MainPool_AllocAligned(arg0, sizeof(S1_unk_D_86002F34_alt1), 4);
    }

    if (arg1 != NULL) {
        arg1->unk_18 = arg2;
        arg1->unk_1A = 0;
        GeoNode_Init(arg1, 4);
    }

    return arg1;
}

/* Allocates an orthographic projection node (type 5). Same as Stadium 1's
 * GeoNode_CreateOrtho. */
S1_GraphNode *GeoNode_CreateOrtho(S1_MainPoolState *arg0, S1_GraphNode *arg1, s16 arg2) {
    if (arg0 != NULL) {
        arg1 = MainPool_AllocAligned(arg0, 0x18, 4);
    }
    if (arg1 != NULL) {
        GeoNode_Init(arg1, 5U);
        arg1->unk_02 = arg1->unk_02 | (arg2 & 7);
    }
    return arg1;
}

/* Allocates a perspective projection node (type 6). Same as Stadium 1's
 * GeoNode_CreatePerspective. */
S1_GraphNode *GeoNode_CreatePerspective(S1_MainPoolState *arg0, S1_GraphNode *arg1, s16 arg2) {
    if (arg0 != NULL) {
        arg1 = MainPool_AllocAligned(arg0, 0x18, 4);
    }
    if (arg1 != NULL) {
        GeoNode_Init(arg1, 6);
        arg1->unk_02 = arg1->unk_02 | (arg2 & 7);
    }
    return arg1;
}

S1_unk_D_86002F34_alt16* GeoNode_CreateBackground(S1_MainPoolState* arg0, S1_unk_D_86002F34_alt16* arg1, u8 arg2, u8 arg3, u8 arg4) {
    u32 temp_v0;

    if (arg0 != NULL) {
        arg1 = MainPool_AllocAligned(arg0, sizeof(S1_unk_D_86002F34_alt16), 4);
    }

    if (arg1 != NULL) {
        temp_v0 = ((arg2 >> 3) << 0xB) | ((arg3 >> 3) << 6) | ((arg4 >> 3) << 1) | 1;
        arg1->unk_18 = (temp_v0 << 0x10) | temp_v0;
        GeoNode_Init(arg1, 7);
    }
    return arg1;
}

/* Allocates a clear-depth node (type 8). Same as Stadium 1's
 * GeoNode_CreateClearDepth. */
s32 GeoNode_CreateClearDepth(s32 arg0, s32 arg1) {
    s32 var_a2;

    var_a2 = arg1;
    if (arg0 != 0) {
        var_a2 = (s32)(u32)MainPool_AllocAligned((void *)(u32)arg0, 0x18, 4);
    }
    if (var_a2 != 0) {
        arg1 = var_a2;
        GeoNode_Init((S1_GraphNode *) var_a2, 8U);
        var_a2 = arg1;
    }
    return var_a2;
}

S1_unk_D_8690A610* GeoNode_CreateFog(s32 arg0, S1_unk_D_8690A610* arg1, s16 arg2, s16 arg3, u8 r, u8 g, u8 b, u8 a) {
    if (arg0 != 0) {
        arg1 = MainPool_AllocAligned((void *)(u32)arg0, sizeof(S1_unk_D_8690A610), 4);
    }

    if (arg1 != NULL) {
        arg1->unk_18.fogNear = arg2;
        arg1->unk_18.fogFar = arg3;
        arg1->unk_18.fogColor.rgba = (r << 0x18) | (g << 0x10) | (b << 8) | a;
        GeoNode_Init(arg1, 0xA);
    }

    return arg1;
}

void *GeoNode_CreateLight(S1_MainPoolState *pool, void *storage, s16 pitch, s16 yaw, u8 red, u8 green, u8 blue, u8 alpha) {
    SceneDirectionalLight *light;
    if (pool != NULL) {
        storage = MainPool_AllocAligned(pool, sizeof(SceneDirectionalLight), 4);
    }
    light = storage;
    if (light != NULL) {
        light->color.r = red;
        light->color.g = green;
        light->color.b = blue;
        light->color.a = alpha;
        light->pitch = pitch;
        light->yaw = yaw;
        light->direction = D_800948DC;
        light->red = 0;
        light->green = 0;
        light->blue = 0;
        light->overrideDirection = 0;
        GeoNode_Init((S1_GraphNode *)light, 0xB);
    }
    return light;
}

/* Turns directional light node arg0 into a point light: sets its position to arg1, the constant, linear and quadratic
 * attenuation bytes that Geo_NodeLight writes into the point light (Light_t kc, kl, kq) to arg2, arg3 and arg4, and sets
 * overrideDirection, which makes Geo_NodeLight emit a point light. GeoLight_SetDirection switches it back. My Room sets
 * its lights of kinds 19-21 with it.
 * pj64 (Dec 20 hunt on a382167): hit entering My Room at 20:15 (evening lamp hours 19:00-21:59), called from Fragment13_UpdateSceneLightNode+0x74. */
void GeoLight_SetPointLight(SceneDirectionalLight *arg0, S1_Vec3s *arg1, u8 arg2, u8 arg3, u8 arg4) {
    if (arg0 != NULL) {
        arg0->direction = *arg1;
        arg0->red = arg2;
        arg0->green = arg3;
        arg0->blue = arg4;
        arg0->overrideDirection = 1;
    }
}

/* Sets a directional light's pitch and yaw and clears its direction override. */
void GeoLight_SetDirection(SceneDirectionalLight *arg0, s16 arg1, s16 arg2) {
    if (arg0 != NULL) {
        arg0->pitch = arg1;
        arg0->yaw = arg2;
        arg0->overrideDirection = 0;
    }
}

S1_unk_D_86002F34_alt19* GeoNode_CreateAmbientLight(S1_MainPoolState* arg0, S1_unk_D_86002F34_alt19* arg1, u8 r, u8 g, u8 b) {
    if (arg0 != NULL) {
        arg1 = MainPool_AllocAligned(arg0, sizeof(S1_unk_D_86002F34_alt19), 4);
    }

    if (arg1 != NULL) {
        arg1->r = r;
        arg1->g = g;
        arg1->b = b;
        GeoNode_Init(arg1, 0xD);
    }

    return arg1;
}

/* Allocates an update-lights node (type 0x1D, drawn by Geo_NodeUpdateLights).
 * pj64 (Dec 20 hunt on a382167): hit in Title Screen attract demo and during Debug Model Viewer 281-model sweep, called from geo_layout_cmd_29+0x10. */
s32 GeoNode_CreateUpdateLights(s32 arg0, s32 arg1) {
    s32 var_a2;

    var_a2 = arg1;
    if (arg0 != 0) {
        var_a2 = (s32)(u32)MainPool_AllocAligned((void *)(u32)arg0, 0x18, 4);
    }
    if (var_a2 != 0) {
        arg1 = var_a2;
        GeoNode_Init((S1_GraphNode *) var_a2, 0x1DU);
        var_a2 = arg1;
    }
    return var_a2;
}

/* Allocates a model context node (type 0xE, drawn by Geo_NodeModelContext): texture and material table
 * pointers (+0x18, +0x1C, +0x20), their counts and flags (+0x24..+0x28). Built by geo layout command 0x17. */
S1_GraphNode *GeoNode_CreateModelContext(void *arg0, S1_GraphNode *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, u16 arg8) {
    S1_GraphNode *new_var;
    u8 *new_var2;
    if (arg0 != 0) {
        arg1 = MainPool_AllocAligned(arg0, 0x30, 4);
    }
    if (arg1 != 0) {
        ((s32 *)(((u8 *)arg1) + 0x18))[0] = arg3;
        ((s32 *)(((u8 *)arg1) + 0x1C))[0] = arg5;
        ((s32 *)(((u8 *)arg1) + 0x20))[0] = arg7;
        ((u8 *)arg1)[0x24] = (u8)arg2;
        ((u8 *)arg1)[0x25] = (u8)arg4;
        ((u16 *)(((u8 *)arg1) + 0x26))[0] = (u16)arg6;
        new_var2 = (u8 *)arg1;
        ((u16 *)(((u8 *)arg1) + 0x28))[0] = arg8;
        ((s32 *)(new_var2 + 0x2C))[0] = 0;
        GeoNode_Init(arg1, 0xE);
    }
    if (1) {
        new_var = arg1;
    }
    return new_var;
}

S1_unk_D_86002F34_alt12* GeoNode_CreateShadow(S1_MainPoolState* arg0, S1_unk_D_86002F34_alt12* arg1, s16 arg2, s16 arg3, s16 arg4,
                                    s16 arg5) {
    if (arg0 != NULL) {
        arg1 = MainPool_AllocAligned(arg0, sizeof(S1_unk_D_86002F34_alt12), 4);
    }

    if (arg1 != NULL) {
        arg1->unk_18 = arg2;
        arg1->unk_1A = arg3;
        arg1->unk_1C = arg4;
        arg1->unk_1E = arg5;
        GeoNode_Init(arg1, 0xF);
    }

    return arg1;
}

S1_unk_D_86002F34_alt20* GeoNode_CreateCullDistance(S1_MainPoolState* arg0, S1_unk_D_86002F34_alt20* arg1, s16 arg2, s16 arg3) {
    if (arg0 != NULL) {
        arg1 = MainPool_AllocAligned(arg0, sizeof(S1_unk_D_86002F34_alt20), 4);
    }

    if (arg1 != NULL) {
        arg1->unk_18 = arg2;
        arg1->unk_1A = arg3;
        GeoNode_Init(arg1, 0x10);
    }

    return arg1;
}

S1_unk_D_86002F34_alt21* GeoNode_CreateSwitchCase(S1_MainPoolState* arg0, S1_unk_D_86002F34_alt21* arg1, s16 arg2, s16 arg3) {
    if (arg0 != NULL) {
        arg1 = MainPool_AllocAligned(arg0, sizeof(S1_unk_D_86002F34_alt21), 4);
    }

    if (arg1 != NULL) {
        arg1->unk_18 = arg2;
        arg1->unk_1A = arg3;
        GeoNode_Init(arg1, 0x11);
    }

    return arg1;
}

S1_unk_D_86002F34_alt5* GeoNode_CreateTranslateRotate(S1_MainPoolState* arg0, S1_unk_D_86002F34_alt5* arg1, S1_Vec3f* arg2, S1_Vec3s* arg3) {
    if (arg0 != NULL) {
        arg1 = MainPool_AllocAligned(arg0, sizeof(S1_unk_D_86002F34_alt5), 4);
    }

    if (arg1 != NULL) {
        arg1->unk_18 = *arg2;
        arg1->unk_24 = *arg3;
        GeoNode_Init(arg1, 0x12);
    }

    return arg1;
}

/* Allocates a scale node (type 0x13, drawn by Geo_NodeScale) with scale factors *arg2. */
S1_unk_D_86002F34_alt22* GeoNode_CreateScale(S1_MainPoolState* arg0, S1_unk_D_86002F34_alt22* arg1, S1_Vec3f* arg2) {
    if (arg0 != NULL) {
        arg1 = MainPool_AllocAligned(arg0, sizeof(S1_unk_D_86002F34_alt22), 4);
    }

    if (arg1 != NULL) {
        arg1->unk_18 = *arg2;
        GeoNode_Init(arg1, 0x13);
    }

    return arg1;
}

S1_unk_D_86002F34_alt6* GeoNode_CreateAnimatedPart(S1_MainPoolState* arg0, S1_unk_D_86002F34_alt6* arg1, s16 arg2, s16 arg3, s16 arg4,
                                   S1_Vec3s* arg5, S1_Vec3s* arg6, S1_Vec3f* arg7) {
    if (arg0 != NULL) {
        arg1 = MainPool_AllocAligned(arg0, sizeof(S1_unk_D_86002F34_alt6), 4);
    }

    if (arg1 != NULL) {
        arg1->unk_18 = *arg5;
        arg1->unk_1E = *arg6;
        arg1->unk_24 = *arg7;
        arg1->unk_30 = arg2;
        arg1->unk_31 = arg3;
        arg1->unk_32 = arg4;
        GeoNode_Init(arg1, 0x14);
    }

    return arg1;
}

S1_unk_D_86002F34_alt7* GeoNode_CreateDisplayListPart(S1_MainPoolState* arg0, S1_unk_D_86002F34_alt7* arg1, s32 arg2, Gfx* arg3, s16 arg4) {
    if (arg0 != NULL) {
        arg1 = MainPool_AllocAligned(arg0, sizeof(S1_unk_D_86002F34_alt7), 4);
    }

    if (arg1 != NULL) {
        arg1->unk_18 = arg3;
        arg1->unk_1C = arg4;
        GeoNode_Init(arg1, 0x15);
        arg1->unk_00.unk_03 = arg2;
    }

    return arg1;
}

S1_unk_D_86002F58_004_000 *GeoNode_CreateModelPart(S1_MainPoolState *pool, void *storage, s16 model, S1_Vec3f *position, S1_Vec3s *rotation, S1_Vec3f *scale) {
    if (pool != NULL) storage = MainPool_AllocAligned(pool, 0x168, 4);
    if (storage != NULL) {
        S1_unk_D_86002F58_004_000 *node = storage;
        node->animType = 0;
        node->modelId = model;
        node->unk_024 = *position;
        node->unk_030 = *scale;
        node->unk_01E = *rotation;
        node->materialAlpha = 0xFF;
        node->textureMode = 0;
        node->unk_0A0.rgba = 0xFFFFFF00U;
        node->unk_03C.rgba = 0xFFFFFF00U;
        node->poolIndex = 0;
        node->unk_040.unk_00 = 0;
        node->unk_040.unk_04 = NULL;
        node->unk_040.unk_08 = 0;
        node->unk_040.unk_0C = 0x10000;
        node->unk_040.unk_12 = 0;
        node->unk_054.unk_00 = 0;
        node->unk_054.unk_02 = 0;
        node->unk_054.unk_04 = NULL;
        node->unk_054.unk_08 = 0;
        node->unk_054.unk_0A = 0;
        GeoNode_Init((S1_GraphNode *)node, 0x16);
        node->unk_000.unk_02 |= 0x60;
    }
    return storage;
}

/* Allocates a display list node with its own matrix (type 0x17), copying
 * `matrix` or using the identity when it is NULL. Same as Stadium 1's
 * GeoNode_CreateDisplayListMatrix.
 * Unreachable in US: only called by GeoNode_CreateDisplayListMatrixFromTransform, which has no static callers. */
void *GeoNode_CreateDisplayListMatrix(s32 arg0, s32 arg1, s32 arg2, s32 arg3, void *arg4) {
    if (arg0 != 0) {
        arg1 = (s32) MainPool_AllocAligned((void *) arg0, sizeof(S1_unk_D_86002F34_alt8), 4);
    }
    if (arg1 != 0) {
        ((S1_unk_D_86002F34_alt8 *) arg1)->unk_18 = (Gfx *) arg3;
        if (arg4 == NULL) {
            MtxF_Identity((f32 *) &((S1_unk_D_86002F34_alt8 *) arg1)->unk_1C);
        } else {
            MtxF_Copy((u32 *) &((S1_unk_D_86002F34_alt8 *) arg1)->unk_1C, (u32 *) arg4);
        }
        GeoNode_Init((S1_GraphNode *) arg1, 0x17);
        ((S1_unk_D_86002F34_alt8 *) arg1)->unk_00.unk_03 = (u8) arg2;
    }
    return (void *) arg1;
}

void *GeoNode_CreateDisplayListMatrixFromTransform(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    f32 temp[4][4];
    MtxF_SetRotationTranslationF(temp, (Vec3f *)arg4, (Vec3s *)arg5);
    GeoNode_CreateDisplayListMatrix(arg0, arg1, arg2, arg3, temp);
}

/* Allocates a camera-facing billboard node (type 0x18, drawn by Geo_NodeBillboard) for display list arg3. */
S1_unk_D_86002F34_alt9* GeoNode_CreateBillboard(S1_MainPoolState* arg0, S1_unk_D_86002F34_alt9* arg1, s32 arg2, Gfx* arg3, S1_Vec3f* arg4,
                                   f32 arg5) {
    if (arg0 != NULL) {
        arg1 = MainPool_AllocAligned(arg0, sizeof(S1_unk_D_86002F34_alt9), 4);
    }

    if (arg1 != NULL) {
        arg1->unk_1C = *arg4;
        arg1->unk_28 = arg5;
        arg1->unk_18 = arg3;
        GeoNode_Init(arg1, 0x18);
        arg1->unk_00.unk_03 = arg2;
    }

    return arg1;
}

S1_unk_func_80011B94* GeoNode_CreateDisplayList(S1_MainPoolState* arg0, S1_unk_func_80011B94* arg1, s32 arg2, Gfx* arg3) {
    if (arg0 != NULL) {
        arg1 = MainPool_AllocAligned(arg0, sizeof(S1_unk_func_80011B94), 4);
    }

    if (arg1 != NULL) {
        arg1->displayList = arg3;
        GeoNode_Init(arg1, 0x19);
        arg1->unk_00.unk_03 = arg2;
    }

    return arg1;
}

S1_unk_D_86002F34_alt10* GeoNode_CreateShadowTexture(S1_MainPoolState* arg0, S1_unk_D_86002F34_alt10* arg1, s16 arg2, s16 arg3, Gfx* arg4,
                                    s16 arg5, s16 arg6, u8 r, u8 g, u8 b, u8 a) {
    if (arg0 != NULL) {
        arg1 = MainPool_AllocAligned(arg0, sizeof(S1_unk_D_86002F34_alt10), 4);
    }

    if (arg1 != NULL) {
        arg1->unk_22 = arg2;
        arg1->unk_20 = arg3;
        arg1->unk_18 = arg4;
        arg1->unk_1C = arg5;
        arg1->unk_1E = arg6;
        arg1->unk_24.rgba = (r << 0x18) | (g << 0x10) | (b << 8) | a;
        GeoNode_Init(arg1, 0x1A);
    }

    return arg1;
}

S1_unk_D_86002F34_alt23* GeoNode_CreateAnchor(S1_MainPoolState* arg0, S1_unk_D_86002F34_alt23* arg1, s16 arg2) {
    if (arg0 != NULL) {
        arg1 = MainPool_AllocAligned(arg0, sizeof(S1_unk_D_86002F34_alt23), 4);
    }

    if (arg1 != NULL) {
        arg1->unk_18 = arg2;
        GeoNode_Init(arg1, 0x1B);
    }

    return arg1;
}

S1_unk_D_86002F34_alt24* GeoNode_CreateGroup(S1_MainPoolState* arg0, S1_unk_D_86002F34_alt24* arg1, s32 arg2, s16 arg3, s16 arg4,
                                    s16 arg5, s16 arg6, s16 arg7, s16 arg8, s32 arg9, u8 r, u8 g, u8 b, u8 a) {
    if (arg0 != NULL) {
        arg1 = MainPool_AllocAligned(arg0, sizeof(S1_unk_D_86002F34_alt24), 4);
    }

    if (arg1 != NULL) {
        arg1->unk_1C = arg3;
        arg1->unk_1E = arg4;
        arg1->unk_20 = arg5;
        arg1->unk_22 = arg6;
        arg1->unk_18 = arg7;
        arg1->unk_1A = arg8;
        arg1->unk_24 = arg9;
        arg1->unk_28.rgba = (r << 0x18) | (g << 0x10) | (b << 8) | a;
        GeoNode_Init(arg1, 0x1C);
        arg1->unk_00.unk_03 = arg2;
    }

    return arg1;
}

void GeoCamera_SetViewport(S1_unk_D_86002F34_00C* arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {
    arg0->unk_18.x = arg1;
    arg0->unk_18.y = arg2;
    arg0->unk_18.width = arg3;
    arg0->unk_18.height = arg4;

    arg0->unk_40.l = -arg3 * 0.5f;
    arg0->unk_40.r = arg3 * 0.5f;
    arg0->unk_40.t = arg4 * 0.5f;
    arg0->unk_40.b = -arg4 * 0.5f;
    arg0->unk_40.n = -2.0f;
    arg0->unk_40.f = 2.0f;
    arg0->unk_40.scale = 1.0f;
}

void GeoCamera_SetPerspective(S1_unk_D_86002F34_00C* arg0, f32 arg1, f32 arg2, f32 arg3) {
    arg0->unk_24.aspect = (f32)arg0->unk_18.width / arg0->unk_18.height;
    arg0->unk_24.fovy = arg1;
    arg0->unk_24.near = arg2;
    arg0->unk_24.far = arg3;
    arg0->unk_24.scale = 1.0f;
}

/* Sets the camera's eye and look-at points and an up vector rolled by `roll`
 * around the view direction. Same as Stadium 1's GeoCamera_SetEyeAtUp. */
void GeoCamera_SetEyeAtUp(S1_unk_D_86002F34_00C *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, u16 arg7) {
    f32 inv = (f32)(-1.0 / sqrtf((arg4 - arg1) * (arg4 - arg1) + (arg6 - arg3) * (arg6 - arg3)));
    f32 sx = (arg4 - arg1) * inv;
    f32 sz = (arg6 - arg3) * inv;
    S1_unk_D_86002F34_00C_060 *ptr = &arg0->unk_60;
    Vec3f_SetComponentsDuplicate(&arg0->unk_60.eye, arg1, arg2, arg3);
    Vec3f_SetComponentsDuplicate(&ptr->at, arg4, arg5, arg6);
    Vec3f_SetComponentsDuplicate(&ptr->up, D_80087E50[arg7 >> 4] * sz, D_80088E50[arg7 >> 4], -D_80087E50[arg7 >> 4] * sx);
}

void GeoCamera_SetBackground(S1_unk_D_86002F34_00C* arg0, s16 arg1, s16 arg2, u8 arg3, u8 arg4, u8 arg5) {
    S1_unk_D_86002F34_00C_0CC* ptr = &arg0->unk_CC;

    if (arg2 < 2) {
        if ((arg1 == 2) || (arg1 == 4)) {
            ptr->unk_00 = 0;
        } else {
            ptr->unk_00 = 1;
        }
    } else {
        ptr->unk_00 = arg1;
        ptr->unk_08 = arg2;
        ptr->unk_0A = 1;
        ptr->color.r = arg3;
        ptr->color.g = arg4;
        ptr->color.b = arg5;
    }
}

/* Appends node arg1 to the end of node arg0's circular child list (unk_0C first child, unk_04 previous and unk_08 next
 * sibling); does nothing when either is NULL. Operation fully determined by the body. register_graph_node uses it to
 * attach every node a geo layout creates. */
void GraphNode_AppendChild(S1_GraphNode *arg0, S1_GraphNode *arg1) {
    S1_GraphNode *temp_v0;
    S1_GraphNode *temp_v1;

    if ((arg0 != NULL) && (arg1 != NULL)) {
        temp_v0 = arg0->unk_0C;
        if (temp_v0 == NULL) {
            arg0->unk_0C = arg1;
            arg1->unk_04 = arg1;
            arg1->unk_08 = arg1;
            return;
        }
        temp_v1 = temp_v0->unk_04;
        arg1->unk_08 = temp_v0;
        arg1->unk_04 = temp_v1;
        temp_v0->unk_04 = arg1;
        temp_v1->unk_08 = arg1;
    }
}

void GraphNode_RemoveChild(S1_GraphNode *root, S1_GraphNode *node) {
    node->unk_04->unk_08 = node->unk_08;
    node->unk_08->unk_04 = node->unk_04;
    if (node == root->unk_0C) {
        if (node == node->unk_08) {
            root->unk_0C = NULL;
        } else {
            root->unk_0C = node->unk_08;
        }
    }
}

/* Returns the child `index` steps after a node's first child. Same as
 * Stadium 1's GraphNode_GetChildAtIndex.
 * No caller in the US build: no C, asm or ROM-table reference (static scan of a382167). */
S1_GraphNode *GraphNode_GetChildAtIndex(S1_GraphNode *arg0, s32 arg1) {
    S1_GraphNode *var_v1 = arg0->unk_0C;
    s32 var_v0;

    if (var_v1 != NULL) {
        for (var_v0 = 0; var_v0 < arg1; var_v0++) {
            var_v1 = var_v1->unk_08;
        }
    }
    return var_v1;
}

