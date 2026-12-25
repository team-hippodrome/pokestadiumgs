#include "global.h"
#include "fragment79.h"
#include "6E850.h"
#include "BF50.h"
#include "geo.h"

/* Resets the auxiliary effect pool and zeroes the 26-slot Trail50Effect buffer sBattleVfxSharedArena. */
void BattleAnim_ResetAuxAndTrailEffects(void) {
    AuxiliaryEffect_Init();
    _bzero(sBattleVfxSharedArena, 0x5C90);
}
/* Empty no-op stub following BattleAnim_ResetAuxAndTrailEffects. */
void func_84156820_padding(void) {}
/* Empty no-op stub following func_84156820_padding. */
void func_84156820_padding2(void) {}

/* Default start-effect update callback that returns -1 immediately to signal completion. */
s32 BattleAnim_DefaultStartEffect_CompleteImmediately(void) {
    return -1;
}

/* Default end-effect update callback that returns -1 immediately to signal completion. */
s32 BattleAnim_DefaultEndEffect_CompleteImmediately(void) {
    return -1;
}

/* Empty no-op stub for default start-effect draw. */
void func_84156870(void) {}
/* Empty no-op stub for default end-effect draw. */
void func_84156870_padding(void) {}

/* Unreferenced wrapper that fetches the tertiary owner bone position via BattleAnim_GetTertiaryOwnerCenterPos. */
void BattleAnim_EffectTertiaryOwnerBonePosUnused(void) {
    BattleAnim_GetTertiaryOwnerCenterPos();
}

/* Fetches the secondary effect owner world-space anchor position via BattleAnim_GetSecondaryOwnerAnchorPos. */
void BattleAnim_EffectSecondaryOwnerAnchorPosition(f32 *position) {
    BattleAnim_GetSecondaryOwnerAnchorPos(position);
}

/* Fetches the tertiary effect owner bone world position via BattleAnim_GetTertiaryOwnerCenterPos. */
void BattleAnim_EffectTertiaryOwnerBonePosition() {
    BattleAnim_GetTertiaryOwnerCenterPos();
}

/* Fetches the secondary effect owner bone world position via BattleAnim_GetSecondaryOwnerCenterPos. */
void BattleAnim_EffectSecondaryOwnerBonePosition(s32 arg0) {
    BattleAnim_GetSecondaryOwnerCenterPos(arg0);
  }

/* Returns the tertiary effect owner model scale factor via BattleAnim_GetTertiaryOwnerScale. */
f32 BattleAnim_EffectTertiaryOwnerModelScale(void) {
    return BattleAnim_GetTertiaryOwnerScale();
  }

/* Returns the secondary effect owner model scale factor via BattleAnim_GetSecondaryOwnerScale. */
f32 BattleAnim_EffectSecondaryOwnerModelScale(void) {
    return BattleAnim_GetSecondaryOwnerScale();
}

/* Returns the primary effect owner model scale factor via BattleAnim_GetCurrentOwnerScale. */
f32 BattleAnim_EffectPrimaryOwnerModelScale(void) {
    return BattleAnim_GetCurrentOwnerScale();
  }

  void BattleAnim_EffectPrimaryOwnerAnchorPosition(void) {
      BattleAnim_GetCurrentOwnerAnchorPos();
  }

/* Fetches the primary effect owner bone world position via BattleAnim_GetCurrentOwnerCenterPos. */
void BattleAnim_EffectPrimaryOwnerBonePosition(s32 arg0) {
    BattleAnim_GetCurrentOwnerCenterPos(arg0);
  }

/* Returns the primary effect owner per-animation scale factor via BattleAnim_GetCurrentOwnerEventScale. */
f32 BattleAnim_EffectPrimaryOwnerAnimScale(void) {
    return BattleAnim_GetCurrentOwnerEventScale();
  }

/* Fetches the primary effect owner per-animation anchor position via BattleAnim_GetCurrentOwnerEventAnchorPos. */
void BattleAnim_EffectPrimaryOwnerAnimAnchorPos(s32 arg0) {
    BattleAnim_GetCurrentOwnerEventAnchorPos(arg0);
  }

/* Computes the origin at the secondary owner anchor and unit direction vector to the tertiary owner bone. */
void BattleAnim_CalcVectorAtToDm(f32* arg0, f32* arg1, f32* arg2, f32* arg3, f32* arg4, f32* arg5) {
    Vec3f anchor_pos;
    Vec3f bone_pos;
    f32 anchor_x;
    f32 anchor_y;
    f32 anchor_z;
    f32 bone_x;
    f32 bone_y;
    f32 bone_z;
    f32 diff_x;
    f32 diff_y;
    f32 diff_z;

    BattleAnim_EffectSecondaryOwnerAnchorPosition(&anchor_pos);
    BattleAnim_EffectTertiaryOwnerBonePosition(&bone_pos);

    anchor_x = anchor_pos.x;
    anchor_y = anchor_pos.y;
    anchor_z = anchor_pos.z;

    bone_x = bone_pos.x;
    bone_y = bone_pos.y;
    bone_z = bone_pos.z;

    diff_x = bone_x - anchor_pos.x;
    diff_y = bone_y - anchor_pos.y;
    diff_z = bone_z - anchor_pos.z;

    if (diff_x == 0.0f || diff_y == 0.0f || diff_z == 0.0f) {} // karodo

    Math_NormalizeXYZ(&diff_x, &diff_y, &diff_z);

    *arg0 = anchor_x;
    *arg1 = anchor_y;
    *arg2 = anchor_z;
    *arg3 = diff_x;
    *arg4 = diff_y;
    *arg5 = diff_z;
}

/* Computes the origin at the secondary owner anchor and unit direction to the tertiary owner bone with target Y clamped >= 0. */
void BattleAnim_CalcVectorAtToDm2(f32* arg0, f32* arg1, f32* arg2, f32* arg3, f32* arg4, f32* arg5) {
    Vec3f anchor_pos;
    Vec3f bone_pos;
    f32 anchor_x;
    f32 anchor_y;
    f32 anchor_z;
    f32 bone_x;
    f32 bone_y;
    f32 bone_z;
    f32 diff_x;
    f32 diff_y;
    f32 diff_z;

    BattleAnim_EffectSecondaryOwnerAnchorPosition(&anchor_pos);
    BattleAnim_EffectTertiaryOwnerBonePosition(&bone_pos);

    anchor_x = anchor_pos.x;
    anchor_y = anchor_pos.y;
    anchor_z = anchor_pos.z;

    bone_x = bone_pos.x;
    bone_y = bone_pos.y;
    bone_z = bone_pos.z;
    if (bone_y < 0.0f) {
        bone_y = 0.0f;
    }

    diff_x = bone_x - anchor_pos.x;
    diff_y = bone_y - anchor_pos.y;
    diff_z = bone_z - anchor_pos.z;

    if (diff_x == 0.0f || diff_y == 0.0f || diff_z == 0.0f) {} // karodo

    Math_NormalizeXYZ(&diff_x, &diff_y, &diff_z);

    *arg0 = anchor_x;
    *arg1 = anchor_y;
    *arg2 = anchor_z;
    *arg3 = diff_x;
    *arg4 = diff_y;
    *arg5 = diff_z;
}

extern void func_8007D454(void *, f32, f32, f32);
/* Resets the shared effect modelview matrix sSharedEffectModelMtx to an identity zero-rotation matrix. */
void BattleAnim_ResetSharedEffectMatrix(void) {
    func_8007D454(sSharedEffectModelMtx, 0.0f, 0.0f, 0.0f);
}

/* Initializes the Surf wave terrain grid oriented from the attacking side toward the opponent. */
void BattleAnim_StartEffect34TerrainGrid_Init(void) {
    u8 pad[8];
    f32 sp1C;

    BattleAnim_EffectSecondaryOwnerAnchorPosition(&sp1C);
    BattleAnim_ResetSharedEffectMatrix();
    if ((f64)sp1C < 0.0) {
        BattleAnim_InitializeTerrainGrid(1, 0, 0x4650);
        return;
    }
    BattleAnim_InitializeTerrainGrid(-1, 0, 0x4650);
}

/* Advances the Surf terrain grid wave simulation and texture scroll each frame. */
void BattleAnim_StartEffect34TerrainGrid_Update(void) {
    BattleAnim_UpdateTerrainGrid();
}

/* Loads the shared effect matrix and renders the Surf terrain grid display list. */
void BattleAnim_StartEffect34TerrainGrid_Draw(void) {
#define EMIT_GFX(pkt)                                                                                                  \
    {                                                                                                                  \
        Gfx *_g = (Gfx *)(pkt);                                                                                        \
        _g->words.w0 = 0xDA380003;                                                                                     \
        _g->words.w1 = (u32) & sSharedEffectModelMtx;                                                                             \
    }
    s32 temp = (s32)D_800D0510;
    D_800D0510++;
    EMIT_GFX(temp) D_800D0510 = BattleAnim_DrawTerrainGrid(D_800D0510);
}

/* Empty no-op stub paired with BattleAnim_SurfCompleteImmediately. */
void func_84156CB4(void) {
}

/* Returns -1 immediately to terminate the Surf hit-phase effect callback. */
s32 BattleAnim_SurfCompleteImmediately(void) {
    return -1;
}

/* Empty no-op stub paired with BattleAnim_SurfCompleteImmediately. */
void func_84156CC4(void) {
}

extern void Radial20_StartZVelocityWave(f32, f32, f32, f32, f32, f32, s16, u8, u8, u8, u8, u8, u8, u8, f32, f32, f32, s16);

/* Emits one blue-cyan Z-velocity wave Radial20 ribbon for trapping moves (Bind, Wrap, Constrict). */
void BattleAnim_StartEffect19Radial20_EmitVariantD(void) {
    f32 x;
    f32 y;
    f32 z;
    f32 vx;
    f32 vy;
    f32 vz;
    f32 scale;
    s32 randomZ;
    s32 randomY;

    BattleAnim_CalcVectorAtToDm(&x, &y, &z, &vx, &vy, &vz);
    vx *= 8.0f;
    vy *= 4.0f;
    vz = 0.0f;
    vy += 6.0f;
    scale = BattleAnim_EffectSecondaryOwnerModelScale();
    randomY = guRandom();
    Radial20_StartZVelocityWave(x, y, z, vx, (((randomY % 4) * 0.01f) + vy) - 0.02f, (vz - (((randomZ = guRandom()) % 5) * 0.3f)) + 0.6f, 2, 100, 200, 255, 200, 0, 100, 200, 0.1f, scale, 4.0f * scale, 60);
}

/* Initializes the trapping lasso Radial20 pool (Bind, Wrap, Constrict use) and emits the first ribbon. */
void BattleAnim_StartEffect19Radial20_Init(void) {
    sTrapLassoEmitTimer = 0;
    BattleAnim_ResetSharedEffectMatrix();
    Radial20_ResetPool();
    BattleAnim_StartEffect19Radial20_EmitVariantD();
}

