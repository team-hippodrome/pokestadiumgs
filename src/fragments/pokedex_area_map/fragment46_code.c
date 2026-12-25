#include "global.h"
#include "fragment46.h"
#include "geo.h"
#ifndef FRAGMENT46_LOOKUP_ENTRY_DEFINED
#define FRAGMENT46_LOOKUP_ENTRY_DEFINED
#endif

extern Gfx D_8AE07330[], D_8AE07368[], D_8AE07380[], D_8AE07398[], D_8AE073F0[], D_8AE07460[], D_8AE07478[], D_8AE07590[], D_8AE075D0[], D_8AE075E0[];
extern Vtx D_8AE07490[], D_8AE07510[];
extern s32 D_8AE098EC, D_8AE098F0;
#include "4CC20.h"
#include "47580.h"
#include "4F800.h"
#include "8470.h"
#include "3A00.h"
#include "3280.h"
#include "4420.h"
#include "65820.h"
#include "audio_cue_dispatch.h"
#include "4EE50.h"
#include "3FBE0.h"
#include "4C2E0.h"
#include "7A50.h"
#include "6DEC0.h"
#include "39C70.h"
#include "controller.h"
extern u8 D_8AE071E8[], D_8AE07228[];
extern s32 D_8AE09918, D_8AE09900, D_8AE09908, D_8AE09910, D_8AE09914;

void Fragment46_PlaySound(s32 sound) {
    Audio_PlayCue(sound);
}

extern Triple32 D_8AE078F4;
extern Triple32 D_8AE07900;
void func_8AE00040(void) {
    D_8AE098B0 = 1;
    D_8AE084E4 = D_8AE098A8;
    D_8AE084BC = D_8AE084C4;
    D_8AE098B8 = D_8AE078F4;
    D_8AE098C8 = D_8AE07900;
    D_8AE084E0 = 0;
}

extern Triple32 D_8AE078DC;
extern Triple32 D_8AE078E8;
extern Triple32 D_8AE0790C;
extern Triple32 D_8AE07918;
void func_8AE000C8(void) {
    D_8AE098B0 = 0;
    D_8AE084E4 = D_8AE098A4;
    D_8AE084BC = D_8AE084C0;
    D_8AE098B8 = D_8AE078DC;
    D_8AE098C8 = D_8AE078E8;
    D_8AE084E0 = 0;
}

void func_8AE0014C(void) {
    D_8AE098B0 = 2;
    D_8AE084E4 = D_8AE098AC;
    D_8AE084BC = D_8AE084C8;
    D_8AE098B8 = D_8AE0790C;
    D_8AE098C8 = D_8AE07918;
    D_8AE084E0 = 0;
}

extern void Fragment46_PlaySound(s32 sound);
void func_8AE001D4(void) {
    D_8AE09B54 = 1;
    D_8AE09B44 = Text_GetString(0x2B, 6);
    D_8AE09B48 = Font_MeasureTextExtent(1, 0, D_8AE09B44);
    Fragment46_PlaySound(0x47);
}

extern void Fragment46_PlaySound(s32 sound);
void func_8AE00230(s32 arg0) { if (arg0 != 0) { if ((D_8AE084EC != 1) && (D_8AE09B54 == 1)) { Fragment46_PlaySound(0x48); } } D_8AE09B54 = 0; D_8AE09B44 = Text_GetString(0x2B, 5); D_8AE09B48 = Font_MeasureTextExtent(1, 0, D_8AE09B44); }

extern void Vec3f_CalculateDistanceAngles(S1_Vec3f *, S1_Vec3f *, s32 *, s16 *, s16 *);
s32 func_8AE002AC(s32 arg0, SceneDirectionalLight *arg1) { u8 out[12]; if (arg0 == 2) { Vec3f_CalculateDistanceAngles(&D_80094908->unk_60.at, &D_80094908->unk_60.eye, (s32 *)(out + 4), (s16 *)(out + 2), (s16 *)out); arg1->pitch = *(s16 *)(out + 2) + DEG_TO_BINANG(45); arg1->yaw = *(s16 *)out - DEG_TO_BINANG(45); } return 0; }

s32 func_8AE00314(s32 arg0, SceneDirectionalLight *arg1) { u8 out[3][4]; if (arg0 == 2) { Vec3f_CalculateDistanceAngles(&D_80094908->unk_60.at, &D_80094908->unk_60.eye, (s32 *)&out[1][0], (s16 *)&out[0][2], (s16 *)&out[0][0]); arg1->pitch = -DEG_TO_BINANG(45) - *(s16 *)&out[0][2]; arg1->yaw = *(s16 *)&out[0][0] + DEG_TO_BINANG(135); } return 0; }

extern void GeoCamera_SetEyeAtUp(void *, s32, s32, s32, f32, f32, f32, s32);
extern void GeoCamera_SetPerspective(void *, f32, f32, f32);
void func_8AE00380(void) {
    u8 *temp_v0;
    u8 *temp_v1;
    temp_v0 = (u8 *)D_8AE084BC + 0xB4;
    temp_v1 = (u8 *)D_8AE084BC + 0xA8;
    GeoCamera_SetEyeAtUp(D_8AE084BC,
        *(s32 *)(temp_v1 + 0), *(s32 *)(temp_v1 + 4), *(s32 *)(temp_v1 + 8),
        *(f32 *)(temp_v0 + 0), *(f32 *)(temp_v0 + 4), *(f32 *)(temp_v0 + 8), 0);
    GeoCamera_SetPerspective(D_8AE084BC, 30.0f, 100.0f, 12800.0f);
    D_80094908 = D_8AE084BC;
}

extern void Icon_LoadForPokemon(void *, s16, s32);
void func_8AE003F8(void) {
    sMonTextures = main_pool_alloc(0xC80, 0);
    Icon_LoadForPokemon((void *)sMonTextures, D_8AE0A15E, 0);
}

void func_8AE0043C(void) {
    gSPDisplayList(D_800D0510++, D_80094E00);
    gDPSetEnvColor(D_800D0510++, 0xC8, 0xFF, 0xFF, 0xB4);
    gSPDisplayList(D_800D0510++, D_80094EF8);
    gSPDisplayList(D_800D0510++, D_80094F50);
}

void func_8AE004C0(Fragment46LookupEntry *arg0, Mtx *arg1, Mtx *arg2, u8 arg3) {
 s32 i;
 u8 *texture_start;
 Mtx translation;
 Mtx scale_mtx;
 f32 scale;
 f32 selected_scale;
 s32 angle;
 s16 (*position)[3];
 angle = (u16)(D_8AE08506 * 2000);
 if (D_8AE084EC == 1) {
  scale = 3.0f;
  selected_scale = 5.0f;
 } else {
  scale = D_80087E50[(u16)angle >> 4] * 0.5f + 3.0f;
  selected_scale = D_80088E50[(u16)angle >> 4] + 5.0f;
 }
 texture_start = (u8 *)sMonTextures;
 if (arg0->key == D_8AE084E0) {
 guScale(&scale_mtx, selected_scale, selected_scale, selected_scale);
 position = (s16 (*)[3])arg0->pad8;
 } else {
 guScale(&scale_mtx,scale,scale,scale);
 position = (s16 (*)[3])arg0->pad8;
 }
 guTranslate(&translation,(*position)[0],(*position)[2],-(*position)[1]);
 guMtxCatL(&scale_mtx,&translation,&translation);
 guMtxCatL(arg2,&translation,arg1);
 gSPDisplayList(D_800D0510++,D_8AE073F0);
 gDPSetPrimColor(D_800D0510++,255,255,255,255,255,arg3);
 gSPMatrix(D_800D0510++,arg1,G_MTX_MODELVIEW|G_MTX_LOAD|G_MTX_PUSH);
 gSPDisplayList(D_800D0510++,D_8AE07460);
 gSPPopMatrix(D_800D0510++,G_MTX_MODELVIEW);
 gSPDisplayList(D_800D0510++,D_8AE07478);
 gSPDisplayList(D_800D0510++,D_8AE07590);
 gDPSetPrimColor(D_800D0510++,255,255,255,255,255,arg3);
 i = 0;
 do {
  gDPLoadTextureTile(D_800D0510++,texture_start + i * 1600,G_IM_FMT_RGBA,G_IM_SIZ_16b,40,20,0,0,39,19,0,G_TX_CLAMP|G_TX_MIRROR,G_TX_CLAMP|G_TX_MIRROR,6,5,0,0);
  gDPPipeSync(D_800D0510++);
  gSPMatrix(D_800D0510++,arg1,G_MTX_MODELVIEW|G_MTX_LOAD|G_MTX_PUSH);
  gSPVertex(D_800D0510++,D_8AE07490 + i * 4,4,0);
  i++;
  gSPDisplayList(D_800D0510++,D_8AE075D0);
  gSPPopMatrix(D_800D0510++,G_MTX_MODELVIEW);
 } while (i < 2);
 gSPDisplayList(D_800D0510++,D_8AE075E0);
 if (arg0->value == 8) { gDPSetPrimColor(D_800D0510++,255,255,0,128,255,arg3); }
 else if (arg0->value & 0x18) {
  if (!(arg0->value & 0xE7)) { gDPSetPrimColor(D_800D0510++,255,255,0,128,255,arg3); }
  else { gDPSetPrimColor(D_800D0510++,255,255,200,50,200,arg3); }
 } else { gDPSetPrimColor(D_800D0510++,255,255,255,100,100,arg3); }
 gSPDisplayList(D_800D0510++,D_8AE07330);
 gSPMatrix(D_800D0510++,arg1,G_MTX_MODELVIEW|G_MTX_LOAD|G_MTX_PUSH);
 Texture_LoadBlock((u8 *)D_8AE098EC);
 gSPDisplayList(D_800D0510++,D_8AE07368);
 gDPSetPrimColor(D_800D0510++,255,255,255,255,255,arg3);
 Texture_LoadBlock((u8 *)D_8AE098F0);
 gSPDisplayList(D_800D0510++,D_8AE07380);
 gSPPopMatrix(D_800D0510++,G_MTX_MODELVIEW);
 gSPDisplayList(D_800D0510++,D_8AE07398);
}

#ifndef FRAGMENT46_LOOKUP_ENTRY_DEFINED
#define FRAGMENT46_LOOKUP_ENTRY_DEFINED
#endif
extern Gfx *Gfx_AllocDisplayList(s32);
extern void MtxF_SetLookAt(f32 (*)[4], void *, void *, s16);
extern void MtxF_TransposeRotation(f32 (*)[4], f32 (*)[4]);
extern void func_8AE004C0(Fragment46LookupEntry *, Mtx *, Mtx *, u8);
extern s16 func_8AE0566C(s16);
void Fragment46_BuildLookupMatrices(void) {
    u8 *camera;
    f32 (*matrix)[4];
    f32 temporary[4][4];
    Mtx *output;
    Fragment46LookupEntry *entry;
    s32 index;
    s32 alpha;
    Mtx fixed;
    camera = (u8 *)D_8AE084BC + 96;
    output = D_8AE084DC = (Mtx *)Gfx_AllocDisplayList(D_8AE0A158 * sizeof(Mtx));
    matrix = (f32 (*)[4])(camera + 4);
    MtxF_SetLookAt(matrix, camera + 72, camera + 84, 0);
    MtxF_TransposeRotation(temporary, matrix);
    guMtxF2L(temporary, &fixed);
    entry = D_8AE08508;
    for (index = 0; index < D_8AE0A158; index++, entry++, output++) {
        if (entry->key <= 0) break;
        alpha = 160;
        if (func_8AE0566C(D_8AE084E0) == index) alpha = 230;
        if (entry->value != 0) func_8AE004C0(entry, output, &fixed, alpha);
    }
}

extern s32 UiScript_Load(s32);
extern void UiScript_LoadResources(u8 *, s32 *);

s32 func_8AE00C1C(s32 arg0) {
    s32 state;
    s32 archive;
    s32 entry;

    archive = UiScript_Load(arg0);
    UiScript_LoadResources((u8 *)archive, NULL);
    state = MainPool_AllocState(main_pool_get_available(), 0);
    entry = UiScript_Build(state, archive);
    MainPool_FinalizeAllocation(state);
    *(u16 *)(entry + 2) |= 1;
    *(u16 *)(entry + 2) |= 2;
    return entry;
}

void func_8AE00C94(u8 arg0, u8 arg1, u8 arg2) { volatile u8 *state; state = (volatile u8 *)D_80128C54; state += 8; state[0] = arg0; state[1] = arg1; state[2] = arg2; state[3] = 0; }

void func_8AE00CBC(f32 arg0) {
    D_80128C54[1] = arg0;
}

/* mkdraft:func_8AE00CC8 begin */
extern void *process_geo_layout(s32, void *);

