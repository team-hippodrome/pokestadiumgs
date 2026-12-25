#include "global.h"
#include "fragment66.h"
#include "4420.h"
#include "47580.h"
#include "4EE50.h"
#include "4F800.h"
#include "65820.h"
#include "78D0.h"
#include "7A50.h"
#include "dp_intro.h"
#include "39C70.h"
#include "3D630.h"
#include "44E70.h"
#include "3280.h"
#include "3A00.h"
#include "40600.h"
#include "4CC20.h"
#include "controller.h"

extern u8 D_1000000[];
/* Two six-word bounds records used by the event callbacks and renderer. */
static F66OutputBounds sFirstBounds;
static F66OutputBounds sSecondBounds;

static u8 sBoundsToViewGap[0x7D0];
static F66OwnedViewPrefix sOwnedView;
static u8 sViewToEventGap[0x2918];

#ifndef CC_CHECK
F66RecView;
#define F66_RECS ((F66RecView *)D_82E05968)
#else
#define F66_RECS ((F66RecView *)0)
#endif
#define F66_TIMERS ((F66Timer *)&D_82E07130)

s32 func_82E00020(s32 arg0, u8 *arg1) {
    s32 numerator = 5;
    s32 denominator = 6;
    s32 diff;

    switch (arg0) {
    case 0:
        D_82E07620[*(u32 *)(arg1 + 0x20)] = *(s16 *)(arg1 + 8);
        D_82E077B0[*(u32 *)(arg1 + 0x20)] = *(s16 *)(arg1 + 0xA);
        D_82E07940[*(u32 *)(arg1 + 0x20)] = *(u8 *)(arg1 + 0x28) - 0x80;
        D_82E07AD0[*(u32 *)(arg1 + 0x20)] = 0x80 - *(u8 *)(arg1 + 0x29);
        F66_TIMERS[*(u32 *)(arg1 + 0x20)].time = *(u8 *)(arg1 + 0x2B) + (*(u8 *)(arg1 + 0x2A) << 8);
        F66_RECS[*(u32 *)(arg1 + 0x20)].source = ((*(u8 *)(arg1 + 0x2E) << 8) + *(u8 *)(arg1 + 0x2F))
            - (*(u8 *)(arg1 + 0x2A) << 8) - *(u8 *)(arg1 + 0x2B);
        F66_TIMERS[*(u32 *)(arg1 + 0x20)].owner = arg1;
        if (D_82E05650 == 0) {
            F66_TIMERS[*(u32 *)(arg1 + 0x20)].time = (F66_TIMERS[*(u32 *)(arg1 + 0x20)].time * numerator) / denominator;
            F66_RECS[*(u32 *)(arg1 + 0x20)].source = (F66_RECS[*(u32 *)(arg1 + 0x20)].source * numerator) / denominator;
        }
        *(u16 *)(arg1 + 2) &= 0xFFFE;
        break;
    case 1:
        diff = D_82E07130 - F66_TIMERS[*(u32 *)(arg1 + 0x20)].time;
        if (diff < F66_RECS[*(u32 *)(arg1 + 0x20)].old) {
            if (D_82E05650 != 0) {
                *(s16 *)(arg1 + 8) = D_82E07620[*(u32 *)(arg1 + 0x20)] + (D_82E07940[*(u32 *)(arg1 + 0x20)] * diff) / 10;
                do { *(s16 *)(arg1 + 0xA) = D_82E077B0[*(u32 *)(arg1 + 0x20)] + (D_82E07AD0[*(u32 *)(arg1 + 0x20)] * diff) / 10; } while (0);
                break;
            }
            *(s16 *)(arg1 + 8) = D_82E07620[*(u32 *)(arg1 + 0x20)] + ((D_82E07940[*(u32 *)(arg1 + 0x20)] * diff * denominator) / numerator) / 10;
            *(s16 *)(arg1 + 0xA) = D_82E077B0[*(u32 *)(arg1 + 0x20)] + ((D_82E07AD0[*(u32 *)(arg1 + 0x20)] * diff * denominator) / numerator) / 10;
            break;
        }
        *(u16 *)(arg1 + 2) &= 0xFFFE;
        break;
    }
    return 0;
}

// Depends on the file's existing func_82E00020 declarations: F66RecView,
// F66Timer, D_82E05968, F66_RECS and F66_TIMERS (fragment66_code.c).

s32 func_82E0048C(s32 phase, u8 *memory) {
    s32 diff;
    s32 angle;
    s32 value;
    f32 ratio;

    if (phase != 0 && phase == 1) {
        diff = D_82E07130 - F66_TIMERS[*(u32 *)(memory + 0x20)].time;
        if (diff < F66_RECS[*(u32 *)(memory + 0x20)].x) {
            ratio = (180.0f * (f32)diff / (f32)(F66_RECS[*(u32 *)(memory + 0x20)].x - F66_RECS[*(u32 *)(memory + 0x20)].state) - 90.0f) * 182.0416718f;
            if (ratio >= 0.0f) {
                angle = (s32)(ratio + 0.5f);
            } else {
                angle = (s32)(ratio - 0.5f);
            }
            value = (s32)((D_80087E50[(angle & 0xFFFF) >> 4] * 0.5f + 0.5f) * 255.0f);
        } else if (diff < F66_RECS[*(u32 *)(memory + 0x20)].adjusted) {
            value = 0xFF;
        } else if (diff < F66_RECS[*(u32 *)(memory + 0x20)].old) {
            ratio = (180.0f * (f32)(diff - F66_RECS[*(u32 *)(memory + 0x20)].adjusted) / (f32)(F66_RECS[*(u32 *)(memory + 0x20)].old - F66_RECS[*(u32 *)(memory + 0x20)].adjusted) - 90.0f) * 182.0416718f;
            if (ratio >= 0.0f) {
                angle = (s32)(ratio + 0.5f);
            } else {
                angle = (s32)(ratio - 0.5f);
            }
            value = (s32)(255.0f - (D_80087E50[(angle & 0xFFFF) >> 4] * 0.5f + 0.5f) * 255.0f);
        } else {
            value = 0;
            *(u16 *)(memory + 2) &= 0xFFFE;
        }
        switch (*(u8 *)memory) {
        case 3:
            *(s32 *)(memory + 0x2C) = value | 0xFFFFFF00;
            break;
        case 4:
            *(u8 *)(memory + 0x2B) = value;
            *(u8 *)(memory + 0x2F) = value;
            break;
        }
    }
    return 0;
}

/* Same storage as D_82E06138 (aliases.ld), with the callback's coordinate view.
 * Keep the direct scalar store separate from the following structured accesses. */
extern F66ViewState D_82E06138_view;
s32 func_82E00700(s32 kind, u8* event) {
    switch (kind) {
    case 0:
        switch (*(u32*)(event + 0x20)) {
        case 0:
            D_82E06138.value = event[0x2B] + (event[0x2A] << 8);
            D_82E06138_view.x = *(s16*)(event + 8) - 160;
            D_82E06138_view.y = 120 - *(s16*)(event + 0xA);
            if (D_82E05650 == 0) {
                D_82E06138_view.value = (D_82E06138_view.value * 5) / 6;
            }
            *(u16*)(event + 2) &= 0xFFFE;
            break;
        case 1:
            D_82E06138_view.secondX = *(s16*)(event + 8) - 160;
            D_82E06138_view.secondY = 120 - *(s16*)(event + 0xA);
            *(u16*)(event + 2) &= 0xFFFE;
            break;
        }
        break;
    case 1:
        break;
    }
    return 0;
}

s32 func_82E007F0(s32 arg0, u8 *arg1) {
    switch (arg0) {
    case 0:
        D_82E075E4 = arg1[0x2B] + (arg1[0x2A] << 8);
        if (D_82E05650 == 0) {
            *(s32 *)((u8 *)&D_82E07130 + 0x4B4) = (*(s32 *)((u8 *)&D_82E07130 + 0x4B4) * 5) / 6;
        }
        *(u16 *)(arg1 + 2) &= ~1;
        break;
    case 1:
        break;
    }
    return 0;
}

/* mkdraft:func_82E00868 begin */
extern s32 D_82E05948;
extern s32 D_82E0594C;

/* Copy event bounds and dimensions, scaling by 5/6 in the alternate mode.
 * The loader clears the owned runtime records after consuming relocations. */
