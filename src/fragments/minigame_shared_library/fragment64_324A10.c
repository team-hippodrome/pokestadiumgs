#include "global.h"
#include "controller.h"
#include "fragment64.h"
#include "4EE50.h"
#include "dp_intro.h"
#include "3280.h"
#include "3A00.h"


/* mkdraft:func_87F01DA0 begin */


void func_87F00944(void *arg0, Color_RGBA8_u32 c1, Color_RGBA8_u32 c2, s32 arg3);


s32 func_87F01DA0(s32 arg0, void *arg1) {
    s32 flag;
    Color_RGBA8_u32 c1;
    Color_RGBA8_u32 c2;
    // FAKE: unused locals that widen the frame to 0x30 so c1, c2 and the callee's
    // color home slots land at 0x24/0x28; without them the object differs in its
    // stack offsets (score 90).
    Color_RGBA8_u32 t1;
    Color_RGBA8_u32 t2;

    flag = 0;
    switch (arg0) {
    case 0:
        (*(u16 *)((u8 *)arg1 + 2)) &= 0xFFFD;
        break;
    case 1:
        switch (*(u32 *)((u8 *)arg1 + 0x20)) {
        case 0:
            if (*(s32 *)((u8 *)D_87F11980 + 0xC) == 1) {
                flag = 1;
            }
            break;
        case 1:
            if (*(s32 *)((u8 *)D_87F11980 + 0xC) == 2) {
                flag = 1;
            }
            break;
        case 2:
            if (*(s32 *)((u8 *)D_87F11980 + 0xC) == 3) {
                flag = 1;
            }
            break;
        }
        c1.rgba = 0xFFFFEBAA;
        c2.rgba = 0xAA5A00FF;
        func_87F00944(arg1, c1, c2, flag);
        break;
    }
    return 1;
}
/* mkdraft:func_87F01DA0 end */

void func_87F01E8C(s32 arg0, u8 *arg1) {
    s32 flag;
    u32 mode;

    switch (arg0) {
        case 0:
            *(u16 *)(arg1 + 2) &= 0xFFFD;
            break;
        case 1:
            mode = *(u32 *)(arg1 + 0x20);
            switch (mode) {
                case 0:
                    flag = 1;
                    break;
                case 1:
                    flag = 2;
                    break;
                case 2:
                    flag = 3;
                    break;
            }
            if (flag == *(u32 *)((u8 *)D_87F11980 + 0xC)) {
                *(u16 *)(arg1 + 2) |= 2;
            } else {
                *(u16 *)(arg1 + 2) &= 0xFFFD;
            }
            break;
    }
}

/* mkdraft:func_87F01F34 begin */
extern void func_87F0E390(u8 *, s32);
extern s32 UiScript_Load(s32);
extern void UiScript_LoadResources(u8 *, s32 *);
extern void func_87F0AB08(s32, s32, void (*)(s32, u8 *), s32);
extern void func_87F0AA80(s32, s32, void *);


void func_87F01F34(s32 arg0) {
    s32 state;
    s32 pad[7]; // FAKE: fills the frame to 0x58 and puts state at 0x54; scores 98 without it.
    void (*callback)(s32, u8 *); // FAKE: unreferenced; its home at 0x24 sets the frame to 0x58 and the saved-callback slot to 0x24; scores 50 without it.
    s32 temp_v0;
    s32 temp_v0_2;

    D_87F11980 = (unk_D_87F11980 *)&D_87F11988;
    *(s32 *)((u8 *)D_87F11980 + 0xC) = 1;
    *(s32 *)((u8 *)D_87F11980 + 0x10) |= 0x10000000;
    ((u8 *)D_87F11980)[0x28] = 0;
    func_87F0E390((u8 *)D_87F11980 + 0x14, arg0);
    temp_v0 = UiScript_Load(0x75);
    *(s32 *)D_87F11980 = temp_v0;
    if (temp_v0 != 0) {
        temp_v0_2 = MainPool_AllocState(main_pool_get_available(), 0);
        state = temp_v0_2;
        *(s32 *)((u8 *)D_87F11980 + 4) = UiScript_Build(temp_v0_2, *(s32 *)D_87F11980);
        MainPool_FinalizeAllocation(state);
        UiScript_LoadResources(*(u8 **)D_87F11980, (s32 *)((u8 *)D_87F11980 + 8));
        func_87F0AB08(*(s32 *)((u8 *)D_87F11980 + 4), 0x504E4331, func_87F01DA0, 0);
        func_87F0AB08(*(s32 *)((u8 *)D_87F11980 + 4), 0x504E4332, func_87F01DA0, 1);
        func_87F0AB08(*(s32 *)((u8 *)D_87F11980 + 4), 0x504E4333, func_87F01DA0, 2);
        func_87F0AB08(*(s32 *)((u8 *)D_87F11980 + 4), 0x504B4D33, func_87F01E8C, 0);
        func_87F0AB08(*(s32 *)((u8 *)D_87F11980 + 4), 0x504B4D34, func_87F01E8C, 1);
        func_87F0AB08(*(s32 *)((u8 *)D_87F11980 + 4), 0x504B4D32, func_87F01E8C, 2);
        func_87F0AA80(*(s32 *)((u8 *)D_87F11980 + 4), 0x504B4D33, &D_87F1121C);
        func_87F0AA80(*(s32 *)((u8 *)D_87F11980 + 4), 0x504B4D34, &D_87F11298);
        func_87F0AA80(*(s32 *)((u8 *)D_87F11980 + 4), 0x504B4D32, &D_87F11234);
    }
}
/* mkdraft:func_87F01F34 end */

