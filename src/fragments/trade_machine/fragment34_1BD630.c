#include "global.h"
#include "fragment34.h"
#include "3280.h"
#include "56F90.h"
#include "audio_cue_dispatch.h"
#include "dp_intro.h"
#include "65820.h"
#include "controller.h"
#include "fragment30_globals.h"


/* mkdraft:func_88500020 begin */
extern s8 D_8850D6D8[];


extern CopyRecord88500020 D_8850D6E0;
extern CopyRecord88500020 D_88518040;


void func_88500020(void) {
    u32 i;
    Item88500020 t;
    CopyRecord88500020 tmp;
    u8 *items[2];
    s32 flags;
    s32 kind;
    s32 ok;

    for (i = 0; i < 2; i++) {
        items[i] = func_88500CF0(i);
    }
    t = *(Item88500020 *)items[0];
    *(Item88500020 *)items[0] = *(Item88500020 *)items[1];
    *(Item88500020 *)items[1] = t;
    tmp = D_8850D6E0;
    D_8850D6E0 = D_88518040;
    D_88518040 = tmp;
    for (i = 0; i < 2; i++) {
        ok = 1;
        flags = items[i][0x1E];
        if (flags & 2) {
            kind = D_8850D678[D_8850D6D8[i * US_JP(0xA960, 0xA258)] * 20 + 1];
            if (kind == 4 || kind == 5 || kind == 6 || kind == 7) {
                ok = 0;
            }
        } else if (flags & 1) {
            ok = 0;
        }
        if (ok) {
            items[i][0x1C] = 0x46;
        }
    }
}
/* mkdraft:func_88500020 end */

extern s32 func_88504E94(s32);
extern void GbSave_LoadAllAndBoxSpecies(s32);
extern void func_88503830(s32, s32);
extern void StageFade_StartFromTransparent(s32);
void func_885002A0(s32 mode) {
    D_8850D670 = mode;
    switch (mode) {
    case 1:
    case 3:
        break;
    case 2:
        func_8850A0EC(0);
        func_88506618();
        break;
    case 4:
        if (D_8850D6C8 == 1 && func_88504E94(D_8850D6C8) != D_8850D6C9) {
            if (D_8850D6C9 >= 0) {
                main_pool_pop_state(0x65786368);
            }
            main_pool_push_state(0x65786368);
            D_8850D6C9 = func_88504E94(D_8850D6C8);
            GbSave_LoadAllAndBoxSpecies(D_8850D6C9);
        }
        func_88503830(D_8850D6C8, (s8)func_88504E94(D_8850D6C8));
        break;
    case 5:
        func_88507FA8(0);
        break;
    case 6:
        func_88507FA8(1);
        break;
    case 7:
        StageFade_StartFromTransparent((u16)((f32)Display_GetRefreshRate() * 0.3f / 2));
        break;
    }
}


void func_88500460(s32 arg0) {
    D_8850D6CC = arg0;
    func_885002A0(3);
    func_8850A0EC(arg0);
}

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

