#include "global.h"
#include "fragment45.h"
#include "4CC20.h"
#include "4F800.h"
#include "dp_intro.h"
#include "fragments/academy_shared_library/fragment43.h"
#include "3280.h"
#include "3A00.h"
#include "4EE50.h"
#include "8470.h"
#include "controller.h"


// Pointed to by D_8AB112F8 in .data; it opens this file's .rodata.
const char D_8AB11C90[] = "\n";

// Same code as func_8AB05A6C in fragment45_22AB80.c, but this copy draws only while
// the state D_8AB17408 (set by func_8AB0FF40) is 67, where the template tests its
// state D_8AB16958 against 8; the color is D_8AB1743C and the node D_8AB1740C.
//@src/fragments/45/fragment45_22AB80.c
s32 func_8AB0F760(s32 arg0, u8 *arg1) {
    s16 offset[2];
    s16 x;
    s16 y;
    u8 *color;

    color = D_8AB1743C;
    switch (arg0) {
    case 0:
        *(u16 *)(arg1 + 2) &= 0xFFFD;
        color[0] = 0xFF;
        color[1] = 0xFF;
        color[2] = 0;
        break;
    case 1:
        if (D_8AB17408 == 67) {
            UiTree_GetDrawOrigin(offset);
            x = *(s16 *)(arg1 + 8) + offset[0];
            y = *(s16 *)(arg1 + 0xA) + offset[1];
            func_8AB00BC4(x, y, D_8AB1269C / 2 + 1, color[0], color[1], color[2]);
            D_8AB1740C->unk_02 |= 2;
        } else {
            D_8AB1740C->unk_02 &= 0xFFFD;
        }
        break;
    }
    return 0;
}

