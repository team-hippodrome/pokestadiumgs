#include "global.h"
#include "fragment64.h"
#include "44E70.h"
#include "4CC20.h"
#include "4EE50.h"
#include "dp_intro.h"
#include "3A00.h"
#include "3280.h"
extern void _bzero(void *, s32);

void Fragment64_IncrementMatchingCounters(u8 *root, s32 slot) {
    s32 row;
    s32 kind;
    u8 *counter;
    u8 value;
    u8 *cursor;
    for (row = 0, cursor = root; row < 4; row++, cursor += 24) {
        if ((*(u16 *)(cursor + US_JP(0x21A6, 0x203E)) >> 15) != 0) {
            for (kind = 0; kind < 18; kind++) {
                if (D_87F113D0[kind] == (*(u8 **)(((Fragment64ModelSpan *)root)[row].bytes + slot * 4))[4]) {
                    counter = &((Fragment64CounterRow *)(root + US_JP(0x2194, 0x202C)))[row].counts[kind];
                    break;
                }
            }
            value = *counter;
            if (value < 255) {
                *counter = value + 1;
            } else {
                *counter = 255;
            }
        }
    }
}

void func_87F09870(s32 *arg0) { _bzero(arg0, 0x1C); *arg0 = 0; }

extern void Audio_PlayDefaultSound(u16);
void func_87F0989C(void *arg0) {
    (*(s32 *)((u8 *)(arg0) + (0))) = 1;
    (*(s32 *)((u8 *)(arg0) + (0x18))) = 0;
    (*(s32 *)((u8 *)(arg0) + (0x14))) = -0x100;
    (*(f32 *)((u8 *)(arg0) + (4))) = 160.0f;
    (*(f32 *)((u8 *)(arg0) + (0xC))) = 0.0f;
    (*(f32 *)((u8 *)(arg0) + (0x10))) = 0.0f;
    (*(f32 *)((u8 *)(arg0) + (8))) = 240.0f;
    Audio_PlayDefaultSound(0xCF11);
}

void Fragment64_AdvancePanelAnimation(Fragment64MotionState *state) {
    s32 mode;
    s32 frame;
    s32 angle;
    f32 phase;
    mode = state->mode;
    if (mode == 0) return;
    switch (mode) {
    case 1:
        state->velocity -= 1.470000029f;
        state->y += state->velocity;
        if (state->y < 108.0f) {
            state->frame = 0;
            state->y = 108.0f;
            state->mode = 2;
            Audio_PlayDefaultSound(0xCF10);
            return;
        }
    case 5:
        return;
    case 2:
        frame = state->frame;
        phase = (((f32)frame * 180.0f) / 7.0f) * 182.0416718f;
        if (phase >= 0.0f) angle = (s32)(phase + 0.5f);
        else angle = (s32)(phase - 0.5f);
        state->width = (1.0f - D_80088E50[(u16)angle >> 4]) * 90.0f;
        state->frame++;
        state->x = 160.0f - state->width * 0.5f;
        if (state->frame >= 8) {
            state->frame = 0;
            state->mode = 3;
        }
        if (state->frame == 3) {
            Audio_PlayDefaultSound(0xCF17);
            return;
        }
        break;
    case 3:
        frame = state->frame;
        state->color.a = (u32)(((f32)frame * 255.0f) / 8);
        state->frame++;
        if (state->frame >= 9) {
            state->frame = 0;
            state->mode = 5;
        }
        break;
    }
}

