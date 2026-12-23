#include "global.h"
#include "fragment79.h"
#include "6E850.h"

extern Trail40Variant *sPhaseGrid16Ptr;
extern void *Gfx_AllocDisplayList(s32);
extern f32 sqrtf(f32);
extern f32 __sinf(f32);
/* Adds an inverse-distance phase contribution centered at one grid cell to all 256 nodes of PhaseGrid16. */
void PhaseGrid16_AddRipple(s16 origin_column, s16 origin_row) {
    Trail40VariantNode* node = &sPhaseGrid16Ptr->nodes[0][0];
    s32 row;
    s32 column;

    for (row = 0; row < 16; row++) {
        f32 row_delta;

        for (column = 0; column < 16; column++) {
            f32 column_delta = origin_column - column;
            row_delta = origin_row - row;

            if ((column_delta == 0.0f) && (row_delta == 0.0f)) {
                node->phase += (f64)HALF_PI_F;
            } else {
                node->phase += (f64)HALF_PI_F / sqrtf(column_delta * column_delta + row_delta * row_delta);
            }
            node++;
        }
    }
}

/* Initializes the 16x16 PhaseGrid16 overlay mesh for Sing and Perish Song with a center ripple and 10 random ripples. */
void PhaseGrid16_Initialize(s16 duration) {
    s32 row;
    s32 column;
    s32 ripple;
    s16 random_column;
    s16 random_row;
    s16 texture_row;
    s16 texture_column;
    Trail40VariantNode* node;

    sPhaseGrid16Ptr->age = 0;
    sPhaseGrid16Ptr->duration = duration;
    sPhaseGrid16Ptr->alpha = 0;
    sPhaseGrid16Ptr->amplitude = 0.01f;
    sPhaseGrid16FadeOutFlag = 0;
    node = &sPhaseGrid16Ptr->nodes[0][0];

    for (row = 0; row < 16; row++) {
        for (column = 0; column < 16; column++) {
            texture_row = row * 0x20;

            node->x = (row * 6.75f) - 54.0f;

            node->phase = 0.0f;
            node->y = (__sinf(node->phase) * 0.5) + 1.0;

            texture_column = column * 0x20;

            node->z = (column * 5.25f) - 42.0f;

            node->s = texture_row * 0x10;
            node->t = texture_column * 0x10;

            node++;
        }
    }

    PhaseGrid16_AddRipple(8, 8);

    for (ripple = 0; ripple < 10; ripple++) {
        random_column = (guRandom() % 16);
        random_row = (guRandom() % 16);
        PhaseGrid16_AddRipple(random_column, random_row);
    }

    node = &sPhaseGrid16Ptr->nodes[0][0];
    for (row = 0; row < 16; row++) {
        for (column = 0; column < 16; column++) {
            node->y = (__sinf(node->phase) * 0.5) + 1.0;
            node++;
        }
    }
}

/* Recomputes the averaged unit surface normal at one node of the 16x16 PhaseGrid16 mesh. */
void PhaseGrid16_RecomputeNormal(s32 row, s32 column) {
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
    Trail40VariantNode *node;
    s16 contribution_count;

    node = &sPhaseGrid16Ptr->nodes[row][column];
    center_x = node->x;
    center_y = node->y;
    center_z = node->z;
    sum_x = 0.0f;
    sum_y = 0.0f;
    sum_z = 0.0f;
    contribution_count = 0;

    if ((row > 0) && (column >= 1)) {
        node = &sPhaseGrid16Ptr->nodes[row - 1][column];
        first_x = node->x - center_x;
        first_y = node->y - center_y;
        first_z = node->z - center_z;
        Math_NormalizeXYZ(&first_x, &first_y, &first_z);
        node = &sPhaseGrid16Ptr->nodes[row][column - 1];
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
        node = &sPhaseGrid16Ptr->nodes[row - 1][column];
        first_x = node->x - center_x;
        first_y = node->y - center_y;
        first_z = node->z - center_z;
        Math_NormalizeXYZ(&first_x, &first_y, &first_z);
        node = &sPhaseGrid16Ptr->nodes[row][column + 1];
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
        node = &sPhaseGrid16Ptr->nodes[row + 1][column];
        first_x = node->x - center_x;
        first_y = node->y - center_y;
        first_z = node->z - center_z;
        Math_NormalizeXYZ(&first_x, &first_y, &first_z);
        node = &sPhaseGrid16Ptr->nodes[row][column - 1];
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
        node = &sPhaseGrid16Ptr->nodes[row + 1][column];
        first_x = node->x - center_x;
        first_y = node->y - center_y;
        first_z = node->z - center_z;
        Math_NormalizeXYZ(&first_x, &first_y, &first_z);
        node = &sPhaseGrid16Ptr->nodes[row][column + 1];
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
        node = &sPhaseGrid16Ptr->nodes[row][column];
        node->nx = sum_x;
        node->ny = sum_y;
        node->nz = sum_z;
    }
}

