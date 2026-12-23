#include "global.h"
#include "fragment79.h"
#include "6E850.h"

extern f32 sqrtf(f32);
extern f32 __sinf(f32);
extern const f64 D_8418C780, D_8418C790;
extern void * Gfx_AllocDisplayList(s32);
extern Trail40 *sFlatGrid16Ptr;
extern s16 sSwiftPoolEndFrame, sSwiftPoolFrameCount, sSwiftPoolPhase;
extern TexturedRibbonSheet *sSwiftRibbonPoolPtr;
extern void *Gfx_AllocDisplayList(s32);
/* Initializes the low-amplitude 16x16 ripple overlay mesh sFlatGrid16Ptr for Growl, Supersonic, and Kinesis. */
void FlatGrid16_Initialize(s16 duration) {
    s32 row;
    s32 column;
    s16 texture_row;
    Trail40Node *node;

    sFlatGrid16Ptr->age = 0;
    sFlatGrid16Ptr->duration = duration;
    sFlatGrid16Ptr->alpha = 0;
    sFlatGrid16Ptr->amplitude = 0.0f;
    sFlatGrid16FadeOutFlag = 0;
    node = &sFlatGrid16Ptr->nodes[0][0];
    for (row = 0; row < 16; row++) {
        for (column = 0; column < 16; column++) {
            texture_row = row * 0x20;
            node->x = row * 6.75f - 54.0f;
            node->y = 1.0f;
            node->z = column * 5.25f - 42.0f;
            node->s = texture_row * 0x10;
            node->t = (s16)(column * 0x20) * 0x10;
            node++;
        }
    }
}

/* Recomputes the averaged unit surface normal at one node of the 16x16 FlatGrid16 mesh. */
void FlatGrid16_RecomputeNormal(s32 row, s32 column) {
    f32 sum_x;
    f32 sum_y;
    f32 sum_z;
    f32 cross_x;
    f32 cross_y;
    f32 cross_z;
    f32 center_x;
    f32 center_y;
    f32 center_z;
    f32 first_x;
    f32 first_y;
    f32 first_z;
    f32 second_x;
    f32 second_y;
    f32 second_z;
    Trail40Node *node;
    s16 contribution_count;

    node = &sFlatGrid16Ptr->nodes[row][column];
    center_x = node->x;
    center_y = node->y;
    center_z = node->z;
    sum_x = 0.0f;
    sum_y = 0.0f;
    sum_z = 0.0f;
    contribution_count = 0;

    if ((row > 0) && (column >= 1)) {
        node = &sFlatGrid16Ptr->nodes[row - 1][column];
        first_x = node->x - center_x;
        first_y = node->y - center_y;
        first_z = node->z - center_z;
        Math_NormalizeXYZ(&first_x, &first_y, &first_z);
        node = &sFlatGrid16Ptr->nodes[row][column - 1];
        second_x = node->x - center_x;
        second_y = node->y - center_y;
        second_z = node->z - center_z;
        Math_NormalizeXYZ(&second_x, &second_y, &second_z);
        Vec3f_CrossProductComponents(first_x, first_y, first_z, second_x, second_y, second_z, &cross_x, &cross_y, &cross_z);
        Math_NormalizeXYZ(&cross_x, &cross_y, &cross_z);
        sum_x += cross_x;
        sum_y += cross_y;
        sum_z += cross_z;
        contribution_count = 1;
    }

    if ((0 < row) && (column < 15)) {
        node = &sFlatGrid16Ptr->nodes[row - 1][column];
        first_x = node->x - center_x;
        first_y = node->y - center_y;
        first_z = node->z - center_z;
        Math_NormalizeXYZ(&first_x, &first_y, &first_z);
        node = &sFlatGrid16Ptr->nodes[row][column + 1];
        second_x = node->x - center_x;
        second_y = node->y - center_y;
        second_z = node->z - center_z;
        Math_NormalizeXYZ(&second_x, &second_y, &second_z);
        Vec3f_CrossProductComponents(first_x, first_y, first_z, second_x, second_y, second_z, &cross_x, &cross_y, &cross_z);
        Math_NormalizeXYZ(&cross_x, &cross_y, &cross_z);
        sum_x += cross_x;
        sum_y += cross_y;
        sum_z += cross_z;
        contribution_count += 1;
    }

    if ((row < 15) && (column >= 1)) {
        node = &sFlatGrid16Ptr->nodes[row + 1][column];
        first_x = node->x - center_x;
        first_y = node->y - center_y;
        first_z = node->z - center_z;
        Math_NormalizeXYZ(&first_x, &first_y, &first_z);
        node = &sFlatGrid16Ptr->nodes[row][column - 1];
        second_x = node->x - center_x;
        second_y = node->y - center_y;
        second_z = node->z - center_z;
        Math_NormalizeXYZ(&second_x, &second_y, &second_z);
        Vec3f_CrossProductComponents(first_x, first_y, first_z, second_x, second_y, second_z, &cross_x, &cross_y, &cross_z);
        Math_NormalizeXYZ(&cross_x, &cross_y, &cross_z);
        sum_x += cross_x;
        sum_y += cross_y;
        sum_z += cross_z;
        contribution_count += 1;
    }

    if ((row < 15) && (column < 15)) {
        node = &sFlatGrid16Ptr->nodes[row + 1][column];
        first_x = node->x - center_x;
        first_y = node->y - center_y;
        first_z = node->z - center_z;
        Math_NormalizeXYZ(&first_x, &first_y, &first_z);
        node = &sFlatGrid16Ptr->nodes[row][column + 1];
        second_x = node->x - center_x;
        second_y = node->y - center_y;
        second_z = node->z - center_z;
        Math_NormalizeXYZ(&second_x, &second_y, &second_z);
        Vec3f_CrossProductComponents(first_x, first_y, first_z, second_x, second_y, second_z, &cross_x, &cross_y, &cross_z);
        Math_NormalizeXYZ(&cross_x, &cross_y, &cross_z);
        sum_x -= cross_x;
        sum_y -= cross_y;
        sum_z -= cross_z;
        contribution_count += 1;
    }

    if (contribution_count != 0) {
        if ((sum_x == 0.0) && (sum_y == 0.0) && (sum_z == 0.0)) {
            sum_y = 1.0f;
        } else {
            Math_NormalizeXYZ(&sum_x, &sum_y, &sum_z);
        }
        node = &sFlatGrid16Ptr->nodes[row][column];
        node->nx = sum_x;
        node->ny = sum_y;
        node->nz = sum_z;
    }
}