extern void *D_8AB17254, *D_8AB17258;
extern void *D_8AB17360, *D_8AB17364, *D_8AB17368, *D_8AB1736C, *D_8AB17370, *D_8AB17374, *D_8AB17378, *D_8AB1737C;
extern void *D_8AB17414, *D_8AB1741C, *D_8AB17420, *D_8AB17424, *D_8AB17418;
extern void *D_8AB17428, *D_8AB1742C, *D_8AB17430, *D_8AB17434;
#ifdef VERSION_EU
// Layout nodes that only the European quiz layout has: "fki2", "WP01" and "WP02".
extern unk_D_8AB1740C *D_eu_8AB175A8;
extern unk_D_8AB1740C *D_eu_8AB175AC;
extern unk_D_8AB1740C *D_eu_8AB175B0;
#endif
extern s32 UiScript_Load(s32);
extern void UiScript_LoadResources(s32, s32);
extern s32 process_geo_layout(s32, void *);
extern void *func_8AC06D8C();
extern void UiNode_SetCallback(void *, void *, void *);
extern void func_8AC05E40(void *, s32, s32);
extern void func_8AC00270();
extern void func_8AC03D24();
extern s32 TextLabel_DrawCallback(s32, void *);
void *func_8AB0F87C(void) {
    s32 temp_v0;
    s32 i;
    s32 temp_v0_2;
    // Retail stores "scor" through ap, reloads it for the flag clear, and
    // reloads "mond" through bp; plain globals let IDO reuse the stored value.
    void **ap = &D_8AB17424;
    void **bp = &D_8AB1725C;

    temp_v0 = UiScript_Load(0xE0);
    UiScript_LoadResources(temp_v0, 0);
    temp_v0_2 = MainPool_AllocState(main_pool_get_available(), 0);
    D_8AB17250 = UiScript_Build(temp_v0_2, temp_v0);
    D_8AB17438 = (u8 *)process_geo_layout(temp_v0_2, &D_8AB112E0);
    MainPool_FinalizeAllocation(temp_v0_2);
    func_8AC06E98(D_8AB17250);
    D_8AB17250->unk_02 |= 1;
    D_8AB17250->unk_02 |= 2;
    D_8AB17254 = func_8AC06D8C(D_8AB17250, 0x6A6F6231);
    D_8AB17258 = func_8AC06D8C(D_8AB17250, 0x6A6F6232);
    UiNode_SetCallback(func_8AC06D8C(D_8AB17250, 0x6579655F), func_8AC00270, NULL);
    D_8AB1725C = func_8AC06D8C(D_8AB17250, 0x6D6F6E64);
    UiNode_SetCallback(D_8AB1725C, TextLabel_DrawCallback, D_8AB17260);
    func_8AB00B98(D_8AB1725C, -1);
    D_8AB11D00 = func_8AC06D8C(D_8AB17250, 0x6D657373);
    *(u16 *)((u8 *)D_8AB11D00 + 2) &= ~1;
    UiNode_SetCallback(D_8AB11D00, TextLabel_DrawCallback, D_8AB126A8);
    func_8AB00B98(D_8AB11D00, -1);
    D_8AB17360 = func_8AC06D8C(D_8AB17250, 0x70696331);
    D_8AB17364 = func_8AC06D8C(D_8AB17250, 0x70696332);
    D_8AB17368 = func_8AC06D8C(D_8AB17250, 0x70696333);
    D_8AB1736C = func_8AC06D8C(D_8AB17250, 0x70696334);
    D_8AB17370 = func_8AC06D8C(D_8AB17250, 0x70636E31);
    D_8AB17374 = func_8AC06D8C(D_8AB17250, 0x70636E32);
    D_8AB17378 = func_8AC06D8C(D_8AB17250, 0x70636E33);
    D_8AB1737C = func_8AC06D8C(D_8AB17250, 0x70636E34);
    D_8AB17410 = func_8AC06D8C(D_8AB17250, 0x676F6F6F);
    D_8AB17404 = func_8AC06D8C(D_8AB17250, 0x63646E62);
    UiNode_SetCallback(D_8AB17404, func_8AB0F760, NULL);
    D_8AB1740C = func_8AC06D8C(D_8AB17250, 0x666B6931);
    D_8AB1740C->unk_02 &= 0xFFFD;
#ifdef VERSION_EU
    D_eu_8AB175A8 = func_8AC06D8C(D_8AB17250, 0x666B6932);
    D_eu_8AB175AC = func_8AC06D8C(D_8AB17250, 0x57503031);
    D_eu_8AB175B0 = func_8AC06D8C(D_8AB17250, 0x57503032);
    D_eu_8AB175A8->unk_02 |= 2;
    D_eu_8AB175AC->unk_02 |= 2;
    D_eu_8AB175B0->unk_02 |= 2;
#endif
    D_8AB17414 = func_8AC06D8C(D_8AB17250, 0x7175736E);
    *(u16 *)((u8 *)D_8AB17414 + 2) &= 0xFFFD;
    D_8AB17428 = func_8AC06D8C(D_8AB17250, 0x73656E31);
    D_8AB1742C = func_8AC06D8C(D_8AB17250, 0x73656E32);
    D_8AB17430 = func_8AC06D8C(D_8AB17250, 0x73656E33);
    D_8AB17434 = func_8AC06D8C(D_8AB17250, 0x73656E34);
    for (i = 0; i < 3; i++) {
        *(u16 *)((u8 *)(&D_8AB1742C)[i] + 2) &= ~1;
    }
    D_8AB1741C = func_8AC06D8C(D_8AB17250, 0x6D6F6A30);
    D_8AB17420 = func_8AC06D8C(D_8AB17250, 0x6D6F6A31);
    *(u16 *)((u8 *)D_8AB1741C + 2) &= ~1;
    *(u16 *)((u8 *)D_8AB17420 + 2) &= ~1;
    D_8AB17380 = func_8AC06D8C(D_8AB17250, 0x61627531);
    func_8AC05E40(D_8AB17250, 0x61627531, (s32)D_8AB17388);
    func_8AC06400(D_8AB17388, D_8AB17380);
    func_8AC00DF4(D_8AB17250);
    D_8AB17418 = func_8AC06D8C(D_8AB17250, 0x70617070);
    UiNode_SetCallback(D_8AB17418, func_8AC03D24, NULL);
    *(s32 *)((u8 *)D_8AB17418 + 0x2C) = -0x2301;
    *(s32 *)((u8 *)D_8AB17418 + 0x30) = 0xFF;
    *ap = func_8AC06D8C(D_8AB17250, 0x73636F72);
    *(u16 *)((u8 *)D_8AB17424 + 2) &= ~1;
    *(u16 *)((u8 *)D_8AB17360 + 2) &= 0xFFFD;
    *(u16 *)((u8 *)D_8AB17364 + 2) &= 0xFFFD;
    *(u16 *)((u8 *)D_8AB17368 + 2) &= 0xFFFD;
    *(u16 *)((u8 *)D_8AB1736C + 2) &= 0xFFFD;
    *(u16 *)((u8 *)D_8AB17370 + 2) &= 0xFFFD;
    *(u16 *)((u8 *)D_8AB17374 + 2) &= 0xFFFD;
    *(u16 *)((u8 *)D_8AB17378 + 2) &= 0xFFFD;
    *(u16 *)((u8 *)D_8AB1737C + 2) &= 0xFFFD;
    ap = (void **)D_8AB1725C;
    *(u16 *)((u8 *)ap + 2) &= ~1;
    ap = (void **)*bp;
    *(u16 *)((u8 *)ap + 2) &= 0xFFFD;
    *(u16 *)((u8 *)D_8AB11D00 + 2) &= ~1;
    D_8AB12690 = 1;
    return D_8AB17250;
}