/* Copies one PhaseGrid16 node position, UVs, scaled normal, and alpha into an N64 Vtx. */
void PhaseGrid16_FillVertex(Trail40VariantNode* node, Vtx* vertex) {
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
    vertex->v.cn[3] = sPhaseGrid16Ptr->alpha;
}

/* Updates fade alpha, advances each node phase by 0.1 radians, updates sine heights, and recomputes PhaseGrid16 normals. */
s32 PhaseGrid16_Update(void) {
    Trail40VariantNode* node;
    s32 row;
    s32 column;
    s32 status;

    sPhaseGrid16Ptr->age++;
    status = (s32)BattleAnim_GetImpactPhaseFlag();
    if ((status == 1) && (sPhaseGrid16FadeOutFlag == 0)) {
        sPhaseGrid16Ptr->age = 0;
        sPhaseGrid16Ptr->duration = 25;
        sPhaseGrid16FadeOutFlag = 1;
    }
    if (sPhaseGrid16Ptr->duration < sPhaseGrid16Ptr->age) {
        return -1;
    }
    if (sPhaseGrid16FadeOutFlag == 0) {
        sPhaseGrid16Ptr->alpha += 10;
        if (sPhaseGrid16Ptr->alpha >= 129) {
            sPhaseGrid16Ptr->alpha = 128;
        }
    } else if (sPhaseGrid16Ptr->age >= 16) {
        sPhaseGrid16Ptr->alpha -= 12;
        if (sPhaseGrid16Ptr->alpha < 0) {
            sPhaseGrid16Ptr->alpha = 0;
        }
    }

    if (sPhaseGrid16Ptr->amplitude < 0.5) {
        sPhaseGrid16Ptr->amplitude += 0.05;
    }

    node = &sPhaseGrid16Ptr->nodes[0][0];
    for (row = 0; row < 16; row++) {
        for (column = 0; column < 16; column++) {
            node->y = (__sinf(node->phase) * 0.5) + 1.0;
            node->phase += 0.1;

            node++;
        }
    }

    for (row = 0; row < 16; row++) {
        for (column = 0; column < 16; column++) {
            PhaseGrid16_RecomputeNormal(row, column);
        }
    }

    return 0;
}

/* Builds the camera-aligned model matrix placing the PhaseGrid16 mesh 105 units in front of the active camera. */
void PhaseGrid16_BuildViewMatrix(void) {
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

    sPhaseGrid16Ptr->matrix = Gfx_AllocDisplayList(sizeof(Mtx) * 1);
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

    Mtx_BuildTranslatedDirectionRotation(sPhaseGrid16Ptr->matrix, eye_x, eye_y, eye_z, at_x, at_y, at_z);
}

extern void * Gfx_AllocDisplayList(s32);
/* Populates 256 vertices, binds RGBA16 texture sBattleAnimFlatGridTexture, and renders the 15x15 PhaseGrid16 mesh. */
Gfx* PhaseGrid16_Draw(Gfx* display_list) {
    s32 row;
    s32 column;
    Trail40VariantNode* node;
    s32 triangle_parity;
    Vtx* vertex;
    s32 index;

    triangle_parity = 0;
    sPhaseGrid16Ptr->vertices = Gfx_AllocDisplayList(sizeof(Vtx) * 16 * 16);

    vertex = sPhaseGrid16Ptr->vertices;
    node = &sPhaseGrid16Ptr->nodes[0][0];
    for (row = 0; row < 16; row++) {
        for (column = 0; column < 16; column++) {
            PhaseGrid16_FillVertex(node, vertex);
            node++;
            vertex++;
        }
    }

    PhaseGrid16_BuildViewMatrix();

    gDPLoadTextureBlock(display_list++, sBattleAnimFlatGridTexture, G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 32, 0, G_TX_NOMIRROR | G_TX_WRAP,
                        G_TX_NOMIRROR | G_TX_WRAP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
    gSPDisplayList(display_list++, sPhaseGrid16SetupDL);
    gDPSetPrimColor(display_list++, 0, 0, 255, 255, 255, sPhaseGrid16Ptr->alpha);
    gSPMatrix(display_list++, sPhaseGrid16Ptr->matrix, G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);

    vertex = sPhaseGrid16Ptr->vertices;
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
