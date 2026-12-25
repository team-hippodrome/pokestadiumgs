#include "global.h"
#include "fragment31.h"
#include "3280.h"
#include "43700.h"
#include "4C2E0.h"
#include "585D0.h"
#include "65820.h"
#include "dp_intro.h"
#include "fragments/pokemon_lab_support/fragment29.h"
#include "3EA20.h"
#include "fragment30_globals.h"


extern s32 Save_EnsureBankLoaded(s32);
extern s32 ResourceManager_LoadTextureFile(s32);
extern s32 ResourceManager_GetTexture(s32, s32);
extern s32 func_8004C4B0(s32);
extern s32 Text_GetString(s32, s32);
extern s32 Font_ClearItemGroups(s32 *, s32);
extern s32 Font_SetItemGroups(s32 *, s32);
extern s32 Font_SetItemGroupAsset(s32, s32, s32, s32);
extern void Save_GetOptions(Quad8821CE40 *);
extern s32 PokeIcon_AllocLoadContext(s32);
extern void func_88200020(s32);
extern void Camera_ComputeEyeFromAngles(s32, s32, s32, s32, s32);
extern s32 ModelAnim_SetResourceAnimation(void *, s32, s32);

extern s32 D_88234568;
extern s32 D_8823457C;
extern Quad800548C4 D_88234588;



extern s32 D_8800ECDC;
extern s32 D_8800ECF0;





void func_8821CE40(s32 arg0) {
    u32 i;
#ifndef VERSION_JP
    Quad8821CE40 sp3C;
#endif
    s32 tv;

    if (arg0 == 6) {
        D_88234560 = 5;
        i = 0;
        do {
            Save_EnsureBankLoaded(i + 1);
            i = i + 1;
        } while (i < 3U);

        ResourceManager_LoadTextureFile(0xEF);
        ResourceManager_LoadTextureFile(0x1B);
        ResourceManager_LoadTextureFile(0x10);
        D_8800ECC0 = ResourceManager_GetTexture(0x10, 1);
        D_8800ECC8 = ResourceManager_GetTexture(0x10, 0);
        ResourceManager_LoadTextureFile(0x11);
        D_8800ECC4 = ResourceManager_GetTexture(0x11, 0);
        ResourceManager_LoadTextureFile(0x32);
        D_8800ECCC = ResourceManager_GetTexture(0x32, 0);
        D_8800ECD0 = ResourceManager_GetTexture(0x32, 1);
        ResourceManager_LoadTextureFile(0x33);
        D_8800ECD4 = ResourceManager_GetTexture(0x33, 0);
        D_8800ECD8 = ResourceManager_GetTexture(0x33, 1);
        D_8800ECDC = ResourceManager_GetTexture(0x33, 2);
        D_8800ECE0 = ResourceManager_GetTexture(0x33, 6);
        D_8800ECE4 = ResourceManager_GetTexture(0x33, 3);
        D_8800ECE8 = ResourceManager_GetTexture(0x33, 4);
        D_8800ECEC = ResourceManager_GetTexture(0x33, 5);
        D_8800ECF0 = ResourceManager_GetTexture(0x33, 7);
        ResourceManager_LoadTextureFile(0xBF);
        D_8800ECF4 = ResourceManager_GetTexture(0xBF, 5);
        D_8800ECF8 = (u8 *)ResourceManager_GetTexture(0xBF, 4);
        ResourceManager_LoadTextureFile(0x125);
        D_8800ECFC = ResourceManager_GetTexture(0x125, 0);
        D_8800ED00 = ResourceManager_GetTexture(0x125, 2);
        D_8800ED04 = ResourceManager_GetTexture(0x125, 1);
        ResourceManager_LoadTextureFile(0x38);
        D_882345C8 = ResourceManager_GetTexture(0x38, 0);
        ResourceManager_LoadTextureFile(0x151);
        D_8823457C = ResourceManager_GetTexture(0x151, 1);
        D_88234580 = ResourceManager_GetTexture(0x151, 0);
        ResourceManager_LoadTextureFile(0x37);
        Font_ClearItemGroups((s32 *)&D_8800ED08, 2);
        Font_SetItemGroups((s32 *)&D_8800ED08, 2);
#ifdef VERSION_JP
        Font_SetItemGroupAsset(0, ResourceManager_GetTexture(0x37, 1), 0, 0);
#else
        Save_GetOptions(&sp3C);
        if (!(sp3C.flags & 0x100)) {
            ResourceManager_LoadTextureFile(0x143);
            Font_SetItemGroupAsset(0, ResourceManager_GetTexture(0x143, 0), 0, 0);
        } else {
            Font_SetItemGroupAsset(0, ResourceManager_GetTexture(0x37, 1), 0, 0);
        }
#endif
        Font_SetItemGroupAsset(1, ResourceManager_GetTexture(0x37, 0), 0, 0);
        func_8004C4B0(0xD);
        func_8004C4B0(0x1F);
        func_8004C4B0(6);
        func_8004C4B0(0xC);
        func_8004C4B0(0x27);
        func_8004C4B0(8);
        func_8004C4B0(0xA);
        for (i = 0; i != 5; i++) {
            *(&D_88234568 + i) = Text_GetString(0x1F, i + 1);
        }

        D_80128C64 = (void *)PokeIcon_AllocLoadContext(1);
        func_882041F0();
    } else {
        func_882041E0();
    }
    func_88004014();
    func_88200020(1);
    main_pool_push_state(0x50435345);
    ResourceManager_LoadTextureFile(0xFB);
    D_88234588.a = ResourceManager_GetTexture(0xFB, 0);
    D_88234588.b = ResourceManager_GetTexture(0xFB, 1);
    D_88234588.c = ResourceManager_GetTexture(0xFB, 2);
    D_88234588.d = ResourceManager_GetTexture(0xFB, 3);
    if ((func_8800005C() != 0) || (GbSave_CountOwnedSpecies(D_88006868) >= 0x96)) {
        D_882345D4 = 1;
        D_882347E0 = ModelPreview_Create(D_80128C64, 0x64, 0x3C);
        *(u16 *)D_882347E0 &= 0xFFFB;
        *(u16 *)D_882347E0 &= 0xFFFD;
        ModelPreview_SetClearColor(D_882347E0, 0);
        ModelPreview_SetSpecies(D_882347E0, 0xAC);
        tv = *(s32 *)(*(u8 **)(D_882347E0 + 0x18) + 0xC);
        Camera_ComputeEyeFromAngles(tv + 0xB4, tv + 0xA8, 0x449C4000, 0x71C, 0);
        ModelAnim_SetResourceAnimation(D_80128C64, *(s32 *)(D_882347E0 + 0x1C), 7);
        return;
    }
    D_882345D4 = 0;
}