void func_8AB0FE08(void) {
}

/* mkdraft:func_8AB0FE10 begin */
extern void func_8AB00B78(s32);
extern s32 func_8AB10D28();


// Runs one update step of stage state arg0 and returns the next state. Each
// handler is launched with mode 1 and its result becomes the state that the
// epilogue tests, so the argument is reused as the return value.


s32 func_8AB0FE10(s32 arg0) {
    switch (arg0) {
    case 61:
        arg0 = func_8AB1007C(1);
        break;
    case 62:
        arg0 = func_8AB100E0(1);
        break;
    case 63:
        arg0 = func_8AB10144(1);
        break;
    case 64:
        arg0 = func_8AB10248(1);
        break;
    case 65:
        arg0 = func_8AB103B0(1);
        break;
    case 66:
        arg0 = func_8AB104FC(1);
        break;
    case 67:
        arg0 = func_8AB1075C(1);
        break;
    case 68:
        arg0 = func_8AB10AD0(1);
        break;
    case 70:
        arg0 = func_8AB10D30(1);
        break;
    case 69:
        arg0 = func_8AB10D28(1);
        break;
    case 71:
        arg0 = func_8AB10DE4(1);
        break;
    case 73:
        arg0 = func_8AB10F14(1);
        break;
    }
    if ((arg0 == 63) && (*(u16 *)((u8 *)D_80087200 + 8) & 0x4000)) {
        func_8AB00B78(3);
        arg0 = func_8AB100E0(0);
    }
    return arg0;
}
/* mkdraft:func_8AB0FE10 end */

// Declared without a prototype: func_8AB10D28 (defined below) takes no parameters, but this call
// site loads 2 into $a0 like the other state handlers.
extern s32 func_8AB10D28();
void func_8AB0FF40(s32 state) {
    D_8AB17408 = state;
    func_8AC00F04(D_8AB11D08);
    UiTree_Draw(D_8AB17250);
    switch (state) {
    case 61:
        func_8AB1007C(2);
        break;
    case 62:
        func_8AB100E0(2);
        break;
    case 63:
        func_8AB10144(2);
        break;
    case 64:
        func_8AB10248(2);
        break;
    case 65:
        func_8AB103B0(2);
        break;
    case 66:
        func_8AB104FC(2);
        break;
    case 67:
        func_8AB1075C(2);
        break;
    case 68:
        func_8AB10AD0(2);
        break;
    case 70:
        func_8AB10D30(2);
        break;
    case 69:
        func_8AB10D28(2);
        break;
    case 71:
        func_8AB10DE4(2);
        break;
    case 73:
        func_8AB10F14(2);
        break;
    }
}

s32 func_8AB1005C(void) {
    return func_8AB1007C(0);
}


s32 func_8AB1007C(s32 arg0) {
    s32 result = 0x3D;

    switch (arg0) {
    case 0:
        func_8AB04AE4();
        break;
    case 1:
        if (StageContext_GetFadeMode() == 0) {
            result = func_8AB10144(0);
        }
        break;
    }
    return result;
}

s32 func_8AB100E0(s32 arg0) {
    s32 result = 0x3E;

    switch (arg0) {
    case 0:
        StageFade_StartFromTransparent(5);
        break;
    case 1:
        if (StageContext_GetFadeMode() == 1) {
            result = 0;
        }
        break;
    }
    return result;
}