/* Updates the trapping lasso Radial20 effect, emitting every 7 frames until frame 120 and ending at frame 181. */
s32 BattleAnim_StartEffect19Radial20_Update(void) {
    sTrapLassoEmitTimer++;
    if (sTrapLassoEmitTimer >= 0xB5) {
        return -1;
    }
    if (sTrapLassoEmitTimer < 0x78 && (sTrapLassoEmitTimer % 7) == 0) {
        BattleAnim_StartEffect19Radial20_EmitVariantD();
    }
    return Radial20_IsComplete();
}

extern s32 func_8415DBBC();
/* Loads the shared effect matrix and renders the trapping lasso Radial20 ribbons. */
void BattleAnim_StartEffect19Radial20_Draw(void) {
#define EMIT_GFX(pkt)                                                                                                  \
    {                                                                                                                  \
        Gfx *_g = (Gfx *)(pkt);                                                                                        \
        _g->words.w0 = 0xDA380003;                                                                                     \
        _g->words.w1 = (u32) & sSharedEffectModelMtx;                                                                             \
    }
    s32 temp = (s32)D_800D0510;
    D_800D0510++;
    EMIT_GFX(temp) D_800D0510 = func_8415DBBC(D_800D0510);
}

extern void func_8415BBA0(f32, f32, s32, s32, s32, s32, s32, s32, s32, s32);
/* Initializes the blue-cyan Strip400 coiling wrap around the target bone on Bind, Wrap, and Constrict hit. */
void BattleAnim_EndEffectLassoStrip400_Init(void) {
    s32 sp3C;
    f32 sp38;
    f32 sp34;
    f32 sp30;

    BattleAnim_ResetSharedEffectMatrix();
    BattleAnim_EffectPrimaryOwnerBonePosition((s32)(u32)&sp34);
    sp30 = BattleAnim_EffectPrimaryOwnerModelScale();
    BattleAnim_ResetSharedEffectMatrix();
    func_8415BBA0(sp34, sp38, sp3C, *(s32 *)&sp30, 0x64, 0xC8, 0xFF, 0, 0x64, 0xC8);
}

extern void func_8415BD48(s32);
/* Updates the Bind, Wrap, and Constrict hit-phase Strip400 coil using the standard anchor mode. */
void BattleAnim_EndEffectLassoStrip400_Update(void) {
    func_8415BD48(0);
}

extern s32 func_8415C2E0();
/* Loads the shared effect matrix and draws the Bind, Wrap, and Constrict hit-phase Strip400 coil. */
void BattleAnim_EndEffectLassoStrip400_Draw(void) {
#define EMIT_GFX(pkt)                                                                                                  \
    {                                                                                                                  \
        Gfx *_g = (Gfx *)(pkt);                                                                                        \
        _g->words.w0 = 0xDA380003;                                                                                     \
        _g->words.w1 = (u32) & sSharedEffectModelMtx;                                                                             \
    }
    s32 temp = (s32)D_800D0510;
    D_800D0510++;
    EMIT_GFX(temp) D_800D0510 = func_8415C2E0(D_800D0510);
}

extern void func_8415BBA0(f32, f32, s32, s32, s32, s32, s32, s32, s32, s32);
/* Initializes the blue-cyan Strip400 coil using per-animation anchor and scale for end-of-turn trap squeeze. */
void BattleAnim_TrapResidualStrip400_Init(void) {
    s32 sp3C;
    f32 sp38;
    f32 sp34;
    f32 sp30;

    BattleAnim_ResetSharedEffectMatrix();
    BattleAnim_EffectPrimaryOwnerAnimAnchorPos((s32)(u32)&sp34);
    sp30 = BattleAnim_EffectPrimaryOwnerAnimScale();
    BattleAnim_ResetSharedEffectMatrix();
    func_8415BBA0(sp34, sp38, sp3C, *(s32 *)&sp30, 0x64, 0xC8, 0xFF, 0, 0x64, 0xC8);
}

/* Updates the end-of-turn trapping Strip400 coil using alternate per-animation anchor mode. */
void BattleAnim_TrapResidualStrip400_Update(void) {
    func_8415BD48(1);
}

/* Loads the shared effect matrix and draws the end-of-turn trapping Strip400 coil. */
void BattleAnim_TrapResidualStrip400_Draw(void) {
#define EMIT_GFX(pkt)                                                                                                  \
    {                                                                                                                  \
        Gfx *_g = (Gfx *)(pkt);                                                                                        \
        _g->words.w0 = 0xDA380003;                                                                                     \
        _g->words.w1 = (u32) & sSharedEffectModelMtx;                                                                             \
    }
    s32 temp = (s32)D_800D0510;
    D_800D0510++;
    EMIT_GFX(temp) D_800D0510 = func_8415C2E0(D_800D0510);
}

extern void TexturedRibbonSheet_Start(f32, f32, f32, f32, f32, f32, u8, u8, u8, u8, f32, s16);
/* Emits one yellow jittered Swift star projectile and ribbon sheet aimed from attacker to target. */
void BattleAnim_StartEffect7TexturedRibbonSheet_Emit(void) {
    f32 jitterX;
    f32 jitterY;
    f32 jitterZ;
    f32 x;
    f32 y;
    f32 z;
    f32 vx;
    f32 vy;
    f32 vz;
    f32 scale;
    s32 random;
    scale = BattleAnim_EffectSecondaryOwnerModelScale();
    BattleAnim_CalcVectorAtToDm2(&x, &y, &z, &vx, &vy, &vz);
    vx *= 20.0f;
    vy *= 20.0f;
    vz *= 20.0f;
    random = guRandom();
    jitterX = 30.0f - (random % 60);
    x += scale * jitterX;
    random = guRandom();
    jitterY = 30.0f - (random % 60);
    y += scale * jitterY;
    random = guRandom();
    jitterZ = 30.0f - (random % 60);
    z += scale * jitterZ;
    TexturedRibbonSheet_Start(x, y, z, vx, vy, vz, 255, 255, 0, 60, 0.3f, 30);
}

extern void TexturedRibbonSheet_Init(void);
/* Initializes the Swift TexturedRibbonSheet pool and emits the first star ribbon. */
void BattleAnim_StartEffect7TexturedRibbonSheet_Init(void) {
    sSwiftEmitTimer = 0;
    BattleAnim_ResetSharedEffectMatrix();
    TexturedRibbonSheet_Init();
    BattleAnim_StartEffect7TexturedRibbonSheet_Emit();
}

/* Updates the Swift ribbon sheet pool, emitting a new star every 3 frames until frame 1770. */
s32 BattleAnim_StartEffect7TexturedRibbonSheet_Update(void) {
    sSwiftEmitTimer++;
    if (sSwiftEmitTimer >= 0x709) {
        return -1;
    }
    if (sSwiftEmitTimer < 0x6EA && (sSwiftEmitTimer % 3) == 0) {
        BattleAnim_StartEffect7TexturedRibbonSheet_Emit();
    }
    return TexturedRibbonSheet_IsComplete();
}

extern s32 func_84162DE8();
/* Loads the shared effect matrix and draws all active Swift star models and ribbons. */
void BattleAnim_StartEffect7TexturedRibbonSheet_Draw(void) {
#define EMIT_GFX(pkt)                                                                                                  \
    {                                                                                                                  \
        Gfx *_g = (Gfx *)(pkt);                                                                                        \
        _g->words.w0 = 0xDA380003;                                                                                     \
        _g->words.w1 = (u32) & sSharedEffectModelMtx;                                                                             \
    }
    s32 temp = (s32)D_800D0510;
    D_800D0510++;
    EMIT_GFX(temp) D_800D0510 = func_84162DE8(D_800D0510);
}

extern void Radial20_StartYVelocityWave(f32, f32, f32, f32, f32, f32, s16, u8, u8, u8, u8, u8, u8, u8, f32, f32, f32, s16);
/* Emits one white Y-velocity wave Radial20 strand for String Shot and Spider Web. */
void BattleAnim_StartEffect33Radial20_Emit(void) {
    f32 x;
    f32 y;
    f32 z;
    f32 vx;
    f32 vy;
    f32 vz;
    f32 scale;
    s32 randomZ;
    s32 randomY;

    BattleAnim_CalcVectorAtToDm(&x, &y, &z, &vx, &vy, &vz);
    vx *= 8.0f;
    vy *= 4.0f;
    vz = 0.0f;
    vy += 6.0f;
    scale = BattleAnim_EffectSecondaryOwnerModelScale();
    randomY = guRandom();
    Radial20_StartYVelocityWave(
        x, y, z, vx, (((randomY % 5) * 0.1f) + vy) - 0.2f, (vz - (((randomZ = guRandom()) % 5) * 0.3f)) + 0.6f,
        2, 255, 255, 255, 100, 100,
        150, 150, 0.1f, scale, 3.0f * scale, 60);
}

/* Initializes the String Shot and Spider Web Radial20 strand pool and emits the first strand. */
void BattleAnim_StartEffect33Radial20_Init(void) {
    sStringShotEmitTimer = 0;
    BattleAnim_ResetSharedEffectMatrix();
    Radial20_ResetPool();
    BattleAnim_StartEffect33Radial20_Emit();
}

/* Updates the String Shot and Spider Web strands, emitting every 7 frames up to frame 120 and ending at 181. */
s32 BattleAnim_StartEffect33Radial20_Update(void) {
    sStringShotEmitTimer++;
    if (sStringShotEmitTimer >= 0xB5) {
        return -1;
    }
    if (sStringShotEmitTimer < 0x78 && (sStringShotEmitTimer % 7) == 0) {
        BattleAnim_StartEffect33Radial20_Emit();
    }
    return Radial20_IsComplete();
}

/* Loads the shared effect matrix and draws the String Shot and Spider Web Radial20 strands. */
void BattleAnim_StartEffect33Radial20_Draw(void) {
#define EMIT_GFX(pkt)                                                                                                  \
    {                                                                                                                  \
        Gfx *_g = (Gfx *)(pkt);                                                                                        \
        _g->words.w0 = 0xDA380003;                                                                                     \
        _g->words.w1 = (u32) & sSharedEffectModelMtx;                                                                             \
    }
    s32 temp = (s32)D_800D0510;
    D_800D0510++;
    EMIT_GFX(temp) D_800D0510 = func_8415DBBC(D_800D0510);
}