/* Copies one FlatGrid16 node position, UVs, scaled normal, and alpha into an N64 Vtx. */
void FlatGrid16_FillVertex(Trail40Node* node, Vtx* vertex) {
    f32 normal_x;
    f32 normal_y;
    f32 normal_z;

    vertex->v.ob[0] = node->x;
    vertex->v.ob[1] = node->y;
    vertex->v.ob[2] = node->z;

    vertex->v.tc[0] = node->s;
    vertex->v.tc[1] = node->t;

    normal_x = node->nx;
    normal_y = node->ny;
    normal_z = node->nz;

    vertex->v.cn[0] = (s32)(normal_x * 120.0);
    vertex->v.cn[1] = (s32)(normal_y * 120.0);
    vertex->v.cn[2] = (s32)(normal_z * 120.0);
    vertex->v.cn[3] = sFlatGrid16Ptr->alpha;
}

/* Updates fade alpha (capped at 80), low-amplitude radial sine waves (capped at 0.25), and normals for FlatGrid16. */
s32 FlatGrid16_Update(void) {
    Trail40Node* node;
    s32 row;
    s32 column;
    s32 status;
    f32 falloff;
    f32 height;
    f32 radial_extent;
    f64 cycle_radians;

    sFlatGrid16Ptr->age++;
    status = (s32)BattleAnim_GetImpactPhaseFlag();
    if ((status == 1) && (sFlatGrid16FadeOutFlag == 0)) {
        sFlatGrid16Ptr->age = 0;
        sFlatGrid16Ptr->duration = 25;
        sFlatGrid16FadeOutFlag = 1;
    }
    if (sFlatGrid16Ptr->duration < sFlatGrid16Ptr->age) {
        return -1;
    }
    if (sFlatGrid16FadeOutFlag == 0) {
        sFlatGrid16Ptr->alpha += 10;
        if (sFlatGrid16Ptr->alpha >= 81) {
            sFlatGrid16Ptr->alpha = 80;
        }
    } else if (sFlatGrid16Ptr->age >= 16) {
        sFlatGrid16Ptr->alpha -= 8;
        if (sFlatGrid16Ptr->alpha < 0) {
            sFlatGrid16Ptr->alpha = 0;
        }
    }

    if (sFlatGrid16Ptr->amplitude < 0.25) {
        sFlatGrid16Ptr->amplitude += D_8418C780;
    }

    radial_extent = D_8418C788;
    cycle_radians = D_8418C790;
    node = &sFlatGrid16Ptr->nodes[0][0];
    for (row = 0; row < 16; row++) {
        for (column = 0; column < 16; column++, node++) {
            falloff = 1.0 - (sqrtf(node->x * node->x + node->z * node->z) / radial_extent);
            height = __sinf((((f32)(sFlatGrid16Ptr->age % 20) / 20.0) + (3.0 * falloff)) * cycle_radians) *
                  ((f64)sFlatGrid16Ptr->amplitude * falloff);
            node->y = height;
        }
    }

    for (row = 0; row < 16; row++) {
        for (column = 0; column < 16; column++) {
            FlatGrid16_RecomputeNormal(row, column);
        }
    }

    return 0;
}

