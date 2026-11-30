#ifndef _FRAGMENT26_H_
#define _FRAGMENT26_H_

#include "global.h"

#ifdef VERSION_US

typedef struct { u8 pad_00[4]; s16 count; u8 pad_06[2]; s16 *values; } Func810006C4Table;

typedef struct {
    u8 pad[8];
    s16 *times;
    u8 *values;
} ParticleFiveChannelTrack26;

typedef struct {
    u8 pad[8];
    s16 *times;
    u8 padC[4];
    u8 *colors;
} ParticleColorTrack26;

typedef struct {
    u8 pad[4];
    s16 count;
    u8 pad6[2];
    s16 *times;
    u8 *values;
} ParticleSplineFive26;

typedef struct {
    u8 pad[4];
    s16 count;
    u8 pad6[2];
    s16 *times;
    u8 padC[4];
    u8 *values;
} ParticleSplineColors26;

typedef struct {
    u8 format;
    u8 size;
    u8 cms;
    u8 cmt;
    u8 masks;
    u8 maskt;
    u8 shifts;
    u8 shiftt;
    s16 width;
    s16 height;
} ParticleTextureTile26;

typedef struct {
    u32 count;
    void **textures;
} ParticleTextureSequence26;

typedef struct {
    s16 values[6];
} ParticleTileSettings26;

typedef struct {
    s16 unused;
    s16 mode;
    ParticleTileSettings26 *tile;
    u32 unused8;
    ParticleTextureSequence26 *sequence;
} ParticleTextureAnimation26;

typedef struct {
    void *texture;
    u32 unused4;
    u32 format;
} ParticleTextureBase26;

typedef struct {
    ParticleTextureBase26 *base;
    ParticleTextureAnimation26 *animation;
} ParticleTextureSettings26;

typedef struct {
    u8 pad[0x1A];
    s16 kind;
    u8 pad1C;
    u8 opacity;
} ParticleCombineContext26;

typedef struct { unsigned char pad_00[0x1C]; u8 unk_1C; } Func810033DCGlobalG2;

typedef struct {
    u8 colorA0;
    u8 colorB0;
    u8 colorC0;
    u8 colorD0;
    u8 alphaA0;
    u8 alphaB0;
    u8 alphaC0;
    u8 alphaD0;
    u8 colorA1;
    u8 colorB1;
    u8 colorC1;
    u8 colorD1;
    u8 alphaA1;
    u8 alphaB1;
    u8 alphaC1;
    u8 alphaD1;
} ParticleCombineFields26;

typedef struct { s16 first; s16 second; } Func810023ACRangeA;

typedef struct { u8 pad[0x44]; void *flag; s32 value; } Func810023ACContextA;

typedef struct { u8 pad[0x7F]; u8 value; } Func810023ACInputA;

typedef struct { u8 r; u8 g; u8 b; u8 a; } DispatchEnv26;

typedef struct { u8 r; u8 g; u8 b; u8 a; u8 lod; } DispatchPrim26;

typedef struct { ParticleCombineFields26 *combine; DispatchPrim26 *prim; DispatchEnv26 *env; } DispatchColor26;

typedef struct { s16 type; s16 count; s16 keys; s16 pad; s16 *times; DispatchPrim26 *prim; DispatchEnv26 *env; } DispatchTrack26;

typedef struct { s16 selector; s16 mode; void *tile; DispatchTrack26 *track; void *sequence; } DispatchAnimation26;

typedef struct { u32 geometry; u16 s; u16 t; } DispatchGeometry26;

typedef struct { ParticleTextureBase26 *base; DispatchAnimation26 *animation; DispatchColor26 *color; DispatchGeometry26 *geometry; } DispatchLayer26;

typedef struct { DispatchLayer26 *primary; DispatchLayer26 *secondary; } DispatchLayers26;

typedef struct { u8 pad[0x14]; u8 *object; u8 pad18[2]; s16 kind; u8 pad1C; u8 opacity; } DispatchContext26;

typedef struct { u8 pad[0x84]; u8 pr; u8 pg; u8 pb; u8 pa; u8 pad88[3]; u8 er; u8 eg; u8 eb; u8 ea; } DispatchObject26;

typedef struct {
    unsigned char pad_00[3];
    u8 unk_03;
    unsigned char pad_04[0x10];
    void *unk_14;
} Func8100338CStateK;

typedef struct { unsigned char pad_00[3]; u8 unk_03; unsigned char pad_04[0x10]; void *unk_14; } Func810033DCStateG2;

typedef struct {
    unsigned char pad_00[3];
    u8 unk_03;
    unsigned char pad_04[0x10];
    void *unk_14;
} Func8100343CState;

typedef struct {
    unsigned char pad_00[3];
    u8 unk_03;
    unsigned char pad_04[0x10];
    void *unk_14;
} Func810034C0StateD;

typedef union { s16 packed; struct { s8 red, green, blue; u8 alpha; } color; } ParticleVertexTail26;

typedef struct { s16 xyz[3]; u16 flag; s16 uv[2]; ParticleVertexTail26 tail; } ParticleVertex26;