s32 func_82E00868(s32 kind, void *data) {
    s32 numerator = 5;
    s32 denominator = 6;
    u8 *event = data;
    s32 selector;

    switch (kind) {
    case 0:
        selector = *(s32 *)(event + 0x20);
        switch (selector) {
        case 0:
            sFirstBounds.left = 0;
            sFirstBounds.right = event[0x28];
            sFirstBounds.top = (event[0x2A] << 8) + event[0x2B] - event[0x29];
            sFirstBounds.bottom = event[0x2B] + (event[0x2A] << 8);
            sFirstBounds.dimensions.width = event[0x28];
            sFirstBounds.dimensions.height = event[0x29];
            if (D_82E05650 == 0) {
                sFirstBounds.right = (event[0x28] * numerator) / denominator;
                sFirstBounds.top = (((event[0x2A] << 8) + event[0x2B]) * numerator) / denominator - (event[0x29] * numerator / denominator);
                sFirstBounds.bottom = ((event[0x2B] + (event[0x2A] << 8)) * numerator) / denominator;
                sFirstBounds.dimensions.width = (event[0x28] * numerator) / denominator;
                sFirstBounds.dimensions.height = (event[0x29] * numerator) / denominator;
            }
            break;
        case 1:
            sSecondBounds.left = 0;
            sSecondBounds.right = event[0x28];
            sSecondBounds.top = (event[0x2A] << 8) + event[0x2B] - event[0x29];
            sSecondBounds.bottom = event[0x2B] + (event[0x2A] << 8);
            sSecondBounds.dimensions.width = event[0x28];
            sSecondBounds.dimensions.height = event[0x29];
            D_82E06144 = event[0x2B] + (event[0x2A] << 8);
            sOwnedView.dimensions[0] = event[0x2D] + (event[0x2C] << 8);
            sOwnedView.dimensions[1] = event[0x2F] + (event[0x2E] << 8);
            if (D_82E05650 == 0) {
                sSecondBounds.right = (event[0x28] * numerator) / denominator;
                sSecondBounds.top = (((event[0x2A] << 8) + event[0x2B]) * numerator) / denominator - (event[0x29] * numerator / denominator);
                sSecondBounds.bottom = ((event[0x2B] + (event[0x2A] << 8)) * numerator) / denominator;
                sSecondBounds.dimensions.width = (event[0x28] * numerator) / denominator;
                sSecondBounds.dimensions.height = (event[0x29] * numerator) / denominator;
                D_82E06144 = ((event[0x2B] + (event[0x2A] << 8)) * numerator) / denominator;
                sOwnedView.dimensions[0] = ((event[0x2D] + (event[0x2C] << 8)) * numerator) / denominator;
                sOwnedView.dimensions[1] = ((event[0x2F] + (event[0x2E] << 8)) * numerator) / denominator;
            }
            break;
        }
        *(u16 *)(event + 2) &= 0xFFFE;
        break;
    case 1:
        break;
    }
    return 0;
}
/* mkdraft:func_82E00868 end */

extern s32 D_82E07C60[], D_82E07DF0[], D_82E07F80[], D_82E08110[], D_82E082A0[], D_82E08430[], D_82E088E0[], D_82E08750[];
/* Declared int-returning (the real one is void) so v0 stays pinned across the call, as in retail. */
extern s32 Font_SetPrimColorMode(s32, s32, s32, s32, s32);

// Pixels that credits block `id` has scrolled: its frame count times the scroll speed (tenths of a pixel in US).
#ifdef VERSION_JP
#define CREDITS_SCROLL_OFFSET(id) (D_82E06168[0xFA0 / 4] * D_82E08750[id])
#else
#define CREDITS_SCROLL_OFFSET(id) ((D_82E06168[0xFA0 / 4] * D_82E08750[id]) / 10)
#endif

