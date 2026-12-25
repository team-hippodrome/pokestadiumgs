#include "global.h"
#include "controller.h"
#include "fragment42.h"
#include "3A00.h"
#include "56F90.h"
#include "65820.h"
#include "78D0.h"
#include "audio_cue_dispatch.h"
#include "dp_intro.h"
#include "517E0.h"
#include "8470.h"
#include "585D0.h"
#include "3280.h"
#include "4CC20.h"
#include "fragment30_globals.h"


extern void func_88A01990(void);
extern void Save_FlushBank(s32);
s32 func_88D00020(void) {
    s32 ret = 0;
    u8 *dst;
    s32 i;

    if (D_80087200->buttonsPressed & B_BUTTON) {
        Audio_PlayCue(3);
        ret = 1;
    } else if (D_80087200->buttonsPressed & START_BUTTON) {
        Audio_PlayCue(2);
        dst = *(u8 **)(D_88A01C64 + 0xF8);
        for (i = 0; i < 250; i++, dst += 2) {
            dst[0] = D_88D00740[i];
            dst[1] = 99;
        }
        dst = *(u8 **)(D_88A01C64 + 0x100);
        for (i = 0; i < 250; i++, dst += 2) {
            dst[0] = D_88D0083C[i];
            dst[1] = 99;
        }
        D_88A01C64[0xFC] = 250;
        D_88A01C64[0xF4] = D_88A01C64[0xFC];
        *(s32 *)(D_88A01C64 + 0x110) = 1;
        *(s32 *)(D_88A01C64 + 0x10C) = *(s32 *)(D_88A01C64 + 0x110);
        func_88A01990();
        Save_CommitBankRecords(3);
        Save_FlushBank(3);
    }
    return ret;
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

M2C_UNK GfxImage_FillCurrent(M2C_UNK *, M2C_UNK);   /* extern */
M2C_UNK GfxImage_FillRectangle(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32); /* extern */
M2C_UNK BgStage_AdvanceFrame();                            /* extern */
M2C_UNK func_800088DC();                            /* extern */
M2C_UNK Font_PrintfAligned(); /* extern */
M2C_UNK Font_SetActive(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK Font_SetEnvColor(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK Font_ResetDrawState();                            /* extern */
M2C_UNK Font_EndDraw();                            /* extern */
extern M2C_UNK D_88D00940;
extern M2C_UNK D_88D0094C;
extern M2C_UNK D_88D00984;
extern M2C_UNK D_88D00990;
extern M2C_UNK D_88D009BC;
extern M2C_UNK D_88D009EC;
extern M2C_UNK D_88D00A20;
extern M2C_UNK D_88D00A44;
extern M2C_UNK D_88D00A50;
extern M2C_UNK D_88D00A5C;
extern M2C_UNK D_88D00A68;

void func_88D00178(void) {
    func_800088DC();
    GfxImage_FillCurrent(&D_800D0510, 1);
    GfxImage_FillRectangle(&D_800D0510, 0x32, 0x5A, 0x136, 0x67, 0x7C67);
    Font_ResetDrawState();
    Font_SetActive(0x10, 2);
    Font_SetEnvColor(0x32, 0x80, 0xFF, 0xFF);
    Font_PrintfAligned(0x3C, 0x64, 0, &D_88D00940);
    Font_SetEnvColor(0xFF, 0xC8, 0xC8, 0xFF);
    Font_PrintfAligned(0x32, 0xD2, 0, &D_88D0094C);
    Font_PrintfAligned(0x32, 0xF0, 0, &D_88D00984);
    Font_PrintfAligned(0x32, 0x10E, 0, &D_88D00990);
    Font_SetEnvColor(0xFF, 0xFF, 0xFF, 0xFF);
    Font_PrintfAligned(0x32, 0x136, 0, &D_88D009BC);
    Font_SetEnvColor(0xFF, 0x64, 0x64, 0xFF);
    Font_PrintfAligned(0x32, 0x168, 0, &D_88D009EC);
    Font_PrintfAligned(0x32, 0x186, 0, &D_88D00A20);
    Font_SetActive(8, 1);
    Font_SetEnvColor(0xFF, 0xFF, 0xFF, 0xFF);
    Font_PrintfAligned(0x3C, 0x8C, 0, &D_88D00A44);
    Font_PrintfAligned(0x3C, 0xA5, 0, &D_88D00A50);
    Font_PrintfAligned(0x15E, 0x8C, 2, &D_88D00A5C, (s32) M2C_FIELD(D_88A01C64, u8 *, 0xF4));
    Font_PrintfAligned(0x15E, 0xA5, 2, &D_88D00A68, (s32) M2C_FIELD(D_88A01C64, u8 *, 0xFC));
    Font_EndDraw();
    BgStage_AdvanceFrame();
}
/* mkdraft:func_88D0038C begin */

void func_88D0038C(void) {
    u16 count;
    s32 i;
    count = (u16)((f32)Display_GetRefreshRate() * D_88D00A74 / 2);
    StageFade_StartFromOpaque(count);
    if (count != 0) {
        i = 0;
        do {
            Game_ReadInputs();
            func_88D00178();
            i++;
        } while (i != count);
    }
}
/* mkdraft:func_88D0038C end */

void func_88D00488(void) {
    s32 result;
    do {
        Game_ReadInputs();
        result = func_88D00020();
        func_88D00178();
    } while (result == 0);
}

/* mkdraft:func_88D004C8 begin */
extern void Audio_FadeOutMusic(s32);

void func_88D004C8(void) {
    u16 count;
    s32 i;
    count = (u16)((f32)Display_GetRefreshRate() * D_88D00A78 / 2);
    Audio_FadeOutMusic(count * 2);
    StageFade_StartFromTransparent(count);
    if (count != 0) {
        i = 0;
        do {
            Game_ReadInputs();
            func_88D00178();
            i++;
        } while (i != count);
    }
}
/* mkdraft:func_88D004C8 end */

extern u8 func_8005D92C(s32);
extern s32 Save_EnsureBankLoaded(s32);
extern void func_88A00D0C(s32);


void func_88D005CC(void) {
    s32 pool = mem_pool_try_init(0x14000, 0);
    GbPak_EnablePullShutdown(0);
    D_88006868 = 0;
    *(s16 *)(&D_88006868 + 2) = GbSave_GetTrainerId(D_88006868);
    *(&D_88006868 + 4) = func_8005D92C(D_88006868);
    GbSave_GetPlayerName(D_88006868, D_8800686D);
    GbSave_LoadMainSaveBuffer(0);
    GbSave_LoadMailAndGiftBlock(0);
    Save_EnsureBankLoaded(3);
    func_88A00D0C(pool);
}

extern s32 Font_Init(s32 arg0, s32 arg1);

extern void func_80047610(void);
extern void func_8004C398(void);
s32 fragment42_main(s32 arg0, s32 arg1) {
    s32 stage;
    main_pool_push_state(0x4946554C);
    Gfx_InitDisplayListBuffers(0x10000, 0);
    stage = StageContext_Allocate(1, 0, 2, 0, 2, 1);
    ResourceManager_Init(3);
    D_8800687C = Font_Init(0x18, 0);
    func_88D005CC();
    StageContext_Activate(stage);
    func_88D0038C();
    func_88D00488();
    func_88D004C8();
    StageContext_Deactivate();
    func_80047610();
    func_8004C398();
    Gfx_FreeDisplayListBuffers();
    GbPak_DisablePullShutdown(0);
    main_pool_pop_state(0x4946554C);
    return 0;
}
