#include "global.h"
#include "controller.h"
#include "fragment1.h"
#include "78D0.h"
#include "fragments/minigame_shared_library/fragment64.h"
#include "8470.h"
#include "4CC20.h"
#include "3280.h"
#include "65820.h"
#include "47580.h"
#include "4420.h"
#include "audio_cue_dispatch.h"

extern unk_D_83503E80 D_83503E80;
// fragment1_code.c defines these as separate words; func_83503678/func_83503720
// index the run from D_83503BA8.
extern s32 D_83503BA8[];
extern s32 D_83503DAC;
extern s32 D_83503AC0[];

void Audio_PlayMusic(s32 arg0);
void Audio_FadeOutMusic(s32 arg0);

void func_835035F0(void) {
    switch (D_83503BB4) {
        case 0:
            func_83503048();
            break;
        case 1:
            func_83503188();
            break;
        case 2:
            func_83503324();
            break;
        case 3:
            func_835034A8();
            break;
        case 4:
            func_83503548();
            break;
    }
}

s32 func_83503678(s32 arg0) {
    if (D_83503BA8[1] == 2) {
        arg0++;
    }
    if ((D_80087200->buttonsPressed & 0x8000) && (D_83503BA8[5] == 1) && (D_83503BA8[12] == 0xFF)) {
        D_83503BA8[11] = -1;
        func_800226C0(2);
        if (D_83503BA8[1] >= 2) {
            D_83503BA8[1] = 2;
            return 6000;
        }
    }
    return arg0;
}

s32 func_83503720(s32 arg0) {
    D_83503BA8[0] = arg0;
    switch (arg0) {
        case 0:
            D_83503DAC = 0;
            if (StageContext_GetFadeMode() == 0) {
                D_83503BA8[0] = 2;
                if (D_83503E80.unk_04 == 0 && D_83503E80.unk_00 == 1) {
                    Audio_PlayMusic(0x58);
                } else {
                    Audio_PlayMusic(0x5F);
                }
                if (D_83503AC0[0] == 0) {
                    func_800226C0(0xA5);
                    D_83503AC0[0] = 1;
                }
            }
            break;
        case 1:
            D_83503F50 = 0;
            if (D_83503BA8[5] == 1) {
                D_83503DAC = func_83503678(D_83503DAC);
            }
            if (D_83503DAC >= 6010) {
                Audio_FadeOutMusic(2);
                D_83503BA8[0] = 3;
                StageContext_SetClearColor(1);
                StageFade_StartFromTransparent(15);
            }
            break;
        case 2:
            func_835035F0();
            break;
        case 3:
            if (StageContext_GetFadeMode() == 1) {
                D_83503BA8[2] = 2;
                func_87F034CC(&D_83503F30);
                D_83503BA8[0] = 4;
                D_83503BA8[4] = 0;
            }
            break;
        case 4:
            D_83503BA8[4]++;
            if (D_83503BA8[4] >= 6) {
                D_83503BA8[0] = 5;
            }
            break;
    }
    func_87F0DC4C(D_83503F58);
    return D_83503BA8[0];
}

void func_835038BC(void) {
    s32 temp_v0;
    s32 var_s0;

    var_s0 = 0;
    StageLoader_RunFrames(2);
    StageFade_StartFromOpaque(0x1E);
    do {
        Game_ReadInputs();
        func_83502EF0();
        temp_v0 = func_83503720(var_s0);
        var_s0 = temp_v0;
    } while (temp_v0 != 5);
}

/* mkdraft:func_83503918 begin */
extern u8 D_1000000[];
extern u8 D_446E30[];
extern u8 D_447D00[];



extern s32 func_800082E0(s32, s32, s32, s32, s32, s32);
extern void func_8004C4B0(s32);
extern s32 func_87F08E3C(s32, s32);
extern void func_80047610(void);
extern void func_8004C398(void);


s32 func_83503918(s32 arg0, void *arg1) {
    s32 sp24;

    D_83503E80 = *(unk_D_83503E80 *)arg1;
    main_pool_push_state(0x474C4344);
    Gfx_InitDisplayListBuffers(0x20000, 0);
    sp24 = func_800082E0(1, 1, 2, 0, 2, 1);
    ResourceManager_Init(7);
    if (D_83503E84 == 0) {
        D_83503F50 = ResourceManager_LoadImage(0x1A);
    } else {
        D_83503F50 = ResourceManager_LoadImage(0xD);
    }
    func_8004C4B0(0x49);
    ResourceManager_LoadTextureFile(0x136);
    ResourceManager_LoadTextureFile(0x102);
    ResourceManager_LoadTextureFile(0x101);
    ResourceManager_LoadTextureFile(0x44);
    ResourceManager_LoadTextureFile(0x35);
    D_835040D8 = func_87F08E3C(ResourceManager_GetTexture(0x136, 0), 0x0F000000);
    Font_Init(0x10, 0);
    Asset_LoadToSegment(((u32)D_1000000 & 0x0F000000) >> 24, D_446E30, D_447D00, 0);
    func_8350026C();
    func_87F0DBE0(D_83503F58, sp24);
    StageContext_Activate(sp24);
    func_835038BC();
    StageLoader_RunFrames(2);
    StageContext_Deactivate();
    func_80047610();
    func_8004C398();
    Gfx_FreeDisplayListBuffers();
    main_pool_pop_state(0x474C4344);
    return 0;
}
/* mkdraft:func_83503918 end */