extern void func_8415BBA0(f32, f32, s32, s32, s32, s32, s32, s32, s32, s32);
/* Initializes the white Strip400 wrapping coil around the target on String Shot hit. */
void BattleAnim_EndEffect32Radial20_Init(void) {
    s32 sp3C;
    f32 sp38;
    f32 sp34;
    f32 sp30;

    BattleAnim_ResetSharedEffectMatrix();
    BattleAnim_EffectSecondaryOwnerBonePosition((s32)(u32)&sp34);
    sp30 = BattleAnim_EffectTertiaryOwnerModelScale();
    BattleAnim_ResetSharedEffectMatrix();
    func_8415BBA0(sp34, sp38, sp3C, *(s32 *)&sp30, 0xFF, 0xFF, 0xFF, 0x64, 0x96, 0x96);
}

/* Updates the String Shot hit-phase Strip400 wrapping coil. */
void BattleAnim_EndEffect32Radial20_Update(void) {
    func_8415BD48(0);
}

/* Loads the shared effect matrix and draws the String Shot hit-phase Strip400 coil. */
void BattleAnim_EndEffect32Radial20_Draw(void) {
#define EMIT_GFX(pkt)                                                                                                  \
    {                                                                                                                  \
        Gfx *_g = (Gfx *)(pkt);                                                                                        \
        _g->words.w0 = 0xDA380003;                                                                                     \
        _g->words.w1 = (u32) & sSharedEffectModelMtx;                                                                             \
    }
    s32 temp = (s32)D_800D0510;
    D_800D0510++;
    EMIT_GFX(temp) D_800D0510 = func_8415C2E0(D_800D0510);
}

extern void func_8415BBA0(f32, f32, s32, s32, s32, s32, s32, s32, s32, s32);
/* Initializes the yellow Strip400 wrapping coil around the target on Disable hit. */
void BattleAnim_EndEffect33Radial20_Init(void) {
    s32 sp3C;
    f32 sp38;
    f32 sp34;
    f32 sp30;

    BattleAnim_ResetSharedEffectMatrix();
    BattleAnim_EffectSecondaryOwnerBonePosition((s32)(u32)&sp34);
    sp30 = BattleAnim_EffectTertiaryOwnerModelScale();
    BattleAnim_ResetSharedEffectMatrix();
    func_8415BBA0(sp34, sp38, sp3C, *(s32 *)&sp30, 0xFF, 0xFF, 0x64, 0x96, 0x96, 0);
}

/* Updates the Disable hit-phase Strip400 wrapping coil. */
void BattleAnim_EndEffect33Radial20_Update(void) {
    func_8415BD48(0);
}

/* Loads the shared effect matrix and draws the Disable hit-phase Strip400 coil. */
void BattleAnim_EndEffect33Radial20_Draw(void) {
#define EMIT_GFX(pkt)                                                                                                  \
    {                                                                                                                  \
        Gfx *_g = (Gfx *)(pkt);                                                                                        \
        _g->words.w0 = 0xDA380003;                                                                                     \
        _g->words.w1 = (u32) & sSharedEffectModelMtx;                                                                             \
    }
    s32 temp = (s32)D_800D0510;
    D_800D0510++;
    EMIT_GFX(temp) D_800D0510 = func_8415C2E0(D_800D0510);
}

/* Emits one yellow Z-velocity wave Radial20 ribbon for Disable use. */
void BattleAnim_StartEffect98Radial20_EmitVariantD(void) {
    f32 x;
    f32 y;
    f32 z;
    f32 vx;
    f32 vy;
    f32 vz;
    f32 scale;
    s32 randomZ;
    s32 randomY;

    BattleAnim_CalcVectorAtToDm(&x, &y, &z, &vx, &vy, &vz);
    vx *= 8.0f;
    vy *= 4.0f;
    vz = 0.0f;
    vy += 6.0f;
    scale = BattleAnim_EffectSecondaryOwnerModelScale();
    randomY = guRandom();
    Radial20_StartZVelocityWave(x, y, z, vx, (((randomY % 4) * 0.01f) + vy) - 0.02f, (vz - (((randomZ = guRandom()) % 5) * 0.3f)) + 0.6f, 2, 255, 255, 100, 255, 150, 150, 0, 0.1f, scale, 4.0f * scale, 60);
}

/* Initializes the Disable use-phase Radial20 pool and emits the first yellow ribbon. */
void BattleAnim_StartEffect98Radial20_Init(void) {
    sDisableBeamEmitTimer = 0;
    BattleAnim_ResetSharedEffectMatrix();
    Radial20_ResetPool();
    BattleAnim_StartEffect98Radial20_EmitVariantD();
}

/* Updates the Disable use-phase Radial20 ribbons, emitting every 7 frames until frame 120 and ending at 181. */
s32 BattleAnim_StartEffect98Radial20_Update(void) {
    sDisableBeamEmitTimer++;
    if (sDisableBeamEmitTimer >= 0xB5) {
        return -1;
    }
    if (sDisableBeamEmitTimer < 0x78 && (sDisableBeamEmitTimer % 7) == 0) {
        BattleAnim_StartEffect98Radial20_EmitVariantD();
    }
    return Radial20_IsComplete();
}

/* Loads the shared effect matrix and draws the Disable use-phase Radial20 ribbons. */
void BattleAnim_StartEffect98Radial20_Draw(void) {
#define EMIT_GFX(pkt)                                                                                                  \
    {                                                                                                                  \
        Gfx *_g = (Gfx *)(pkt);                                                                                        \
        _g->words.w0 = 0xDA380003;                                                                                     \
        _g->words.w1 = (u32) & sSharedEffectModelMtx;                                                                             \
    }
    s32 temp = (s32)D_800D0510;
    D_800D0510++;
    EMIT_GFX(temp) D_800D0510 = func_8415DBBC(D_800D0510);
}

extern void TrailEffectPool_Init(void);
/* Initializes the 26-slot TrailEffectPool for Razor Leaf. */
void BattleAnim_StartEffect11Trail50Alt_Init(void) {
    sRazorLeafEmitTimer = 0;
    BattleAnim_ResetSharedEffectMatrix();
    TrailEffectPool_Init();
}

/* Spawns a jittered Razor Leaf projectile every even frame and updates the trail pool. */
s32 BattleAnim_StartEffect11Trail50Alt_Update(void) {
    f32 jitterX;
    struct {
        f32 x;
        f32 y;
        f32 z;
    } anchor;
    f32 x;
    f32 y;
    f32 z;
    f32 jitterY;
    f32 jitterZ;
    f32 velocity;
    f32 scale;

    sRazorLeafEmitTimer += 1;
    if ((sRazorLeafEmitTimer & 1) == 0) {
        scale = BattleAnim_EffectSecondaryOwnerModelScale();
        BattleAnim_EffectSecondaryOwnerAnchorPosition((f32 *)&anchor);
        jitterX = ((guRandom() % 50) - 25) * scale;
        x = jitterX + anchor.x;
        jitterY = ((guRandom() % 60) - 30) * scale;
        y = jitterY + anchor.y;
        jitterZ = ((guRandom() % 50) - 25) * scale;
        z = jitterZ + anchor.z;
        velocity = 10.0f;
        if ((f64)x > 0.0) {
            velocity = -velocity;
        }
        TrailEffectPool_Start(x, y, z, velocity, 0.0f, 0.0f, 255, 255, 255, 100, 0.3f, 1.0f, 4.0f, 30);
    }
    return TrailEffectPool_IsComplete();
}

extern s32 TrailEffectPool_Draw(s32, s32);
/* Loads the shared effect matrix and draws Razor Leaf trails using leaf texture index 0x22. */
void BattleAnim_StartEffect11Trail50Alt_Draw(void) {
    s32 temp = (s32)D_800D0510;
    D_800D0510++;
    gSPMatrix((Gfx *)(u32)temp, &sSharedEffectModelMtx, G_MTX_MODELVIEW | G_MTX_LOAD);
    D_800D0510 = TrailEffectPool_Draw(D_800D0510, 0x22);
}

/* Initializes the 26-slot TrailEffectPool for Petal Dance. */
void BattleAnim_StartEffect57Trail50_Init(void) {
    sPetalDanceEmitTimer = 0;
    BattleAnim_ResetSharedEffectMatrix();
    TrailEffectPool_Init();
}

/* Spawns a jittered Petal Dance projectile every even frame and updates the trail pool. */
s32 BattleAnim_StartEffect57Trail50_Update(void) {
    f32 jitterX;
    struct {
        f32 x;
        f32 y;
        f32 z;
    } anchor;
    f32 x;
    f32 y;
    f32 z;
    f32 jitterY;
    f32 jitterZ;
    f32 velocity;
    f32 scale;

    sPetalDanceEmitTimer += 1;
    if ((sPetalDanceEmitTimer & 1) == 0) {
        scale = BattleAnim_EffectSecondaryOwnerModelScale();
        BattleAnim_EffectSecondaryOwnerAnchorPosition((f32 *)&anchor);
        jitterX = ((guRandom() % 50) - 25) * scale;
        x = jitterX + anchor.x;
        jitterY = ((guRandom() % 60) - 30) * scale;
        y = jitterY + anchor.y;
        jitterZ = ((guRandom() % 50) - 25) * scale;
        z = jitterZ + anchor.z;
        velocity = 10.0f;
        if ((f64)x > 0.0) {
            velocity = -velocity;
        }
        TrailEffectPool_Start(x, y, z, velocity, 0.0f, 0.0f, 255, 255, 255, 100, 0.3f, 1.0f, 4.0f, 30);
    }
    return TrailEffectPool_IsComplete();
}

/* Loads the shared effect matrix and draws Petal Dance trails using petal texture index 0x23. */
void BattleAnim_StartEffect57Trail50_Draw(void) {
    s32 temp = (s32)D_800D0510;
    D_800D0510++;
    gSPMatrix((Gfx *)(u32)temp, &sSharedEffectModelMtx, G_MTX_MODELVIEW | G_MTX_LOAD);
    D_800D0510 = TrailEffectPool_Draw(D_800D0510, 0x23);
}

extern void func_8415F0D0(s32);
extern void func_841603A0(s32);
/* Initializes the 16x16 concentric ripple screen overlay grid for Hypnosis, Screech, and Snore. */
void BattleAnim_StartEffect42Trail40_Init(void) {
    s32 temp[3];
    BattleAnim_ResetSharedEffectMatrix();
    BattleAnim_EffectSecondaryOwnerAnchorPosition(temp);
    func_8415F0D0(0x708);
}

extern void func_8415F9A0(void);
/* Updates the concentric ripple overlay grid for Hypnosis, Screech, and Snore. */
void BattleAnim_StartEffect42Trail40_Update(void) {
    func_8415F9A0();
}