s32 func_8AE00CC8(s32 arg0) {
    func_8AE00C94(0xFF, 0xFF, 0xFF);
    func_8AE00CBC(1.0f);
    D_8AE08490 = ((s32 (*)(s32, s32))D_8AE084B0)(0, 0);
    D_8AE08494 = ((s32 (*)(s32, s32))D_8AE084B4)(0, 0);
    D_8AE08498 = ((s32 (*)(s32, s32))D_8AE084B8)(0, 0);
    D_8AE084A4 = process_geo_layout(arg0, D_8AE07928);
    D_8AE084A8 = process_geo_layout(arg0, D_8AE079A4);
    D_8AE084AC = process_geo_layout(arg0, D_8AE07A20);
    D_8AE084C0 = *(void **)((u8 *)D_8AE084A4 + 0xC);
    D_8AE084C4 = *(void **)((u8 *)D_8AE084A8 + 0xC);
    D_8AE084C8 = *(void **)((u8 *)D_8AE084AC + 0xC);
    func_8AE01F74();
    *(Triple32 *)((u8 *)D_8AE084BC + 0xB4) = D_8AE098B8;
    *(Triple32 *)((u8 *)D_8AE084BC + 0xA8) = D_8AE098C8;
    D_8AE084BC->unk_34 = 100.0f;
    D_8AE084BC->unk_38 = 12800.0f;
}
/* mkdraft:func_8AE00CC8 end */

Fragment46LookupEntry *func_8AE00E54(s16 arg0) {
    Fragment46LookupEntry *entry;
    s32 i;

    entry = D_8AE08508;
    for (i = 0; i < 0x38; i++) {
        if (entry->key == -1) return NULL;
        if (arg0 == entry->key) return entry;
        entry++;
    }
    return NULL;
}

s32 func_8AE00F24(void) {
    s16 *entry;
    entry = (s16 *)D_8AE084E4;
loop:
    if (entry[0] == -1) goto done;
    if (D_8AE084E0 != entry[0]) goto next;
    if (D_8AE084E2 != entry[1]) goto next;
    return (s32)entry;
next:
    entry = (s16 *)((u8 *)entry + 0x28);
    goto loop;
done:
    return 0;
}

u8 *func_8AE00F84(u8 *arg0, u8 arg1) {
    do {
        if (arg0[1] == 0xFF) {
            return NULL;
        }
        if (arg0[1] == arg1) {
            return arg0;
        }
        arg0 += 5;
    } while (1);
}

/* mkdraft:func_8AE00FC4 begin */

s32 func_8AE00FC4(u8 *arg0, s32 arg1) {
    typedef struct { u8 b[5]; } Copy5;
    u8 *entry;
    s32 result = 0;

    if (arg1 == 0) return 0;
    // FAKE: empty block boundary separating the pre-loop initialization from
    // the record loop; it is what puts the cases' shared 1 in s1 and result in s2.
    if (0) { }
    do {
        entry = func_8AE00F84((u8 *)arg1, ((u8 *)&D_8AE0A15C)[1]);
        if (entry == NULL) return result;
        // entry[0] selects which 5-byte slot of arg0 the record fills: 1, 2, 4
        // and 8 are slots at 0x2, 0x7, 0xC and 0x11; 7 fills the first three.
        switch (entry[0]) {
        case 1:
            *(s16 *)arg0 = 1;
            *(Copy5 *)(arg0 + 2) = *(Copy5 *)entry;
            result = 1;
            break;
        case 2:
            *(s16 *)arg0 = 1;
            *(Copy5 *)(arg0 + 7) = *(Copy5 *)entry;
            result = 1;
            break;
        case 4:
            *(s16 *)arg0 = 1;
            *(Copy5 *)(arg0 + 0xC) = *(Copy5 *)entry;
            result = 1;
            break;
        case 8:
            *(s16 *)arg0 = 1;
            *(Copy5 *)(arg0 + 0x11) = *(Copy5 *)entry;
            result = 1;
            break;
        case 7:
            *(s16 *)arg0 = 1;
            *(Copy5 *)(arg0 + 2) = *(Copy5 *)entry;
            *(Copy5 *)(arg0 + 7) = *(Copy5 *)entry;
            *(Copy5 *)(arg0 + 0xC) = *(Copy5 *)entry;
            result = 1;
            break;
        default:
            *(s16 *)arg0 = 0;
            break;
        }
        arg1 = (s32)(entry + 5);
    } while (1);
}
/* mkdraft:func_8AE00FC4 end */

s32 func_8AE01164(void *arg0, u8 *arg1, s32 arg2) { typedef struct { u8 b[6]; } Copy6; if (arg1 == 0) return 0; for (;;) { if (arg1[4] == 0xFF) return 0; if (arg1[0] == arg2 && D_8AE0A15C == arg1[4]) { *(Copy6 *)arg0 = *(Copy6 *)arg1; return 1; } arg1 += 6; } }

s32 func_8AE011E0(void *arg0, u8 *arg1) {
    struct Bytes3 { u8 b[3]; };
    if (arg1 == NULL) return 0;
    for (;;) {
        if (arg1[1] == 0xFF) return 0;
        if (D_8AE0A15C == arg1[1]) {
            *(struct Bytes3 *)((u8 *)arg0 + 0x3D) = *(struct Bytes3 *)arg1;
            return 1;
        }
        arg1 += 3;
    }
}

s32 func_8AE01248(void *arg0, u8 *arg1) {
    struct Bytes3 { u8 b[3]; };
    if (arg1 == NULL) return 0;
    for (;;) {
        if (arg1[1] == 0xFF) return 0;
        if (D_8AE0A15C == arg1[1]) {
            *(struct Bytes3 *)((u8 *)arg0 + 0x3A) = *(struct Bytes3 *)arg1;
            return 1;
        }
        arg1 += 3;
    }
}

s32 func_8AE012B0(s32 arg0, u8 *arg1) {
    struct Copy4 { u8 b[4]; };
    s32 count;
    s32 found;
    found = 0;
    if (arg1 == 0) return 0;
    count = 0;
    for (;;) {
        if (arg1[1] == 0xFF) return found;
        if (arg1[1] == D_8AE0A15C) {
            *(struct Copy4 *)((u8 *)arg0 + 0x40 + count * 4) = *(struct Copy4 *)arg1;
            count++;
            found = 1;
            if (count == 3) return 1;
        }
        arg1 += 4;
    }
}

s32 func_8AE01334(void *arg0, u8 *arg1) { volatile s16 *key; struct Copy4 { u8 b[4]; }; key = &D_8AE0A15C; if (arg1 == 0) return 0; loop: if (*arg1 == 0xFF) return 0; if (*key == *arg1) { *(struct Copy4 *)((u8 *)arg0 + 0x4C) = *(struct Copy4 *)arg1; return 1; } arg1 += 4; goto loop; }

void func_8AE01394(void) {
    D_8AE09B5C = 0x1E;
    D_8AE09E60 = 0x1E;
    D_8AE09E64 = 0;
}

extern s32 func_8AE00FC4(u8 *, s32);
s32 Fragment46_CollectRecordData(u8 *arg0, s16 arg1, s16 arg2) {
    Fragment46Record *record;
    s32 count;
    count = 0;
    record = D_8AE084E4;
    for (;;) {
        if (record->unk0 == -1) break;
        if (record->unk0 == arg1 && ((s16 *)record)[1] == arg2) {
            count += func_8AE00FC4(arg0, record->unk4);
            count += func_8AE00FC4(arg0, record->unk8);
            if (D_8AE09E68 == 6) {
                count += func_8AE01164(arg0 + 22, (u8 *)record->unkC, 1);
                count += func_8AE01164(arg0 + 28, (u8 *)record->unkC, 2);
                count += func_8AE01164(arg0 + 34, (u8 *)record->unkC, 3);
                count += func_8AE01248(arg0, (u8 *)record->unk14);
            } else {
                count += func_8AE01164(arg0 + 40, (u8 *)record->unk10, 1);
                count += func_8AE01164(arg0 + 46, (u8 *)record->unk10, 2);
                count += func_8AE01164(arg0 + 52, (u8 *)record->unk10, 3);
                count += func_8AE011E0(arg0, (u8 *)record->unk18);
            }
            count += func_8AE012B0((s32)arg0, (u8 *)record->unk1C);
            count += func_8AE01334(arg0, (u8 *)record->unk20);
        }
        record++;
    }
    return count;
}

void *func_8AE01564(s16 arg0, s16 arg1) {
    typedef struct { s16 x; s16 y; u8 pad4[0x24]; } Entry;
    Entry *entry;
    entry = (Entry *)D_8AE084E4;
    for (;;) {
        if (entry->x != -1) {
            if (entry->x == arg0 && entry->y == arg1) return entry;
        } else {
            return 0;
        }
        entry++;
    }
}

extern s32 Fragment46_CollectRecordData(u8 *, s16, s16); extern void _bzero(void *, s32);
s32 func_8AE015C4(s16 arg0, s16 arg1) { s32 pad; u8 sp1C[0x50]; _bzero(sp1C, 0x50); return Fragment46_CollectRecordData(sp1C, arg0, arg1); }

extern s16 D_8AE09B56, D_8AE09B58;
extern s16 D_8AE08888[], D_8AE0889C;
extern s32 func_8AE015C4(s16, s16);
extern void * func_8AE01564(s16 arg0, s16 arg1);
void Fragment46_FindNeighborVariants(s16 arg0, s16 arg1) {
    s32 candidate;
    s32 next;
    s32 count;
    s32 i;
    D_8AE09B56 = -1;
    D_8AE09B58 = -1;
    count = 0;
    for (i = 1, candidate = arg1 - 1; i < 10; i++, candidate--) {
        if (candidate >= 0) {
        count += func_8AE015C4(arg0, candidate);
        if (count > 0) {
            D_8AE09B58 = candidate;
            break;
        }
        } else break;
    }
    count = 0;
    for (i = 1, next = arg1 + 1; i != 10; i++, next++) {
        if (next > 10) break;
        if (func_8AE01564(arg0, next) != NULL) {
            count += func_8AE015C4(arg0, next);
            if (count > 0) {
                D_8AE09B56 = next;
                break;
            }
        }
    }
}

extern void Fragment46_FindNeighborVariants(s16, s16);
extern void _bzero(void *, s32);
s32 Fragment46_RefreshSavedSelection(void) {
    u8 *info;
    struct { s16 variant; s16 selection; s32 count; } saved;
    saved.selection = D_8AE084E0;
    saved.variant = D_8AE084E2;
    info = &D_8AE09850;
    _bzero(info, 80);
    saved.count = Fragment46_CollectRecordData(info, saved.selection, saved.variant);
    func_8AE01394();
    Fragment46_FindNeighborVariants(saved.selection, saved.variant);
    return saved.count;
}

/* mkdraft:func_8AE017A4 begin */
extern s16 D_8AE08888[], D_8AE0889C;
extern s32 func_8AE015C4(s16, s16);
extern void * func_8AE01564(s16 arg0, s16 arg1);

// Fills the ten per-variant count entries at D_8AE08888 (the table ends at
// D_8AE0889C) for selection arg0 and returns the variant with a positive count
// whose record appears earliest in the record list, or -1 when none does.
// func_8AE01564 returns NULL past the end of the record list; that variant and
// every later one stay -1.

s16 func_8AE017A4(s16 arg0) {
    s16 best_index;
    s32 i;
    void *record;
    void *best_record;

    for (i = 0; i < 10; i++) {
        D_8AE08888[i] = -1;
    }

    best_index = -1;
    best_record = (void *)-1;
    for (i = 0; i < 10; i++) {
        record = func_8AE01564(arg0, i);
        if (record == NULL) {
            D_8AE08888[i] = -1;
            break;
        }
        D_8AE08888[i] = func_8AE015C4(arg0, i);
        if (D_8AE08888[i] > 0 && (u32)record < (u32)best_record) {
            best_record = record;
            best_index = i;
        }
    }
    return best_index;
}
/* mkdraft:func_8AE017A4 end */

void func_8AE018C4(s16 arg0, s32 arg1) {
    s16 changed;
    Fragment46LookupEntry *entry;
    if (arg1 != 0) {
        for (changed = 0; ; changed = 0) {
            arg1 = (s32)func_8AE00F84((u8 *)arg1, ((u8 *)&D_8AE0A15C)[1]);
            if (arg1 == 0) break;
            entry = func_8AE00E54(arg0);
            if (entry != NULL) {
                if (entry->value == 0) changed = 1;
                entry->value |= ((u8 *)arg1)[0];
            }
            arg1 += 5;
            if (changed == 1) D_8AE08504++;
        }
    }
}