typedef struct { u8 pad[0x20]; void *vertices; u8 pad24[2]; s16 count; } ParticleMeshCopy26;

typedef struct { u8 pad[0x87]; u8 opacity; } ParticleOpacityCopy26;

typedef struct { u8 pad[0x14]; ParticleOpacityCopy26 *object; } ParticleMeshContextCopy26;

typedef struct { s16 pad; s16 count; ParticleVertex26 *source; ParticleOpacityCopy26 *object; } ParticleCopyShort26;

typedef struct { s16 mode; s16 period; } ParticleSettings26;

typedef struct { u8 pad[0x14]; ParticleSettings26 *settings; u8 color[3]; u8 pad1b; s16 x; s16 y; } ParticleNode26;

typedef struct { u8 pad[0x1e]; s16 x; s16 y; } ParticleCoords26;

typedef struct {
    u32 segments[2];
    u32 textures[1];
} DisplayListAddresses26;

typedef struct {
    unsigned char pad[0x14];
    u32* addresses;
    Gfx* gfx;
} Func810038BCState;

typedef struct {
    unsigned char pad[0x14];
    u32 *addresses;
    Gfx *gfx;
} Func81003A74State;

typedef struct {
    unsigned char pad[0x14];
    u32 *textures;
    Gfx *gfx;
} TextureState81003B78h2;

typedef struct {
    unsigned char pad_00[0x1A];
    s16 modelId;
    unsigned char pad_1C[0x24];
    s16 unk_40;
    unsigned char pad_42[6];
    s32 unk_48;
} GlobalState81003B78h2;

typedef struct {
    u16 unk_00;
    u16 unk_02;
    u16 unk_04;
} Func81003CC0Range;

typedef struct {
    u8 unk_00;
    u8 unk_01;
} Func81003CC0Flag;

typedef struct {
    u8 pad[4];
    Func81003CC0Flag *flag;
    u8 pad_08[12];
    Func81003CC0Range *range;
} Func81003CC0State;

typedef struct {
    u8 pad_00[0x40];
    s16 unk_40;
    u8 pad_42[6];
    u32 unk_48;
} Func81003CC0Global;

typedef struct {
    u8 pad_00[0x14];
    void *unk_14;
    u8 pad_18[4];
    u16 unk_1C;
    u8 pad_1E[2];
    s16 unk_20;
} Func81003D50StateAlt;

typedef struct {
    u8 pad_00[0x0C];
    void *unk_0C;
    s32 unk_10;
} Func81003D50TableAlt;

typedef struct {
    u8 pad_00[0x14];
    void *unk_14;
    u8 pad_18[4];
    u16 unk_1C;
    u8 pad_1E[2];
    s16 unk_20;
} Func81003DACStateAlt;

typedef struct {
    u8 pad_00[0x10];
    void *unk_10;
} Func81003DACResultAlt;

typedef struct {
    u8 pad_00[0x0A];
    u16 unk_0A;
} Func81003DACEntryAlt;

typedef struct {
    u8 pad_00[0x2C];
    s32 (*callback)(s32, s32);
} Func81003DACGlobalAlt;

typedef struct { f32 x; f32 y; f32 z; } Vec3Local;

typedef struct {
    s16 active; u8 pad_02[2];
    Vec3Local position; Vec3Local velocity; Vec3Local scale;
    s16 misc; u8 pad_2A[2];
} Func81003E60State;

typedef struct {
    u8 pad[8];
    u8 *pool;
} Func81003ECCHeaderRetry;

typedef struct {
    s16 active;
    u8 pad_02[2];
    u8 data[0x28];
} Func81003E60StateRetry;

typedef struct {
    u8 unknown[6];
    s16 enabled;
    u8 *pool;
} ParticlePoolHeader26;

typedef struct {
    u8 unknown[0x1A];
    s16 model_id;
    u8 unknown_1C;
    u8 opacity;
    u8 unknown_1E[0x12];
    Vec3Local scale;
    u8 unknown_3C[4];
    s16 animation_id;
    u8 unknown_42[6];
    s32 frame_fixed;
} ParticleEffectModel26;

typedef struct {
    s16 frames[6];
} ParticleTriggerFrames26;

typedef struct { s16 active; u8 data[0x2A]; } Func81005480Slot;

typedef struct { f32 mf[4][4]; } ParticleMatrixF26;

typedef struct { u8 r, g, b; } ParticleRgb26;

typedef struct { u32 setup, geometry; u32 textures[8]; } ParticleRenderResources26;

typedef struct { u8 unknown[2]; u8 flags; } ParticleRenderFlags26;

typedef struct { u8 unknown[0x2C]; void *(*query)(s32, s32); } ParticleRenderController26;

typedef struct {
    u8 unknown[0x14];
    void *addresses;
    Gfx *gfx;
} ParticleDisplayListState26;

typedef struct {
    u32 segments[2];
    u32 textures[1];
} Func810059D0Addresses;

typedef struct {
    unsigned char pad[0x14];
    u32 *addresses;
    Gfx *gfx;
} ScrollingDualTextureState26;

typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x04 */ u32 unk_04[8];
} unk_func_81005E00;