extern s32 func_8415FD8C();
/* Loads the shared effect matrix and draws the concentric ripple overlay grid for Hypnosis, Screech, and Snore. */
void BattleAnim_StartEffect42Trail40_Draw(void) {
#define EMIT_GFX(pkt)                                                                                                  \
    {                                                                                                                  \
        Gfx *_g = (Gfx *)(pkt);                                                                                        \
        _g->words.w0 = 0xDA380003;                                                                                     \
        _g->words.w1 = (u32) & sSharedEffectModelMtx;                                                                             \
    }
    s32 temp = (s32)D_800D0510;
    D_800D0510++;
    EMIT_GFX(temp) D_800D0510 = func_8415FD8C(D_800D0510);
}

/* Initializes the 16x16 multi-ripple phase overlay grid for Sing and Perish Song. */
void BattleAnim_StartEffect43Trail40Variant_Init(void) {
    s32 temp[3];
    BattleAnim_ResetSharedEffectMatrix();
    BattleAnim_EffectSecondaryOwnerAnchorPosition(temp);
    func_841603A0(0x708);
}

extern void func_84160CD8(void);
/* Updates the multi-ripple phase overlay grid for Sing and Perish Song. */
void BattleAnim_StartEffect43Trail40Variant_Update(void) {
    func_84160CD8();
}

extern s32 func_84161018();
/* Loads the shared effect matrix and draws the multi-ripple phase overlay grid for Sing and Perish Song. */
void BattleAnim_StartEffect43Trail40Variant_Draw(void) {
#define EMIT_GFX(pkt)                                                                                                  \
    {                                                                                                                  \
        Gfx *_g = (Gfx *)(pkt);                                                                                        \
        _g->words.w0 = 0xDA380003;                                                                                     \
        _g->words.w1 = (u32) & sSharedEffectModelMtx;                                                                             \
    }
    s32 temp = (s32)D_800D0510;
    D_800D0510++;
    EMIT_GFX(temp) D_800D0510 = func_84161018(D_800D0510);
}

/* Initializes the low-amplitude 16x16 ripple overlay grid for Growl, Supersonic, and Kinesis. */
void BattleAnim_StartEffect44Trail40GridAlt_Init(void) {
    s32 temp[3];
    extern void func_841614E0(s32);
    BattleAnim_ResetSharedEffectMatrix();
    BattleAnim_EffectSecondaryOwnerAnchorPosition(temp);
    func_841614E0(0x708);
}

extern void func_84161DAC(void);
/* Updates the low-amplitude 16x16 ripple overlay grid for Growl, Supersonic, and Kinesis. */
void BattleAnim_StartEffect44Trail40GridAlt_Update(void) {
    func_84161DAC();
}

extern s32 func_841621A4();
/* Loads the shared effect matrix and draws the low-amplitude 16x16 ripple overlay grid for Growl, Supersonic, and Kinesis. */
void BattleAnim_StartEffect44Trail40GridAlt_Draw(void) {
#define EMIT_GFX(pkt)                                                                                                  \
    {                                                                                                                  \
        Gfx *_g = (Gfx *)(pkt);                                                                                        \
        _g->words.w0 = 0xDA380003;                                                                                     \
        _g->words.w1 = (u32) & sSharedEffectModelMtx;                                                                             \
    }
    s32 temp = (s32)D_800D0510;
    D_800D0510++;
    EMIT_GFX(temp) D_800D0510 = func_841621A4(D_800D0510);
}

/* Initializes the FourStreamTrail pool for Sonic Boom. */
void BattleAnim_StartEffect45FourStreamTrail_Init(void) {
    sSonicBoomFrameTimer = 0;
    BattleAnim_ResetSharedEffectMatrix();
    FourStreamTrail_Init();
}

// Effect 45 update: spawns one four-stream trail per frame for frames 1-3 at the secondary
// owner bone position; returns -1 at frame 50, else FourStreamTrail_IsComplete() from frame 2.
// Same body as Pokemon Stadium 1 BattleAnim_StartEffect45FourStreamTrail_Update
// (src/fragments/battle_engine/battle_engine_343BA0.c there).
extern f32 __sinf(f32);
extern f32 __cosf(f32);
/* Spawns three angled Sonic Boom four-stream trails on frames 1-3 and updates them until frame 50. */
s32 BattleAnim_StartEffect45FourStreamTrail_Update(void) {
    s32 var_v1;
    Vec3f sp68;
    f32 sp64;
    f32 sp60;
    f32 sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    f32 sp4C;

    sSonicBoomFrameTimer += 1;
    if (sSonicBoomFrameTimer >= 50) {
        return -1;
    }

    if (sSonicBoomFrameTimer < 4) {
        BattleAnim_EffectSecondaryOwnerBonePosition((s32)(u32)&sp68);
        sp64 = sp68.x;
        sp60 = sp68.y;
        sp5C = sp68.z;
        sp58 = 1.0f;
        sp4C = (((sSonicBoomFrameTimer % 3) * M_PI_F) / 3.0) + (f64)DEG_TO_RAD(30);
        sp54 = (f64)__sinf(sp4C);
        sp50 = (f64)__cosf(sp4C);
        Math_NormalizeXYZ(&sp58, &sp54, &sp50);
        sp54 *= 20.0;
        sp50 *= 20.0;
        sp58 = 10.0f;
        if (sp64 < 0.0) {
            sp58 = -sp58;
        }
        FourStreamTrail_Start(sp64, sp60, sp5C, sp58, sp54, sp50, 192, 255, 255, 128, (((guRandom() % 2) * 2) - 1) * 0.3,
                              2.0f, 13.0f, 40);
    }

    if (sSonicBoomFrameTimer >= 2) {
        var_v1 = FourStreamTrail_IsComplete();
    } else {
        var_v1 = 0;
    }
    return var_v1;
}

extern s32 func_84164280(s32);
extern s32 OwnerLinkedFourStream_Draw(s32);
/* Loads the shared effect matrix and draws active Sonic Boom four-stream trails starting at frame 2. */
void BattleAnim_StartEffect45FourStreamTrail_Draw(void) {
    if (sSonicBoomFrameTimer >= 2) {
        s32 temp = (s32)D_800D0510;
        D_800D0510++;
        gSPMatrix((Gfx *)(u32)temp, &sSharedEffectModelMtx, G_MTX_MODELVIEW | G_MTX_LOAD);
        D_800D0510 = func_84164280(D_800D0510);
    }
}

/* Initializes the OwnerLinkedFourStream pool for Spike Cannon. */
void BattleAnim_StartEffect62OwnerLinkedFourStream_Init(void) {
    sSpikeCannonFrameTimer = 0;
    BattleAnim_ResetSharedEffectMatrix();
    OwnerLinkedFourStream_Init();
}

extern f32 __sinf(f32);
extern f32 __cosf(f32);
/* Spawns arcing Spike Cannon streams every 4 frames (up to 4) and updates the pool from frame 2. */
s32 BattleAnim_StartEffect62OwnerLinkedFourStream_Upda(void) {
    s32 result;
    f32 x;
    f32 y;
    f32 z;
    f32 vx;
    f32 vy;
    f32 vz;
    f32 angle;
    sSpikeCannonFrameTimer += 1;
    if ((sSpikeCannonFrameTimer >> 2) < 4 && (sSpikeCannonFrameTimer & 3) == 0) {
        BattleAnim_CalcVectorAtToDm(&x, &y, &z, &vx, &vy, &vz);
        angle = (2 - (((sSpikeCannonFrameTimer >> 2) + 2) % 3)) * DEG_TO_RAD(30) + 0.34906587f;
        vx *= 7.0f * __cosf(angle);
        vy = __sinf(angle) * 10.0f;
        vz = 0.0f;
        OwnerLinkedFourStream_Start(x, y, z, vx, vy, vz, 208, 255, 255, 128, 0.8f, 2.0f, 4.0f, 40);
    }
    if (sSpikeCannonFrameTimer >= 2) {
        result = OwnerLinkedFourStream_IsComplete();
    } else {
        result = 0;
    }
    return result;
}

/* Loads the shared effect matrix and draws active Spike Cannon streams starting at frame 2. */
void BattleAnim_StartEffect62OwnerLinkedFourStream_Draw(void) {
    if (sSpikeCannonFrameTimer >= 2) {
        s32 temp = (s32)D_800D0510;
        D_800D0510++;
        gSPMatrix((Gfx *)(u32)temp, &sSharedEffectModelMtx, G_MTX_MODELVIEW | G_MTX_LOAD);
        D_800D0510 = OwnerLinkedFourStream_Draw(D_800D0510);
    }
}

/* Initializes and launches one stinger projectile stream for Poison Sting, Twineedle, and Pin Missile. */
void BattleAnim_StartEffect67OwnerAnchoredFourStream_In(void) {
    Vec3f position;
    f32 x;
    f32 y;
    f32 z;
    f32 vx;
    f32 vy;
    f32 vz;
    sStingerStreamFrameTimer = 0;
    BattleAnim_ResetSharedEffectMatrix();
    OwnerAnchoredFourStream_Init();
    BattleAnim_CalcVectorAtToDm(&x, &y, &z, &vx, &vy, &vz);
    vx *= 5.0;
    vy *= 5.0;
    vz *= 5.0;
    OwnerAnchoredFourStream_Start(x, y, z, vx, vy, vz, 192, 255, 255, 160, 0.6f, 2.0f, 4.0f, 40);
    position.x = x;
    position.y = y;
    position.z = z;
    func_84109B88(position, 1);
}

/* Updates the stinger projectile stream each frame and terminates at frame 50. */
s32 BattleAnim_StartEffect67OwnerAnchoredFourStream_Up(void) {
    sStingerStreamFrameTimer++;
    if (sStingerStreamFrameTimer >= 0x32) {
        return -1;
    }
    return OwnerAnchoredFourStream_IsComplete();
}

extern s32 OwnerAnchoredFourStream_Draw();
/* Loads the shared effect matrix and draws active stinger projectile streams. */
void BattleAnim_StartEffect67OwnerAnchoredFourStream_Dr(void) {
#define EMIT_GFX(pkt)                                                                                                  \
    {                                                                                                                  \
        Gfx *_g = (Gfx *)(pkt);                                                                                        \
        _g->words.w0 = 0xDA380003;                                                                                     \
        _g->words.w1 = (u32) & sSharedEffectModelMtx;                                                                             \
    }
    s32 temp = (s32)D_800D0510;
    D_800D0510++;
    EMIT_GFX(temp) D_800D0510 = OwnerAnchoredFourStream_Draw(D_800D0510);
}

extern void func_8415C644(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, f32, f32, f32, s32);
/* Emits the Tri Attack triple-ribbon Radial20 beam (type 5) from attacker to target. */
void BattleAnim_StartEffect78Radial20_EmitVariantA(void) {
    f32 out[6];
    BattleAnim_CalcVectorAtToDm(&out[5], &out[4], &out[3], &out[2], &out[1], &out[0]);
    out[2] *= 6.0f;
    out[1] *= 6.0f;
    out[0] *= 6.0f;
    func_8415C644(out[5], out[4], out[3], out[2], out[1], out[0], 5, 0xFF, 0xFF, 0xFF, 0xB4, 0.3f, 2.0f, 20.0f, 0x3C);
}