void func_8AE019A0(s16 arg0, s32 arg1) {
    s16 changed;
    Fragment46LookupEntry *entry;

    if (arg1 != 0) {
        for (changed = 0;; changed = 0) {
            arg1 = (s32)func_8AE00F84((u8 *)arg1, ((u8 *)&D_8AE0A15C)[1]);
            if (arg1 == 0) {
                break;
            }
            entry = func_8AE00E54(arg0);
            if (entry != 0) {
                if (entry->value == 0) {
                    changed = 1;
                }
                // FAKE: the & 0xFF (on a byte) and the ^ 0 are no-ops; without the & 0xFF diff score 65, without the ^ 0 diff score 225
                entry->value |= ((*(u8 *)arg1 & 0xFF) | 0xC000 | 0x10000) ^ 0;
            }
            arg1 += 5;
            if (changed == 1) {
                D_8AE08504++;
            }
        }
    }
}

void func_8AE01A90(s16 arg0, s32 arg1) {
    s16 changed;
    u32 *entry;

    if (arg1 != 0) {
        for (changed = 0; ; changed = 0) {
            if (((u8 *)arg1)[0] == 0xFF) {
                break;
            }
            if (D_8AE0A15C == ((u8 *)arg1)[4]) {
                entry = (u32 *)func_8AE00E54(arg0);
                if (entry != 0) {
                    if (entry[1] == 0) {
                        changed = 1;
                    }
                    entry[1] |= (((u8 *)arg1)[3] << 8) | 0x10;
                }
            }
            arg1 += 6;
            if (changed == 1) {
                D_8AE08504++;
            }
        }
    }
}

void func_8AE01B88(s16 arg0, s32 arg1) {
    s16 changed;
    Fragment46LookupEntry *entry;

    if (arg1 != 0) {
        for (changed = 0; ; changed = 0) {
            if (((u8 *)arg1)[1] == 0xFF) {
                break;
            }
            if (D_8AE0A15C == ((u8 *)arg1)[1]) {
                entry = func_8AE00E54(arg0);
                if (entry != NULL) {
                    if (((((u8 *)arg1)[0] == 1) && (D_8AE09E68 == 1)) ||
                        ((((u8 *)arg1)[0] == 0) && (D_8AE09E68 == 0)) ||
                        ((((u8 *)arg1)[0] == 2) && (D_8AE09E68 == 6))) {
                        if (entry->value == 0) {
                            changed = 1;
                        }
                        entry->value |= 0x27;
                    }
                }
            }
            arg1 += 3;
            if (changed == 1) {
                D_8AE08504++;
            }
        }
    }
}

void func_8AE01CCC(s16 arg0, s32 arg1)
{
    s16 changed;
    Fragment46LookupEntry *entry;
    if (arg1 != 0)
    {
        for (changed = 0;; changed = 0)
        {
            if (((u8 *) arg1)[1] == 0xFF)
            {
                break;
            }
            if (D_8AE0A15C == ((u8 *) arg1)[1])
            {
                entry = func_8AE00E54(arg0);
                if (entry != 0)
                {
                    if (entry->value == 0)
                    {
                        changed = 1;
                    }
                    entry->value |= ((((u8 *) arg1)[0] << 11) | 0x40) ^ 0;
                }
            }
            arg1 += 4;
            if (changed == 1)
            {
                D_8AE08504++;
            }
        }
    }
}

void func_8AE01DC0(s16 arg0, s32 arg1) {
    s16 changed;
    Fragment46LookupEntry *entry;
    if (arg1 != 0) {
        for (changed = 0; ; changed = 0) {
            if (((u8 *)arg1)[0] == 0xFF) {
                break;
            }
            if (D_8AE0A15C == ((u8 *)arg1)[0]) {
                entry = func_8AE00E54(arg0);
                if (entry != NULL) {
                    if (entry->value == 0) {
                        changed = 1;
                    }
                    entry->value |= 0x87;
                }
            }
            arg1 += 4;
            if (changed == 1) {
                D_8AE08504++;
            }
        }
    }
}

extern void func_8AE018C4(s16, s32);
extern void func_8AE019A0(s16, s32);
extern void func_8AE01A90(s16, s32);
extern void func_8AE01B88(s16, s32);
extern void func_8AE01CCC(s16, s32);
extern void func_8AE01DC0(s16, s32);
void func_8AE01EA4(void) {
    Record28 *record = D_8AE084E4;

    for (;;) {
        if (record->unk0 == -1) {
            break;
        }
        func_8AE018C4(record->unk0, record->unk4);
        func_8AE019A0(record->unk0, record->unk8);
        if (D_8AE09E68 == 6) {
            func_8AE01A90(record->unk0, record->unkC);
            func_8AE01B88(record->unk0, record->unk14);
        } else {
            func_8AE01A90(record->unk0, record->unk10);
            func_8AE01B88(record->unk0, record->unk18);
        }
        func_8AE01CCC(record->unk0, record->unk1C);
        func_8AE01DC0(record->unk0, record->unk20);
        record++;
    }
}

extern u8 D_8AE07AE0[], D_8AE07DC0[], D_8AE080D0[];
extern void _bcopy(const void *, void *, s32);
void func_8AE01F74(void) {
    D_8AE08504 = 0;
    func_8AE000C8();
    _bcopy(D_8AE07AE0, D_8AE08508, 0x380);
    func_8AE01EA4();
    D_8AE09E6C = D_8AE08504;
    D_8AE08504 = 0;
    func_8AE00040();
    _bcopy(D_8AE07DC0, D_8AE08508, 0x380);
    func_8AE01EA4();
    D_8AE09E6E = D_8AE08504;
    D_8AE08504 = 0;
    func_8AE0014C();
    _bcopy(D_8AE080D0, D_8AE08508, 0x380);
    func_8AE01EA4();
    D_8AE09E70 = D_8AE08504;
    D_8AE09E6A = 0;
    switch (D_8AE09E68) {
    case 0:
    case 1:
    case 6:
        if (D_8AE09E6C + D_8AE09E6E == 0) {
            D_8AE09E6A = 1;
            func_8AE000C8();
        } else if (D_8AE09E6C > 0) {
            func_8AE000C8();
        } else {
            func_8AE00040();
        }
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        if (D_8AE09E70 == 0) {
            D_8AE09E6A = 1;
        }
        func_8AE0014C();
        break;
    default:
        D_8AE09E6A = 1;
        func_8AE0014C();
        break;
    }
}

extern u8 D_8AE07AE0[], D_8AE07DC0[], D_8AE080D0[];
extern void _bcopy(const void *, void *, s32);
extern s32 D_8AE09B14, D_8AE09B18, D_8AE09B20, D_8AE09B24;
void Fragment46_InitializeSelection(void) {
    Fragment46LookupEntry *entry;
    s16 position[3];
    func_8AE00230(0);
    D_8AE08504 = 0;
    switch (D_8AE098B0) {
    case 0:
        _bcopy(D_8AE07AE0, D_8AE08508, 896);
        func_8AE01EA4();
        break;
    case 1:
        _bcopy(D_8AE07DC0, D_8AE08508, 896);
        func_8AE01EA4();
        break;
    case 2:
        _bcopy(D_8AE080D0, D_8AE08508, 896);
        func_8AE01EA4();
        break;
    }
    if (D_8AE08504 > 0) {
        entry = func_8AE05B24();
        func_8AE0575C((u8 *)entry + 8);
    } else {
        position[0] = ((f32 *)&D_8AE098B8)[0];
        position[1] = ((f32 *)&D_8AE098B8)[1];
        position[2] = ((f32 *)&D_8AE098B8)[2];
        func_8AE0575C(position);
        *(Triple32 *)((u8 *)D_8AE084BC + 180) = D_8AE098B8;
        *(Triple32 *)((u8 *)D_8AE084BC + 168) = D_8AE098C8;
    }
    D_8AE084EC = 0;
    D_8AE084F0 = 1.0f;
    switch (D_8AE098B0) {
    case 0:
        ((u16 *)D_8AE09B20)[1] &= ~2;
        ((u16 *)D_8AE09B24)[1] |= 2;
        break;
    case 1:
        ((u16 *)D_8AE09B24)[1] &= ~2;
        ((u16 *)D_8AE09B20)[1] |= 2;
        break;
    case 2:
        ((u16 *)D_8AE09B24)[1] &= ~2;
        ((u16 *)D_8AE09B20)[1] &= ~2;
        break;
    }
    if (D_8AE08504 == 0) {
        ((u16 *)D_8AE09B18)[1] &= ~1;
        ((u16 *)D_8AE09B14)[1] &= ~1;
    } else {
        ((u16 *)D_8AE09B18)[1] |= 1;
        ((u16 *)D_8AE09B14)[1] |= 1;
    }
    Fragment46_UpdateSelectionVisibility();
}

/* mkdraft:func_8AE02398 begin */
extern s16 D_8AE0889C;

s32 func_8AE02398(s32 arg0, void *arg1) {
    s16 *p = &D_8AE088A0;
    s16 *q = &D_8AE098A0;
    s16 t0;
    s16 t1v;
    s16 va;

    UiTree_GetDrawOrigin(&D_8AE09B38);
    switch (arg0) {
    case 0:
        t0 = *(s16 *)((u8 *)arg1 + 0xA);
        t1v = *(s16 *)((u8 *)arg1 + 8);
        D_8AE09848 = t1v;
        *p = t0;
        va = t0 - 0x32;
        t0 = *(s16 *)((u8 *)arg1 + 0xA); // FAKE: dead reload; keeps arg1 in $a1.
        D_8AE0889C = t1v;
        if (va) {} // FAKE: empty use of va keeps the case-1 value in $a0.
        *q = va;
        break;
    case 1:
        va = *q;
        if (*p < va) {
            va = *p;
        }
        if (va < *p) {
            if (1) { // FAKE: same block as func_8AE026C8; puts va in $a0.
                va += 8;
            }
        }
        *q = va;
        break;
    }
    va = D_8AE098A0;
    *(s16 *)((u8 *)arg1 + 0xA) = va;
    return 0;
}
/* mkdraft:func_8AE02398 end */

/* mkdraft:func_8AE02470 begin */

s32 func_8AE02470(s32 arg0, void *arg1) {
    s16 *q = &D_8AE098E4;
    s16 t0;
    s16 t1v;
    s16 va;

    UiTree_GetDrawOrigin(&D_8AE09B38);
    switch (arg0) {
    case 0:
        t0 = *(s16 *)((u8 *)arg1 + 8);
        t1v = *(s16 *)((u8 *)arg1 + 0xA);
        D_8AE098DC = t0;
        va = t1v + 0x32;
        D_8AE09B52 = 0x118 - t0;
        D_8AE098C4 = t0;
        D_8AE098D4 = t1v;
        if (va) {} // FAKE: empty use of va keeps it in $a0.
        *q = va;
        break;
    case 1:
        t1v = D_8AE098D4; va = *q; // FAKE: one line; as1 then loads *q first.
        if (t1v < va) {
            va -= 8;
        }
        if (va < t1v) {
            va = t1v;
        }
        *(u8 *)((u8 *)arg1 + 0x28) = 1;
        *(s32 *)((u8 *)arg1 + 0x2C) = 0xC80000FF;
        *q = va;
        break;
    }
    va = D_8AE098E4;
    *(s16 *)((u8 *)arg1 + 0xA) = va;
    return 0;
}
/* mkdraft:func_8AE02470 end */

s32 func_8AE02568(s32 arg0, void *arg1) {
    s16 cur;
    s16 target;
    s16 v;

    UiTree_GetDrawOrigin(&D_8AE09B38);
    switch (arg0) {
    case 0:
        v = *(s16 *)((u8 *)arg1 + 0xA);
        target = 0xFA - D_8AE09B04;
        D_8AE0990C = v;
        cur = target;
        if (cur) { } // FAKE: empty use of cur before cur += 0x32; assigns v to $a0 and cur to $v1.
        cur += 0x32;
        D_8AE098F4 = target;
        D_8AE09904 = cur;
        D_8AE098FC = v;
        break;
    case 1:
        cur = D_8AE09904;
        target = 0xFA - D_8AE09B04;
        if (target < cur) {
            cur -= 8;
            D_8AE098F4 = target;
            if (cur < target) {
                cur = target; ((s16 *)&D_8AE098E4)[8] = target; // FAKE: one line keeps sh before sra.
            }
        } else {
            D_8AE098F4 = target;
            if (cur < target) {
                cur += 8;
                ((s16 *)&D_8AE098E8)[6] = target;
                if (target < cur) {
                    cur = target; ((s16 *)&D_8AE098F0)[2] = target; // FAKE: as above.
                }
            }
        }
        *(u8 *)((u8 *)arg1 + 0x28) = 1;
        *(s32 *)((u8 *)arg1 + 0x2C) = 0xC80000FF;
        ((s16 *)&D_8AE098EC)[12] = cur;
        break;
    }
    cur = D_8AE09904;
    *(s16 *)((u8 *)arg1 + 8) = cur;
    return 0;
}