s32 func_82E00E5C(s32 kind, u8 *event) {
    s32 i;
    s32 count;
    s32 step;

    switch (kind) {
    case 0:
        D_82E07C60[*(s32 *)(event + 0x20)] = event[0x28];
        D_82E07DF0[*(s32 *)(event + 0x20)] = event[0x29];
        D_82E07F80[*(s32 *)(event + 0x20)] = event[0x2A];
        D_82E08110[*(s32 *)(event + 0x20)] = event[0x2B];
        D_82E082A0[*(s32 *)(event + 0x20)] = event[0x2D] + (event[0x2C] << 8) - 1;
        D_82E08430[*(s32 *)(event + 0x20)] = event[0x2F] + (event[0x2E] << 8) - 1;
        D_82E088E0[*(s32 *)(event + 0x20)] = 1;
        i = D_82E082A0[*(s32 *)(event + 0x20)];
        while (i <= D_82E08430[*(s32 *)(event + 0x20)]) {
            D_82E06168[i] = Text_GetString(0x35, i);
            i++;
        }
        if (*(s32 *)(event + 0x20) == 0) {
            F66_TIMERS[*(s32 *)(event + 0x20)].owner = event;
        }
        D_82E085C0[*(s32 *)(event + 0x20)] = (s32)event;
        D_82E08750[*(s32 *)(event + 0x20)] = 0;
        *(u16 *)(event + 2) &= 0xFFFE;
        break;
    case 1:
        Font_ResetDrawState();
        Font_EnableTwoCycleTexturing();
        if (D_82E08110[*(s32 *)(event + 0x20)] != 2) {
        switch (D_82E06168[0xFB0 / 4]) {
        case 0x14:
            Font_SetActive(8, 0);
            step = D_82E06168[0xFB8 / 4];
            break;
        case 0x18:
            Font_SetActive(0x10, 0);
            step = D_82E06168[0xFBC / 4];
            break;
        }
        Font_SetEnvColorMode(0, D_82E07C60[*(s32 *)(event + 0x20)], D_82E07DF0[*(s32 *)(event + 0x20)], D_82E07F80[*(s32 *)(event + 0x20)], 0xFF);
        Font_SetPrimColorMode(0, 0xFF, 0xFF, 0xFF, 0xFF);
        count = 0;
        for (i = D_82E082A0[*(s32 *)(event + 0x20)]; i <= D_82E08430[*(s32 *)(event + 0x20)]; ) {
            Font_PrintfAligned(D_82E06168[0xFA4 / 4], 480 - CREDITS_SCROLL_OFFSET(*(s32 *)(event + 0x20)) + step * count, 2, "%s", D_82E06168[i]);
            i++;
            if (i <= D_82E08430[*(s32 *)(event + 0x20)]) {
                Font_PrintfAligned(D_82E06168[0xFAC / 4], 480 - CREDITS_SCROLL_OFFSET(*(s32 *)(event + 0x20)) + step * count, 0, "%s", D_82E06168[i]);
            }
            i++;
            count++;
        }
        if (D_82E088E0[*(s32 *)(event + 0x20)] != 0) {
#ifdef VERSION_JP
            if (-D_82E06168[0xFA0 / 4] * D_82E08750[*(s32 *)(event + 0x20)] + step * count < 0) {
#else
            if (step * count - CREDITS_SCROLL_OFFSET(*(s32 *)(event + 0x20)) < 0) {
#endif
                if (*(s32 *)(event + 0x20) < (u32)D_82E06168[0xFC0 / 4]) {
                    *(u16 *)(D_82E085C4[*(s32 *)(event + 0x20)] + 2) |= 1;
                }
                D_82E088E0[*(s32 *)(event + 0x20)] = 0;
            }
        }
        if (480 - CREDITS_SCROLL_OFFSET(*(s32 *)(event + 0x20)) + step * count < 0) {
            if (D_82E06168[0xFC0 / 4] == *(s32 *)(event + 0x20)) {
                ((s32 *)&D_82E05950)[2] = ((s32 *)&D_82E07130)[0] - D_82E06138.value + 1;
                ((s32 *)&D_82E05950)[3] = ((s32 *)&D_82E05950)[5] + ((s32 *)&D_82E07130)[0] - D_82E06138.value + 1;
                ((s32 *)&D_82E07130)[0x4B4 / 4] = ((s32 *)&D_82E05950)[5] + ((s32 *)&D_82E07130)[0] + 1;
                D_82E06138.unused0C = ((s32 *)&D_82E05950)[5] + ((s32 *)&D_82E07130)[0] - D_82E06138.value + 1;
            }
            *(u16 *)(event + 2) &= 0xFFFE;
        }
        } else {
        switch (D_82E06168[0xFB4 / 4]) {
        case 0x14:
            Font_SetActive(8, 0);
            step = D_82E06168[0xFB8 / 4];
            break;
        case 0x18:
            Font_SetActive(0x10, 0);
            step = D_82E06168[0xFBC / 4];
            break;
        }
        Font_SetEnvColorMode(0, D_82E07C60[*(s32 *)(event + 0x20)], D_82E07DF0[*(s32 *)(event + 0x20)], D_82E07F80[*(s32 *)(event + 0x20)], 0xFF);
        Font_SetPrimColorMode(0, 0xFF, 0xFF, 0xFF, 0xFF);
        count = 0;
        for (i = D_82E082A0[*(s32 *)(event + 0x20)]; i <= D_82E08430[*(s32 *)(event + 0x20)]; ) {
            Font_PrintfAligned(D_82E06168[0xFA8 / 4], 480 - CREDITS_SCROLL_OFFSET(*(s32 *)(event + 0x20)) + step * count, 1, "%s", D_82E06168[i]);
            i++;
            count++;
        }
        if (D_82E088E0[*(s32 *)(event + 0x20)] != 0) {
#ifdef VERSION_JP
            if (-D_82E06168[0xFA0 / 4] * D_82E08750[*(s32 *)(event + 0x20)] + step * count < 0) {
#else
            if (step * count - CREDITS_SCROLL_OFFSET(*(s32 *)(event + 0x20)) < 0) {
#endif
                if (*(s32 *)(event + 0x20) < (u32)D_82E06168[0xFC0 / 4]) {
                    *(u16 *)(D_82E085C4[*(s32 *)(event + 0x20)] + 2) |= 1;
                }
                D_82E088E0[*(s32 *)(event + 0x20)] = 0;
            }
        }
        if (480 - CREDITS_SCROLL_OFFSET(*(s32 *)(event + 0x20)) + step * count < 0) {
            if (D_82E06168[0xFC0 / 4] == *(s32 *)(event + 0x20)) {
                ((s32 *)&D_82E05950)[2] = ((s32 *)&D_82E07130)[0] - D_82E06138.value + 1;
                ((s32 *)&D_82E05950)[3] = ((s32 *)&D_82E05950)[5] + ((s32 *)&D_82E07130)[0] - D_82E06138.value + 1;
                ((s32 *)&D_82E07130)[0x4B4 / 4] = ((s32 *)&D_82E05950)[5] + ((s32 *)&D_82E07130)[0] + 1;
                D_82E06138.unused0C = ((s32 *)&D_82E05950)[5] + ((s32 *)&D_82E07130)[0] - D_82E06138.value + 1;
            }
            *(u16 *)(event + 2) &= 0xFFFE;
        }
        }
        Font_DisableTwoCycleTexturing();
        Font_EndDraw();
        D_82E08750[*(s32 *)(event + 0x20)]++;
        break;
    }
    return 0;
}

extern s32 D_82E0710C, D_82E07110, D_82E07114, D_82E07118, D_82E0711C, D_82E07120, D_82E07124;
s32 func_82E017E0(s32 kind, u8* event) {
    switch (kind) {
    case 0:
        switch (*(u32*)(event + 0x20)) {
        case 0:
            D_82E0710C = *(s16*)(event + 8);
            D_82E07118 = event[0x28];
            break;
        case 1:
            D_82E07110 = *(s16*)(event + 8);
            D_82E0711C = event[0x28];
            break;
        case 2:
            D_82E07114 = *(s16*)(event + 8);
            break;
        case 3:
            D_82E07120 = event[0x28];
            break;
        case 4:
            D_82E07124 = event[0x28];
            break;
        }
        break;
    case 1:
        break;
    }
    return 0;
}

s32 func_82E01898(s32 kind, u8* event) {
    s32 numerator = 5;
    s32 denominator = 6;
    switch (kind) {
    case 0:
        D_82E06138.value = event[0x29] + (event[0x28] << 8);
        D_82E0713C = event[0x2B] + (event[0x2A] << 8);
        if (D_82E05650 == 0) {
            D_82E06138.value = ((event[0x29] + (event[0x28] << 8)) * numerator) / denominator;
            D_82E0713C = ((event[0x2B] * numerator) / denominator) + (event[0x2A] << 8);
        }
        *(u16*)(event + 2) &= 0xFFFE;
        break;
    case 1:
        break;
    }
    return 0;
}

s32 func_82E019B0(s32 arg0, u8 *arg1) {
    switch (arg0) {
        case 0:
            D_82E07128 = arg1[0x28];
            D_82E0615C = arg1[0x2B] + (arg1[0x2A] << 8);
            *(u16 *)(arg1 + 2) &= 0xFFFE;
            break;
        case 1:
            break;
    }
    return 0;
}

/* mkdraft:func_82E01A00 begin */

/* Initialize the alternate bounds and the view dimensions from node parameters. */
s32 func_82E01A00(s32 kind, u8 *state)
{
  F66OwnedViewPrefix *view = &sOwnedView;
  F66DimensionPair *dimensions = &sSecondBounds.dimensions;
  s32 numerator = 5;
  s32 denominator = 6;
  switch (kind)
  {
    case 0:
      sSecondBounds.left = 0;
      D_82E05954 = state[0x28];
      D_82E05958 = 0xFFFF - state[0x29];
      sSecondBounds.bottom = 0xFFFF;
      dimensions->width = state[0x28];
      dimensions->height = state[0x29];
      D_82E07108 = state[0x2A];
      view->dimensions[0] = state[0x2D] + (state[0x2C] << 8);
      view->dimensions[1] = state[0x2F] + (state[0x2E] << 8);
      D_82E06138.unused0C = 0xFFFF;
      if (D_82E05650 == 0)
    {
      D_82E05954 = (state[0x28] * numerator) / denominator;
      D_82E05958 = 0xFFFF - ((state[0x29] * numerator) / denominator);
      sSecondBounds.bottom = 0xFFFF;
      dimensions->width = (state[0x28] * numerator) / denominator;
      dimensions->height = (state[0x29] * numerator) / denominator;
      D_82E07108 = (state[0x2A] * denominator) / numerator;
      view->dimensions[0] = ((state[0x2D] + (state[0x2C] << 8)) * numerator) / denominator;
      view->dimensions[1] = ((state[0x2F] + (state[0x2E] << 8)) * numerator) / denominator;
      D_82E06138.unused0C = 0xFFFF;
    }
      *((u16 *) (state + 2)) &= 0xFFFE;
      break;

    case 1:
      break;

  }

  return 0;
}
/* mkdraft:func_82E01A00 end */


// Start of fragment 66's .data (0x82E04EB0); func_82E01CE8's statics follow D_82E05440.
u32 D_82E04EB0[] = {
    0x0C00FFFF, 0x05000000, 0x0B00001E, 0x00000000,
    0x028001E0, 0x00000000, 0x00000000, 0x000003E8,
    0x05000000, 0x0D000000, 0x05000000, 0x14000000,
    0x002D0019, 0xFFFFFF28, 0x14000000, 0x002D0019,
    0x80808028, 0x16646464, 0x0F000002, 0x05000000,
    0x0A000000, (u32)&D_80126420, 0x06000000, 0x06000000,
    0x06000000, 0x06000000, (u32)&D_1000000,
};
u32 D_82E04F1C[] = {
    0x17000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x05000000, 0x22060000, 0x00000000,
    0x08000000, (u32)func_82E04AE4, 0x00000000, 0x06000000,
    (u32)&D_1000000,
};
u32 D_82E04F50[] = {
    0x17000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x05000000, 0x22060000, 0x00000000,
    0x08000000, (u32)func_82E04E60, 0x00000000, 0x06000000,
    (u32)&D_1000000,
};
F66TimerTable D_82E04F84 = { { { -1, NULL, 0 } } };
s32 D_82E0543C = 0;
s32 D_82E05440 = 0;

s32 func_82E01CE8(s32 kind, u8 *event) {
    static s32 D_82E05444 = 1;
    static s32 D_82E05448 = 0;
    static s32 D_82E0544C = 0;
    static s32 D_82E08A70;
    static s32 D_82E08A74;
    static s32 D_82E08A78;
    s32 angle;
    f32 ratio;
    s32 i;

    switch (kind) {
    case 0:
        F66_TIMERS[*(u32 *)(event + 0x20)].time = event[0x2B] + (event[0x2A] << 8);
        if (D_82E05650 == 0) {
            F66_TIMERS[*(u32 *)(event + 0x20)].time = ((event[0x2B] + (event[0x2A] << 8)) * 5) / 6;
            D_82E08A70 = 25;
        } else {
            D_82E08A70 = 30;
        }
        F66_TIMERS[*(u32 *)(event + 0x20)].owner = event;
        D_82E0544C = 0;
        D_82E08A78 = 0;
        *(u16 *)(event + 2) &= ~1;
        D_82E08A74 = 0;
        D_82E05448 = 0;
        break;
    case 1:
        if (D_82E05448 == 0) {
            if (D_82E08A74 < D_82E05948) {
                ratio = (180.0f * (f32)D_82E08A74 / (f32)D_82E05948 - 90.0f) * 182.0416718f;
                if (ratio >= 0.0f) {
                    angle = (s32)(ratio + 0.5f);
                } else {
                    angle = (s32)(ratio - 0.5f);
                }
                D_82E07614 = (s32)((D_80087E50[(angle & 0xFFFF) >> 4] * 0.5f + 0.5f) * 255.0f);
            } else if (D_82E08A74 >= D_82E05948) {
                D_82E07614 = 0xFF;
            }
        }
        if (D_82E05448 == 0) {
            if (D_82E08A70 < D_82E08A74 && D_82E08A74 < D_82E05948 + D_82E08A70) {
                ratio = (180.0f * (f32)(D_82E08A74 - D_82E08A70) / (f32)D_82E05948 - 90.0f) * 182.0416718f;
                if (ratio >= 0.0f) {
                    angle = (s32)(ratio + 0.5f);
                } else {
                    angle = (s32)(ratio - 0.5f);
                }
                D_82E07618 = (s32)((D_80087E50[(angle & 0xFFFF) >> 4] * 0.5f + 0.5f) * 255.0f);
            } else if (D_82E08A74 >= D_82E05948 + D_82E08A70) {
                D_82E07618 = 0xFF;
                D_82E08A74 = 0;
                D_82E05448 = 1;
            }
        }
        if (D_82E07610 != 0) {
            if ((*(u16 *)((u8 *)D_80087200 + 8) & 0x8000) && D_82E05448 != 0) {
                D_82E0544C = 1;
            }
        } else {
            if (((*(u16 *)((u8 *)D_80087200 + 8) & 0x8000) || (*(u16 *)((u8 *)D_80087200 + 8) & 0x4000) ||
                 (*(u16 *)((u8 *)D_80087200 + 8) & 0x800) || (*(u16 *)((u8 *)D_80087200 + 8) & 0x400) ||
                 (*(u16 *)((u8 *)D_80087200 + 8) & 0x100) || (*(u16 *)((u8 *)D_80087200 + 8) & 0x200) ||
                 (*(u16 *)((u8 *)D_80087200 + 8) & 8) || (*(u16 *)((u8 *)D_80087200 + 8) & 4) || (*(u16 *)((u8 *)D_80087200 + 8) & 1) ||
                 (*(u16 *)((u8 *)D_80087200 + 8) & 2) || (*(u16 *)((u8 *)D_80087200 + 8) & 0x2000) ||
                 (*(u16 *)((u8 *)D_80087200 + 8) & 0x10) || (*(u16 *)((u8 *)D_80087200 + 8) & 0x20) ||
                 (*(u16 *)((u8 *)D_80087200 + 8) & 0x1000)) &&
                D_82E05448 != 0) {
                D_82E0544C = 1;
            }
        }
        if (D_82E0544C != 0) {
            if (D_82E08A74 < D_82E0594C) {
                ratio = (180.0f * (f32)D_82E08A74 / (f32)D_82E0594C - 90.0f) * 182.0416718f;
                if (ratio >= 0.0f) {
                    angle = (s32)(ratio + 0.5f);
                } else {
                    angle = (s32)(ratio - 0.5f);
                }
                D_82E07614 = D_82E07618 = (s32)(255.0f - (D_80087E50[(angle & 0xFFFF) >> 4] * 0.5f + 0.5f) * 255.0f);
            } else {
                D_82E05440 = 1;
                D_82E07614 = 0;
                D_82E07618 = 0;
                *(u16 *)(event + 2) &= ~1;
            }
        }
        if (D_82E05448 == 0 || D_82E0544C != 0) {
            D_82E08A74++;
        }
        if (D_82E07610 != 0) {
            for (i = 0; i < 3; i++) {
                *(u16 *)((&D_82E075E8)[i] + 2) &= ~1;
            }
            D_82E08A78 = (D_82E08A78 + 1) % 4;
            if (D_82E05448 != 0) {
                switch (D_82E05444) {
                case 1:
                    *(u16 *)(D_82E075EC + 2) |= 1;
                    if (D_82E08A78 == 0) {
                        D_82E05444 = 2;
                    }
                    break;
                case 2:
                    *(u16 *)(D_82E075F0 + 2) |= 1;
                    if (D_82E08A78 == 0) {
                        D_82E05444 = 3;
                    }
                    break;
                case 3:
                    *(u16 *)(D_82E075EC + 2) |= 1;
                    if (D_82E08A78 == 0) {
                        D_82E05444 = 4;
                    }
                    break;
                case 4:
                    *(u16 *)(D_82E075E8 + 2) |= 1;
                    if (D_82E08A78 == 0) {
                        D_82E05444 = 1;
                    }
                    break;
                }
            } else {
                *(u16 *)(D_82E075E8 + 2) |= 1;
            }
        }
        break;
    }
    return 0;
}

Gfx D_82E05450[] = {
    {{ 0xE7000000, 0x00000000 }},
    {{ 0xE3000A01, 0x00000000 }},
    {{ 0xE200001C, 0x0F0A4000 }},
    {{ 0xE3000C00, 0x00000000 }},
    {{ 0xFCFFFFFF, 0xFFFCF87C }},
    {{ 0xDF000000, 0x00000000 }},
    {{ 0xE7000000, 0x00000000 }},
    {{ 0xE3000A01, 0x00000000 }},
    {{ 0xE200001C, 0x0F0A4000 }},
    {{ 0xE3000C00, 0x00000000 }},
    {{ 0xFCFFFFFF, 0xFFFCF87C }},
    {{ 0xDF000000, 0x00000000 }},
    {{ 0xD7000000, 0x80008000 }},
    {{ 0xE7000000, 0x00000000 }},
    {{ 0xE3000A01, 0x00000000 }},
    {{ 0xE3000C00, 0x00000000 }},
    {{ 0xE3001201, 0x00000000 }},
    {{ 0xE3001001, 0x00000000 }},
    {{ 0xE2001E01, 0x00000000 }},
    {{ 0xFC50FEA1, 0xFFFFFBFD }},
    {{ 0xE200001C, 0x00504340 }},
    {{ 0xDF000000, 0x00000000 }},
};
Gfx D_82E05500[] = {
    {{ 0xD7000000, 0x80008000 }},
    {{ 0xE7000000, 0x00000000 }},
    {{ 0xE3000A01, 0x00000000 }},
    {{ 0xE3000C00, 0x00000000 }},
    {{ 0xE3001201, 0x00000000 }},
    {{ 0xE3001001, 0x00000000 }},
    {{ 0xE2001E01, 0x00000000 }},
    {{ 0xFCFFFFFF, 0xFFFEFB7D }},
    {{ 0xE200001C, 0x00504340 }},
    {{ 0xDF000000, 0x00000000 }},
};
Gfx D_82E05550[] = {
    {{ 0xD9FFF9FF, 0x00000000 }},
    {{ 0xFC129BFF, 0xFFFFFE38 }},
    {{ 0xFB000000, 0xFFFFFFFF }},
    {{ 0xD7000002, 0xFFFFFFFF }},
    {{ 0xDF000000, 0x00000000 }},
};
Gfx D_82E05578[] = {
    {{ 0xD9FFF9FF, 0x00000000 }},
    {{ 0xFC12EBFF, 0xFFFFFE38 }},
    {{ 0xFB000000, 0xFFFFFFFF }},
    {{ 0xD7000002, 0xFFFFFFFF }},
    {{ 0xDF000000, 0x00000000 }},
};

s32 func_82E02378(s32 arg0, u8 *arg1) {
    switch (arg0) {
    case 0:
        switch (*(u32 *)(arg1 + 0x20)) {
        case 0:
            break;
        case 1:
            D_82E075E8 = arg1;
            *(u16 *)(arg1 + 2) &= ~1;
            break;
        case 2:
            D_82E075EC = arg1;
            *(u16 *)(arg1 + 2) &= ~1;
            break;
        case 3:
            D_82E075F0 = arg1;
            *(u16 *)(arg1 + 2) &= ~1;
            break;
        }
        break;
    case 1:
        if (arg1[0] == 3) {
            switch (*(u32 *)(arg1 + 0x20)) {
            case 0:
                *(s32 *)(arg1 + 0x2C) = D_82E07614 | 0xFFFFFF00;
                break;
            case 1:
            case 2:
            case 3:
                *(s32 *)(arg1 + 0x2C) = D_82E07618 | 0xFFFFFF00;
                break;
            }
        }
        break;
    }
    return 0;
}

s32 func_82E0248C(s32 arg0, u8 *arg1) {
    s32 mode;
    switch (arg0) {
    case 0:
        mode = 6;
        D_82E06158 = arg1[0x29] + (arg1[0x28] << 8);
        if (D_82E05650 == 0) {
            D_82E06158 = ((arg1[0x29] + (arg1[0x28] << 8)) * 5) / mode;
        }
        *(u16 *)(arg1 + 2) &= ~1;
        break;
    case 1:
        break;
    }
    return 0;
}

extern void ModelRenderer_InitDisplayRoots(void);
extern void ModelRenderer_AttachDisplayObject(void*);
extern void Audio_PlayMusic(s32);
extern u8 D_82E05660[], D_82E057C8[];
extern s32 D_82E05650, D_82E05654, D_82E05658, D_82E0565C;
void func_82E02508(void) {
    void* pool;
    if (Display_GetRefreshRate() == 60) {
        D_82E05650 = 1;
    } else {
        D_82E05650 = 0;
    }
    pool = MainPool_AllocState(main_pool_get_available(), 0);
    D_82E05654 = process_geo_layout(pool, D_82E04EB0);
    D_82E05658 = process_geo_layout(pool, D_82E04F1C);
    D_82E0565C = process_geo_layout(pool, D_82E04F50);
    MainPool_FinalizeAllocation(pool);
    D_82E07600 = GfxImage_Allocate(0, 2, 320, 240, 0);
    D_82E07604 = GfxImage_Allocate(0, 2, 320, 240, 0);
    D_82E07608 = GfxImage_Allocate(0, 2, 320, 240, 0);
    ModelRenderer_InitDisplayRoots();
    ModelRenderer_AttachDisplayObject(D_82E05660);
    ModelRenderer_AttachDisplayObject(D_82E057C8);
    main_pool_push_state(0x64617461);
    func_82E04040(D_82E0543C++);
    Audio_PlayMusic(0x52);
}

extern void BgStage_DrawFrame(void);
extern void GfxImage_FillRectangle(Gfx **, s32, s32, s32, s32, s32);
extern void BgStage_AdvanceFrame(void);
extern s32 D_82E05654;
void func_82E02658(void) {
    BgStage_DrawFrame();
    if (D_82E0543C != 8) {
        GfxImage_FillCurrent(&D_800D0510, 1);
    } else {
        GfxImage_FillRectangle(&D_800D0510, 0x28, 0, 0x230, 0x1E0, 1);
    }
    if (D_82E07130 == 0) {
        GfxImage_SetRenderTarget(&D_800D0510, D_82E07600);
        func_82E02CA4(D_82E075F4);
    }
    if (D_82E0543C == 8) {
        if (D_82E07130 == 1) {
            main_pool_push_state(0x6A706567);
            D_82E075F4 = ResourceManager_LoadImage(0x21);
            GfxImage_SetRenderTarget(&D_800D0510, D_82E07604);
            func_82E02CA4(D_82E075F4);
            main_pool_pop_state(0x6A706567);
        } else if (D_82E07130 == 2) {
            main_pool_push_state(0x6A706567);
            D_82E075F4 = ResourceManager_LoadImage(0x1F);
            GfxImage_SetRenderTarget(&D_800D0510, D_82E07608);
            func_82E02CA4(D_82E075F4);
            main_pool_pop_state(0x6A706567);
        }
        BgStage_DrawFrame();
        func_82E02EB0(0xA0, 0x78, (*(s32 **)((u8 *)&D_82E07600 + (D_82E06164 * 4)))[2]);
        func_82E02F00(0xA0, 0x78, D_82E06163);
    }
    GeoRender_AdvanceFrameCounter();
    Geo_RenderRootNode(D_82E05654);
    UiTree_Draw(D_82E0760C);
    BgStage_AdvanceFrame();
}

extern s32 StageContext_GetFadeMode(void);
extern void StageFade_StartFromTransparent(s32);
extern void Audio_FadeOutMusic(s32);

s32 func_82E02828(s32 arg0) {
    s32 state = arg0;
    switch (arg0) {
    case 0:
        if (StageContext_GetFadeMode() == 0) {
            state = 1;
        }
        break;
    case 1:
        func_82E030B0();
        if (D_82E05440 != 0) {
            state = 2;
            StageFade_StartFromTransparent(5);
            Audio_FadeOutMusic(0xA);
        }
        break;
    case 2:
        if (StageContext_GetFadeMode() == 1) {
            state = 3;
        }
        break;
    }
    return state;
}

extern void StageFade_StartFromOpaque(s32);
extern void StageLoader_RunFrames(s32);
s32 func_82E02828(s32);
void func_82E028D0(void) {
    s32 var_s0;

    var_s0 = 0;
    StageLoader_RunFrames(2);
    StageFade_StartFromOpaque(5);
    do {
        Game_ReadInputs();
        var_s0 = func_82E02828(var_s0);
        func_82E02658();
    } while (var_s0 != 3);
}

/* mkdraft:func_82E0292C begin */
extern s32 Save_EnsureBankLoaded(s32);
extern void Save_GetRoundProgress(void *, s32);
extern s32 StageContext_Allocate(s32, s32, s32, s32, s32, s32);
extern s32 func_8004C4B0(s32);
extern u8 D_1000000[], D_446E30[], D_447D00[];
extern void StageContext_Activate(s32);
extern void StageContext_Deactivate(void);
extern void func_80047610(void);
extern void func_8004C398(void);

s32 func_82E0292C(s32 arg0, s16 *arg1) {
    s32 configuration;
    u8 data[0x20];

    Save_EnsureBankLoaded(3);
    Save_GetRoundProgress(data, *arg1 ? 1 : 0);
    if (data[0xD] == 0) {
        D_82E07610 = 1;
    } else {
        D_82E07610 = 0;
    }
    main_pool_push_state(0x454E4447);
    Gfx_InitDisplayListBuffers(0x10000, 0);
    configuration = StageContext_Allocate(1, 1, 2, 0, 2, 1);
    ResourceManager_Init(0x107);
    func_8004C4B0(0x35);
    D_82E05930 = Font_Init(0x3F, 0);
    Asset_LoadToSegment(((u32)D_1000000 & 0x0F000000) >> 24, D_446E30, D_447D00, 0);
    func_82E02508();
    StageContext_Activate(configuration);
    func_82E028D0();
    StageContext_Deactivate();
    func_80047610();
    func_8004C398();
    Gfx_FreeDisplayListBuffers();
    main_pool_pop_state(0x454E4447);
    return D_82E07610;
}
/* mkdraft:func_82E0292C end */

void Font_EndTexturedTextRendering_fragment66(void) { Gfx *temp_v1 = D_800D0510++; temp_v1->words.w0 = 0xDE000000; temp_v1->words.w1 = (u32)D_82E05450; }

void func_82E02A9C(void) {
}

/* mkdraft:func_82E02AA4 begin */
void func_82E02AA4(s32 arg0) {
    s32 i;
    s32 j;
    s32 width = 320;
    s32 height = 240;
    s32 yl;
    s32 yh;

    for (i = 0; i < height; i += 16) {
        yh = (i + 16) << 2;
        for (j = 0; j < width; j += 16) {
            gDPLoadTextureBlock(D_800D0510++, (u8 *)arg0, G_IM_FMT_RGBA, G_IM_SIZ_16b, 16, 16, 0,
                                G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            yl = i << 2;
            arg0 += 0x200;
            gSPTextureRectangle(D_800D0510++, j << 2, yl, (j + 16) << 2, yh,
                                G_TX_RENDERTILE, 0, 0, 1024, 1024);
        }
    }
}
/* mkdraft:func_82E02AA4 end */

void func_82E02CA4(s32 arg0) {
    Font_EndTexturedTextRendering_fragment66();
    func_82E02AA4(arg0);
}

void func_82E02CCC(s32 arg0, s32 arg1, s32 arg2)
{
  s32 temp_t5;
  s32 var_t4;
  s32 height;
  s32 c0;
 do { c0 = arg0; height = 0xF0; for (var_t4 = arg1; var_t4 < (arg1 + height); var_t4 += 6) { temp_t5 = var_t4 + 6; { Gfx *_g = D_800D0510++; _g->words.w1 = (u32) arg2; _g->words.w0 = 0xFD10013F; } { Gfx *_g = D_800D0510++; _g->words.w1 = 0x07080200; _g->words.w0 = 0xF510A000; } arg2 += 0xF00; { Gfx *_g = D_800D0510++; _g->words.w1 = 0; _g->words.w0 = 0xE6000000; } { Gfx *_g = D_800D0510++; _g->words.w0 = 0xF4000000; _g->words.w1 = 0x074FC014; } gDPPipeSync(D_800D0510++); { Gfx *_g = D_800D0510++; _g->words.w1 = 0x80200; _g->words.w0 = 0xF510A000; } { Gfx *_g = D_800D0510++; _g->words.w0 = 0xF2000000; _g->words.w1 = 0x4FC014; } { Gfx *_g = D_800D0510++; _g->words.w0 = (((((c0 + 0x140) << 2) & 0xFFF) << 0xC) | 0xE4000000) | ((temp_t5 << 2) & 0xFFF); _g->words.w1 = (((c0 << 2) & 0xFFF) << 0xC) | ((var_t4 << 2) & 0xFFF); } { Gfx *_g = D_800D0510++; _g->words.w1 = 0; _g->words.w0 = 0xE1000000; } { Gfx *_g = D_800D0510++; _g->words.w0 = 0xF1000000; _g->words.w1 = 0x04000400; } } } while (0);
}

void func_82E02EB0(s32 arg0, s32 arg1, s32 arg2) {
    Font_EndTexturedTextRendering_fragment66();
    func_82E02CCC(arg0, arg1, arg2);
}
void func_82E02EB0_padding(void) {}
void func_82E02EB0_padding2(void) {}
void func_82E02EB0_padding3(void) {}

void func_82E02F00(s32 x, s32 y, u8 opacity) {
    gSPDisplayList(D_800D0510++, D_82E05500);
    gDPSetEnvColor(D_800D0510++, 0, 0, 0, 255 - opacity);
    gSPScisTextureRectangle(D_800D0510++, x << 2, y << 2,
                           (x + 320) << 2, (y + 240) << 2,
                           G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
}

#define PH82E05950 ((F66Phase *)&D_82E05950)
extern void Model_InitDisplayObject(u8*, s32, s32, s32);
extern void ModelRenderer_ClearDisplayObject(void*);

extern f32 D_82E05684, D_82E05688, D_82E057EC, D_82E057F0;

void func_82E030B0(void) {
    s32 i;
    f32 ratio;
    s32 angle;
    u16 rot;
    s32 x0, y0, x1, y1;
    s32 start;
    s32 dur;
    s32 now;
    s32 fadeStart, fadeEnd;
    s32 elapsed;
    s32 alpha;
    s32 value;
    s32 off;
    s32 b1; // FAKE: unused, but needed for the codegen

    D_82E07130++;
    if (D_82E0543C != 11) {
        if (D_82E07130 == *(s32 *)((u8 *)&D_82E07130 + 0x4B4)) {
            D_82E0543C = D_82E0543C % 11;
            func_82E04040(D_82E0543C);
            D_82E0543C++;
            D_82E07130++;
        }
    }
    if (8 != D_82E0543C) {
        for (i = 0; i < 100; i += 4) {
            if (D_82E07130 == F66_TIMERS[i].time && F66_TIMERS[i].owner != 0) {
                *(u16 *)((u8 *)F66_TIMERS[i].owner + 2) |= 1;
            }
            if (D_82E07130 == F66_TIMERS[i + 1].time && F66_TIMERS[i + 1].owner != 0) {
                *(u16 *)((u8 *)F66_TIMERS[i + 1].owner + 2) |= 1;
            }
            if (D_82E07130 == F66_TIMERS[i + 2].time && F66_TIMERS[i + 2].owner != 0) {
                *(u16 *)((u8 *)F66_TIMERS[i + 2].owner + 2) |= 1;
            }
            if (D_82E07130 == F66_TIMERS[i + 3].time && F66_TIMERS[i + 3].owner != 0) {
                *(u16 *)((u8 *)F66_TIMERS[i + 3].owner + 2) |= 1;
            }
        }
    } else {
        if (D_82E07130 == *(s32 *)((u8 *)&D_82E07130 + 0xC) && *(void **)((u8 *)&D_82E07130 + 4) != 0) {
            *(u16 *)((u8 *)*(void **)((u8 *)&D_82E07130 + 4) + 2) |= 1;
        }
    }
    if (8 == D_82E0543C) {
        func_82E0393C();
        return;
    }
    if (11 == D_82E0543C) {
        return;
    }

    if (D_82E07130 >= D_82E06138.value) {
        elapsed = D_82E07130 - D_82E06138.value;
        if (D_82E07130 < D_82E06138.value + D_82E06138.unused0C) {
            x0 = D_82E06138.x;
            y0 = D_82E06138.y;
            x1 = D_82E06138.secondX;
            y1 = D_82E06138.secondY;
            start = D_82E06138.value;
            now = D_82E07130;
            dur = D_82E06138.unused0C;
            if (D_82E07130 == D_82E06138.value + 3) {
                ModelRenderer_ClearDisplayObject(D_82E05660);
                D_82E05684 = (f32)((x1 - x0) * (now - start) / dur + x0);
                D_82E05688 = (f32)((y1 - y0) * (now - start) / dur + y0);
                D_82E05660[0x1D] = 0;
                Model_InitDisplayObject(D_82E05660, 0, -1, D_82E05658);
                D_82E05660[0x1D] = 0;
            }
            D_82E05684 = (f32)((x1 - x0) * (now - start) / dur + x0);
            D_82E05688 = (f32)((y1 - y0) * (now - start) / dur + y0);

            fadeStart = ((s32 *)&D_82E06138)[6];
            fadeEnd = 0; // FAKE
            if (D_82E07130 < fadeStart) {
                alpha = 0;
                fadeEnd = ((s32 *)&D_82E06138)[7];
            } else {
                fadeEnd = ((s32 *)&D_82E06138)[7];
                if (D_82E07130 < fadeEnd) {
                    alpha = ((D_82E07130 - fadeStart) * 255) / (fadeEnd - fadeStart);
                } else {
                    D_82E05660[1] &= ~1;
                    alpha = 0xFF;
                }
            }
            D_82E057EC = (f32)((x1 - x0) * (now - start) / dur + x0);
            D_82E057F0 = (f32)((y1 - y0) * (now - start) / dur + y0);
            D_82E057E5 = alpha;
            if (D_82E07130 >= fadeStart && D_82E07130 < fadeEnd && D_82E07130 == (fadeStart + 3 | (D_82E07130 ^ D_82E07130))) {
                ModelRenderer_ClearDisplayObject(D_82E057C8);
                D_82E057EC = (f32)((x1 - x0) * (now - start) / dur + x0);
                D_82E057F0 = (f32)((y1 - y0) * (now - start) / dur + y0);
                Model_InitDisplayObject(D_82E057C8, 0, -1, D_82E0565C); D_82E057E5 = alpha; D_82E057EC = (f32)((x1 - x0) * (now - start) / dur + x0); D_82E057F0 = (f32)((y1 - y0) * (now - start) / dur + y0);
            }

            if (elapsed < PH82E05950->rise) {
                ratio = (180.0f * (f32)elapsed / (f32)(PH82E05950->rise - PH82E05950->start) - 90.0f) * 182.0416718f;
                if (ratio >= 0.0f) {
                    angle = (s32)(ratio + 0.5f);
                } else {
                    angle = (s32)(ratio - 0.5f);
                }
                value = (s32)((D_80087E50[(angle & 0xFFFF) >> 4] * 0.5f + 0.5f) * 255.0f);
            } else if (elapsed < PH82E05950->hold) {
                value = 0xFF;
            } else if (elapsed < PH82E05950->fall) {
                ratio = (180.0f * (f32)(elapsed - PH82E05950->hold) / (f32)(PH82E05950->fall - PH82E05950->hold) - 90.0f) * 182.0416718f;
                if (ratio >= 0.0f) {
                    angle = (s32)(ratio + 0.5f);
                } else {
                    angle = (s32)(ratio - 0.5f);
                }
                value = (s32)(255.0f - (D_80087E50[(angle & 0xFFFF) >> 4] * 0.5f + 0.5f) * 255.0f);
            } else {
                value = 0;
            }
            D_82E05660[0x1D] = value;

            off = (s32)((f32)*(u16 *)((u8 *)&D_82E06138 + 0x20) * ((1.0f - D_80088E50[((u16)*(s16 *)(D_82E05660 + 0x20)) >> 4]) * 2.0f + 0.5f));
            rot = (u16)((*(s16 *)(D_82E05660 + 0x20) + off) % 0xFFFF);
            if (elapsed < PH82E05950->rise) {
                if (rot < 0xBFFF) {
                    rot = 0;
                }
            } else if (elapsed < PH82E05950->hold) {
                if (rot < 0xBFFF) {
                    rot = 0;
                }
            } else if (elapsed < PH82E05950->fall) {
                if (rot >= 0x4000) {
                    rot = 0x3FFF;
                }
                do {} while (0); // FAKE
            }
            if (elapsed == 0) {
                rot = 0xBFFF;
            }
        }
        if (0) { if (rot) {} } // FAKE
    }
    if (D_82E06138.value + D_82E06138.unused0C == D_82E07130 + 1) {
        D_82E05660[1] &= ~1;
        D_82E057C8[1] &= ~1;
    }
    *(s16 *)(D_82E057C8 + 0x20) = rot;
    *(s16 *)(D_82E05660 + 0x20) = *(s16 *)(D_82E057C8 + 0x20);
}

void func_82E0393C(void) {
    f32 ratio;
    s32 angle;

    if (D_82E07130 == 0) {
        D_82E08A80[0] = D_82E06138.value;
        D_82E08A80[1] = ((s32 *)&D_82E05950)[4] + D_82E08A80[0];
        D_82E08A80[3] = D_82E06138.value + (((s32 *)&D_82E06138)[0x24 / 4] - D_82E06138.value) / 3;
        D_82E08A80[2] = D_82E08A80[3] - ((s32 *)&D_82E05950)[5];
        D_82E08A80[4] = D_82E08A80[3] + 1;
        D_82E08A80[5] = ((s32 *)&D_82E05950)[4] + D_82E08A80[4];
        D_82E08A80[7] = D_82E06138.value + ((((s32 *)&D_82E06138)[0x24 / 4] - D_82E06138.value) * 2) / 3;
        D_82E08A80[6] = D_82E08A80[7] - ((s32 *)&D_82E05950)[5];
        D_82E08A80[8] = D_82E08A80[7] + 1;
        D_82E08A80[9] = ((s32 *)&D_82E05950)[4] + D_82E08A80[8];
        D_82E08A80[11] = ((s32 *)&D_82E06138)[0x24 / 4];
        D_82E08A80[10] = D_82E08A80[11] - ((s32 *)&D_82E05950)[5];
    }

    ((s32 *)&D_82E06138)[0x28 / 4] = 0;
    if (D_82E07130 >= D_82E08A80[0] && D_82E07130 <= D_82E08A80[3]) {
        ((s32 *)&D_82E06138)[0x2C / 4] = 0;
        if (D_82E07130 < D_82E08A80[1]) {
            ratio = ((f32)(D_82E07130 - D_82E08A80[0]) * 180.0f / (f32)((s32 *)&D_82E05950)[4] - 90.0f) * 182.0416718f;
            if (ratio >= 0.0f) {
                angle = (s32)(ratio + 0.5f);
            } else {
                angle = (s32)(ratio - 0.5f);
            }
            ((s32 *)&D_82E06138)[0x28 / 4] = (s32)((D_80087E50[(angle & 0xFFFF) >> 4] * 0.5f + 0.5f) * 255.0f);
            return;
        }
        if (D_82E07130 < D_82E08A80[2]) {
            ((s32 *)&D_82E06138)[0x28 / 4] = 0xFF;
            return;
        }
        if (D_82E07130 < D_82E08A80[3]) {
            ratio = ((f32)(D_82E07130 - D_82E08A80[2]) * 180.0f / (f32)((s32 *)&D_82E05950)[5] - 90.0f) * 182.0416718f;
            if (ratio >= 0.0f) {
                angle = (s32)(ratio + 0.5f);
            } else {
                angle = (s32)(ratio - 0.5f);
            }
            ((s32 *)&D_82E06138)[0x28 / 4] = (s32)(255.0f - (D_80087E50[(angle & 0xFFFF) >> 4] * 0.5f + 0.5f) * 255.0f);
        }
        return;
    }

    if (D_82E07130 >= D_82E08A80[4] && D_82E07130 <= D_82E08A80[7]) {
        ((s32 *)&D_82E06138)[0x2C / 4] = 1;
        if (D_82E07130 < D_82E08A80[5]) {
            ratio = ((f32)(D_82E07130 - D_82E08A80[4]) * 180.0f / (f32)((s32 *)&D_82E05950)[4] - 90.0f) * 182.0416718f;
            if (ratio >= 0.0f) {
                angle = (s32)(ratio + 0.5f);
            } else {
                angle = (s32)(ratio - 0.5f);
            }
            ((s32 *)&D_82E06138)[0x28 / 4] = (s32)((D_80087E50[(angle & 0xFFFF) >> 4] * 0.5f + 0.5f) * 255.0f);
            return;
        }
        if (D_82E07130 < D_82E08A80[6]) {
            ((s32 *)&D_82E06138)[0x28 / 4] = 0xFF;
            return;
        }
        if (D_82E07130 < D_82E08A80[7]) {
            ratio = ((f32)(D_82E07130 - D_82E08A80[6]) * 180.0f / (f32)((s32 *)&D_82E05950)[5] - 90.0f) * 182.0416718f;
            if (ratio >= 0.0f) {
                angle = (s32)(ratio + 0.5f);
            } else {
                angle = (s32)(ratio - 0.5f);
            }
            ((s32 *)&D_82E06138)[0x28 / 4] = (s32)(255.0f - (D_80087E50[(angle & 0xFFFF) >> 4] * 0.5f + 0.5f) * 255.0f);
        }
        return;
    }

    if (D_82E07130 >= D_82E08A80[8] && D_82E07130 <= D_82E08A80[11]) {
        ((s32 *)&D_82E06138)[0x2C / 4] = 2;
        if (D_82E07130 < D_82E08A80[9]) {
            ratio = ((f32)(D_82E07130 - D_82E08A80[8]) * 180.0f / (f32)((s32 *)&D_82E05950)[4] - 90.0f) * 182.0416718f;
            if (ratio >= 0.0f) {
                angle = (s32)(ratio + 0.5f);
            } else {
                angle = (s32)(ratio - 0.5f);
            }
            ((s32 *)&D_82E06138)[0x28 / 4] = (s32)((D_80087E50[(angle & 0xFFFF) >> 4] * 0.5f + 0.5f) * 255.0f);
            return;
        }
        if (D_82E07130 < D_82E08A80[10]) {
            ((s32 *)&D_82E06138)[0x28 / 4] = 0xFF;
            return;
        }
        if (D_82E07130 < D_82E08A80[11]) {
            ratio = ((f32)(D_82E07130 - D_82E08A80[10]) * 180.0f / (f32)((s32 *)&D_82E05950)[5] - 90.0f) * 182.0416718f;
            if (ratio >= 0.0f) {
                angle = (s32)(ratio + 0.5f);
            } else {
                angle = (s32)(ratio - 0.5f);
            }
            ((s32 *)&D_82E06138)[0x28 / 4] = (s32)(255.0f - (D_80087E50[(angle & 0xFFFF) >> 4] * 0.5f + 0.5f) * 255.0f);
        }
    }
}

extern void ModelRenderer_ClearDisplayObject(void*);
extern s32 UiScript_Load(s32);
extern void UiScript_LoadResources(u8*, s32*);
void func_82E04040(s32 scene) {
    void* allocation;
    u8* resource;
    /* Valid scene indices are 0..10, as in the original switch. */
    main_pool_pop_state(0x64617461);
    main_pool_push_state(0x64617461);
    ModelRenderer_ClearDisplayObject(D_82E05660);
    ModelRenderer_ClearDisplayObject(D_82E057C8);
    switch (scene) {
    case 0:
        D_82E075F4 = ResourceManager_LoadImage(0x22);
        resource = (u8*)(u32)UiScript_Load(0xE4);
        break;
    case 1:
        D_82E075F4 = ResourceManager_LoadImage(0x23);
        resource = (u8*)(u32)UiScript_Load(0xE8);
        break;
    case 2:
        D_82E075F4 = ResourceManager_LoadImage(0x24);
        resource = (u8*)(u32)UiScript_Load(0xCD);
        break;
    case 3:
        D_82E075F4 = ResourceManager_LoadImage(0x25);
        resource = (u8*)(u32)UiScript_Load(0xD0);
        break;
    case 4:
        D_82E075F4 = ResourceManager_LoadImage(0x26);
        resource = (u8*)(u32)UiScript_Load(0xCF);
        break;
    case 5:
        D_82E075F4 = ResourceManager_LoadImage(0x27);
        resource = (u8*)(u32)UiScript_Load(0xE9);
        break;
    case 6:
        D_82E075F4 = ResourceManager_LoadImage(0x28);
        resource = (u8*)(u32)UiScript_Load(0x90);
        break;
    case 7:
        D_82E075F4 = ResourceManager_LoadImage(0x29);
        resource = (u8*)(u32)UiScript_Load(0x97);
        break;
    case 8:
        D_82E075F4 = ResourceManager_LoadImage(0x2A);
        resource = (u8*)(u32)UiScript_Load(0xCC);
        break;
    case 9:
        D_82E075F4 = ResourceManager_LoadImage(0x2B);
        resource = (u8*)(u32)UiScript_Load(0x9E);
        break;
    case 10:
        resource = (u8*)(u32)UiScript_Load(0x8F);
        break;
    }
    UiScript_LoadResources(resource, 0);
    allocation = MainPool_AllocState(main_pool_get_available(), 0);
    D_82E0760C = (u8*)(u32)UiScript_Build((s32)(u32)allocation, (s32)(u32)resource);
    MainPool_FinalizeAllocation(allocation);
    func_82E0424C(scene);
    func_82E04734();
}

void func_82E0424C(s32 arg0) {
    s32 pad[5];
    s32 i;
    u32 j;
    s32 index;
    s32 id;
    s32 id2;
    s32 max;

    *(F66TimerTable *)&D_82E07130 = D_82E04F84;
    switch (arg0) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 8: case 9:
        for (i = 0, index = 0; index != 100; i += 0x100, index += 10) {
            id = 0x675F3030 + (i & 0xFFFFFFFF);
            j = 0;
            id2 = 0x635F3030 + (i & 0xFFFFFFFF);
            for (; j != 10; j++) {
                UiNode_SetCallback(UiTree_FindNode(D_82E0760C, id + j), func_82E00020, (s32)(index + j));
                UiNode_SetCallback(UiTree_FindNode(D_82E0760C, id2 + j), func_82E0048C, (s32)(index + j));
            }
        }
        UiNode_SetCallback(UiTree_FindNode(D_82E0760C, 0x696D6773), func_82E00700, 0);
        UiNode_SetCallback(UiTree_FindNode(D_82E0760C, 0x696D6765), func_82E00700, 1);
        UiNode_SetCallback(UiTree_FindNode(D_82E0760C, 0x6A5F696F), func_82E00868, 0);
        UiNode_SetCallback(UiTree_FindNode(D_82E0760C, 0x655F696F), func_82E00868, 1);
        UiNode_SetCallback(UiTree_FindNode(D_82E0760C, 0x655F7370), func_82E0248C, 0);
        UiNode_SetCallback(UiTree_FindNode(D_82E0760C, 0x656E6466), func_82E007F0, 0);
        break;
    case 7:
        for (i = 0, index = 0, max = 100; index != max; i += 0x100, index += 10) {
            j = 0;
            id = 0x675F3030 + (i & 0xFFFFFFFF);
            for (; j != 10; j++) {
                UiNode_SetCallback(UiTree_FindNode(D_82E0760C, id + j), func_82E00E5C, (s32)(index + j));
            }
        }
        UiNode_SetCallback(UiTree_FindNode(D_82E0760C, 0x706F5F31), func_82E017E0, 0);
        UiNode_SetCallback(UiTree_FindNode(D_82E0760C, 0x706F5F32), func_82E017E0, 1);
        UiNode_SetCallback(UiTree_FindNode(D_82E0760C, 0x706F5F33), func_82E017E0, 2);
        UiNode_SetCallback(UiTree_FindNode(D_82E0760C, 0x3230666F), func_82E017E0, 3);
        UiNode_SetCallback(UiTree_FindNode(D_82E0760C, 0x3234666F), func_82E017E0, 4);
        UiNode_SetCallback(UiTree_FindNode(D_82E0760C, 0x696D6731), func_82E01898, 0);
        UiNode_SetCallback(UiTree_FindNode(D_82E0760C, 0x655F696F), func_82E01A00, 0);
        UiNode_SetCallback(UiTree_FindNode(D_82E0760C, 0x655F7370), func_82E0248C, 0);
        UiNode_SetCallback(UiTree_FindNode(D_82E0760C, 0x656E6467), func_82E019B0, 0);
        break;
    case 10:
        UiNode_SetCallback(UiTree_FindNode(D_82E0760C, 0x675F7469), func_82E01CE8, 0);
        UiNode_SetCallback(UiTree_FindNode(D_82E0760C, 0x6A5F696F), func_82E00868, 0);
        UiNode_SetCallback(UiTree_FindNode(D_82E0760C, 0x7469746C), func_82E02378, 0);
        UiNode_SetCallback(UiTree_FindNode(D_82E0760C, 0x615F6231), func_82E02378, 1);
        UiNode_SetCallback(UiTree_FindNode(D_82E0760C, 0x615F6232), func_82E02378, 2);
        UiNode_SetCallback(UiTree_FindNode(D_82E0760C, 0x615F6233), func_82E02378, 3);
        break;
    }
}

extern s32 D_82E05948, D_82E0594C;
void func_82E04734(void) {
    s32 i;
    for (i = 0; i < 100; i++) {
        D_82E05968[i].state = 0;
        D_82E05968[i].x = D_82E05948;
        D_82E05968[i].adjusted = D_82E05968[i].source - D_82E0594C;
        D_82E05968[i].old = D_82E05968[i].source;
    }
}

extern Gfx *Gfx_AllocDisplayList(s32);

void func_82E047C4(s32 arg0) {
    Vtx *vertices;
    s32 y;
    s32 count;
    s32 offset;
    s32 image;
    u8 alpha;

    vertices = (Vtx *)Gfx_AllocDisplayList(0xA00);
    count = 0xF0;
    y = 0x78;
    if (vertices != 0) {
        alpha = D_82E0567D;
        gSPDisplayList(D_800D0510++, D_82E05550);
        gDPSetEnvColor(D_800D0510++, 0xFF, 0xFF, 0xFF, alpha);
        // 40 rows of 6 pixels: 0x25800 / 0xF00. `count` steps 6 per row
        // like `y`, and its final value is never read.
        for (offset = 0, image = arg0; offset != 0x25800;
             offset += 0xF00, image += 0xF00) {
            Gfx_SetVertexAttributes(vertices, -0xA0, y, 0, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
            Gfx_SetVertexAttributes(vertices + 1, -0xA0, y - 6, 0, 0, 0xC0, 0xFF, 0xFF, 0xFF, 0xFF);
            Gfx_SetVertexAttributes(vertices + 2, 0xA0, y - 6, 0, 0x2800, 0xC0, 0xFF, 0xFF, 0xFF, 0xFF);
            Gfx_SetVertexAttributes(vertices + 3, 0xA0, y, 0, 0x2800, 0, 0xFF, 0xFF, 0xFF, 0xFF);
            gDPSetTextureImage(D_800D0510++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, image);
            gDPSetTile(D_800D0510++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0x50, 0, G_TX_LOADTILE, 0,
                       G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
            gDPLoadSync(D_800D0510++);
            gDPLoadTile(D_800D0510++, G_TX_LOADTILE, 0, 0, 0x4FC, 0x14);
            gDPPipeSync(D_800D0510++);
            gDPSetTile(D_800D0510++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0x50, 0, G_TX_RENDERTILE, 0,
                       G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
            gDPSetTileSize(D_800D0510++, G_TX_RENDERTILE, 0, 0, 0x4FC, 0x14);
            gSPVertex(D_800D0510++, vertices, 4, 0);
            gSP2Triangles(D_800D0510++, 0, 1, 2, 0, 0, 2, 3, 0);
            vertices += 4;
            // The unsigned 6 keeps this update distinct from the `y - 6`
            // vertex arguments, so uopt does not reuse the truncated loop
            // value there; `y` stays in $s4 and the tail is `addiu s4,s4,-6`.
            y -= 6U;
            count -= 6;
        }
        // FAKE: two dead compares. The first keeps the write-only counter
        // alive for uopt's register walk; the second makes that walk reach
        // the counter just before the shared 0xF510A000 tile-constant web,
        // so they take the last two slots in order: $s7 and $fp. Without
        // both the counter is deleted (198 instructions, score 2405); with
        // either one alone the counter and tile constant swap registers
        // (score 40).
        if (count) { }
        if (count == 0xF510A000) { }
    }
}

s32 func_82E04AE4(s32 arg0, s32 arg1) {
    if ((arg0 != 0) && (arg0 == 5)) {
        func_82E047C4((*(s32 *)((u8 *)(D_82E07600) + (8))));
        GeoRender_ApplyMaterialState();
    }
    return 0;
}

/* mkdraft:func_82E04B28 begin */
extern Gfx *Gfx_AllocDisplayList(s32);

void func_82E04B28(s32 arg0) {
    Vtx *vertices;
    s32 image;
    s32 y;
    s32 height; // Counts 0xF0 down in step with y and is never read; the empty `if` at the end of the function keeps it live in $fp.
    s32 offset;
    s16 top;
    s16 bottom;
    s32 alpha;

    vertices = Gfx_AllocDisplayList(0xA00);
    height = 0xF0;
    y = 0x78;
    if (vertices != 0) {
        gSPDisplayList(D_800D0510++, D_82E05578);
        alpha = D_82E057E5;
        if (D_82E0567D < alpha) {
            alpha = D_82E0567D;
        }
        gDPSetEnvColor(D_800D0510++, 0xF0, 0xC8, 0x7D, alpha);
        offset = 0;
        image = arg0;
        for (; offset < 0x25800; offset += 0xF00) {
            top = y;
            Gfx_SetVertexAttributes(vertices, -0xA0, top, 0, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
            // The unsigned 6 keeps this subtraction a distinct expression from the loop update `y += -6`, so the
            // untruncated difference gets a register of its own instead of being reused from the loop tail; the
            // assignment keeps the low halfword. With a signed 6, uopt CSEs the two and diff score is 2230.
            bottom = y - 6U;
            Gfx_SetVertexAttributes(vertices + 1, -0xA0, bottom, 0, 0, 0xC0, 0xFF, 0xFF, 0xFF, 0xFF);
            Gfx_SetVertexAttributes(vertices + 2, 0xA0, bottom, 0, 0x2800, 0xC0, 0xFF, 0xFF, 0xFF, 0xFF);
            Gfx_SetVertexAttributes(vertices + 3, 0xA0, top, 0, 0x2800, 0, 0xFF, 0xFF, 0xFF, 0xFF);
            gDPSetTextureImage(D_800D0510++, G_IM_FMT_IA, G_IM_SIZ_16b, 320, image);
            gDPSetTile(D_800D0510++, G_IM_FMT_IA, G_IM_SIZ_16b, 0x50, 0, G_TX_LOADTILE, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
            gDPLoadSync(D_800D0510++);
            gDPLoadTile(D_800D0510++, G_TX_LOADTILE, 0, 0, 0x13F << 2, 5 << 2);
            gDPPipeSync(D_800D0510++);
            gDPSetTile(D_800D0510++, G_IM_FMT_IA, G_IM_SIZ_16b, 0x50, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
            gDPSetTileSize(D_800D0510++, G_TX_RENDERTILE, 0, 0, 0x13F << 2, 5 << 2);
            gSPVertex(D_800D0510++, vertices, 4, 0);
            gSP2Triangles(D_800D0510++, 0, 1, 2, 0, 0, 2, 3, 0);
            image += 0xF00;
            vertices += 4;
            y += -6;
            height += -6;
        }
    }
    if (height) { // FAKE: empty; keeps the write-only height counter in $fp. Without it that callee-saved register holds the hoisted 0xFD70013F instead and diff score is 2390.
    }
}
/* mkdraft:func_82E04B28 end */

s32 func_82E04E60(s32 arg0, s32 arg1) {
    if ((arg0 != 0) && (arg0 == 5)) {
        func_82E04B28((*(s32 *)((u8 *)(D_82E07600) + (8))));
        GeoRender_ApplyMaterialState();
    }
    return 0;
}