/* Builds the camera-aligned model matrix placing the FlatGrid16 mesh 105 units in front of the active camera. */
void FlatGrid16_BuildViewMatrix(void) {
    Fragment79GridCamera * camera;
    f32 eye_x;
    f32 eye_y;
    f32 eye_z;
    f32 at_x;
    f32 at_y;
    f32 at_z;
    f32 direction_x;
    f32 direction_y;
    f32 direction_z;
    f32 fovy;
    f32 offset_y;
    f32 offset_z;
    f32 perspective_scale;
    f32 offset_x;

    sFlatGrid16Ptr->matrix = Gfx_AllocDisplayList(sizeof(Mtx) * 1);
    camera = (Fragment79GridCamera *)BattleAnim_GetCameraContext();

    at_x = camera->at.x;
    at_y = camera->at.y;
    at_z = camera->at.z;

    eye_x = camera->eye.x;
    eye_y = camera->eye.y;
    eye_z = camera->eye.z;

    fovy = camera->fovy;
    direction_x = at_x - eye_x;
    direction_y = at_y - eye_y;
    direction_z = at_z - eye_z;

    Math_NormalizeXYZ(&direction_x, &direction_y, &direction_z);

    perspective_scale = fovy / 30.0f;
    offset_x = (105.0f * direction_x) / perspective_scale;
    offset_y = (105.0f * direction_y) / perspective_scale;
    offset_z = (105.0f * direction_z) / perspective_scale;

    at_x += offset_x;
    at_y += offset_y;
    at_z += offset_z;

    eye_x += offset_x;
    eye_y += offset_y;
    eye_z += offset_z;

    Mtx_BuildTranslatedDirectionRotation(sFlatGrid16Ptr->matrix, eye_x, eye_y, eye_z, at_x, at_y, at_z);
}