/* mkdraft:func_8AE026C8 begin */

s32 func_8AE026C8(s32 arg0, void *arg1) {
    short *p = &D_8AE0991C;
    short *q = &D_8AE0992C;
    short t0;
    short t1v;
    short va;
    UiTree_GetDrawOrigin(&D_8AE09B38);
    switch (arg0) {
    case 0:
        t0 = *(s16 *)((u8 *)arg1 + 8);
        t1v = *(s16 *)((u8 *)arg1 + 0xA);
        D_8AE09934 = t1v;
        *p = t0;
        va = t0 - 0x32;
        t0 = *(s16 *)((u8 *)arg1 + 8); // FAKE: dead reload of arg1+8; diff score 95 without it.
        D_8AE09924 = t1v;
        if (va) {} // FAKE: empty use of va keeps uopt from folding the subtraction into *q; diff score 145 without it.
        *q = va;
        break;
    case 1:
        va = *q;
        if (va < *p) {
            if (1) { // FAKE: the block keeps case-0 t1v/t0 in v1/v0; diff score 145 without it.
                va += 8;
            }
        }
        if (*p < va) {
            va = *p;
        }
        *(u8 *)((u8 *)arg1 + 0x28) = 1;
        *(s32 *)((u8 *)arg1 + 0x2C) = 0xC8C8FFFF;
        *q = va;
        break;
    }
    va = D_8AE0992C;
    *(s16 *)((u8 *)arg1 + 8) = va;
    return 0;
}
/* mkdraft:func_8AE026C8 end */

void func_8AE027B0(s32 arg0, void *arg1, u16 *arg2, void *arg3, s32 arg4) {
    switch (arg0) {
    case 0:
        *arg2 = 0;
        *(s16 *)arg3 = *(s16 *)((u8 *)arg1 + 8);
        return;
    case 1:
        *(s16 *)((u8 *)arg1 + 8) = (s16)((f32)*(s16 *)arg3 + D_80088E50[*arg2 >> 4] * 5.0f * (f32)arg4);
        *(u8 *)((u8 *)arg1 + 0x28) = 1;
        if (*arg2 < 0x8000) *(s32 *)((u8 *)arg1 + 0x2C) = 0x6ED7D7FF;
        else *(s32 *)((u8 *)arg1 + 0x2C) = 0x96FFFFFF;
        return;
    }
}

extern void func_8AE027B0(s32, void *, u16 *, void *, s32);
s32 func_8AE02868(s32 arg0, void *arg1) {
    u16 *p = &D_8AE0994C;
    func_8AE027B0(arg0, arg1, p, D_8AE099B4, 1);
    *p = *p + 0x800;
    return 0;
}

extern void func_8AE027B0(s32, void *, u16 *, void *, s32);
s32 func_8AE028B0(s32 arg0, void *arg1) {
    u16 *p = &D_8AE09AC0;
    func_8AE027B0(arg0, arg1, p, D_8AE09AC8, -1);
    *p = *p + 0x800;
    return 0;
}

extern State028F8 D_8AE07ACC;
s32 func_8AE028F8(s32 arg0, Fragment46Owner028F8 *arg1) {
    Fragment46Owner028F8 *temp_v0;
    temp_v0 = arg1->unk20;
    switch (arg0) {
    case 0:
        D_8AE07ACC.unk0 = 1;
        D_8AE07ACC.unk4 = D_8AE07A9C;
        temp_v0->unk2C = 0xC8C8FAC8;
        temp_v0->unk28 = 1;
        break;
    case 1:
        switch (D_8AE084F4) {
        case 1:
            D_8AE07ACC.unk0 = 0;
            D_8AE07ACC.unk4 = D_8AE07AB4;
            break;
        case 2:
            D_8AE07ACC.unk0 = 0;
            D_8AE07ACC.unk4 = D_8AE07A9C;
            break;
        default:
            D_8AE07ACC.unk0 = 1;
            break;
        }
        break;
    }
    if (D_8AE084F6 > 0) {
        D_8AE084F6 -= 1;
    }
    if (D_8AE084F6 == 0) {
        D_8AE084F4 = 0;
    }
    return 0;
}

/* mkdraft:func_8AE029D0 begin */
extern s32 BinArchive_Open(void *, void *, s32, s32);
extern void UiNode_SetCallback(s32, s32 (*)(s32, void *), s32);
extern void func_8AC027D0(s32, s32, void *, s32);
extern s32 func_8AC06D8C(s32, s32);
extern s32 func_8AE00C1C(s32);
extern s32 func_8AE00CC8(s32);
extern void Fragment46_InitializeSelection();
extern s32 func_8AE02398(s32, void *);
extern s32 func_8AE02470(s32, void *);
extern s32 func_8AE02568(s32, void *);
extern s32 func_8AE026C8(s32, void *);
extern s32 D_8AE09B14;
extern s32 D_8AE09B18;
extern s32 D_8AE09B20;
extern s32 D_8AE09B24;
extern s32 D_8AE09B28;
extern s32 D_8AE09B2C;
extern s32 D_8AE09B30;

void func_8AE029D0(void) {
    s32 sp1C;
    s32 sp18;
    s32 temp_v0;
    s32 temp_v0_2;

    ModelRenderer_InitDisplayRoots();
    temp_v0 = BinArchive_Open(D_4494C0, D_47B920, 1, 1);
    sp18 = temp_v0;
    D_8AE084B0 = BinArchive_GetFile(temp_v0, 0);
    D_8AE084B4 = BinArchive_GetFile(sp18, 1);
    D_8AE084B8 = BinArchive_GetFile(sp18, 2);
    temp_v0_2 = MainPool_AllocState(main_pool_get_available(), 0);
    sp1C = temp_v0_2;
    func_8AE00CC8(temp_v0_2);
    MainPool_FinalizeAllocation(sp1C);
    func_8AE00230(1);
    sUiRoot = func_8AE00C1C(0x19);
    D_8AE09B10 = func_8AC06D8C(sUiRoot, 0x7469746C);
    D_8AE09B14 = func_8AC06D8C(sUiRoot, 0x636D6170);
    D_8AE09B18 = func_8AC06D8C(sUiRoot, 0x6D656361);
    D_8AE09B1C = func_8AC06D8C(sUiRoot, 0x6A5F6B5F);
    D_8AE09B20 = func_8AC06D8C(sUiRoot, 0x6C5F5F5F);
    D_8AE09B24 = func_8AC06D8C(sUiRoot, 0x725F5F5F);
    D_8AE09B28 = func_8AC06D8C(sUiRoot, 0x6173615F);
    D_8AE09B2C = func_8AC06D8C(sUiRoot, 0x68697275);
    D_8AE09B30 = func_8AC06D8C(sUiRoot, 0x62616E5F);
    D_8AE09B34 = func_8AC06D8C(sUiRoot, 0x6469616C);
    UiNode_SetCallback(D_8AE09B10, func_8AE02398, 0);
    UiNode_SetCallback(D_8AE09B14, func_8AE026C8, 0);
    UiNode_SetCallback(D_8AE09B18, func_8AE02470, 0);
    UiNode_SetCallback(D_8AE09B1C, func_8AE02568, 0);
    UiNode_SetCallback(D_8AE09B20, func_8AE02868, 0);
    UiNode_SetCallback(D_8AE09B24, func_8AE028B0, 0);
    func_8AC027D0(sUiRoot, 0x745F6C5F, &D_8AE09E78, 0xC8C8FAC8);
    func_8AC027D0(sUiRoot, 0x745F725F, &D_8AE09EA8, 0xC8C8FAC8);
    func_8AC027D0(sUiRoot, 0x6A6B5F6C, &D_8AE09ED8, 0xC8C8FAC8);
    func_8AC027D0(sUiRoot, 0x6A6B5F72, &D_8AE09F08, 0xC8C8FAC8);
    func_8AC027D0(sUiRoot, 0x6D5F6C5F, &D_8AE09F38, 0xC8C8FAC8);
    func_8AC027D0(sUiRoot, 0x6D5F725F, &D_8AE09F68, 0xC8C8FAC8);
    func_8AC027D0(sUiRoot, 0x62617365, &D_8AE09F98, 0xC8C8FAC8);
    func_8AC027D0(sUiRoot, 0x635F725F, &D_8AE09FC8, 0xC8C8FAC8);
    func_8AC027D0(sUiRoot, 0x77696E31, &D_8AE09FF8, 0xC8C8FAC8);
    func_8AC027D0(sUiRoot, 0x77696E32, &D_8AE0A028, 0xC8C8FAC8);
    func_8AC027D0(sUiRoot, 0x73616E6B, &D_8AE0A058, 0xFFFF00FF);
    func_8AC027D0(sUiRoot, 0x6D617275, &D_8AE0A088, 0xFFFF00FF);
    UiNode_SetCallback(D_8AE09B34, (s32 (*)(s32, void *))func_8AE028F8, D_8AE09B34);
    UiImageNode_SetAnimationCursor((void *)D_8AE09B34, &D_8AE09AD8);
    UiImageNode_PlayAnimation((void *)D_8AE09B34, (s32)&D_8AE07ACC);
    func_8AE00380();
    D_8AE0A158 = 0x38;
    D_8AE084EC = 0;
    D_8AE084F0 = 1.0f;
    func_8AE003F8();
    D_8AE084E0 = 0;
    D_8AE084E2 = 0;
    Fragment46_InitializeSelection();
    Fragment46_UpdateSelectionVisibility();
    sSelectedRecord = func_8AE00F24();
    D_8AE084FC = 0x14;
    D_8AE084FE = 0x60;
    D_8AE08500 = 0x10E;
    D_8AE08502 = 0x1E;
    func_8004C54C(0x19, Species_GetName(D_8AE0A15C));
    Text_FormatString(D_8AE099B8, 0x100, 0x2B, 4);
    sprintf(D_8AE09950, D_8AE099B8);
    D_8AE09B40 = Font_MeasureTextExtent(1, 0, (s32)D_8AE09950);
    D_8AE09AFC = Text_GetString(0x2B, 2);
    D_8AE09B00 = Text_GetString(0x2B, 3);
    D_8AE09B08 = Text_GetString(0x2B, 7);
    D_8AE09B0C = Font_MeasureTextExtent(1, 0, D_8AE09B08);
    D_8AE09B44 = Text_GetString(0x2B, 5);
    D_8AE09B48 = Font_MeasureTextExtent(1, 0, D_8AE09B44);
    D_8AE09AB8 = Text_GetString(0x2B, 9);
    D_8AE09ABC = (char *)Text_GetString(0x2B, 0x11);
    D_8AE09AC4 = (char *)Text_GetString(0x2B, 0x12);
    D_8AE09ACC = (char *)Text_GetString(0x2B, 0x13);
    D_8AE09AD0 = Text_GetString(0x2B, 0x14);
    D_8AE09AE4 = Text_GetString(0x2B, 0xE);
    D_8AE09AE8 = Text_GetString(0x2B, 0xF);
    D_8AE09AEC = Text_GetString(0x2B, 0x10);
    D_8AE09AF0 = (char *)Text_GetString(0x2B, 0xB);
    D_8AE09AF4 = (char *)Text_GetString(0x2B, 0xC);
    D_8AE09AF8 = (char *)Text_GetString(0x2B, 0xD);
    Font_ClearItemGroups(&D_8AE0A0B8, 9);
    Font_SetItemGroups((s32)&D_8AE0A0B8, 9);
    if ((D_8AE09E68 == 1) || (D_8AE09E68 == 0) || (D_8AE09E68 == 6)) {
        Font_SetItemGroupAsset(0, ResourceManager_GetTexture(0x135, 0), 0, 0);
        Font_SetItemGroupAsset(1, ResourceManager_GetTexture(0x134, 0), 0, 0);
        Font_SetItemGroupAsset(2, ResourceManager_GetTexture(0xE6, 1), 0, 0);
    } else {
        Font_SetItemGroupAsset(0, 0, 0, 0);
        Font_SetItemGroupAsset(1, 0, 0, 0);
        Font_SetItemGroupAsset(2, 0, 0, 0);
    }
    Font_SetItemGroupAsset(3, ResourceManager_GetTexture(0xE6, 0), 0, 0);
    Font_SetItemGroupAsset(4, ResourceManager_GetTexture(0x2D, 5), 0, 0);
    Font_SetItemGroupAsset(5, ResourceManager_GetTexture(0x2D, 1), 0, 0);
    Font_SetItemGroupAsset(6, ResourceManager_GetTexture(0x2D, 2), 0, 0);
    Font_SetItemGroupAsset(7, ResourceManager_GetTexture(0x2D, 3), 0, 0);
    Font_SetItemGroupAsset(8, ResourceManager_GetTexture(0x2D, 4), 0, 0);
}
/* mkdraft:func_8AE029D0 end */