/* mkdraft:func_87F02104 begin */
extern void Audio_PlayDefaultSound(u16);

s32 func_87F02104(void) {
    s32 result;
    u8 *p;
    s32 input_flags;
    u16 buttons;
    s32 i;

    result = 0;
    input_flags = func_87F0E610(((u8 *)D_87F11980) + 0x14, (u8 *)(Display_GetRefreshRate() * 2));
    buttons = input_flags;

    if (*(u32 *)(((u8 *)D_87F11980) + 0x10) & 0x10000000) {
        *(u32 *)(((u8 *)D_87F11980) + 0x10) &= 0xEFFFFFFF;
        p = (u8 *)D_800CE060;
        for (i = 0; i != 8; i += 2) {
            *(u16 *)(((u8 *)D_87F11980) + i + 0x20) = ((ControllerState *)p)->flags;
            Cont_EnableStickAsDpad((ControllerState *)p);
            p += sizeof(ControllerState);
        }
        if (*(u8 *)(*(u8 **)(((u8 *)D_87F11980) + 0x18) + US_JP(0x2182, 0x201A)) != 0) {
            *(s32 *)(((u8 *)D_87F11980) + 0xC) = 1;
        } else {
            *(s32 *)(((u8 *)D_87F11980) + 0xC) = 2;
        }
        ((u8 *)D_87F11980)[0x28] = 0;
    }

    if (buttons & 0x8000) {
        s32 mode = *(s32 *)(((u8 *)D_87F11980) + 0xC);
        result = mode;
        if (mode == 1) {
            *(u32 *)(((u8 *)D_87F11980) + 0x10) |= 0x10000000;
        }
        p = (u8 *)D_800CE060;
        for (i = 0; i < 4; i++) {
            ((ControllerState *)p)->flags = *(u16 *)(((u8 *)D_87F11980) + 0x20 + i * 2);
            p += sizeof(ControllerState);
        }
        Audio_PlayDefaultSound(0xCF02);
    } else {
        *(s32 *)(((u8 *)D_87F11980) + 0xC) = *(s32 *)(((u8 *)D_87F11980) + 0xC)
            + ((buttons & 0x400) > 0) - ((buttons & 0x800) > 0);
        if (*(s32 *)(((u8 *)D_87F11980) + 0xC) <= 0) {
            *(s32 *)(((u8 *)D_87F11980) + 0xC) = 3;
        }
        if (*(s32 *)(((u8 *)D_87F11980) + 0xC) >= 4) {
            *(s32 *)(((u8 *)D_87F11980) + 0xC) = 1;
        }
        if (buttons & 0xC00) {
            Audio_PlayDefaultSound(0xCF01);
        }
    }

    if (*(u8 *)(((u8 *)D_87F11980) + 0x28) < 0xA0) {
        *(u8 *)(((u8 *)D_87F11980) + 0x28) = *(u8 *)(((u8 *)D_87F11980) + 0x28) + 0x14;
    } else {
        *(u8 *)(((u8 *)D_87F11980) + 0x28) = 0xB4;
    }
    return result;
}
/* mkdraft:func_87F02104 end */

extern void func_87F08FA0(u8); extern void UiTree_Draw(void *); void func_87F022F0(void) { func_87F08FA0(((u8 *)D_87F11980)[0x28]); UiTree_Draw(*(void **)((u8 *)D_87F11980 + 4)); }

void func_87F02328(void) { ((u8 *)D_87F11980)[0x28] = 0; }
