#include "global.h"
#include "44E70.h"
#include "47580.h"
#include "4EE50.h"
#include "audio_cue_dispatch.h"
#include "35D60.h"
#include "38A00.h"
#include "39C70.h"
#include "3A00.h"
#include "3D630.h"
#include "3FBE0.h"
#include "40600.h"
#include "3280.h"
#include "4F800.h"
#include "4CC20.h"
#include "7A50.h"
#include "fragment17.h"
#include "geo.h"
#include "controller.h"

// The constructor enumerates 100 rectangle names for each clipping buffer.

// AreaSelect_InitCursor initializes enabled in six consecutive 28-byte records.
// Loader-cleared transition record at 0x822106B0 (a .bss static, pinned in
// datamig_bss.ld; +0x20/+0x22 are cleared by AreaSelect_InitCursorModel). The scene's state machine
// value is at +2 (also read as sCursorFsmState); AreaSelect_UpdateCursorBounceRecover sets the 0x14/0x18
// scales and the 0x1E screen position when its zoom finishes.
typedef struct F17TransitionRecord {
    s16 unk_00;
    F17TransitionState transition;
    u16 unk_06;
    s16 unk_08;
    u8 unk_0A[0xA];
    f32 unk_14;
    f32 unk_18;
    s16 unk_1C;
    s16 unk_1E;
    s16 unk_20;
    s16 unk_22;
} F17TransitionRecord;
static F17TransitionRecord sCursorState;
extern s16 sCursorPosX, sCursorPosY;
extern void Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);

// Declarations shared with fragment17_1162A0.c (one object before the split).
extern Gfx *Gfx_AllocDisplayList(s32);

extern s32 StageContext_GetFadeMode(void);
extern s32 StageContext_GetFadeMode(void); extern void func_800086A4(s32); extern void StageFade_StartFromOpaque(s32); extern void func_80064D28(void); extern void AreaSelect_UpdateLandingEffects(void); extern void AreaSelect_UpdateSuspendPrompt(void); extern void AreaSelect_UpdateMessageWindowAnim(void); extern s32 AreaSelect_StepStateMachine(s32); extern void func_800548C4(void *); extern void func_80051D64(s32, s32); extern s32 sInitialRound2Toggle; extern u8 sOptionsSaveData[];
extern s32 StageFade_StartFromTransparent(s32);
extern s32 func_80054E10(s32);
extern s32 func_800562B8(s32);
extern s32 AreaSelect_OptionTextColorCb(s32, void *);
extern s32 AreaSelect_MessageWindowSlideCb(s32, void *);
extern u32 func_800060E8(void);

