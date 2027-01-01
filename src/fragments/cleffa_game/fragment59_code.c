// Declared here before global.h on purpose: with the first declaration of D_800CE060 in a
// header, IDO places the function-scope statics (D_8691ADB0/D_8691ADB8) differently.
extern unsigned char D_800CE060[];
// Same reason: with the first declaration of D_87F15B70/D_87F119C0 in a header, IDO places
// the function-scope statics (D_8691ADB0/D_8691ADB8) differently.
extern unsigned char D_87F15B70[];
extern unsigned char D_87F119C0[];
#include "global.h"
#include "fragment59.h"
#include "fragment64_shared.h"
#include "geo.h"

extern S1_unk_D_86002F58_004_000 D_86919040[];
extern S1_unk_D_86002F58_004_000 D_869195E0[];

// fragment59's .bss (0x8691A2A0..0x8691AD98), defined in address order so the
// object's .bss matches retail. The function statics follow it, up to 0x8691ADBC:
// func_86909FAC's four words, then D_8691ADA8 (func_869004AC), D_8691ADB0
// (func_86900698) and D_8691ADB8 (func_8690073C).
// D_8691A2A0 is the start of a state block that runs past D_8691A2C8; defining
// its head here lets as1 share one lui between func_8690941C's two stores to it.
u8 D_8691A2A0[0x28];
s32 D_8691A2C8[14];
u8 D_8691A300[0x14];
s32 D_8691A314;
s32 D_8691A318;
s32 D_8691A31C;
u8 D_8691A320[0x104];
s32 D_8691A424;
u8 D_8691A428[0x10];
s32 D_8691A438[4];
unk_D_8691A448 D_8691A448;
unk_D_8691A448 D_8691A7D8; // backup copy of D_8691A448
s32 D_8691AB68[4];
unk_D_8691AB78 D_8691AB78[40];
#define D_8691AB80 ((u8 *)D_8691AB78 + 8)
u8 *D_8691AD58;
u8 D_8691AD60[0x20];
s32 D_8691AD80[4];
s32 D_8691AD90;
s32 D_8691AD94;

extern s32 D_1000000;

// The head of fragment59's .data (0x8690E0B0..0x8690E1D0), defined in address order.
//
// The widget scripts D_8690E124 and D_8690E19C hold the addresses of func_8690D000 and
// func_8690DF90, so they have to be defined in this file. When a function's address is taken in its
// own translation unit, IDO's as1 treats the function entry as a possible target of every jump-table
// `jr` in that function. For func_8690D000 that makes the two inner switches look like a loop, and
// as1 then moves the `case 1` jump-table shift into the delay slot of the outer dispatch branch.
//
// These definitions also have to stay above func_869004AC. ugen lays out the function statics by
// symbol number modulo 256, and a symbol gets its number where it is first used, so moving these
// (or the first use of any other symbol) can reorder D_8691AD98..D_8691ADB8.
f32 D_8690E0B0[15] = {
    -1575.0f, -263.0f, 596.0f, -525.0f, -263.0f, 596.0f, 525.0f, -263.0f,
    596.0f,   1575.0f, -263.0f, 596.0f, 0.0f,    -481.0f, 2112.0f,
};

f32 D_8690E0EC[12] = {
    -1575.0f, 2395.0f, 300.0f, -525.0f, 2395.0f, 300.0f, 525.0f, 2395.0f, 300.0f, 1575.0f, 2395.0f, 300.0f,
};

s32 D_8690E11C = 0;
s32 D_8690E120 = 0;

void *D_8690E124[13] = {
    (void *)0x17000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x05000000, (void *)0x22090000, (void *)0x00000000, (void *)0x08000000, (void *)func_8690D000,
    (void *)0x00000000, (void *)0x06000000, (void *)&D_1000000,
};

void *D_8690E158[17] = {
    (void *)0x0B00001E, (void *)0x00000000, (void *)0x014000F0, (void *)0x00000000, (void *)0x00000000,
    (void *)0x000003E8, (void *)0x05000000, (void *)0x0D000000, (void *)0x05000000, (void *)0x0F000000,
    (void *)0x05000000, (void *)0x0A000000, (void *)D_8690F920, (void *)0x06000000, (void *)0x06000000,
    (void *)0x06000000, (void *)0x04000000,
};

void *D_8690E19C[13] = {
    (void *)0x17000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000, (void *)0x00000000,
    (void *)0x05000000, (void *)0x22090000, (void *)0x00000000, (void *)0x08000000, (void *)func_8690DF90,
    (void *)0x00000000, (void *)0x06000000, (void *)&D_1000000,
};

/* mkdraft:GeoCallback_InitCamera begin */
extern void GeoCamera_SetPerspective(void *, f32, f32, f32);
extern f32 __sinf(f32);
extern f32 __cosf(f32);
extern void GeoCamera_SetEyeAtUp(void *, f32, f32, f32, f32, f32, f32, u16);

s32 GeoCallback_InitCamera(s32 arg0, void *arg1) {
    s16 pad;
    GeoCamera_SetPerspective(arg1, D_8690EB48, 100.0f, 12800.0f);
    GeoCamera_SetEyeAtUp(arg1, 0, (__sinf(D_8690EB40) * D_8690EB3C) + 400.0f + D_8690EB44, __cosf(D_8690EB40) * D_8690EB3C, 0.0f, D_8690EB44, 0.0f, 0);
    return 1;
}
/* mkdraft:GeoCallback_InitCamera end */

extern void Vec3f_CalculateDistanceAngles(S1_Vec3f *, S1_Vec3f *, s32 *, s16 *, s16 *);
s32 func_869000D0(s32 arg0, SceneDirectionalLight *arg1) {
    s16 pad;
    s32 x;
    s16 y;
    s16 z;
    if (arg0 == 2) {
        Vec3f_CalculateDistanceAngles(&D_80094908->unk_60.at, &D_80094908->unk_60.eye, &x, &y, &z);
        arg1->pitch = (s16)(y + DEG_TO_BINANG(45));
        arg1->yaw = (s16)(z - DEG_TO_BINANG(45));
    }
    return 0;
}

extern void Vec3f_CalculateDistanceAngles(S1_Vec3f *, S1_Vec3f *, s32 *, s16 *, s16 *);
s32 func_86900138(s32 arg0, SceneDirectionalLight *arg1) {
    s16 pad;
    s32 x;
    s16 y;
    s16 z;
    if (arg0 == 2) {
        Vec3f_CalculateDistanceAngles(&D_80094908->unk_60.at, &D_80094908->unk_60.eye, &x, &y, &z);
        arg1->pitch = (s16)(-DEG_TO_BINANG(45) - y);
        arg1->yaw = (s16)(z + DEG_TO_BINANG(135));
    }
    return 0;
}
void func_86900138_padding(void) {}

/* mkdraft:func_869001AC begin */
extern u8 D_8690E990[];
extern u8 D_8691A2A0[];
extern u8 D_86911448[];
extern S1_unk_D_86002F58_004_000 D_86919D00[];
extern u8 D_8690EBA0[];
extern f32 D_8690EB4C[];
extern s32 D_8691AB68[4];
extern u8 *D_8691AD58;
extern f32 D_8690EB3C;
extern f32 D_8690EB40;
extern f32 D_8690EB44;
extern f32 D_8690EB48;
extern void func_819006A0(void *);
extern void func_87F02684(void *);
extern void ModelAnim_SetEventFrame(u8 *, s16);
extern void func_8003EF60(u8 *);
extern void func_87F02328();
struct unk_D_8691A448;
extern struct unk_D_8691A448 D_8691A448;

void func_869001AC(void) {
    u8 *rec;
    s32 i;

    *(unk_StateA2A0 *)D_8691A2A0 = *(unk_StateA2A0 *)D_8690E990;
    func_819006A0(*(void **)(D_8691A2A0 + 0x184));
    func_87F02684(D_86911448);
    *(unk_StateA448 *)&D_8691A448 = *(unk_StateA448 *)&D_8691A7D8;
    D_8690EB3C = D_8690EB4C[4];
    D_8690EB40 = D_8690EB4C[5];
    D_8690EB44 = D_8690EB4C[6];
    D_8690EB48 = D_8690EB4C[7];
    i = 0;
    do {
        rec =&D_86919D00[i];
        *(f32 *)(rec + 0x28) = 10.0f;
        *(s16 *)(rec + 0x20) = 0;
        ModelAnim_SetEventFrame(rec, *(s16 *)(D_8690EBA0 + i * 8 + 2));
        func_8003EF60(rec);
        // Store after i++ so the sw fills the bne delay slot; writing the
        // comparison as D_8691AB78 != ... gives retail's bne s1,s3 operand order.
        i++;
        D_8691AB68[i - 1] = 0;
    } while ((s32 *)D_8691AB78 != &D_8691AB68[i]);
    switch ((*(s8 *)((*(u8 **)(D_8691AD58 + 0xC)) + US_JP(0x2181, 0x2019)))) {
        case 0:
            *(s32 *)(D_8691A2A0 + 0x78) = 0;
            break;
        case 1:
            *(s32 *)(D_8691A2A0 + 0x78) = 1;
            break;
        case 2:
            *(s32 *)(D_8691A2A0 + 0x78) = 2;
            break;
        case 3:
            *(s32 *)(D_8691A2A0 + 0x78) = 3;
            break;
    }
    if (((*(u8 **)(D_8691AD58 + 0xC))[US_JP(0x2182, 0x201A)] & 1) && ((*(u8 **)(D_8691AD58 + 0xC))[US_JP(0x2182, 0x201A)] & 2) &&
        ((*(u8 **)(D_8691AD58 + 0xC))[US_JP(0x2182, 0x201A)] & 4) && ((*(u8 **)(D_8691AD58 + 0xC))[US_JP(0x2182, 0x201A)] & 8)) {
        *(s32 *)(D_8691A2A0 + 0x7C) = 1;
        *(s32 *)(D_8691A2A0 + 0x78) = 1;
    } else {
        *(s32 *)(D_8691A2A0 + 0x7C) = 0;
    }
    func_87F02328();
}
/* mkdraft:func_869001AC end */

extern s32 D_8690E120;
extern u8 D_8690F9E8;
extern u8 *D_8691AD58;
extern s32 D_8690E11C;
extern s32 func_87F08208(void *);
extern void ModelAnim_SetAnimation(void *, s32);
extern void ModelAnim_SetFrame(u8 *, s16);
extern void StageContext_SetClearColor(s32);
extern s32 StageFade_StartFromTransparent(s32);
extern void Audio_FadeOutMusic(s32);
extern void Audio_PlayDefaultSound(s32);
extern void func_869015F0(s32);
extern void Audio_PlayCue(s32);
void func_869003C8(void) {
    u8 *var_s0;
    s32 temp_v0;

    D_8690E120 = 0;
    temp_v0 = func_87F08208(&D_8690F9E8);
    switch (temp_v0) {
    case 1:
        var_s0 = (u8 *)D_86919040;
        do {
            ModelAnim_SetAnimation(var_s0, 2);
            ModelAnim_SetFrame(var_s0, 0xB);
            var_s0 += 0x168;
        } while (var_s0 != (u8 *)D_869195E0);
        StageContext_SetClearColor(0xFFFF);
        StageFade_StartFromTransparent(0x14);
        *(s32 *)D_8691AD58 = 2;
        Audio_FadeOutMusic(0x28);
        Audio_PlayDefaultSound(0xCF0B);
        D_8690E11C = 0;
        return;
    case 2:
        func_869015F0(0);
        Audio_PlayCue(3);
        D_8690E11C = 1;
        return;
    }
}

void func_869004A4(void) {
}

extern void func_81900164(s32, f32, f32, f32, s32);
extern u8 D_8691A2A0[];
extern s32 D_8691AB68[];
extern u16 D_8691ADA8[];

s32 func_869004AC(s32 arg0, u8 *arg1) {
    static u16 D_8691ADA8[4];
    s32 idx;
    u8 *state;
    f32 scaled;

    idx = *(s32 *)((u8 *)arg1 + 0x14);
    if (D_80094904 != D_8691ADA8[idx]) {
        if (arg0 != 0 && arg0 == 2) {
            state = D_8691A2A0 + idx * 4;
            if (*(s32 *)(state + 0x50) != 0) {
                *(f32 *)(state + 0x60) = *(f32 *)(state + 0x60) + 8.0f;
                if (*(f32 *)(state + 0x60) >= 360.0f) {
                    *(f32 *)(state + 0x60) = *(f32 *)(state + 0x60) - 360.0f;
                }
                scaled = *(f32 *)(state + 0x60) * 182.0416718f;
                if (scaled >= 0.0f) {
                    *(s16 *)(arg1 + 0x20) = scaled + 0.5f;
                } else {
                    *(s16 *)(arg1 + 0x20) = scaled - 0.5f;
                }
            }
            if (*(s32 *)(D_8691A2A0 + 0x170) != 0 && *(s32 *)(state + 0x174) != 0 &&
                *(s32 *)(state + 0x28) == 0x64) {
                if (D_8691AB68[idx] != 0) {
                    func_81900164(*(s32 *)(D_8691A2A0 + 0x184), *(f32 *)(arg1 + 0x24),
                                  (f32)((f64)*(f32 *)(arg1 + 0x28) - 36.402622), 1.7599760f, idx);
                } else {
                    func_81900164(*(s32 *)(D_8691A2A0 + 0x184), *(f32 *)(arg1 + 0x24),
                                  (f32)((f64)*(f32 *)(arg1 + 0x28) + 65.197736), 1.7599760f, idx);
                }
                *(s32 *)(state + 0x174) = 0;
            }
            // FAKE: empty block; IDO 7.1 folds it away but its presence in the
            // flow graph rotates idx into $t0 and slot into $t2. Without it the
            // same source differs in six registers (permuter score 1525).
            if (idx) {
            }
        }
    }
    D_8691ADA8[idx] = D_80094904;
    return 0;
}

extern u16 D_8691ADB0[];
extern S1_unk_D_86002F58_004_000 D_86919D00[];
s32 func_86900698(s32 arg0, S1_unk_D_86002F58_004_000 *arg1) {
    static u16 D_8691ADB0[4];
    s32 idx;
    u8 *rec;

    idx = *(s32 *)((u8 *)arg1 + 0x14);
    if (D_80094904 != D_8691ADB0[idx]) {
        if (arg0 != 0 && arg0 == 2 && *(s32 *)D_8691AD58 != 6) {
            rec =&D_86919D00[idx];
            arg1->unk_024.x = *(f32 *)(rec + 0xDC);
            arg1->unk_024.y = *(f32 *)(rec + 0xE0);
            arg1->unk_024.z = *(f32 *)(rec + 0xE4);
            arg1->unk_01E.y = *(s16 *)(rec + 0x20);
        }
    }
    D_8691ADB0[idx] = D_80094904;
    return 0;
}

#include "color_adjustment.h"
#include "3FBE0.h"
#include "44E70.h"
extern s32 Display_GetRefreshRate(void);
extern void func_87F0C650(u8 *);
extern void func_87F0C694(u8 *, s32);
extern s32 main_pool_get_available(void);
extern s32 MainPool_AllocState(s32, s32);
extern s32 process_geo_layout(s32, void *);
extern s32 UiScript_Build(s32, s32);
extern s32 ModelLibrary_BuildFirstModel(s32, s32);
extern void MainPool_FinalizeAllocation(s32);
extern s32 func_87F0AD98(s32, s32, s32);
extern void ModelLibrary_Load(s32);
extern ColorAdjustment func_87F0AD50(s32, s32, s32);
extern void *ModelLibrary_BuildFirstTintedModel(s32, s32, ColorAdjustment);
extern s32 PokeIcon_InitResourceArchives();
extern s32 PokeIcon_AllocLoadContext(s32);
extern s32 PokeIcon_CreateRenderList(s32, s32, s32, s32);
extern s32 PokeIcon_LoadPoseTable(s32);
extern void func_87F024CC(void);
extern void func_87F01870(s32);
extern void func_87F01F34(s32);
extern void func_87F00030(void);
extern void GeoNode_CreateContainer(s32, void *);
extern void func_87F0252C(void *, void *, void *, s32);
extern void *func_87F025B8(void *, void *);
extern s32 ResourceManager_LoadTextureFile(s32);
extern s32 ResourceManager_GetTexture(s32, s32);
extern s32 func_87F08E3C(s32, s32);
extern s32 func_87F08DF8(s32, f32, f32, s32);
extern void GeoNode_SetCallback(u8 *, void *, s32);
extern void ModelAnim_SetEventFrame(u8 *, s16);
extern void func_8003EF60(u8 *);
extern void func_8690CF8C(s32);
extern void func_87F024F4(void *, void *, s32);
extern void func_81900154(void);
extern void func_81900020(s32);
extern void func_87F06430(u8 *, s32);
extern int guRandom(void);
extern void ModelAnim_SetFrame(u8 *, s16);
extern void func_87F029B8(u8 *, s32);
extern void func_87F0D48C(u8 *, s32, void *);
extern void func_87F0DB3C(u8 *, s32, u8 *);
extern void StageFade_StartFromOpaque(s32);
extern void fragment64_main(s32);
extern void func_87F00688(void);
extern void Audio_FadeOutMusic(s32);
extern s32 func_869004AC(s32, u8 *);
extern void *D_8690E124[];
extern void *D_8690E19C[];
extern s32 D_8691A438[];
extern UnkE438 D_8690E438[];
// FAKE: D_8690E438[17]'s fields as scalars, so retail's separate luis come out.
extern u32 D_8690E548;
extern s32 *D_8690E54C;
extern u32 D_8690E554;
extern u8 D_8690F980[];
extern u8 D_86911448[];
extern u8 D_86911460[];
extern u8 D_8690EBA0[];
extern S1_unk_D_86002F58_004_000 D_86919D00[];
extern s32 D_86911294;
extern u8 D_8690FFE8;
extern u8 D_86910000[];
extern Gfx *D_86911440;
extern u8 D_8690F920[];
extern u8 D_86911298;
extern u8 D_869112B0[];
extern s32 D_8691A424;

extern u8 D_86919064[];
extern SkelF9 D_8690F9A0;
extern SkelF9 D_8690F9C0;
extern f32 D_8690E0B0[];
extern f32 D_8690E0EC[];

