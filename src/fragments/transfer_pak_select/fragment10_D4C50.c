#include "global.h"
#include "fragment10.h"
#include "3280.h"
#include "4420.h"
#include "47580.h"
#include "4CC20.h"
#include "65820.h"
#include "78D0.h"
#include "fragments/menu_widget_library/fragment11.h"
#include "26850.h"
#include "3A00.h"
extern void _bzero(void *, s32);


extern void func_82801510(void *, s32, s32, s32, s32);

void func_82800020(u8 *arg0, s16 *arg1, s32 arg2) {
    u8 *var_v0;

    _bzero(arg0, 192);
    ResourceManager_LoadTextureFile(341);
    ResourceManager_LoadTextureFile(54);
    *(s32 *)(arg0 + 180) = ResourceManager_LoadImage(arg1[0]);
    var_v0 = MainPool_AllocState(main_pool_get_available(), 0);
    *(void **)(arg0 + 8) = func_81600E28(var_v0, 1, 25);
    *(s16 **)(arg0 + 184) = arg1;
    MainPool_FinalizeAllocation(var_v0);
    func_82801510(arg0 + 12, arg1[1], arg2, *(s32 *)(arg1 + 2), *(s32 *)(arg0 + 180));
}

void func_828000CC(u8 *arg0) {
    s32 flags;

    BgStage_DrawFrame();
    func_81607408();
    // Word at +4 of the s16 parameter block that func_82800020 stores at +0xB8.
    flags = *(s32 *)(*(u8 **)(arg0 + 0xB8) + 4);
    if (flags & 0x80000) {
        func_816098B0(ResourceManager_GetTexture(341, 0), D_82802870);
    } else if (flags & 0x8000000) {
        func_816098B0(ResourceManager_GetTexture(340, 0), D_82802874);
    } else {
        func_81600F0C(*(s32 *)(arg0 + 0xB4), 0, 0, 640, 480);
    }
    func_82802224(arg0 + 0xC, *(s32 *)(arg0 + 8));
    BgStage_AdvanceFrame();
}

extern void func_82801BE8(void *, void *);
extern void func_81600B30(void *);
void func_8280018C(u8 *arg0, s32 arg1) {
    func_81600954(*(void **)(arg0 + 8));
    func_81600A34(*(void **)(arg0 + 8), *(s32 *)(arg0 + 0xB4), arg1 == 0, 0, 0, 640, 480);
    func_82801BE8(arg0 + 0xC, *(void **)(arg0 + 8));
    func_81600B30(*(void **)(arg0 + 8));
}