extern void Gfx_SetScissorRect(Gfx **, s16, s16, s16, s16);
void func_8821D308(void) {
    if (func_88205D7C()) {
        Gfx_SetScissorRect(&D_800D0510, 50, 68, 590, 349);
    }
    func_882001E8();
    if (func_88205D7C()) {
        Gfx_SetScissorRect(&D_800D0510, 0, 0, 640, 480);
    }
    func_882052F8();
    if (D_882345D4 != 0 && func_88205D7C()) {
        gSPDisplayList(D_800D0510++, D_80094E00);
        func_880015F4(50, 355, 100, 60, D_882347E4, 0, 2, 0);
    }
}

extern void BgStage_DrawFrame(void);
extern void BgStage_AdvanceFrame(void);
void func_8821D3FC(void) {
    u8 *anim;

    if (D_882345D4 != 0 && D_88234560 == 5 && func_88205D7C() != 0) {
        anim = *(u8 **)(D_882347E0 + 0x1C);
        if (ModelAnim_IsFinished(anim) != 0) {
            ModelAnim_SetFrame(anim, 0);
        }
        *(f32 *)(D_882347E0 + 0x10) = SpeciesModel_GetScale(0xAC) * (f32)*(s8 *)(D_88234564 + 0x20) / (f32)D_8800EF18;
        D_882347E4 = ModelPreview_Render(D_882347E0);
    }
    BgStage_DrawFrame();
    switch (D_88234560) {
    case 5:
    case 6:
        func_8821D308();
        break;
    case 0:
        func_8821811C();
        break;
    case 1:
        func_8820B6C8();
        break;
    case 2:
        func_88212EA0();
        break;
    case 3:
        func_8820FDF8();
        break;
    case 4:
        func_882160F8();
        break;
    }
    func_88004180();
    BgStage_AdvanceFrame();
}

