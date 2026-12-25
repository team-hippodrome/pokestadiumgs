#include "global.h"
#include "8470.h"
#include "3E40.h"
#include "78D0.h"
#include "95C0.h"
#include "AC80.h"
#include "dp_intro.h"
#include "3280.h"
#include "35D60.h"
#include "7A50.h"


void StageFade_Update(void) {
    u8 alpha, red, green, blue;
    if (((StageContextRecord *)(u32)D_800D0554)->fadeMode != 0) {
        red = (((StageContextRecord *)(u32)D_800D0554)->clearColor & 0xF800) >> 11;
        green = (((StageContextRecord *)(u32)D_800D0554)->clearColor & 0x7C0) >> 6;
        blue = (((StageContextRecord *)(u32)D_800D0554)->clearColor & 0x3E) >> 1;
        red = (red << 3) | (red >> 2);
        green = (green << 3) | (green >> 2);
        blue = (blue << 3) | (blue >> 2);
        switch (((StageContextRecord *)(u32)D_800D0554)->fadeMode) {
            case 1: alpha = 255; break;
            case 2: alpha = 255 - (((StageContextRecord *)(u32)D_800D0554)->progress * 255) / ((StageContextRecord *)(u32)D_800D0554)->duration; break;
            case 3: alpha = (((StageContextRecord *)(u32)D_800D0554)->progress * 255) / ((StageContextRecord *)(u32)D_800D0554)->duration; break;
        }
        if (alpha != 0) {
            gDPSetEnvColor(D_800D0510++, red, green, blue, alpha);
            gSPDisplayList(D_800D0510++, D_800872D8);
        }
        if (((StageContextRecord *)(u32)D_800D0554)->fadeMode != 1) {
            ((StageContextRecord *)(u32)D_800D0554)->progress++;
            if (((StageContextRecord *)(u32)D_800D0554)->progress == ((StageContextRecord *)(u32)D_800D0554)->duration) {
                if (((StageContextRecord *)(u32)D_800D0554)->fadeMode == 2) { ((StageContextRecord *)(u32)D_800D0554)->fadeMode = 0; } else { ((StageContextRecord *)(u32)D_800D0554)->fadeMode = 1; }
            }
        }
    }
}

s32 StageFade_Start(s32 duration) {
    s32 result = 0;
    s32 one = 1;
    StageContextRecord *fade = (StageContextRecord *)(u32)D_800D0554;
    s32 mode;
    if (fade != 0) {
        mode = fade->fadeMode;
        if (one == mode || mode == 0) {
            if (one == mode) { fade->fadeMode = 2; } else { fade->fadeMode = 3; }
            ((StageContextRecord *)(u32)D_800D0554)->progress = 0;
            ((StageContextRecord *)(u32)D_800D0554)->duration = duration;
            result = 1;
        }
    }
    return result;
}

s32 StageFade_StartFromOpaque(s32 duration) {
    s32 result = 0;
    if ((D_800D0554 != 0) && (((StageContextRecord *)(u32)D_800D0554)->fadeMode == 1)) {
        result = StageFade_Start(duration);
    }
    return result;
}

s32 StageFade_StartFromTransparent(s32 duration) {
    s32 var_v1;

    var_v1 = 0;
    if ((D_800D0554 != 0) && (((StageContextRecord *)(u32)D_800D0554)->fadeMode == 0)) {
        var_v1 = StageFade_Start(duration);
    }
    return var_v1;
}

void StageFade_SetMode(s32 arg0) {
    if (D_800D0554 != 0) {
        ((StageContextRecord *)(u32)D_800D0554)->fadeMode = arg0;
        ((StageContextRecord *)(u32)D_800D0554)->progress = 0;
        ((StageContextRecord *)(u32)D_800D0554)->duration = 0;
    }
}

