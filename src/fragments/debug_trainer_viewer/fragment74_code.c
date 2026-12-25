#include "global.h"
#include "controller.h"
#include "fragment74.h"
#include "4CC20.h"
#include "65820.h"
#include "78D0.h"
#include "7A50.h"
#include "3280.h"
#include "4420.h"
#include "47580.h"
#include "8470.h"
extern void _bzero(void *, s32);


// The initializer and fragment loader clear this complete runtime block.
// The image view starts 24 bytes after its context and halfword state.
static F74RuntimeState sRuntimeState;

/* mkdraft:func_8F600020 begin */


void func_8F600020(s32 arg0) {
    struct InputState { u8 unk_00[40]; s32 unk_28; };
    s16 *field_04;
    s32 source_address;
    s16 *field_08;
    s16 *field_0e;
    s16 *field_10;
    s16 *field_12;
    s16 *field_14;
    s16 *field_16;
    field_04 = &sRuntimeState.prefix.unk_04;
    field_08 = &sRuntimeState.unk_08[0];
    field_0e = &sRuntimeState.unk_08[3];
    field_10 = &sRuntimeState.unk_10[0];
    field_12 = &sRuntimeState.unk_10[1];
    field_14 = &sRuntimeState.unk_10[2];
    field_16 = &sRuntimeState.unk_10[3];
    source_address = ((struct InputState *)arg0)->unk_28;
    _bzero(&sRuntimeState, sizeof(sRuntimeState));
    sRuntimeState.prefix.context = arg0;
    *field_04 = 1;
    *field_08 = 1;
    *field_0e = 1;
    *field_10 = -1;
    *field_12 = -1;
    *field_14 = *(s32 *)((u8 *)(u32)source_address + 12);
    *field_16 = 0;
}
/* mkdraft:func_8F600020 end */

void func_8F60009C(s16 *arg0, s32 arg1, s32 arg2) {
    arg0[0] = arg1;
    arg0[1] = arg2;
    if (D_8F600BFE == 0) {
        arg0[0] = arg0[0] / 2;
        arg0[1] = arg0[1] / 2;
    }
}