void Fragment64_DrawExpandingPanel(Fragment64MotionState *state) {
    F64TextureExtent *texture;
    if (state->mode != 0) {
        gSPDisplayList(D_800D0510++, D_80094E38);
        texture = (F64TextureExtent *)ResourceManager_GetTexture(444, 0);
        Texture_LoadBlock((u8 *)texture);
        GfxRect_DrawTextured(
            ((state->x >= 20.0f) ? (s32)(((state->x - 20.0f)) + 0.5f) : (s32)(((state->x - 20.0f)) - 0.5f)),
            ((state->y >= 0.0f) ? (s32)((state->y) + 0.5f) : (s32)((state->y) - 0.5f)),
            (((state->width + 20.0f) >= 0.0f) ? (s32)(((state->width + 20.0f)) + 0.5f) : (s32)(((state->width + 20.0f)) - 0.5f)),
            texture->height,
            0, 0, 1024, 1024, 0);
        GfxRect_DrawTextured(
            ((state->x >= 0.0f) ? (s32)((state->x) + 0.5f) : (s32)((state->x) - 0.5f)) + ((state->width >= 0.0f) ? (s32)((state->width) + 0.5f) : (s32)((state->width) - 0.5f)),
            ((state->y >= 0.0f) ? (s32)((state->y) + 0.5f) : (s32)((state->y) - 0.5f)),
            texture->width,
            texture->height,
            (texture->width - 1) << 5, 0, -1024, 1024, 0);
        gDPPipeSync(D_800D0510++);
        gDPSetCombineLERP(D_800D0510++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0,
                                      0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
        gDPSetPrimColor(D_800D0510++, 0, 0, state->color.r, state->color.g, state->color.b, state->color.a);
        Texture_Draw(70, 115, ResourceManager_GetTexture(445, 0), 0, 0);
        gSPDisplayList(D_800D0510++, D_80094F50);
    }
}

extern void func_87F0E390(u8 *, s32);
extern s32 UiScript_Load(s32);
extern void UiScript_LoadResources(u8 *, s32 *);

void func_87F09EBC(u8 *arg0, s32 arg1) {
    u8 *sp2C;
    s32 sp28;
    void *var_v1;

    func_87F0E390(arg0 + 0x58, arg1);
    *(s32 *)(arg0 + 0) = UiScript_Load(0x5D);
    if (*(s32 *)(arg0 + 0) != 0) {
        sp2C = MainPool_AllocState(main_pool_get_available(), 0);
        *(s32 *)(arg0 + 0x10) = UiScript_Build((s32)sp2C, *(s32 *)(arg0 + 0));
        MainPool_FinalizeAllocation(sp2C);
    }
    *(s32 *)(arg0 + 4) = UiScript_Load(0x5E);
    if (*(s32 *)(arg0 + 4) != 0) {
        sp2C = MainPool_AllocState(main_pool_get_available(), 0);
        *(s32 *)(arg0 + 0x14) = UiScript_Build((s32)sp2C, *(s32 *)(arg0 + 4));
        MainPool_FinalizeAllocation(sp2C);
    }
    *(s32 *)(arg0 + 8) = UiScript_Load(0x5F);
    if (*(s32 *)(arg0 + 8) != 0) {
        sp2C = MainPool_AllocState(main_pool_get_available(), 0);
        *(s32 *)(arg0 + 0x18) = UiScript_Build((s32)sp2C, *(s32 *)(arg0 + 8));
        MainPool_FinalizeAllocation(sp2C);
    }
    *(s32 *)(arg0 + 0xC) = UiScript_Load(0x60);
    if (*(s32 *)(arg0 + 0xC) != 0) {
        sp2C = MainPool_AllocState(main_pool_get_available(), 0);
        *(s32 *)(arg0 + 0x1C) = UiScript_Build((s32)sp2C, *(s32 *)(arg0 + 0xC));
        MainPool_FinalizeAllocation(sp2C);
    }
    UiScript_LoadResources((u8 *)*(s32 *)(arg0 + 0), &sp28);
    *(s32 *)(arg0 + 0x20) |= sp28;
    UiScript_LoadResources((u8 *)*(s32 *)(arg0 + 4), &sp28);
    *(s32 *)(arg0 + 0x20) |= sp28;
    UiScript_LoadResources((u8 *)*(s32 *)(arg0 + 8), &sp28);
    *(s32 *)(arg0 + 0x20) |= sp28;
    UiScript_LoadResources((u8 *)*(s32 *)(arg0 + 0xC), &sp28);
    *(s32 *)(arg0 + 0x20) |= sp28;
    ResourceManager_LoadTextureFile(444);
    ResourceManager_LoadTextureFile(445);
    var_v1 = *(void **)(arg0 + 0x10);
    *(s32 *)(arg0 + 0x38) = 0;
    *(void **)(arg0 + 0x24) = var_v1;
    *(s16 *)((u8 *)var_v1 + 0xA) = -0xF0;
    *(s32 *)(arg0 + 0x30) = 0;
    *(s32 *)(arg0 + 0x34) = 0;
    *(f32 *)(arg0 + 0x28) = -240.0f;
    *(f32 *)(arg0 + 0x2C) = 0.0f;
}
extern void func_87F0A688(TreeNode_80050428 *, s32, s32);
extern void Audio_PlaySoundWithDuration(u16, u8);
extern void Audio_PlayMusic(s32);
void Fragment64_StartPlayerPanel(Fragment64PanelState *state, u8 *root, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    s32 count;
    u8 enabled;
    enabled = root[US_JP(0x2182, 0x201A)];
    if (!(state->flags & 1)) {
        s32 active[4];
        s32 ids[4];
        //!bug: Retail's fourth selection overwrites ids[0]; the four-player model does not read chosen.
        s32 chosen[3];
        s32 i, j;
        state->flags |= 1;
        active[0] = (arg3 != 0);
        active[1] = (arg4 != 0);
        active[2] = (arg5 != 0);
        active[3] = (arg6 != 0);
        ids[0] = (enabled & 1) ? 5 : 1;
        ids[1] = (enabled & 2) ? 6 : 2;
        ids[2] = (enabled & 4) ? 7 : 3;
        ids[3] = (enabled & 8) ? 8 : 4;
        count = (arg3 != 0) + (arg4 != 0) + (arg5 != 0) + (arg6 != 0);
        for (i = 0; i < count; i++) {
            chosen[i] = 0;
            for (j = 0; j < 4; j++) {
                if (active[j] != 0) {
                    active[j] = 0;
                    chosen[i] = ids[j];
                    break;
                }
            }
        }
        switch (count) {
        case 0:
        case 4:
            state->model = state->default_model;
            break;
        case 1:
            state->model = state->model_one;
            func_87F0A688((TreeNode_80050428 *)state->model, 0x504C5F31, chosen[0]);
            break;
        case 2:
            state->model = state->model_two;
            func_87F0A688((TreeNode_80050428 *)state->model, 0x504C5F31, chosen[0]);
            func_87F0A688((TreeNode_80050428 *)state->model, 0x504C5F32, chosen[1]);
            break;
        case 3:
            state->model = state->model_three;
            func_87F0A688((TreeNode_80050428 *)state->model, 0x504C5F31, chosen[0]);
            func_87F0A688((TreeNode_80050428 *)state->model, 0x504C5F32, chosen[1]);
            func_87F0A688((TreeNode_80050428 *)state->model, 0x504C5F33, chosen[2]);
            break;
        }
        state->model->unk_0A = -240;
        state->wait_frames = 0;
        state->elapsed_frames = 0;
        state->y = -240.0f;
        state->velocity = 0.0f;
        if (root[US_JP(0x2180, 0x2018)] == 1) {
            ((Fragment64CounterRow *)(root + US_JP(0x2194, 0x202C)))[0].state.enabled = (arg3 != 0);
            ((Fragment64CounterRow *)(root + US_JP(0x2194, 0x202C)))[1].state.enabled = (arg4 != 0);
            ((Fragment64CounterRow *)(root + US_JP(0x2194, 0x202C)))[2].state.enabled = (arg5 != 0);
            ((Fragment64CounterRow *)(root + US_JP(0x2194, 0x202C)))[3].state.enabled = (arg6 != 0);
        }
        if (state->model != state->default_model) {
            Audio_PlayMusic(55);
            Audio_PlaySoundWithDuration(0xCA0F, 36);
        } else {
            Audio_PlayMusic(56);
            Audio_PlaySoundWithDuration(0x1E09, 40);
        }
        if ((root[US_JP(0x2180, 0x2018)] == 1) && (count != 1)) {
            state->flags |= 4;
            func_87F09870((s32 *)&state->panel);
        }
    }
}

s32 Fragment64_UpdateBounceAndConfirm(Fragment64PanelState *state) {
    Fragment64MotionState *panel;
    s32 done;
    u16 buttons;

    done = 0;
    buttons = func_87F0E610(state->input, (u8 *)Display_GetRefreshRate());
    if (state->flags & 1) {
        state->velocity += 58.80000305f / (f32)Display_GetRefreshRate();
        state->y += state->velocity;
        if (state->y > 0.0f) {
            state->y = 0.0f;

            state->velocity = state->velocity * -0.3000000119f;
            if (!(state->flags & 2) && (state->flags & 4)) {
                func_87F0989C(&state->panel);
            }
            state->flags |= 2;
        }
        panel = &state->panel;
        if (state->y >= 0.0f) {
            state->model->unk_0A = (s32)(state->y + 0.5f);
        } else {
            state->model->unk_0A = (s32)(state->y - 0.5f);
        }
        if (state->flags & 2) {
            state->elapsed_frames++;
            if (state->elapsed_frames == 120) Audio_PlayMusic(80);
            state->wait_frames++;
            if (state->wait_frames >= 61) {
                state->wait_frames = 60;
                if (buttons & 0x8000) {
                    done = 1;
                    state->flags = 0;
                }
                if (done == 1) {
                    Audio_PlayDefaultSound(0xCF02);
                    if (state->elapsed_frames < 120) Audio_PlayMusic(80);
                }
            }
        }
        Fragment64_AdvancePanelAnimation(panel);
    }
    return done;
}

extern void UiTree_Draw(s32);
void func_87F0A5BC(void *arg0) {
    UiTree_Draw(*(s32 *)((u8 *)arg0 + 0x24));
    Fragment64_DrawExpandingPanel((Fragment64MotionState *)((u8 *)arg0 + 0x3C));
}
