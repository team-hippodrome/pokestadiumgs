#include "global.h"
#include <PR/os_internal_reg.h>
#include "62E0.h"
#include "57C0.h"
#include "dp_intro.h"


void SoftReset_ClearLines320(u16* buf) {
    int i, j;

    if (D_800CE040 <= 15) {
        // where is the framebuffer starting, based on the line number of the effect?
        u16* ptr = buf + D_800CE040 * 320;

        // iterate over and clear the 15 lines of the next frame during the effect.
        for (j = 0; j < 15; j++) {
            for (i = 0; i < 320; i++) {
                *ptr++ = 1;
            }
            ptr += (320 * 15); // move the framebuffer pointer to the next line to clear
                               // (down 15 lines).
        }
        osWritebackDCacheAll();
    }
}

void SoftReset_ClearLines640(u16* buf) {
    int i, j;

    if (D_800CE040 <= 15) {
        // where is the framebuffer starting, based on the line number of the effect?
        u16* ptr = buf + D_800CE040 * (640 * 2);

        // iterate over and clear the 15 lines of the next frame during the effect.
        for (j = 0; j < 15; j++) {
            for (i = 0; i < (640 * 2); i++) {
                *ptr++ = 1;
            }
            ptr += ((640 * 2) * 15); // move the framebuffer pointer to the next line to clear
                                     // (down 15 lines).
        }
        osWritebackDCacheAll();
    }
}

/* Fades the framebuffer's clear color to black over 16 steps after a reset
 * request.
 * pj64 (Dec 20 hunt on a382167): hit on Pre-NMI soft reset during Display_WaitForFrames. */
void SoftReset_FadeFramebuffer(void) {
    if (D_800CE040 <= 15) {
        if (D_800CE040 == 0) {
            u16 color = Display_GetFramebufferClearColor();

            D_800CE048 = (color >> 11) & 31;
            D_800CE04C = (color >> 6) & 31;
            D_800CE050 = (color >> 1) & 31;
        }


        Display_ClearFramebufferLine(((((D_800CE048 * (15 - D_800CE040)) >> 4) << 11) |
                       (((D_800CE04C * (15 - D_800CE040)) >> 4) << 6) |
                       (((D_800CE050 * (15 - D_800CE040)) >> 4) << 1) | 1) &
                          0xFFFF,
                      D_800CE040);
    }
}


extern void Sched_AddClient(void *);

/* Soft reset thread: after a pre-NMI, clears or fades the framebuffer for 16
 * retraces, then blanks the screen. */
void SoftReset_ThreadMain(UNUSED void *arg0) {
    f32 scale;
    struct_80001FE4 *temp_v0;

    __osSetFpcCsr(0x1000C01);
    Sched_AddClient(D_800CDA60);
    scale = 1.0f;
    while (1) {
        Sched_WaitClientQueue(D_800CDA60);
        if (((unk_D_800CD020_62E0 *)D_800CD020)->unk_A38 != 0) {
            if ((u32)((unk_D_800CDA60 *)D_800CDA60)->unk_5E0 < 16) {
                temp_v0 = func_80001FE4();
                if (temp_v0 != NULL) {
                    if (temp_v0->width == 320) {
                        SoftReset_ClearLines320(temp_v0->buf);
                    } else {
                        SoftReset_ClearLines640(temp_v0->buf);
                    }
                } else if (Display_IsCurrentFramebuffer()) {
                    SoftReset_FadeFramebuffer();
                } else {
                    SoftReset_ClearLines320(osViGetCurrentFramebuffer());
                }
                ((unk_D_800CDA60 *)D_800CDA60)->unk_5E0++;
            } else if (((unk_D_800CDA60 *)D_800CDA60)->unk_5E0 == 16) {
                osViBlack(1);
                osViSetYScale(scale);
                ((unk_D_800CDA60 *)D_800CDA60)->unk_5E0++;
            }
        }
    }
}

extern void Sched_InitClientQueue(void *, s32, s32);
void SoftReset_CreateThread(void) {
    Sched_InitClientQueue(D_800CDA60, 2, 1);
    ((unk_D_800CDA60 *)D_800CDA60)->unk_5E0 = 0;
    osCreateThread((OSThread *)D_800CDA60, 0x15, SoftReset_ThreadMain, NULL, &D_800CE040, 0x1E);
    osStartThread((OSThread *)D_800CDA60);
}