void func_8690073C(void) {
    // Function-scope static: retail reloads it with its own lui every time.
    // The last word of the object's .bss (0x8691ADB8).
    static u8 *D_8691ADB8;
    s32 pool;
    s32 i;
    u8 *p;
    u8 *m;
    u8 *obj;
    s32 *s3;
    s32 off; // FAKE: unused, keeps retail's stack slots
    s32 type;
    f32 *fa;
    f32 *fb; // FAKE: unused, keeps retail's stack slots
    u8 *arr;
    u8 *bb;
    f32 x;
    f32 y;
    f32 z;

    if (Display_GetRefreshRate() == 0x3C) {
        D_8690F998 = 1;
    } else {
        D_8690F998 = 0;
    }
    func_87F0C650(D_8691AD58 + 0x14);
    if (*(u8 *)(*(s32 *)(D_8691AD58 + 0xC) + US_JP(0x2180, 0x2018)) == 4) {
        func_87F0C694(D_8691AD58 + 0x14, 0x14);
    }
    pool = MainPool_AllocState(main_pool_get_available(), 0);
    *(s32 *)(D_8691AD58 + 8) = process_geo_layout(pool, D_8690EBC0);
    for (i = 0; i < 4; i++) {
        (&D_8690FAB0)[i] = UiScript_Build(pool, D_8690FAD0[i]);
    }
    for (i = 0; i < 4; i++) {
        (&D_8690FAC0)[i] = UiScript_Build(pool, D_8690FAE0[i]);
    }
    D_8690FC94 = ModelLibrary_BuildFirstModel(pool, 0x75);
    D_8690FE3C = ModelLibrary_BuildFirstModel(pool, 0x74);
    D_8690FFE4 = ModelLibrary_BuildFirstModel(pool, 0x76);
    D_86919CF0[0] = ModelLibrary_BuildFirstModel(pool, 0x50);
    D_86919CF0[1] = ModelLibrary_BuildFirstModel(pool, 0x64);
    D_86919CF0[2] = ModelLibrary_BuildFirstModel(pool, 0x65);
    D_86919CF0[3] = ModelLibrary_BuildFirstModel(pool, 0x66);
    D_86911290 = process_geo_layout(pool, D_8690E124);
    D_8691143C = process_geo_layout(pool, D_8690E19C);
    D_86919020 = process_geo_layout(pool, D_8690E1D0);
    MainPool_FinalizeAllocation(pool);

    for (i = 0; i < 4; i++) {
        ColorAdjustment tmp;
        type = *(u8 *)(*(s32 *)(*(s32 *)(D_8691AD58 + 0xC) + i * US_JP(0x6C0, 0x678) + 0x1C) + 4);
        if (type == 0xAD) {
            D_8691A438[i] = 1;
            s3 = &D_86919030[i];
            if (func_87F0AD98(*(s32 *)(D_8691AD58 + 0xC), 7, i) != 0) {
                ModelLibrary_Load(0xBA);
                pool = MainPool_AllocState(main_pool_get_available(), 0);
                tmp = func_87F0AD50(*(s32 *)(D_8691AD58 + 0xC), 7, i);
                *s3 = (s32)ModelLibrary_BuildFirstTintedModel(pool, 0xBA, tmp);
                MainPool_FinalizeAllocation(pool);
            } else {
                ModelLibrary_Load(0x72);
                pool = MainPool_AllocState(main_pool_get_available(), 0);
                tmp = func_87F0AD50(*(s32 *)(D_8691AD58 + 0xC), 7, i);
                *s3 = (s32)ModelLibrary_BuildFirstTintedModel(pool, 0x72, tmp);
                MainPool_FinalizeAllocation(pool);
            }
        } else if (type == 0xAE) {
            D_8691A438[i] = 0;
            s3 = &D_86919030[i];
            if (func_87F0AD98(*(s32 *)(D_8691AD58 + 0xC), 7, i) != 0) {
                ModelLibrary_Load(0xCD);
                pool = MainPool_AllocState(main_pool_get_available(), 0);
                tmp = func_87F0AD50(*(s32 *)(D_8691AD58 + 0xC), 7, i);
                *s3 = (s32)ModelLibrary_BuildFirstTintedModel(pool, 0xCD, tmp);
                MainPool_FinalizeAllocation(pool);
            } else {
                ModelLibrary_Load(0x77);
                pool = MainPool_AllocState(main_pool_get_available(), 0);
                tmp = func_87F0AD50(*(s32 *)(D_8691AD58 + 0xC), 7, i);
                *s3 = (s32)ModelLibrary_BuildFirstTintedModel(pool, 0x77, tmp);
                MainPool_FinalizeAllocation(pool);
            }
        }
    }

    PokeIcon_InitResourceArchives();
    D_8690F9E0 = PokeIcon_CreateRenderList(PokeIcon_AllocLoadContext(1), 3, 0x28, 0x28);
    D_8690F9E4 = PokeIcon_LoadPoseTable(1);
    ModelRenderer_InitDisplayRoots();
    func_87F024CC();
    func_87F01870(*(s32 *)(D_8691AD58 + 0xC));
    func_87F01F34(*(s32 *)(D_8691AD58 + 0xC));
    func_87F00030();
    GeoNode_CreateContainer(0, D_8690F938);
    GeoNode_CreateContainer(0, D_8690F950);
    GeoNode_CreateContainer(0, D_8690F968);
    func_87F0252C(D_8690F938, D_8690FAF0, D_8690FB08, 1);
    func_87F0252C(D_8690F950, D_8690FC98, D_8690FCB0, 1);
    func_87F0252C(D_8690F968, D_8690FE40, D_8690FE58, 1);

    obj = func_87F025B8(D_8690FAF0, 0);
    D_8691ADB8 = obj;
    *(f32 *)(obj + 0x54) = 0.1f;
    *(f32 *)(obj + 0x58) = 0.1f;
    *(f32 *)(obj + 0x5C) = 0.1f;
    *(f32 *)(obj + 0x48) = 0.0f;
    *(f32 *)(obj + 0x4C) = 0.0f;
    *(f32 *)(obj + 0x50) = 0.0f;
    ModelRenderer_ClearDisplayObject(obj + 0x24);
    Model_InitDisplayObject(D_8691ADB8 + 0x24, 0, -1, D_8690FC94);

    obj = func_87F025B8(D_8690FC98, 0);
    D_8691ADB8 = obj;
    *(f32 *)(obj + 0x48) = 0.0f;
    *(f32 *)(obj + 0x4C) = 0.0f;
    *(f32 *)(obj + 0x50) = 0.0f;
    *(f32 *)(obj + 0x54) = 0.1f;
    *(f32 *)(obj + 0x58) = 0.1f;
    *(f32 *)(obj + 0x5C) = 0.1f;
    ModelRenderer_ClearDisplayObject(obj + 0x24);
    Model_InitDisplayObject(D_8691ADB8 + 0x24, 0, -1, D_8690FE3C);

    obj = func_87F025B8(D_8690FE40, 0);
    D_8691ADB8 = obj;
    *(f32 *)(obj + 0x48) = 0.0f;
    *(f32 *)(obj + 0x4C) = 0.0f;
    *(f32 *)(obj + 0x50) = 0.0f;
    *(f32 *)(obj + 0x54) = 0.1f;
    *(f32 *)(obj + 0x58) = 0.1f;
    *(f32 *)(obj + 0x5C) = 0.1f;
    ModelRenderer_ClearDisplayObject(obj + 0x24);
    Model_InitDisplayObject(D_8691ADB8 + 0x24, 0, -1, D_8690FFE4);

    for (i = 0; i < 17; i++) {
        ResourceManager_LoadTextureFile(D_8690E438[i].id);
        D_8690E438[i].dlist = func_87F08E3C(ResourceManager_GetTexture(D_8690E438[i].id, *D_8690E438[i].frames), 0x0F000000);
    }
    ResourceManager_LoadTextureFile(D_8690E548);
    D_8690E554 = func_87F08DF8(ResourceManager_GetTexture(D_8690E438[17].id, *D_8690E54C), 0.0f, 0.0f, 0x0F000000);
    ResourceManager_LoadTextureFile(0x19D);
    ResourceManager_LoadTextureFile(0x19F);
    ResourceManager_LoadTextureFile(0x1A0);
    GeoNode_CreateContainer(0, D_8690F980);
    func_87F0252C(D_8690F980, D_86911448, D_86911460, 0x50);

    for (i = 0; i < 4; i++) {
        m =&D_86919D00[i];
        ModelRenderer_AttachDisplayObject(m);
        GeoNode_SetCallback(m, func_869004AC, i);
        *(f32 *)(m + 0x24) = 0.0f;
        *(f32 *)(m + 0x28) = 0.0f;
        *(f32 *)(m + 0x2C) = 0.0f;
        D_86919D00[i].unk_030.x = 0.1f;
        D_86919D00[i].unk_030.y = 0.1f;
        D_86919D00[i].unk_030.z = 0.1f;
        Model_InitDisplayObject(m, 0, -1, D_86919CF0[i]);
        ModelAnim_SetEventTrack(m, 0);
        ModelAnim_SetEventFrame(m, *(s16 *)(D_8690EBA0 + i * 8 + 2));
        func_8003EF60(m);
    }
    m = D_86919D00;
    *(f32 *)(m + 0x24) = -157.5f;
    *(f32 *)(m + 0x28) = 10.0f;
    *(f32 *)(m + 0x2C) = 0.0f;
    *(f32 *)(m + 0x18C) = -52.5f;
    *(f32 *)(m + 0x190) = 10.0f;
    *(f32 *)(m + 0x194) = 0.0f;
    *(f32 *)(m + 0x2F4) = 52.5f;
    *(f32 *)(m + 0x2F8) = 10.0f;
    *(f32 *)(m + 0x2FC) = 0.0f;
    *(f32 *)(m + 0x45C) = 157.5f;
    *(f32 *)(m + 0x460) = 10.0f;
    *(f32 *)(m + 0x464) = 0.0f;

    ResourceManager_LoadTextureFile(0x19F);
    D_86911294 = func_87F08DF8(ResourceManager_GetTexture(0x19F, 0), 0.0f, 0.0f, 0x0F000000);
    func_87F024F4(&D_8690FFE8, D_86910000, 0xC);
    for (i = 0; i < 12; i++) {
        func_8690CF8C(i);
    }
    ResourceManager_LoadTextureFile(0x1A0);
    D_86911440 = (Gfx *)func_87F08DF8(ResourceManager_GetTexture(0x1A0, 0x13), 0.0f, 0.0f, 0x0F000000);
    GeoNode_CreateContainer(0, D_8690F920);
    func_87F0252C(D_8690F920, &D_86911298, D_869112B0, 1);
    func_8690DF18();
    func_81900154();
    func_81900020(D_8691A424);

    for (i = 0; i < 4; i++) {
        ModelRenderer_AttachDisplayObjectTo((u8 *)D_86919040 + i * 0x168, D_87F15B70);
        func_87F06430(D_86919064 + i * 0x168, i);
        *(f32 *)((u8 *)D_86919040 + i * 0x168 + 0x28) = 50.0f;
        *(f32 *)((u8 *)D_86919040 + i * 0x168 + 0x38) = 0.06666667f;
        *(f32 *)((u8 *)D_86919040 + i * 0x168 + 0x34) = 0.06666667f;
        *(f32 *)((u8 *)D_86919040 + i * 0x168 + 0x30) = 0.06666667f;
        Model_InitDisplayObject((u8 *)D_86919040 + i * 0x168, 0, -1, D_86919030[i]);
        ModelAnim_SetAnimation((u8 *)D_86919040 + i * 0x168, 0);
        ModelAnim_SetFrame((u8 *)D_86919040 + i * 0x168, (s16)(guRandom() % 20));
    }
    for (i = 0; i < 4; i++) {
        ModelRenderer_AttachDisplayObject((u8 *)D_869195E0 + i * 0x168);
        GeoNode_SetCallback((u8 *)D_869195E0 + i * 0x168, func_86900698, i);
        *(f32 *)((u8 *)D_869195E0 + i * 0x168 + 0x30) = 0.075f;
        *(f32 *)((u8 *)D_869195E0 + i * 0x168 + 0x34) = 0.075f;
        *(f32 *)((u8 *)D_869195E0 + i * 0x168 + 0x38) = 0.075f;
    }
    func_87F029B8(&D_8690F9A0, *(u8 *)(*(s32 *)(D_8691AD58 + 0xC) + US_JP(0x2182, 0x201A)));
    func_87F029B8(&D_8690F9C0, *(u8 *)(*(s32 *)(D_8691AD58 + 0xC) + US_JP(0x2182, 0x201A)));
    func_87F0D48C(D_8690FA88, *(s32 *)(D_8691AD58 + 0xC), D_87F119C0);

    for (i = 0; i < 4; i++) {
        fa = D_8690E0B0 + i * 3;
        {
        x = fa[0] / 10.0;
        y = fa[1] / 10.0;
        z = fa[2] / 10.0;
        p = D_8690F9A0.unk18 + i * 0x18;
        *(s32 *)(p + 0) = 0;
        m = D_8690F9A0.unk18 + i * 0x18;
        *(f32 *)(m + 4) = x;
        *(f32 *)(m + 8) = y;
        *(f32 *)(m + 0xC) = z;
        }
        arr = D_8690F9A0.unk14 + i * 0x18C;
        *(f32 *)(arr + 0x54) = 1.0f;
        *(f32 *)(arr + 0x58) = 1.0f;
        *(f32 *)(arr + 0x5C) = 1.0f;
        func_87F0DB3C(D_8690FA88, i, D_8690F9A0.unk14 + i * 0x18C + 0x24);
        {
        x = D_8690E0EC[i * 3 + 0] / 10.0;
        y = D_8690E0EC[i * 3 + 1] / 10.0;
        z = D_8690E0EC[i * 3 + 2] / 10.0;
        s3 = (s32 *)(D_8690F9C0.unk18 + i * 0x18);
        *s3 = 0;
        obj = D_8690F9C0.unk18 + i * 0x18;
        *(f32 *)(obj + 4) = x;
        *(f32 *)(obj + 8) = y;
        *(f32 *)(obj + 0xC) = z;
        }
        bb = D_8690F9C0.unk14 + i * 0x18C;
        *(f32 *)(bb + 0x54) = 2.0f;
        *(f32 *)(bb + 0x58) = 2.0f;
        *(f32 *)(bb + 0x5C) = 2.0f;
    }
    func_869001AC();

    if (*(u8 *)(*(s32 *)(D_8691AD58 + 0xC) + US_JP(0x2180, 0x2018)) == 4) {
        for (i = 0; i < 4; i++) {
            ModelRenderer_ClearDisplayObject((u8 *)D_86919040 + i * 0x168);
            Model_InitDisplayObject((u8 *)D_869195E0 + i * 0x168, 0, -1, D_86919030[i]);
            ModelAnim_SetAnimation((u8 *)D_869195E0 + i * 0x168, 0);
            ModelAnim_SetFrame((u8 *)D_869195E0 + i * 0x168, (s16)(guRandom() % 20));
            ModelAnim_SetEventTrack((u8 *)D_869195E0 + i * 0x168, 0);
        }
        StageFade_StartFromOpaque(0x14);
        *(s32 *)D_8691AD58 = 4;
        fragment64_main(0x19);
        func_87F00688();
        *(s32 *)D_8691AD58 = 4;
        func_87F00688();
        Audio_FadeOutMusic(0x28);
    }
}

extern void PokeIcon_UpdateListLoads(s32, s32);
extern void BgStage_DrawFrame(void);
extern void GfxImage_FillCurrent(Gfx **, u16);
extern void GfxImage_ClearDepthRectangle(Gfx **, s32, s32, s32, s32);
extern s32 func_87F00930(void);
extern void GeoRender_AdvanceFrameCounter(void);
extern void Geo_RenderRootNode(u8 *);
extern void func_87F07FE8(u8 *);
extern void func_87F022F0(void);
extern void func_87F0A5BC(u8 *);
extern void func_81900214(s32);
extern void func_87F01D44(void);
extern void func_87F0C88C(u8 *);
extern void BgStage_AdvanceFrame(void);
void func_86901414(void) {
    PokeIcon_UpdateListLoads(D_8690F9E0, 1);
    BgStage_DrawFrame();
    if (*(s32 *)D_8691AD58 == 8 || *(s32 *)D_8691AD58 == 9 || *(s32 *)D_8691AD58 == 10) {
        GfxImage_FillCurrent(&D_800D0510, 1);
    }
    GfxImage_ClearDepthRectangle(&D_800D0510, 0, 0, 0x140, 0xF0);
    if (func_87F00930() == 0) {
        GeoRender_AdvanceFrameCounter();
    }
    Geo_RenderRootNode(*(u8 **)(D_8691AD58 + 8));
    switch (*(u32 *)D_8691AD58) {
    case 0:
    case 1:
    case 2:
        func_87F07FE8(&D_8690F9E8);
        break;
    case 11:
        if (D_8690E11C != 0) {
            func_87F07FE8(&D_8690F9E8);
        }
        if (D_8690E120 != 0) {
            func_87F022F0();
        }
        break;
    case 4:
        func_86905804();
        break;
    case 5:
        func_86907614();
        break;
    case 6:
        func_869054CC();
        break;
    case 7:
        func_86909EAC();
        break;
    case 8:
        func_8690AA64();
        break;
    case 9:
        func_87F0A5BC(D_8690FA20);
        func_81900214(D_8691A424);
        break;
    case 10:
        func_8690AA64();
        func_87F022F0();
        break;
    }
    if (func_87F00930() == 1) {
        func_87F01D44();
    }
    func_87F0C88C(D_8691AD58 + 0x14);
    BgStage_AdvanceFrame();
}

extern void StageContext_SetClearColor(s32);
extern s32 StageFade_StartFromTransparent(s32);
void func_869015F0(s32 arg0) {
    *(s32 *)(D_8691AD58 + 0x10) = arg0;
    *(s32 *)D_8691AD58 = 0xB;
    *(s32 *)(D_8691AD58 + 4) = 0xC;
    StageContext_SetClearColor((u16)0xFFFF);
    StageFade_StartFromTransparent(0xA);
}

extern void Audio_PlayObjectSound(s32, u8);
extern void func_87F0277C(u8 *);

extern s16 MathUtil_Atan2s(f32 y, f32 x);

#define A2A0(off) (*(s32 *)(D_8691A2A0 + (off)))

// Per-frame update for the four players: advances each model's animation, handles an
// A-button press (A2A0 holds per-player frame counters at +0 and press counts at +0x10),
// turns every player toward the centroid of the active D_8691AB78 targets, and while
// no result is pending decays the facing angles and runs the 60-frame end timer.
// The loop shapes are what keep IDO's unrolling in line with retail: the centroid
// count loop reuses i (so the loop before it is not unrolled), and the final decay
// loop steps i by 2 so it is unrolled only once.
void func_86901640(void) {
    u8 *m;
    s32 i;
    s32 cnt;
    s32 v;
    s32 t;
    f32 sy;
    f32 sx;
    f32 ay;
    f32 ax;

    func_8690B984();
    for (i = 0; i < 4; i++) {
        ModelAnim_SetEventFrame(&D_86919D00[i], *(s16 *)(D_8690EBA0 + i * 8 + 2));
        func_8003EF60(&D_86919D00[i]);
        m = &D_869195E0[i];
        *(f32 *)(m + 0x24) = D_86919D00[i].anchors[3].position.x;
        *(f32 *)(m + 0x28) = D_86919D00[i].anchors[3].position.y;
        *(f32 *)(m + 0x2C) = D_86919D00[i].anchors[3].position.z;
        ((s32 *)D_8691A2A0)[i]++;
    }
    for (i = 0; i < 4; i++) {
        if ((*(u16 *)((u8 *)D_800CE060 + i * 40 + 8) & 0x8000) && ((s32 *)(D_8691A2A0 + 0x10))[i] < 99) {
            ModelAnim_SetEventFrame(&D_86919D00[i], *(s16 *)(D_8690EBA0 + i * 8 + 6));
            func_8003EF60(&D_86919D00[i]);
            ((s32 *)D_8691A2A0)[i] = 0;
            ((s32 *)(D_8691A2A0 + 0x10))[i]++;
            D_869195E0[i].unk_024.y -= 1.5;
            Audio_PlayObjectSound(0x3F02, i);
        }
    }
    for (i = 0; i < 4; i++) {
        t = ((s32 *)D_8691A2A0)[i];
        if (t < 3) {
            m = &D_869195E0[i];
            *(f32 *)(m + 0x28) -= 1.5 - 0.5 * t;
        }
    }
    cnt = 0;
    sy = sx = 0.0f;
    for (i = 0; i < 40; i++) {
        if (D_8691AB78[i].active) {
            cnt++;
            sx += D_8691AB78[i].x;
            sy += D_8691AB78[i].y;
        }
    }
    if (cnt != 0) {
        ax = sx / cnt;
        ay = sy / cnt;
        for (i = 0; i < 4; i++) {
            m = &D_869195E0[i];
            t = (0x3FFF - MathUtil_Atan2s(ax - *(f32 *)(m + 0x24), ay - *(f32 *)(m + 0x24))) % 0xFFFF;
            v = *(s16 *)(m + 0x20);
            if (273.0f < (f32)v - (f32)t) {
                *(s16 *)(m + 0x20) = v - 0x111;
            } else if ((f32)v - (f32)t < -273.0f) {
                *(s16 *)(m + 0x20) = v + 0x111;
            } else {
                *(s16 *)(m + 0x20) = (f32)t;
            }
        }
    }
    func_87F0277C(&D_86911298);
    A2A0(0x88) = 0;
    func_87F0277C(D_86911448);
    A2A0(0x84) = (D_8691A448.unk_324 == A2A0(0x88)) ? 1 : 0;
    A2A0(0x24)++;
    if (D_8691A448.unk_324 == 0) {
        if (A2A0(0x4C) == 50) {
            Audio_PlayDefaultSound(0x3F08);
        }
        for (i = 0; i < 4; i += 2) {
            m = &D_869195E0[i];
            v = *(s16 *)(m + 0x20);
            if (v > 0x444) {
                D_869195E0[i].unk_01E.y = v - 0x444;
            } else if (v < -0x444) {
                D_869195E0[i].unk_01E.y = v + 0x444;
            } else {
                D_869195E0[i].unk_01E.y = 0;
            }
            t = *(s16 *)(m + 0x188);
            if (t > 0x444) {
                D_869195E0[i + 1].unk_01E.y = t - 0x444;
            } else if (t < -0x444) {
                D_869195E0[i + 1].unk_01E.y = t + 0x444;
            } else {
                D_869195E0[i + 1].unk_01E.y = 0;
            }
        }
        if (A2A0(0x4C)++ >= 60) {
            A2A0(0x4C) = 0;
            *(s32 *)D_8691AD58 = 7;
        }
    }
}

extern void func_87F0277C(u8 *);
extern void func_87F006BC(void);
extern s32 func_87F006AC(void);
extern s32 func_87F01A40(void);
extern s32 func_87F02104(void);
extern void Audio_PlayMusic(s32);
extern s32 StageContext_GetFadeMode(void);
extern s32 Fragment64_UpdateBounceAndConfirm(u8 *);
extern void func_87F0D5B8(u8 *);
extern s32 func_87F0C6F4(u8 *);
#define SA ((SA_t *)D_8691A2A0)
void func_86901AA8(void) {
    s32 i;
    u8 *obj;
    u8 *m;
    s32 *p;

    func_87F0277C(&D_8690FFE8);
    if (func_87F00930() == 0) {
        func_87F006BC();
    }
    if (*(s32 *)D_8691AD58 == 4 && SA->f48 == 0 && SA->f18C != 0) {
        if (SA->f188++ == 0x7D) {
            Audio_PlayMusic(0x1E);
            SA->f190 = 1;
        }
    }
    switch (*(s32 *)D_8691AD58) {
    case 3:
    case 4:
    case 6:
    case 7:
    case 8:
        for (i = 0; i < 4; i++) {
            if (guRandom() % 300 == 0) {
                obj = &D_869195E0[i];
                ModelAnim_SetEventFrame(obj, 0);
            }
        }
        break;
    case 5:
    default:
        break;
    }
    switch (*(s32 *)D_8691AD58) {
    case 0:
        m = &D_869195E0; do {
            ModelRenderer_ClearDisplayObject(m);
            m += 0x168;
        } while (m != D_86919B80);
        if (StageContext_GetFadeMode() == 0) {
            *(s32 *)D_8691AD58 = 1;
        }
        break;
    case 1:
        func_869003C8();
        break;
    case 2:
        func_869054D4();
        break;
    case 4:
        switch (func_87F01A40()) {
        case 0:
        case 2:
            func_86905630();
            break;
        case 3:
            func_869015F0(0);
            break;
        case 4:
            func_869015F0(1);
            break;
        }
        break;
    case 3:
        switch (func_87F01A40()) {
        case 0:
        case 2:
            if (func_87F006AC() == 2) {
                *(s32 *)D_8691AD58 = 4;
            }
            break;
        case 3:
            func_869015F0(0);
            break;
        case 4:
            func_869015F0(1);
            break;
        }
        break;
    case 5:
        switch (func_87F01A40()) {
        case 0:
        case 2:
            func_8690580C();
            break;
        case 3:
            func_869015F0(0);
            break;
        case 4:
            func_869015F0(1);
            break;
        }
        break;
    case 6:
        switch (func_87F01A40()) {
        case 0:
            func_86901640();
            break;
        case 2:
            break;
        case 3:
            func_869015F0(0);
            break;
        case 4:
            func_869015F0(1);
            break;
        }
        break;
    case 7:
        switch (func_87F01A40()) {
        case 0:
        case 2:
            func_8690941C();
            break;
        case 3:
            func_869015F0(0);
            break;
        case 4:
            func_869015F0(1);
            break;
        }
        break;
    case 8:
        switch (func_87F01A40()) {
        case 0:
        case 2:
            func_86909FAC();
            break;
        case 3:
            func_869015F0(0);
            break;
        case 4:
            func_869015F0(1);
            break;
        }
        break;
    case 9:
        func_86909FAC();
        if (Fragment64_UpdateBounceAndConfirm(D_8690FA20) != 0) {
            if (*(u8 *)(*(u8 **)(D_8691AD58 + 0xC) + US_JP(0x2180, 0x2018)) == 1) {
                func_869015F0(2);
            } else {
                *(s32 *)D_8691AD58 = 0xA;
            }
        }
        break;
    case 10:
        D_8690E120 = 1;
        func_86909FAC();
        switch (func_87F02104()) {
        case 1:
            StageContext_SetClearColor(0);
            *(s32 *)D_8691AD58 = 0xB;
            *(s32 *)(D_8691AD58 + 4) = 0;
            StageFade_StartFromTransparent(0xA);
            p = D_86919030;
            i = 0;
            do {
                Model_InitDisplayObject(&D_86919040[i], 0, -1, *p);
                ModelAnim_SetAnimation(&D_86919040[i], 0);
                ModelAnim_SetFrame(&D_86919040[i], (s16)(guRandom() % 20));
                p++;
                i++;
            } while (p != (s32 *)&D_86919040);
            break;
        case 2:
            func_869015F0(0);
            break;
        case 3:
            func_869015F0(1);
            break;
        }
        break;
    case 11:
        if (StageContext_GetFadeMode() == 1) {
            *(s32 *)D_8691AD58 = *(s32 *)(D_8691AD58 + 4);
            if (*(s32 *)D_8691AD58 == 0) {
                func_869001AC();
                StageFade_StartFromOpaque(0xA);
            }
        }
        break;
    }
    func_87F0D5B8(&D_8690FA88);
    if (func_87F0C6F4(D_8691AD58 + 0x14) != 0) {
        *(s32 *)(D_8691AD58 + 0x10) = 3;
        *(s32 *)D_8691AD58 = 0xC;
    }
}