s32 func_8AE03214(s16 arg0) {
    s32 value;
    if (arg0 < 2) {
        value = 0x15;
    } else if (arg0 < 6) {
        value = 0x16;
    } else if (arg0 < 0xB) {
        value = 0x17;
    } else if (arg0 < 0x15) {
        value = 0x18;
    } else if (arg0 < 0x29) {
        value = 0x19;
    } else if (arg0 < 0x51) {
        value = 0x1A;
    } else if (arg0 < 0x64) {
        value = 0x1B;
    } else {
        value = 0x1C;
    }
    return Text_GetString(0x2B, value);
}

extern void _bzero(void *, s32);
s32 func_8AE032C8(arg0, arg1)
int arg0;
s32 arg1;
{
    char *result;
    result = ((arg1 % 3) << 8) + D_8AE09B60;
    _bzero(result, 0x100);
    sprintf(result, "%d", arg0);
    return (s32) result;
}

extern void _bzero(void *, s32);
extern s32 func_8AE032C8();
void Fragment46_DrawVariantDetails(s32 arg0, s32 arg1, u8 *arg2, s32 arg3) {
    s32 text_width;
    s32 width;
    char value[256];
    char label[256];
    s8 upper;
    _bzero(value, 256);
    _bzero(label, 256);
    if (D_8AE098B0 != 2) {
        switch (arg3) {
        case 1: sprintf(label, D_8AE09ABC); break;
        case 2: sprintf(label, D_8AE09AC4); break;
        case 4: sprintf(label, D_8AE09ACC); break;
        }
    }
    if (arg3 == 8) {
        sprintf(label, (const char *)D_8AE09AD0);
        switch (D_8AE09E68) {
        case 0: case 1: case 6:
            upper = arg2[3] + 4;
            break;
        default:
            upper = arg2[3];
            break;
        }
    } else upper = arg2[3];
    if (D_8AE09E64 >= 4) Font_Printf(arg0, arg1, label);
    text_width = Font_MeasureTextExtent(0, 0, (s32)label);
    width = text_width + 10;
    if (D_8AE09B5C < width) D_8AE09B5C = width;
    if (upper == arg2[2]) {
        func_8004C54C(51, func_8AE032C8(arg2[2], 0));
        Text_FormatString(value, 256, 43, 9);
    } else {
        func_8004C54C(52, func_8AE032C8(arg2[2], 0));
        func_8004C54C(53, func_8AE032C8(upper, 1));
        Text_FormatString(value, 256, 43, 10);
    }
    if (D_8AE09E64 >= 4) Font_Printf(arg0 + D_8AE09B5C, arg1, value);
    text_width = Font_MeasureTextExtent(0, 0, (s32)value);
    width = text_width + 10;
    if (D_8AE09E60 < width) D_8AE09E60 = width;
    if (D_8AE09E64 >= 4) Font_Printf(arg0 + D_8AE09B5C + D_8AE09E60, arg1, (const char *)func_8AE03214(arg2[4]));
}

extern s32 func_8AE032C8();
extern void _bzero(void *, s32);
void func_8AE035BC(s32 arg0, s32 arg1, u8 *arg2) {
    char sp120[0x100];
    char sp20[0x100];
    s32 temp;
    s32 selector;
    _bzero((sp120 - 8), 0x100);
    _bzero((sp20 - 8), 0x100);
    selector = arg2[0];
    switch (selector) {
    case 1:
        sprintf((sp20 - 8), D_8AE09AF0);
        break;
    case 2:
        sprintf((sp20 - 8), D_8AE09AF4);
        break;
    case 3:
        sprintf((sp20 - 8), D_8AE09AF8);
        break;
    }
    if (D_8AE098B0 != 2) {
        if (arg2[3] & 1) {
            if ((s8)sp20[-8] == 0) {
                sprintf((sp20 - 8), D_8AE09ABC);
            } else {
                sprintf((sp20 - 8), "%s%s", (sp20 - 8), D_8AE09ABC);
            }
        }
        if (arg2[3] & 2) {
            if ((s8)sp20[-8] == 0) {
                sprintf((sp20 - 8), D_8AE09AC4);
            } else {
                sprintf((sp20 - 8), "%s%s", (sp20 - 8), D_8AE09AC4);
            }
        }
        if (arg2[3] & 4) {
            if ((s8)sp20[-8] == 0) {
                sprintf((sp20 - 8), D_8AE09ACC);
            } else {
                sprintf((sp20 - 8), "%s%s", (sp20 - 8), D_8AE09ACC);
            }
        }
    }
    if (D_8AE09E64 >= 4) {
        Font_Printf(arg0, arg1, (sp20 - 8));
    }
    temp = Font_MeasureTextExtent(0, 0, (s32)(sp20 - 8)) + 0xA;
    if (D_8AE09B5C < temp) {
        D_8AE09B5C = temp;
    }
    if (arg2[2] == arg2[1]) {
        func_8004C54C(0x33, func_8AE032C8(arg2[1], 0));
        Text_FormatString((sp120 - 8), 0x100, 0x2B, 9);
    } else {
        func_8004C54C(0x34, func_8AE032C8(arg2[1], 0));
        func_8004C54C(0x35, func_8AE032C8(arg2[2], 1));
        Text_FormatString((sp120 - 8), 0x100, 0x2B, 10);
    }
    if (D_8AE09E64 >= 4) {
        Font_Printf(arg0 + D_8AE09B5C, arg1, (sp120 - 8));
    }
    temp = Font_MeasureTextExtent(0, 0, (s32)(sp120 - 8)) + 0xA;
    if (D_8AE09E60 < temp) {
        D_8AE09E60 = temp;
    }
    if (D_8AE09E64 >= 4) {
        Font_Printf(arg0 + D_8AE09B5C + D_8AE09E60, arg1, func_8AE03214(arg2[5]));
    }
}

extern void _bzero(void *, s32);
extern s32 func_8AE032C8();
void func_8AE038DC(s32 arg0, s32 arg1, void *arg2) {
    u8 sp28[0x100];
    _bzero(sp28, 0x100);
    func_8004C54C(0x33, func_8AE032C8(*(u8 *)((u8 *)arg2 + 2), 0));
    Text_FormatString(sp28, 0x100, 0x2B, 9);
    if (D_8AE09E64 >= 4) {
        Font_Printf(arg0, arg1, "%s %s", D_8AE09AE4, sp28);
    }
}

extern void _bzero(void *, s32);
extern s32 func_8AE032C8();
void Fragment46_DrawCategoryDetails(s32 arg0, s32 arg1, u8 *arg2) {
    s32 text_width;
    s32 width;
    char value[256];
    char label[256];
    _bzero(value, 256);
    _bzero(label, 256);
    sprintf(label, (const char *)D_8AE09AE8);
    if (arg2[0] != 7) {
        if (arg2[0] & 1) {
            if ((s8)label[0] == 0) sprintf(label, D_8AE09ABC);
            else sprintf(label, "%s%s", label, D_8AE09ABC);
        }
        if (arg2[0] & 2) {
            if ((s8)label[0] == 0) sprintf(label, D_8AE09AC4);
            else sprintf(label, "%s%s", label, D_8AE09AC4);
        }
        if (arg2[0] & 4) {
            if ((s8)label[0] == 0) sprintf(label, D_8AE09ACC);
            else sprintf(label, "%s%s", label, D_8AE09ACC);
        }
    }
    if (D_8AE09E64 >= 4) Font_Printf(arg0, arg1, label);
    text_width = Font_MeasureTextExtent(0, 0, (s32)label);
    width = text_width + 10;
    if (D_8AE09B5C < width) D_8AE09B5C = width;
    func_8004C54C(51, func_8AE032C8(arg2[2], 0));
    Text_FormatString(value, 256, 43, 9);
    if (D_8AE09E64 >= 4) Font_Printf(arg0 + D_8AE09B5C, arg1, value);
    text_width = Font_MeasureTextExtent(0, 0, (s32)value);
    width = text_width + 10;
    if (D_8AE09E60 < width) D_8AE09E60 = width;
    if (D_8AE09E64 >= 4) Font_Printf(arg0 + D_8AE09B5C + D_8AE09E60, arg1, (const char *)func_8AE03214(arg2[3]));
}

extern void _bzero(void *, s32);
extern s32 func_8AE032C8();
void Fragment46_DrawRecordRange(s32 arg0, s32 arg1, u8 *arg2) {
    s32 text_width;
    s32 width;
    char text[256];
    char scratch[256];
    _bzero(text, 256);
    _bzero(scratch, 256);
    if (D_8AE09E64 >= 4) Font_Printf(arg0, arg1, (const char *)D_8AE09AEC);
    text_width = Font_MeasureTextExtent(0, 0, D_8AE09AEC);
    width = text_width + 10;
    if (D_8AE09B5C < width) D_8AE09B5C = width;
    if (arg2[2] == arg2[1]) {
        func_8004C54C(51, func_8AE032C8(arg2[1], 0));
        Text_FormatString(text, 256, 43, 9);
    } else {
        func_8004C54C(52, func_8AE032C8(arg2[1], 0));
        func_8004C54C(53, func_8AE032C8(arg2[2], 1));
        Text_FormatString(text, 256, 43, 10);
    }
    if (D_8AE09E64 >= 4) Font_Printf(arg0 + D_8AE09B5C, arg1, text);
    text_width = Font_MeasureTextExtent(0, 0, (s32)text);
    width = text_width + 10;
    if (D_8AE09E60 < width) D_8AE09E60 = width;
    if (D_8AE09E64 >= 4) Font_Printf(arg0 + D_8AE09B5C + D_8AE09E60, arg1, (const char *)func_8AE03214(arg2[3]));
}

extern s16 D_8AE084F8;
extern s16 D_8AE084FA;
// "ERR!" at 0x8AE0840C, selected by the switch default. The string was part of
// func_8AE03D94.s's .rodata, so replacing the GLOBAL_ASM block requires defining
// it here to keep the fragment rodata layout (0x8AE0840C..0x8AE08413).
const u8 D_8AE0840C[8] = "ERR!";
extern void Font_SetLetterSpacing(s32);
extern void *func_8AE01564(s16, s16);
extern void func_8AE035BC(s32, s32, u8 *);
extern void Fragment46_DrawVariantDetails(s32, s32, u8 *, s32);
extern void Fragment46_DrawCategoryDetails(s32, s32, u8 *);
extern void Fragment46_DrawRecordRange(s32, s32, u8 *);
extern void Fragment46_PlaySound(s32);