/* Initializes the Tri Attack Radial20 pool and emits the triple-ribbon beam. */
void BattleAnim_StartEffect78Radial20_Init(void) {
    sTriAttackFrameTimer = 0;
    BattleAnim_ResetSharedEffectMatrix();
    Radial20_ResetPool();
    BattleAnim_StartEffect78Radial20_EmitVariantA();
}

/* Updates the Tri Attack Radial20 beam and ends at frame 181. */
s32 BattleAnim_StartEffect78Radial20_Update(void) {
    sTriAttackFrameTimer++;
    if (sTriAttackFrameTimer >= 0xB5) {
        return -1;
    }
    return Radial20_IsComplete();
}

/* Loads the shared effect matrix and draws the Tri Attack Radial20 beam and sparkles. */
void BattleAnim_StartEffect78Radial20_Draw(void) {
#define EMIT_GFX(pkt)                                                                                                  \
    {                                                                                                                  \
        Gfx *_g = (Gfx *)(pkt);                                                                                        \
        _g->words.w0 = 0xDA380003;                                                                                     \
        _g->words.w1 = (u32) & sSharedEffectModelMtx;                                                                             \
    }
    s32 temp = (s32)D_800D0510;
    D_800D0510++;
    EMIT_GFX(temp) D_800D0510 = func_8415DBBC(D_800D0510);
}

extern f32 __cosf(f32);
extern void DoubleTextureTrail_Spawn(f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, s16, s32, s32, s16, s16, s16, s16, s16, s16, s16, s16, S1_unk_D_843C2C00_024 *, S1_unk_D_843C2C00_024 *, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8);
extern void BattleAnim_SixSlotTrail_Spawn(s16, f32, f32, f32, f32, f32, f32, u8, u8, u8, u8, u8, u8, u8, u8, u8, f32, f32, f32, s16, s32, s32, s16, s16, s16, s16, s16, s16, s16, s16, S1_unk_D_843C2C00_024 *, S1_unk_D_843C2C00_024 *);
extern S1_unk_D_843C2C00_024 sAuroraBeamInnerCombineC1;
extern S1_unk_D_843C2C00_024 sAuroraBeamInnerCombineC2;
extern S1_unk_D_843C2C00_024 sAuroraBeamOuterCombineC1;
extern S1_unk_D_843C2C00_024 sAuroraBeamOuterCombineC2;
extern S1_unk_D_843C2C00_024 sIceBeamRibbonCombineC1;
extern S1_unk_D_843C2C00_024 sIceBeamRibbonCombineC2;
extern S1_unk_D_843C2C00_024 sPsybeamInnerCombineC1;
extern S1_unk_D_843C2C00_024 sPsybeamInnerCombineC2;
extern S1_unk_D_843C2C00_024 sPsybeamOuterCombineC1;
extern S1_unk_D_843C2C00_024 sPsybeamOuterCombineC2;
extern S1_unk_D_843C2C00_024 sEffect77InnerCombineC1;
extern S1_unk_D_843C2C00_024 sEffect77InnerCombineC2;
extern S1_unk_D_843C2C00_024 sEffect77OuterCombineC1;
extern S1_unk_D_843C2C00_024 sEffect77OuterCombineC2;
extern S1_unk_D_843C2C00_024 sSolarBeamTubeCombineC1;
extern S1_unk_D_843C2C00_024 sSolarBeamTubeCombineC2;

/* Spawns two concentric rainbow-colored DoubleTextureTrail tubes for Aurora Beam. */
void BattleAnim_StartEffect26DoubleTextureTrail_Emit(void) {
    f32 x;
    f32 y;
    f32 z;
    f32 vx;
    f32 vy;
    f32 vz;
    BattleAnim_CalcVectorAtToDm(&x, &y, &z, &vx, &vy, &vz);
    vx *= 10.0f;
    vy *= 10.0f;
    vz *= 10.0f;
    DoubleTextureTrail_Spawn(
        x, y, z, vx, vy, vz,
        0.0f, 5.0f, 1.2f, 2.0f, 10.0f, 20,
        19, 19, 6, 10, 15, 14,
        -3, 5, 0, 15, &sAuroraBeamInnerCombineC1, &sAuroraBeamInnerCombineC2,
        255, 255, 0, 150, 100, 255,
        0, 200, 50, 255, 150, 255,
        120);
    DoubleTextureTrail_Spawn(
        x, y, z, vx, vy, vz,
        0.0f, 5.0f, 1.2f, 3.0f, 15.0f, 20,
        19, 20, 2, 6, 0, 15,
        -4, 2, 0, 0, &sAuroraBeamOuterCombineC1, &sAuroraBeamOuterCombineC2,
        0, 255, 100, 150, 100, 100,
        0, 255, 200, 0, 0, 0,
        0);
}

extern void DoubleTextureTrail_InitPool(void);
/* Initializes the DoubleTextureTrail pool and seeds Aurora Beam. */
void BattleAnim_StartEffect26DoubleTextureTrail_Init(void) {
    BattleAnim_ResetSharedEffectMatrix();
    DoubleTextureTrail_InitPool();
    BattleAnim_StartEffect26DoubleTextureTrail_Emit();
}

extern void func_841677C4(void);
/* Advances the Aurora Beam DoubleTextureTrail pool. */
void BattleAnim_StartEffect26DoubleTextureTrail_Update(void) {
    func_841677C4();
}

extern s32 func_84168000();
/* Loads the shared effect matrix and draws Aurora Beam. */
void BattleAnim_StartEffect26DoubleTextureTrail_Draw(void) {
#define EMIT_GFX(pkt)                                                                                                  \
    {                                                                                                                  \
        Gfx *_g = (Gfx *)(pkt);                                                                                        \
        _g->words.w0 = 0xDA380003;                                                                                     \
        _g->words.w1 = (u32) & sSharedEffectModelMtx;                                                                             \
    }
    s32 temp = (s32)D_800D0510;
    D_800D0510++;
    EMIT_GFX(temp) D_800D0510 = func_84168000(D_800D0510);
}

extern f32 __cosf(f32);
/* Spawns one blue-white SixSlotTrail ribbon with randomized angular spread for Ice Beam. */
void BattleAnim_StartEffect47SixSlotTrail_Emit(void) {
    f32 x;
    f32 y;
    f32 z;
    f32 vx;
    f32 vy;
    f32 vz;
    BattleAnim_CalcVectorAtToDm(&x, &y, &z, &vx, &vy, &vz);
    vy += 0.2f * __cosf(((guRandom() % 10) * M_PI_F) / 10.0f);
    vz += 0.2f * __cosf(((guRandom() % 10) * M_PI_F) / 10.0f);
    vx *= 12.0f;
    vy *= 12.0f;
    vz *= 12.0f;
    BattleAnim_SixSlotTrail_Spawn(
        0, x, y, z, vx, vy,
        vz, 255, 255, 255, 255, 0,
        0, 100, 255, 255, 0.4f, 2.0f,
        20.0f, 60, 25, 25, 0, 10,
        0, 13, 0, 0, 0, 0,
        &sIceBeamRibbonCombineC1, &sIceBeamRibbonCombineC2);
}

extern void BattleAnim_SixSlotTrail_ResetPool(void);
/* Initializes the SixSlotTrail pool and emits the first Ice Beam ribbon. */
void BattleAnim_StartEffect47SixSlotTrail_Init(void) {
    sIceBeamEmitTimer = 0;
    BattleAnim_ResetSharedEffectMatrix();
    BattleAnim_SixSlotTrail_ResetPool();
    BattleAnim_StartEffect47SixSlotTrail_Emit();
}

extern s32 BattleAnim_SixSlotTrail_UpdateAll(void);
/* Emits a new Ice Beam ribbon every 10 frames and updates all active SixSlotTrail slots. */
s32 BattleAnim_StartEffect47SixSlotTrail_Update(void) {
    sIceBeamEmitTimer++;
    if ((sIceBeamEmitTimer % 10) == 0) {
        BattleAnim_StartEffect47SixSlotTrail_Emit();
    }
    return BattleAnim_SixSlotTrail_UpdateAll();
}

extern s32 BattleAnim_SixSlotTrail_DrawAll();
/* Loads the shared effect matrix and draws all active Ice Beam SixSlotTrail ribbons. */
void BattleAnim_StartEffect47SixSlotTrail_Draw(void) {
#define EMIT_GFX(pkt)                                                                                                  \
    {                                                                                                                  \
        Gfx *_g = (Gfx *)(pkt);                                                                                        \
        _g->words.w0 = 0xDA380003;                                                                                     \
        _g->words.w1 = (u32) & sSharedEffectModelMtx;                                                                             \
    }
    s32 temp = (s32)D_800D0510;
    D_800D0510++;
    EMIT_GFX(temp) D_800D0510 = BattleAnim_SixSlotTrail_DrawAll(D_800D0510);
}

/* Spawns two concentric psychedelic DoubleTextureTrail tubes for Psybeam. */
void BattleAnim_StartEffect4DoubleTextureTrail_Emit(void) {
    f32 x;
    f32 y;
    f32 z;
    f32 vx;
    f32 vy;
    f32 vz;
    BattleAnim_CalcVectorAtToDm(&x, &y, &z, &vx, &vy, &vz);
    vx *= 10.0f;
    vy *= 10.0f;
    vz *= 10.0f;
    DoubleTextureTrail_Spawn(
        x, y, z, vx, vy, vz,
        0.0f, 5.0f, 1.2f, 2.0f, 10.0f, 20,
        23, 23, 5, 10, 15, 15,
        -5, 5, 15, 15, &sPsybeamInnerCombineC1, &sPsybeamInnerCombineC2,
        200, 200, 0, 100, 0, 0,
        200, 0, 255, 0, 255, 0,
        90);
    DoubleTextureTrail_Spawn(
        x, y, z, vx, vy, vz,
        0.0f, 5.0f, 1.2f, 3.0f, 15.0f, 20,
        21, 21, -2, 10, 15, 15,
        5, 15, 15, 15, &sPsybeamOuterCombineC1, &sPsybeamOuterCombineC2,
        255, 50, 100, 200, 0, 100,
        50, 255, 255, 0, 0, 0,
        0);
}

/* Initializes the DoubleTextureTrail pool and seeds Psybeam. */
void BattleAnim_StartEffect4DoubleTextureTrail_Init(void) {
    BattleAnim_ResetSharedEffectMatrix();
    DoubleTextureTrail_InitPool();
    BattleAnim_StartEffect4DoubleTextureTrail_Emit();
}