void Profiler_SetDisplayModes(s32 arg0, s32 arg1) { extern s32 D_80087230; extern s32 D_80087234; if ((u32)arg0 < 3) D_80087230 = arg0; if ((u32)arg1 < 2) D_80087234 = arg1; }

void Gfx_SetDefaultRenderState(void) {
    gDPPipeSync(D_800D0510++);
    gDPPipelineMode(D_800D0510++, G_PM_1PRIMITIVE);
    gDPSetTextureLOD(D_800D0510++, G_TL_TILE);
    gDPSetTextureLUT(D_800D0510++, G_TT_NONE);
    gDPSetTextureDetail(D_800D0510++, G_TD_CLAMP);
    gDPSetTexturePersp(D_800D0510++, G_TP_PERSP);
    gDPSetTextureFilter(D_800D0510++, G_TF_BILERP);
    gDPSetTextureConvert(D_800D0510++, G_TC_FILT);
    gDPSetCombineKey(D_800D0510++, G_CK_NONE);
    gDPSetAlphaCompare(D_800D0510++, G_AC_NONE);
    gDPSetColorDither(D_800D0510++, G_CD_MAGICSQ);
    gDPSetAlphaDither(D_800D0510++, G_AD_PATTERN);
    gDPSetCycleType(D_800D0510++, G_CYC_1CYCLE);
    gDPSetRenderMode(D_800D0510++, 0x0F0A4000, 0);
    gDPSetCombine(D_800D0510++, 0xFFFFFF, 0xFFFE793C);
    gDPPipeSync(D_800D0510++);
  }

void Gfx_SetDefaultGeometryState(void) {
    gSPClearGeometryMode(D_800D0510++, 0x3F0604);
    gSPSetGeometryMode(D_800D0510++, G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK);
    gSPTexture(D_800D0510++, 0, 0, 0, G_TX_RENDERTILE, G_OFF);
}

extern s32 func_8000339C(void);
extern void Memmap_SetSegmentMap(s32, s32, s32);
extern void Memmap_SetSegments(void *);
/* Resets the current image, segment 0 and the segment table, then emits the
 * default render and geometry state. Same as Stadium 1's
 * StageLoader_ResetGraphicsState. */
void StageLoader_ResetGraphicsState(void) {
    GfxImage_ResetCurrent();
    Memmap_SetSegmentMap(0, 0x80000000, func_8000339C());
    Memmap_SetSegments(&D_800D0510);
    Gfx_SetDefaultRenderState();
    Gfx_SetDefaultGeometryState();
}

