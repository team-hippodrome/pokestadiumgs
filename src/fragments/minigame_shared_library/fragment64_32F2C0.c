#include "global.h"
#include "controller.h"
#include "fragment64.h"
#include "47580.h"
#include "6670.h"
#include "8470.h"
#include "dp_intro.h"
#include "4CC20.h"


extern void func_8004C4B0(s32);
void func_87F0C650(void *arg0) {
    struct State {
        s32 first, second;
        u8 active : 1;
        u8 pending : 1;
        u8 other : 6;
    };
    struct State *state = arg0;
    state->first = 0;
    state->second = 0;
    state->active = 0;
    state->pending = 0;
    ResourceManager_LoadTextureFile(0x139);
#ifndef VERSION_JP
    func_8004C4B0(0x16);
#endif
}

void func_87F0C694(void *arg0, s32 arg1) {
    struct State {
        s32 first, second;
        u8 active : 1;
        u8 pending : 1;
        u8 other : 6;
    };
    struct State *state = arg0;
    state->first = 0;
    state->second = (Display_GetRefreshRate() * arg1) / 2;
    state->active = 1;
    state->pending = 0;
}

s32 func_87F0C6F4(FadeTimer* timer) {
    s32 result = 0;
    s32 finished;
    if (timer->pending) {
        if (StageContext_GetFadeMode() == 1) result = 1;
    } else if (StageContext_GetFadeMode() == 0) {
        if (timer->active) {
            timer->elapsed = timer->elapsed + 1;
            finished = 0;
            if (timer->elapsed >= timer->limit) {
                timer->elapsed = timer->limit;
                finished = 1;
            }
            if (D_80087200->buttonsHeld & 0xD000) finished = 1;
            if (finished) func_87F0C930(timer);
        }
    }
    return result;
}

#ifndef VERSION_JP
void func_87F0C7B0(FadeTimer* unused) {
    static s32 scrollPosition = 0xA0;
    const char* text;
    s32 width;
    if (func_800061EC() == 0) {
        text = (const char*)Text_GetString(0x16, 0);
        width = Font_MeasureTextExtent(2, 0, text);
        scrollPosition = scrollPosition - 1;
        if (scrollPosition < -width) scrollPosition = scrollPosition + width + 0x3C;
        Font_ResetDrawState();
        Font_SetActive(2, 0);
        Font_SetEnvColor(0xFF, 0xFF, 0xFF, 0xFF);
        Font_Printf(scrollPosition, 0xAA, text);
        Font_Printf(width + scrollPosition + 0x3C, 0xAA, text);
        Font_EndDraw();
    }
}
#endif
void func_87F0C88C(FadeTimer* timer) {
    if ((*(u32*)((u8*)timer + 8) >> 31)) {
        gSPDisplayList(D_800D0510++, D_80094E38);
        Texture_Draw(0xC7, 0xB6, ResourceManager_GetTexture(0x139, 0), 0, 0);
        gSPDisplayList(D_800D0510++, D_80094F50);
#ifndef VERSION_JP
        func_87F0C7B0(timer);
#endif
    }
}

void func_87F0C930(FadeTimer* timer) {
    if (!(timer->pending)) {
        timer->pending = 1;
        StageContext_SetClearColor(1);
        StageFade_StartFromTransparent(0x14);
    }
}