/* Advances the Psybeam DoubleTextureTrail pool. */
void BattleAnim_StartEffect4DoubleTextureTrail_Update(void) {
    func_841677C4();
}

/* Loads the shared effect matrix and draws Psybeam. */
void BattleAnim_StartEffect4DoubleTextureTrail_Draw(void) {
#define EMIT_GFX(pkt)                                                                                                  \
    {                                                                                                                  \
        Gfx *_g = (Gfx *)(pkt);                                                                                        \
        _g->words.w0 = 0xDA380003;                                                                                     \
        _g->words.w1 = (u32) & sSharedEffectModelMtx;                                                                             \
    }
    s32 temp = (s32)D_800D0510;
    D_800D0510++;
    EMIT_GFX(temp) D_800D0510 = func_84168000(D_800D0510);
}

/* Spawns two concentric cyan-white DoubleTextureTrail tubes for unused beam effect slot 19. */
void BattleAnim_StartEffect77DoubleTextureTrail_Emit(void) {
    f32 x;
    f32 y;
    f32 z;
    f32 vx;
    f32 vy;
    f32 vz;
    BattleAnim_CalcVectorAtToDm(&x, &y, &z, &vx, &vy, &vz);
    vx *= 10.0f;
    vy *= 10.0f;
    vz *= 10.0f;
    DoubleTextureTrail_Spawn(
        x, y, z, vx, vy, vz,
        0.0f, 5.0f, 1.2f, 2.0f, 10.0f, 20,
        27, 28, -5, 20, 15, 13,
        -5, 20, 0, 14, &sEffect77InnerCombineC1, &sEffect77InnerCombineC2,
        255, 255, 255, 50, 100, 100,
        0, 255, 255, 200, 255, 255,
        150);
    DoubleTextureTrail_Spawn(
        x, y, z, vx, vy, vz,
        0.0f, 5.0f, 1.2f, 3.0f, 15.0f, 20,
        27, 28, 5, 15, 15, 14,
        0, 15, 15, 15, &sEffect77OuterCombineC1, &sEffect77OuterCombineC2,
        255, 255, 255, 50, 100, 100,
        100, 255, 255, 0, 0, 0,
        0);
}

/* Initializes the DoubleTextureTrail pool and seeds unused cyan-white beam slot 19. */
void BattleAnim_StartEffect77DoubleTextureTrail_Init(void) {
    BattleAnim_ResetSharedEffectMatrix();
    DoubleTextureTrail_InitPool();
    BattleAnim_StartEffect77DoubleTextureTrail_Emit();
}

/* Advances the DoubleTextureTrail pool for unused beam slot 19. */
void BattleAnim_StartEffect77DoubleTextureTrail_Update(void) {
    func_841677C4();
}

/* Loads the shared effect matrix and draws unused beam slot 19. */
void BattleAnim_StartEffect77DoubleTextureTrail_Draw(void) {
#define EMIT_GFX(pkt)                                                                                                  \
    {                                                                                                                  \
        Gfx *_g = (Gfx *)(pkt);                                                                                        \
        _g->words.w0 = 0xDA380003;                                                                                     \
        _g->words.w1 = (u32) & sSharedEffectModelMtx;                                                                             \
    }
    s32 temp = (s32)D_800D0510;
    D_800D0510++;
    EMIT_GFX(temp) D_800D0510 = func_84168000(D_800D0510);
}

/* Spawns a single white-yellow DoubleTextureTrail tube for SolarBeam. */
void BattleAnim_StartEffect70DoubleTextureTrail_Emit(void) {
    f32 x;
    f32 y;
    f32 z;
    f32 vx;
    f32 vy;
    f32 vz;
    BattleAnim_CalcVectorAtToDm(&x, &y, &z, &vx, &vy, &vz);
    vx *= 10.0f;
    vy *= 10.0f;
    vz *= 10.0f;
    DoubleTextureTrail_Spawn(
        x, y, z, vx, vy, vz,
        0.0f, 5.0f, 1.2f, 3.0f, 15.0f, 20,
        27, 24, 0, 20, 14, 15,
        0, 20, 15, 14, &sSolarBeamTubeCombineC1, &sSolarBeamTubeCombineC2,
        255, 255, 255, 150, 150, 255,
        255, 0, 255, 255, 255, 0,
        150);
}

/* Initializes the DoubleTextureTrail pool and seeds SolarBeam. */
void BattleAnim_StartEffect70DoubleTextureTrail_Init(void) {
    BattleAnim_ResetSharedEffectMatrix();
    DoubleTextureTrail_InitPool();
    BattleAnim_StartEffect70DoubleTextureTrail_Emit();
}

/* Advances the SolarBeam DoubleTextureTrail pool. */
void BattleAnim_StartEffect70DoubleTextureTrail_Update(void) {
    func_841677C4();
}

/* Loads the shared effect matrix and draws SolarBeam. */
void BattleAnim_StartEffect70DoubleTextureTrail_Draw(void) {
#define EMIT_GFX(pkt)                                                                                                  \
    {                                                                                                                  \
        Gfx *_g = (Gfx *)(pkt);                                                                                        \
        _g->words.w0 = 0xDA380003;                                                                                     \
        _g->words.w1 = (u32) & sSharedEffectModelMtx;                                                                             \
    }
    s32 temp = (s32)D_800D0510;
    D_800D0510++;
    EMIT_GFX(temp) D_800D0510 = func_84168000(D_800D0510);
}

extern S1_unk_D_843C2C00_024 sHyperBeamInnerCombineC1;
extern S1_unk_D_843C2C00_024 sHyperBeamInnerCombineC2;
extern S1_unk_D_843C2C00_024 sHyperBeamOuterCombineC1;
extern S1_unk_D_843C2C00_024 sHyperBeamOuterCombineC2;
extern S1_unk_D_843C2C00_024 sHyperBeamRibbonCombineC1;
extern S1_unk_D_843C2C00_024 sHyperBeamRibbonCombineC2;
/* Spawns two concentric orange-yellow DoubleTextureTrail core tubes for Hyper Beam. */
void BattleAnim_StartEffect39CombinedTrail_EmitDoubleTe(void) {
    f32 x;
    f32 y;
    f32 z;
    f32 vx;
    f32 vy;
    f32 vz;
    BattleAnim_CalcVectorAtToDm(&x, &y, &z, &vx, &vy, &vz);
    vx *= 12.0f;
    vy *= 12.0f;
    vz *= 12.0f;
    DoubleTextureTrail_Spawn(
        x, y, z, vx, vy, vz,
        0.0f, 5.0f, 1.2f, 2.0f, 10.0f, 20,
        21, 22, 5, 30, 0, 13,
        -5, 30, 15, 13, &sHyperBeamInnerCombineC1, &sHyperBeamInnerCombineC2,
        255, 255, 0, 255, 150, 50,
        0, 0, 255, 255, 200, 100,
        200);
    DoubleTextureTrail_Spawn(
        x, y, z, vx, vy, vz,
        0.0f, 5.0f, 1.2f, 3.0f, 15.0f, 20,
        27, 26, 6, 20, 14, 15,
        -3, 10, 0, 15, &sHyperBeamOuterCombineC1, &sHyperBeamOuterCombineC2,
        255, 255, 100, 150, 255, 255,
        100, 0, 200, 0, 0, 0,
        0);
}

extern f32 __cosf(f32);
/* Spawns one orange-yellow SixSlotTrail outer ribbon with wide spread for Hyper Beam. */
void BattleAnim_StartEffect39CombinedTrail_EmitSixSlot(void) {
    f32 x;
    f32 y;
    f32 z;
    f32 vx;
    f32 vy;
    f32 vz;
    BattleAnim_CalcVectorAtToDm(&x, &y, &z, &vx, &vy, &vz);
    vy += 0.4f * __cosf(((guRandom() % 10) * M_PI_F) / 10.0f);
    vz += 0.4f * __cosf(((guRandom() % 10) * M_PI_F) / 10.0f);
    vx *= 12.0f;
    vy *= 12.0f;
    vz *= 12.0f;
    BattleAnim_SixSlotTrail_Spawn(
        0, x, y, z, vx, vy,
        vz, 255, 255, 100, 50, 200,
        255, 50, 0, 255, 0.4f, 2.0f,
        5.0f, 60, 25, 25, 0, 20,
        0, 13, 0, 25, 0, 13,
        &sHyperBeamRibbonCombineC1, &sHyperBeamRibbonCombineC2);
}

/* Initializes both DoubleTextureTrail and SixSlotTrail pools and seeds Hyper Beam. */
void BattleAnim_StartEffect39CombinedTrail_Init(void) {
    BattleAnim_ResetSharedEffectMatrix();
    DoubleTextureTrail_InitPool();
    BattleAnim_StartEffect39CombinedTrail_EmitDoubleTe();
    BattleAnim_SixSlotTrail_ResetPool();
    BattleAnim_StartEffect39CombinedTrail_EmitSixSlot();
}

/* Updates Hyper Beam core tubes and outer ribbons, emitting a new outer ribbon every 10 frames. */
void BattleAnim_StartEffect39CombinedTrail_Update(void) {
    sHyperBeamEmitTimer++;
    if ((sHyperBeamEmitTimer % 10) == 0) {
        BattleAnim_StartEffect39CombinedTrail_EmitSixSlot();
    }
    BattleAnim_SixSlotTrail_UpdateAll();
    func_841677C4();
}

/* Loads the shared effect matrix and draws both Hyper Beam core tubes and outer ribbons. */
void BattleAnim_StartEffect39CombinedTrail_Draw(void) {
#define EMIT_GFX(pkt)                                                                                                  \
    {                                                                                                                  \
        Gfx *_g = (Gfx *)(pkt);                                                                                        \
        _g->words.w0 = 0xDA380003;                                                                                     \
        _g->words.w1 = (u32) & sSharedEffectModelMtx;                                                                             \
    }
    s32 temp = (s32)D_800D0510;
    D_800D0510++;
    EMIT_GFX(temp)
    D_800D0510 = func_84168000(D_800D0510);
    D_800D0510 = BattleAnim_SixSlotTrail_DrawAll(D_800D0510);
}

extern f32 D_8418C5F0;
extern f32 D_8418C5F4;
extern f32 __sinf(f32);
extern f32 __cosf(f32);