extern void Audio_PlayMusic(s32);
extern void func_8AB00B78(s32);
s32 func_8AB10144(s32 arg0) {
    s32 result = 63;
    s32 buttons;

    switch (arg0) {
    case 0:
        Text_FormatString(D_8AB126A8, 256, 57, 652);
        *(u16 *)((u8 *)D_8AB11D00 + 2) |= 1;
        func_8AC06400(D_8AB17388, D_8AB17380);
        D_8AB17380->unk_02 |= 1;
        break;
    case 1:
        func_8AC063AC(D_8AB17388, D_8AB1268E);
        buttons = *(u16 *)((u8 *)D_80087200 + 8);
        if (buttons & 0x8000) {
            D_8AB17380->unk_02 &= ~1;
            Audio_PlayMusic(20);
            result = func_8AB103B0(0);
        } else if (buttons & 0x4000) {
            result = func_8AB100E0(0);
            func_8AB00B78(3);
        }
        break;
    }
    return result;
}

extern void func_87F005F0(f32, f32);
extern void func_87F006BC(void);
extern u32 func_87F006AC(void);
extern void Audio_FadeOutMusic(s32);
extern void Geo_RenderRootNode(u8 *);
s32 func_8AB10248(s32 arg0) {
    s32 result = 64;

    switch (arg0) {
    case 0:
        func_87F005F0((f32)(D_8AB17410->unk_08 - 320),
                     (f32)(240 - D_8AB17410->unk_0A));
        Text_FormatString(D_8AB126A8, 256, 57, 358);
        D_8AB17400 = 3;
        Audio_FadeOutMusic(90);
        break;
    case 1:
        func_87F006BC();
        switch ((s16)func_87F006AC()) {
        case 1:
            func_8AB00BA4(100, D_8AB17400, 0);
            D_8AB17400 -= 1;
            break;
        case 2:
            func_8AB00BA4(100, D_8AB17400, 0);
            D_8AB17400 -= 1;
            break;
        case 3:
            Audio_PlayMusic(20);
            result = func_8AB103B0(0);
            break;
        }
        break;
    case 2:
        Geo_RenderRootNode(D_8AB17438);
        break;
    }
    return result;
}

s32 func_8AB103B0(s32 arg0) {
    s32 result;
    s16 *counter;

    counter = &D_8AB17440;
    result = 65;
    switch (arg0) {
    case 0:
        func_8AB00BA4(0x10006, 0, 0);
        *counter = 0;
        if (D_8AB12694 > 0) {
            *(u16 *)((u8 *)D_8AB11D00 + 2) |= 1;
            func_8004C594(2, D_8AB12694 + 1);
            if (D_8AB12694 < 9) {
                Text_FormatString(D_8AB126A8, 256, 57, func_8AB023EC(9) + 377);
            } else {
                Text_FormatString(D_8AB126A8, 256, 57, 386);
            }
        } else {
            *(u16 *)((u8 *)D_8AB11D00 + 2) &= ~1;
        }
        func_8AB04AE4();
        D_8AB1725C->unk_02 &= ~1;
        break;
    case 1:
        *counter += 1;
        if (*counter >= 45) {
            result = func_8AB104FC(0);
        }
        break;
    }
    return result;
}