extern s32 D_80087234;
extern u32 Gfx_AllocDisplayList(s32);
void StageLoader_SetupFrame(void) {
    GfxImage_SetRenderTarget(&D_800D0510, ((StageContextRecord *)(u32)D_800D0554)->images[((StageContextRecord *)(u32)D_800D0554)->currentImage]);
    guOrtho(&D_800D0558, 0.0f, 320.0f, 0.0f, 240.0f, -2.0f, 2.0f, 1.0f);
    Gfx_SetDefaultRenderState();
    Gfx_SetDefaultGeometryState();
    gSPMatrix(D_800D0510++, (u32)&D_80087238 & 0x1FFFFFFF, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gSPMatrix(D_800D0510++, (u32)&D_800D0558 & 0x1FFFFFFF, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
    gSPPerspNormalize(D_800D0510++, 0xFFFF);
    if (((StageContextRecord *)(u32)D_800D0554)->resolution == 1) {
        gSPViewport(D_800D0510++, (u32)&D_80087288 & 0x1FFFFFFF);
    } else {
        gSPViewport(D_800D0510++, (u32)&D_80087278 & 0x1FFFFFFF);
    }
    Gfx_SetScissorRect(&D_800D0510, 0, 0, ((StageContextRecord *)(u32)D_800D0554)->width, ((StageContextRecord *)(u32)D_800D0554)->height);
    StageFade_Update();
    if (D_80087230 != 0) { print_profiler_metrics(); }
    TextRenderer_FlushQueuedStrings(&D_800D0510, StageContext_IsHighResolution());
    if (D_80087230 != 0) { draw_profiler(D_80087230 - 1); }
    if (D_80087230 != 0) { if (D_80087234 != 0) { MainPool_DrawUsageBar(&D_800D0510); } }
    gDPFullSync(D_800D0510++);
    gSPEndDisplayList(D_800D0510++);
    Gfx_AllocDisplayList(0);
}

void StageLoader_SwapDisplayListAndReset(void) { Gfx_SwapDisplayListBuffer(); StageLoader_ResetGraphicsState(); }

void StageLoader_BeginFrame(void) {
    StageContextRecord *context;
    unk_D_800D0540 *request;
    StageLoader_SetupFrame();
    context = (StageContextRecord *)(u32)D_800D0554;
    request = (unk_D_800D0540 *)&D_800D0540;
    request->unk_00 = context->type;
    request->unk_01 = context->resolution;
    request->unk_02 = context->mode;
    request->unk_03 = context->currentImage;
    request->unk_0C = context->images[context->currentImage];
    Gfx_GetDisplayListRange((void **)&D_800D0544, &D_800D0548);
    ((StageContextRecord *)(u32)D_800D0554)->currentImage++;
    if (((StageContextRecord *)(u32)D_800D0554)->currentImage == ((StageContextRecord *)(u32)D_800D0554)->imageCount) {
        ((StageContextRecord *)(u32)D_800D0554)->currentImage = 0;
    }
}

/* Draws the background stage, then fills the stage's rectangle with its clear
 * color. Same as Stadium 1's StageLoader_FillFrame. */
void StageLoader_FillFrame(void) {
    BgStage_DrawFrame();
    gDPPipeSync(D_800D0510++);
    gDPSetCycleType(D_800D0510++, G_CYC_FILL);
    gDPSetRenderMode(D_800D0510++, G_RM_NOOP, G_RM_NOOP2);
    gDPSetAlphaCompare(D_800D0510++, G_AC_NONE);
    gDPSetFillColor(D_800D0510++, (((StageContextRecord *)(u32)D_800D0554)->clearColor << 16) | ((StageContextRecord *)(u32)D_800D0554)->clearColor);
    gDPFillRectangle(D_800D0510++, ((StageContextRecord *)(u32)D_800D0554)->left, ((StageContextRecord *)(u32)D_800D0554)->top, ((StageContextRecord *)(u32)D_800D0554)->right, ((StageContextRecord *)(u32)D_800D0554)->bottom);
    gDPPipeSync(D_800D0510++);
    gDPSetCycleType(D_800D0510++, G_CYC_1CYCLE);
}

StageContextRecord *StageContext_Allocate(s8 resolution, s8 mode, s8 imageCount, s8 depthFlag, s8 type, s32 allocate) {
    StageContextRecord *context;
    s32 index;
    s32 depth;
    context = (StageContextRecord *)(u32)main_pool_alloc(0x24, 0);
    if (context != 0) {
        if (resolution == 1) { context->width = 640; context->height = 480; }
        else { context->width = 320; context->height = 240; }
        context->fadeMode = 1;
        context->resolution = resolution;
        context->mode = mode;
        context->imageCount = imageCount;
        context->depthFlag = depthFlag;
        context->type = type;
        context->clearColor = Display_GetFramebufferClearColor();
        context->currentImage = 0;
        context->status = type;
        context->left = 0;
        context->right = context->width - 1;
        context->top = 0;
        context->bottom = context->height - 1;
        context->images[0] = 0;
        context->images[1] = 0;
        context->images[2] = 0;
        if (allocate != 0) {
            index = 0;
            while (index < context->imageCount) {
                context->images[index] = GfxImage_Allocate(0, 2, context->width, context->height, 1);
                index++;
            }
            if (context->depthFlag == 1) {
                depth = GfxImage_Allocate(0, 2, context->width, context->height, 0);
                index = 0;
                while (index < context->imageCount) {
                    GfxImage_AttachDepthBuffer((u8 *)(u32)context->images[index], (u8 *)(u32)depth);
                    index++;
                }
            }
        }
    }
    return context;
}


/* Returns the current stage context D_800D0554 (set by StageContext_Activate), 0 when none is active. Operation fully
 * determined by the body. UiPanelNode_Draw and Audio_FadeOutAllForStage read its fields. */
s32 StageContext_GetCurrent(void) {
    return D_800D0554;
}


u8 StageContext_GetFadeMode(void) {
    return ((StageContextRecord *)(u32)D_800D0554)->fadeMode;
}

void StageContext_SaveAndSwitch(void *arg0) {
    StageContextRecord *next = (StageContextRecord *)arg0;
    s8 temp_v0;

    next->fadeMode = ((StageContextRecord *)(u32)D_800D0554)->fadeMode;
    next->duration = ((StageContextRecord *)(u32)D_800D0554)->duration;
    next->progress = ((StageContextRecord *)(u32)D_800D0554)->progress;
    next->clearColor = ((StageContextRecord *)(u32)D_800D0554)->clearColor;
    temp_v0 = ((StageContextRecord *)(u32)D_800D0554)->currentImage;
    if (temp_v0 < next->imageCount) {
        next->currentImage = temp_v0;
    } else {
        next->currentImage = 0;
    }
    D_800D0554 = (s32) arg0;
}

extern void Display_ClearFramebufferLine(u16);
/* Makes `arg0` the current stage context, waits for the display, clears the
 * framebuffer to its clear color and starts a new display list. Same as
 * Stadium 1's StageContext_Activate. */
void StageContext_Activate(s32 arg0) {
    D_800D0554 = arg0;
    Audio_UpdateFrame();
    Display_QueueFramebufferRequest(0);
    Display_WaitForCompletion();
    ((StageContextRecord *)(u32)D_800D0554)->status = func_80002014();
    Display_ClearFramebufferLine(((StageContextRecord *)(u32)arg0)->clearColor);
    StageLoader_SwapDisplayListAndReset();
}

/* Draws one last cleared frame of the current stage context, waits two frames
 * and clears the current context. Same as Stadium 1's StageContext_Deactivate. */
void StageContext_Deactivate(void) {
    if (D_800D0554 != 0) {
        StageLoader_FillFrame();
        StageLoader_BeginFrame();
        Audio_UpdateFrame();
        Display_QueueFramebufferRequest((s32)&D_800D0540);
        Display_WaitForCompletion();
        ((StageContextRecord *)(u32)D_800D0554)->status = func_80002014();
        Display_WaitForFrames(2);
        D_800D0554 = 0;
    }
}

s32 Display_IsFrameReady();

void StageLoader_WaitForRetrace(void) {
    if (Display_IsFrameReady() == 0) {
        do {

        } while (Display_IsFrameReady() == 0);
    }
}

/* Emits the segment table into the current display list, like Stadium 1's
 * StageLoader_UpdateSegments (that name is taken by a minigame fragment's copy). */
void StageLoader_EmitSegments(void) { Memmap_SetSegments(&D_800D0510); }

/* Sends the frame's display list, waits for it and starts the next one.
 * Returns the stage's display status. Same as Stadium 1's BgStage_AdvanceFrame. */
s32 BgStage_AdvanceFrame(void) {
    StageLoader_BeginFrame();
    Audio_UpdateFrame();
    Display_QueueFramebufferRequest((s32)&D_800D0540);
    Display_WaitForCompletion();
    ((StageContextRecord *)(u32)D_800D0554)->status = func_80002014();
    StageLoader_SwapDisplayListAndReset();
    return ((StageContextRecord *)(u32)D_800D0554)->status;
}

/* Draws `frames` cleared frames of the current stage. Same as Stadium 1's
 * StageLoader_RunFrames. */
void StageLoader_RunFrames(s32 frames) {
    s32 *request;
    while (frames-- > 0) {
        request = &D_800D0540;
        StageLoader_FillFrame();
        StageLoader_BeginFrame();
        Audio_UpdateFrame();
        Display_QueueFramebufferRequest((s32)request);
        Display_WaitForCompletion();
        ((StageContextRecord *)(u32)D_800D0554)->status = func_80002014();
        StageLoader_SwapDisplayListAndReset();
    }
}

s32 BgStage_RunUntilCondition(u32 frames, s32 (*callback)(s32)) {
    s32 result = 0;
    if (frames == 0) {
        do {
            result = callback(((StageContextRecord *)(u32)D_800D0554)->fadeMode);
            BgStage_AdvanceFrame();
        } while (result == 0);
    } else {
        while (frames-- > 0) {
            result = callback(((StageContextRecord *)(u32)D_800D0554)->fadeMode);
            BgStage_AdvanceFrame();
            if (result != 0) break;
        }
    }
    return result;
}

s32 BgStage_WaitForCondition(s32 (*callback)(s32), s32 opaqueFrames, s32 transparentFrames) {
    s32 result = 0;
    s32 active = 1;
    s32 value;
    StageFade_StartFromOpaque(opaqueFrames);
    while (active) {
        value = callback(((StageContextRecord *)(u32)D_800D0554)->fadeMode);
        if (result == 0) {
            if (value != 0) {
                result = value;
                StageFade_StartFromTransparent(transparentFrames);
            }
        } else {
            if (((StageContextRecord *)(u32)D_800D0554)->fadeMode == 1) active = 0;
        }
        BgStage_AdvanceFrame();
    }
    return result;
}

void StageContext_SetClearColor(u16 arg0) {
    if (D_800D0554 != 0) {
        ((StageContextRecord *)(u32)D_800D0554)->clearColor = arg0 | 1;
        Display_ClearFramebufferLine(arg0);
    }
}

void BgStage_DrawFrame(void) {
    StageContextRecord *context = (StageContextRecord *)(u32)D_800D0554;
    if (context != 0) {
        GfxImage_SetRenderTarget(&D_800D0510, context->images[context->currentImage]);
        gDPSetCycleType(D_800D0510++, G_CYC_1CYCLE);
    }
}

s32 StageContext_GetCurrentImage(void) {
    s32 result = 0;
    if (D_800D0554 != 0) {
        StageContextRecord *p = (StageContextRecord *)(u32)D_800D0554;
        result = p->images[p->currentImage];
    }
    return result;
}

/*
 * Returns the status field of the StageContextRecord at D_800D0554, or 0 when the pointer is NULL.
 * PC port note (xcheck.c) says the game scales animations and timers by the retrace count through this function;
 * the body here reads the StageContextRecord status field.
 * Called by func_816092FC (//@src/fragments/menu_widget_library/fragment11_D9DE0.c), func_818006B4
 * (//@src/fragments/menu_ui_support/fragment4_AE600.c), func_82403F10 (//@src/fragments/my_room/fragment13_EEC50.c),
 * func_86006D64 (//@src/fragments/hitmontop_game/fragment47_24AE60.c), func_8600B100 and
 * func_8600B328 (//@src/fragments/hitmontop_game/fragment47_2507E0.c), func_87C018C8
 * (//@src/fragments/minigame_actor_framework/fragment48_257730.c) and func_87C03574 (//@src/fragments/minigame_actor_framework/fragment48_258D80.c).
 */
s32 func_80008970(void) { s32 value = 0; if (D_800D0554 != 0) { value = ((StageContextRecord *)(u32)D_800D0554)->status; } return value; }

s32 StageContext_IsHighResolution(void) { extern s32 D_800D0554; s32 value = 0; if (D_800D0554 != 0) { value = ((StageContextRecord *)(u32)D_800D0554)->resolution == 1; } return value; }
