#include "global.h"
#include "fragment31.h"
#include "fragments/pokemon_lab_support/fragment29.h"
#include "3E40.h"
#include "controller.h"
#include "fragment30_globals.h"


extern void Input_SetRepeatController(s32);


void func_88228D80(void) {
    Input_SetRepeatController(D_80087200);
    D_880068B8 = 0;
}


void func_88228DA8(void) {
    Cleanup_88228DA8 *state = (Cleanup_88228DA8 *)D_882348A0;

    if (state->selected != 0) {
        state->callback();
    } else {
        Input_SetRepeatController(D_80087200);
        func_88001900();
        D_880068B4 = 1;
    }
    Util_Free((s32)D_882348A0);
}

void func_88228E14(void) {
    void *state;

    state = (u8 *)D_882348A0 + 0x20;
    if (*(u16 *)((u8 *)D_80087200 + 8) & 0x4000) {
        Audio_PlayCue(72);
        func_88004990(**(u8 **)D_882348A0, 0);
        D_880068B8 = 1;
        *((u8 *)D_882348A0 + 0x60) = 0;
    } else if (*(u16 *)((u8 *)D_80087200 + 8) & 0x8000) {
        func_88004990(**(u8 **)D_882348A0, 0);
        D_880068B8 = 1;
        *((u8 *)D_882348A0 + 0x60) = 2 - *(s16 *)((u8 *)state + 0x28);
        if (*(s16 *)((u8 *)state + 0x28) == 1) {
            Audio_PlayCue(302);
        } else {
            Audio_PlayCue(72);
        }
    } else {
        func_88002720((u8 *)state + 0x28, *(u16 *)((u8 *)state + 0xC), (u8 *)state + 0x2C);
    }
}

extern void func_8821D930(s32);
void func_88228F08(void) {
    func_8821D930((((u8 *)D_882348A0) + 4));
}

s32 Text_GetString(s32, s32);
s32 func_88002AA8(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, void *);
s32 func_88004804(void *, s32, s16, s16, s32, s32, s32, s32, s32, s32 *, s32 *, s32 *, s32 *, s32, s32);


// Same code as fragment31_19BCA0's func_88228BCC on a 0x68-byte state at D_882348A0;
// GS loads three menu strings (39, 4-6) instead of two, passes func_88002AA8 a
// {1, &D_88233900} pair instead of D_88006020, and keeps arg2 at 0x64.
//@src/fragments/31/fragment31_19BCA0.c
void func_88228F30(s16 arg0, s16 arg1, s32 arg2)
{
  u8 i;
  struct { s32 count; s32 *data; } options;

  D_882348A0 = Util_Malloc(0x68);
  for (i = 0; i < 3; i++) {
    ((s32 *) (((u8 *) D_882348A0) + 0x54))[i] = Text_GetString(0x27, i + 4);
  }
  options.count = 1;
  options.data = &D_88233900;
  func_88002AA8(((u8 *)D_882348A0) + 0x20, 0, ((u8 *)D_882348A0) + 0x54, 3, 8, 1, 6, 0, 0, 0, 0, 0, 1, &options);
  D_882348A0->unk_0C = Text_GetString(0x27, 2);
  D_882348A0->unk_08 = 0;
  D_882348A0->unk_10 = 4;
  D_882348A0->unk_14 = 1;
  D_882348A0->unk_16 = 4;
  D_882348A0->unk_00 = (void *) ((func_88004804(((u8 *)D_882348A0) + 4, 2, arg0, arg1, 4, 1, 0xDC, 0xDC, 0xB4, &func_88228E14, &func_88228F08, &func_88228D80, &func_88228DA8, 0, 0) * 0x4C) + ((u8 *)&D_8800ED50));
  D_880068B4 = 0;
  D_882348A0->unk_64 = arg2;
}