/* mkdraft:func_8821D550 begin */
extern void StageFade_StartFromOpaque(s32);

void func_8821D550(void) {
    u32 count;
    s32 i;
    count = (u16)((f32)Display_GetRefreshRate() * 0.3f / 2);
    StageFade_StartFromOpaque(count);
    if (count != 0) {
        i = 0;
        do {
            Game_ReadInputs();
            func_8821D3FC();
            i++;
        } while (i != count);
    }
}
/* mkdraft:func_8821D550 end */

void func_8821D64C(void) {
    while (D_88234560 != 6) {
        if (D_8800EF40 == -1) {
            Game_ReadInputs();
        }
        switch (D_88234560) {
        case 5:
            func_88204400();
            break;
        case 0:
            func_88217040();
            break;
        case 1:
            func_88209278();
            break;
        case 2:
            func_88211550();
            break;
        case 3:
            func_8820CF8C();
            break;
        case 4:
            func_882143EC();
            break;
        }
        func_880040D4();
        func_8821D3FC();
    }
}

/* mkdraft:func_8821D74C begin */
extern void StageFade_StartFromTransparent(s32);

void func_8821D74C(void) {
    u32 count;
    s32 i;
    count = (u16)((f32)Display_GetRefreshRate() * 0.3f / 2);
    StageFade_StartFromTransparent(count);
    if (count != 0) {
        i = 0;
        do {
            Game_ReadInputs();
            func_8821D3FC();
            i++;
        } while (i != count);
    }
}
/* mkdraft:func_8821D74C end */

#ifndef M2C_FIELD /* sweep: m2c --valid-syntax helpers (mirrors mkdraft.py) */
#define M2C_UNK s32
#define M2C_UNK8 s8
#define M2C_UNK16 s16
#define M2C_UNK32 s32
#define M2C_UNK64 s64
#define M2C_FIELD(expr, type, offset) (*(type)((u8*)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) 0
#define M2C_TRAP_IF(cond) ((void)0)
#define M2C_BREAK() ((void)0)
#define M2C_SYNC() ((void)0)
#define M2C_CARRY 0
#define M2C_STRUCT_COPY(dst, src) ((dst) = (src))
#endif

M2C_UNK Font_DisableGlyphClipping();                     /* extern */
M2C_UNK Gfx_FreeDisplayListBuffers();               /* extern */
M2C_UNK Gfx_InitDisplayListBuffers(M2C_UNK, M2C_UNK); /* extern */
s32 StageContext_Allocate(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32); /* extern */
M2C_UNK StageContext_Activate(s32);                         /* extern */
M2C_UNK StageContext_Deactivate();                            /* extern */
s32 Font_Init(M2C_UNK, M2C_UNK);                /* extern */
M2C_UNK func_80047610();                            /* extern */
M2C_UNK ResourceManager_Init(M2C_UNK);                     /* extern */
M2C_UNK func_8004C398();                            /* extern */
void func_8821CE40(s32 arg0);                     /* extern */
M2C_UNK main_pool_pop_state(M2C_UNK);               /* extern */
M2C_UNK main_pool_push_state(M2C_UNK);              /* extern */


s32 func_8821D848(s32 arg0, M2C_UNK arg1) {
    s32 sp24;

    main_pool_push_state(0x50435445);
    Gfx_InitDisplayListBuffers(0x1A000, 0);
    sp24 = StageContext_Allocate(1, 0, 2, 0, 2, 1);
    ResourceManager_Init(0xB);
    D_8800687C = Font_Init(0x1C, 0);
    Font_DisableGlyphClipping();
    func_8821CE40(6);
    StageContext_Activate(sp24);
    func_8821D550();
    func_8821D64C();
    func_8821D74C();
    StageContext_Deactivate();
    func_80047610();
    func_8004C398();
    Gfx_FreeDisplayListBuffers();
    main_pool_pop_state(0x50435445);
    return 7;
}