s32 func_8AB104FC(s32 mode) {
    s32 id = 66;
    s32 i;
    u8 *p;
    u8 *q;

    switch (mode) {
        case 0:
            func_8AB03394();
            TextChoice_ShuffleAndRefresh();
            D_8AB17442 = 1;
            D_8AB17444 = 0;
            _bzero(D_8AB17260, 256);
            D_8AB12694++;
            if (D_8AB12694 >= US_JP(269, 274)) {
                D_8AB12694 = 0;
            }
            for (i = 0; i < 4; i++) {
                *(u16 *)(D_8AB12678[i] + 2) |= 1;
            }
            D_8AB1725C->unk_02 |= 1;
            *(u16 *)((u8 *)D_8AB11D00 + 2) &= ~1;
            func_8AB04AE4();
#ifdef VERSION_EU
            D_eu_8AB175A8->unk_02 |= 2;
            D_eu_8AB175AC->unk_02 |= 2;
            D_eu_8AB175B0->unk_02 |= 2;
#endif
            func_8004C594(2, D_8AB12694);
            break;
        case 1:
            Text_FormatString(D_8AB17260, 256, *(u16 *)((u8 *)D_8AB11D00 + 0x30), *(u16 *)((u8 *)D_8AB11D00 + 0x32));
            // Walk D_8AB17442 characters (one byte for ASCII and '\n', two for a
            // high-bit lead byte) and cut the string after them.
            p = D_8AB17260;
            for (i = 0; i < D_8AB17442; i++) {
                q = p;
                if (*p == 0) {
                    D_8AB17444 = 1;
                    break;
                }
                if (*p == '\n') {
                    p++;
                } else if ((*p & 0x80) == 0) {
                    p++;
                } else {
                    p += 2;
                }
            }
            *p = 0;
            if ((D_8AB1268C & 1) == 0) {
                // q points at the last character examined; D_8AB112F8 points at "\n" (D_8AB11C90).
                if (HAL_Strcmp(q, D_8AB112F8) == 0) {
                    func_8AB00BA4(0x1000D, 0, 0);
                } else {
                    func_8AB00BA4(0x1000C, 0, 0);
                }
                D_8AB17442++;
            }
            if (D_8AB17444 == 1) {
                id = func_8AB1075C(0);
            }
            break;
        case 2:
            break;
    }
    return id;
}

/* mkdraft:func_8AB1075C begin */