extern void StageLoader_RunFrames(s32);
extern void StageFade_StartFromOpaque(s32);
extern void Game_ReadInputs(void);
void func_869020CC(void) {
    StageLoader_RunFrames(2);
    StageFade_StartFromOpaque(0xA);
    do {
        Game_ReadInputs();
        func_86901AA8();
        func_86901414();
    } while (*(s32 *)D_8691AD58 != 0xC);
}

/* mkdraft:func_86902134 begin */
extern u8 D_8691AD60[];

extern s32 D_1000000;
extern u8 D_446E30[];
extern u8 D_447D00[];

extern s32 main_pool_push_state(s32);
extern void main_pool_pop_state(s32);
extern void Audio_HandleEngineCommand(s32);
extern void Gfx_InitDisplayListBuffers(s32, s32);
extern s32 StageContext_Allocate(s32, s32, s32, s32, s32, s32);
extern void ResourceManager_Init(s32);
extern void func_87F06EAC(s32, void *, void *);
extern void func_87F09EBC(void *, void *);
extern void ModelLibrary_Load(s32);
extern s32 UiScript_Load(s32);
extern void UiScript_LoadResources(s32, s32 *);
extern void Font_Init(s32, s32);
extern void Asset_LoadToSegment(s32, void *, void *, s32);
extern void StageContext_Activate(s32);
extern void StageContext_Deactivate(void);
extern void Cont_ResetInputModes(void);
extern void func_80047610(void);
extern void func_8004C398(void);
extern void Gfx_FreeDisplayListBuffers(void);
extern void func_87F0F480(void *);

// main_pool_push_state is declared with its definition's s32 return type; a void
// prototype in this translation unit puts the D_8691AD58 address in $2 instead of $3.

s32 func_86902134(s32 arg0, s32 arg1) {
    s32 stage;
    s32 pad; // FAKE: unused stack slot; the frame layout shifts without it (score 78).
    s32 flags;
    u8 *var_s0;
    s32 temp_v0;

    main_pool_push_state(0x4B414D45);
    D_8691AD58 = D_8691AD60;
    *(void **)(D_8691AD58 + 0xC) = (void *)arg1;
    if (*(u8 *)(*(u8 **)(D_8691AD58 + 0xC) + US_JP(0x2180, 0x2018)) == 4) {
        Audio_HandleEngineCommand(0xFFF);
    }
    Gfx_InitDisplayListBuffers(0x20000, 0);
    stage = StageContext_Allocate(0, 0, 2, 1, 2, 1);
    ResourceManager_Init(303);
    func_87F06EAC(103, &D_8690F9E8, *(void **)(D_8691AD58 + 0xC));
    func_87F09EBC(D_8690FA20, *(void **)(D_8691AD58 + 0xC));
    ModelLibrary_Load(117);
    ModelLibrary_Load(116);
    ModelLibrary_Load(118);
    ModelLibrary_Load(80);
    ModelLibrary_Load(100);
    ModelLibrary_Load(101);
    ModelLibrary_Load(102);
    temp_v0 = UiScript_Load(126);
    D_8690FAE0[0] = temp_v0;
    if (temp_v0 != 0) {
        UiScript_LoadResources(D_8690FAE0[0], &flags);
    }
    temp_v0 = UiScript_Load(129);
    D_8690FAE0[1] = temp_v0;
    if (temp_v0 != 0) {
        UiScript_LoadResources(D_8690FAE0[1], &flags);
    }
    temp_v0 = UiScript_Load(127);
    D_8690FAE0[2] = temp_v0;
    if (temp_v0 != 0) {
        UiScript_LoadResources(D_8690FAE0[2], &flags);
    }
    temp_v0 = UiScript_Load(128);
    D_8690FAE0[3] = temp_v0;
    if (temp_v0 != 0) {
        UiScript_LoadResources(D_8690FAE0[3], &flags);
    }
    temp_v0 = UiScript_Load(130);
    D_8690FAD0[0] = temp_v0;
    if (temp_v0 != 0) {
        UiScript_LoadResources(D_8690FAD0[0], &flags);
    }
    temp_v0 = UiScript_Load(131);
    D_8690FAD0[1] = temp_v0;
    if (temp_v0 != 0) {
        UiScript_LoadResources(D_8690FAD0[1], &flags);
    }
    temp_v0 = UiScript_Load(125);
    D_8690FAD0[2] = temp_v0;
    if (temp_v0 != 0) {
        UiScript_LoadResources(D_8690FAD0[2], &flags);
    }
    temp_v0 = UiScript_Load(133);
    D_8690FAD0[3] = temp_v0;
    if (temp_v0 != 0) {
        UiScript_LoadResources(D_8690FAD0[3], &flags);
    }
    Font_Init(D_8690F9F0 | 0x29 | D_8690FA40 | flags, 0);
    Asset_LoadToSegment((u32)((s32)&D_1000000 & 0x0F000000) >> 24, D_446E30, D_447D00, 0);
    var_s0 = D_800CE060;
    do {
        Cont_EnableStickAsDpad(var_s0);
        var_s0 += 0x28;
    } while (var_s0 != (u8 *)&D_800CE100);
    func_8690073C();
    StageContext_Activate(stage);
    func_869020CC();
    StageContext_Deactivate();
    Cont_ResetInputModes();
    func_80047610();
    func_8004C398();
    Gfx_FreeDisplayListBuffers();
    main_pool_pop_state(0x4B414D45);
    func_87F0F480(*(void **)(D_8691AD58 + 0xC));
    Audio_HandleEngineCommand(0xFFE);
    return *(s32 *)(D_8691AD58 + 0x10);
}
/* mkdraft:func_86902134 end */

// Sets D_8691A768 to a random amount chosen by the word at D_8691A2A0 + 0x48,
// scaled by a factor chosen by the word at D_8691A2A0 + 0x78.
void func_8690241C(void) {
    //!bug factor is never set when the word at D_8691A2A0 + 0x78 is above 3.
    f32 factor;

    switch (*(s32 *)(D_8691A2A0 + 0x78)) {
        case 0:
            factor = 0.6f;
            break;
        case 1:
            factor = 0.8f;
            break;
        case 2:
            factor = 1.0f;
            break;
        case 3:
            factor = 1.0f;
            break;
    }

    switch (*(u32 *)(D_8691A2A0 + 0x48)) {
        case 0:
            D_8691A768 = (5 + guRandom() % 6) * factor;
            break;
        case 1:
            D_8691A768 = (*(s32 *)(D_8691A2A0 + 0x74) + guRandom() % 11 + 5) * factor;
            break;
        case 2:
            D_8691A768 = (*(s32 *)(D_8691A2A0 + 0x74) + guRandom() % 11 + 10) * factor;
            break;
        case 3:
            D_8691A768 = (*(s32 *)(D_8691A2A0 + 0x74) + guRandom() % 16 + 10) * factor;
            break;
        case 4:
            D_8691A768 = (*(s32 *)(D_8691A2A0 + 0x74) + guRandom() % 11 + 20) * factor;
            break;
    }
}

extern unk_D_8691A448 D_8691A448;
extern unk_D_8690E558 D_8690E558[];
extern unk_D_8690E7BC D_8690E7BC[];
extern void func_87F02684(void *);
extern s32 func_8690C20C(s32);

// Shared by the four D_8690E8CC/D_8690E8EC/D_8690E928/D_8690E944 table switches in
// func_86902640: claims the D_8691A448 flag for the picked value (unk_354-unk_36C),
// or jumps back to retry_pick when the flag is already set or the word at
// D_8691A2A0 + 0x78 is below the threshold that value requires.
#define PICK_BODY                                                                                \
    case 0:                                                                                      \
    case 1:                                                                                      \
    case 2:                                                                                      \
        if (D_8691A448.unk_354 != 0) {                                                           \
            goto retry_pick;                                                                     \
        }                                                                                        \
        D_8691A448.unk_354 = 1;                                                                  \
        break;                                                                                   \
    case 3:                                                                                      \
    case 4:                                                                                      \
        if (D_8691A448.unk_358 != 0) {                                                           \
            goto retry_pick;                                                                     \
        }                                                                                        \
        D_8691A448.unk_358 = 1;                                                                  \
        break;                                                                                   \
    case 5:                                                                                      \
    case 6:                                                                                      \
    case 7:                                                                                      \
        if ((*(s32 *)(D_8691A2A0 + 0x78) == 0) || (*(s32 *)(D_8691A2A0 + 0x78) == 1)) {          \
            goto retry_pick;                                                                     \
        }                                                                                        \
        if (D_8691A448.unk_35C != 0) {                                                           \
            goto retry_pick;                                                                     \
        }                                                                                        \
        D_8691A448.unk_35C = 1;                                                                  \
        break;                                                                                   \
    case 8:                                                                                      \
    case 9:                                                                                      \
        if (*(s32 *)(D_8691A2A0 + 0x78) == 0) {                                                  \
            goto retry_pick;                                                                     \
        }                                                                                        \
        if (D_8691A448.unk_360 != 0) {                                                           \
            goto retry_pick;                                                                     \
        }                                                                                        \
        D_8691A448.unk_360 = 1;                                                                  \
        break;                                                                                   \
    case 10:                                                                                     \
    case 11:                                                                                     \
    case 12:                                                                                     \
        if (D_8691A448.unk_364 != 0) {                                                           \
            goto retry_pick;                                                                     \
        }                                                                                        \
        D_8691A448.unk_364 = 1;                                                                  \
        break;                                                                                   \
    case 13:                                                                                     \
    case 14:                                                                                     \
        if ((*(s32 *)(D_8691A2A0 + 0x78) == 0) || (*(s32 *)(D_8691A2A0 + 0x78) == 1)) {          \
            goto retry_pick;                                                                     \
        }                                                                                        \
        if (D_8691A448.unk_368 != 0) {                                                           \
            goto retry_pick;                                                                     \
        }                                                                                        \
        D_8691A448.unk_368 = 1;                                                                  \
        break;                                                                                   \
    case 15:                                                                                     \
    case 16:                                                                                     \
        if ((*(s32 *)(D_8691A2A0 + 0x78) == 0) || (*(s32 *)(D_8691A2A0 + 0x78) == 1) ||          \
            (*(s32 *)(D_8691A2A0 + 0x78) == 2)) {                                                \
            goto retry_pick;                                                                     \
        }                                                                                        \
        if (D_8691A448.unk_36C != 0) {                                                           \
            goto retry_pick;                                                                     \
        }                                                                                        \
        D_8691A448.unk_36C = 1;                                                                  \
        break;

// Fills the first D_8691A448.unk_320 entries of D_8691A448.entries. Picks a table
// row (unk_32C) and each entry's kind (unk_0C) from tables chosen by the word at
// D_8691A2A0 + 0x48, then random x, y and unk_10 values that keep clear of every
// earlier entry (unk_10 is compared only for kinds 3 and 4). It restarts all
// placements after more than 200 rerolls in total or when func_86904D48 returns 0,
// then sets unk_334[i] from func_8690C20C(i) and unk_344[i] (20/10/5/3) from that
// value's range.
void func_86902640(void) {
    s32 i;
    s32 j;
    s32 x;
    s32 y;
    s32 z;
    s32 delta_y;
    s32 other_x;
    s32 other_y;
    s32 attempts;
    s32 kind;
    f32 scale;
    s32 chance; // Percent chance of setting unk_388; later reused as the z and x deltas.
    unk_D_8690E558 *range;

    *(s32 *)(D_8691A2A0 + 0x80) = 0;
    *(s32 *)(D_8691A2A0 + 0x24) = 0;
    func_87F02684(D_86911448);
    D_8691A448.unk_324 = 0;

    switch (*(s32 *)(D_8691A2A0 + 0x78)) {
        case 0:
            scale = 0.7f;
            chance = 70;
            break;
        case 1:
            scale = 0.85f;
            chance = 50;
            break;
        case 2:
            scale = 1.0f;
            chance = 30;
            break;
        case 3:
            scale = 1.2f;
            chance = 10;
            break;
    }

    if (*(s32 *)D_8691AD58 != 13) {
    retry_pick:
        if ((*(s32 *)(D_8691A2A0 + 0x48) == 2) || (*(s32 *)(D_8691A2A0 + 0x48) == 3)) {
            if (guRandom() % 100 < chance) {
                D_8691A448.unk_388 = 1;
            } else {
                D_8691A448.unk_388 = 0;
            }
        } else {
            D_8691A448.unk_388 = 0;
        }

        if (D_8691A448.unk_388 != 0) {
            switch (*(s32 *)(D_8691A2A0 + 0x48)) {
                case 0:
                    switch (D_8691A448.unk_32C = guRandom() % 10) {
                        case 0:
                        case 1:
                            if (D_8691A448.unk_370 != 0) {
                                goto retry_pick;
                            }
                            D_8691A448.unk_370 = 1;
                            break;
                        case 2:
                        case 3:
                            if (D_8691A448.unk_378 != 0) {
                                goto retry_pick;
                            }
                            D_8691A448.unk_378 = 1;
                            break;
                        case 4:
                            if (D_8691A448.unk_37C != 0) {
                                goto retry_pick;
                            }
                            D_8691A448.unk_37C = 1;
                            break;
                        case 5:
                        case 6:
                        case 7:
                            if (D_8691A448.unk_380 != 0) {
                                goto retry_pick;
                            }
                            D_8691A448.unk_380 = 1;
                            break;
                        case 8:
                        case 9:
                            if (D_8691A448.unk_384 != 0) {
                                goto retry_pick;
                            }
                            D_8691A448.unk_384 = 1;
                            break;
                    }
                    break;
                case 1:
                    D_8691A448.unk_32C = guRandom() % 15;
                    switch (D_8691A448.unk_32C) {
                        case 0:
                        case 1:
                            if (D_8691A448.unk_370 != 0) {
                                goto retry_pick;
                            }
                            D_8691A448.unk_370 = 1;
                            break;
                        case 2:
                        case 3:
                            if (D_8691A448.unk_374 != 0) {
                                goto retry_pick;
                            }
                            D_8691A448.unk_374 = 1;
                            break;
                        case 4:
                        case 5:
                            if (D_8691A448.unk_378 != 0) {
                                goto retry_pick;
                            }
                            D_8691A448.unk_378 = 1;
                            break;
                        case 6:
                        case 7:
                        case 8:
                            if (D_8691A448.unk_37C != 0) {
                                goto retry_pick;
                            }
                            D_8691A448.unk_37C = 1;
                            break;
                        case 9:
                        case 10:
                        case 11:
                            if (D_8691A448.unk_380 != 0) {
                                goto retry_pick;
                            }
                            D_8691A448.unk_380 = 1;
                            break;
                        case 12:
                        case 13:
                        case 14:
                            if (D_8691A448.unk_384 != 0) {
                                goto retry_pick;
                            }
                            D_8691A448.unk_384 = 1;
                            break;
                    }
                    break;
                case 2:
                    D_8691A448.unk_32C = guRandom() % 3;
                    switch (D_8691A448.unk_32C) {
                        case 0:
                            if (D_8691A448.unk_370 != 0) {
                                goto retry_pick;
                            }
                            D_8691A448.unk_370 = 1;
                            break;
                        case 1:
                            if (D_8691A448.unk_374 != 0) {
                                goto retry_pick;
                            }
                            D_8691A448.unk_374 = 1;
                            break;
                        case 2:
                            if (D_8691A448.unk_378 != 0) {
                                goto retry_pick;
                            }
                            D_8691A448.unk_378 = 1;
                            break;
                    }
                    break;
                case 3:
                    D_8691A448.unk_32C = guRandom() % 3;
                    switch (D_8691A448.unk_32C) {
                        case 0:
                            if (D_8691A448.unk_37C != 0) {
                                goto retry_pick;
                            }
                            D_8691A448.unk_37C = 1;
                            break;
                        case 1:
                            if (D_8691A448.unk_380 != 0) {
                                goto retry_pick;
                            }
                            D_8691A448.unk_380 = 1;
                            break;
                        case 2:
                            if (D_8691A448.unk_384 != 0) {
                                goto retry_pick;
                            }
                            D_8691A448.unk_384 = 1;
                            break;
                    }
                    break;
                case 4:
                    D_8691A448.unk_32C = guRandom() % 15;
                    break;
            }
        } else {
            switch (*(s32 *)(D_8691A2A0 + 0x48)) {
                case 0:
                    D_8691A448.unk_32C = guRandom() % 8;
                    switch (D_8690E8CC[D_8691A448.unk_32C]) {
                        PICK_BODY
                    }
                    break;
                case 1:
                    D_8691A448.unk_32C = guRandom() % 15;
                    switch (D_8690E8EC[D_8691A448.unk_32C]) {
                        PICK_BODY
                    }
                    break;
                case 2:
                    D_8691A448.unk_32C = guRandom() % 7;
                    switch (D_8690E928[D_8691A448.unk_32C]) {
                        PICK_BODY
                    }
                    break;
                case 3:
                    D_8691A448.unk_32C = guRandom() % 4;
                    switch (D_8690E944[D_8691A448.unk_32C]) {
                        PICK_BODY
                    }
                    break;
                case 4:
                    D_8691A448.unk_32C = guRandom() % 15;
                    break;
            }
        }
    }

restart:
    func_8690241C();
    attempts = 0;
    for (i = 0; i < D_8691A448.unk_320; i++) {
        if (D_8691A448.unk_388 != 0) {
            switch (*(s32 *)(D_8691A2A0 + 0x48)) {
                case 0:
                case 1:
                case 4:
                    D_8691A448.entries[i].unk_08 = 0;
                    break;
                case 2:
                    D_8691A448.entries[i].unk_08 = guRandom() % 97 % 2;
                    break;
                case 3:
                    D_8691A448.entries[i].unk_08 = guRandom() % 97 % 3;
                    break;
            }
        } else {
            switch (*(s32 *)(D_8691A2A0 + 0x48)) {
                case 0:
                case 1:
                case 4:
                    D_8691A448.entries[i].unk_08 = 0;
                    break;
                case 2:
                    D_8691A448.entries[i].unk_08 = guRandom() % 97 % 2;
                    break;
                case 3:
                    switch (D_8690E944[D_8691A448.unk_32C]) {
                        case 0:
                        case 5:
                            D_8691A448.entries[i].unk_08 = guRandom() % 97 % 3;
                            break;
                        case 3:
                        case 8:
                            D_8691A448.entries[i].unk_08 = guRandom() % 97 % 2;
                            break;
                    }
                    break;
            }
        }

        if (D_8691A448.unk_388 != 0) {
            switch (*(s32 *)(D_8691A2A0 + 0x48)) {
                case 0:
                    switch (D_8691A448.unk_32C) {
                        case 0:
                            D_8691A448.entries[i].unk_0C = kind = 1;
                            break;
                        case 1:
                            D_8691A448.entries[i].unk_0C = kind = 13;
                            break;
                        case 2:
                            D_8691A448.entries[i].unk_0C = kind = 0;
                            break;
                        case 3:
                            D_8691A448.entries[i].unk_0C = kind = 12;
                            break;
                        case 4:
                            D_8691A448.entries[i].unk_0C = kind = 0;
                            break;
                        case 5:
                            D_8691A448.entries[i].unk_0C = kind = 2;
                            break;
                        case 6:
                            D_8691A448.entries[i].unk_0C = kind = 11;
                            break;
                        case 7:
                            D_8691A448.entries[i].unk_0C = kind = 15;
                            break;
                        case 8:
                            D_8691A448.entries[i].unk_0C = kind = 13;
                            break;
                        case 9:
                            D_8691A448.entries[i].unk_0C = kind = 10;
                            break;
                    }
                    break;
                case 1:
                    switch (D_8691A448.unk_32C) {
                        case 0:
                            D_8691A448.entries[i].unk_0C = kind = 1;
                            break;
                        case 1:
                            D_8691A448.entries[i].unk_0C = kind = 13;
                            break;
                        case 2:
                            D_8691A448.entries[i].unk_0C = kind = 5;
                            break;
                        case 3:
                            D_8691A448.entries[i].unk_0C = kind = 16;
                            break;
                        case 4:
                            D_8691A448.entries[i].unk_0C = kind = 0;
                            break;
                        case 5:
                            D_8691A448.entries[i].unk_0C = kind = 12;
                            break;
                        case 6:
                            D_8691A448.entries[i].unk_0C = kind = 0;
                            break;
                        case 7:
                            D_8691A448.entries[i].unk_0C = kind = 6;
                            break;
                        case 8:
                            D_8691A448.entries[i].unk_0C = kind = 9;
                            break;
                        case 9:
                            D_8691A448.entries[i].unk_0C = kind = 2;
                            break;
                        case 10:
                            D_8691A448.entries[i].unk_0C = kind = 11;
                            break;
                        case 11:
                            D_8691A448.entries[i].unk_0C = kind = 15;
                            break;
                        case 12:
                            D_8691A448.entries[i].unk_0C = kind = 13;
                            break;
                        case 13:
                            D_8691A448.entries[i].unk_0C = kind = 8;
                            break;
                        case 14:
                            D_8691A448.entries[i].unk_0C = kind = 10;
                            break;
                    }
                    break;
                case 2:
                    switch (D_8691A448.unk_32C) {
                        case 0:
                            switch (D_8691A448.entries[i].unk_08) {
                                case 0:
                                    D_8691A448.entries[i].unk_0C = kind = 1;
                                    break;
                                case 1:
                                    D_8691A448.entries[i].unk_0C = kind = 13;
                                    break;
                            }
                            break;
                        case 1:
                            switch (D_8691A448.entries[i].unk_08) {
                                case 0:
                                    D_8691A448.entries[i].unk_0C = kind = 5;
                                    break;
                                case 1:
                                    D_8691A448.entries[i].unk_0C = kind = 16;
                                    break;
                            }
                            break;
                        case 2:
                            switch (D_8691A448.entries[i].unk_08) {
                                case 0:
                                    kind = D_8691A448.entries[i].unk_0C = 0;
                                    break;
                                case 1:
                                    kind = D_8691A448.entries[i].unk_0C = 12;
                                    break;
                            }
                            break;
                    }
                    break;
                case 3:
                    switch (D_8691A448.unk_32C) {
                        case 0:
                            switch (D_8691A448.entries[i].unk_08) {
                                case 0:
                                    kind = D_8691A448.entries[i].unk_0C = 0;
                                    break;
                                case 1:
                                    D_8691A448.entries[i].unk_0C = kind = 6;
                                    break;
                                case 2:
                                    D_8691A448.entries[i].unk_0C = kind = 9;
                                    break;
                            }
                            break;
                        case 1:
                            switch (D_8691A448.entries[i].unk_08) {
                                case 0:
                                    D_8691A448.entries[i].unk_0C = kind = 2;
                                    break;
                                case 1:
                                    D_8691A448.entries[i].unk_0C = kind = 11;
                                    break;
                                case 2:
                                    D_8691A448.entries[i].unk_0C = kind = 15;
                                    break;
                            }
                            break;
                        case 2:
                            switch (D_8691A448.entries[i].unk_08) {
                                case 0:
                                    D_8691A448.entries[i].unk_0C = kind = 13;
                                    break;
                                case 1:
                                    D_8691A448.entries[i].unk_0C = kind = 8;
                                    break;
                                case 2:
                                    D_8691A448.entries[i].unk_0C = kind = 10;
                                    break;
                            }
                            break;
                    }
                    break;
                case 4:
                    D_8691A448.entries[i].unk_0C = D_8690E954[guRandom() % 97 % 15];
                    kind = D_8691A448.entries[i].unk_0C;
                    break;
            }
        } else {
            switch (*(s32 *)(D_8691A2A0 + 0x48)) {
                case 0:
                    kind = D_8691A448.entries[i].unk_0C = D_8690E8CC[D_8691A448.unk_32C];
                    break;
                case 1:
                    kind = D_8691A448.entries[i].unk_0C = D_8690E8EC[D_8691A448.unk_32C];
                    break;
                case 2:
                    D_8691A448.entries[i].unk_0C = kind = D_8690E928[D_8691A448.unk_32C] + D_8691A448.entries[i].unk_08;
                    break;
                case 3:
                    D_8691A448.entries[i].unk_0C = kind = D_8690E944[D_8691A448.unk_32C] + D_8691A448.entries[i].unk_08;
                    break;
                case 4:
                    D_8691A448.entries[i].unk_0C = D_8690E954[guRandom() % 97 % 15];
                    kind = D_8691A448.entries[i].unk_0C;
                    break;
            }
        }

    retry_place:
        if (attempts > 200) {
            attempts = 0;
            goto restart;
        }
        range = &D_8690E558[kind];
        j = 0;
        z = D_8691A448.entries[i].unk_10 = guRandom() % 197;

        if (D_8691A448.unk_388 != 0) {
            switch (*(s32 *)(D_8691A2A0 + 0x48)) {
                case 0:
                case 1:
                    x = D_8691A448.entries[i].x = (f32)(guRandom() % range->unk_20) * scale + range->unk_1C;
                    break;
                case 2:
                    switch (D_8691A448.unk_32C) {
                        case 0:
                            x = D_8691A448.entries[i].x = (f32)(guRandom() % 800) * scale + 300.0f;
                            break;
                        case 1:
                            x = D_8691A448.entries[i].x = (f32)(guRandom() % 1280) * scale + 300.0f;
                            break;
                        case 2:
                            x = D_8691A448.entries[i].x = (f32)(guRandom() % 800) * scale + 300.0f;
                            break;
                    }
                    break;
                case 3:
                    switch (D_8691A448.unk_32C) {
                        case 0:
                            x = D_8691A448.entries[i].x = (f32)(guRandom() % 1360) * scale + 300.0f;
                            break;
                        case 1:
                            x = D_8691A448.entries[i].x = (f32)(guRandom() % 1040) * scale + 300.0f;
                            break;
                        case 2:
                            x = D_8691A448.entries[i].x = (f32)(guRandom() % 1120) * scale + 300.0f;
                            break;
                    }
                    break;
                case 4:
                    if ((kind == 3) || (kind == 4)) {
                        x = D_8691A448.entries[i].x = guRandom() % range->unk_20 + range->unk_1C;
                        z = D_8691A448.entries[i].unk_10 = guRandom() % 12;
                    } else {
                        x = D_8691A448.entries[i].x = (f32)(guRandom() % 1440) * scale + 300.0f;
                    }
                    break;
            }
        } else {
            switch (*(s32 *)(D_8691A2A0 + 0x48)) {
                case 0:
                case 1:
                    if ((kind == 3) || (kind == 4)) {
                        x = D_8691A448.entries[i].x = guRandom() % range->unk_20 + range->unk_1C;
                    } else {
                        x = D_8691A448.entries[i].x = (f32)(guRandom() % range->unk_20) * scale + range->unk_1C;
                    }
                    break;
                case 2:
                    switch (D_8690E928[D_8691A448.unk_32C]) {
                        case 0:
                            x = D_8691A448.entries[i].x = (f32)(guRandom() % 1040) * scale + 300.0f;
                            break;
                        case 3:
                            x = D_8691A448.entries[i].x = guRandom() % range->unk_20 + range->unk_1C;
                            break;
                        case 5:
                            x = D_8691A448.entries[i].x = (f32)(guRandom() % 1200) * scale + 300.0f;
                            break;
                        case 8:
                            x = D_8691A448.entries[i].x = (f32)(guRandom() % 1360) * scale + 300.0f;
                            break;
                        case 10:
                            x = D_8691A448.entries[i].x = (f32)(guRandom() % 720) * scale + 300.0f;
                            break;
                        case 13:
                            x = D_8691A448.entries[i].x = (f32)(guRandom() % 800) * scale + 300.0f;
                            break;
                        case 15:
                            x = D_8691A448.entries[i].x = (f32)(guRandom() % 1280) * scale + 300.0f;
                            break;
                    }
                    break;
                case 3:
                    switch (D_8690E944[D_8691A448.unk_32C]) {
                        case 0:
                            x = D_8691A448.entries[i].x = (f32)(guRandom() % 1040) * scale + 300.0f;
                            break;
                        case 3:
                            x = D_8691A448.entries[i].x = guRandom() % range->unk_20 + range->unk_1C;
                            break;
                        case 5:
                            x = D_8691A448.entries[i].x = (f32)(guRandom() % 1200) * scale + 300.0f;
                            break;
                        case 8:
                            x = D_8691A448.entries[i].x = (f32)(guRandom() % 1360) * scale + 300.0f;
                            break;
                    }
                    break;
                case 4:
                    if ((kind == 3) || (kind == 4)) {
                        x = D_8691A448.entries[i].x = guRandom() % range->unk_20 + range->unk_1C;
                        z = D_8691A448.entries[i].unk_10 = guRandom() % 12;
                    } else {
                        x = D_8691A448.entries[i].x = (f32)(guRandom() % 1440) * scale + 300.0f;
                    }
                    break;
            }
        }

        y = D_8691A448.entries[i].y = guRandom() % range->unk_18 + range->unk_14;
        x += D_8690E7BC[kind].unk_04;
        y += D_8690E7BC[kind].unk_08 * 3.0f;

        // Reroll this entry's position while it lies too close to an earlier entry.
        // chance and delta_y are reused as scratch here: IDO's register assignment in
        // both loops (chance in a0, delta_y in a1, other_x in a2, other_y in a3)
        // needs four distinct variables in these roles.
        if ((kind == 3) || (kind == 4)) {
            for (j = 0; j < i; j++) {
                other_x = D_8690E7BC[(D_8691A448.entries + j)->unk_0C].unk_04 + (D_8691A448.entries + j)->x;
                delta_y = (D_8691A448.entries + j)->unk_10;
                chance = z - delta_y;
                other_y = D_8690E7BC[(D_8691A448.entries + j)->unk_0C].unk_08 * 3.0f + (D_8691A448.entries + j)->y;
                if (chance * chance >= 576) {
                    continue;
                }
                chance = x - other_x;
                delta_y = y - other_y;
                if (chance * chance + delta_y * delta_y < 0x2000) {
                    attempts++;
                    goto retry_place;
                }
            }
        } else {
            for (j = 0; j < i; j++) {
                other_x = D_8690E7BC[(D_8691A448.entries + j)->unk_0C].unk_04 + (D_8691A448.entries + j)->x;
                other_y = D_8690E7BC[(D_8691A448.entries + j)->unk_0C].unk_08 * 3.0f + (D_8691A448.entries + j)->y;
                chance = x - other_x;
                delta_y = y - other_y;
                if (chance * chance + delta_y * delta_y < 0x400) {
                    attempts++;
                    goto retry_place;
                }
                if ((delta_y * delta_y < D_8690EB28[*(s32 *)(D_8691A2A0 + 0x48)]) && (chance * chance < 409600)) {
                    attempts++;
                    goto retry_place;
                }
            }
        }
    }

    if (D_8691A448.unk_388 != 0) {
        switch (*(s32 *)(D_8691A2A0 + 0x48)) {
            case 0:
            case 1:
            case 4:
                D_8691A448.unk_330 = 0;
                break;
            case 2:
                D_8691A448.unk_330 = guRandom() % 97 % 3;
                break;
            case 3:
                switch (guRandom() % 97 % 4) {
                    case 0:
                        D_8691A448.unk_330 = 0;
                        break;
                    case 1:
                        D_8691A448.unk_330 = 1;
                        break;
                    case 2:
                        D_8691A448.unk_330 = 3;
                        break;
                    case 3:
                        D_8691A448.unk_330 = 6;
                        break;
                }
                break;
        }
    } else {
        switch (*(s32 *)(D_8691A2A0 + 0x48)) {
            case 0:
            case 1:
            case 4:
                D_8691A448.unk_330 = 0;
                break;
            case 2:
                switch (D_8690E928[D_8691A448.unk_32C]) {
                    case 13:
                        D_8691A448.unk_330 = 0;
                        break;
                    case 0:
                    case 3:
                    case 5:
                    case 8:
                    case 10:
                    case 15:
                        D_8691A448.unk_330 = guRandom() % 97 % 3;
                        break;
                }
                break;
            case 3:
                switch (D_8690E944[D_8691A448.unk_32C]) {
                    case 0:
                        switch (guRandom() % 97 % 4) {
                            case 0:
                                D_8691A448.unk_330 = 0;
                                break;
                            case 1:
                                D_8691A448.unk_330 = 1;
                                break;
                            case 2:
                                D_8691A448.unk_330 = 3;
                                break;
                            case 3:
                                D_8691A448.unk_330 = 6;
                                break;
                        }
                        break;
                    case 3:
                    case 5:
                    case 8:
                        D_8691A448.unk_330 = guRandom() % 97 % 3;
                        break;
                }
                break;
        }
    }

    if (func_86904D48() == 0) {
        attempts = 0;
        goto restart;
    }

    for (i = 0; i < 4; i++) {
        D_8691A448.unk_334[i] = func_8690C20C(i);
        if (D_8691A448.unk_334[i] < 5) {
            D_8691A448.unk_344[i] = 20;
        } else if (D_8691A448.unk_334[i] < 15) {
            D_8691A448.unk_344[i] = 10;
        } else if (D_8691A448.unk_334[i] < 25) {
            D_8691A448.unk_344[i] = 5;
        } else {
            D_8691A448.unk_344[i] = 3;
        }
    }
    func_8690B700();
    func_8690B848();
}