void func_8AE03D94(void) {
    s32 q[5]; // FAKE: never read. IDO reserves a home slot per declared local; q puts sp40 at 0x40 (score 204 without it).
    s32 sp40;
    s32 u; // FAKE: never read; keeps sp38 at 0x38 (score 134 without it).
    s32 sp38;
    s32 w[2]; // FAKE: never read; keeps the s16 frame slot at 0x2E (score 204 without it).
    s16 sp2E;
    s16 var_v1;
    s32 var_s0_2;
    s8 *var_s0;
    u8 *var_v0;

    Font_ResetDrawState();
    Font_SetLetterSpacing(0);
    Font_SetActive(1, 0);
    Font_PrintfAligned((s32) (*(s16 *) ((u8 *) &D_8AE09E78 + 0xE) + D_8AE09EB6 + 0x10) / 2, *(s16 *) ((u8 *) &D_8AE09E78 + 0x10) + 5, 1, (const char *) D_8AE09950);
    switch (D_8AE098B0) {
    default:
        var_s0 = (s8 *) &D_8AE0840C;
        break;
    case 0:
        var_s0 = (s8 *) D_8AE09AFC;
        break;
    case 1:
    case 2:
        var_s0 = (s8 *) D_8AE09B00;
        break;
    }
    D_8AE09B04 = Font_MeasureTextExtent(1, 0, (const char *) var_s0);
    Font_PrintfAligned((s32) (*(s16 *) ((u8 *) &D_8AE09ED8 + 0xE) + D_8AE09F16 + 0x10) / 2, *(s16 *) ((u8 *) &D_8AE09ED8 + 0x10) + 5, 1, (const char *) var_s0);
    if (D_8AE08504 > 0) {
        Font_Printf(*(s16 *) ((u8 *) &D_8AE09F98 + 0xE) + 0x1A, *(s16 *) ((u8 *) &D_8AE09F98 + 0x10) + 4, (const char *) D_8AE09B44);
        var_v1 = D_8AE098B0;
        switch (var_v1) {
        case 0:
            D_8AE09B4C = Text_GetString(0x2B, D_8AE084E0 + 0x4C);
            var_v1 = D_8AE098B0;
            break;
        case 1:
            D_8AE09B4C = Text_GetString(0x2B, D_8AE084E0 + 0x1C);
            var_v1 = D_8AE098B0;
            break;
        case 2:
            D_8AE09B4C = Text_GetString(0x2B, D_8AE084E0 + 0x79);
            var_v1 = D_8AE098B0;
            break;
        }
        if (var_v1 == 2) {
            Font_PrintfAligned(*(s16 *) ((u8 *) &D_8AE09F38 + 0xE) + 0x30, *(s16 *) ((u8 *) &D_8AE09F38 + 0x10) + 7, 0, (const char *) D_8AE09B4C);
        } else {
            Font_PrintfAligned(*(s16 *) ((u8 *) &D_8AE09F38 + 0xE) + 0x38, *(s16 *) ((u8 *) &D_8AE09F38 + 0x10) + 7, 0, (const char *) D_8AE09B4C);
        }
        D_8AE09B50 = Font_MeasureTextExtent(1, 0, (const char *) D_8AE09B4C);
        if (D_8AE084F8 == 1) {
            sp40 = D_8AE084FC + 0xA;
            var_s0_2 = D_8AE084FE + 8;
            sp38 = var_s0_2;
            if (D_8AE084FA > 0) {
                D_8AE084FA -= 1;
                sp2E = 0;
                if (D_8AE084FA == 0) {
                    Fragment46_PlaySound(0x4A);
                }
            } else {
                sp2E = 1;
            }
            if ((sSelectedRecord != 0) && (func_8AE01564(D_8AE084E0, 1) != NULL)) {
                if (D_8AE09E64 >= 4) {
                    Font_Printf(D_8AE084FC + 8, D_8AE084FE + 8, (const char *) Text_GetString(0x2B, *(s32 *) ((u8 *) sSelectedRecord + 0x24)));
                }
                var_s0_2 += 0xC;
            }
            // The call argument is spelled through D_8AE09850+2, not D_8AE09852:
            // uopt folds a test and a call argument that name the same symbol into
            // one address materialization, while retail materializes both.
            if (D_8AE09852 & 1) {
                if (sp2E == 1) {
                    Fragment46_DrawVariantDetails(sp40, var_s0_2, &D_8AE09850 + 2, 1);
                }
                var_s0_2 += 0xC;
            }
            if (D_8AE098B0 != 2) {
                if (D_8AE09857 & 2) {
                    if (sp2E == 1) {
                        Fragment46_DrawVariantDetails(sp40, var_s0_2, &D_8AE09850 + 7, 2);
                    }
                    var_s0_2 += 0xC;
                }
                if (D_8AE0985C & 4) {
                    if (sp2E == 1) {
                        Fragment46_DrawVariantDetails(sp40, var_s0_2, &D_8AE09850 + 0xC, 4);
                    }
                    var_s0_2 += 0xC;
                }
            }
            if (D_8AE09861 & 8) {
                if (sp2E == 1) {
                    Fragment46_DrawVariantDetails(sp40, var_s0_2, &D_8AE09850 + 0x11, 8);
                }
                var_s0_2 += 0xC;
            }
            if (D_8AE09E68 == 6) {
                if (D_8AE0988B != 0) {
                    if (sp2E == 1) {
                        func_8AE038DC(sp40, var_s0_2, &D_8AE0988A);
                    }
                    var_s0_2 += 0xC;
                }
                if (D_8AE0986A != 0) {
                    if (sp2E == 1) {
                        func_8AE035BC(sp40, var_s0_2, &D_8AE09866);
                    }
                    var_s0_2 += 0xC;
                }
                if (D_8AE09870 != 0) {
                    if (sp2E == 1) {
                        func_8AE035BC(sp40, var_s0_2, &D_8AE0986C);
                    }
                    var_s0_2 += 0xC;
                }
                if (D_8AE09876 != 0) {
                    if (sp2E == 1) {
                        func_8AE035BC(sp40, var_s0_2, &D_8AE09872);
                    }
                    var_s0_2 += 0xC;
                    goto block_77;
                }
            } else {
                if (D_8AE0988E != 0) {
                    if (sp2E == 1) {
                        func_8AE038DC(sp40, var_s0_2, &D_8AE0988D);
                    }
                    var_s0_2 += 0xC;
                }
                if (D_8AE0987C != 0) {
                    if (sp2E == 1) {
                        func_8AE035BC(sp40, var_s0_2, &D_8AE09878);
                    }
                    var_s0_2 += 0xC;
                }
                if (D_8AE09882 != 0) {
                    if (sp2E == 1) {
                        func_8AE035BC(sp40, var_s0_2, &D_8AE0987E);
                    }
                    var_s0_2 += 0xC;
                }
                if (D_8AE09888 != 0) {
                    if (sp2E == 1) {
                        func_8AE035BC(sp40, var_s0_2, &D_8AE09884);
                    }
                    var_s0_2 += 0xC;
                }
block_77: ;
            }
            var_v0 = &D_8AE09850;
            do {
                if (*(u8 *) ((u8 *) var_v0 + 0x41) != 0) {
                    if (sp2E == 1) {
                        Fragment46_DrawCategoryDetails(sp40, var_s0_2, var_v0 + 0x40);
                    }
                    var_s0_2 += 0xC;
                }
                var_v0 += 4;
            } while (var_v0 != &D_8AE0985C);
            if (D_8AE0989C != 0) {
                if (sp2E == 1) {
                    Fragment46_DrawRecordRange(sp40, var_s0_2, &D_8AE09850 + 0x4C);
                }
                var_s0_2 += 0xC;
            }
            D_8AE08502 = (var_s0_2 - sp38) + 8;
            D_8AE084FE = 0xBA - D_8AE08502;
        }
    } else if (D_8AE09E6A == 1) {
        Font_PrintfAligned(0xA0, 0x64, 1, (const char *) D_8AE09B08);
    }
    Font_EndDraw();
}

// The retail func_8AE03D94 symbol runs to 0x8AE04477: 8 bytes past its epilogue
// hold a bare `jr ra; nop` that nothing branches to. Emitting those bytes as a
// function of their own keeps them at 0x8AE04470 and places func_8AE04478 at
// its retail address.

// Bytes at the retail stub address between the two functions: an
// unreferenced empty function compiles to the retail jr ra/nop pair
// there and keeps the fragment layout.
void func_8AE04470_padding(void) {}

void func_8AE04478(void) {
    func_8AC0695C(&D_8AE09EA8, (s32) &D_8AE09E78, (s16) (D_8AE09B40 + 0x1E), 0, 0x10, 0, 0, 0x14, -0x37370538, 0xC8, D_8AE09938);
    func_8AC069C4(&D_8AE09FC8, (s32) &D_8AE09F98, (s16) (D_8AE09B48 + 0x1E), 0, 8, 0, 0, 0x14, -0x37370538, 0xC8, D_8AE09938);
    func_8AC069C4(&D_8AE09F68, (s32) &D_8AE09F38, D_8AE09B52, 0, 0x16, 1, 0, 0x18, -0x37370538, 0xC8, D_8AE09920);
    func_8AC069C4(&D_8AE09F08, (s32) &D_8AE09ED8, (s16) (D_8AE09B04 + 0x14), 0, 8, 0, 0, 0x14, -0x37370538, 0xC8, D_8AE09938);
}