extern void Gfx_LoadTextureBlock(u8*, u8, u8, u16, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void GfxRect_DrawTextured(s16, s16, s16, s16, s16, s16, s16, s16, s32);
void func_8F6000EC(s32 x, s32 y, u8* image) {
    u8* pixels;
    s32 offset;
    s32 currentY;
    s32 currentX;

    if (image != NULL) {
        /* This setup grouping preserves IDO's matched prologue schedule. */
        currentX = (s16)x; pixels = Texture_GetData(image); for (offset = 0, currentY = y; offset < 128; offset += 64) {
            Gfx_LoadTextureBlock(pixels, image[4], image[5], *(u16*)image, 32, 1, 0, 2, 2, 0, 0, 0, 0);
            GfxRect_DrawTextured((s16)currentX, (s16)currentY, (s16)(*(u16*)image * 2), 64, 0, 0, 512, 512, 0);
            pixels += 0x1000;
            currentY += 64;
        }
    }
}

void func_8F6001FC(void) {
    Gfx* packet;
    s16 coordinates[2];

    packet = D_800D0510++;
    gSPDisplayList(packet, D_80094E38);
    if (D_8F600BFE == 1) {
        func_8F6000EC(172, 240, D_8F600C08);
    }
    func_8F60009C(coordinates, 340, 240);
    Texture_Draw(coordinates[0], coordinates[1], (s32)D_8F600C08, 0, 0);
}

void func_8F60028C(void) {
    s32 i;
    s32 y;
    s16* label;
    s16 coordinates[2];
    s16* mode;
    s32 font;

    Font_ResetDrawState();
    mode = &D_8F600BFE;
    font = *mode == 1 ? 16 : 2;
    Font_SetActive(font, 0);
    Font_EnableTwoCycleTexturing();
    Font_SetEnvColor(255, 255, 255, 255);
    Font_SetPrimColor(0, 0, 255, 255);
    func_8F60009C(coordinates, 320, 40);
    Font_PrintfAligned(coordinates[0], coordinates[1], 1, Text_GetString(0x42, 10));
    Font_DisableTwoCycleTexturing();
    font = *mode == 1 ? 8 : 1;
    Font_SetActive(font, 0);
    for (i = 0, y = 70, label = D_8F600BC0; i < 3; i++, y += 22, label++) {
        if (i != D_8F600BF6) {
            Font_SetEnvColor(255, 255, 255, 255);
        } else {
            Font_SetEnvColor(255, 255, 0, 255);
        }
        func_8F60009C(coordinates, 320, y);
        Font_PrintfAligned(coordinates[0], coordinates[1], 2, Text_GetString(0x42, *label));
        switch (i) {
        case 0:
            Font_PrintfAligned(coordinates[0], coordinates[1], 0, Text_GetString(0x42, D_8F600BC8[D_8F600BF4]));
            break;
        case 1:
            Font_PrintfAligned(coordinates[0], coordinates[1], 0, D_8F600BD0, D_8F600BFA, D_8F600C04 - 1);
            break;
        case 2:
            Font_PrintfAligned(coordinates[0], coordinates[1], 0, D_8F600BDC, D_8F600BFC, D_8F600C06 - 1);
            break;
        }
    }
    Font_EndDraw();
}

void func_8F6004D4(void) {
    BgStage_DrawFrame();
    GfxImage_FillCurrent(&D_800D0510, 0x5295);
    func_8F6001FC();
    func_8F60028C();
    BgStage_AdvanceFrame();
}

extern void ResourceManager_LoadTrainerImage(u8 *, s32, s32);

// Archive header at the input state's +0x28: `data` is the payload base and each 16-byte entry
// from +0x10 holds that image's offset into it.

// When the reload flag (unk_08[0]) is set, clears it and, if the requested image (unk_08[1],
// unk_08[2]) differs from the loaded one (unk_10[0], unk_10[1]), loads it into the image view,
// records it as loaded and stores the first word of its decompressed 16-byte header in unk_10[3].
void func_8F60051C(void) {
    struct InputState { u8 unk_00[40]; F74Archive *unk_28; };
    s32 pad[1]; // FAKE: with pad2, gives the 0x30-byte frame and src at sp+0x20
    F74Archive *archive;
    struct F74Entry *entry;
    u8 *src;
    s32 pad2; // FAKE
    u8 *buf;
    F74RuntimeState *state = &sRuntimeState;

    archive = ((struct InputState *)sRuntimeState.prefix.context)->unk_28;
    if (sRuntimeState.unk_08[0] != 0) {
        state->unk_08[0] = 0;
        if (state->unk_10[0] != state->unk_08[1] || state->unk_10[1] != state->unk_08[2]) {
            entry = &archive->entries[state->unk_08[1]];
            src = archive->data + entry->offset;
            ResourceManager_LoadTrainerImage(state->image, state->unk_08[1], state->unk_08[2]);
            state->unk_10[0] = state->unk_08[1];
            state->unk_10[1] = state->unk_08[2];
            buf = (u8 *)main_pool_alloc(0x10, 1);
            if (buf != NULL) {
                Dma_ReadRomChunks(buf, src, src + 0x10, 0);
                state->unk_10[3] = *(s32 *)buf;
                main_pool_try_free((s32)buf);
            }
        }
    }
}

s32 func_8F600610(void) {
    s32 result = 0;
    s16 *sel = &sRuntimeState.prefix.unk_06;
    s16 *cur = &sRuntimeState.prefix.unk_04;
    s16 *mode = &sRuntimeState.unk_08[3];
    s16 *idx1 = &sRuntimeState.unk_08[1];
    s16 *idx2 = &sRuntimeState.unk_08[2];
    s16 *dirty = &sRuntimeState.unk_08[0];
    s16 *cnt1 = &sRuntimeState.unk_10[2];
    s16 *cnt2 = &sRuntimeState.unk_10[3];

    if (D_80087200->buttonsRepeat & 0x800) {
        (*sel)--;
        if (*sel < 0) {
            *sel = 0;
        }
    }
    if (D_80087200->buttonsRepeat & 0x400) {
        (*sel)++;
        if (*sel >= 3) {
            *sel = 2;
        }
    }
    switch (*sel) {
        case 0:
            if (D_80087200->buttonsRepeat & 0x200) {
                (*cur)--;
                if (*cur < 0) {
                    *cur = 0;
                }
            }
            if (D_80087200->buttonsRepeat & 0x100) {
                (*cur)++;
                if (*cur >= 2) {
                    *cur = 1;
                }
            }
            if (D_80087200->buttonsPressed & 0x8000) {
                if (*cur != *mode) {
                    *mode = *cur;
                    result = 2;
                }
            } else if (D_80087200->buttonsPressed & 0x4000) {
                result = 1;
            }
            break;
        case 1:
            if (D_80087200->buttonsRepeat & 0x200) {
                (*idx1)--;
                if (*idx1 < 0) {
                    *idx1 = *cnt1 - 1;
                }
            }
            if (D_80087200->buttonsRepeat & 0x100) {
                (*idx1)++;
                if (*idx1 >= *cnt1) {
                    *idx1 = 0;
                }
            }
            if (D_80087200->buttonsPressed & 0x8000) {
                *dirty = 1;
                *idx2 = 0;
            } else if (D_80087200->buttonsPressed & 0x4000) {
                result = 1;
            }
            break;
        case 2:
            if (D_80087200->buttonsRepeat & 0x200) {
                (*idx2)--;
                if (*idx2 < 0) {
                    *idx2 = *cnt2 - 1;
                }
            }
            if (D_80087200->buttonsRepeat & 0x100) {
                (*idx2)++;
                if (*idx2 >= *cnt2) {
                    *idx2 = 0;
                }
            }
            if (D_80087200->buttonsPressed & 0x8000) {
                *dirty = 1;
            } else if (D_80087200->buttonsPressed & 0x4000) {
                result = 1;
            }
            break;
    }
    return result;
}

s32 func_8F600948(s32 arg0) {
    s32 sp1C;
    s32 temp_v0;

    sp1C = arg0;
    switch (arg0) {
    case 0:
        if (StageContext_GetFadeMode() == 0) {
            sp1C = 1;
        }
        break;
    case 1:
        temp_v0 = func_8F600610();
        if (temp_v0 != 0) {
            if (temp_v0 == 1) {
                sp1C = 2;
            } else {
                sp1C = 3;
            }
            StageFade_StartFromTransparent(5);
        }
        break;
    case 2:
        if (StageContext_GetFadeMode() == 1) {
            sp1C = 4;
        }
        break;
    }
    return sp1C;
}

void func_8F6009F0(void) {
    s32 state = 0;
    s32 repeat;
    s32 running;
    s8* mode;

    mode = &D_8F600BFF;
    do {
        main_pool_push_state(0x64697370);
        StageContext_Activate(StageContext_Allocate(*mode, 0, 2, 0, 2, 1));
        StageLoader_RunFrames(2);
        StageFade_StartFromOpaque(5);
        do {
            Game_ReadInputs();
            func_8F60051C();
            func_8F6004D4();
            state = func_8F600948(state);

            switch (state) {
            case 3: running = 0; repeat = 1; state = 0; break;
            case 4: running = 0; repeat = 0; break;
            default: running = 1; repeat = 1; break;
            }
        } while (running);
        StageContext_Deactivate();
        main_pool_pop_state(0x64697370);
    } while (repeat);
}

extern void func_8004C4B0(s32);
extern void func_80047610(void);
extern void func_8004C398(void);
extern u8 D_1000000[];
extern u8 D_446E30[];
extern u8 D_447D00[];
s32 fragment74_main(s32 arg0, s32 arg1) {
    s32 sp1C;
    main_pool_push_state(0x54524E56);
    Gfx_InitDisplayListBuffers(0x10000, 0);
    sp1C = ResourceManager_Init(0x43);
    func_8004C4B0(0x42);
    Font_Init(0x3F, 0);
    Asset_LoadToSegment((((u32)&D_1000000) & 0x0F000000) >> 24, &D_446E30, &D_447D00, 0);
    func_8F600020(sp1C);
    func_8F6009F0();
    func_80047610();
    func_8004C398();
    Gfx_FreeDisplayListBuffers();
    main_pool_pop_state(0x54524E56);
    return 0;
}