/* Computes the camera near-plane center, right, and up basis vectors for the Surf underwater screen quad. */
void BattleAnim_BuildTerrainCameraBounds(void *output) {
    S1_unk_D_86002F34_00C *camera = D_80094908;
    f32 eyeXOrHalfHeight;
    f32 eyeY;
    f32 eyeZ;
    f32 scaledSine;
    f32 atZ;
    f32 atY;
    f32 atX;
    f32 halfWidth;
    f32 sine;
    f32 nearPlane;
    f32 signedHalfHeight;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 upX;
    f32 upY;
    f32 upZ;
    f32 distance;
    f32 rightX;
    f32 rightY;
    f32 rightZ;
    f32 planeUpX;
    f32 planeUpY;
    f32 planeUpZ;
    f32 cosine;
    f32 fovy;
    f32 ratio;
    f32 aspect;
    f32 angle;

    eyeXOrHalfHeight = camera->unk_60.eye.x;
    eyeY = camera->unk_60.eye.y;
    eyeZ = camera->unk_60.eye.z;
    atX = camera->unk_60.at.x;
    atY = camera->unk_60.at.y;
    atZ = camera->unk_60.at.z;
    upX = camera->unk_60.up.x;
    upY = camera->unk_60.up.y;
    upZ = camera->unk_60.up.z;
    fovy = camera->unk_24.fovy;
    ratio = fovy / 30.0f;
    nearPlane = camera->unk_24.near;
    aspect = camera->unk_24.aspect;
    dx = atX - eyeXOrHalfHeight;
    dy = atY - eyeY;
    dz = atZ - eyeZ;
    Math_NormalizeXYZ(&dx, &dy, &dz);
    distance = nearPlane + 20.0f;
    ((f32 *)output)[0] = (distance * dx) + eyeXOrHalfHeight;
    ((f32 *)output)[1] = (distance * dy) + eyeY;
    ((f32 *)output)[2] = (distance * dz) + eyeZ;
    /* The center no longer needs the eye-X carrier; reuse it for the radius. */
    angle = (D_8418C5F0 * fovy) / 720.0f;
    cosine = __cosf(angle);
    if (cosine != 0.0f) {
        sine = __sinf(angle);
        scaledSine = sine * distance;
        signedHalfHeight = scaledSine / cosine;
        eyeXOrHalfHeight = signedHalfHeight;
    } else {
        eyeXOrHalfHeight = 0.0f;
    }
    eyeXOrHalfHeight = Math_AbsF32(eyeXOrHalfHeight);
    halfWidth = aspect * eyeXOrHalfHeight * ratio * D_8418C5F4;
    Vec3f_CrossProductComponents(dx, dy, dz, upX, upY, upZ, &rightX, &rightY, &rightZ);
    Vec3f_CrossProductComponents(dx, dy, dz, rightX, rightY, rightZ, &planeUpX, &planeUpY, &planeUpZ);
    Math_NormalizeXYZ(&rightX, &rightY, &rightZ);
    Math_NormalizeXYZ(&planeUpX, &planeUpY, &planeUpZ);
    ((f32 *)output)[3] = rightX * halfWidth;
    ((f32 *)output)[4] = rightY * halfWidth;
    ((f32 *)output)[5] = rightZ * halfWidth;
    ((f32 *)output)[6] = planeUpX * eyeXOrHalfHeight;
    ((f32 *)output)[7] = planeUpY * eyeXOrHalfHeight;
    ((f32 *)output)[8] = planeUpZ * eyeXOrHalfHeight;
}

/* Samples the interpolated Surf wave height and surface slope angle at world XZ coordinates. */
f32 BattleAnim_SampleTerrainHeightAndSlope(f32 x, f32 z, f32 *slope) {
    f32 cellX;
    f32 cellZ;
    f32 height;
    f32 ax;
    f32 ay;
    f32 az;
    f32 bx;
    f32 by;
    f32 bz;
    f32 cx;
    f32 cy;
    f32 cz;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dxB;
    f32 dzB;
    f32 dxD;
    f32 dzD;
    f32 angle;
    f32 distanceB;
    f32 distanceD;
    f32 relativeX;
    f32 relativeZ;
    f32 e1x;
    f32 e1y;
    f32 e1z;
    f32 e2x;
    f32 e2y;
    f32 e2z;
    f32 nx;
    f32 ny;
    f32 nz;
    f32 weightedX;
    f32 weightedZ;
    s32 i;
    s32 j;
    Fragment79TerrainPointView *point;

    cellX = ((x + 440.0f) / 150.0f) + 8.0f;
    cellZ = (z / 200.0f) + 8.0f;
    i = (s32)cellX;
    j = (s32)cellZ;
    if (i < 0) {
        i = 0;
    }
    if (i >= 15) {
        i = 14;
    }
    if (j < 0) {
        j = 0;
    }
    if (j >= 15) {
        j = 14;
    }
    point = &((Fragment79TerrainPointView (*)[16])(((u8 *)sSurfTerrainGridPtr) + 0x1010))[i][j];
    ax = point->field_00;
    ay = point->field_04;
    az = point->field_08;
    point = &((Fragment79TerrainPointView (*)[16])(((u8 *)sSurfTerrainGridPtr) + 0x1010))[i + 1][j];
    bx = point->field_00;
    by = point->field_04;
    bz = point->field_08;
    point = &((Fragment79TerrainPointView (*)[16])(((u8 *)sSurfTerrainGridPtr) + 0x1010))[i][j + 1];
    cx = point->field_00;
    cy = point->field_04;
    cz = point->field_08;
    point = &((Fragment79TerrainPointView (*)[16])(((u8 *)sSurfTerrainGridPtr) + 0x1010))[i + 1][j + 1];
    dx = point->field_00;
    dy = point->field_04;
    dz = point->field_08;
    dxB = bx - x;
    dzB = bz - z;
    dxD = dx - x;
    dzD = dz - z;
    distanceB = dxB * dxB + dzB * dzB;
    distanceD = dxD * dxD + dzD * dzD;
    if (distanceB <= distanceD) {
        e1x = bx - ax;
        e1y = by - ay;
        e1z = bz - az;
        e2x = cx - ax;
        e2y = cy - ay;
        e2z = cz - az;
        Vec3f_CrossProductComponents(e1x, e1y, e1z, e2x, e2y, e2z, &nx, &ny, &nz);
        if (ny != 0.0f) {
            relativeX = x - ax;
            relativeZ = z - az;
            weightedX = relativeX * nx;
            weightedZ = nz * relativeZ;
            height = ay - ((weightedX + weightedZ) / ny);
        } else {
            height = (ay + by + cy) / 3.0f;
        }
    } else {
        e1x = bx - dx;
        e1y = by - dy;
        e1z = bz - dz;
        e2x = cx - dx;
        e2y = cy - dy;
        e2z = cz - dz;
        Vec3f_CrossProductComponents(e1x, e1y, e1z, e2x, e2y, e2z, &nx, &ny, &nz);
        if (ny != 0.0f) {
            relativeX = x - dx;
            relativeZ = z - dz;
            weightedX = relativeX * nx;
            weightedZ = nz * relativeZ;
            height = dy - ((weightedX + weightedZ) / ny);
        } else {
            height = (dy + by + cy) / 3.0f;
        }
    }
    angle = (f32)MathUtil_Atan2s(ny, nx);
    angle = (angle * 360.0f) / 65536.0f;
    if (angle > 90.0f) {
        angle -= 180.0f;
    }
    if (angle < -90.0f) {
        angle += 180.0f;
    }
    *slope = angle;
    return height;
}

extern f32 __sinf(f32);

/* Advances the 16x16 Surf water heightmap wave propagation and damping step. */
s32 BattleAnim_UpdateTerrainGridWaves(void) {
    s32 i;
    s32 j;
    WaterHeightNode *ptr;
    f32 var_fv0;
    s32 temp_v0;
    WaterHeightMap *map;
    f32 tmp;

    sSurfTerrainGridPtr->unk_04++;
    if (sSurfTerrainGridPtr->unk_08 < sSurfTerrainGridPtr->unk_04) {
        return -1;
    }

    if (sSurfTerrainGridPtr->unk_04 < 60) {
        ptr = &((WaterHeightMap *)sSurfTerrainGridPtr)->nodes[0][0];
        for (j = 0; j < 16; j++) {
            ptr->rotation += (30.0 * __sinf((((sSurfTerrainGridPtr->unk_04 + j) % 15) * D_8418C5F8) / 15.0f)) + 10.0;
            ptr++;
        }
        ((WaterHeightMap *)sSurfTerrainGridPtr)->waveScale += D_8418C600;
    } else {
        ptr = (WaterHeightNode *)(((u8 *)sSurfTerrainGridPtr) + 0x1038);
        if (((sSurfTerrainGridPtr->unk_04 - 60) % 90) < 70) {
            for (j = 0; j < 13; j++) {
                if (0) {} // karodo
                if (ptr->rotation > 0.0) {
                    ptr->rotation -= 40.0;
                    if (ptr->rotation < 0.0) {
                        ptr->rotation = 0.0f;
                        if (j) {} // karodo
                    }
                }
                ptr++;
            }
        } else {
            ptr = (WaterHeightNode *)(((u8 *)sSurfTerrainGridPtr) + 0x1038);
            for (j = 0; j < 13; j++) {
                ptr->rotation += 30.0;
                ptr++;
            }
        }
        ((WaterHeightMap *)sSurfTerrainGridPtr)->waveScale += D_8418C608;
        if (((WaterHeightMap *)sSurfTerrainGridPtr)->waveScale > D_8418C610) {
            ((WaterHeightMap *)sSurfTerrainGridPtr)->waveScale = D_8418C618;
        }
    }

    map = (WaterHeightMap *)sSurfTerrainGridPtr;
    ptr = &map->nodes[0][0];
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 16; j++) {
            temp_v0 = 1;
            tmp = ptr->rotation;
            var_fv0 = 0.0f;
            if (i > 0) {
                temp_v0 = 2;
                var_fv0 += ((WaterHeightMap *)sSurfTerrainGridPtr)->nodes[i - 1][j].rotation - tmp;
            }
            if ((!ptr) && (!ptr)) {} // FAKE: duplicated empty test; without it the function does not match (fd 455)
            if (j > 0) {
                var_fv0 += ((WaterHeightMap *)sSurfTerrainGridPtr)->nodes[i][j - 1].rotation - tmp;
            }
            if (j < 15) {
                var_fv0 += ((WaterHeightMap *)sSurfTerrainGridPtr)->nodes[i][j + 1].rotation - tmp;
            }
            // FAKE: temp_v0 is never read; without these dead updates the function does not match (fd 2495)
            temp_v0++;
            temp_v0++;
            if (temp_v0) {}
            ptr->unk_0C = (var_fv0 * ((WaterHeightMap *)sSurfTerrainGridPtr)->waveScale) + tmp;
            ptr++;
        }
    }

    ptr = &((WaterHeightMap *)sSurfTerrainGridPtr)->nodes[0][0];
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 16; j++, ptr++) {
            ptr->rotation = ptr->unk_0C;
            if (ptr->rotation < 0.0) {
                ptr->rotation = 0.0f;
            }
        }
    }

    return 0;
}