#undef PICK_BODY

extern unk_D_8691A448 D_8691A448;

s32 func_86904D48(void) {
    s32 count = 0;
    s32 i;
    s32 cnt[3];

    for (i = 0; i < 3; i++) {
        cnt[i] = 0;
    }

    switch (D_8691A2E8) {
    case 0:
    case 1:
        for (i = 0; i < D_8691A448.unk_320; i++) {
            if (D_8691A448.entries[i].unk_08 == D_8691A778) {
                count++;
            }
        }
        break;
    case 2:
        switch (D_8691A448.unk_330) {
        case 0:
            for (i = 0; i < D_8691A448.unk_320; i++) {
                if (D_8691A448.entries[i].unk_08 == 0) {
                    count++;
                }
            }
            break;
        case 1:
            for (i = 0; i < D_8691A448.unk_320; i++) {
                if (D_8691A448.entries[i].unk_08 == 1) {
                    count++;
                }
            }
            break;
        case 2:
            count = D_8691A448.unk_320;
            for (i = 0; i < D_8691A448.unk_320; i++) {
                switch (D_8691A448.entries[i].unk_08) {
                case 0:
                    cnt[0]++;
                    break;
                case 1:
                    cnt[1]++;
                    break;
                }
            }
            if (cnt[0] == 0 || cnt[1] == 0) {
                return 0;
            }
            break;
        }
        break;
    case 3:
        switch (D_8691A448.unk_330) {
        case 0:
            for (i = 0; i < D_8691A448.unk_320; i++) {
                if (D_8691A448.entries[i].unk_08 == 0) {
                    count++;
                }
            }
            break;
        case 1:
            for (i = 0; i < D_8691A448.unk_320; i++) {
                if (D_8691A448.entries[i].unk_08 == 1) {
                    count++;
                }
            }
            break;
        case 2:
            for (i = 0; i < D_8691A448.unk_320; i++) {
                if (D_8691A448.entries[i].unk_08 == 0 ||
                    D_8691A448.entries[i].unk_08 == 1) {
                    count++;
                }
            }
            for (i = 0; i < D_8691A448.unk_320; i++) {
                switch (D_8691A448.entries[i].unk_08) {
                case 0:
                    cnt[0]++;
                    break;
                case 1:
                    cnt[1]++;
                    break;
                case 2:
                    break;
                }
            }
            if (cnt[0] == 0 || cnt[1] == 0) {
                return 0;
            }
            break;
        case 3:
            for (i = 0; i < D_8691A448.unk_320; i++) {
                if (D_8691A448.entries[i].unk_08 == 2) {
                    count++;
                }
            }
            break;
        case 4:
            for (i = 0; i < D_8691A448.unk_320; i++) {
                if (D_8691A448.entries[i].unk_08 == 0 ||
                    D_8691A448.entries[i].unk_08 == 2) {
                    count++;
                }
            }
            for (i = 0; i < D_8691A448.unk_320; i++) {
                switch (D_8691A448.entries[i].unk_08) {
                case 0:
                    cnt[0]++;
                    break;
                case 1:
                    break;
                case 2:
                    cnt[2]++;
                    break;
                }
            }
            if (cnt[0] == 0 || cnt[2] == 0) {
                return 0;
            }
            break;
        case 5:
            for (i = 0; i < D_8691A448.unk_320; i++) {
                if (D_8691A448.entries[i].unk_08 == 1 ||
                    D_8691A448.entries[i].unk_08 == 2) {
                    count++;
                }
            }
            for (i = 0; i < D_8691A448.unk_320; i++) {
                switch (D_8691A448.entries[i].unk_08) {
                case 0:
                    break;
                case 1:
                    cnt[1]++;
                    break;
                case 2:
                    cnt[2]++;
                    break;
                }
            }
            if (cnt[1] == 0 || cnt[2] == 0) {
                return 0;
            }
            break;
        case 6:
            count = D_8691A448.unk_320;
            for (i = 0; i < D_8691A448.unk_320; i++) {
                switch (D_8691A448.entries[i].unk_08) {
                case 0:
                    cnt[0]++;
                    break;
                case 1:
                    cnt[1]++;
                    break;
                case 2:
                    cnt[2]++;
                    break;
                }
            }
            if (cnt[0] == 0 || cnt[1] == 0 || cnt[2] == 0) {
                return 0;
            }
            break;
        }
        break;
    case 4:
        count = D_8691A448.unk_320;
        break;
    }
    return count;
}

s32 func_869053B4(s32 arg0) {
    s32 temp;
    s32 var_v1;

    temp = arg0 - func_86904D48();
    var_v1 = temp;
    if (arg0 == 0) {
        return 0;
    }
    if (temp < 0) {
        var_v1 = -temp;
    }
    switch (D_8691A2E8) {
    case 0:
    case 1:
        switch (var_v1) {
        case 0:
            return 0xA;
        case 1:
            return 5;
        case 2:
            return 1;
        }
        break;
    case 2:
    case 3:
        switch (var_v1) {
        case 0:
            return 0x14;
        case 1:
            return 0xA;
        case 2:
            return 5;
        }
        break;
    case 4:
        switch (var_v1) {
        case 0:
            return 0x28;
        case 1:
            return 0x14;
        case 2:
            return 0xA;
        }
        break;
    }
    return 0;
}

void func_869054CC(void) {
}

void func_869054D4(void) {
    s32 i;
    s16 frame;

    for (i = 0; i < 4; i++) {
        if (ModelAnim_IsFinished(&D_86919040[i])) {
            ModelAnim_SetFrame(&D_86919040[i], 10);
        }
    }

    if (StageContext_GetFadeMode() == 1) {
        for (i = 0; i < 4; i++) {
            ModelRenderer_ClearDisplayObject(&D_86919040[i]);
            Model_InitDisplayObject(&D_869195E0[i], 0, -1, D_86919030[i]);
            ModelAnim_SetAnimation(&D_869195E0[i], 0);
            frame = guRandom() % 20;
            ModelAnim_SetFrame(&D_869195E0[i], frame);
            ModelAnim_SetEventTrack(&D_869195E0[i], 0);
        }
        StageFade_StartFromOpaque(20);
        *(s32 *)D_8691AD58 = 4;
        fragment64_main(25);
        func_87F00688();
    }
}

/* mkdraft:func_86905630 begin */

extern void Audio_PlayMusic(s32);

void func_86905630(void) {
    s32 frame;
    f32 fadeIn;
    f32 fadeOut;
    f32 angle;
    s32 step;

    frame = *(s32 *)(D_8691A2A0 + 0x4C);
    *(s32 *)(D_8691A2A0 + 0x4C) = *(s32 *)(D_8691A2A0 + 0x4C) + 1;
    angle = (f32)frame / 135.0f * 180.0f * 182.0416718f;
    if (angle >= 0.0f) {
        step = (s32)(angle + 0.5f);
    } else {
        step = (s32)(angle - 0.5f);
    }
    fadeIn = (1.0 - D_80088E50[(step & 0xFFFF) >> 4]) * 0.5;
    fadeOut = 1.0 - fadeIn;
    if (frame == 0x19) {
        Audio_PlayMusic(0x1D);
        *(s32 *)(D_8691A2A0 + 0x18C) = 1;
    }
    D_8690EB3C = (D_8690EB4C[4] * fadeIn) + (D_8690EB4C[0] * fadeOut);
    D_8690EB40 = (D_8690EB4C[5] * fadeIn) + (D_8690EB4C[1] * fadeOut);
    D_8690EB44 = (D_8690EB4C[6] * fadeIn) + (D_8690EB4C[2] * fadeOut);
    D_8690EB48 = (D_8690EB4C[7] * fadeIn) + (D_8690EB4C[3] * fadeOut);
    if (frame >= 0x87) {
        *(s32 *)(D_8691A2A0 + 0x4C) = 0;
        *(s32 *)D_8691AD58 = 5;
    }
}
/* mkdraft:func_86905630 end */

void func_86905804(void) {
}

extern s32 PokeIcon_SetSlotSpecies(s32, s32, s32);
extern s32 PokeIcon_SetSlotPose(s32, s32, s32, s32);