void func_8AE04618(s16 arg0, s16 arg1, s16 w, s16 h) {
    s32 x = arg0;
    s16 y = arg1;
    s16 right;
    s16 bottom;

    if (w != 0) {
        gSPDisplayList(D_800D0510++, D_8AE071E8);
        gDPSetPrimColor(D_800D0510++, 0, 0, 0x32, 0x32, 0xB4, 0x8C);
        gDPSetEnvColor(D_800D0510++, 0, 0, 0x1E, 0xB4);
        Texture_LoadBlock((u8 *)D_8AE09918);
        right = (s32)x + w; // the (s32) cast keeps the x + w operand order
        bottom = y + h;
        {
            Gfx *_g = (Gfx *)(D_800D0510++); _g->words.w0 = (_SHIFTL(G_TEXRECT, 24, 8) | _SHIFTL((right + 6) << 2, 12, 12) | _SHIFTL((bottom + 6) << 2, 0, 12)); _g->words.w1 = (_SHIFTL(0, 24, 3) | _SHIFTL((x + 2) << 2, 12, 12) | _SHIFTL((y + 2) << 2, 0, 12)); // one line: as1 scheduling
            gImmp1(D_800D0510++, G_RDPHALF_1, (_SHIFTL(0, 16, 16) | _SHIFTL(0, 0, 16)));
            bottom = 0x400 / (w / 64);
            gImmp1(D_800D0510++, G_RDPHALF_2, (_SHIFTL(bottom, 16, 16) | _SHIFTL(0x400, 0, 16)));
        }
        gSPDisplayList(D_800D0510++, D_8AE07228);
        gDPSetPrimColor(D_800D0510++, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
        Texture_LoadBlock((u8 *)D_8AE09900);
        bottom = y + h;
        gSPTextureRectangle(D_800D0510++, x << 2, y << 2, (x + 8) << 2, (y + 8) << 2, 0, 0, 0, 0x400, 0x400);
        gSPTextureRectangle(D_800D0510++, (x + 8) << 2, y << 2, (right - 1) << 2, (y + 5) << 2, 0, 0xA0, 0, 0, 0x400);
        gSPTextureRectangle(D_800D0510++, x << 2, (y + 8) << 2, (x + 5) << 2, bottom << 2, 0, 0, 0xA0, 0x400, 0);
        Texture_LoadBlock((u8 *)D_8AE09908);
        gSPTextureRectangle(D_800D0510++, x << 2, bottom << 2, (x + 8) << 2, (bottom + 8) << 2, 0, 0, 0, 0x400, 0x400);
        Texture_LoadBlock((u8 *)D_8AE09910);
        gSPTextureRectangle(D_800D0510++, right << 2, y << 2, (right + 8) << 2, (y + 8) << 2, 0, 0, 0, 0x400, 0x400);
        Texture_LoadBlock((u8 *)D_8AE09914);
        gSPTextureRectangle(D_800D0510++, right << 2, bottom << 2, (right + 8) << 2, (bottom + 8) << 2, 0, 8, 8, 0x400, 0x400);
        right = right; bottom = bottom; // FAKE: moves uopt's 20-load block split between the two rects
        gSPTextureRectangle(D_800D0510++, (x + 8) << 2, (bottom + 4) << 2, right << 2, (bottom + 8) << 2, 0, 0x60, 0x80, 0, 0x400);
        gSPTextureRectangle(D_800D0510++, (right + 4) << 2, (y + 8) << 2, (right + 8) << 2, bottom << 2, 0, 0x80, 0x60, 0x400, 0);
    }
}

extern u8 D_8AE07228[];

void func_8AE04BFC(s32 arg0, s32 arg1, u16 arg2)
{
    s32 size = 0x40;

    arg0 *= 4;
    arg1 *= 4;
    if (D_8AE09E64 < 4)
    {
        return;
    }
    gSPDisplayList(D_800D0510++, D_8AE07228);
    gDPSetPrimColor(D_800D0510++, 0, 0, 255, 255, 0, 255);
    Texture_LoadBlock(D_8AE09928);
    gSPTextureRectangle(D_800D0510++, arg0, arg1, arg0 + size, arg1 + size, 0, 0, 0, 0x400, 0x400);
    Texture_LoadBlock(D_8AE09930);
    switch (arg2)
    {
        case 8:
            gSPTextureRectangleFlip(D_800D0510++, arg0, arg1, arg0 + size, arg1 + size, 0, 0x200, 0, -0x400, 0x400);
            break;

        case 4:
            gSPTextureRectangleFlip(D_800D0510++, arg0, arg1, arg0 + size, arg1 + size, 0, 0, 0, 0x400, 0x400);
            break;

        case 2:
            gSPTextureRectangle(D_800D0510++, arg0, arg1, arg0 + size, arg1 + size, 0, 0x200, 0, -0x400, 0x400);
            break;

        case 1:
            gSPTextureRectangle(D_800D0510++, arg0, arg1, arg0 + size, arg1 + size, 0, 0, 0, 0x400, 0x400);
            break;

    }

}

void func_8AE04EB8(s32 arg0, s32 arg1) {
    gSPDisplayList(D_800D0510++, D_8AE07268);
    arg0 *= 4;
    arg1 *= 4;
    Texture_LoadBlock(D_8AE0993C);
    gSPTextureRectangle(D_800D0510++, arg0, arg1, arg0 + 0x30, arg1 + 0x30, 0, -0x10, -0x10, 0x800, 0x800);
}

void func_8AE04FA8(s16 *arg0, s16 arg1, s16 arg2) {
    Fragment46LookupEntry *entry;
    s16 *cursor;
    s32 i;
    s16 index;
    s16 *position;
    s16 x;
    s16 y;

    entry = D_8AE08508;
    cursor = arg0;
    for (i = 0; i < D_8AE0A158; i++, entry++, cursor += 2) {
        if (*cursor == -1) {
            break;
        }
        if (entry->value != 0) {
            index = entry->key - 1;
            position = (s16 *)((u8 *)arg0 + index * 4);
            x = position[0];
            y = position[1];
            Texture_Draw(x + arg1, y + arg2, D_8AE09940, 0, 0);
        }
    }
}

void func_8AE050AC(s32 arg0, s16 arg1, s16 arg2) {
    s16 *record;
    s16 x;
    s16 y;

    record = (s16 *)((u8 *)(D_8AE084E0 * 4 + arg0) - 4);
    x = record[0];
    y = record[1];
    Texture_Draw(x + arg1 - 4, y + arg2 - 4, D_8AE09944, 0, 0);
}

extern s16 D_8AE076A0[], D_8AE07758[], D_8AE0781C[];
extern s16 D_8AE084F8, D_8AE084FA;
extern s32 D_8AE098D8, D_8AE098E0, D_8AE098E8;
extern void BgStage_DrawFrame(void);
extern void Geo_RenderRootNode(u8 *);
extern void func_8AE04618(s16, s16, s16, s16);
extern void func_8AE04BFC(s32, s32, u16);
void Fragment46_DrawSelectionFrame(void) {

    BgStage_DrawFrame();
    GfxImage_FillCurrent(&D_800D0510, 0x29);
    FrameCounter_Update();
    GeoRender_AdvanceFrameCounter();
    switch (D_8AE098B0) {
    case 0:
        Geo_RenderRootNode(D_8AE084A4);
        break;
    case 1:
        Geo_RenderRootNode(D_8AE084A8);
        break;
    case 2:
        Geo_RenderRootNode(D_8AE084AC);
        break;
    }
    Fragment46_BuildLookupMatrices();
    if (D_8AE09B54 == 1) {
        gSPDisplayList(D_800D0510++, D_80094E38);
        gDPSetEnvColor(D_800D0510++, 255, 255, 255, 200);
        switch (D_8AE098B0) {
        case 0:
            Texture_Draw(0x46, 0x2D, D_8AE098D8, 0, 0);
            if (((s32) D_8AE08506 % 30) < 0x10) {
                func_8AE04FA8(D_8AE076A0, 0x46, 0x2D);
            }
            func_8AE050AC((s32)D_8AE076A0, 0x46, 0x2D);
            break;
        case 1:
            Texture_Draw(0x46, 0x2D, D_8AE098E0, 0, 0);
            if (((s32) D_8AE08506 % 30) < 0x10) {
                func_8AE04FA8(D_8AE07758, 0x46, 0x2D);
            }
            func_8AE050AC((s32)D_8AE07758, 0x46, 0x2D);
            break;
        case 2:
            Texture_Draw(0x46, 0x2D, D_8AE098E8, 0, 0);
            if (((s32) D_8AE08506 % 30) < 0x10) {
                func_8AE04FA8(D_8AE0781C, 0x46, 0x2D);
            }
            func_8AE050AC((s32)D_8AE0781C, 0x46, 0x2D);
            break;
        }
    }
    func_8AE04478();
    UiTree_Draw((u8 *)sUiRoot);
    if ((D_8AE08504 <= 0) && (D_8AE09E6A == 1)) {
        func_8AE04618((s16) (0x91 - ((s16) D_8AE09B0C / 2)), 0x5D, (s16) (D_8AE09B0C + 0x14), 0x14);
    }
    if ((D_8AE084EC == 1) && (D_8AE084EE == 0) && (D_8AE09B54 == 0) && (D_8AE07924 != 0)) {
        if (D_8AE084F8 == 0) {
            D_8AE084FA = 1;
        }
        D_8AE084F8 = 1;
        if (D_8AE084FA == 0) {
            func_8AE04618(D_8AE084FC, D_8AE084FE, D_8AE08500, D_8AE08502);
            if (sSelectedRecord != 0) {
                if (D_8AE09B56 >= 0) {
                    func_8AE04BFC((D_8AE084FC + ((s16) D_8AE08500 / 8)) - 8, D_8AE084FE - 8, 8);
                }
                if (D_8AE09B58 >= 0) {
                    func_8AE04BFC((D_8AE084FC + ((s16) D_8AE08500 / 8)) - 8, D_8AE084FE + D_8AE08502, 4);
                }
            }
        }
    } else {
        D_8AE084F8 = 0;
    }
    func_8AE04EB8(*(s16 *)((u8 *)&D_8AE09ED8 + 14) + 2, *(s16 *)((u8 *)&D_8AE09ED8 + 16) + 4);
    func_8AE0043C();
    func_8AE03D94();
    D_8AE08506 += 1;
    if ((D_8AE084F8 == 1) && (D_8AE09E64 < 4)) {
        D_8AE09E64 += 1;
    }
    BgStage_AdvanceFrame();
}

Fragment46LookupEntry *func_8AE0559C(s16 arg0) {
    Fragment46LookupEntry *entry; s32 index;
    entry = D_8AE08508; index = 0;
    for (;;) {
        if (entry->key == -1) return NULL;
        if (arg0 == entry->key) return entry; entry++;
        if (entry->key == -1) return NULL;
        if (arg0 == entry->key) return entry; entry++;
        if (entry->key == -1) return NULL;
        if (arg0 == entry->key) return entry; entry++;
        if (entry->key == -1) return NULL;
        if (arg0 == entry->key) return entry; entry++;
        index += 4; if (index == 0x38) return NULL;
    }
}

s16 func_8AE0566C(s16 arg0) {
    Fragment46LookupEntry *entry;
    s16 key;
    s16 sentinel;
    s32 index;

    entry = D_8AE08508;
    index = 0;
    sentinel = -1;
loop_1:
    key = entry->key;
    if (sentinel == key) {
        return -1;
    }
    if (arg0 == key) {
        return (s16)index;
    }
    entry++;
    key = entry->key;
    if (sentinel == key) {
        return -1;
    }
    if (arg0 == key) {
        return (s16)(index + 1);
    }
    entry++;
    key = entry->key;
    if (sentinel == key) {
        return -1;
    }
    if (arg0 == key) {
        return (s16)(index + 2);
    }
    entry++;
    key = entry->key;
    if (sentinel == key) {
        return -1;
    }
    if (arg0 == key) {
        return (s16)(index + 3);
    }
    index += 4;
    entry++;
    if (index == 0x38) {
        return -1;
    }
    goto loop_1;
}

void func_8AE0575C(void *arg0) {
    (*(f32 *)((u8 *)(gFragment46CameraTarget) + (0))) = (f32) (*(s16 *)((u8 *)(arg0) + (0)));
    (*(f32 *)((u8 *)(gFragment46CameraTarget) + (4))) = (f32) (*(s16 *)((u8 *)(arg0) + (4)));
    (*(f32 *)((u8 *)(gFragment46CameraTarget) + (8))) = (f32) -(*(s16 *)((u8 *)(arg0) + (2)));
}

extern Fragment46LookupEntry *D_8AE09B3C;
extern Fragment46LookupEntry *func_8AE0559C(s16);
extern s32 D_8AE09B28, D_8AE09B2C, D_8AE09B30;
void Fragment46_UpdateSelectionVisibility(void) {
    if (D_8AE08504 != 0 && D_8AE084E0 != 0) {
        if (D_8AE098B0 == 2) {
            ((u16 *)D_8AE09B28)[1] &= ~1;
            ((u16 *)D_8AE09B2C)[1] &= ~1;
            ((u16 *)D_8AE09B30)[1] &= ~1;
        } else {
            D_8AE09B3C = func_8AE0559C(D_8AE084E0);
            if (D_8AE09B3C->value & 0x4901) {
                ((u16 *)D_8AE09B28)[1] |= 1;
            } else {
                ((u16 *)D_8AE09B28)[1] &= ~1;
            }
            if (D_8AE09B3C->value & 0x9202) {
                ((u16 *)D_8AE09B2C)[1] |= 1;
            } else {
                ((u16 *)D_8AE09B2C)[1] &= ~1;
            }
            if (D_8AE09B3C->value & 0x12404) {
                ((u16 *)D_8AE09B30)[1] |= 1;
            } else {
                ((u16 *)D_8AE09B30)[1] &= ~1;
            }
        }
    }
}

void func_8AE05910(s16 arg0) {
    D_8AE084F4 = arg0;
    D_8AE084F6 = 0xA;
    D_8AE084EE = arg0;
    D_8AE084F0 = 12.0f;
    Fragment46_UpdateSelectionVisibility();
}

void func_8AE05964(void) {
    D_8AE084F0 -= 0.25f;
    if (D_8AE084F0 < 1.0f) {
        D_8AE084F0 = 1.0f;
    }
}

extern f32 Math_AbsF32(f32);
void func_8AE059A8(void *arg0, void *arg1) {
    f32 dx;
    f32 dy;
    f32 dz;
    f32 ax;
    f32 ay;
    f32 az;
    dx = ((Vec3f *)arg1)->x - ((Vec3f *)arg0)->x;
    dy = ((Vec3f *)arg1)->y - ((Vec3f *)arg0)->y;
    dz = ((Vec3f *)arg1)->z - ((Vec3f *)arg0)->z;
    ax = Math_AbsF32(dx);
    ay = Math_AbsF32(dy);
    az = Math_AbsF32(dz);
    func_8AE05964();
    if (ax < 1.0f) ((Vec3f *)arg0)->x = ((Vec3f *)arg1)->x; else ((Vec3f *)arg0)->x += dx / D_8AE084F0;
    if (ay < 1.0f) ((Vec3f *)arg0)->y = ((Vec3f *)arg1)->y; else ((Vec3f *)arg0)->y += dy / D_8AE084F0;
    if (az < 1.0f) ((Vec3f *)arg0)->z = ((Vec3f *)arg1)->z; else ((Vec3f *)arg0)->z += dz / D_8AE084F0;
    if (ax < 50.0f && ay < 50.0f && az < 50.0f) D_8AE084EE = 0;
}

void func_8AE05B1C(void) {
}

extern s16 func_8AE017A4(s16);
Fragment46LookupEntry *func_8AE05B24(void) {
    volatile struct {
        u8 pad0[2];
        s16 previous;
        u8 pad4[4];
        Fragment46LookupEntry *result;
        u8 tail[4];
    } locals;
    Fragment46LookupEntry *entry;
    s32 old = D_8AE084E0;
    locals.previous = old;
    while (1) {
        D_8AE084E0++;
        if (D_8AE084E0 >= ((0, 57))) D_8AE084E0 = 1;
        entry = func_8AE0559C(D_8AE084E0);
        if (entry == 0) D_8AE084E0 = 56;
        else if (((s32 *)entry)[1] != 0) break;
    }
    if (locals.previous != D_8AE084E0) {
        locals.result = entry;
        D_8AE084E2 = func_8AE017A4(D_8AE084E0);
        Fragment46_RefreshSavedSelection();
        sSelectedRecord = func_8AE00F24();
        entry = locals.result;
    }
    return entry;
}

extern Fragment46LookupEntry *func_8AE0559C(s16);
extern s16 func_8AE017A4(s16);
Fragment46Entry *func_8AE05BF0(void) {
    volatile Fragment46SearchLocals16 locals;
    s32 var_s0;
    Fragment46Entry *temp_v0;

    var_s0 = 0;
    locals.saved = D_8AE084E0;
    do {
        D_8AE084E0 -= 1;
        if (D_8AE084E0 <= 0) {
            D_8AE084E0 = 0x38;
        }
        temp_v0 = func_8AE0559C(D_8AE084E0);
        if (temp_v0 == NULL || temp_v0->unk4 == 0) {
            var_s0 += 1;
        } else {
            break;
        }
    } while (var_s0 != 0x38);
    if (locals.saved != D_8AE084E0) {
        locals.result = temp_v0;
        D_8AE084E2 = func_8AE017A4(D_8AE084E0);
        Fragment46_RefreshSavedSelection();
        sSelectedRecord = func_8AE00F24();
        temp_v0 = locals.result;
    }
    return temp_v0;
}

extern void Fragment46_PlaySound(s32 sound);
extern void Fragment46_InitializeSelection(void);
void Fragment46_HandleSelectionInput(void) {
    Fragment46LookupEntry *temp_v0_3;
    s16 sp4A;
    Fragment46Entry *temp_v0_4;
    s16 sp42;
    u32 var_v0;
    f32 sight[3];
    u32 temp_v0;
    u32 temp_v0_2;
    u32 var_v0_2;

    if ((D_8AE09E68 == 0) || (D_8AE09E68 == 1) || (D_8AE09E68 == 6)) {
        temp_v0 = D_80087200->buttonsPressed;
        if (temp_v0 & 0x10) {
            if (D_8AE098B0 != 1) {
                func_8AE00040();
                Fragment46_InitializeSelection();
                Fragment46_PlaySound(0x4B);
            }
        } else if ((temp_v0 & 0x20) && (D_8AE098B0 != 0)) {
            func_8AE000C8();
            Fragment46_InitializeSelection();
            Fragment46_PlaySound(0x4B);
        }
    }
    if (D_8AE08504 > 0) {
        temp_v0_2 = D_80087200->buttonsPressed;
        if (temp_v0_2 & 0x800) {
            sp4A = D_8AE084E0;
            temp_v0_3 = func_8AE05B24();
            if (sp4A != D_8AE084E0) {
                func_8AE0575C((u8 *)temp_v0_3 + 8);
                func_8AE05910(1);
                Fragment46_PlaySound(0x46);
            }
        } else if (temp_v0_2 & 0x400) {
            sp42 = D_8AE084E0;
            temp_v0_4 = func_8AE05BF0();
            if (sp42 != D_8AE084E0) {
                func_8AE0575C((u8 *)temp_v0_4 + 8);
                func_8AE05910(2);
                Fragment46_PlaySound(0x46);
            }
        }
        switch (D_8AE084EC) {
        default: var_v0 = D_80087200->buttonsPressed;
            break;
        case 0: func_8AE059A8((u8 *)D_8AE084BC + 0xB4, &D_8AE098B8);
            func_8AE059A8((u8 *)D_8AE084BC + 0xA8, &D_8AE098C8);
            if ((D_8AE084A0 != 2) && (D_80087200->buttonsPressed & 0x8000)) {
                D_8AE084EC = 1;
                func_8AE05910(3);
                func_8AE00230(1);
                Fragment46_PlaySound(0x4D);
            }
            var_v0 = D_80087200->buttonsPressed;
            break;
        case 1: func_8AE059A8((u8 *)D_8AE084BC + 0xB4, gFragment46CameraTarget);
                sight[0] = gFragment46CameraTarget[0];
                sight[1] = gFragment46CameraTarget[1] + 1000.0f;
                sight[2] = gFragment46CameraTarget[2] + 1333.0f;
                func_8AE059A8((u8 *)D_8AE084BC + 0xA8, sight);
                var_v0 = D_80087200->buttonsPressed;
                if (var_v0 & 0x4000) {
                    D_8AE084EC = 0;
                    func_8AE05910(4);
                    func_8AE00230(0);
                    Game_ReadInputs();
                    Fragment46_PlaySound(0x4E);
                    var_v0 = D_80087200->buttonsPressed;
                }
            break;
        }
        if (var_v0 & 1) {
            if (D_8AE09B54 != 1) {
                func_8AE001D4();
            } else {
                func_8AE00230(1);
            }
        }
        if ((D_8AE084EC == 1) && (sSelectedRecord != 0)) {
            var_v0_2 = D_80087200->buttonsPressed;
            if ((var_v0_2 & 4) && (D_8AE09B58 >= 0)) {
                D_8AE084E2 = D_8AE09B58;
                Fragment46_RefreshSavedSelection();
                sSelectedRecord = func_8AE00F24();
                Fragment46_PlaySound(0x46);
                var_v0_2 = D_80087200->buttonsPressed;
            }
            if ((var_v0_2 & 8) && (D_8AE09B56 >= 0)) {
                D_8AE084E2 = D_8AE09B56;
                Fragment46_RefreshSavedSelection();
                sSelectedRecord = func_8AE00F24();
                Fragment46_PlaySound(0x46);
            }
        }
    }
}

extern void Fragment46_PlaySound(s32 sound);
s32 func_8AE0605C(s32 arg0) {
    s32 sp1C;
    sp1C = arg0;
    switch (arg0) {
    case 0:
        if (StageContext_GetFadeMode() == 0) {
            sp1C = 1;
        }
        break;
    case 1:
        if ((((D_80087200->buttonsPressed) & 0x4000) != 0) && (D_8AE084EC == 0)) {
            sp1C = 2;
            StageFade_StartFromTransparent(5);
            Fragment46_PlaySound(0x48);
        }
        break;
    case 2:
        if (StageContext_GetFadeMode() == 1) {
            if (1) {} // FAKE
            sp1C = 3;
        }
        break;
    }
    D_8AE084A0 = sp1C;
    return sp1C;
}

extern void func_8AE00380();
extern void Fragment46_DrawSelectionFrame();
extern void Fragment46_HandleSelectionInput();
s32 func_8AE0605C(s32);

void func_8AE06118(void) {
    s32 temp_v0;
    s32 var_s0;

    var_s0 = 0;
    StageLoader_RunFrames(2);
    StageFade_StartFromOpaque(5);
    do {
        Game_ReadInputs();
        if (var_s0 == 1) {
            Fragment46_HandleSelectionInput();
        }
        func_8AE00380();
        Fragment46_DrawSelectionFrame();
        temp_v0 = func_8AE0605C(var_s0);
        var_s0 = temp_v0;
    } while (temp_v0 != 3);
}

void *func_8AE06198(s32 arg0, s32 arg1, u16 arg2) { void *base; void *result; u8 *entry; s32 offset; s32 sentinel; base = BinArchive_GetFile(arg0, arg1); offset = *(s32 *)((u8 *)base + arg2 * 4); result = (void *)(offset + (s32)base); entry = (u8 *)result; sentinel = -1; for (;;) { if (*(s16 *)entry == sentinel) break; if (*(s32 *)(entry + 4)) *(s32 *)(entry + 4) += (s32)base; if (*(s32 *)(entry + 8)) *(s32 *)(entry + 8) += (s32)base; if (*(s32 *)(entry + 0xC)) *(s32 *)(entry + 0xC) += (s32)base; if (*(s32 *)(entry + 0x10)) *(s32 *)(entry + 0x10) += (s32)base; if (*(s32 *)(entry + 0x14)) *(s32 *)(entry + 0x14) += (s32)base; if (*(s32 *)(entry + 0x18)) *(s32 *)(entry + 0x18) += (s32)base; if (*(s32 *)(entry + 0x1C)) *(s32 *)(entry + 0x1C) += (s32)base; if (*(s32 *)(entry + 0x20)) *(s32 *)(entry + 0x20) += (s32)base; entry += 0x28; } return result; }

/* mkdraft:func_8AE0626C begin */
extern s32 D_8AE098D8;
extern s32 D_8AE098E0;
extern s32 D_8AE09900;
extern s32 D_8AE09908;
extern s32 D_8AE09910;
extern s32 D_8AE09914;
extern s32 D_8AE09918;
extern u8 D_49B780[];
extern u8 D_1000000[];
extern u8 D_446E30[];
extern u8 D_447D00[];
extern u8 D_81000000[];
extern u8 fragment26_ROM_START[];
extern u8 fragment27_ROM_START[];

s32 func_8AE0626C(s32 arg0, s32 arg1) {
    s32 sp24;

    D_8AE0A15C = arg1;
    switch (arg0) {
    case 1:
        D_8AE09E68 = 2;
        break;
    case 2:
        D_8AE09E68 = 3;
        break;
    case 3:
        D_8AE09E68 = 4;
        break;
    case 4:
        D_8AE09E68 = 5;
        break;
    case 5:
        D_8AE09E68 = 1;
        break;
    case 6:
        D_8AE09E68 = 0;
        break;
    case 7:
        D_8AE09E68 = 6;
        break;
    default:
        D_8AE09E68 = 0;
        break;
    }
    switch (arg0) {
    case 5:
    case 6:
    case 7:
        D_8AE07924 = 0;
        if (GbSave_CountOwnedSpecies(GbSave_GetActivePort()) >= 100) {
            D_8AE07924 = 1;
        }
        break;
    default:
        D_8AE07924 = 1;
        break;
    }
    D_8AE0849C = 0;
    D_8AE0A15E = D_8AE0A15C;
    if (D_8AE0A15C >= 0xFE) {
        D_8AE0A15C = 0xC9;
    }
    main_pool_push_state(0x424D4150);
    Gfx_InitDisplayListBuffers(0x10000, 0);
    sp24 = StageContext_Allocate(0, 1, 2, 1, 2, 1);
    ResourceManager_Init(0x10B);
    ResourceManager_LoadTextureFile(0x1B);
    ResourceManager_LoadTextureFile(0x2E);
    ResourceManager_LoadTextureFile(0x2A);
    ResourceManager_LoadTextureFile(0x38);
    ResourceManager_LoadTextureFile(0x2B);
    ResourceManager_LoadTextureFile(0x2C);
    ResourceManager_LoadTextureFile(0x2D);
    D_8AE098D8 = ResourceManager_GetTexture(0x2E, 0);
    D_8AE098E0 = ResourceManager_GetTexture(0x2E, 1);
    D_8AE098E8 = ResourceManager_GetTexture(0x2E, 2);
    D_8AE098EC = ResourceManager_GetTexture(0x2A, 0x13);
    D_8AE098F0 = ResourceManager_GetTexture(0x2A, 0x14);
    D_8AE09900 = ResourceManager_GetTexture(0x2A, 0x10);
    D_8AE09908 = ResourceManager_GetTexture(0x2A, 0xF);
    D_8AE09910 = ResourceManager_GetTexture(0x2A, 0x12);
    D_8AE09914 = ResourceManager_GetTexture(0x2A, 0x11);
    D_8AE09920 = ResourceManager_GetTexture(0x2A, 0xA);
    D_8AE09928 = ResourceManager_GetTexture(0x2A, 1);
    D_8AE09930 = ResourceManager_GetTexture(0x2A, 0);
    D_8AE09938 = ResourceManager_GetTexture(0x2A, 0xE);
    D_8AE09940 = ResourceManager_GetTexture(0x2A, 0xC);
    D_8AE09944 = ResourceManager_GetTexture(0x2B, 0);
    D_8AE09918 = ResourceManager_GetTexture(0x2C, 0);
    switch (D_8AE09E68) {
    case 2:
        D_8AE0993C = (u8 *)ResourceManager_GetTexture(0x38, 5);
        break;
    case 3:
        D_8AE0993C = (u8 *)ResourceManager_GetTexture(0x38, 4);
        break;
    case 4:
        D_8AE0993C = (u8 *)ResourceManager_GetTexture(0x38, 1);
        break;
    case 5:
        D_8AE0993C = (u8 *)ResourceManager_GetTexture(0x38, 7);
        break;
    case 6:
        D_8AE0993C = (u8 *)ResourceManager_GetTexture(0x38, 2);
        break;
    case 0:
        D_8AE0993C = (u8 *)ResourceManager_GetTexture(0x38, 6);
        break;
    case 1:
        D_8AE0993C = (u8 *)ResourceManager_GetTexture(0x38, 3);
        break;
    }
    func_8004C4B0(0x2B);
    {
        void *sp20;

        sp20 = BinArchive_Open(&D_48B920, &D_49B780, 1, 1);
        switch (D_8AE09E68) {
        case 0:
        case 1:
        case 6:
            D_8AE098A4 = func_8AE06198((s32)sp20, (u32)D_8AE09E68, 0);
            D_8AE098A8 = func_8AE06198((s32)sp20, (u32)D_8AE09E68, 1);
            D_8AE098AC = func_8AE06198((s32)sp20, 0, 0);
            break;
        default:
            D_8AE098A4 = func_8AE06198((s32)sp20, 0, 0);
            D_8AE098A8 = func_8AE06198((s32)sp20, 0, 1);
            D_8AE098AC = func_8AE06198((s32)sp20, D_8AE09E68, 0);
            break;
        }
    }
    Font_Init(1, 0);
    Asset_LoadToSegment((((u32)D_1000000 & 0x0F000000) >> 24), D_446E30, D_447D00, 0);
    Fragment_Load(((((u32)D_81000000 & 0x0FF00000) >> 20) - 0x10), fragment26_ROM_START, fragment27_ROM_START);
    func_8AE029D0();
    StageContext_Activate(sp24);
    func_8AE06118();
    StageContext_Deactivate();
    func_80047610();
    func_8004C398();
    Gfx_FreeDisplayListBuffers();
    main_pool_pop_state(0x424D4150);
    return 0;
}
/* mkdraft:func_8AE0626C end */