/* Initializes the 16x16 Surf terrain heightmap coordinates, duration, UV scroll state, and optional warmup frames. */
void BattleAnim_InitializeTerrainGrid(s32 orientation, s16 warmup, s32 duration) {
    s32 i;
    s32 j;
    Fragment79TerrainPointView *point;

    sSurfGridEndTriggered = 0;
    sSurfTerrainGridPtr->unk_04 = 0;
    *(f32 *)sSurfTerrainGridPtr = 0.0f;
    sSurfTerrainGridPtr->unk_06 = warmup;
    sSurfTerrainGridPtr->unk_08 = 30000;
    point = (Fragment79TerrainPointView *)(((u8 *)sSurfTerrainGridPtr) + 0x1010);
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 16; j++) {
            point->field_00 = (f32)orientation * (((f32)i * 150.0f - 1200.0f) - 440.0f);
            point->field_04 = 1.0f;
            point->field_08 = (f32)j * 200.0f - 1600.0f;
            point->field_0C = 1.0f;
            point->value = 0;
            point++;
        }
    }
    sSurfWaterTile0Scroll = 0;
    sSurfWaterTile1Scroll = 8;
    if (warmup > 0) {
        for (i = 0; i < warmup; i++) {
            BattleAnim_UpdateTerrainGridWaves();
        }
        BattleAnim_BuildTerrainCameraBounds(sSurfCameraBoundsPtr);
    }
}

/* Sets the vertex alpha value on all interior 14x14 points of the Surf terrain grid. */
void BattleAnim_SetTerrainGridPointValue(u8 value) {
    Fragment79TerrainPointView *point;
    s32 i;
    s32 j;

    for (i = 1; i < 15; i++) {
        for (j = 1; j < 15; j++) {
            point = &((Fragment79TerrainPointView (*)[16])(((u8 *)sSurfTerrainGridPtr) + 0x1010))[i][j];
            point->value = value;
        }
    }
}

/* Triggers Surf end-phase timer on signal, advances wave simulation, and scrolls dual water UV offsets. */
void BattleAnim_UpdateTerrainGrid(void) {
    s32 status;

    status = (s32)BattleAnim_GetImpactPhaseFlag();
    if (status == 1 && sSurfGridEndTriggered == 0) {
        sSurfTerrainGridPtr->unk_08 = sSurfTerrainGridPtr->unk_04 + 0x463C;
        sSurfGridEndTriggered = 1;
    }
    BattleAnim_UpdateTerrainGridWaves();
    sSurfWaterTile0Scroll = (sSurfWaterTile0Scroll + 2) & 0x3FFF;
    sSurfWaterTile1Scroll = (sSurfWaterTile1Scroll - 1) & 0x3FFF;
}

/* Builds 256 vertices, renders the dual-textured 16x16 Surf water surface, and draws an underwater near-plane quad when submerged. */
Gfx *BattleAnim_DrawTerrainGrid(Gfx *gfx) {
    s32 i;
    s32 j;
    s32 r;
    s32 c;
    Vtx *vtx;
    Vtx *quad;
    Fragment79TerrainPointView *point;
    s16 alpha;
    Mtx *mtx;
    f32 x0;
    f32 z0;
    f32 x1;
    f32 z1;
    f32 x2;
    f32 y2;
    f32 z2;
    f32 h1;
    f32 h2;
    f32 x3;
    f32 slope;
    f32 y3;
    f32 cx;
    f32 cy;
    f32 cz;
    f32 rx;
    f32 ry;
    f32 rz;
    f32 ux;
    f32 uy;
    f32 uz;
    f32 z3;
    s32 fade;

    sSurfTerrainGridPtr->unk_0C = Gfx_AllocDisplayList(0x1000);
    vtx = ((Vtx *)sSurfTerrainGridPtr->unk_0C);
    point = (Fragment79TerrainPointView *)(((u8 *)sSurfTerrainGridPtr) + 0x1010);
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 16; j++) {
            vtx->v.ob[0] = point->field_00;
            vtx->v.ob[1] = point->field_04;
            vtx->v.ob[2] = point->field_08;
            vtx->v.tc[0] = (i * 0x800) / 3;
            vtx->v.tc[1] = (j * 0x800) / 3;
            vtx->v.cn[3] = point->value;
            vtx++;
            point++;
        }
    }
    gSPDisplayList(gfx++, sSurfWaterSurfaceSetupDL);
    gDPPipeSync(gfx++);
    fade = 20;
    if (sSurfTerrainGridPtr->unk_04 < fade) {
        alpha = sSurfTerrainGridPtr->unk_04 * 255 / fade;
    } else if (sSurfTerrainGridPtr->unk_08 - fade < sSurfTerrainGridPtr->unk_04) {
        alpha = (sSurfTerrainGridPtr->unk_08 - sSurfTerrainGridPtr->unk_04) * 255 / fade;
    } else {
        alpha = 255;
    }
    BattleAnim_SetTerrainGridPointValue(alpha);
    gDPSetPrimColor(gfx++, 0, 0x7D, 0xAF, 0xFF, 0xFF, 0xFF);
    gDPSetEnvColor(gfx++, 0x00, 0x28, 0xAF, 0x37);
    gDPSetBlendColor(gfx++, 0xFF, 0xFF, 0xFF, 0xFF);
    gDPLoadMultiTile_4b(gfx++, sBattleAnimAssetPointers[0x1F], 0, G_TX_RENDERTILE, G_IM_FMT_I, 32, 32, 0, 0, 31, 31, 0, G_TX_WRAP, G_TX_WRAP, 5, 5, 1, 1);
    gDPSetTileSize(gfx++, G_TX_RENDERTILE, sSurfWaterTile0Scroll, 0, sSurfWaterTile0Scroll + 31, 31);
    gDPLoadMultiTile_4b(gfx++, sBattleAnimAssetPointers[0x20], 0x100, 1, G_IM_FMT_I, 32, 32, 0, 0, 31, 31, 0, G_TX_WRAP, G_TX_WRAP, 5, 5, 0, 0);
    gDPSetTileSize(gfx++, 1, sSurfWaterTile1Scroll, 0, sSurfWaterTile1Scroll + 31, 31);
    vtx = ((Vtx *)sSurfTerrainGridPtr->unk_0C);
    for (i = 0; i < 15; i++) {
        for (j = 0; j < 15; j++) {
            c = i * 16 + j;
            gSPVertex(gfx++, &vtx[c], 1, 0);
            gSPVertex(gfx++, &vtx[c + 1], 1, 1);
            gSPVertex(gfx++, &vtx[c + 16], 1, 2);
            gSPVertex(gfx++, &vtx[c + 17], 1, 3);
            gSP2Triangles(gfx++, 0, 2, 1, 0, 2, 3, 1, 0);
        }
    }
    BattleAnim_BuildTerrainCameraBounds(sSurfCameraBoundsPtr);
    cx = ((f32 *)sSurfCameraBoundsPtr)[0] * 10.0f;
    cy = ((f32 *)sSurfCameraBoundsPtr)[1] * 10.0f;
    cz = ((f32 *)sSurfCameraBoundsPtr)[2] * 10.0f;
    rx = ((f32 *)sSurfCameraBoundsPtr)[3] * 10.0f;
    ry = ((f32 *)sSurfCameraBoundsPtr)[4] * 10.0f;
    rz = ((f32 *)sSurfCameraBoundsPtr)[5] * 10.0f;
    ux = ((f32 *)sSurfCameraBoundsPtr)[6] * 10.0f;
    uy = ((f32 *)sSurfCameraBoundsPtr)[7] * 10.0f;
    uz = ((f32 *)sSurfCameraBoundsPtr)[8] * 10.0f;
    x0 = cx - rx - ux;
    z0 = cz - rz - uz;
    x1 = cx + rx - ux;
    z1 = cz + rz - uz;
    x2 = cx - rx + ux;
    y2 = cy - ry + uy;
    z2 = cz - rz + uz;
    x3 = cx + rx + ux;
    y3 = cy + ry + uy;
    z3 = cz + rz + uz;
    h1 = BattleAnim_SampleTerrainHeightAndSlope(x2 / 10.0f, z2 / 10.0f, &slope) * 10.0f;
    h2 = BattleAnim_SampleTerrainHeightAndSlope(x3 / 10.0f, z3 / 10.0f, &slope) * 10.0f;
    if (y2 < h1 || y3 < h2) {
        quad = Gfx_AllocDisplayList(sizeof(Vtx) * 4);
        quad[0].v.ob[0] = x0;
        quad[0].v.ob[1] = h1;
        quad[0].v.ob[2] = z0;
        quad[0].v.tc[0] = 0;
        quad[0].v.tc[1] = 0;
        quad[1].v.ob[0] = x1;
        quad[1].v.ob[1] = h2;
        quad[1].v.ob[2] = z1;
        quad[1].v.tc[0] = 0x3E0;
        quad[1].v.tc[1] = 0;
        quad[2].v.ob[0] = x2;
        quad[2].v.ob[1] = y2;
        quad[2].v.ob[2] = z2;
        quad[2].v.tc[0] = 0;
        quad[2].v.tc[1] = 0x3E0;
        quad[3].v.ob[0] = x3;
        quad[3].v.ob[1] = y3;
        quad[3].v.ob[2] = z3;
        quad[3].v.tc[0] = 0x3E0;
        quad[3].v.tc[1] = 0x3E0;
        gSPDisplayList(gfx++, sSurfUnderwaterQuadSetupDL);
        gDPLoadMultiTile_4b(gfx++, sBattleAnimAssetPointers[0x21], 0, G_TX_RENDERTILE, G_IM_FMT_I, 32, 32, 0, 0, 31, 31, 0, G_TX_WRAP, G_TX_WRAP, 5, 5, 15, 0);
        gDPSetTileSize(gfx++, G_TX_RENDERTILE, 0, sSurfWaterTile0Scroll, 31, sSurfWaterTile0Scroll + 31);
        gDPLoadMultiTile_4b(gfx++, sBattleAnimAssetPointers[0x21], 0x100, 1, G_IM_FMT_I, 32, 32, 0, 0, 31, 31, 0, G_TX_WRAP, G_TX_WRAP, 5, 5, 14, 0);
        gDPSetTileSize(gfx++, 1, 0, sSurfWaterTile1Scroll, 31, sSurfWaterTile1Scroll + 31);
        mtx = Gfx_AllocDisplayList(sizeof(Mtx));
        guScale(mtx, D_8418C61C, D_8418C61C, D_8418C61C);
        gSPMatrix(gfx++, mtx, G_MTX_NOPUSH | G_MTX_MUL | G_MTX_MODELVIEW);
        gSPVertex(gfx++, quad, 4, 0);
        gSP2Triangles(gfx++, 0, 2, 1, 0, 2, 3, 1, 0);
    }
    return gfx;
}