M2C_UNK BgStage_AdvanceFrame();                            /* extern */
M2C_UNK BgStage_DrawFrame();                            /* extern */
M2C_UNK Font_DrawAlignedText(M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
M2C_UNK Font_SetActive(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK Font_ResetDrawState();                            /* extern */
M2C_UNK Font_EndDraw();                            /* extern */
s32 Text_GetString(M2C_UNK, M2C_UNK);                /* extern */
M2C_UNK func_88004180();                            /* extern */
M2C_UNK func_8850C998();                            /* extern */

void func_88500494(void) {
    BgStage_DrawFrame();
    if (D_880068B8 != 0) {
        func_8850C998();
        if (D_8850D670 == 1) {
            Font_ResetDrawState();
            Font_SetActive(0x10, 2);
            Font_DrawAlignedText(0x140, 0x168, 1, Text_GetString(0x34, 0));
            Font_EndDraw();
        }
    }
    func_88004180();
    BgStage_AdvanceFrame();
}


extern s32 func_88504E94(s32);
extern s32 fragment29_main(u8);

// Steps the state machine at D_8850D670 while D_880068B4 is set. Returns 0 once
// state 7 sees fade mode 1, otherwise 1.
s32 func_8850052C(void) {
    s32 result = 1;
    s32 pad; // FAKE: unused; enlarges the frame to 0x28 bytes; diff score 42 without it.
    s32 first;

    if (D_880068B4 != 0) {
        switch (D_8850D670) {
            case 0:
                if (StageContext_GetFadeMode() == 0) {
                    func_885002A0(1);
                }
                break;
            case 1:
                if (*(u16 *)((u8 *)D_80087200 + 8) & 0x4000) {
                    Audio_PlayCue(3);
                    func_885002A0(7);
                } else if (*(u16 *)((u8 *)D_80087200 + 8) & 0x8000) {
                    Audio_PlayCue(2);
                    func_885002A0(2);
                }
                break;
            case 2:
                if (func_88504E94(1) == -1) {
                    func_885002A0(7);
                } else {
                    func_88500460(1);
                    first = fragment29_main(D_8850D679[func_88504E94(0) * 20]);
                    if (fragment29_main(D_8850D679[func_88504E94(1) * 20]) != first) {
                        D_88804054 = 1;
                    } else {
                        D_88804054 = 0;
                    }
                }
                break;
            case 3:
                switch (D_8850D6CC) {
                    case 1:
                        if (func_8850CED8(1)) {
                            func_885002A0(4);
                        }
                        break;
                    case 19:
                        if (func_8850CED8(2)) {
                            func_885002A0(4);
                        }
                        break;
                    case 4:
                    case 8:
                    case 11:
                        if (func_8850CED8(3)) {
                            func_885002A0(2);
                        }
                        break;
                    case 20:
                        if (func_8850CED8(6)) {
                            func_885002A0(5);
                        }
                        break;
                    case 21:
                        if (func_8850CED8(8)) {
                            func_88500020();
                            func_88500460(12);
                        }
                        break;
                    case 12:
                        if (func_8850CED8(10)) {
                            func_885002A0(6);
                        }
                        break;
                }
                break;
            case 4:
                if (D_8850D6D9[D_8850D6C8 * US_JP(0xA960, 0xA258)] != 0) {
                    if (D_8850D6C8 == 0) {
                        func_88500460(19);
                    } else {
                        func_88500460(20);
                    }
                    D_8850D6C8 ^= 1;
                } else if (D_8850D6C8 == 0) {
                    func_88500460(4);
                } else {
                    func_88500460(8);
                    D_8850D6C8 = 0;
                }
                break;
            case 5:
                if (D_8852301C != 0) {
                    func_88500460(21);
                } else {
                    func_88500460(11);
                }
                break;
            case 6:
                if (D_88523020 != 0) {
                    func_885002A0(2);
                } else {
                    GbPak_DisablePullShutdown(func_88504E94(1));
                    func_885002A0(7);
                }
                break;
            case 7:
                if (StageContext_GetFadeMode() == 1) {
                    result = 0;
                }
                break;
        }
    }
    return result;
}

extern s32 StageFade_StartFromOpaque(s32);
extern s32 func_880040D4(void);
extern s32 func_8850AEA8(void);
extern s32 D_8850D674;

// Fragment 34's main loop. Starts an opaque fade whose duration is the VI
// count from Display_GetRefreshRate times 0.3f, halved and truncated to 16 bits
// (the same formula func_885002A0's mode 7 uses for
// StageFade_StartFromTransparent), then per frame runs Game_ReadInputs
// (skipped while D_88523018 is 3), func_8850AEA8, func_880040D4 and
// func_88500494, stepping the frame counter D_8850D674, until
// func_8850052C signals completion. Returns that signal.
s32 func_8850089C(void) {
    s32 temp_v0;

    StageFade_StartFromOpaque((u32) (((f32) Display_GetRefreshRate() * 0.3f) / 2) & 0xFFFF);
    do {
        if (D_88523018.state != 3) {
            Game_ReadInputs();
        }
        func_8850AEA8();
        func_880040D4();
        func_88500494();
        D_8850D674 += 1;
        temp_v0 = func_8850052C();
    } while (temp_v0 != 0);
    return temp_v0;
}

/* mkdraft:func_885009D0 begin */




extern s32 D_8850D674;

s32 PokeIcon_AllocLoadContext(s32);          /* extern */
s32 Font_ClearItemGroups(s32 *, s32);   /* extern */
s32 Font_SetItemGroups(s32 *, s32);   /* extern */
s32 func_8004C4B0(s32);          /* extern */
s32 ResourceManager_LoadTextureFile(s32);          /* extern */
s32 ResourceManager_GetTexture(s32, s32);     /* extern */
s32 func_88004014(void);         /* extern */
s32 func_88504A54(void);         /* extern */
s32 func_8850C948(void);         /* extern */

// One-time setup for fragment 34: registers its sound effects and the voices
// behind them, initializes the display list buffers and the two renderer
// roots, clears the frame counter and scene state, and then starts the
// fragment's own script in func_8850C948/func_88504A54. Returns
// func_88004014's status.


s32 func_885009D0(void) {
    ResourceManager_LoadTextureFile(0xEF);
    ResourceManager_LoadTextureFile(0x1B);
    ResourceManager_LoadTextureFile(0x79);
    ResourceManager_LoadTextureFile(0x38);
    ResourceManager_LoadTextureFile(0x10);
    D_8800ECC0 = ResourceManager_GetTexture(0x10, 1);
    D_8800ECC8 = ResourceManager_GetTexture(0x10, 0);
    ResourceManager_LoadTextureFile(0x11);
    D_8800ECC4 = ResourceManager_GetTexture(0x11, 0);
    ResourceManager_LoadTextureFile(0x32);
    D_8800ECCC = ResourceManager_GetTexture(0x32, 0);
    D_8800ECD0 = ResourceManager_GetTexture(0x32, 1);
    ResourceManager_LoadTextureFile(0x33);
    D_8800ECE0 = ResourceManager_GetTexture(0x33, 6);
    D_8800ECE4 = ResourceManager_GetTexture(0x33, 3);
    D_8800ECE8 = ResourceManager_GetTexture(0x33, 4);
    D_8800ECEC = ResourceManager_GetTexture(0x33, 5);
    ResourceManager_LoadTextureFile(0xBF);
    D_8800ECF4 = ResourceManager_GetTexture(0xBF, 5);
    D_8800ECF8 = (u8 *)ResourceManager_GetTexture(0xBF, 4);
    Font_ClearItemGroups((s32 *)&D_8800ED08, 1);
    Font_SetItemGroups((s32 *)&D_8800ED08, 1);
    ResourceManager_LoadTextureFile(0x147);
    ResourceManager_LoadTextureFile(0x148);
    ResourceManager_LoadTextureFile(0x146);
    ResourceManager_LoadTextureFile(0x14A);
    ResourceManager_LoadTextureFile(0x149);
    ResourceManager_LoadTextureFile(0x145);
    ResourceManager_LoadTextureFile(0x144);
    ResourceManager_LoadTextureFile(0x39);
    ResourceManager_LoadTextureFile(0x104);
    func_8004C4B0(0x34);
    func_8004C4B0(0x27);
    func_8004C4B0(0xD);
    func_8004C4B0(6);
    func_8004C4B0(0xC);
    func_8004C4B0(8);
    ModelRenderer_InitDisplayRoots();
    D_80128C64 = (void *)PokeIcon_AllocLoadContext(1);
    D_880068B4 = D_880068B8 = 1;
    D_8850D670 = 0;
    D_8850D674 = 0;
    D_8850D6C8 = 0;
    D_8850D6C9 = -1;
    func_8850C948();
    func_88504A54();
    D_88523018.state = 0;
    return func_88004014();
}
/* mkdraft:func_885009D0 end */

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
M2C_UNK StageLoader_RunFrames(M2C_UNK);                     /* extern */
s32 Font_Init(M2C_UNK, M2C_UNK);                /* extern */
M2C_UNK func_80047610();                            /* extern */
M2C_UNK ResourceManager_Init(M2C_UNK);                     /* extern */
M2C_UNK func_8004C398();                            /* extern */
M2C_UNK func_8850089C();                            /* extern */
M2C_UNK func_885009D0();                            /* extern */
M2C_UNK main_pool_pop_state(M2C_UNK);               /* extern */
M2C_UNK main_pool_push_state(M2C_UNK);              /* extern */


s32 func_88500C10(s32 arg0, M2C_UNK arg1) {
    s32 sp24;

    main_pool_push_state(0x504D4558);
    Gfx_InitDisplayListBuffers(0x14000, 0);
    sp24 = StageContext_Allocate(1, 0, 2, 0, 2, 1);
    ResourceManager_Init(0xB);
    D_8800687C = Font_Init(0x1C, 0);
    Font_DisableGlyphClipping();
    func_885009D0();
    StageContext_Activate(sp24);
    func_8850089C();
    StageLoader_RunFrames(2);
    StageContext_Deactivate();
    func_80047610();
    func_8004C398();
    Gfx_FreeDisplayListBuffers();
    main_pool_pop_state(0x504D4558);
    return 7;
}