void func_8690580C(void) {
    s32 counter;

    // The cues below fire on the value read here; the field keeps the
    // incremented value.
    counter = (*(s32 *)(D_8691A2A0 + 0x4C))++;
    if ((*(s32 *)(D_8691A2A0 + 0x48) == 0) && (counter == 0) && (*(s32 *)(D_8691A2A0 + 0x190) == 0)) {
        Audio_PlayMusic(0x1E);
    }
    if (counter == 0) {
        if (*(s32 *)(D_8691A2A0 + 0x48) != 4) {
            Audio_PlayDefaultSound(0x3F07);
        } else {
            Audio_PlayDefaultSound(0x3F0B);
        }
    }
    if (counter == 0x24) {
        Audio_PlayDefaultSound(0x3F03);
    }
    if (counter == 0) {
        func_86902640();
        if (D_8691A448.unk_388 != 0) {
            switch (D_8691A2E8) {
            case 4:
                break;
            case 0:
                switch (D_8691A448.unk_32C) {
                case 0:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0xAC);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0xAC);
                    break;
                case 1:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0xAF);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0xAF);
                    break;
                case 2:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x19);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x19);
                    break;
                case 3:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x8A);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x8A);
                    break;
                case 4:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x19);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x19);
                    break;
                case 5:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x36);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x36);
                    break;
                case 6:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0xDB);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0xDB);
                    break;
                case 7:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x51);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x51);
                    break;
                case 8:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0xAF);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0xAF);
                    break;
                case 9:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0xDA);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0xDA);
                    break;
                }
                break;
            case 1:
                switch (D_8691A448.unk_32C) {
                case 0:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0xAC);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0xAC);
                    break;
                case 1:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0xAF);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0xAF);
                    break;
                case 2:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x64);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x64);
                    break;
                case 3:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x52);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x52);
                    break;
                case 4:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x19);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x19);
                    break;
                case 5:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x8A);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x8A);
                    break;
                case 6:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x19);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x19);
                    break;
                case 7:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x65);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x65);
                    break;
                case 8:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x55);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x55);
                    break;
                case 9:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x36);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x36);
                    break;
                case 10:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0xDB);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0xDB);
                    break;
                case 11:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x51);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x51);
                    break;
                case 12:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0xAF);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0xAF);
                    break;
                case 13:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x54);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x54);
                    break;
                case 14:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0xDA);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0xDA);
                    break;
                }
                break;
            case 2:
                switch (D_8691A448.unk_32C) {       /* switch 4; irregular */
                case 0:
                    switch (D_8691A448.unk_330) {   /* switch 5; irregular */
                    case 0:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0xAC);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0xAC);
                        break;
                    case 1:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0xAF);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0xAF);
                        break;
                    case 2:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0xAC);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0xAC);
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 1, 0xAF);
                        PokeIcon_SetSlotPose(D_8690F9E0, 1, D_8690F9E4, 0xAF);
                        break;
                    }
                    break;
                case 1:
                    switch (D_8691A448.unk_330) {   /* switch 6; irregular */
                    case 0:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x64);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x64);
                        break;
                    case 1:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x52);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x52);
                        break;
                    case 2:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x64);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x64);
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 1, 0x52);
                        PokeIcon_SetSlotPose(D_8690F9E0, 1, D_8690F9E4, 0x52);
                        break;
                    }
                    break;
                case 2:
                    switch (D_8691A448.unk_330) {   /* switch 7; irregular */
                    case 0:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x19);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x19);
                        break;
                    case 1:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x8A);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x8A);
                        break;
                    case 2:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x19);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x19);
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 1, 0x8A);
                        PokeIcon_SetSlotPose(D_8690F9E0, 1, D_8690F9E4, 0x8A);
                        break;
                    }
                    break;
                }
                break;
            case 3:
                switch (D_8691A448.unk_32C) {       /* switch 8; irregular */
                case 0:
                    switch (D_8691A448.unk_330) {   /* switch 9; irregular */
                    case 0:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x19);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x19);
                        break;
                    case 1:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x65);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x65);
                        break;
                    case 3:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x55);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x55);
                        break;
                    case 6:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x19);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x19);
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 1, 0x65);
                        PokeIcon_SetSlotPose(D_8690F9E0, 1, D_8690F9E4, 0x65);
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 2, 0x55);
                        PokeIcon_SetSlotPose(D_8690F9E0, 2, D_8690F9E4, 0x55);
                        break;
                    }
                    break;
                case 1:
                    switch (D_8691A448.unk_330) {   /* switch 10; irregular */
                    case 0:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x36);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x36);
                        break;
                    case 1:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0xDB);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0xDB);
                        break;
                    case 3:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x51);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x51);
                        break;
                    case 6:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x36);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x36);
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 1, 0xDB);
                        PokeIcon_SetSlotPose(D_8690F9E0, 1, D_8690F9E4, 0xDB);
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 2, 0x51);
                        PokeIcon_SetSlotPose(D_8690F9E0, 2, D_8690F9E4, 0x51);
                        break;
                    }
                    break;
                case 2:
                    switch (D_8691A448.unk_330) {   /* switch 11; irregular */
                    case 0:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0xAF);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0xAF);
                        break;
                    case 1:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x54);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x54);
                        break;
                    case 3:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0xDA);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0xDA);
                        break;
                    case 6:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0xAF);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0xAF);
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 1, 0x54);
                        PokeIcon_SetSlotPose(D_8690F9E0, 1, D_8690F9E4, 0x54);
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 2, 0xDA);
                        PokeIcon_SetSlotPose(D_8690F9E0, 2, D_8690F9E4, 0xDA);
                        break;
                    }
                    break;
                }
                break;
            }
        } else {
            switch (D_8691A2E8) {
            case 4:
                break;
            case 0:
                switch (D_8690E8CC[D_8691A448.unk_32C]) {
                case 0:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x19);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x19);
                    break;
                case 1:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0xAC);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0xAC);
                    break;
                case 2:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x36);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x36);
                    break;
                case 10:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0xDA);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0xDA);
                    break;
                case 11:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0xDB);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0xDB);
                    break;
                case 12:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x8A);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x8A);
                    break;
                case 13:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0xAF);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0xAF);
                    break;
                case 15:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x51);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x51);
                    break;
                }
                break;
            case 1:
                switch (D_8690E8EC[D_8691A448.unk_32C]) {
                case 0:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x19);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x19);
                    break;
                case 1:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0xAC);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0xAC);
                    break;
                case 2:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x36);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x36);
                    break;
                case 3:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x32);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x32);
                    break;
                case 4:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x33);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x33);
                    break;
                case 5:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x64);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x64);
                    break;
                case 6:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x65);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x65);
                    break;
                case 8:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x54);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x54);
                    break;
                case 9:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x55);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x55);
                    break;
                case 10:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0xDA);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0xDA);
                    break;
                case 11:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0xDB);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0xDB);
                    break;
                case 12:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x8A);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x8A);
                    break;
                case 13:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0xAF);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0xAF);
                    break;
                case 15:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x51);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x51);
                    break;
                case 16:
                    PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x52);
                    PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x52);
                    break;
                }
                break;
            case 2:
                switch (D_8690E928[D_8691A448.unk_32C]) {
                case 0:
                    switch (D_8691A448.unk_330) {   /* switch 16; irregular */
                    case 0:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x19);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x19);
                        break;
                    case 1:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0xAC);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0xAC);
                        break;
                    case 2:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0xAC);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0xAC);
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 1, 0x19);
                        PokeIcon_SetSlotPose(D_8690F9E0, 1, D_8690F9E4, 0x19);
                        break;
                    }
                    break;
                case 3:
                    switch (D_8691A448.unk_330) {   /* switch 17; irregular */
                    case 0:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x32);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x32);
                        break;
                    case 1:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x33);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x33);
                        break;
                    case 2:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x32);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x32);
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 1, 0x33);
                        PokeIcon_SetSlotPose(D_8690F9E0, 1, D_8690F9E4, 0x33);
                        break;
                    }
                    break;
                case 5:
                    switch (D_8691A448.unk_330) {   /* switch 18; irregular */
                    case 0:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x64);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x64);
                        break;
                    case 1:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x65);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x65);
                        break;
                    case 2:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x64);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x64);
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 1, 0x65);
                        PokeIcon_SetSlotPose(D_8690F9E0, 1, D_8690F9E4, 0x65);
                        break;
                    }
                    break;
                case 8:
                    switch (D_8691A448.unk_330) {   /* switch 19; irregular */
                    case 0:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x54);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x54);
                        break;
                    case 1:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x55);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x55);
                        break;
                    case 2:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x54);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x54);
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 1, 0x55);
                        PokeIcon_SetSlotPose(D_8690F9E0, 1, D_8690F9E4, 0x55);
                        break;
                    }
                    break;
                case 10:
                    switch (D_8691A448.unk_330) {   /* switch 20; irregular */
                    case 0:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0xDA);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0xDA);
                        break;
                    case 1:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0xDB);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0xDB);
                        break;
                    case 2:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0xDA);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0xDA);
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 1, 0xDB);
                        PokeIcon_SetSlotPose(D_8690F9E0, 1, D_8690F9E4, 0xDB);
                        break;
                    }
                    break;
                case 13:
                    if (D_8691A448.unk_330 == 0) {
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0xAF);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0xAF);
                    }
                    break;
                case 15:
                    switch (D_8691A448.unk_330) {   /* switch 21; irregular */
                    case 0:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x51);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x51);
                        break;
                    case 1:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x52);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x52);
                        break;
                    case 2:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x51);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x51);
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 1, 0x52);
                        PokeIcon_SetSlotPose(D_8690F9E0, 1, D_8690F9E4, 0x52);
                        break;
                    }
                    break;
                }
                break;
            case 3:
                switch (D_8690E944[D_8691A448.unk_32C]) { /* switch 22; irregular */
                case 0:
                    switch (D_8691A448.unk_330) {   /* switch 23; irregular */
                    case 0:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x19);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x19);
                        break;
                    case 1:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0xAC);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0xAC);
                        break;
                    case 3:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x36);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x36);
                        break;
                    case 6:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0xAC);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0xAC);
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 1, 0x19);
                        PokeIcon_SetSlotPose(D_8690F9E0, 1, D_8690F9E4, 0x19);
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 2, 0x36);
                        PokeIcon_SetSlotPose(D_8690F9E0, 2, D_8690F9E4, 0x36);
                        break;
                    }
                    break;
                case 3:
                    switch (D_8691A448.unk_330) {   /* switch 24; irregular */
                    case 0:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x32);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x32);
                        break;
                    case 1:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x33);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x33);
                        break;
                    case 2:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x32);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x32);
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 1, 0x33);
                        PokeIcon_SetSlotPose(D_8690F9E0, 1, D_8690F9E4, 0x33);
                        break;
                    }
                    break;
                case 5:
                    switch (D_8691A448.unk_330) {   /* switch 25; irregular */
                    case 0:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x64);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x64);
                        break;
                    case 1:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x65);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x65);
                        break;
                    case 2:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x64);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x64);
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 1, 0x65);
                        PokeIcon_SetSlotPose(D_8690F9E0, 1, D_8690F9E4, 0x65);
                        break;
                    }
                    break;
                case 8:
                    switch (D_8691A448.unk_330) {   /* switch 26; irregular */
                    case 0:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x54);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x54);
                        break;
                    case 1:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x55);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x55);
                        break;
                    case 2:
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 0, 0x54);
                        PokeIcon_SetSlotPose(D_8690F9E0, 0, D_8690F9E4, 0x54);
                        PokeIcon_SetSlotSpecies(D_8690F9E0, 1, 0x55);
                        PokeIcon_SetSlotPose(D_8690F9E0, 1, D_8690F9E4, 0x55);
                        break;
                    }
                    break;
                }
                break;
            }
        }
    }
    if (counter >= 0x54) {
        *(s32 *)(D_8691A2A0 + 0x4C) = 0;
        *(s32 *)D_8691AD58 = 6;
    }
}

extern s32 PokeIcon_IsListIdle(s32);

extern void func_8690C7F0(s32);

extern s32 Texture_Draw(s32, s32, s32, s32, s32);

extern void UiTree_Draw(s32);

extern void func_87F0A6C8(s32, s32, s32 *, s32 *);

extern s32 func_87F0A688(s32, s32, s32);

extern s32 ResourceManager_GetTexture(s32, s32);

void func_86907614(void) {
    s32 timer = *(s32 *)(D_8691A2A0 + 76);
    s32 index;
    s32 pad[2]; // FAKE: preserve the original callback frame.
    s32 prim;
    s32 env;
    s32 color_pad[2]; // FAKE: preserve color word stack offsets.
    f64 fraction;
    if (PokeIcon_IsListIdle(D_8690F9E0) != 0 && timer != 0) {
        index = func_8690C46C();
        switch ((*(s32 *)(D_8691A2A0+72))) {
case 0:
 prim = 0xFFFFFFFF;
 env = 0x9B0078FF;
func_87F0A6C8(((s32 *)&D_8690FAC0)[index], 0x50503143, &prim, &env);
func_87F0A6C8(((s32 *)&D_8690FAC0)[index], 0x5050314D, &prim, &env);
func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x5050314D, 13);
prim = 0xFFFFFFFF;
env = 0x006400FF;
func_87F0A6C8(((s32 *)&D_8690FAC0)[index], 0x50503243, &prim, &env);
func_87F0A6C8(((s32 *)&D_8690FAC0)[index], 0x5050324D, &prim, &env);
func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x5050324D, 9);
prim = 0xFFFFFFFF;
env = 0x000082FF;
func_87F0A6C8(((s32 *)&D_8690FAC0)[index], 0x50503343, &prim, &env);
break;
case 1:
 prim = 0xFFFFFFFF;
 env = 0x9B0078FF;
func_87F0A6C8(((s32 *)&D_8690FAC0)[index], 0x50503143, &prim, &env);
func_87F0A6C8(((s32 *)&D_8690FAC0)[index], 0x5050314D, &prim, &env);
func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x5050314D, 14);
prim = 0xFFFFFFFF;
env = 0x006400FF;
func_87F0A6C8(((s32 *)&D_8690FAC0)[index], 0x50503243, &prim, &env);
func_87F0A6C8(((s32 *)&D_8690FAC0)[index], 0x5050324D, &prim, &env);
func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x5050324D, 9);
prim = 0xFFFFFFFF;
env = 0x000082FF;
func_87F0A6C8(((s32 *)&D_8690FAC0)[index], 0x50503343, &prim, &env);
break;
case 2:
 prim = 0xFFFFFFFF;
 env = 0x9B0078FF;
func_87F0A6C8(((s32 *)&D_8690FAC0)[index], 0x50503143, &prim, &env);
func_87F0A6C8(((s32 *)&D_8690FAC0)[index], 0x5050314D, &prim, &env);
func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x5050314D, 15);
prim = 0xFFFFFFFF;
env = 0x006400FF;
func_87F0A6C8(((s32 *)&D_8690FAC0)[index], 0x50503243, &prim, &env);
func_87F0A6C8(((s32 *)&D_8690FAC0)[index], 0x5050324D, &prim, &env);
func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x5050324D, 10);
prim = 0xFFFFFFFF;
env = 0x000082FF;
func_87F0A6C8(((s32 *)&D_8690FAC0)[index], 0x50503343, &prim, &env);
break;
case 3:
 prim = 0xFFFFFFFF;
 env = 0x9B0078FF;
func_87F0A6C8(((s32 *)&D_8690FAC0)[index], 0x50503143, &prim, &env);
func_87F0A6C8(((s32 *)&D_8690FAC0)[index], 0x5050314D, &prim, &env);
func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x5050314D, 16);
prim = 0xFFFFFFFF;
env = 0x006400FF;
func_87F0A6C8(((s32 *)&D_8690FAC0)[index], 0x50503243, &prim, &env);
func_87F0A6C8(((s32 *)&D_8690FAC0)[index], 0x5050324D, &prim, &env);
func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x5050324D, 10);
prim = 0xFFFFFFFF;
env = 0x000082FF;
func_87F0A6C8(((s32 *)&D_8690FAC0)[index], 0x50503343, &prim, &env);
break;
case 4:
 prim = 0xFFFFFFFF;
 env = 0x9B0078FF;
func_87F0A6C8(((s32 *)&D_8690FAC0)[index], 0x50503443, &prim, &env);
prim = 0xFFFFFFFF;
env = 0x006400FF;
func_87F0A6C8(((s32 *)&D_8690FAC0)[index], 0x50503243, &prim, &env);
func_87F0A6C8(((s32 *)&D_8690FAC0)[index], 0x5050324D, &prim, &env);
func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x5050324D, 11);
prim = 0xFFFFFFFF;
env = 0x000082FF;
func_87F0A6C8(((s32 *)&D_8690FAC0)[index], 0x50503343, &prim, &env);
break;
}
if (D_8691A448.unk_388 != 0) {
            switch ((*(s32 *)(D_8691A2A0+72))) {
            case 4:
                break;
            case 0:
                switch (D_8691A448.unk_32C) {
                case 0:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 14);
                    break;
                case 1:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 17);
                    break;
                case 2:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 15);
                    break;
                case 3:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 13);
                    break;
                case 4:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 15);
                    break;
                case 5:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 7);
                    break;
                case 6:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 8);
                    break;
                case 7:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 2);
                    break;
                case 8:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 17);
                    break;
                case 9:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 9);
                    break;
                }
                break;
            case 1:
                switch (D_8691A448.unk_32C) {
                case 0:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 14);
                    break;
                case 1:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 17);
                    break;
                case 2:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 1);
                    break;
                case 3:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 16);
                    break;
                case 4:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 15);
                    break;
                case 5:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 13);
                    break;
                case 6:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 15);
                    break;
                case 7:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 10);
                    break;
                case 8:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 4);
                    break;
                case 9:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 7);
                    break;
                case 10:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 8);
                    break;
                case 11:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 2);
                    break;
                case 12:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 17);
                    break;
                case 13:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 5);
                    break;
                case 14:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 9);
                    break;
                }
                break;
            case 2:
                switch (D_8691A448.unk_32C) {       /* switch 4; irregular */
                case 0:
                    switch (D_8691A448.unk_330) {   /* switch 5; irregular */
                    case 0:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 14);
                        break;
                    case 1:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 17);
                        break;
                    case 2:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3243, 14);
func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3343, 17);break;
                    }
                    break;
                case 1:
                    switch (D_8691A448.unk_330) {   /* switch 6; irregular */
                    case 0:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 1);
                        break;
                    case 1:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 16);
                        break;
                    case 2:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3243, 1);
func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3343, 16);break;
                    }
                    break;
                case 2:
                    switch (D_8691A448.unk_330) {   /* switch 7; irregular */
                    case 0:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 15);
                        break;
                    case 1:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 13);
                        break;
                    case 2:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3243, 15);
func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3343, 13);break;
                    }
                    break;
                }
                break;
            case 3:
                switch (D_8691A448.unk_32C) {       /* switch 8; irregular */
                case 0:
                    switch (D_8691A448.unk_330) {   /* switch 9; irregular */
                    case 0:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 15);
                        break;
                    case 1:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 10);
                        break;
                    case 3:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 4);
                        break;
                    case 6:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3443, 15);
func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 10);
func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3543, 4);break;
                    }
                    break;
                case 1:
                    switch (D_8691A448.unk_330) {   /* switch 10; irregular */
                    case 0:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 7);
                        break;
                    case 1:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 8);
                        break;
                    case 3:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 2);
                        break;
                    case 6:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3443, 7);
func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 8);
func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3543, 2);break;
                    }
                    break;
                case 2:
                    switch (D_8691A448.unk_330) {   /* switch 11; irregular */
                    case 0:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 17);
                        break;
                    case 1:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 5);
                        break;
                    case 3:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 9);
                        break;
                    case 6:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3443, 17);
func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 5);
func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3543, 9);break;
                    }
                    break;
                }
                break;
            }
        } else {
            switch ((*(s32 *)(D_8691A2A0+72))) {
            case 4:
                break;
            case 0:
                switch (D_8690E8CC[D_8691A448.unk_32C]) {
                case 0:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 15);
                    break;
                case 1:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 14);
                    break;
                case 2:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 7);
                    break;
                case 10:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 9);
                    break;
                case 11:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 8);
                    break;
                case 12:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 13);
                    break;
                case 13:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 17);
                    break;
                case 15:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 2);
                    break;
                }
                break;
            case 1:
                switch (D_8690E8EC[D_8691A448.unk_32C]) {
                case 0:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 15);
                    break;
                case 1:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 14);
                    break;
                case 2:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 7);
                    break;
                case 3:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 3);
                    break;
                case 4:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 6);
                    break;
                case 5:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 1);
                    break;
                case 6:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 10);
                    break;
                case 8:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 5);
                    break;
                case 9:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 4);
                    break;
                case 10:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 9);
                    break;
                case 11:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 8);
                    break;
                case 12:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 13);
                    break;
                case 13:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 17);
                    break;
                case 15:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 2);
                    break;
                case 16:
                    func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 16);
                    break;
                }
                break;
            case 2:
                switch (D_8690E928[D_8691A448.unk_32C]) {
                case 0:
                    switch (D_8691A448.unk_330) {   /* switch 16; irregular */
                    case 0:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 15);
                        break;
                    case 1:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 14);
                        break;
                    case 2:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3243, 14);
func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3343, 15);break;
                    }
                    break;
                case 3:
                    switch (D_8691A448.unk_330) {   /* switch 17; irregular */
                    case 0:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 3);
                        break;
                    case 1:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 6);
                        break;
                    case 2:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3243, 3);
func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3343, 6);break;
                    }
                    break;
                case 5:
                    switch (D_8691A448.unk_330) {   /* switch 18; irregular */
                    case 0:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 1);
                        break;
                    case 1:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 10);
                        break;
                    case 2:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3243, 1);
func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3343, 10);break;
                    }
                    break;
                case 8:
                    switch (D_8691A448.unk_330) {   /* switch 19; irregular */
                    case 0:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 5);
                        break;
                    case 1:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 4);
                        break;
                    case 2:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3243, 5);
func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3343, 4);break;
                    }
                    break;
                case 10:
                    switch (D_8691A448.unk_330) {   /* switch 20; irregular */
                    case 0:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 9);
                        break;
                    case 1:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 8);
                        break;
                    case 2:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3243, 9);
func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3343, 8);break;
                    }
                    break;
                case 13:
                    switch (D_8691A448.unk_330) {
                    case 0:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 17);
                        break;
                    }
                    break;
                case 15:
                    switch (D_8691A448.unk_330) {   /* switch 21; irregular */
                    case 0:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 2);
                        break;
                    case 1:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 16);
                        break;
                    case 2:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3243, 2);
func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3343, 16);break;
                    }
                    break;
                }
                break;
            case 3:
                switch (D_8690E944[D_8691A448.unk_32C]) { /* switch 22; irregular */
                case 0:
                    switch (D_8691A448.unk_330) {   /* switch 23; irregular */
                    case 0:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 15);
                        break;
                    case 1:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 14);
                        break;
                    case 3:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 7);
                        break;
                    case 6:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3443, 14);
func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 15);
func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3543, 7);break;
                    }
                    break;
                case 3:
                    switch (D_8691A448.unk_330) {   /* switch 24; irregular */
                    case 0:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 3);
                        break;
                    case 1:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 6);
                        break;
                    case 2:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3243, 3);
func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3343, 6);break;
                    }
                    break;
                case 5:
                    switch (D_8691A448.unk_330) {   /* switch 25; irregular */
                    case 0:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 1);
                        break;
                    case 1:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 10);
                        break;
                    case 2:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3243, 1);
func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3343, 10);break;
                    }
                    break;
                case 8:
                    switch (D_8691A448.unk_330) {   /* switch 26; irregular */
                    case 0:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 5);
                        break;
                    case 1:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3143, 4);
                        break;
                    case 2:
                        func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3243, 5);
func_87F0A688(((s32 *)&D_8690FAC0)[index], 0x4E4D3343, 4);break;
                    }
                    break;
                }
                break;
            }
        }
switch ((*(s32 *)(D_8691A2A0+72))) {
case 0:
case 1:
case 2:
case 3:
    UiTree_Draw(((s32 *)&D_8690FAC0)[index]);
    func_8690C7F0(index);
    break;
case 4:
    UiTree_Draw(((s32 *)&D_8690FAC0)[index]);
    break;
}
if (timer < 84 && timer >= 12) {
if (timer < 36) {
gSPDisplayList(D_800D0510++, D_80094E78);
gDPSetPrimColor(D_800D0510++, 0, 0, 230, 240, 255, 255);
gDPSetEnvColor(D_800D0510++, 0, 0, 80, 255);
{ Gfx *dl = D_800D0510++; dl->words.w0 = 0xFC30FE61; dl->words.w1 = 0x55FEF379; }
Texture_Draw((s32)(((timer - 12.0) / 24.0) * 73.0 + 644.0 * (1.0 - ((timer - 12.0) / 24.0))), 76, ResourceManager_GetTexture(416, 18), 0, 0);
gSPDisplayList(D_800D0510++, D_80094F50);
} else if(timer<60) {
gSPDisplayList(D_800D0510++, D_80094E78);
gDPSetPrimColor(D_800D0510++, 0, 0, 230, 240, 255, 255);
gDPSetEnvColor(D_800D0510++, 0, 0, 80, 255);
{ Gfx *dl = D_800D0510++; dl->words.w0 = 0xFC30FE61; dl->words.w1 = 0x55FEF379; }
Texture_Draw(73, 76, ResourceManager_GetTexture(416, 18), 0, 0);
gSPDisplayList(D_800D0510++, D_80094F50);
} else {
gSPDisplayList(D_800D0510++, D_80094E78);
gDPSetPrimColor(D_800D0510++, 0, 0, 230, 240, 255, 255);
gDPSetEnvColor(D_800D0510++, 0, 0, 80, 255);
{ Gfx *dl = D_800D0510++; dl->words.w0 = 0xFC30FE61; dl->words.w1 = 0x55FEF379; }
Texture_Draw((s32)(((timer - 60.0) / 24.0) * -500.0 + 73.0 * (1.0 - ((timer - 60.0) / 24.0))), 76, ResourceManager_GetTexture(416, 18), 0, 0);
gSPDisplayList(D_800D0510++, D_80094F50);
}
}
}
}