s32 func_8AB1075C(s32 arg0) {
    s32 i;
    s32 result;
    s16 handled;
    s16 parameter;
#ifdef VERSION_JP
    s32 *frames = &D_8AB17448;
#endif

    result = 67;
    switch (arg0) {
    case 0:
        TextPanels_UpdateVisibility();
        D_8AB1269C = 20;
#ifdef VERSION_EU
        D_eu_8AB175A8->unk_02 &= 0xFFFD;
        D_eu_8AB175AC->unk_02 &= 0xFFFD;
        D_eu_8AB175B0->unk_02 &= 0xFFFD;
#endif
#ifdef VERSION_JP
        *frames = 0;
#else
        D_8AB17448 = 0;
#endif
        break;
    case 1:
        // 0 while no choice row was taken this frame, 1 once a row was taken or the
        // countdown below ran out. A set value suppresses the two countdown beeps and
        // selects the transition to func_8AB10AD0.
        handled = 0;
        func_8AB01728();
        if (*(u16 *)((u8 *)D_80087200 + 8) & 8) {
            if (D_8AB1269A == 0) {
                TextRow_SetOrangeState(0);
            } else {
                func_8AB03DFC(0, 0);
            }
            handled = 1;
            func_8AB00B98(D_8AB12668[0], 0xFFFF00FF);
        } else {
            if (*(u16 *)((u8 *)D_80087200 + 8) & 1) {
                if (D_8AB1269A == 1) {
                    TextRow_SetOrangeState(0);
                } else {
                    func_8AB03DFC(0, 1);
                }
                handled = 1;
                func_8AB00B98(D_8AB1266C, 0xFFFF00FF);
            } else if (*(u16 *)((u8 *)D_80087200 + 8) & 4) {
                if (D_8AB1269A == 2) {
                    TextRow_SetOrangeState(0);
                } else {
                    func_8AB03DFC(0, 2);
                }
                handled = 1;
                func_8AB00B98(D_8AB12670, 0xFFFF00FF);
            } else if (*(u16 *)((u8 *)D_80087200 + 8) & 2) {
                if (D_8AB1269A == 3) {
                    TextRow_SetOrangeState(0);
                } else {
                    func_8AB03DFC(0, 3);
                }
                handled = 1;
                func_8AB00B98(D_8AB12674, 0xFFFF00FF);
            }
        }
        TextHighlight_AnimateScales();
        func_8AB04038();
#ifdef VERSION_JP
        // *frames counts frames and Display_GetRefreshRate returns the refresh rate (60 or
#else
        // D_8AB17448 counts frames and Display_GetRefreshRate returns the refresh rate (60 or
#endif
        // 50), so this ticks the countdown four times a second. func_8AB09BD8 runs the
        // same countdown.
        //@src/fragments/45/fragment45_22AB80.c
#ifdef VERSION_JP
        if ((*frames % (60 / 4)) == 0) {
#else
        if ((D_8AB17448 % (Display_GetRefreshRate() / 4)) == 0) {
#endif
            D_8AB1269C -= 1;
            if (D_8AB1269C < 0) {
                D_8AB1269C = 0;
                // Each choice row is a 0x94-byte record; a row whose s16 at +4 is 0
                // gets 2 instead. D_8AB12F00 ends the four-row array.
                i = 0;
                do {
                    if (*(s16 *)(D_8AB12CB0 + i * 148 + 4) == 0) {
                        *(s16 *)(D_8AB12CB0 + i * 148 + 4) = 2;
                    }
                    i++;
                } while (D_8AB12F00 != D_8AB12CB0 + i * 148);
                if (handled == 0) {
                    func_8AB00BA4(0x65, 0, 0);
                }
                handled = 1;
            }
        }
#ifdef VERSION_JP
        if ((*frames % ((60 / 4) * 2)) == 0) {
#else
        if ((D_8AB17448 % ((Display_GetRefreshRate() / 4) * 2)) == 0) {
#endif
            parameter = D_8AB1269C / 2 + 1;
            if (handled == 0) {
                func_8AB00BA4(0x65, parameter, 0);
            }
        }
        if (handled == 1) {
            result = func_8AB10AD0(0);
        }
#ifdef VERSION_JP
        *frames += 1;
#else
        D_8AB17448 += 1;
#endif
        break;
    case 2:
        break;
    }
    return result;
}
/* mkdraft:func_8AB1075C end */

/* mkdraft:func_8AB10AD0 begin */


s32 func_8AB10AD0(s32 arg0) {
    s16 *counter = &D_8AB1744C;
    s32 result = 0x44;
    s32 i;
    s32 j;
    void *obj;

    switch (arg0) {
    case 0:
        *counter = 0;
        i = 0;
        do {
            obj = *(void **)(D_8AB12CB0 + i * 0x94 + 0x14);
            i++;
            if (obj != 0) {
                *(u16 *)((u8 *)obj + 2) |= 1;
            }
        } while ((u32)(D_8AB12CB0 + i * 0x94) < (u32)D_8AB12F00);
        if (*(s16 *)(D_8AB12CB0 + 4) == 1) {
            *(s32 *)(D_8AB12CB0 + 0x84) = 0xFF500080;
            *(s16 *)(D_8AB12CB0 + 0x3E) = 0;
            func_8AC002D8(D_8AB11D0C[3], (s16)(*(s8 *)(D_8AB11D0C + 0x15) - 1), 1);
            *(u8 *)(D_8AB11D0C + 0x1A) = 0;
            if (Fragment43_TryGrantCompletionReward(D_8AB11D0C[3]) != 0) {
                *(u8 *)(D_8AB11D0C + 0x1A) = 1;
            }
            if (*(s8 *)(D_8AB11D0C + 0x16) == D_8AB11D0C[3]) {
                // FAKE: the pointer copy and its reload after the first store reproduce
                // retail 0x235D70 (`or v0,a3,zero`) and 0x235D80 (`lw v0,0(t0)`); each
                // byte-clear test reads the same byte through either base.
                u8 *p;

                p = D_8AB11D0C;
                if (*(s8 *)(D_8AB11D0C + 0x15) == *(s8 *)(p + 4)) {
                    *(u8 *)(p + 4) = 0;
                }
                p = D_8AB11D0C;
                if (*(s8 *)(D_8AB11D0C + 0x15) == *(s8 *)(p + 5)) {
                    *(u8 *)(p + 5) = 0;
                }
                for (j = 2; j != 0xA; j += 4) {
                    if (*(s8 *)(D_8AB11D0C + 0x15) == *(s8 *)(D_8AB11D0C + j + 4)) {
                        *(u8 *)(D_8AB11D0C + j + 4) = 0;
                    }
                    if (*(s8 *)(D_8AB11D0C + 0x15) == *(s8 *)(D_8AB11D0C + j + 5)) {
                        *(u8 *)(D_8AB11D0C + j + 5) = 0;
                    }
                    if (*(s8 *)(D_8AB11D0C + 0x15) == *(s8 *)(D_8AB11D0C + j + 6)) {
                        *(u8 *)(D_8AB11D0C + j + 6) = 0;
                    }
                    if (*(s8 *)(D_8AB11D0C + 0x15) == *(s8 *)(D_8AB11D0C + j + 7)) {
                        *(u8 *)(D_8AB11D0C + j + 7) = 0;
                    }
                }
            }
        } else {
            *(s32 *)(D_8AB12CB0 + 0x84) = 0x1E82FF80;
            *(u16 *)(D_8AB12CB0 + 0x3E) = 1;
        }
#ifdef VERSION_EU
        D_eu_8AB175A8->unk_02 |= 2;
        D_eu_8AB175AC->unk_02 |= 2;
        D_eu_8AB175B0->unk_02 |= 2;
#endif
        break;
    case 1:
        *counter += 1;
        TextHighlight_AnimateScales();
#ifdef VERSION_JP
        if (*counter == 60 / 4) {
#else
        if (*counter == Display_GetRefreshRate() / 4) {
#endif
            func_8AB00BA4(0x66, 0, 0);
        }
        if (*counter >= 0x1F) {
            result = func_8AB10D30(0);
        }
        break;
    case 2:
        break;
    }
    return result;
}
/* mkdraft:func_8AB10AD0 end */

s32 func_8AB10D28(void) {
    return 0x45;
}

s32 func_8AB10D30(s32 arg0) {
    s32 result = 70;
    s16 *counter = &D_8AB1744E;
    u8 **panel;

    switch (arg0) {
    case 0:
        *counter = 0;
        func_8AB01FBC();
        break;
    case 1:
        *counter += 1;
        TextHighlight_AnimateScales();
        if (*counter >= 11) {
            panel = D_8AB12668;
            do {
                func_8AB00B98(*panel, -1U);
                panel++;
            } while (panel != D_8AB12678);
            result = func_8AB10DE4(0);
        }
        break;
    }
    return result;
}

extern void Audio_FadeOutMusic(s32);
s32 func_8AB10DE4(s32 arg0) {
    s16 *counter = &D_8AB17450;
    s32 result = 71;
    s32 i;

    switch (arg0) {
    case 0:
        *counter = 0;
        *(u16 *)((u8 *)D_8AB11D00 + 2) |= 1;
        func_8AB04AE4();
        Text_FormatString(D_8AB126A8, 256, 57, 389);
        D_8AB1725C->unk_02 &= ~1;
        for (i = 0; i < 4; i++) {
            *(u16 *)(D_8AB12678[i] + 2) &= ~1;
        }
        func_8AB00BA4(65550, 0, 0);
        Audio_FadeOutMusic(40);
        break;
    case 1:
        *counter += 1;
        TextHighlight_AnimateScales();
        if (*counter >= 61) {
            result = func_8AB10F14(0);
        }
        break;
    }
    return result;
}


extern void Audio_PlayMusic(s32);
extern void func_8AB00B78(s32);
s32 func_8AB10F14(s32 arg0) {
    s32 result = 73;

    switch (arg0) {
    case 0:
        D_8AB17452 = 0;
        D_8AB1725C->unk_02 &= ~1;
        if (D_8AB12CB4 == 1) {
            Text_FormatString(D_8AB126A8, 256, 57, 16);
        } else {
            Text_FormatString(D_8AB126A8, 256, 57, 17);
        }
        *(u16 *)((u8 *)D_8AB11D00 + 2) |= 1;
        func_8AB04AE4();
#ifdef VERSION_EU
        D_eu_8AB175A8->unk_02 |= 2;
        D_eu_8AB175AC->unk_02 |= 2;
        D_eu_8AB175B0->unk_02 |= 2;
#endif
        Audio_PlayMusic(7);
        D_8AB17380->unk_02 |= 1;
        func_8AC06400(D_8AB17388, D_8AB17380);
        break;
    case 1:
        func_8AC063AC(D_8AB17388, D_8AB1268E);
        if (*(u16 *)((u8 *)D_80087200 + 8) & 0x8000) {
            D_8AB17380->unk_02 &= ~1;
            result = func_8AB100E0(0);
            func_8AB00B78(194);
        }
        break;
    }
    return result;
}