extern void BgStage_DrawFrame();
extern void StageContext_SetClearColor(u16);
extern void func_80006F70(Gfx **, s16, s16, s16, s16);
extern void func_80008648();
extern void func_800225C4(s32);
extern void func_8003CD84(void);
extern void func_800459AC(s32, s32, s32, u32, u32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_8004E308(s32, s32 (*)(s32, void *), s32);
extern void func_8005487C(u8 *);
extern void func_81600F0C(void *, s32, s32, s32, s32);
extern void AreaSelect_InitFadeState(void);
extern void AreaSelect_StartConfirmBurst(s16, s16, u8 *, u8 *);
/* Initializes the Ditto cursor shadow (idx 0, bank 0xC6:0) and sprite (idx 1, bank 0xC5:0) models and sets up sCursorState (starts at y = -32 waiting to drop if fresh entry, else idle at initial area). */
s32 AreaSelect_InitCursorModel(void *arg0) {
    F17TransitionRecord *rec = &sCursorState;
    s32 idx = *(s32 *)((u8 *)arg0 + 0x14);
    Fragment17ChoiceEntry *e;

    if (idx == 0) {
        rec->transition.unk_02 = 0;
        rec->unk_06 = 0;
        if (rec->unk_00 < 0) {
            rec->transition.state = 0;
            rec->unk_08 = 1;
        } else {
            rec->transition.state = 3;
            rec->unk_08 = rec->unk_00;
        }
        *(s16 *)&rec->unk_0A[0] = -1;
        *(s16 *)&rec->unk_0A[4] = 0;
        *(s16 *)&rec->unk_0A[6] = 0;
        rec->unk_14 = 0.75f;
        rec->unk_18 = 0.75f;
        e = &sAreaCursorEntries[rec->unk_08];
        if (*(s32 *)((u8 *)e + 8) != 0) {
            rec->unk_06 |= 1;
        } else {
            rec->unk_06 &= ~1;
        }
        (&sCursorPosX)[0] = *(s16 *)((u8 *)e + 0xC);
        if (rec->unk_00 < 0) {
            (&sCursorPosX)[1] = -0x20;
        } else {
            (&sCursorPosX)[1] = *(s16 *)((u8 *)e + 0xE);
        }
        rec->unk_20 = 0;
        rec->unk_22 = 0;
    }
    *(s32 *)((u8 *)arg0 + 0x16C) = func_8004C990(sCursorTextureIds[idx][0], sCursorTextureIds[idx][1]);
}

// Moves the menu selection (sCursorState.unk_08) in direction arg0 and starts the
// transition when it changes. Writing the record through a local pointer gives retail's
// per-access `lui` (shared for the +2/+4 pair) instead of a hoisted base register.
/* Moves selection in direction 0..3 (U/D/L/R) using sAreaCursorEntries neighbors, starts the 5-frame lerp (state 4), and plays SFX 0x34 or 1. Contains an original bug: case 3 (Right) checks the left neighbor's enabled flag instead of the right neighbor's. */
void AreaSelect_MoveCursorSelection(s32 arg0) {
    s16 prev = sCursorSelectedArea;
    Fragment17ChoiceEntry *cur = &sAreaCursorEntries[sCursorSelectedArea];
    Fragment17ChoiceEntry *nw;
    s16 n;
    F17TransitionRecord *rec = &sCursorState;

    switch (arg0) {
    case 0:
        n = *(s16 *)((u8 *)cur + 0x14);
        if (n >= 0 && sAreaCursorEntries[n].enabled != 0) {
            rec->unk_08 = n;
        }
        break;
    case 1:
        n = *(s16 *)((u8 *)cur + 0x16);
        if (n >= 0 && sAreaCursorEntries[n].enabled != 0) {
            rec->unk_08 = n;
        }
        break;
    case 2:
        n = *(s16 *)((u8 *)cur + 0x18);
        if (n >= 0 && sAreaCursorEntries[n].enabled != 0) {
            rec->unk_08 = n;
        }
        break;
    case 3:
        n = *(s16 *)((u8 *)cur + 0x1A);
        // //!bug: checks the left neighbor (+0x18) instead of the right neighbor `n` (+0x1A).
        if (n >= 0 && sAreaCursorEntries[*(s16 *)((u8 *)cur + 0x18)].enabled != 0) {
            rec->unk_08 = n;
        }
        break;
    }
    if (prev != rec->unk_08) {
        nw = &sAreaCursorEntries[rec->unk_08];
        rec->transition.state = 4;
        rec->transition.unk_02 = 0;
        if (*(s32 *)((u8 *)nw + 8) == 0) {
            rec->unk_06 &= ~1;
        } else {
            rec->unk_06 |= 1;
        }
        *(unk_func_8220AC64_pair *)&sCursorLerpStart = *(unk_func_8220AC64_pair *)&sCursorPosX;
        if (*(s32 *)((u8 *)cur + 4) != 0 || *(s32 *)((u8 *)nw + 4) != 0) {
            func_800226C0(0x34);
        } else {
            func_800226C0(1);
        }
    }
}

/* Returns 1.5f - scaleY to compute the volume-preserving squash-and-stretch horizontal scale centered around 0.75f. */
f32 AreaSelect_CalcComplementScale(f32 arg0) {
    return 1.5f - arg0;
}

extern void AreaSelect_SpawnLandingEffect(s32, s32);
/* Cursor state 1: drops the Ditto cursor from y = -32 under gravity (frame^2 * 3.0f) down to the floor, squashing it on impact, spawning the landing ring, and playing SFX 0x36. */
void AreaSelect_UpdateCursorDropIn(void) {
    s32 pad[5]; // FAKE: places the `done` spill at 0x18 in the 0x38 frame
    F17TransitionState *transition;
    F17TransitionRecord *record;
    s32 done;
    s16 *state;
    f32 frame;
    f32 position;
    f32 limit;
    f32 width;
    f32 scale;

    transition = &sCursorState.transition;
    record = &sCursorState;
    state = (s16 *)sCursorStateAlias;
    state[2]++;
    done = 0;
    frame = state[2];
    scale = frame * sCursorDropAccel;
    width = 35.0f;
    limit = 320.0f + width;
    position = frame * scale + -32.0f;
    scale = limit - width * 0.4f;
    if (position > scale) {
        position = scale;
        done = 1;
    }
    record->unk_1E = (position > 0.0f ? 0.5f : -0.5f) + position;
    // Clamped directly in the record: uopt keeps unk_18 in a register and writes
    // it back in the call's delay slot.
    record->unk_18 = (limit - position) / 35.0f * 0.75f;
    if (record->unk_18 > 0.75f) {
        record->unk_18 = 0.75f;
    }
    record->unk_14 = AreaSelect_CalcComplementScale(record->unk_18);
    record->unk_20 = 0;
    record->unk_22 = 0;
    if (done) {
        transition->state = 2;
        transition->unk_02 = 0;
        AreaSelect_SpawnLandingEffect(record->unk_1C, record->unk_1E);
        func_800226C0(0x36);
    }
}

extern s16 sCursorTimer, sCursorBobAngle;
/* Cursor state 2: holds the squashed landing pose for 2 frames, then springs scaleY back from 0.30 to 0.75 over 5 frames before entering idle (state 3). */
void AreaSelect_UpdateCursorBounceRecover(void) {
    F17TransitionState *transition;
    f32 *scales;
    s32 done;
    s16 *state;
    f32 progress;
    f32 scale;
    f32 width;
    f32 position;
    F17TransitionRecord *record;
    transition = &sCursorState.transition;
    record = &sCursorState;
    scales = sCursorStateAlias;
    state = (s16 *)sCursorStateAlias;
    state[2]++;
    done = 0;
    if (state[2] >= 2) {
        width = sCursorTimer - 2;
        progress = width / 5.0f;
        if (progress >= 1.0f) {
            progress = 1.0f;
            done = 1;
        }
        scale = (0.6f * progress + 0.4f) * 0.75f;
        scales[6] = scale;
        scales[5] = AreaSelect_CalcComplementScale(scale);
        width = 35.0f;
        position = 320.0f + width - scales[6] * width;
        ((s16 *)scales)[15] = (position > 0.0f ? 0.5f : -0.5f) + position;
        if (done) {
            transition->state = 3;
            transition->unk_02 = 0;
            sCursorBobAngle = 0;
            scales[5] = 0.75f;
            record->unk_18 = 0.75f;
            record->unk_1E = 320;
        }
    }
}

// Idle animation and input for the transition menu: bobs the record's scale
// (state[6]/unk_14), sways the cursor (unk_1C/1E by unk_20/22) and handles A/B
// and the D-pad.
/* Cursor state 3: bobs and sways the Ditto cursor (+-10 px) while reading P1 input. A opens Battle Now! submenu (area 0, SFX 0xA3) or starts confirm wind-up (areas 1..5); B returns -2; D-pad calls MoveCursorSelection. */
void AreaSelect_UpdateCursorIdle(void) {
    s16 *state;
    f32 r;
    Fragment17ChoiceEntry *entry;
    s16 a;
    u16 btn;
    s32 pad; // FAKE
    s32 sel;
    f32 r2;
    F17TransitionRecord *rec;

    rec = &sCursorState;
    state = (s16 *)sCursorStateAlias;
    entry = &sAreaCursorEntries[state[4]];
    state[7] += 0x1800;
    ((f32 *)state)[6] = (D_80087E50[(u16)state[7] >> 4] * 0.20000005f + 1.0f) * 0.75f;
    r2 = AreaSelect_CalcComplementScale(((f32 *)state)[6]);
    a = *(s16 *)&rec->unk_0A[6] + 0x1000;
    rec->unk_14 = r2;
    r = D_80087E50[(u16)a >> 4] * 10.0f;
    *(s16 *)&rec->unk_0A[6] = a;
    if (!(rec->unk_06 & 1)) {
        r = 0 - r;
    }
    rec->unk_20 = (r > 0.0f ? 0.5f : -0.5f) + r;
    rec->unk_1C = *(s16 *)((u8 *)entry + 0xC) + rec->unk_20;
    r2 = D_80087E50[*(u16 *)&rec->unk_0A[6] >> 4] * 10.0f;
    rec->unk_22 = -(s32)(s16)(s32)((r2 > 0.0f ? 0.5f : -0.5f) + r2);
    rec->unk_1E = *(s16 *)((u8 *)entry + 0xE) + rec->unk_22;
    if (*(s16 *)&rec->unk_0A[0] == -1) {
        do { btn = *(u16 *)((u8 *)D_80087200 + 8); } while (0); // FAKE
        if (btn & 0x8000) {
            sel = 0;
            switch (rec->unk_08) {
                case 0:
                    *(s16 *)&rec->unk_0A[0] = rec->unk_08;
                    func_800226C0(0xA3);
                    break;
                case 1:
                    sel = 1;
                    func_800226C0(0x37);
                    break;
                case 2:
                    sel = 1;
                    func_800226C0(0x38);
                    break;
                default:
                    sel = 1;
                    func_800226C0(0x37);
                    break;
            }
            if (sel) {
                rec->transition.state = 5;
                rec->transition.unk_02 = 0;
                *(Vec2s *)&sCursorLerpStart = *(Vec2s *)&rec->unk_1C;
                rec->unk_14 = 0.75f;
                rec->unk_18 = 0.75f;
            }
        } else if (btn & 0x4000) {
            *(s16 *)&rec->unk_0A[0] = -2;
            func_800226C0(3);
        } else if (*(u16 *)((u8 *)D_80087200 + 0xC) & 0x800) {
            AreaSelect_MoveCursorSelection(0);
        } else if (*(u16 *)((u8 *)D_80087200 + 0xC) & 0x400) {
            AreaSelect_MoveCursorSelection(1);
        } else if (*(u16 *)((u8 *)D_80087200 + 0xC) & 0x200) {
            AreaSelect_MoveCursorSelection(2);
        } else if (*(u16 *)((u8 *)D_80087200 + 0xC) & 0x100) {
            AreaSelect_MoveCursorSelection(3);
        }
    }
}

extern s16 sCursorSwayAngle, sCursorLerpStart;
// Lerps the transition record's position (unk_1C/1E) from the saved start point
// sCursorLerpStart/D_822106D6 toward the entry's target over five frames. FAKE forms
// reproduce retail's load order: D_822106D6 is read through the record base
// (0x822106B0 + 0x26) so it stays after the unk_1C store.
/* Cursor state 4: linearly interpolates the Ditto cursor from sCursorLerpStart to the newly selected area's anchor over 5 frames, then returns to state 3. */
void AreaSelect_UpdateCursorMove(void) {
    s16 *state = (s16 *)sCursorStateAlias;
    s16 *entry;
    s16 *pt; // FAKE: second name for sCursorLerpStart
    F17TransitionRecord *zp = &sCursorState;
    F17TransitionRecord *rec = &sCursorState;
    f32 progress;
    f32 v;
    f32 v2;

    entry = (s16 *)&sAreaCursorEntries[state[4]];
    state[2]++;
    pt = &sCursorLerpStart;
    if (state[2] < 5) {
        progress = sCursorTimer / 5.0f;
        v = (entry[6] - ((Vec2s *)&sCursorLerpStart)->x) * progress + ((Vec2s *)pt)->x;
        zp->unk_1C = ((v > 0.0f) ? 0.5f : -0.5f) + v;
        v2 = *(s16 *)((u8 *)rec + 0x26) + (entry[7] - *(s16 *)((u8 *)rec + 0x26)) * progress;
        zp->unk_1E = ((v2 > 0.0f) ? 0.5f : -0.5f) + v2;
    } else {
        rec->transition.state = 3;
        rec->transition.unk_02 = 0;
        sCursorSwayAngle = 0;
        rec->unk_1C = entry[6];
        rec->unk_1E = entry[7];
    }
}

// Moves the transition record's position (unk_1C/1E) from sCursorLerpStart/D6 toward the
// selected entry's corner over five frames, then snaps it and starts state 6.
/* Cursor state 5: pulls the Ditto cursor back by (+-16, +16) over 5 frames as an anticipation wind-up before diving into the chosen gate or plate. */
void AreaSelect_UpdateCursorConfirmWindUp(void) {
    s16 *state = (s16 *)sCursorStateAlias;
    F17TransitionRecord *rec = &sCursorState;
    Fragment17ChoiceEntry *entry;
    s16 tx;
    f32 progress;
    f32 x;
    f32 y;

    entry = &sAreaCursorEntries[state[4]];
    state[2]++;
    if (((u16 *)state)[3] & 1) {
        tx = *(s16 *)&entry->unk_04[8] - 16;
    } else {
        tx = *(s16 *)&entry->unk_04[8] + 16;
    }
    if (sCursorTimer < 5) {
        progress = sCursorTimer / 5.0f;
        x = state[18] + (tx - state[18]) * progress;
        state[14] = (x > 0.0f ? 0.5f : -0.5f) + x;
        y = state[19] + (*(s16 *)&entry->unk_04[10] + 16 - state[19]) * progress;
        state[15] = (y > 0.0f ? 0.5f : -0.5f) + y;
        sCursorSwayX = (s32)((x > 0.0f ? 0.5f : -0.5f) + x) - state[18];
        sCursorSwayY = (s32)((y > 0.0f ? 0.5f : -0.5f) + y) - *(s16 *)&entry->unk_04[10];
    } else {
        rec->transition.state = 6;
        rec->transition.unk_02 = 0;
        rec->unk_1C = tx;
        rec->unk_1E = *(s16 *)&entry->unk_04[10] + 16;
        *(unk_func_8220AC64_pair *)&sCursorLerpStart = *(unk_func_8220AC64_pair *)&sCursorPosX;
    }
}

// Second half of the selection transition: lerps the record position toward the
// selected entry's rect, snaps it into state 7 on the fifth frame, then sets the
// zoom scale (C4/C8) from the remaining distance. The `x < 0` int literal makes
// IDO load a fresh 0.0f as retail does, and the (s32) round casts give retail's
// t-register rotation.
/* Cursor state 6: holds 5 frames, then darts into (x + exitOffset) over 5 frames while shrinking to 10% scale; commits confirmed result and transitions to state 7 (hidden). */
void AreaSelect_UpdateCursorConfirmEnter(void) {
    s16 *state = (s16 *)sCursorStateAlias;
    F17TransitionRecord *rec = &sCursorState;
    s16 *choice;
    f32 progress;
    f32 base;
    f32 target;
    f32 x;
    f32 y;
    f32 scale;
    f32 factor;
    s32 n;

    choice = (s16 *)&sAreaCursorEntries[state[4]];
    state[2]++;
    if (state[2] >= 5) {
        n = sCursorTimer - 5;
        progress = n / 5.0f;
        target = choice[8] + choice[6];
        base = state[18];
        x = (target - base) * progress + base;
        state[14] = (x > 0.0f ? 0.5f : -0.5f) + x;
        y = state[19] + (choice[7] + choice[9] - state[19]) * progress;
        state[15] = (y > 0.0f ? 0.5f : -0.5f) + y;
        sCursorSwayX = (s32)((x > 0.0f ? 0.5f : -0.5f) + x) - state[18];
        sCursorSwayY = (s32)((y > 0.0f ? 0.5f : -0.5f) + y) - choice[7];
        if (n == 5) {
            rec->transition.state = 7;
            rec->transition.unk_02 = 0;
            rec->unk_1C = target;
            rec->unk_1E = choice[9] + choice[7];
            sCursorResult = rec->unk_08;
        }
        x = target - sCursorPosX; // distance left
        if (x < 0) {
            x = -x;
        }
        scale = (x / 40.0f + 0.4f) * 0.75f;
        if (scale > 0.75f) {
            scale = 0.75f;
        }
        rec->unk_14 = scale;
        base = AreaSelect_CalcComplementScale(scale);
        scale = sCursorScaleX;
        factor = 1.0f - 0.9f * progress;
        scale *= factor;
        sCursorScaleY = base * factor;
        rec->unk_14 = scale;
    }
}

/* Cursor state 7: zeroes scaleX and scaleY to keep the Ditto cursor hidden during the confirm burst, suspend prompt, and exit fade. */
void AreaSelect_UpdateCursorHidden(void) {
    sCursorStateAlias[5] = 0.0f;
    sCursorStateAlias[6] = 0.0f;
}

/* Dispatches the Ditto cursor FSM (sCursorState.state, 0..7) to the corresponding state updater each frame. */
s32 AreaSelect_StepCursorState(void) {
    switch (sCursorFsmState) {
        case 0:
            break;
        case 1:
            AreaSelect_UpdateCursorDropIn();
            break;
        case 2:
            AreaSelect_UpdateCursorBounceRecover();
            break;
        case 3:
            AreaSelect_UpdateCursorIdle();
            break;
        case 4:
            AreaSelect_UpdateCursorMove();
            break;
        case 5:
            AreaSelect_UpdateCursorConfirmWindUp();
            break;
        case 6:
            AreaSelect_UpdateCursorConfirmEnter();
            break;
        case 7:
            AreaSelect_UpdateCursorHidden();
            break;
    }
}

/* Updates the cursor floor shadow's position (x, swayY + 350) and shrinks its scale proportionally to height above y = 320. */
s32 AreaSelect_UpdateCursorShadowTransform(void *arg0) {
    s32 pad[4]; // FAKE: reserves the 0x38-byte frame, as in sibling AreaSelect_UpdateCursorSpriteTransform.
    f32 fade;
    f32 x;
    f32 y;

    fade = 1.0f - (f32)(320 - sCursorPosY) / 360.0f;
    if (fade < 0.001f) {
        fade = 0.0f;
    } else if (1.0f < fade) {
        fade = 1.0f;
    }
    x = sCursorScaleX * fade;
    y = sCursorScaleY * fade;
    if (sCursorFlags & 1) {
        x = 0.0f - x;
    }
    Vec3f_SetComponentsDuplicate((f32 *)((u8 *)arg0 + 0x24), (f32)sCursorPosX - 320.0f, 240.0f - (f32)(sCursorSwayY + 0x15E), -579.0f);
    Vec3f_SetComponentsDuplicate((f32 *)((u8 *)arg0 + 0x30), x, y, 1.0f);
}

// Sets the vectors at arg0 + 0x24 to the screen point (sCursorPosX, sCursorPosY) relative to the
// 640x480 center at depth -579, and at arg0 + 0x30 to (x, sCursorScaleY, 1), where x is
// sCursorStateAlias[5], negated when bit 0 of the halfword at sCursorStateAlias + 6 is set.
/* Updates the main Ditto cursor geo node's screen-relative position (x - 320, 240 - y, -579) and horizontal-flip scale (+-scaleX, scaleY, 1). */
s32 AreaSelect_UpdateCursorSpriteTransform(void *arg0) {
    s32 pad[4]; // FAKE: reserves the 0x30-byte frame; diff score 58 without it.
    f32 x;

    x = sCursorStateAlias[5];
    if (*(u16 *)((u8 *)sCursorStateAlias + 6) & 1) {
        x = 0.0f - x;
    }
    Vec3f_SetComponentsDuplicate((f32 *)((u8 *)arg0 + 0x24), sCursorPosX - 320.0f, 240.0f - sCursorPosY, -579.0f);
    Vec3f_SetComponentsDuplicate((f32 *)((u8 *)arg0 + 0x30), x, sCursorScaleY, 1.0f);
}

extern s32 AreaSelect_InitCursorModel(void *);
extern s32 AreaSelect_UpdateCursorShadowTransform(void *);
extern s32 AreaSelect_UpdateCursorSpriteTransform(void *);
/* Geo callback shared by the shadow (0) and cursor sprite (1). Mode 0 calls InitCursorModel; mode 2 steps the FSM (idx 0) and updates the respective transform. */
s32 AreaSelect_CursorGeoCb(s32 arg0, S1_unk_D_86002F58_004_000 *arg1) { s32 flag = ((s32)arg1->unk_000.unk_14); switch (arg0) { case 0: AreaSelect_InitCursorModel(arg1); break; case 2: if (flag == 0) { AreaSelect_StepCursorState(); AreaSelect_UpdateCursorShadowTransform(arg1); } else { AreaSelect_UpdateCursorSpriteTransform(arg1); } break; } return 0; }

/* Renders the 8-bit cursor shadow texture as a single centered strip with alpha fading out as the cursor rises above y = 320 (over 200 px). */
void AreaSelect_DrawCursorShadowSprite(s32 texture) {
    s32 alpha;
    s32 strip_count;
    Vtx *vertices;
    u8 *image;
    s32 width;
    s32 remaining_height;
    s32 index;
    s32 strip_height;
    s32 y;
    f32 fade;
    f32 alpha_value;
    f32 rounding;
    s32 left_x;
    s32 right_x;
    s32 pixel_offset;
    s16 bottom_y;
    s16 texture_t;

    strip_count = 1;
    vertices = (Vtx *)Gfx_AllocDisplayList(strip_count * 4 * sizeof(Vtx));
    width = ((Fragment17TextureHeader *)texture)->width;
    remaining_height = ((Fragment17TextureHeader *)texture)->height;
    y = remaining_height / 2;
    image = func_8004CA60((u8 *)texture);
    if (vertices != NULL) {
        fade = 1.0f - (f32)(320 - sCursorPosY) / 200.0f;
        if (fade < 0.001f) {
            fade = 0.0f;
        } else if (fade > 1.0f) {
            fade = 1.0f;
        }
        alpha_value = 255.0f * fade;
        if (alpha_value > 0.0f) {
            rounding = 0.5f;
        } else {
            rounding = -0.5f;
        }
        gSPDisplayList(D_800D0510++, sCursorSpriteGfx);
        alpha = (s32)(rounding + alpha_value);
        gDPSetEnvColor(D_800D0510++, 255, 255, 255, alpha);
        left_x = -(width / 2);
        right_x = left_x + width;
        for (index = 0; index < strip_count; index++) {
            if (remaining_height < 34) {
                strip_height = remaining_height;
            } else {
                strip_height = 34;
            }
            pixel_offset = index * (width * 34);
            texture_t = strip_height << 5;
            bottom_y = y - strip_height;
            Gfx_SetVertexAttributes(vertices, (s16)left_x, (s16)y, 0, 0, 0, 255, 255, 255, 255);
            Gfx_SetVertexAttributes(vertices + 1, (s16)left_x, bottom_y, 0, 0, strip_height << 5, 255, 255, 255, 255);
            Gfx_SetVertexAttributes(vertices + 2, (s16)right_x, bottom_y, 0, (s16)(width << 5), texture_t, 255, 255, 255, 255);
            Gfx_SetVertexAttributes(vertices + 3, (s16)right_x, (s16)y, 0, (s16)(width << 5), 0, 255, 255, 255, 255);
            func_800459AC((s32)(image + pixel_offset), ((Fragment17TextureHeader *)texture)->format,
                          ((Fragment17TextureHeader *)texture)->size, width, strip_height,
                          1, 0, 2, 2, 0, 0, 0, 0);
            gSPVertex(D_800D0510++, vertices, 4, 0);
            gSP2Triangles(D_800D0510++, 0, 1, 2, 0, 0, 2, 3, 0);
            vertices += 4;
            y -= strip_height;
            remaining_height -= strip_height;
        }
    }
}

/* Geo draw callback (mode 5) for the cursor shadow model; invokes AreaSelect_DrawCursorShadowSprite. */
s32 AreaSelect_CursorShadowDrawCb(s32 arg0, s32 arg1) {
    if ((arg0 != 0) && (arg0 == 5) && (sCursorShadowTexture != 0)) {
        AreaSelect_DrawCursorShadowSprite(sCursorShadowTexture);
        GeoRender_ApplyMaterialState();
    }
    return 0;
}

/* Renders the 16-bit pink Ditto cursor texture in 3 horizontal strips (max 24 rows each), darkening its env brightness as y moves higher above y = 320 (over 360 px). */
void AreaSelect_DrawCursorSprite(s32 texture) {
    s32 intensity;
    Vtx *vertices;
    s32 width;
    s32 remaining_height;
    u8 *image;
    s32 index;
    s32 y;
    s32 strip_height;
    f32 fade;
    f32 intensity_value;
    f32 rounding;
    s32 left_x;
    s32 right_x;
    s16 bottom_y;
    s16 texture_t;

    vertices = (Vtx *)Gfx_AllocDisplayList(3 * 4 * sizeof(Vtx));
    width = ((Fragment17TextureHeader *)texture)->width;
    remaining_height = ((Fragment17TextureHeader *)texture)->height;
    y = remaining_height / 2;
    image = func_8004CA60((u8 *)texture);
    if (vertices != NULL) {
        fade = 1.0f - (f32)(320 - sCursorPosY) / 360.0f;
        if (fade < 0.001f) {
            fade = 0.0f;
        } else if (fade > 1.0f) {
            fade = 1.0f;
        }
        intensity_value = 255.0f * fade;
        if (intensity_value > 0.0f) {
            rounding = 0.5f;
        } else {
            rounding = -0.5f;
        }
        gSPDisplayList(D_800D0510++, sCursorSpriteGfx);
        intensity = (s32)(rounding + intensity_value);
        gDPSetEnvColor(D_800D0510++, intensity, intensity, intensity, 255);
        left_x = -(width / 2);
        right_x = left_x + width;
        for (index = 0; index < 3; index++) {
            if (remaining_height < 24) {
                strip_height = remaining_height;
            } else {
                strip_height = 24;
            }
            texture_t = strip_height << 5;
            bottom_y = y - strip_height;
            Gfx_SetVertexAttributes(vertices, (s16)left_x, (s16)y, 0, 0, 0, 255, 255, 255, 255);
            Gfx_SetVertexAttributes(vertices + 1, (s16)left_x, bottom_y, 0, 0, strip_height << 5, 255, 255, 255, 255);
            Gfx_SetVertexAttributes(vertices + 2, (s16)right_x, bottom_y, 0, (s16)(width << 5), texture_t, 255, 255, 255, 255);
            Gfx_SetVertexAttributes(vertices + 3, (s16)right_x, (s16)y, 0, (s16)(width << 5), 0, 255, 255, 255, 255);
            func_800459AC((s32)(image + index * (width * 48)), ((Fragment17TextureHeader *)texture)->format,
                          ((Fragment17TextureHeader *)texture)->size, width, strip_height,
                          1, 0, 2, 2, 0, 0, 0, 0);
            gSPVertex(D_800D0510++, vertices, 4, 0);
            gSP2Triangles(D_800D0510++, 0, 1, 2, 0, 0, 2, 3, 0);
            vertices += 4;
            y -= strip_height;
            remaining_height -= strip_height;
        }
    }
}

/* Geo draw callback (mode 5) for the main Ditto cursor model; invokes AreaSelect_DrawCursorSprite. */
s32 AreaSelect_CursorSpriteDrawCb(s32 arg0, s32 arg1) {
    if ((arg0 != 0) && (arg0 == 5) && (sCursorSpriteTexture != 0)) {
        AreaSelect_DrawCursorSprite(sCursorSpriteTexture);
        GeoRender_ApplyMaterialState();
    }
    return 0;
}

extern Fragment17TransitionModelRecord sCursorModels[];
/* Enables choices 0..4, sets choice 5 (Mobile Stadium) enabled = arg1, clamps initial selection, and builds both cursor geo models. */
void AreaSelect_InitCursor(s32 arg0, s32 arg1) {
    s32 index;
    struct S1_MemoryBlock *pool;
    Fragment17TransitionModelRecord *record;
    Fragment17TransitionModelRecord *entry;
    Fragment17ChoiceEntry *choice;
    s16 *selection;

    selection = (s16 *)sCursorStateAlias;
    for (index = 0; index < 6; index++) {
        choice = &sAreaCursorEntries[index];
        if (index == 5) {
            choice->enabled = arg1;
        } else {
            choice->enabled = 1;
        }
    }
    *selection = arg0;
    do {
        choice = &sAreaCursorEntries[*selection];
        if (choice->enabled != 0) {
            break;
        }
        if (*selection > 0) {
            --*selection;
        }
    } while (*selection > 0);
    pool = (struct S1_MemoryBlock *)MainPool_AllocState(main_pool_get_available(), 0);
    for (index = 0; index < 2; index++) {
        entry = &sCursorModels[index];
        entry->layout = process_geo_layout(pool, sCursorGeoLayouts[index]);
    }
    MainPool_FinalizeAllocation(pool);
    for (index = 0; index < 2; index++) {
        record = &sCursorModels[index];
        func_8003F018((s32)record->model);
        func_80037E3C(record->model, AreaSelect_CursorGeoCb, (void *)index);
        func_8003F114(record->model, 0, -1, record->layout);
    }
}

/* mkdraft:AreaSelect_StartCursorDropIn begin */

/* Starts the cursor drop-in (state 0 -> 1, timer = 0) and returns 1 when transitioning from the waiting state. */
s32 AreaSelect_StartCursorDropIn(void) {
    F17TransitionState *state = &sCursorState.transition;
    s32 ret = 0;
    if (*(s16 *)(sDifficultyColor2Cache + 0x1A) == 0) {
        state->state = 1;
        state->unk_02 = 0;
        ret = 1;
    }
    return ret;
}
/* mkdraft:AreaSelect_StartCursorDropIn end */

/* Starts the confirm wind-up/dive (state 3 -> 5) from idle, saves start pos, resets scales to 0.75, clears result to -1, and plays SFX 57. */
s32 AreaSelect_StartCursorConfirm(void) {
    F17TransitionState *state = &sCursorState.transition;
    s32 result = 0;

    if (*(s16 *)(sDifficultyColor2Cache + 0x1A) == 3) {
        state->state = 5;
        state->unk_02 = 0;
        *(unk_func_8220AC64_pair *)&sCursorLerpStart = *(unk_func_8220AC64_pair *)&sCursorPosX;
        sCursorScaleX = 0.75f;
        sCursorScaleY = 0.75f;
        sCursorResult = -1;
        func_800226C0(57);
        result = 1;
    }
    return result;
}

/* Resets sCursorState.result (D_822106BA) to -1 so the player can continue browsing after canceling the Battle Now! submenu. */
void AreaSelect_ClearCursorResult(void) {
    sCursorResult = -1;
}

/* Returns sCursorState.result (confirmed area 0..5, -1 if browsing, or -2 if canceled with B). */
s32 AreaSelect_GetCursorResult(void) {
    return sCursorResult;
}

/* Returns the currently highlighted area index (0..5). */
s32 AreaSelect_GetSelectedArea(void) {
    return sCursorSelectedArea;
}

/* Copies the Ditto cursor's current (x, y) screen coordinates into out[0..1]. */
void AreaSelect_GetCursorPosition(s16 *arg0) {
    arg0[0] = sCursorPosX;
    arg0[1] = sCursorPosY;
}

/* Overrides sAreaCursorEntries[area].cursorPos (x, y) for area < 6. */
void AreaSelect_SetAreaCursorPosition(s32 arg0, void *arg1) {
    void *temp_v0;

    if (arg0 < 6) {
        temp_v0 = &sAreaCursorEntries[arg0];
        (*(s16 *)((u8 *)(temp_v0) + (0xC))) = (s16) (*(s16 *)((u8 *)(arg1) + (0)));
        (*(s16 *)((u8 *)(temp_v0) + (0xE))) = (s16) (*(s16 *)((u8 *)(arg1) + (2)));
    }
}

/* Reads sAreaCursorEntries[area].cursorPos (x, y) for area < 6. */
void AreaSelect_GetAreaCursorPosition(s32 arg0, void *arg1) {
    void *temp_v0;

    if (arg0 < 6) {
        temp_v0 = &sAreaCursorEntries[arg0];
        (*(s16 *)((u8 *)(arg1) + (0))) = (s16) (*(s16 *)((u8 *)(temp_v0) + (0xC)));
        (*(s16 *)((u8 *)(arg1) + (2))) = (s16) (*(s16 *)((u8 *)(temp_v0) + (0xE)));
    }
}

/* Overrides sAreaCursorEntries[area].exitOffset (dx, dy) for area < 6. */
void AreaSelect_SetAreaCursorOffset(s32 arg0, void *arg1) {
    void *temp_v0;

    if (arg0 < 6) {
        temp_v0 = &sAreaCursorEntries[arg0];
        (*(s16 *)((u8 *)(temp_v0) + (0x10))) = (s16) (*(s16 *)((u8 *)(arg1) + (0)));
        (*(s16 *)((u8 *)(temp_v0) + (0x12))) = (s16) (*(s16 *)((u8 *)(arg1) + (2)));
    }
}

/* Returns 1 if area (0..5) is one of the 3 Pokemon gates (0..2), else 0 (top-row buttons 3..5). */
s32 AreaSelect_GetAreaGateFlag(s32 arg0) {
    s32 result = 0;
    if ((arg0 >= 0) && (arg0 < 6)) {
        result = *(s32 *)(sAreaCursorGateFlags + (arg0 * 0x1C));
    }
    return result;
}

/* Returns 1 when sCursorState.state == 3 (idle/browsing); used to gate the C-Right Round 2 toggle so it only fires when stationary. */
s32 AreaSelect_IsCursorIdle(void) {
    return sCursorFsmState == 3;
}