extern void func_87F0277C(u8 *);
extern s32 func_869053B4(s32);
#define W(off) (*(s32 *)(D_8691A2A0 + (off)))
void func_8690941C(void) {
    s32 frame;
    s32 i;
    s32 j;
    s32 save1[7];
    s32 cnt;
    S941C *st = (S941C *)D_8691A2A0;
    s32 save2[6];

    frame = W(0x4C)++;
    func_87F0277C(&D_86911298);
    if (D_8691A2E8 == 4 && frame >= 0x1D) {
        D_8691A2EC = 0;
        *(s32 *)D_8691AD58 = 8;
        return;
    }
    if (frame < 0x1E) {
        for (i = 0; i < 4; i++) {
            ModelAnim_SetEventFrame(&D_86919D00[i], *(s16 *)(D_8690EBA0 + i * 8 + 2));
            func_8003EF60(&D_86919D00[i]);
        }
    } else if (frame < 0x3C) {
        if (frame < 0x3B) {
            Audio_PlayDefaultSound(0x3000);
        }
    } else if (frame < 0x5A) {
        if (frame == 0x3C) {
            Audio_PlayDefaultSound(0x3F01);
        }
    } else if (frame < 0x82) {
        if (frame == 0x5A) {
            for (i = 0; i < 4; i++) {
                W(0x38 + i * 4) = func_869053B4(W(0x10 + i * 4));
            }
            if (func_86904D48() == W(0x10) || func_86904D48() == W(0x14) || func_86904D48() == W(0x18) ||
                func_86904D48() == W(0x1C)) {
                Audio_PlayDefaultSound(0x3F05);
                D_8691AD90 = 1;
            } else {
                D_8691AD90 = 0;
            }
            for (i = 0; i < 4; i++) {
                D_8691AD80[i] = guRandom() % 6;
            }
            if (W(0x38) + W(0x3C) + W(0x40) + W(0x44) == 0) {
                Audio_PlayDefaultSound(0x3F04);
                D_8691AD94 = 0;
            } else {
                D_8691AD94 = 1;
            }
        }
        for (i = 0; i < 4; i++) {
            if (func_86904D48() == W(0x10 + i * 4)) {
                if (frame == D_8691AD80[i] + 0x5A) {
                    if (D_8691A438[i]) {} // FAKE
                    ModelAnim_SetAnimation(&D_869195E0[i], 2);
                    ModelAnim_SetFrame(&D_869195E0[i], 0xB);
                }
            }
        }
        for (i = 0; i < 4; i++) {
            if (W(0x10 + i * 4) >= func_86904D48() + 3 || func_86904D48() - 3 >= W(0x10 + i * 4)) {
                if (frame == D_8691AD80[i] + 0x5A) {
                    ModelAnim_SetAnimation(&D_869195E0[i], 3);
                    if (D_8691A438[i] == 0) {
                        ModelAnim_SetEventTrack(&D_869195E0[i], 2);
                    }
                }
            }
        }
        for (i = 0; i < 4; i++) {
            if (ModelAnim_IsFinished(&D_869195E0[i]) && frame > D_8691AD80[i] + 0x5A) {
                ModelAnim_SetAnimation(&D_869195E0[i], 0);
                ModelAnim_SetEventTrack(&D_869195E0[i], 0);
            }
        }
        if (D_8691AD94 != 0) {
            switch (D_8691A2E8) {
                case 0:
                case 1:
                case 2:
                case 3:
                    if (D_8691AD90 != 0) {
                        Audio_PlayDefaultSound(0x1D08);
                    } else {
                        Audio_PlayDefaultSound(0x1E09);
                    }
                    break;
                case 4:
                    Audio_PlayDefaultSound(0x1C07);
                    break;
            }
        }
        for (i = 0; i < 4; i++) {
            ModelAnim_SetEventFrame(&D_86919D00[i], *(s16 *)(D_8690EBA0 + i * 8 + 2));
            func_8003EF60(&D_86919D00[i]);
        }
        if (!((frame - 0x5A) % 2)) {
            for (i = 0; i < 4; i++) {
                if (W(0x38 + i * 4) != 0) {
                    W(0x38 + i * 4)--;
                    W(0x28 + i * 4)++;
                    ModelAnim_SetEventFrame(&D_86919D00[i], *(s16 *)(D_8690EBA6 + i * 8));
                    func_8003EF60(&D_86919D00[i]);
                }
            }
            if (W(0x38) + W(0x3C) + W(0x40) + W(0x44) == 0) {
                if (frame >= 0x60) {
                    D_8691A2EC = 0x81;
                }
            } else {
                Audio_PlayDefaultSound(0x3F06);
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (ModelAnim_IsFinished(&D_869195E0[i])) {
                ModelAnim_SetAnimation(&D_869195E0[i], 0);
                ModelAnim_SetEventTrack(&D_869195E0[i], 0);
            }
        }
        if (D_8691AD94 != 0) {
            switch (D_8691A2E8) {
                case 0:
                case 1:
                case 2:
                case 3:
                    if (D_8691AD90 != 0) {
                        Audio_PlayDefaultSound(0x1D08);
                    } else {
                        Audio_PlayDefaultSound(0x1E09);
                    }
                    break;
                case 4:
                    Audio_PlayDefaultSound(0x1C07);
                    break;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (ModelAnim_IsFinished(&D_869195E0[i])) {
            ModelAnim_SetAnimation(&D_869195E0[i], 0);
        }
    }
    if (frame >= 0xBE && W(0x48) < 5) {
        D_8691A2C4 = 0;
        for (j = 0; j < 4; j++) {
            W(0x10 + j * 4) = 0;
        }
        for (j = 0; j < 7; j++) {
            save1[j] = (&D_8691A448.unk_354)[j];
        }
        for (j = 0; j < 6; j++) {
            save2[j] = (&D_8691A448.unk_370)[j];
        }
        D_8691A448 = D_8691A7D8;
        for (j = 0; j < 7; j++) {
            (&D_8691A448.unk_354)[j] = save1[j];
        }
        for (j = 0; j < 6; j++) {
            (&D_8691A448.unk_370)[j] = save2[j];
        }
        st->ec = 0;
        st->e8 = D_8691A2E8 + 1;
        switch (D_8691A2E8 + 1) {
            case 1:
                cnt = 0;
                for (j = 0; j < 4; j++) {
                    if (D_8691A2C8[j] == 10) {
                        cnt++;
                    }
                }
                if (cnt >= 3) {
                    D_8691A314 = (&D_8691A318)[-1] + 2; // FAKE: D_8691A314 += 2 (one address use per block)
                }
                if (cnt == 4 && D_8691A31C != 0) {
                    D_8691A318 = (&D_8691A314)[1] + 1; // FAKE: D_8691A318++
                }
                break;
            case 2:
                cnt = 0;
                for (j = 0; j < 4; j++) {
                    if (D_8691A2C8[j] == 20) {
                        cnt++;
                    }
                }
                if (cnt >= 3) {
                    D_8691A314 = (&D_8691A318)[-1] + 2; // FAKE: D_8691A314 += 2 (one address use per block)
                }
                break;
            case 3:
                cnt = 0;
                for (j = 0; j < 4; j++) {
                    if (D_8691A2C8[j] == 40) {
                        cnt++;
                    }
                }
                if (cnt >= 2) {
                    D_8691A314 = (&D_8691A318)[-1] + 2; // FAKE: D_8691A314 += 2 (one address use per block)
                }
                if (cnt == 4 && D_8691A31C != 0) {
                    D_8691A318 = (&D_8691A314)[1] + 1; // FAKE: D_8691A318++
                }
                break;
            case 4:
                cnt = 0;
                for (j = 0; j < 4; j++) {
                    if (D_8691A2C8[j] == 60) {
                        cnt++;
                    }
                }
                if (cnt > 0) {
                    D_8691A314 = (&D_8691A318)[-1] + 2; // FAKE: D_8691A314 += 2 (one address use per block)
                }
                break;
        }
        *(s32 *)D_8691AD58 = 5;
    }
}

extern void func_87F0A6C8(s32, s32, s32 *, s32 *);
extern void UiTree_Draw(s32);
void func_86909EAC(void) {
    s32 var_v0;
    s32 color1;
    s32 color2;

    var_v0 = *(s32 *)(D_8691A2A0 + 0x4C);
    if (var_v0 < 30) {
        if (*(s32 *)(D_8691A2A0 + 0x48) < 4) {
            *(s32 *)(D_8691A2A0 + 0x70) = 1;
        }
    } else if (var_v0 < 60) {
        *(s32 *)(D_8691A2A0 + 0x70) = 1;
        color1 = 0xFFB400FF;
        color2 = 0x000096FF;
        func_87F0A6C8(D_8690FABC, 0x50503643, &color1, &color2);
        UiTree_Draw(D_8690FABC);
    } else if (var_v0 < 90) {
        *(s32 *)(D_8691A2A0 + 0x70) = 1;
        color1 = 0xFFB400FF;
        color2 = 0x000096FF;
        func_87F0A6C8(D_8690FABC, 0x50503643, &color1, &color2);
        UiTree_Draw(D_8690FABC);
        func_8690CA50();
    } else {
        *(s32 *)(D_8691A2A0 + 0x70) = 0;
    }
}

extern s32 func_869053B4(s32);
extern void func_87F0C930(void *);
#define W(off) (*(s32 *)(D_8691A2A0 + (off)))
#define SOUND_SWITCH()                                   \
    if (D_8691ADA4 != 0) {                               \
        switch (W(0x48)) {                               \
        case 0:                                          \
        case 1:                                          \
        case 2:                                          \
        case 3:                                          \
            if (D_8691ADA0 != 0) {                       \
                Audio_PlayDefaultSound(0x1D08);                   \
            } else {                                     \
                Audio_PlayDefaultSound(0x1E09);                   \
            }                                            \
            break;                                       \
        case 4:                                          \
            Audio_PlayDefaultSound(0x1C07);                       \
            break;                                       \
        }                                                \
    }
// D_8691A2C8..D_8691A2FC is one block (defined with the rest of the .bss at the
// top of this file): as1 then shares the store `lui $at`s, and the copies below alias.
#define D_8691A2D8 (D_8691A2C8 + 4)
#define D_8691A2F0 (D_8691A2C8 + 10)
void func_86909FAC(void) {
    // The first four function statics of the object's .bss (0x8691AD98..0x8691ADA4).
    static s32 D_8691AD98;
    static s32 D_8691AD9C;
    static s32 D_8691ADA0;
    static s32 D_8691ADA4;
    s32 frame;
    s32 i;
    s32 flag;
    s32 v;
    f32 fa;
    u8 *ev;
    s32 flag2;
    u8 *obj;
    s32 left;

    frame = W(0x4C)++;
    if (*(u8 *)(*(u8 **)(D_8691AD58 + 0xC) + US_JP(0x2180, 0x2018)) == 4) {
        func_87F0C930(D_8691AD58 + 0x14);
    }
    if (frame < 0x78) {
        fa = (f32)frame / 120.0f * 180.0f * 182.0416718f;
        if (fa >= 0.0f) {
            v = (s32)(fa + 0.5f);
        } else {
            v = (s32)(fa - 0.5f);
        }
        fa = (f32)((1.0 - D_80088E50[(v & 0xFFFF) >> 4]) * 0.5);
        D_8690EB3C = D_8690EB4C[8] * fa + D_8690EB4C[4] * (f32)(1.0 - fa);
        D_8690EB40 = D_8690EB4C[9] * fa + D_8690EB4C[5] * (f32)(1.0 - fa);
        D_8690EB44 = D_8690EB4C[10] * fa + D_8690EB4C[6] * (f32)(1.0 - fa);
        D_8690EB48 = D_8690EB4C[11] * fa + D_8690EB4C[7] * (f32)(1.0 - fa);
        if (frame == 0) {
            Audio_PlayMusic(0x1F);
        }
        if (frame == 0) {
            for (i = 0; i < 4; i++) {
                D_8691A2D8[i] = D_8691A2C8[i];
            }
        }
        for (i = 0; i < 4; i++) {
            ModelAnim_SetEventFrame(&D_86919D00[i], *(s16 *)(D_8690EBA0 + i * 8 + 2));
            func_8003EF60(&D_86919D00[i]);
        }
        flag = 1;
        if (frame % 2) {
            if (W(0x194) != 0) {
                Audio_PlayDefaultSound(0x3209);
                W(0x194) = 0;
            }
        } else {
            for (i = 0; i < 4; i++) {
                if (W(0x38 + i * 4) != 0) {
                    W(0x38 + i * 4) = W(0x38 + i * 4) - 1;
                                        ModelAnim_SetEventFrame(&D_86919D00[i], *(s16 *)(D_8690EBA6 + i * 8));
                    func_8003EF60(&D_86919D00[i]);
                    D_86919D00[i].unk_024.y = D_86919D00[i].unk_024.y + 0.61;
                    if (flag != 0) {
                        Audio_PlayDefaultSound(0x3209);
                        flag = 0;
                        W(0x194) = 1;
                    }
                }
            }
        }
    } else if (frame < 0xB4) {
    } else if (frame < 0xD2) {
        if (frame == 0xB4) {
            Audio_PlayMusic(0x20);
        }
    } else if (frame < 0x122) {
        if (frame == 0xD2) {
            for (i = 0; i < 4; i++) {
                W(0x38 + i * 4) = func_869053B4(W(0x10 + i * 4));
            }
            if (W(0x10) == func_86904D48() || W(0x14) == func_86904D48() || W(0x18) == func_86904D48() || W(0x1C) == func_86904D48()) {
                Audio_PlayDefaultSound(0x3F05);
                D_8691ADA0 = 1;
            } else {
                D_8691ADA0 = 0;
            }
            if (W(0x38) + W(0x3C) + W(0x40) + W(0x44) == 0) {
                Audio_PlayDefaultSound(0x3F04);
                D_8691ADA4 = 0;
            } else {
                D_8691ADA4 = 1;
            }
        }
        SOUND_SWITCH()
        for (i = 0; i < 4; i++) {
            ModelAnim_SetEventFrame(&D_86919D00[i], *(s16 *)(D_8690EBA0 + i * 8 + 2));
            func_8003EF60(&D_86919D00[i]);
        }
        flag = 1;
        if ((frame - 0xD2) % 2) {
            if (W(0x194) != 0) {
                Audio_PlayDefaultSound(0x3209);
                W(0x194) = 0;
            }
        } else {
            for (i = 0; i < 4; i++) {
                if (W(0x38 + i * 4) != 0) {
                    W(0x38 + i * 4) = W(0x38 + i * 4) - 1;
                    W(0x28 + i * 4) = W(0x28 + i * 4) + 1;
                                        ModelAnim_SetEventFrame(&D_86919D00[i], *(s16 *)(D_8690EBA6 + i * 8));
                    func_8003EF60(&D_86919D00[i]);
                    D_86919D00[i].unk_024.y = D_86919D00[i].unk_024.y + 0.61;
                    if (flag != 0) {
                        Audio_PlayDefaultSound(0x3209);
                        flag = 0;
                        W(0x194) = 1;
                    }
                }
            }
            if (W(0x38) + W(0x3C) + W(0x40) + W(0x44) == 0) {
                W(0x4C) = 0x121;
            }
            if (W(0x4C) != 0x121) {
                Audio_PlayDefaultSound(0x310A);
            }
        }
    } else if (frame < 0x154) {
        if (frame == 0x122) {
            func_8690B89C();
        }
        SOUND_SWITCH()
    } else {
        flag2 = 1;
        if (frame == 0x154) {
            D_8691AD98 = 0;
            D_8691AD9C = 0;
            for (i = 0; i < 4; i++) {
                if (D_8691AB68[i] != 0) {
                    D_8691A2D8[i] = 100 - D_8691A2C8[i];
                } else {
                    D_8691A2F0[i] = 1;
                    D_8691A2D8[i] = D_8691A2C8[i];
                }
            }
        }
        D_8691AD98++;
        D_8691AD9C++;
        for (i = 0; i < 4; i++) {
            if (D_8691AB68[i] != 0) {
                // FAKE: byte-indexing D_86919D00 here (instead of &D_86919D00[i] and unk_024.y) keeps
                // the loop's spilled pointer in the target's stack slot.
                obj = &((u8 *)D_86919D00)[i * 0x168];
                ev = &D_8690EBA0[i * 8];
                if (W(0x38 + i * 4) != 0) {
                    W(0x38 + i * 4) = W(0x38 + i * 4) - 1;
                    *(f32 *)(&((u8 *)D_86919D00)[i * 0x168] + 0x28) = *(f32 *)(&((u8 *)D_86919D00)[i * 0x168] + 0x28) + 0.61;
                    if (flag2 != 0) {
                        Audio_PlayDefaultSound(0x3209);
                        flag2 = 0;
                    }
                }
                ModelAnim_SetAnimation(&D_869195E0[i], 2);
                if (ModelAnim_IsFinished(&D_869195E0[i])) {
                    ModelAnim_SetFrame(&D_869195E0[i], 0xA);
                }
                ModelAnim_SetEventFrame(obj, *(s16 *)(ev + 2 + (D_8691AD9C / 3 % 2) * 4));
                func_8003EF60(obj);
            } else {
                left = W(0x38 + i * 4);
                if (left != 0) {
                    if (left < D_8691AD98) {
                        *(f32 *)(&((u8 *)D_86919D00)[i * 0x168] + 0x28) = *(f32 *)(&((u8 *)D_86919D00)[i * 0x168] + 0x28) - 0.61 * left;
                        W(0x38 + i * 4) = 0;
                    } else {
                        *(f32 *)(&((u8 *)D_86919D00)[i * 0x168] + 0x28) = *(f32 *)(&((u8 *)D_86919D00)[i * 0x168] + 0x28) - 0.61 * D_8691AD98;
                        W(0x38 + i * 4) = left - D_8691AD98;
                    }
                }
                ModelAnim_SetAnimation(&D_869195E0[i], 1);
                ModelAnim_SetEventTrack(&D_869195E0[i], 1);
                if (ModelAnim_IsFinished(&D_869195E0[i])) {
                    ModelAnim_SetFrame(&D_869195E0[i], 0xA);
                }
            }
        }
    }
    if (W(0x38) == 0 && W(0x3C) == 0 && W(0x40) == 0 && W(0x44) == 0) {
        if (W(0x170) == 0 && frame >= 0x155) {
            W(0x174) = 1; W(0x178) = 1; W(0x17C) = 1; W(0x180) = 1; W(0x170) = 1;
        }
    }
    if (frame == 0x122) {
        *(s32 *)D_8691AD58 = 9;
    }
}
#undef W
#undef SOUND_SWITCH
#undef D_8691A2D8
#undef D_8691A2F0

void func_8690AA64(void) {
    s32 state;
    s32 color1;
    s32 color2;

    state = *(s32 *)(D_8691A2A0 + 0x4C);
    if (state < 120) {
        *(s32 *)(D_8691A2A0 + 0x70) = 0;
    } else if (state < 180) {
        *(s32 *)(D_8691A2A0 + 0x70) = 1;
        color1 = 0xFFB400FF;
        color2 = 0x000096FF;
        func_87F0A6C8(D_8690FAB8, 0x50503543, &color1, &color2);
        UiTree_Draw(D_8690FAB8);
        func_87F0A6C8(D_8690FABC, 0x50503643, &color1, &color2);
        UiTree_Draw(D_8690FABC);
    } else if (state < 210) {
        *(s32 *)(D_8691A2A0 + 0x70) = 1;
        color1 = 0xFFB400FF;
        color2 = 0x000096FF;
        func_87F0A6C8(D_8690FAB8, 0x50503543, &color1, &color2);
        UiTree_Draw(D_8690FAB8);
        func_87F0A6C8(D_8690FABC, 0x50503643, &color1, &color2);
        UiTree_Draw(D_8690FABC);
        func_8690CA50();
    } else if (state < 290) {
        *(s32 *)(D_8691A2A0 + 0x70) = 0;
    } else {
        // FAKE: gives the final arm a branch node, so the `b` at 0x8690AB9C
        // carries the `sw $zero, 0x70($v0)` at 0x8690ABA0 in its delay slot.
        // Without it the object is 0x164 bytes with 13 mismatched words.
        if (state) {
            if (state) {
            }
        }
    }
    if (state >= 341) {
        func_87F0A5BC(D_8690FA20);
    }
}

extern void func_87F026E8(s32, void *, u8 *, s32);

void func_8690ABCC(void) {
    s32 result;
    u32 index;
    u32 half;
    s32 half2;
    unk_func_87F0277C *obj;
    u8 *entry;

    result = 0;
    obj = D_87F119DC;
    obj->unk_48.x -= obj->unk_10.x;
    obj = D_87F119DC;
    index = ((u32)obj->unk_20);
    if (index != 0) {
        half = index >> 1;
        entry = (u8 *)D_8691AB78 + half * 0xC;
        *(f32 *)(entry + 0) = obj->unk_48.x;
        *(f32 *)(entry + 4) = obj->unk_48.z;
        *(s32 *)(entry + 8) = 1;
        if (half == 1) { // FAKE: dead compare keeps half in a named low register; diff score 220 without it.
        }
    }
    if ((obj->unk_10.x != 0.0f) && (obj->unk_48.x < 135.0f)) {
        *(s32 *)(D_8691A2A0 + 0x80) += 1;
        *(s32 *)(D_8691A2A0 + 0x88) += 1;
    }
    if (obj->unk_48.x < -250.0f) {
        result = 1;
    }
    if (obj->unk_1C > 0) {
        result = 1;
        *(s32 *)(D_8691A2A0 + 0x80) += 1;
    }
    if (result != 0) {
        index = ((u32)obj->unk_20);
        if (index != 0) {
            half2 = index >> 1;
            *(s32 *)(D_8691AB80 + half2 * 0xC) = 0;
            if (half2 == 1) { // FAKE: dead compare keeps half2 in a named low register; diff score 210 without it.
            }
        }
        D_8691A448.unk_324 -= 1;
        func_87F026E8(D_87F119D8, obj, D_8691A2A0, result);
        *(s32 *)(D_8691A2A0 + 0x88) -= 1;
    }
}

extern void *func_87F025B8(void *, void *);
extern s32 D_8691A318;

void func_8690AD3C(s32 arg0)
{
  u8 *obj;
  f32 x;
  f32 y;
  s32 lo;
  s32 hi;
  s32 count;
  s32 timer;
  x = D_8691A448.entries[arg0].x;
  y = D_8691A448.entries[arg0].y;
  lo = *((s32 *) (((u8 *) (&D_8690E558[D_8691A448.entries[arg0].unk_0C])) + 0xC));
  hi = *((s32 *) (((u8 *) (&D_8690E558[D_8691A448.entries[arg0].unk_0C])) + 0x10));
  count = (guRandom() % (hi + 1)) + lo;
  timer = D_8691A448.entries[arg0].unk_10;
  obj = func_87F025B8(D_86911448, func_8690ABCC);
  if (obj != NULL)
  {
    D_8691A448.unk_324 += 1;
    *((f32 *) (obj + 0x48)) = x - D_8690E7BC[D_8691A448.entries[arg0].unk_0C].unk_04;
    *((f32 *) (obj + 0x4C)) = -D_8690E7BC[D_8691A448.entries[arg0].unk_0C].unk_08;
    *((f32 *) (obj + 0x50)) = y;
    switch (D_8691A318)
    {
      case 0:
        count = (s32) (((f32) count) * 0.7f);
        if (D_8690F998 == 0)
      {
        count = (s32) (((f32) count) * 1.2f);
      }
        break;

      case 1:
        count = (s32) (((f32) count) * 0.85f);
        if (D_8690F998 == 0)
      {
        count = (s32) (((f32) count) * 1.2f);
      }
        break;

      case 2:
        count = (s32) ((f32) count);
        if (D_8690F998 == 0)
      {
        count = (s32) (((f32) count) * 1.2f);
      }
        break;

      case 3:
        count = (s32) (((f32) count) * 1.2f);
        if (D_8690F998 == 0)
      {
        count = (s32) (((f32) count) * 1.2f);
      }
        break;

    }

    switch (D_8691A448.entries[arg0].unk_0C)
    {
      case 3:
      case 4:
        break;

      default:
        if (0, D_8690F998 != 0)
        {
          if (((f32) count) < 4.0f)
          {
            count = 4;
          }
        }
        else if (((f32) count) < 4.8f)
        {
          count = 4;
        }
        break;
    }
    *((f32 *) (obj + 0x10)) = (f32) count;
    *((s32 *) (obj + 0x20)) = 0;
    switch (D_8691A448.entries[arg0].unk_0C)
    {
      case 3:
        *((s32 *) (obj + 0x1C)) = (-0x19) - timer;
        break;

      case 4:
        *((s32 *) (obj + 0x1C)) = (-0x19) - timer;
        break;

      default:
        *((s32 *) (obj + 0x1C)) = -0x3E8;
        break;
    }
    *((s16 *) (obj + 0x42)) = -0x4001;
    *((f32 *) (obj + 0x54)) = *((f32 *) ((u8 *) (&D_8690E7BC[D_8691A448.entries[arg0].unk_0C])));
    *((f32 *) (obj + 0x58)) = *((f32 *) ((u8 *) (&D_8690E7BC[D_8691A448.entries[arg0].unk_0C])));
    *((f32 *) (obj + 0x5C)) = *((f32 *) ((u8 *) (&D_8690E7BC[D_8691A448.entries[arg0].unk_0C])));
    *((s32 *) (obj + 0x38)) = timer + 0xD48;
    ModelRenderer_ClearDisplayObject(obj + 0x24);
    Model_InitDisplayObject(obj + 0x24, 0, -1, D_86919020);
  }
  obj = func_87F025B8(D_86911448, func_8690ABCC);
  if (obj != NULL)
  {
    D_8691A448.unk_324 += 1;
    *((f32 *) (obj + 0x48)) = x;
    *((f32 *) (obj + 0x4C)) = 0.0f;
    *((f32 *) (obj + 0x50)) = y;
    *((f32 *) (obj + 0x10)) = (f32) count;
    switch (D_8691A448.entries[arg0].unk_0C)
    {
      case 3:
        *((s32 *) (obj + 0x1C)) = (-0x19) - timer;
        break;

      case 4:
        *((s32 *) (obj + 0x1C)) = (-0x19) - timer;
        break;

      default:
        *((s32 *) (obj + 0x1C)) = -0x3E8;
        break;
    }
    *((f32 *) (obj + 0x54)) = *((f32 *) ((u8 *) (&D_8690E558[D_8691A448.entries[arg0].unk_0C])));
    *((f32 *) (obj + 0x58)) = *((f32 *) ((u8 *) (&D_8690E558[D_8691A448.entries[arg0].unk_0C])));
    *((f32 *) (obj + 0x5C)) = *((f32 *) ((u8 *) (&D_8690E558[D_8691A448.entries[arg0].unk_0C])));
    *((s32 *) (obj + 0x38)) = (D_8691A448.entries[arg0].unk_0C * 0xC8) + timer;
    *((s32 *) (obj + 0x20)) = D_8691A448.unk_324;
    ModelRenderer_ClearDisplayObject(obj + 0x24);
    Model_InitDisplayObject(obj + 0x24, 0, -1, D_86919020);
  }
}

/* mkdraft:func_8690B2A8 begin */
extern s32 ResourceManager_GetTexture(s32, s32);
extern s32 Texture_GetData(s32);
extern void GeoRender_ApplyMaterialState(void);

extern UnkE564 D_8690E564[];

void func_8690B2A8(s32 arg0, s32 arg1) {
    S1_unk_D_86002F58_004_000 *base;
    s32 handle;
    s32 index;
    s32 rem;
    s32 frame;

    if (arg0 == 5) {
        base = D_8009491C;
        index = ((u32)base->unk_000.unk_14) / 200;
        rem = ((u32)base->unk_000.unk_14) % 200;
        if (D_8690E564[index].unk00 == 0) {
            if (index == 3) {
                if (D_8691A2C4 < rem || D_8691A2C4 >= rem + 0x18) {
                    frame = 0;
                } else {
                    frame = D_8690E264[D_8691A2C4 - rem];
                }
            } else if (index == 4) {
                if (D_8691A2C4 < rem || D_8691A2C4 >= rem + 0x18) {
                    frame = 0;
                } else {
                    frame = D_8690E2DC[D_8691A2C4 - rem];
                }
            }
            handle = ResourceManager_GetTexture(D_8690E438[index].id, D_8690E438[index].frames[frame]);
        } else {
            switch (index) {
            case 5:
            case 6:
            case 7:
            case 15:
            case 16:
                if (rem % 2) {
                    handle = ResourceManager_GetTexture(D_8690E438[index].id,
                        D_8690E438[index].frames[D_8690E438[index].count - (D_8691A2C4 + rem) / 2 % D_8690E438[index].count]);
                } else {
                    handle = ResourceManager_GetTexture(D_8690E438[index].id,
                        D_8690E438[index].frames[(D_8691A2C4 + rem) / 2 % D_8690E438[index].count]);
                }
                break;
            default:
                handle = ResourceManager_GetTexture(D_8690E438[index].id,
                    D_8690E438[index].frames[(D_8691A2C4 + rem) / 2 % D_8690E438[index].count]);
                break;
            }
        }
        if ((UnkE438 *)&D_8690E548 == &D_8690E438[index]) {
            gDPPipeSync(D_800D0510++);
            gDPSetEnvColor(D_800D0510++, 0xC0, 0xC0, 0xC0, 0x80);
            gDPSetCombine(D_800D0510++, 0x50FFFF, 0xFFFFF238);
            { Gfx *segment = D_800D0510++;
              segment->words.w0 = 0xDB06003C;
              segment->words.w1 = (u32)Texture_GetData(handle); }
            gSPDisplayList(D_800D0510++, D_8690E438[index].dlist);
            GeoRender_ApplyMaterialState();
            return;
        }
        gDPPipeSync(D_800D0510++);
        gDPSetCombine(D_800D0510++, 0xFFFFFF, 0xFFFCF238);
        { Gfx *segment = D_800D0510++;
          segment->words.w0 = 0xDB06003C;
          segment->words.w1 = (u32)Texture_GetData(handle); }
        gSPDisplayList(D_800D0510++, D_8690E438[index].dlist);
        GeoRender_ApplyMaterialState();
    }
}
/* mkdraft:func_8690B2A8 end */

// Swap adjacent records when the current table-adjusted Y is smaller.
void func_8690B700(void) {
    unk_D_8691A448_entry temp;
    s32 i;
    s32 j;

    for (i = 1; i < D_8691A448.unk_320; i++) {
        for (j = i; j > 0; j--) {
            if (D_8690E7BC[D_8691A448.entries[j].unk_0C].unk_08 * 3.0f + D_8691A448.entries[j].y <
                D_8690E7BC[D_8691A448.entries[j - 1].unk_0C].unk_08 * 3.0f + D_8691A448.entries[j - 1].y) {
                temp = D_8691A448.entries[j];
                D_8691A448.entries[j] = D_8691A448.entries[j - 1];
                D_8691A448.entries[j - 1] = temp;
            }
        }
    }
}

extern void func_8690AD3C(s32);
void func_8690B848(void) {
    s32 var_s0;

    var_s0 = 0;
    if ((*(s32 *)((u8 *)(&D_8691A448) + (0x320))) > 0) {
        do {
            func_8690AD3C(var_s0);
            var_s0 += 1;
        } while (var_s0 < (*(s32 *)((u8 *)(&D_8691A448) + (0x320))));
    }
}

extern void func_87F0C930(void *);
extern void Fragment64_StartPlayerPanel(void *, void *, s32, s32, s32, s32, s32);
void func_8690B89C(void) {
    s32 *p;
    s32 max;
    s32 i;

    max = -1;
    for (p = (s32 *)D_8691A2A0; p < (s32 *)(D_8691A2A0 + 0x10); p++) {
        if (max < p[10]) {
            max = p[10];
        }
    }
    for (i = 0; i < 4; i++) {
        if (max == ((s32 *)D_8691A2A0)[i + 10]) {
            D_8691AB68[i] = 1;
        }
    }
    if (*(u8 *)(*(u8 **)(D_8691AD58 + 0xC) + US_JP(0x2180, 0x2018)) == 4) {
        func_87F0C930(D_8691AD58 + 0x14);
    } else {
        Fragment64_StartPlayerPanel(D_8690FA20, *(void **)(D_8691AD58 + 0xC), 7, D_8691AB68[0], D_8691AB68[1], D_8691AB68[2], D_8691AB68[3]);
    }
}

void func_8690B984(void) {
    s32 i;
    s32 a, b, c, d;
    s32 current;
    u8 *controller;
    for (i = 0; i != 4; i++) {
        switch (i) {
case 0: if ((*(u8 **)(D_8691AD58 + 12))[US_JP(0x2180, 0x2018)] != 4 && ((*(u8 **)(D_8691AD58 + 12))[US_JP(0x2182, 0x201A)] & 1)) continue; break;
case 1: if ((*(u8 **)(D_8691AD58 + 12))[US_JP(0x2180, 0x2018)] != 4 && ((*(u8 **)(D_8691AD58 + 12))[US_JP(0x2182, 0x201A)] & 2)) continue; break;
case 2: if ((*(u8 **)(D_8691AD58 + 12))[US_JP(0x2180, 0x2018)] != 4 && ((*(u8 **)(D_8691AD58 + 12))[US_JP(0x2182, 0x201A)] & 4)) continue; break;
case 3: if ((*(u8 **)(D_8691AD58 + 12))[US_JP(0x2180, 0x2018)] != 4 && ((*(u8 **)(D_8691AD58 + 12))[US_JP(0x2182, 0x201A)] & 8)) continue; break;
}
controller = ((u8 *)D_800CE060) + i * 40;
*(u16 *)(controller + 8) &= ~0x8000;
if (D_8690F998) { a = 21; b = 18; c = 15; d = 12; }
else { a = 25; b = 21; c = 18; d = 14; }
switch (*(s32 *)(D_8691A2A0 + 0x78)) {
case 0:
if (*(s32 *)(D_8691A2A0 + 0x80)) {
if (D_8691A448.unk_324) {
if (*(s32 *)(D_8691A2A0 + 0x84) == 0) {
if ((D_8691A448.unk_334[i] - *(s32 *)(D_8691A2A0 + i * 4 + 16)) != 0) {
 if (*(s32 *)(D_8691A2A0 + i * 4) > a) {
 if (guRandom() % D_8691A448.unk_344[i] == 0) *(u16 *)(controller + 8) |= 0x8000;
 }
}
} else {
if ((D_8691A448.unk_334[i] - *(s32 *)(D_8691A2A0 + i * 4 + 16)) != 0) {
 if (*(s32 *)(D_8691A2A0 + i * 4) >= 4) {
 if (guRandom() % D_8691A448.unk_344[i] == 0) *(u16 *)(controller + 8) |= 0x8000;
 }
}
}
} else {
current = *(s32 *)(D_8691A2A0 + i * 4 + 16);
if (current == 0) *(u16 *)(controller + 8) |= 0x8000;
if ((D_8691A448.unk_334[i] - current) != 0) {
 if (*(s32 *)(D_8691A2A0 + i * 4) >= 4) {
 if (guRandom() % D_8691A448.unk_344[i] < 2) *(u16 *)(controller + 8) |= 0x8000;
 }
}
}
} break;

case 1:
if (*(s32 *)(D_8691A2A0 + 0x80)) {
if (D_8691A448.unk_324) {
if (*(s32 *)(D_8691A2A0 + 0x84) == 0) {
if ((D_8691A448.unk_334[i] - *(s32 *)(D_8691A2A0 + i * 4 + 16)) != 0) {
 if (*(s32 *)(D_8691A2A0 + i * 4) > b) {
 if (guRandom() % D_8691A448.unk_344[i] == 0) *(u16 *)(controller + 8) |= 0x8000;
 }
}
} else {
if ((D_8691A448.unk_334[i] - *(s32 *)(D_8691A2A0 + i * 4 + 16)) != 0) {
 if (*(s32 *)(D_8691A2A0 + i * 4) >= 4) {
 if (guRandom() % D_8691A448.unk_344[i] == 0) *(u16 *)(controller + 8) |= 0x8000;
 }
}
}
} else {
current = *(s32 *)(D_8691A2A0 + i * 4 + 16);
if (current == 0) *(u16 *)(controller + 8) |= 0x8000;
if ((D_8691A448.unk_334[i] - current) != 0) {
 if (*(s32 *)(D_8691A2A0 + i * 4) >= 4) {
 if (guRandom() % D_8691A448.unk_344[i] < 2) *(u16 *)(controller + 8) |= 0x8000;
 }
}
}
} break;

case 2:
if (*(s32 *)(D_8691A2A0 + 0x80)) {
if (D_8691A448.unk_324) {
if (*(s32 *)(D_8691A2A0 + 0x84) == 0) {
if ((D_8691A448.unk_334[i] - *(s32 *)(D_8691A2A0 + i * 4 + 16)) != 0) {
 if (*(s32 *)(D_8691A2A0 + i * 4) > c) {
 if (guRandom() % D_8691A448.unk_344[i] == 0) *(u16 *)(controller + 8) |= 0x8000;
 }
}
} else {
if ((D_8691A448.unk_334[i] - *(s32 *)(D_8691A2A0 + i * 4 + 16)) != 0) {
 if (*(s32 *)(D_8691A2A0 + i * 4) >= 4) {
 if (guRandom() % D_8691A448.unk_344[i] == 0) *(u16 *)(controller + 8) |= 0x8000;
 }
}
}
} else {
current = *(s32 *)(D_8691A2A0 + i * 4 + 16);
if (current == 0) *(u16 *)(controller + 8) |= 0x8000;
if ((D_8691A448.unk_334[i] - current) != 0) {
 if (*(s32 *)(D_8691A2A0 + i * 4) >= 4) {
 if (guRandom() % D_8691A448.unk_344[i] < 2) *(u16 *)(controller + 8) |= 0x8000;
 }
}
}
} break;

case 3:
if (*(s32 *)(D_8691A2A0 + 0x80)) {
if (D_8691A448.unk_324) {
if (*(s32 *)(D_8691A2A0 + 0x84) == 0) {
if ((D_8691A448.unk_334[i] - *(s32 *)(D_8691A2A0 + i * 4 + 16)) != 0) {
 if (*(s32 *)(D_8691A2A0 + i * 4) > d) {
 if (guRandom() % D_8691A448.unk_344[i] == 0) *(u16 *)(controller + 8) |= 0x8000;
 }
}
} else {
if ((D_8691A448.unk_334[i] - *(s32 *)(D_8691A2A0 + i * 4 + 16)) != 0) {
 if (*(s32 *)(D_8691A2A0 + i * 4) >= 4) {
 if (guRandom() % D_8691A448.unk_344[i] == 0) *(u16 *)(controller + 8) |= 0x8000;
 }
}
}
} else {
current = *(s32 *)(D_8691A2A0 + i * 4 + 16);
if (current == 0) *(u16 *)(controller + 8) |= 0x8000;
if ((D_8691A448.unk_334[i] - current) != 0) {
 if (*(s32 *)(D_8691A2A0 + i * 4) >= 4) {
 if (guRandom() % D_8691A448.unk_344[i] < 2) *(u16 *)(controller + 8) |= 0x8000;
 }
}
}
} break;
} } }

/* mkdraft:func_8690C20C begin */
extern s32 D_8691A2C8[];

// Picks the per-mode threshold row and returns the offset added to a
// func_86904D48() roll, or 1 when that sum is not positive.
//
// `thresholds` copies all four mode rows of D_8690ECD8 (0x2A0 bytes); row 5
// with the mode base is the fallback when the stage and D_8691A2C8
// conditions hold, row `level` otherwise.  The first row whose entry exceeds
// `random` supplies the candidate offset from the D_8690EF78 copy.
//
// `random` holds the modulo result: writing it as `guRandom() % 200` in the
// assignment (instead of `guRandom()` plus `% 200` at each comparison) is
// what makes uopt sink one div/mfhi into each loop preheader and order the
// two spilled compiler temps as retail does (byte-offset counter at 0x20,
// offsets-element pointer at 0x24).

s32 func_8690C20C(s32 arg0)
{
  unk_D_8690ECD8_type thresholds;
  unk_D_8690EF78_type offsets;
  s32 i;
  s32 mode;
  s32 level;
  s32 random;
  thresholds = *((unk_D_8690ECD8_type *) D_8690ECD8);
  offsets = *((unk_D_8690EF78_type *) D_8690EF78);
  switch (*((s8 *) ((*((u8 **) (D_8691AD58 + 0xC))) + US_JP(0x2181, 0x2019))))
  {
    case 0:
      mode = 0;
      break;

    case 1:
      mode = 1;
      break;

    case 2:
      mode = 2;
      break;

    case 3:
      mode = 3;
      break;

  }

  level = D_8691A2E8;
  random = guRandom() % 200;

  if ((level == 4) && (D_8691A2C8[arg0] == 60))
  {
  for (i = 0; i < 7; i++)
  {
    if (thresholds.unk_00[mode][5][i] > random)
    {
        if ((func_86904D48() + offsets.unk_00[i]) <= 0)
        {
          return 1;
        }
        return func_86904D48() + offsets.unk_00[i];
    }
  }
  }
  for (i = 0; i < 7; i++)
  {
    if (thresholds.unk_00[mode][level][i] > random)
    {
        if ((func_86904D48() + offsets.unk_00[i]) <= 0)
        {
          return 1;
        }
        return func_86904D48() + offsets.unk_00[i];
    }
  }

}
/* mkdraft:func_8690C20C end */

// Computes the label variant func_8690C6C4 draws (its NMxC string groups on
// D_8690FAC0..D_8690FACC) from the game mode word D_8691A2E8. With
// D_8691A448.unk_388 set (the special stage flag func_86902640 rolls),
// modes 0/1 and 4 give 0 and 3 and mode 2/3 map unk_330 (0,1 -> 0; 2 -> 1;
// 3 -> 0; 6 -> 2). Without it, mode 2 indexes D_8690E928[unk_32C] (13 keeps
// unk_330 == 0 at 0; kinds 0,3,5,8,10,15 use the unk_330 mapping) and mode 3
// indexes D_8690E944[unk_32C] (kind 0 uses the 3/6 mapping; kinds 3,5,8 use
// the 0/1/2 mapping). Returns the variant it passed on.
s32 func_8690C46C(void) {
    s32 variant;

    if (D_8691A448.unk_388 != 0) {
        switch (D_8691A2E8) {
        case 0:
        case 1:
            variant = 0;
            break;
        case 2:
            switch (D_8691A448.unk_330) {           /* irregular */
            case 0:
            case 1:
                variant = 0;
                break;
            case 2:
                variant = 1;
                break;
            }
            break;
        case 3:
            switch (D_8691A448.unk_330) {           /* irregular */
            case 0:
            case 1:
            case 3:
                variant = 0;
                break;
            case 6:
                variant = 2;
                break;
            }
            break;
        case 4:
            variant = 3;
            break;
        }
    } else {
        switch (D_8691A2E8) {
        case 0:
        case 1:
            variant = 0;
            break;
        case 2:
            switch (D_8690E928[D_8691A448.unk_32C]) {
            case 13:
                if (D_8691A448.unk_330 == 0) {
                    variant = 0;
                }
                break;
            case 0:
            case 3:
            case 5:
            case 8:
            case 10:
            case 15:
                switch (D_8691A448.unk_330) {       /* irregular */
                case 0:
                case 1:
                    variant = 0;
                    break;
                case 2:
                    variant = 1;
                    break;
                }
                break;
            }
            break;
        case 3:
            switch (D_8690E944[D_8691A448.unk_32C]) { /* irregular */
            case 0:
                switch (D_8691A448.unk_330) {       /* irregular */
                case 0:
                case 1:
                case 3:
                    variant = 0;
                    break;
                case 6:
                    variant = 2;
                    break;
                }
                break;
            case 3:
            case 5:
            case 8:
                switch (D_8691A448.unk_330) {       /* irregular */
                case 0:
                case 1:
                    variant = 0;
                    break;
                case 2:
                    variant = 1;
                    break;
                }
                break;
            }
            break;
        case 4:
            variant = 3;
            break;
        }
    }
    func_8690C6C4(variant);
    return variant;
}

extern void func_87F0A6C8(s32, s32, s32 *, s32 *);
void func_8690C6C4(s32 arg0) {
    s32 sp24;
    s32 sp20;

    sp24 = -1;
    sp20 = 0x960000FF;
    switch (arg0) {
    case 0:
        func_87F0A6C8(D_8690FAC0, 0x4E4D3143, &sp24, &sp20);
        return;
    case 1:
        func_87F0A6C8(D_8690FAC4, 0x4E4D3243, &sp24, &sp20);
        func_87F0A6C8(D_8690FAC4, 0x4E4D3343, &sp24, &sp20);
        return;
    case 2:
        func_87F0A6C8(D_8690FAC8, 0x4E4D3443, &sp24, &sp20);
        func_87F0A6C8(D_8690FAC8, 0x4E4D3143, &sp24, &sp20);
        func_87F0A6C8(D_8690FAC8, 0x4E4D3543, &sp24, &sp20);
        return;
    case 3:
        func_87F0A6C8(D_8690FACC, 0x4E4D3143, &sp24, &sp20);
        return;
    }
}

extern s32 PokeIcon_GetImage(s32, s32);

void func_8690C7F0(s32 arg0) {
    switch (arg0) {
    case 0:
        gSPDisplayList(D_800D0510++, D_80094E38);
        Gfx_DrawTextureRgba16(140, 111, 40, 40, (u8 *)PokeIcon_GetImage(D_8690F9E0, 0), 40, 0);
        gSPDisplayList(D_800D0510++, D_80094F50);
        break;
    case 1:
        gSPDisplayList(D_800D0510++, D_80094E38);
        Gfx_DrawTextureRgba16(101, 111, 40, 40, (u8 *)PokeIcon_GetImage(D_8690F9E0, 0), 40, 0);
        Gfx_DrawTextureRgba16(179, 111, 40, 40, (u8 *)PokeIcon_GetImage(D_8690F9E0, 1), 40, 0);
        gSPDisplayList(D_800D0510++, D_80094F50);
        break;
    case 2:
        gSPDisplayList(D_800D0510++, D_80094E38);
        Gfx_DrawTextureRgba16(62, 111, 40, 40, (u8 *)PokeIcon_GetImage(D_8690F9E0, 0), 40, 0);
        Gfx_DrawTextureRgba16(140, 111, 40, 40, (u8 *)PokeIcon_GetImage(D_8690F9E0, 1), 40, 0);
        Gfx_DrawTextureRgba16(218, 111, 40, 40, (u8 *)PokeIcon_GetImage(D_8690F9E0, 2), 40, 0);
        gSPDisplayList(D_800D0510++, D_80094F50);
        break;
    case 3:
        break;
    }
}

extern s32 func_87F0A688(s32, s32, s32);

// Draws the count func_86904D48 returns on the two D_8690FAB0 text objects
// (loaded by func_8690073C): a one-digit layout on D_8690FAB0 when the count
// is under 10, a tens/ones pair of fields (PA1M/PA2M) on D_8690FAB0 + 4
// otherwise. Both layouts color their fields through func_87F0A6C8 with
// color words 0xFFB400FF and 0x96FF, store the digits with func_87F0A688,
// and finish with UiTree_Draw. PB7M receives 3 when the displayed digit is
// 0, 1, 6 or 8, 0 for 3, and 1 otherwise. The (u8 *)&D_8690FAB0 casts keep
// one cached base register for both word loads.
void func_8690CA50(void) {
    s32 color1;
    s32 color2;
    u32 digit;

    color1 = -0x4BFF01;
    color2 = 0x96FF;
    if (func_86904D48() < 10) {
        func_87F0A6C8((*(s32 *)((u8 *)(&D_8690FAB0) + (0))), 0x50503743, &color1, &color2);
        func_87F0A6C8((*(s32 *)((u8 *)(&D_8690FAB0) + (0))), 0x5042374D, &color1, &color2);
        func_87F0A6C8((*(s32 *)((u8 *)(&D_8690FAB0) + (0))), 0x5041304D, &color1, &color2);
        func_87F0A688((*(s32 *)((u8 *)(&D_8690FAB0) + (0))), 0x5041304D, func_86904D48());
        digit = func_86904D48();
        switch (digit) {
        case 0:
        case 1:
        case 6:
        case 8:
            func_87F0A688((*(s32 *)((u8 *)(&D_8690FAB0) + (0))), 0x5042374D, 3);
            break;
        case 3:
            func_87F0A688((*(s32 *)((u8 *)(&D_8690FAB0) + (0))), 0x5042374D, 0);
            break;
        default:
            func_87F0A688((*(s32 *)((u8 *)(&D_8690FAB0) + (0))), 0x5042374D, 1);
            break;
        }
        UiTree_Draw((*(s32 *)((u8 *)(&D_8690FAB0) + (0))));
        return;
    }
    func_87F0A6C8((*(s32 *)((u8 *)(&D_8690FAB0) + (4))), 0x50503743, &color1, &color2);
    func_87F0A6C8((*(s32 *)((u8 *)(&D_8690FAB0) + (4))), 0x5042374D, &color1, &color2);
    func_87F0A6C8((*(s32 *)((u8 *)(&D_8690FAB0) + (4))), 0x5041314D, &color1, &color2);
    func_87F0A6C8((*(s32 *)((u8 *)(&D_8690FAB0) + (4))), 0x5041324D, &color1, &color2);
    func_87F0A688((*(s32 *)((u8 *)(&D_8690FAB0) + (4))), 0x5041314D, func_86904D48() / 10);
    func_87F0A688((*(s32 *)((u8 *)(&D_8690FAB0) + (4))), 0x5041324D, func_86904D48() % 10);
    digit = func_86904D48() % 10U;
    switch (digit) {
    case 0:
    case 1:
    case 6:
    case 8:
        func_87F0A688((*(s32 *)((u8 *)(&D_8690FAB0) + (4))), 0x5042374D, 3);
        break;
    case 3:
        func_87F0A688((*(s32 *)((u8 *)(&D_8690FAB0) + (4))), 0x5042374D, 0);
        break;
    default:
        func_87F0A688((*(s32 *)((u8 *)(&D_8690FAB0) + (4))), 0x5042374D, 1);
        break;
    }
    UiTree_Draw((*(s32 *)((u8 *)(&D_8690FAB0) + (4))));
}

// Copies a camera pose from the D_86919D00 table into the object
// D_87F119DC points at: three floats to offsets 0x48/0x4C/0x50 and a
// halfword to 0x44. The selector is the word at D_87F119DC + 0x20; cases
// 0..11 pick source triples at offsets 0xAC, 0xBC, 0xCC, 0x214, 0x224,
// 0x234, 0x37C, 0x38C, 0x39C, 0x4E4, 0x4F4 and 0x504, and halfwords at
// 0x20 (cases 0..2), 0x188 (cases 3..5), 0x2F0 (cases 6..8) and 0x458
// (cases 9..11). Any other selector returns without copying.
void func_8690CCB8(void) {

    switch ((((u32)D_87F119DC->unk_20))) {
    case 0:
        (D_87F119DC->unk_48.x) = (f32) (*(f32 *)((u8 *)D_86919D00 + 0xAC));
        (D_87F119DC->unk_48.y) = (f32) (*(f32 *)((u8 *)D_86919D00 + 0xB0));
        (D_87F119DC->unk_48.z) = (f32) (*(f32 *)((u8 *)D_86919D00 + 0xB4));
        (D_87F119DC->unk_42.y) = (s16) (*(s16 *)((u8 *)D_86919D00 + 0x20));
        return;
    case 1:
        (D_87F119DC->unk_48.x) = (f32) (*(f32 *)((u8 *)D_86919D00 + 0xBC));
        (D_87F119DC->unk_48.y) = (f32) (*(f32 *)((u8 *)D_86919D00 + 0xC0));
        (D_87F119DC->unk_48.z) = (f32) (*(f32 *)((u8 *)D_86919D00 + 0xC4));
        (D_87F119DC->unk_42.y) = (s16) (*(s16 *)((u8 *)D_86919D00 + 0x20));
        return;
    case 2:
        (D_87F119DC->unk_48.x) = (f32) (*(f32 *)((u8 *)D_86919D00 + 0xCC));
        (D_87F119DC->unk_48.y) = (f32) (*(f32 *)((u8 *)D_86919D00 + 0xD0));
        (D_87F119DC->unk_48.z) = (f32) (*(f32 *)((u8 *)D_86919D00 + 0xD4));
        (D_87F119DC->unk_42.y) = (s16) (*(s16 *)((u8 *)D_86919D00 + 0x20));
        return;
    case 3:
        (D_87F119DC->unk_48.x) = (f32) (*(f32 *)((u8 *)D_86919D00 + 0x214));
        (D_87F119DC->unk_48.y) = (f32) (*(f32 *)((u8 *)D_86919D00 + 0x218));
        (D_87F119DC->unk_48.z) = (f32) (*(f32 *)((u8 *)D_86919D00 + 0x21C));
        (D_87F119DC->unk_42.y) = (s16) (*(s16 *)((u8 *)D_86919D00 + 0x188));
        return;
    case 4:
        (D_87F119DC->unk_48.x) = (f32) (*(f32 *)((u8 *)D_86919D00 + 0x224));
        (D_87F119DC->unk_48.y) = (f32) (*(f32 *)((u8 *)D_86919D00 + 0x228));
        (D_87F119DC->unk_48.z) = (f32) (*(f32 *)((u8 *)D_86919D00 + 0x22C));
        (D_87F119DC->unk_42.y) = (s16) (*(s16 *)((u8 *)D_86919D00 + 0x188));
        return;
    case 5:
        (D_87F119DC->unk_48.x) = (f32) (*(f32 *)((u8 *)D_86919D00 + 0x234));
        (D_87F119DC->unk_48.y) = (f32) (*(f32 *)((u8 *)D_86919D00 + 0x238));
        (D_87F119DC->unk_48.z) = (f32) (*(f32 *)((u8 *)D_86919D00 + 0x23C));
        (D_87F119DC->unk_42.y) = (s16) (*(s16 *)((u8 *)D_86919D00 + 0x188));
        return;
    case 6:
        (D_87F119DC->unk_48.x) = (f32) (*(f32 *)((u8 *)D_86919D00 + 0x37C));
        (D_87F119DC->unk_48.y) = (f32) (*(f32 *)((u8 *)D_86919D00 + 0x380));
        (D_87F119DC->unk_48.z) = (f32) (*(f32 *)((u8 *)D_86919D00 + 0x384));
        (D_87F119DC->unk_42.y) = (s16) (*(s16 *)((u8 *)D_86919D00 + 0x2F0));
        return;
    case 7:
        (D_87F119DC->unk_48.x) = (f32) (*(f32 *)((u8 *)D_86919D00 + 0x38C));
        (D_87F119DC->unk_48.y) = (f32) (*(f32 *)((u8 *)D_86919D00 + 0x390));
        (D_87F119DC->unk_48.z) = (f32) (*(f32 *)((u8 *)D_86919D00 + 0x394));
        (D_87F119DC->unk_42.y) = (s16) (*(s16 *)((u8 *)D_86919D00 + 0x2F0));
        return;
    case 8:
        (D_87F119DC->unk_48.x) = (f32) (*(f32 *)((u8 *)D_86919D00 + 0x39C));
        (D_87F119DC->unk_48.y) = (f32) (*(f32 *)((u8 *)D_86919D00 + 0x3A0));
        (D_87F119DC->unk_48.z) = (f32) (*(f32 *)((u8 *)D_86919D00 + 0x3A4));
        (D_87F119DC->unk_42.y) = (s16) (*(s16 *)((u8 *)D_86919D00 + 0x2F0));
        return;
    case 9:
        (D_87F119DC->unk_48.x) = (f32) (*(f32 *)((u8 *)D_86919D00 + 0x4E4));
        (D_87F119DC->unk_48.y) = (f32) (*(f32 *)((u8 *)D_86919D00 + 0x4E8));
        (D_87F119DC->unk_48.z) = (f32) (*(f32 *)((u8 *)D_86919D00 + 0x4EC));
        (D_87F119DC->unk_42.y) = (s16) (*(s16 *)((u8 *)D_86919D00 + 0x458));
        return;
    case 10:
        (D_87F119DC->unk_48.x) = (f32) (*(f32 *)((u8 *)D_86919D00 + 0x4F4));
        (D_87F119DC->unk_48.y) = (f32) (*(f32 *)((u8 *)D_86919D00 + 0x4F8));
        (D_87F119DC->unk_48.z) = (f32) (*(f32 *)((u8 *)D_86919D00 + 0x4FC));
        (D_87F119DC->unk_42.y) = (s16) (*(s16 *)((u8 *)D_86919D00 + 0x458));
        return;
    case 11:
        (D_87F119DC->unk_48.x) = (f32) (*(f32 *)((u8 *)D_86919D00 + 0x504));
        (D_87F119DC->unk_48.y) = (f32) (*(f32 *)((u8 *)D_86919D00 + 0x508));
        (D_87F119DC->unk_48.z) = (f32) (*(f32 *)((u8 *)D_86919D00 + 0x50C));
        (D_87F119DC->unk_42.y) = (s16) (*(s16 *)((u8 *)D_86919D00 + 0x458));
        /* fallthrough */
    default:
        return;
    }
}

extern void *func_87F025B8(void *, void *);
void func_8690CF8C(s32 arg0) {
    u8 *v1 = func_87F025B8(&D_8690FFE8, func_8690CCB8);
    if (v1 != NULL) {
        *(s32 *)(v1 + 0x38) = arg0;
        *(s32 *)(v1 + 0x20) = arg0;
        *(f32 *)(v1 + 0x48) = 0.0f;
        *(f32 *)(v1 + 0x4C) = 0.0f;
        *(f32 *)(v1 + 0x50) = 0.0f;
        ModelRenderer_ClearDisplayObject(v1 + 0x24);
        Model_InitDisplayObject(v1 + 0x24, 0, -1, D_86911290);
    }
}

void func_8690D000(s32 arg0, s32 arg1) {
    s32 tex;
    u8 *base;
    s32 value;
    s32 index;

    if (arg0 != 5) {
        return;
    }
    base = D_8009491C;
    index = *(s32 *)(base + 0x14);
    switch (*(s32 *)(D_8691A2A0 + 0x70)) {
        case 0:
            switch (index) {
                case 0:
                    value = *(s32 *)(D_8691A2A0 + 0x28) / 100;
                    if (value == 0) {
                        goto end;
                    }
                    tex = ResourceManager_GetTexture(415, D_8690EF94[value]);
                    break;
                case 1:
                    value = *(s32 *)(D_8691A2A0 + 0x28);
                    if (value / 100 == 0 && value / 10 % 10 == 0) {
                        goto end;
                    }
                    tex = ResourceManager_GetTexture(415, D_8690EF94[value / 10 % 10]);
                    break;
                case 2:
                    tex = ResourceManager_GetTexture(415, D_8690EF94[*(s32 *)(D_8691A2A0 + 0x28) % 10]);
                    break;
                case 3:
                    value = *(s32 *)(D_8691A2A0 + 0x2C) / 100;
                    if (value == 0) {
                        goto end;
                    }
                    tex = ResourceManager_GetTexture(415, D_8690EF94[value]);
                    break;
                case 4:
                    value = *(s32 *)(D_8691A2A0 + 0x2C);
                    if (value / 100 == 0 && value / 10 % 10 == 0) {
                        goto end;
                    }
                    tex = ResourceManager_GetTexture(415, D_8690EF94[value / 10 % 10]);
                    break;
                case 5:
                    tex = ResourceManager_GetTexture(415, D_8690EF94[*(s32 *)(D_8691A2A0 + 0x2C) % 10]);
                    break;
                case 6:
                    value = *(s32 *)(D_8691A2A0 + 0x30) / 100;
                    if (value == 0) {
                        goto end;
                    }
                    tex = ResourceManager_GetTexture(415, D_8690EF94[value]);
                    break;
                case 7:
                    value = *(s32 *)(D_8691A2A0 + 0x30);
                    if (value / 100 == 0 && value / 10 % 10 == 0) {
                        goto end;
                    }
                    tex = ResourceManager_GetTexture(415, D_8690EF94[value / 10 % 10]);
                    break;
                case 8:
                    tex = ResourceManager_GetTexture(415, D_8690EF94[*(s32 *)(D_8691A2A0 + 0x30) % 10]);
                    break;
                case 9:
                    value = *(s32 *)(D_8691A2A0 + 0x34) / 100;
                    if (value == 0) {
                        goto end;
                    }
                    tex = ResourceManager_GetTexture(415, D_8690EF94[value]);
                    break;
                case 10:
                    value = *(s32 *)(D_8691A2A0 + 0x34);
                    if (value / 100 == 0 && value / 10 % 10 == 0) {
                        goto end;
                    }
                    tex = ResourceManager_GetTexture(415, D_8690EF94[value / 10 % 10]);
                    break;
                case 11:
                    tex = ResourceManager_GetTexture(415, D_8690EF94[*(s32 *)(D_8691A2A0 + 0x34) % 10]);
                    break;
            }
            break;
        case 1:
            switch (index) {
                case 0:
                    tex = ResourceManager_GetTexture(415, 10);
                    break;
                case 1:
                    value = *(s32 *)(D_8691A2A0 + 0x10) / 10 % 10;
                    if (value == 0) {
                        goto end;
                    }
                    tex = ResourceManager_GetTexture(415, D_8690EF94[value]);
                    break;
                case 2:
                    tex = ResourceManager_GetTexture(415, D_8690EF94[*(s32 *)(D_8691A2A0 + 0x10) % 10]);
                    break;
                case 3:
                    tex = ResourceManager_GetTexture(415, 10);
                    break;
                case 4:
                    value = *(s32 *)(D_8691A2A0 + 0x14) / 10 % 10;
                    if (value == 0) {
                        goto end;
                    }
                    tex = ResourceManager_GetTexture(415, D_8690EF94[value]);
                    break;
                case 5:
                    tex = ResourceManager_GetTexture(415, D_8690EF94[*(s32 *)(D_8691A2A0 + 0x14) % 10]);
                    break;
                case 6:
                    tex = ResourceManager_GetTexture(415, 10);
                    break;
                case 7:
                    value = *(s32 *)(D_8691A2A0 + 0x18) / 10 % 10;
                    if (value == 0) {
                        goto end;
                    }
                    tex = ResourceManager_GetTexture(415, D_8690EF94[value]);
                    break;
                case 8:
                    tex = ResourceManager_GetTexture(415, D_8690EF94[*(s32 *)(D_8691A2A0 + 0x18) % 10]);
                    break;
                case 9:
                    tex = ResourceManager_GetTexture(415, 10);
                    break;
                case 10:
                    value = *(s32 *)(D_8691A2A0 + 0x1C) / 10 % 10;
                    if (value == 0) {
                        goto end;
                    }
                    tex = ResourceManager_GetTexture(415, D_8690EF94[value]);
                    break;
                case 11:
                    tex = ResourceManager_GetTexture(415, D_8690EF94[*(s32 *)(D_8691A2A0 + 0x1C) % 10]);
                    break;
            }
            break;
        case 2:
            goto end;
    }
    index = (s32)D_800D0510++; // FAKE: gDPPipeSync through `index`; a block-scoped Gfx pointer takes one more stack slot
    ((Gfx *)index)->words.w1 = 0;
    ((Gfx *)index)->words.w0 = 0xE7000000;
    switch (*(s32 *)(D_8691A2A0 + 0x70)) {
        case 0:
            gDPSetPrimColor(D_800D0510++, 0, 0, 255, 255, 255, 255);
            gDPSetEnvColor(D_800D0510++, 0, 0, 0, 255);
            gDPSetCombine(D_800D0510++, 0x30FFFF, 0xFFFFF238);
            break;
        case 1:
            gDPSetPrimColor(D_800D0510++, 0, 0, 255, 200, 0, 255);
            gDPSetEnvColor(D_800D0510++, 0, 0, 0, 255);
            gDPSetCombine(D_800D0510++, 0x30FFFF, 0xFFFFF238);
            break;
    }
    {
        Gfx *segment = D_800D0510++;
        segment->words.w0 = 0xDB06003C;
        segment->words.w1 = (u32)Texture_GetData(tex);
    }
    gSPDisplayList(D_800D0510++, D_86911294);
end:
    GeoRender_ApplyMaterialState();
}

/* mkdraft:func_8690DC88 begin */

void func_8690DC88(void) {
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0_3;
    f32 temp_fv0_4;
    f32 temp_fv0_5;
    s32 temp_v0;
    s32 var_v0;
    s32 var_v0_2;

    temp_v0 = *(s32 *)((u8 *)D_8691AD58 + 0);
    switch (temp_v0) {
    case 6:
        if (D_8691A2EC >= 0x32) {
            temp_fv0 = (f32) ((f64) ((D_8691A2EC * 0x5A) - 0x1194) / 10.0) * 182.04167f;
            if (temp_fv0 >= 0.0f) {
                var_v0 = (s32) (temp_fv0 + 0.5f);
            } else {
                var_v0 = (s32) (temp_fv0 - 0.5f);
            }
            temp_fv0_2 = (f32) ((f64) *(f32 *)((u8 *)&D_80087E50 + (((s32) (var_v0 & 0xFFFF) >> 4) * 4)) * 2.0526315789473686);
            D_87F119DC->unk_54.z = temp_fv0_2;
            D_87F119DC->unk_54.y = temp_fv0_2;
            D_87F119DC->unk_54.x = temp_fv0_2;
        }
        return;
    case 7:
        if (D_8691A2EC < 0x14) {
            D_87F119DC->unk_54.z = 2.0526316f;
            temp_fv0_3 = D_87F119DC->unk_54.z;
            D_87F119DC->unk_54.y = temp_fv0_3;
            D_87F119DC->unk_54.x = temp_fv0_3;
            return;
        }
        if (D_8691A2EC < 0x1E) {
            temp_fv0_4 = (f32) ((f64) ((D_8691A2EC * 0x5A) - 0x708) / 10.0) * 182.04167f;
            if (temp_fv0_4 >= 0.0f) {
                var_v0_2 = (s32) (temp_fv0_4 + 0.5f);
            } else {
                var_v0_2 = (s32) (temp_fv0_4 - 0.5f);
            }
            temp_fv0_5 = (3.0 - *(f32 *)((u8 *)&D_80087E50 + (((u16) var_v0_2 >> 4) * 4)) * 3.0) * D_8690F910;
            D_87F119DC->unk_54.z = temp_fv0_5;
            D_87F119DC->unk_54.y = temp_fv0_5;
            D_87F119DC->unk_54.x = temp_fv0_5;
            return;
        }
        temp_fv0_5 = 0.0;
        D_87F119DC->unk_54.x = temp_fv0_5;
        D_87F119DC->unk_54.y = temp_fv0_5;
        D_87F119DC->unk_54.z = temp_fv0_5;
        break;
    }
}
/* mkdraft:func_8690DC88 end */

extern void *func_87F025B8(void *, void *);
void func_8690DF18(void) {
    u8 *v1 = func_87F025B8(&D_86911298, func_8690DC88);
    if (v1 != NULL) {
        *(f32 *)(v1 + 0x48) = 0.0f;
        *(f32 *)(v1 + 0x4C) = 0.0f;
        *(f32 *)(v1 + 0x54) = 0.0f;
        *(f32 *)(v1 + 0x58) = 0.0f;
        *(f32 *)(v1 + 0x5C) = 0.0f;
        *(f32 *)(v1 + 0x50) = 50.0f;
        ModelRenderer_ClearDisplayObject(v1 + 0x24);
        Model_InitDisplayObject(v1 + 0x24, 0, -1, D_8691143C);
    }
}

/* mkdraft:func_8690DF90 begin */
extern s32 ResourceManager_GetTexture(s32, s32);
extern s32 Texture_GetData(s32);

void func_8690DF90(s32 arg0, s32 arg1) {
    s32 texture;

    if (arg0 == 5) {
        gDPPipeSync(D_800D0510++);
        gDPSetPrimColor(D_800D0510++, 0, 0, 0xFF, 0xBE, 0xF0, 0xFF);
        gDPSetEnvColor(D_800D0510++, 0x46, 0x00, 0x28, 0xFF);
        gDPSetCombineLERP(D_800D0510++, PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, 0, 0, 0, TEXEL0, K5, K5, 0, COMBINED, 0, 0, 0, COMBINED);
        texture = ResourceManager_GetTexture(0x1A0, 0x13);
        { Gfx* segment = D_800D0510++;
        segment->words.w0 = 0xDB06003C;
        segment->words.w1 = (u32)Texture_GetData(texture); }
        gSPDisplayList(D_800D0510++, D_86911440);
        GeoRender_ApplyMaterialState();
    }
}
/* mkdraft:func_8690DF90 end */