extern void StageLoader_RunFrames(s32);
extern s32 StageContext_GetFadeMode(void);
extern void StageFade_StartFromOpaque(s32);
extern void StageFade_StartFromTransparent(s32);
extern void StageContext_SetClearColor(u16);
extern void Audio_FadeOutMusic(s32);
s32 func_828001FC(u8 *arg0)
{
  s32 state = 0;
  s32 result = -2;
  s32 temp;
  u8 *view;
  view = arg0 + 0xC;
  if (((*((s32 *) (((u8 *) (*((s16 **) (arg0 + 0xB8)))) + 4))) & 0xC00000) && (!((*((s32 *) (((u8 *) (*((s16 **) (arg0 + 0xB8)))) + 4))) & 0x10000000)))
  {
    StageLoader_RunFrames(2);
    StageFade_StartFromOpaque(5);
  }
  do
  {
    temp = func_8280276C(view);
    Game_ReadInputs();
    func_816018CC(1);
    func_8280018C(arg0, state != 1);
    func_828000CC(arg0);
    switch (state)
    {
      case 0:
        if (result == (-2))
      {
        result = temp;
      }
        if (StageContext_GetFadeMode() == 0)
      {
        state = 1;
      }
        break;

      case 1:
        if (result == (-2))
      {
        result = temp;
      }
        if (result == (-2))
      {
        break;
      }
        if (result == (-1))
      {
        if ((*((s32 *) (((u8 *) (*((s16 **) (arg0 + 0xB8)))) + 4))) & 0xC00000)
        {
          state = 2;
          if ((*((s32 *) (((u8 *) (*((s16 **) (arg0 + 0xB8)))) + 4))) & 0x400000)
          {
            StageContext_SetClearColor(1);
          }
          else
            if ((*((s32 *) (((u8 *) (*((s16 **) (arg0 + 0xB8)))) + 4))) & 0x800000)
          {
            StageContext_SetClearColor(0xFFFF);
          }
          StageFade_StartFromTransparent(5);
          *((s32 *) (arg0 + 0xBC)) = 1;
        }
        else
        {
          state = 3;
        }
      }
      else
        if ((*((s32 *) (((u8 *) (*((s16 **) (arg0 + 0xB8)))) + 4))) & 0x3000000)
      {
        state = 2;
        if ((*((s32 *) (((u8 *) (*((s16 **) (arg0 + 0xB8)))) + 4))) & 0x1000000)
        {
          StageContext_SetClearColor(1);
        }
        else
          if ((*((s32 *) (((u8 *) (*((s16 **) (arg0 + 0xB8)))) + 4))) & 0x2000000)
        {
          StageContext_SetClearColor(0xFFFF);
        }
        StageFade_StartFromTransparent(5);
        *((s32 *) (arg0 + 0xBC)) = 1;
      }
      else
      {
        state = 3;
      }
        if (((result == (-1)) && ((*((s32 *) (((u8 *) (*((s16 **) (arg0 + 0xB8)))) + 4))) & 0x40000000)) || ((result >= 0) && ((*((s32 *) (((u8 *) (*((s16 **) (arg0 + 0xB8)))) + 4))) & 0x80000000)))
      {
        Audio_FadeOutAll(5);
      }
      else
        if (((result == (-1)) && ((*((s32 *) (((u8 *) (*((s16 **) (arg0 + 0xB8)))) + 4))) & 0x10000)) || ((result >= 0) && ((*((s32 *) (((u8 *) (*((s16 **) (arg0 + 0xB8)))) + 4))) & 0x40000)))
      {
        Audio_FadeOutMusic(5);
      }
        break;

      case 2:
        if (StageContext_GetFadeMode() == 1)
      {
        state = 3;
      }
        break;

    }

  }
  while (state != 3);
  return result;
}

/* mkdraft:fragment10_main begin */
extern s32 StageContext_Allocate(s32, s32, s32, s32, s32, s32);
extern u8 D_1000000[], D_446E30[], D_447D00[];
extern void StageContext_Activate(s32);
extern void StageLoader_EmitSegments(void);
extern void StageLoader_RunFrames(s32);
extern void StageLoader_WaitForRetrace(void);
extern void StageContext_Deactivate(void);
extern void func_80047610(void);
extern void func_8004C398(void);

s32 fragment10_main(s32 arg0, s16 *arg1) {
    s32 configuration;
    s32 result;

    main_pool_push_state(0x43535050);
    if ((*(s32 *)(arg1 + 2) << 5) >= 0) {
        Gfx_InitDisplayListBuffers(0x10000, 0);
        configuration = StageContext_Allocate(1, 0, 2, 0, 2, 1);
    }
    ResourceManager_Init(0x107);
    func_816031AC();
    ResourceManager_LoadTextureFile(0x154);
    Font_Init(0x1C, 0);
    Asset_LoadToSegment(((u32)D_1000000 & 0x0F000000) >> 24, D_446E30, D_447D00, 0);
    func_82800020(D_828029A0, arg1, arg0);
    if ((*(s32 *)(arg1 + 2) << 5) < 0) {
        StageLoader_EmitSegments();
    } else {
        StageContext_Activate(configuration);
    }
    result = func_828001FC(D_828029A0);
    if (D_82802A5C != 0) {
        StageLoader_RunFrames(2);
    }
    func_828027C0(D_828029AC);
    func_80047610();
    func_8004C398();
    if ((*(s32 *)(arg1 + 2) << 5) < 0) {
        StageLoader_WaitForRetrace();
    } else {
        StageContext_Deactivate();
        Gfx_FreeDisplayListBuffers();
    }
    main_pool_pop_state(0x43535050);
    return result;
}
/* mkdraft:fragment10_main end */