typedef struct Func81005F38State {
    unsigned char pad[0x14];
    u32 *addresses;
    Gfx *gfx;
} Func81005F38State;

#endif


/* Function prototypes */
#ifdef VERSION_US
u32 ParticleGfx_GetFrameDivisor(s32 arg0);
void func_810001D4(Gfx *gfx, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, u32 arg7);
void func_81000248(Gfx *gfx, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, u32 arg7);
Gfx * ParticleGfx_LoadTextureBlock4ToList(Gfx *gfx, u8 *texture, s32 fmt, s32 width, s32 height, s32 cms, s32 cmt, s32 masks, s32 maskt, s32 shifts, s32 shiftt);
void ParticleGfx_LoadTextureI4ToList(Gfx *gfx, u8 *texture, s32 width, s32 height);
u8 func_81000550(u8 firstTime, u8 secondTime, u8 firstValue, u8 secondValue, u8 position);
s16 func_810006C4(Func810006C4Table *arg0, u32 arg1);
u8 * func_8100072C(u8 *dest, void *settings, u32 frame);
u8 * func_81000894(u8 *dest, void *settings, u32 frame);
u8 func_810009C0(s32 count, u8 *times, u8 *values, u8 frame);
u8 * func_81000E54(u8 *dest, ParticleSplineFive26 *settings, u32 frame);
u8 * func_8100107C(u8 *dest, ParticleSplineColors26 *settings, u32 frame);
Gfx * func_8100124C(Gfx *gfx, void *texture, u32 metadata, s32 tmem, s32 tile);
Gfx * func_81001F14(Gfx *gfx, ParticleTextureSettings26 *settings, s32 format, s32 tile, u32 frame);
void func_810020E0(Gfx *gfx, ParticleCombineFields26 *values, s32 mode, u8 selector);
s32 func_810023AC(Func810023ACRangeA *arg0, u8 *arg1, Func810023ACContextA *arg2);
s32 func_810024E0(s32 address, void *layerData, s32 mode, u8 *explicitObject, u8 selector);
void func_8100338C(s32 arg0, Func8100338CStateK *state);
void func_810033DC(s32 arg0, Func810033DCStateG2 *state);
void func_8100343C(s32 arg0, Func8100343CState *state);
void func_8100348C(s32 arg0, s32 arg1);
void func_810034C0(s32 arg0, Func810034C0StateD *state);
void func_81003510(s32 arg0);
void func_81003524(s32 arg0, s32 arg1);
void func_81003680(s32 event, ParticleNode26 *node);
void func_81003750(u8 *arg0, s32 arg1);
void func_8100375C(u8 *arg0, s32 arg1);
s32 func_81003768(s32 event, u8 *node);
void DisplayList_InitIndexedTextureSegment(s32 arg0, Func810038BCState* state);
void DisplayList_InitTwoSegmentChain(s32 arg0, Func810038BCState* state);
void func_810039CC(s32 arg0, Func810038BCState* state);
void DisplayList_BuildOptionalPlusSegment(Gfx *gfx, u32 *addresses);
void func_81003A74(s32 arg0, Func81003A74State *state);
Gfx * DisplayList_BuildSelectedTextureSegment(Gfx *gfx, u32 *textures, s32 index);
void DisplayList_InitSelectedTextureSegment(s32 arg0, TextureState81003B78h2 *state);
void DisplayList_SetFlagInRange(s32 arg0, Func81003CC0State *arg1);
void DisplayList_SetFlagOutOfRange(s32 arg0, Func81003CC0State *arg1);
void func_81003D50(Func81003D50StateAlt *arg0, s32 arg1, Func81003D50TableAlt *arg2);
void func_81003DAC(s32 arg0, Func81003DACStateAlt *arg1);
void func_81003ECC(void *context);
void func_81003F44(void);
void Particle31_SpawnSpeciesEffect(Func81003E60State *slot);
void Particle31_UpdateSpeciesEffectTrigger(Func81003E60State *slot);
Gfx * Particle31_BuildDisplayList(Gfx *gfx, Func81005480Slot *slots, void *arg2, s16 arg3);
void Particle31_DisplayListCallback(s32 phase, ParticleDisplayListState26 *state);
void func_81005628(u8 *arg0);
void func_81005758(ParticleEffectModel26 *model, u8 *data);
void DisplayList_BuildScrollingDualTexture(Gfx *gfx, u32 *textures);
void DisplayList_InitScrollingDualTexture(s32 phase, ScrollingDualTextureState26 *state);
void func_81005E00(Gfx *gfx, u32 *arg1);
void func_81005F38(s32 arg0, Func81005F38State *state);
s32 func_81005F80(s32 arg0, void *arg1);
void func_81005FB0(u8 *arg0, s32 arg1);
void func_81005FBC(u8 *arg0, s32 arg1);
void func_81005FC8(u8 *arg0, s32 arg1);
void func_81005FE0(u8 *arg0, s32 arg1);
void func_81005FF8(u8 *arg0, s32 arg1);
void func_8100600C(u8 *arg0, s32 arg1);
#endif

#endif // _FRAGMENT26_H_