/* Populates 256 vertices, binds RGBA16 texture sBattleAnimFlatGridTexture, and renders the 15x15 FlatGrid16 mesh. */
Gfx* FlatGrid16_Draw(Gfx* display_list) {
    s32 row;
    s32 column;
    Trail40Node* node;
    s32 triangle_parity;
    Vtx* vertex;
    s32 index;

    triangle_parity = 0;
    sFlatGrid16Ptr->vertices = Gfx_AllocDisplayList(sizeof(Vtx) * 16 * 16);

    vertex = sFlatGrid16Ptr->vertices;
    node = &sFlatGrid16Ptr->nodes[0][0];
    for (row = 0; row < 16; row++) {
        for (column = 0; column < 16; column++) {
            FlatGrid16_FillVertex(node, vertex);
            node++;
            vertex++;
        }
    }

    FlatGrid16_BuildViewMatrix();

    gDPLoadTextureBlock(display_list++, sBattleAnimFlatGridTexture, G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 32, 0, G_TX_NOMIRROR | G_TX_WRAP,
                        G_TX_NOMIRROR | G_TX_WRAP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
    gSPDisplayList(display_list++, sFlatGrid16SetupDL);
    gDPSetPrimColor(display_list++, 0, 0, 255, 255, 255, sFlatGrid16Ptr->alpha);
    gSPMatrix(display_list++, sFlatGrid16Ptr->matrix, G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);

    vertex = sFlatGrid16Ptr->vertices;
    for (row = 0; row < 15; row++) {
        for (column = 0; column < 15; column++) {
            index = row * 16 + column;

            gSPVertex(display_list++, &vertex[index], 1, 0);
            gSPVertex(display_list++, &vertex[index + 1], 1, 1);
            gSPVertex(display_list++, &vertex[(row + 1) * 16 + column], 1, 2);
            gSPVertex(display_list++, &vertex[index + 17], 1, 3);

            if (!(triangle_parity & 1)) {
                gSP2Triangles(display_list++, 1, 2, 0, 0, 1, 3, 2, 0);
            } else {
                gSP2Triangles(display_list++, 3, 2, 0, 0, 1, 3, 0, 0);
            }

            triangle_parity++;
        }
    }

    gSPPopMatrix(display_list++, G_MTX_MODELVIEW);
    return display_list;
}

/* Resets all 14 TexturedRibbonSheet Swift star slots and their 10 trail nodes. */
void TexturedRibbonSheet_Init(void) {
    TexturedRibbonSheet* record;
    TexturedRibbonSheetNode* node;
    s32 record_index;
    s32 node_index;

    sSwiftPoolPhase = 0;
    sSwiftPoolFrameCount = 0;
    record = &sSwiftRibbonPoolPtr[0];
    for (record_index = 0; record_index < 14; record_index++, record++) {
        record->unk_000 = 0;
        record->unk_004 = 0;
        record->unk_006 = 0;

        node = &record->unk_038[0];
        for (node_index = 0; node_index < 10; node_index++, node++) {
            node->unk_00 = 0.0f;
            node->unk_04 = 0;
            node->unk_08 = 0.0f;
            node->unk_0C.z = node->unk_0C.y = node->unk_0C.x = 0.0f;
            node->unk_18.z = node->unk_18.y = node->unk_18.x = 0.0f;
        }
    }
}

extern void func_8007D454(void *, f32, f32, f32);
extern Gfx sSwiftStarHeadDL[], sSwiftRibbonStripSetupDL[];
/* Allocates one free TexturedRibbonSheet slot for a Swift star projectile with initial downward drift and target velocity. */
void TexturedRibbonSheet_Start(f32 x, f32 y, f32 z, f32 velocity_x, f32 velocity_y, f32 velocity_z, u8 red, u8 green, u8 blue, u8 alpha,
                   f32 phase_step, s16 duration) {
    TexturedRibbonSheet* record;
    TexturedRibbonSheetNode* node;
    s32 record_index;
    s32 node_index;
    Vec3f position;
    Vec3f velocity;
    Vec3f acceleration;
    f32 model_scale;

    if (sSwiftPoolPhase == 2) {
        return;
    }
    model_scale = BattleAnim_GetSecondaryOwnerScale();

    position.x = x;
    position.y = y + 10.0f + 25.0f;
    position.z = z;

    velocity.x = velocity_x;
    velocity.y = velocity_y;
    velocity.z = velocity_z;

    acceleration.x = 0.0f;
    acceleration.y = -1.0f;
    acceleration.z = 0.0f;

    record = &sSwiftRibbonPoolPtr[0];

    for (record_index = 0; record_index < 14; record_index++, record++) {
        if (record->unk_000 == 0) {
            record->unk_000 = 1;
            record->unk_002 = 0;
            record->unk_004 = 0;
            record->unk_006 = duration;
            record->unk_00A.r = red;
            record->unk_00A.g = green;
            record->unk_00A.b = blue;
            record->unk_010 = model_scale * 0.5f;
            record->unk_014 = phase_step;

            if (x > 0) {
                record->unk_008 = -1;
            } else {
                record->unk_008 = 1;
            }

            node = &record->unk_038[0];
            for (node_index = 0; node_index < 10; node_index++, node++) {
                node->unk_00 = node_index;
                node->unk_04 = (alpha * (9 - node_index)) / 10;
                node->unk_08 = ((guRandom() % 100) * (f64)TWO_PI_F) / 100.0;
                node->unk_0C = position;
                node->unk_18 = velocity;
                node->unk_24 = acceleration;
            }
            break;
        }
    }
}

/* Computes a rotated ribbon cross-section offset vector from angle arg0 and half-width arg2. */
void TexturedRibbonSheet_Update(f32 arg0, f32 *arg1, f32 arg2) {
    f32 sp30[4][4];
    f32 angle = (arg0 * 360.0) / (f64)TWO_PI_F;
    guRotateRPYF(sp30, 90.0f, angle, angle);
    guMtxXFMF(sp30, 0.0f, 0.0f, arg2, &arg1[0], &arg1[1], &arg1[2]);
}

/* Shifts cached trail vertices back one slot and advances a Swift star head through fall (phase 0) and launch (phase 1). */
void TexturedRibbonSheet_UpdateRecord(TexturedRibbonSheet* arg0) {
    s32 i;
    s32 j;
    Vtx* var_a1;
    Vtx* var_a2;
    TexturedRibbonSheetNode* var_v0;
    TexturedRibbonSheetNode* var_v1;

    var_v0 = &arg0->unk_038[9];
    for (i = 0; i < 9; i++, var_v0--) {
        var_a1 = &var_v0[0].unk_30[0];
        var_a2 = &var_v0[-1].unk_30[0];
        for (j = 0; j < 2; j++) {
            *var_a1++ = *var_a2++;
        }
    }

    var_v1 = &arg0->unk_038[0];
    switch (arg0->unk_002) {
        case 0:
            var_v1->unk_0C.y += var_v1->unk_24.y;
            if (arg0->unk_004 >= 0xB) {
                arg0->unk_002 = 1;
            }
            var_v1->unk_08 += 2.0 * arg0->unk_014;
            break;

        case 1:
            var_v1->unk_0C.x += var_v1->unk_18.x;
            var_v1->unk_0C.y += var_v1->unk_18.y;
            var_v1->unk_0C.z += var_v1->unk_18.z;

            if (arg0->unk_008 > 0) {
                var_v1->unk_18.x += 2.0;
                if (var_v1->unk_18.x > 20.0) {
                    var_v1->unk_18.x = 20.0f;
                }
            } else {
                var_v1->unk_18.x -= 2.0;
                if (var_v1->unk_18.x < -20.0) {
                    var_v1->unk_18.x = -20.0f;
                }
            }
            var_v1->unk_08 += arg0->unk_014;
            break;
    }
}

/* Ticks all 14 TexturedRibbonSheet records and end-phase countdown, returning 0 while any remain active or -1 when done. */
s32 TexturedRibbonSheet_IsComplete(void) {
    s32 index;
    s32 status;
    s32 active_count;
    TexturedRibbonSheet* record;

    sSwiftPoolFrameCount++;
    status = (s32)BattleAnim_GetImpactPhaseFlag();
    if ((status == 1) && (sSwiftPoolPhase == 0)) {
        sSwiftPoolEndFrame = sSwiftPoolFrameCount + 70;
        sSwiftPoolPhase = 1;
    } else if (sSwiftPoolPhase == 1) {
        if ((sSwiftPoolEndFrame - 50) < sSwiftPoolFrameCount) {
            sSwiftPoolPhase = 2;
        }
    } else if (sSwiftPoolPhase == 2) {
        if (sSwiftPoolEndFrame < sSwiftPoolFrameCount) {
            return -1;
        }
    }
    active_count = 0;
    record = &sSwiftRibbonPoolPtr[0];

    for (index = 0; index < 14; index++, record++) {
        if (record->unk_000 == 1) {
            record->unk_004 += 1;
            if ((record->unk_006 + 10) < record->unk_004) {
                record->unk_000 = 0;
            } else {
                TexturedRibbonSheet_UpdateRecord(record);
                active_count++;
            }
        }
    }

    if (active_count > 0) {
        return 0;
    }
    return -1;
}

/* Renders each active Swift star display list sSwiftStarHeadDL and its 10-node trailing ribbon strip sSwiftRibbonStripSetupDL. */
Gfx* TexturedRibbonSheet_Draw(Gfx* display_list) {
    s32 record_index;
    TexturedRibbonSheet* record;
    TexturedRibbonSheetNode* node;
    s32 edge;
    s32 node_index;
    Mtx* matrix;
    Vec3f offset;
    Vtx* vertex;
    Mtx rotation;
    Mtx scale;
    f32 rotation_degrees;
    Vtx* cached_vertex;
    f32 model_scale;

    gDPLoadTextureBlock_4b(display_list++, sBattleAnimRibbonSheetTexture, G_IM_FMT_I, 32, 32, 0, G_TX_NOMIRROR | G_TX_WRAP,
                           G_TX_NOMIRROR | G_TX_WRAP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);

    record = &sSwiftRibbonPoolPtr[0];
    for (record_index = 0; record_index < 14; record_index++, record++) {
        if (record->unk_000 == 1) {
            node = &record->unk_038[0];
            model_scale = record->unk_010;

            matrix = Gfx_AllocDisplayList(sizeof(Mtx) * 1);

            rotation_degrees = (node->unk_08 * 360.0) / (f64)TWO_PI_F;
            guTranslate(matrix, node->unk_0C.x, node->unk_0C.y, node->unk_0C.z);

            if (record->unk_002 == 0) {
                func_8007D454(&rotation, 90.0f, rotation_degrees, 0.0f);
            } else {
                func_8007D454(&rotation, 90.0f, rotation_degrees, rotation_degrees);
            }

            guMtxCatL(&rotation, matrix, matrix);
            guScale(&scale, model_scale, model_scale, model_scale);
            guMtxCatL(&scale, matrix, matrix);

            gSPMatrix(display_list++, matrix, G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
            gSPDisplayList(display_list++, sSwiftStarHeadDL);
            gSPPopMatrix(display_list++, G_MTX_MODELVIEW);

            record->unk_018 = Gfx_AllocDisplayList(sizeof(Vtx) * 20);
            vertex = record->unk_018;

            for (node_index = 0; node_index < 10; node_index++, node++) {
                if ((node_index == 0) || (record->unk_004 < 2)) {
                    for (edge = 0, cached_vertex = &node->unk_30[0]; edge < 2; edge++) {
                        if (node->unk_00 <= 0.0) {
                            TexturedRibbonSheet_Update(node->unk_08 + ((2.0 * edge * (f64)M_PI_F) / 2), &offset.x,
                                          (10.0f * model_scale) * 0.8f);
                        }

                        vertex->v.ob[0] = node->unk_0C.x + offset.x;
                        vertex->v.ob[1] = node->unk_0C.y + offset.y;
                        vertex->v.ob[2] = node->unk_0C.z + offset.z;

                        vertex->v.cn[0] = record->unk_00A.r;
                        vertex->v.cn[1] = record->unk_00A.g;
                        vertex->v.cn[2] = record->unk_00A.b;
                        vertex->v.cn[3] = node->unk_04;

                        *cached_vertex++ = *vertex++;
                    }
                } else {
                    for (edge = 0, cached_vertex = &node->unk_30[0]; edge < 2; edge++) {
                        *vertex = *cached_vertex++;
                        vertex->v.cn[3] = node->unk_04;

                        vertex++;
                    }
                }
            }

            if (record->unk_002 == 1) {
                vertex = record->unk_018;

                for (edge = 0; edge < 9; edge++) {
                    gSPDisplayList(display_list++, sSwiftRibbonStripSetupDL);
                    gSPVertex(display_list++, vertex, 4, 0);
                    gSP2Triangles(display_list++, 0, 1, 2, 0, 1, 3, 2, 0);

                    vertex += 2;
                }
            }
        }
    }

    return display_list;
}
