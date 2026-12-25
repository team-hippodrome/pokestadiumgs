#include "global.h"
#include "geo.h"
#include "controller.h"
#include "fragment69.h"
#include "47580.h"
#include "3FBE0.h"
#include "8470.h"
#include "4CC20.h"
#include "3A00.h"
#include "39C70.h"
#include "4AC10.h"
#include "35D40.h"
#include "3280.h"
#include "44E70.h"
#include "7A50.h"
#include "3EA20.h"
#include "4420.h"
#include "36220.h"
#include "65820.h"

// 0x81-entry table, DMA-loaded by func_8F1027F8 and given defaults by
// func_8F100E78. This TU owns it: as1 shares one lui for
// stores within its first 8 bytes, which only happens for TU-defined objects.
static Frag69Entry D_8F1DEE68[0x81];


s32 func_8F10008C(s32 arg0, SceneDirectionalLight *arg1);
s32 func_8F1000F4(s32 arg0, SceneDirectionalLight *arg1);

extern u8 D_1000000[];

u32 D_8F103900[] = {
    0x0C00FFFF, 0x05000000, 0x0B00001E, 0x00000000, 0x014000F0, 0x00000000, 0x0000000A, 0x000004E2,
    0x05000000, 0x0D000000, 0x05000000, 0x14000000, 0x002D0019, 0xFFFFFF28, 0x08000000, (u32)func_8F10008C,
    0x00000000, 0x14000000, 0x002D0019, 0x80808028, 0x08000000, (u32)func_8F1000F4, 0x00000000, 0x16646464,
    0x0F000003, 0x05000000, 0x0A000000, (u32)&D_80126420, 0x06000000, 0x06000000, 0x06000000, 0x06000000,
    (u32)D_1000000,
};
s32 D_8F103984 = 1;
s32 D_8F103988 = -1;
u8 D_8F10398C[] = "\xA4\xC0\xA4\xDF\xA1\xBC\xA4\xAF\xA4\xF3";
#ifndef VERSION_JP
u8 D_8F103998[] = "DummyMon";
#endif
s32 D_8F1039A4 = 0;
u32 D_8F1039A8 = 0;
u32 D_8F1039AC = 0;
u32 D_8F1039B0 = 0;
s32 D_8F1039B4 = 0;
s32 D_8F1039B8 = 0;
u32 D_8F1039BC = 0;
u32 D_8F1039C0 = 0;
u32 D_8F1039C4 = 0;
s16 D_8F1039C8[][5] = {
    { 50, 50, 130, 180, 1 },
    { 50, 50, 180, 74, 2 },
    { 50, 50, 180, 50, 2 },
};
u8 D_8F1039E8[] = "\xA5\xC7\xA1\xBC\xA5\xBF\xA4\xF2\xA5\xED\xA5\xE0\xA4\xCB\xA5\xBB\xA1\xBC\xA5\xD6\xA4\xB7\xA4\xDE\xA4\xB9";
#ifndef VERSION_JP
u8 D_8F103A04[] = "Save current data to ROM?";
#endif
extern u8 D_8F103AD0[], D_8F103AD8[], D_8F103AE0[], D_8F103AE4[];
void *D_8F103A20[] = { D_8F103AD0, D_8F103AD8 };
#ifndef VERSION_JP
void *D_8F103A28[] = { D_8F103AE0, D_8F103AE4 };
#endif
u8 D_8F103A30[] = "\xA4\xB7\xA4\xE5\xA4\xA6\xA4\xEA\xA4\xE7\xA4\xA6\xA4\xB7\xA4\xDE\xA4\xB9\xA4\xAB\xA1\xA9";
#ifndef VERSION_JP
u8 D_8F103A48[] = "Quit ?";
#endif

// Debug toggle on the Z trigger; the flag is a function-local static, which is why every access
// re-forms its address instead of reusing one base register.
s32 func_8F100020(s32 arg0, S1_unk_D_86002F58_004_000 *arg1) {
    static s32 sDebugFlag = 1;

    if (arg0 == 2) {
        if (D_80087200->buttonsPressed & Z_TRIG) {
            sDebugFlag ^= 1;
        }
        if (sDebugFlag) {
            arg1->unk_000.unk_02 |= 0x40;
        } else {
            arg1->unk_000.unk_02 &= ~0x40;
        }
    }
    return 0;
}


extern void Vec3f_CalculateDistanceAngles(S1_Vec3f *, S1_Vec3f *, s32 *, s16 *, s16 *);
s32 func_8F10008C(s32 arg0, SceneDirectionalLight *arg1) {
    s16 pad;
    s32 sp28;
    s16 sp26;
    s16 sp24;

    if (arg0 == 2) {
        Vec3f_CalculateDistanceAngles(&D_80094908->unk_60.at, &D_80094908->unk_60.eye, &sp28, &sp26, &sp24);
        arg1->pitch = (s16)(sp26 + DEG_TO_BINANG(45));
        arg1->yaw = (s16)(sp24 - DEG_TO_BINANG(45));
    }
    return 0;
}

s32 func_8F1000F4(s32 arg0, SceneDirectionalLight *arg1) {
    s16 pad;
    s32 sp28;
    s16 sp26;
    s16 sp24;

    if (arg0 == 2) {
        Vec3f_CalculateDistanceAngles(&D_80094908->unk_60.at, &D_80094908->unk_60.eye, &sp28, &sp26, &sp24);
        arg1->pitch = (s16)(-DEG_TO_BINANG(45) - sp26);
        arg1->yaw = (s16)(sp24 + DEG_TO_BINANG(135));
    }
    return 0;
}


void func_8F100160(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        *(s16 *)(D_8F1DF270 + i * 6) = 0;
        *(s16 *)(D_8F1DF270 + i * 6 + 2) = 0;
        *(s16 *)(D_8F1DF270 + i * 6 + 4) = 0;
    }
}

s32 func_8F10018C(s32 arg0)
{
  s16 *entry = (s16 *) (D_8F1DF270 + (arg0 * 6));
  s16 value;
  s32 result = 0;
  if (((*entry) == 0) || ((*entry) == 6))
  {
    *entry = 1;
    result = 1;
  }
  return result;
}

s32 func_8F1001D0(s32 arg0)
{
  s16 *temp_v0;
  s16 temp_a1;
  s32 var_v1;
  temp_v0 = (arg0 * 6) + D_8F1DF270;
  ;
  var_v1 = 0;
  if (((*temp_v0) == 3) || ((*temp_v0) == 4))
  {
    *temp_v0 = 5;
    var_v1 = 1;
  }
  return var_v1;
}

void func_8F100218(void) {
}

s32 func_8F100220(s32 arg0) {
    s16 *entry = (s16 *)(D_8F1DF270 + arg0 * 6);
    s32 result = -2;

    switch (*entry) {
        case 3:
            result = entry[2];
            break;
        case 4:
            result = -1;
            break;
    }
    return result;
}

void func_8F100274(s32 arg0) { struct Rec { s16 value[3]; }; ((struct Rec *)D_8F1DF274)[arg0].value[0] = 0; }

void func_8F100290(void *arg0) {
    (*(s16 *)((u8 *)(arg0) + (2))) = (s16) ((*(s16 *)((u8 *)(arg0) + (2))) + 1);
    if ((*(s16 *)((u8 *)(arg0) + (2))) >= 8) {
        (*(s16 *)((u8 *)(arg0) + (0))) = 2;
        (*(s16 *)((u8 *)(arg0) + (2))) = 8;
    }
}

void func_8F1002C4(void *arg0) {
    (*(s16 *)((u8 *)(arg0) + (2))) = (s16) ((*(s16 *)((u8 *)(arg0) + (2))) - 1);
    if ((*(s16 *)((u8 *)(arg0) + (2))) <= 0) {
        (*(s16 *)((u8 *)(arg0) + (0))) = 6;
        (*(s16 *)((u8 *)(arg0) + (2))) = 0;
    }
}

void func_8F1002F0(void *arg0) {
    Fragment69MenuRecord *record = (Fragment69MenuRecord *)arg0;
    s32 rowIndex;
    Fragment69LimitRecord *row;

    if ((D_80087200->buttonsRepeat) & 0x800) {
        record->index--;
        if (record->index < 0) {
            rowIndex = ((u8 *)record - D_8F1DF270) / 6;
            row = (Fragment69LimitRecord *)&D_8F1039C8[rowIndex][4];
            record->index = row->values[0] - 1;
        }
    }
    if ((D_80087200->buttonsRepeat) & 0x400) {
        rowIndex = ((u8 *)record - D_8F1DF270) / 6;
        row = (Fragment69LimitRecord *)&D_8F1039C8[rowIndex][4];
        record->index++;
        if (record->index >= row->values[0]) record->index = 0;
    }
    if ((D_80087200->buttonsRepeat) & 0x8000) {
        record->state = 3;
        return;
    }
    if ((D_80087200->buttonsRepeat) & 0x4000) record->state = 4;
}

void func_8F1003EC(void)
{
  u8 *ptr;
 ptr = D_8F1DF270; do {
    switch (*((s16 *) ptr))
    {
      case 1:
        func_8F100290(ptr);
        break;

      case 2:
        func_8F1002F0(ptr);
        break;

      case 5:
        func_8F1002C4(ptr);
        break;

    }

    ptr += 6;
  }
  while (ptr != D_8F1DF282);
}


// The two colors are initialized locals: IDO copies them from anonymous .data templates, which
// is why their bytes sit between func_8F100020's static and the tables below.
void func_8F10049C(Fragment69MenuState *arg0) {
    s32 index;
    s16 *rect;
    s32 width;
    s32 height;
    s32 x;
    s32 y;

    index = ((u8 *)arg0 - D_8F1DF270) / 6;
    rect = D_8F1039C8[index];
    width = (rect[2] * arg0->timer) / 8;
    height = (rect[3] * arg0->timer) / 8;
    x = (rect[2] - width) / 2 + rect[0];
    y = (rect[3] - height) / 2 + rect[1];
    {
        Color_RGB8 top = { 0, 0, 30 };
        Color_RGB8 bottom = { 0, 0, 150 };

        Ui_DrawGradientPanel(x, y, width, height, (s32)&top, (s32)&bottom);
    }
}

extern u8 D_8F103AE8[], D_8F103AF8[], D_8F103B0C[], D_8F103B1C[];
u8 *D_8F103A5C[] = { D_8F103AE8, D_8F103AF8 };
#ifndef VERSION_JP
u8 *D_8F103A64[] = { D_8F103B0C, D_8F103B1C };
#endif
extern u8 D_8F103B64[], D_8F103B78[], D_8F103B88[], D_8F103B9C[], D_8F103BB8[], D_8F103BC4[], D_8F103BCC[], D_8F103BD4[], D_8F103BDC[], D_8F103BE8[], D_8F103C00[], D_8F103C10[];
u8 *D_8F103A6C[] = { D_8F103B64, D_8F103B78, D_8F103B88, D_8F103B9C, D_8F103BB8, D_8F103BC4, D_8F103BCC, D_8F103BD4, D_8F103BDC, D_8F103BE8, D_8F103C00, D_8F103C10 };
extern u8 D_8F103C1C[], D_8F103C2C[], D_8F103C38[], D_8F103C4C[], D_8F103C60[], D_8F103C64[], D_8F103C70[], D_8F103C7C[], D_8F103C84[], D_8F103C8C[], D_8F103C98[], D_8F103CA8[];
#ifndef VERSION_JP
u8 *D_8F103A9C[] = { D_8F103C1C, D_8F103C2C, D_8F103C38, D_8F103C4C, D_8F103C60, D_8F103C64, D_8F103C70, D_8F103C7C, D_8F103C84, D_8F103C8C, D_8F103C98, D_8F103CA8, NULL };
#endif

extern s16 D_8F1039C8[][5];
extern u8 D_8F1039E8[];
extern u8 D_8F103A04[];
extern void *D_8F103A20[];
extern void *D_8F103A28[];
void func_8F100594(Fragment69MenuState *arg0) {
    void *text;
#ifndef VERSION_JP
    void *itemText;
#endif
    s32 item;
#ifndef VERSION_JP
    s32 tableOffset;
    s32 yOffset;
#endif
    s16 *position;

    Font_ResetDrawState();
    Font_SetActive(0x20, 0);
    Font_SetEnvColor(0xFF, 0xFF, 0xFF, 0xFF);
    Font_EnableTwoCycleTexturing();
    Font_SetPrimColor(0, 0xFF, 0, 0xFF);
#ifdef VERSION_JP
    text = D_8F1039E8;
#else
    if (Game_GetLanguageMode() == 0) {
        text = D_8F1039E8;
    } else {
        text = D_8F103A04;
    }
#endif
    position = D_8F1039C8[((u8 *)arg0 - D_8F1DF270) / 6];
    Font_Printf(position[0] + 0xA, position[1] + 4, text);
    Font_DisableTwoCycleTexturing();
#ifdef VERSION_JP
    for (item = 0; item != 2; item++) {
#else
    item = 0; tableOffset = 0; yOffset = 0; do {
#endif
        if (item == arg0->selected) {
            Font_SetEnvColor(0xFF, 0xFF, 0, 0xFF);
        } else {
            Font_SetEnvColor(0xFF, 0xFF, 0xFF, 0xFF);
        }
#ifdef VERSION_JP
        Font_Printf(position[0] + 0xA, position[1] + item * 0xE + 0x28, ((void **)D_8F103A20)[item]);
    }
#else
        if (Game_GetLanguageMode() == 0) {
            itemText = *(void **)((u8 *)D_8F103A20 + tableOffset);
        } else {
            itemText = *(void **)((u8 *)D_8F103A28 + tableOffset);
        }
        Font_Printf(position[0] + 0xA, position[1] + yOffset + 0x28, itemText);
        item++;
        tableOffset += 4;
        yOffset += 0xE;
    } while (item != 2);
#endif
    Font_EndDraw();
}

extern u8 D_8F103A30[];
extern u8 D_8F103A48[];
void func_8F100740(Fragment69MenuState *arg0) {
    void *text;
#ifndef VERSION_JP
    void *itemText;
#endif
    s32 item;
#ifndef VERSION_JP
    s32 tableOffset;
    s32 yOffset;
#endif
    s16 *position;

    Font_ResetDrawState();
    Font_SetActive(0x20, 0);
    Font_SetEnvColor(0xFF, 0xFF, 0xFF, 0xFF);
    Font_EnableTwoCycleTexturing();
    Font_SetPrimColor(0xFF, 0, 0, 0xFF);
#ifdef VERSION_JP
    text = D_8F103A30;
#else
    if (Game_GetLanguageMode() == 0) {
        text = D_8F103A30;
    } else {
        text = D_8F103A48;
    }
#endif
    position = D_8F1039C8[((u8 *)arg0 - D_8F1DF270) / 6];
    Font_Printf(position[0] + 0xA, position[1] + 4, text);
    Font_DisableTwoCycleTexturing();
#ifdef VERSION_JP
    for (item = 0; item != 2; item++) {
#else
    item = 0; tableOffset = 0; yOffset = 0; do {
#endif
        if (item == arg0->selected) {
            Font_SetEnvColor(0xFF, 0xFF, 0, 0xFF);
        } else {
            Font_SetEnvColor(0xFF, 0xFF, 0xFF, 0xFF);
        }
#ifdef VERSION_JP
        Font_Printf(position[0] + 0xA, position[1] + item * 0xC + 0x14, ((void **)D_8F103A20)[item]);
    }
#else
        if (Game_GetLanguageMode() == 0) {
            itemText = *(void **)((u8 *)D_8F103A20 + tableOffset);
        } else {
            itemText = *(void **)((u8 *)D_8F103A28 + tableOffset);
        }
        Font_Printf(position[0] + 0xA, position[1] + yOffset + 0x14, itemText);
        item++;
        tableOffset += 4;
        yOffset += 0xC;
    } while (item != 2);
#endif
    Font_EndDraw();
}

extern s32 Species_GetByNameRank(s32);
extern void *Species_GetName(s32);
void func_8F1008EC(Fragment69MenuState *arg0) {
    void *title;
    s16 *position;
    s32 i;
    s32 yOffset;
    s32 index;
    s32 species;
    void *name;

    position = D_8F1039C8[((u8 *)arg0 - D_8F1DF270) / 6];

    Font_ResetDrawState();
    Font_SetActive(0x20, 0);
    Font_SetEnvColor(0xFF, 0xFF, 0xFF, 0xFF);
    Font_EnableTwoCycleTexturing();
    Font_SetPrimColor(0, 0xFF, 0, 0xFF);
#ifdef VERSION_JP
    Font_Printf(position[0] + 0xA, position[1] + 4, D_8F103A5C[D_8F1DEE18]);
#else
    if (Game_GetLanguageMode() == 0) {
        title = D_8F103A5C[D_8F1DEE18];
    } else {
        title = D_8F103A64[D_8F1DEE18];
    }
    Font_Printf(position[0] + 0xA, position[1] + 4, title);
#endif
    Font_DisableTwoCycleTexturing();
    for (i = 0, yOffset = 0; i < 10; i++, yOffset += 14) {
        index = D_8F1DEE1C + i;
        if (i == D_8F1DEE20) {
            Font_SetEnvColor(0xFF, 0xFF, 0, 0xFF);
        } else {
            Font_SetEnvColor(0xFF, 0xFF, 0xFF, 0xFF);
        }
        if (D_8F1DEE18 == 0) {
            species = index;
        } else {
            species = Species_GetByNameRank(index & 0xFF);
        }
        name = Species_GetName(species);
        if (name == NULL) {
#ifdef VERSION_JP
            name = D_8F10398C;
#else
            if (Game_GetLanguageMode() == 0) {
                name = D_8F10398C;
            } else {
                name = D_8F103998;
            }
#endif
        }
        Font_Printf(position[0] + 0xA, position[1] + yOffset + 0x10, D_8F103B2C, species, name);
    }
    Font_SetEnvColor(0xFF, 0xFF, 0xFF, 0xFF);
#ifdef VERSION_JP
    Font_Printf(position[0] + 0xA, position[1] + 0xA0, D_8F103B38);
#else
    Font_Printf(position[0] + 0xA, position[1] + 0xA0, (Game_GetLanguageMode() == 0) ? D_8F103B38 : D_8F103B50);
#endif
    Font_EndDraw();
}

/* mkdraft:func_8F100B54 begin */
void func_8F100B54(void) {
    u32 index;
    Fragment69MenuState *entry;

    index = 0;
    do {
        entry = (Fragment69MenuState *)D_8F1DF270 + index;
        if (entry->timer > 0) {
            func_8F10049C(entry);
            if (entry->timer >= 8) {
                switch (entry - (Fragment69MenuState *)D_8F1DF270) {
                case 0: func_8F1008EC(entry); break;
                case 1: func_8F100594(entry); break;
                case 2: func_8F100740(entry); break;
                }
            }
        }
        index += 1;
    } while ((Fragment69MenuState *)D_8F1DF282 != (Fragment69MenuState *)D_8F1DF270 + index);
}
/* mkdraft:func_8F100B54 end */

extern void Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);
extern void Camera_ComputeEyeFromAngles(f32 *, s32 *, f32, s16, s32);
extern void GeoCamera_SetEyeAtUp(s32, s32, s32, s32, f32, f32, f32, s32);
extern void GeoCamera_SetPerspective(void *, f32, f32, f32);
void func_8F100C64(f32 arg0, void *arg1) {
    f32 position[3];
    s32 output[3];

    Vec3f_SetComponentsDuplicate(position, 0.0f, 250.0f / arg0, 0.0f);
    Camera_ComputeEyeFromAngles(position, output, 1.65e+03f / arg0, *(s16 *)((u8 *)arg1 + 0), *(s16 *)((u8 *)arg1 + 2));
    GeoCamera_SetEyeAtUp(*(s32 *)((u8 *)(u32)D_8F1DECA4 + 0xC), output[0], output[1], output[2], position[0], position[1], position[2], 0);
    GeoCamera_SetPerspective((void *)(u32)*(s32 *)((u8 *)(u32)D_8F1DECA4 + 0xC), 30.0f, 100.0f / arg0, 12800.0f / arg0);
}

extern s32 SpeciesModel_GetPosition(s32, void *);
extern s32 func_8004B8E4(s32);

void func_8F100D58(s32 arg0, void *arg1) {
    Vec3f sp1C;

    SpeciesModel_GetPosition(arg0, &sp1C);
    if (sp1C.y > -150.0f) {
        *(f32 *)((u8 *)arg1 + 4) = (f32)(func_8004B8E4(arg0) * 4);
        return;
    }
    *(f32 *)((u8 *)arg1 + 4) = 0.0f;
}

extern void func_80044270(s16, s16, s16, s16, s32, s32, s32, s32, s32);
void func_8F100DCC(void *arg0, void *arg1) {
    u8 *sp3C;
    void *temp_s0;
    sp3C = *(u8 **)((u8 *)arg0 + 4);
    *(s16 *)((u8 *)arg1 + 2) = (s16)(*(s16 *)((u8 *)arg1 + 2) + 6);
    *(u16 *)((u8 *)arg1 + 4) = (u16)(*(u16 *)((u8 *)arg1 + 4) & 0xFFFD);
    temp_s0 = arg1;
    Texture_LoadBlock(sp3C);
    func_80044270(*(s16 *)((u8 *)temp_s0 + 0), *(s16 *)((u8 *)temp_s0 + 2),
        (s16)(*(u16 *)(u32)sp3C / 2), (s16)(*(u16 *)((u8 *)sp3C + 2) / 2), 0, 0, 0x800, 0x800, 0);
}

// Four signed bytes passed to SceneLoader_RequestModelLoad as one word.


extern void GeoNode_SetCallback(void *, void *, void *);
extern s32 SceneLoader_RequestModelLoad(s32, u16, Func80041FA0State, s32);
extern s32 process_geo_layout(void *, void *);
extern f32 SpeciesModel_GetScale(s32);
extern s32 PokeIcon_AllocLoadContext(s32);
extern void PokeIcon_InitResourceArchives(void);
extern s32 SceneLoader_WaitModelLoad(s32);
extern s32 ModelAnim_SetResourceAnimation(s32, u8 *, s32);
extern s32 func_8003F3BC(u8 *, s32);

void func_8F100E78(void) {
    void *cb;
    void *pool;
    s32 i;

    pool = MainPool_AllocState(main_pool_get_available(), 0);
    D_8F1DECA4 = process_geo_layout(pool, D_8F103900);
    MainPool_FinalizeAllocation(pool);
    D_8F1DEE58 = 0;
    D_8F1DEE18 = 0;
    D_8F1DEE1C = 0x97;
    D_8F1DEE20 = 0;
    D_8F1DEE24 = D_8F1DEE1C + D_8F1DEE20;
    D_8F1DEE44 = 0;
    *(s32 *)D_8F1DEE48 = 0;
    D_8F1DEE4C = SpeciesModel_GetScale(D_8F1DEE24);
    D_8F1DEE50 = D_800948DC;
    D_8F1DEE60 = 0;
    D_8F1DEE5C = 0;
    func_8F100C64(D_8F1DEE4C, &D_8F1DEE50);
    ModelRenderer_InitDisplayRoots();
    ModelRenderer_AttachDisplayObject(&D_8F1DECA8);
    func_8F100D58(D_8F1DEE24, &D_8F1DECCC);
    GeoNode_SetCallback(&D_8F1DECA8, func_8F100020, NULL);
    D_8F1DECA0 = (Unk8F101318_AnimRec *)PokeIcon_AllocLoadContext(5);
    PokeIcon_InitResourceArchives();
    D_8F1DEE34 = 0;
    SceneLoader_RequestModelLoad((s32)D_8F1DECA0, D_8F1DEE26, *(Func80041FA0State *)&D_8F1DEE44, 0);
    SceneLoader_WaitModelLoad((s32)D_8F1DECA0);
    D_8F1DEE2C = D_8F1DEE28 = 0;
    D_8F1DEE3C = D_8F1DEE38 = 0;
    ModelRenderer_ClearDisplayObject(&D_8F1DECA8);
    Model_InitDisplayObject(&D_8F1DECA8, 0, D_8F1DEE26, *(void **)(*(s32 *)(*(s32 *)((u8 *)D_8F1DECA0 + 0x38) + 8)));
    ModelAnim_SetResourceAnimation((s32)D_8F1DECA0, &D_8F1DECA8, D_8F1DEE28);
    func_8003F3BC(&D_8F1DECA8, D_8F1DEE38);
    if (D_8F1DEE24 != 0) {
        D_8F1DEE4C = SpeciesModel_GetScale(D_8F1DEE24);
    } else {
        D_8F1DEE4C = 10.0f;
    }
    func_8F100D58(D_8F1DEE24, &D_8F1DECCC);
    for (i = 0; i < 0x81; i++) {
        D_8F1DEE68[i].id = i + 0x98;
        D_8F1DEE68[i].unk4 = -1;
        D_8F1DEE68[i].unk6 = -1;
    }
    cb = func_8F100DCC;
    Font_ClearItemGroups(D_8F1DF288, 0x10);
    Font_SetItemGroups(D_8F1DF288, 0x10);
    Font_SetItemGroupAsset(0, ResourceManager_GetTexture(0x33, 0), cb, 0);
    Font_SetItemGroupAsset(1, ResourceManager_GetTexture(0x33, 1), cb, 0);
    Font_SetItemGroupAsset(2, ResourceManager_GetTexture(0x33, 7), cb, 0);
    Font_SetItemGroupAsset(3, ResourceManager_GetTexture(0x33, 4), cb, 0);
    Font_SetItemGroupAsset(4, ResourceManager_GetTexture(0x33, 3), cb, 0);
    Font_SetItemGroupAsset(5, ResourceManager_GetTexture(0x33, 5), cb, 0);
    Font_SetItemGroupAsset(6, ResourceManager_GetTexture(0x33, 6), cb, 0);
    Font_SetItemGroupAsset(7, ResourceManager_GetTexture(0x32, 1), cb, 0);
    Font_SetItemGroupAsset(8, ResourceManager_GetTexture(0x32, 0), cb, 0);
    func_8F100160();
}

void func_8F10128C(void) {
    u8 *texture;

    texture = D_8F1040A0 + D_8F1DEE24 * 0xC80;
    gSPDisplayList(D_800D0510++, D_80094E38);
    Gfx_DrawTextureRgba16(0xA0, 0x1E, 0x28, 0x28, texture, 0x28, 0);
}

extern s32 D_8F1DEE28;
extern s32 D_8F1DEE2C;
extern s32 D_8F1DEE38;
extern s32 D_8F1DEE3C;
extern s8 D_8F1DEE48[];
extern s8 D_8F1DEE4A;
extern s8 D_8F1DEE4B;
extern s32 D_8F1DEE58;
extern s32 D_8F1DEE5C;
extern s32 D_8F1DEE60;
extern s8 D_8F1DED4E;
extern u8 D_8F1DECC4;
extern u8 D_8F1DECC5;
extern u8 D_8F1DECE8[];
extern s16 *D_8F1DECEC;
extern u8 D_8F1DECFC[];
extern void *D_8F1DECB4;


extern s32 D_8F1DEE24;

extern Unk8F101318_AnimRec *D_8F1DECA0;


extern s32 ModelAnim_AdvanceCurveFrame(void *, u16);
extern s16 ModelAnim_AdvanceEventFrame(void *, u16);
extern void *Species_GetName(s32);
extern s16 SpeciesTable_GetNicknameHueLimit(s32, s32);
extern Unk8F101318_Mode SpeciesTable_GetShinyColorAdjustment(s32);


void func_8F101318(void) {
    s32 i;
    u8 *text;
    u32 total;
    s16 hpCur;
    s16 hpMax;
    void *object;
    void *icon;
    Unk8F101318_Mode mode;

    hpCur = SpeciesTable_GetNicknameHueLimit(D_8F1DEE24, 0);
    hpMax = SpeciesTable_GetNicknameHueLimit(D_8F1DEE24, 1);
    object = D_8F1DECB4;
    icon = (*(void *(**)(s32, s32))((u8 *)object + 0x2C))(0, 0);
    mode = SpeciesTable_GetShinyColorAdjustment(D_8F1DEE24);
    Font_ResetDrawState();
    Font_SetLineHeight(0xE);
    Font_SetActive(0x20, 0);
    Font_EnableTwoCycleTexturing();
    Font_SetEnvColor(0xFF, 0xFF, 0xFF, 0xFF);
    Font_SetPrimColor(0, 0, 0xFF, 0xFF);
#ifdef VERSION_JP
    Font_Printf(0x1E, 0x1E, D_8F103A6C[D_8F1DEE58]);
#else
    if (Game_GetLanguageMode() == 0) {
        text = D_8F103A6C[D_8F1DEE58];
    } else {
        text = D_8F103A9C[D_8F1DEE58];
    }
    Font_Printf(0x1E, 0x1E, text);
#endif
    Font_DisableTwoCycleTexturing();
    switch (D_8F1DEE58) {
    case 0:
        text = Species_GetName(D_8F1DEE24);
        if (text == NULL) {
            text = D_8F10398C;
        }
        Font_Printf(0x1E, 0x32, D_8F103CB0, D_8F1DEE24, text);
        break;
    case 1:
        if (D_8F1DEE28 != -1) {
            Font_Printf(0x14, 0x32, D_8F103CBC, D_8F1DEE2C,
                          ModelAnim_AdvanceCurveFrame(D_8F1DECE8, D_80094904) >> 0x10);
            if ((D_8F1DECEC != NULL) && (*D_8F1DECEC & 8)) {
                Font_EnableTwoCycleTexturing();
                Font_SetPrimColor(0, 0xFF, 0xFF, 0xFF);
#ifdef VERSION_JP
                Font_Printf(0x14, 0x40, D_8F103CC8);
#else
                if (Game_GetLanguageMode() == 0) {
                    text = D_8F103CC8;
                } else {
                    text = D_8F103CD8;
                }
                Font_Printf(0x14, 0x40, text);
#endif
                Font_DisableTwoCycleTexturing();
            }
        } else {
            Font_Printf(0x14, 0x32, D_8F103CE4, D_8F1DEE2C);
        }
        if (D_8F103988 == -1) {
#ifdef VERSION_JP
            Font_Printf(0x14, 0x4E, D_8F103CF0);
            Font_Printf(0x14, 0x5C, D_8F103D14);
            Font_Printf(0x14, 0x6A, D_8F103D38);
            Font_Printf(0x14, 0x78, D_8F103D5C);
#else
            if (Game_GetLanguageMode() == 0) {
                text = D_8F103CF0;
            } else {
                text = D_8F103D04;
            }
            Font_Printf(0x14, 0x4E, text);
            if (Game_GetLanguageMode() == 0) {
                text = D_8F103D14;
            } else {
                text = D_8F103D28;
            }
            Font_Printf(0x14, 0x5C, text);
            if (Game_GetLanguageMode() == 0) {
                text = D_8F103D38;
            } else {
                text = D_8F103D48;
            }
            Font_Printf(0x14, 0x6A, text);
            if (Game_GetLanguageMode() == 0) {
                text = D_8F103D5C;
            } else {
                text = "<TEX,8> With";
            }
            Font_Printf(0x14, 0x78, text);
#endif
        } else {
#ifdef VERSION_JP
            Font_Printf(0x14, 0x4E, "<TEX,0> こまおくり");
#else
            if (Game_GetLanguageMode() == 0) {
                text = "<TEX,0> こまおくり";
            } else {
                text = "<TEX,0> Slow-Motion";
            }
            Font_Printf(0x14, 0x4E, text);
#endif
        }
        break;
    case 2:
        if ((D_8F1DEE38 != -1) && (((u8 *)icon)[5] > 0)) {
            Font_Printf(0x14, 0x32, "%2d : %3d", D_8F1DEE3C,
                          ModelAnim_AdvanceEventFrame(D_8F1DECFC, D_80094904));
        } else {
            Font_Printf(0x14, 0x32, "%2d : ---", D_8F1DEE3C);
        }
        break;
    case 3:
        text = Species_GetName(D_8F1039A4);
        if (text == NULL) {
#ifdef VERSION_JP
            text = D_8F10398C;
#else
            if (Game_GetLanguageMode() == 0) {
                text = D_8F10398C;
            } else {
                text = D_8F103998;
            }
#endif
        }
        Font_Printf(0x14, 0x32, US_JP("Sum %d : %s : %dK", "ごうけい %d : %s : %dK"), D_8F1039A4, text, (u32)(D_8F1039B0 + 0x3FF) >> 0xA);
        text = Species_GetName(D_8F1039B4);
        if (text == NULL) {
#ifdef VERSION_JP
            text = D_8F10398C;
#else
            if (Game_GetLanguageMode() == 0) {
                text = D_8F10398C;
            } else {
                text = D_8F103998;
            }
#endif
        }
        Font_Printf(0x14, 0x46, US_JP("Model %d : %s : %dK", "モデル %d : %s : %dK"), D_8F1039B4, text, (u32)(D_8F1039BC + 0x3FF) >> 0xA);
        text = Species_GetName(D_8F1039B8);
        if (text == NULL) {
#ifdef VERSION_JP
            text = D_8F10398C;
#else
            if (Game_GetLanguageMode() == 0) {
                text = D_8F10398C;
            } else {
                text = D_8F103998;
            }
#endif
        }
        Font_Printf(0x14, 0x5A, US_JP("Anime %d : %s : %dK", "アニメ %d : %s : %dK"), D_8F1039B8, text, (u32)(D_8F1039C0 + 0x3FF) >> 0xA);
        break;
    case 4:
        Font_Printf(0x14, 0x32, "%3d", *(s16 *)D_8F1DEE48 >> 6);
        Font_Printf(0x14, 0x40, US_JP("MIN %3d", "さいしょう%3d"), hpCur);
        Font_Printf(0x14, 0x4E, US_JP("MAX %3d", "さいだい %3d"), hpMax);
#ifdef VERSION_JP
        Font_Printf(0x14, 0x5C, "<TEX,3>さいしょうちのセット");
        Font_Printf(0x14, 0x6A, "<TEX,5>さいだいちのセット");
        Font_Printf(0x14, 0x78, "<TEX,0>レアポケモンのいろをセット");
#else
        if (Game_GetLanguageMode() == 0) {
            text = "<TEX,3>さいしょうちのセット";
        } else {
            text = "<TEX,3>Set MIN";
        }
        Font_Printf(0x14, 0x5C, text);
        if (Game_GetLanguageMode() == 0) {
            text = "<TEX,5>さいだいちのセット";
        } else {
            text = "<TEX,5>Set MAX";
        }
        Font_Printf(0x14, 0x6A, text);
        if (Game_GetLanguageMode() == 0) {
            text = "<TEX,0>レアポケモンのいろをセット";
        } else {
            text = "<TEX,0>Set Rare Pokemon Color";
        }
        Font_Printf(0x14, 0x78, text);
#endif
        break;
    case 5:
        Font_Printf(0x14, 0x32, "%3d", D_8F1DEE4B);
        break;
    case 6:
        Font_Printf(0x14, 0x32, "%3d", D_8F1DEE4A);
        break;
    case 7:
#ifndef VERSION_JP
        i = 0;
#endif
        if (D_80094BB0 != NULL) {
#ifdef VERSION_JP
            for (i = 0; i != 2; i++) {
#else
            do {
#endif
                if (i == D_8F1DEE60) {
                    Font_SetEnvColor(0xFF, 0xFF, 0, 0xFF);
                } else {
                    Font_SetEnvColor(0xFF, 0xFF, 0xFF, 0xFF);
                }
                if (i == 0) {
                    Font_Printf(0x1E, i * 7 * 2 + 0x32, "X %4d", *(s16 *)((u8 *)D_80094BB0 + 0x1A));
                } else {
                    Font_Printf(0x1E, 0x40, "Z %4d", *(s16 *)((u8 *)D_80094BB0 + 0x1C));
                }
#ifdef VERSION_JP
            }
#else
                i++;
            } while (i != 2);
#endif
            Font_SetEnvColor(0xFF, 0xFF, 0xFF, 0xFF);
#ifdef VERSION_JP
            Font_Printf(0x1E, 0x4E, "<TEX,3>X-Zのきりかえ");
            Font_Printf(0x1E, 0x5C, "<TEX,0>ぜんデータをロムにかきこむ");
#else
            if (Game_GetLanguageMode() == 0) {
                text = "<TEX,3>X-Zのきりかえ";
            } else {
                text = "<TEX,3>Change X-Z";
            }
            Font_Printf(0x1E, 0x4E, text);
            if (Game_GetLanguageMode() == 0) {
                text = "<TEX,0>ぜんデータをロムにかきこむ";
            } else {
                text = "<TEX,0>Write All Data to ROM";
            }
            Font_Printf(0x1E, 0x5C, text);
#endif
        } else {
#ifdef VERSION_JP
            Font_Printf(0x1E, 0x32, "ちょうせいできません");
#else
            if (Game_GetLanguageMode() == 0) {
                text = "ちょうせいできません";
            } else {
                text = "Can not Control";
            }
            Font_Printf(0x1E, 0x32, text);
#endif
        }
        break;
    case 8:
        Font_Printf(0x14, 0x32, "%3d", D_8F1DECC5);
        break;
    case 9:
        Font_Printf(0x14, 0x32, "%d", D_8F1DECC4);
        break;
    case 10:
        Font_Printf(0x14, 0x32, "%d", D_8F1DEE5C);
        Font_Printf(0x14, 0x40, US_JP("H %3d", "しきそう%3d"), mode.unk00 >> 6);
        Font_Printf(0x14, 0x4E, US_JP("L %3d", "きど  %3d"), mode.unk03);
        Font_Printf(0x14, 0x5C, US_JP("S %3d", "さいど %3d"), mode.unk02);
        break;
    case 11:
        Font_Printf(0x14, 0x32, "%d", D_8F1DED4E);
        break;
    }
    total = D_8F1DECA0->unk2C + D_8F1DECA0->unk34;
    Font_SetEnvColor(0xFF, 0xFF, 0xFF, 0xFF);
    Font_Printf(0x1E, 0xB4, US_JP("MODEL %3dK", "モデル %3dK"), (u32)(D_8F1DECA0->unk2C + 0x3FF) >> 0xA);
    Font_Printf(0x1E, 0xC0, US_JP("ANIME %3dK", "アニメ %3dK"), (u32)(D_8F1DECA0->unk34 + 0x3FF) >> 0xA);
    if (total >= 0x26001) {
        Font_Printf(0x1E, 0xCC, US_JP("<COL1,PUSH,255,0,0,255>Sum %3dK/%3dK<COL1,POP>", "<COL1,PUSH,255,0,0,255>ごうけい %3dK/%3dK<COL1,POP>"), (u32)(total + 0x3FF) >> 0xA, 0x98);
    } else {
        Font_Printf(0x1E, 0xCC, US_JP("Sum %3dK/%3dK", "ごうけい %3dK/%3dK"), (u32)(total + 0x3FF) >> 0xA, (u32)D_8F1DECA0->unk20 >> 0xA);
    }
#ifdef VERSION_JP
    Font_Printf(0x1E, 0xD8, "<TEX,7>メッセージのオンオフ");
#else
    if (Game_GetLanguageMode() == 0) {
        text = "<TEX,7>メッセージのオンオフ";
    } else {
        text = "<TEX,7>Message ON/OFF";
    }
    Font_Printf(0x1E, 0xD8, text);
#endif
    Font_EndDraw();
}

extern s32 D_8F103988;
extern s32 D_8F103984;
void func_8F101CDC(void) {
    BgStage_DrawFrame();
    GfxImage_FillCurrent(&D_800D0510, 0x5295);
    if (D_8F103988 != 0) {
        if (D_8F103988 > 0) {
            D_8F103988--;
        }
        GeoRender_AdvanceFrameCounter();
    }
    Geo_RenderRootNode(D_8F1DECA4);
    func_8F10128C();
    if ((D_80087200->buttonsPressed) & 0x10) {
        D_8F103984 ^= 1;
    }
    if (D_8F103984 != 0) {
        func_8F101318();
    }
    func_8F100B54();
    BgStage_AdvanceFrame();
}

/* mkdraft:func_8F101DA0 begin */
extern s32 func_8003F3BC(u8 *, s32);


void func_8F101DA0(void) {
    if (D_80087200->buttonsHeld & 4) {
        D_8F1DEE4C -= 0.1f;
        if (D_8F1DEE4C < 0.1f) {
            D_8F1DEE4C = 0.1f;
        }
    }
    if (D_80087200->buttonsHeld & 8) {
        D_8F1DEE4C += 0.1f;
        if (D_8F1DEE4C > 100.0f) {
            D_8F1DEE4C = 100.0f;
        }
    }
    if (D_80087200->stickXNorm != 0.0f) {
        *(s16 *)((u8 *)&D_8F1DEE50 + 2) -= (s16)(D_80087200->stickXNorm * 32.0f);
    }
    if (D_80087200->stickYNorm != 0.0f) {
        *(s16 *)((u8 *)&D_8F1DEE50 + 0) += (s16)(D_80087200->stickYNorm * 32.0f);
        if (*(s16 *)((u8 *)&D_8F1DEE50 + 0) > 0x3F00) {
            *(s16 *)((u8 *)&D_8F1DEE50 + 0) = 0x3F00;
        }
        if (*(s16 *)((u8 *)&D_8F1DEE50 + 0) < -0x3F00) {
            *(s16 *)((u8 *)&D_8F1DEE50 + 0) = -0x3F00;
        }
    }
    func_8F100C64(D_8F1DEE4C, &D_8F1DEE50);
    if (D_80087200->buttonsPressed & 0x20) {
        D_8F1DEE28 = D_8F1DEE2C;
        ModelAnim_SetResourceAnimation(D_8F1DECA0, &D_8F1DECA8, -1);
        ModelAnim_SetResourceAnimation(D_8F1DECA0, &D_8F1DECA8, D_8F1DEE28);
        D_8F1DEE38 = D_8F1DEE3C;
        func_8003F3BC(&D_8F1DECA8, -1);
        func_8003F3BC(&D_8F1DECA8, D_8F1DEE38);
    }
    if (D_80087200->buttonsPressed & 0x1000) {
        if (D_8F103988 == -1) {
            D_8F103988 = 0;
        } else {
            D_8F103988 = -1;
        }
    }
    if ((D_8F103988 == 0) && (D_80087200->buttonsPressed & 0x8000)) {
        D_8F103988 = D_8F103988 + 1;
    }
}
/* mkdraft:func_8F101DA0 end */

extern s32 SceneLoader_RequestModelLoad(s32, u16, Func80041FA0State, s32);
void func_8F101FF4(void) {
    s32 old = D_8F1DEE24;

    if (D_80087200->buttonsRepeat & 0x200) {
        D_8F1DEE24--;
        if (D_8F1DEE24 < 0) {
            D_8F1DEE24 = 0;
        }
    }
    if (D_80087200->buttonsRepeat & 0x100) {
        D_8F1DEE24++;
        if (D_8F1DEE24 > 0x118) {
            D_8F1DEE24 = 0x118;
        }
    }
    if (old != D_8F1DEE24) {
        D_8F1DEE44 = 0;
        D_8F1DEE5C = 0;
        SceneLoader_RequestModelLoad(D_8F1DECA0, D_8F1DEE24, *(Func80041FA0State *)&D_8F1DEE44, 0);
    }
}

extern void Audio_PlayVoiceCue();
// Debug animation selector for D_8F1DECA8. D-pad left/right steps D_8F1DEE2C through the
// animation count at byte 4 of the record returned by the callback at D_8F1DECB4 + 0x2C,
// wrapping at both ends. A plays the selected animation once (mode 0) and calls
// Audio_PlayVoiceCue with D_8F1DEE24 when that is 1-251; C-left replays it each time
// ModelAnim_IsFinished reports the end (mode 1); C-right alternates it with animation 0
// (mode 2). Input is read only while D_8F103988 is -1.
void func_8F1020A4(void) {
    void *object;
    void *state;

    object = D_8F1DECB4;
    state = (*(void *(**)(s32, s32))((u8 *)object + 0x2C))(0, 0);
    if (*((u8 *)state + 4) > 0) {
        if (D_8F103988 == -1) {
            if (D_80087200->buttonsRepeat & L_JPAD) {
                D_8F1DEE2C--;
            }
            if (D_80087200->buttonsRepeat & R_JPAD) {
                D_8F1DEE2C++;
            }
            if (D_8F1DEE2C < 0) {
                D_8F1DEE2C = *((u8 *)state + 4) - 1;
            } else if (D_8F1DEE2C >= *((u8 *)state + 4)) {
                D_8F1DEE2C = 0;
            }
            if (D_80087200->buttonsPressed & A_BUTTON) {
                D_8F1DEE34 = 0;
                D_8F1DEE28 = D_8F1DEE2C;
                ModelAnim_SetResourceAnimation(D_8F1DECA0, &D_8F1DECA8, -1);
                ModelAnim_SetResourceAnimation(D_8F1DECA0, &D_8F1DECA8, D_8F1DEE28);
                if (D_8F1DEE24 > 0 && D_8F1DEE24 < 252) {
                    // FAKE: `^ 0` on D_8F1DEE24; diff score 135 without it.
                    Audio_PlayVoiceCue(0, D_8F1DEE24 ^ 0, D_8F1DEE28, 0, 0);
                }
            } else if (D_80087200->buttonsPressed & L_CBUTTONS) {
                D_8F1DEE34 = 1;
                D_8F1DEE28 = D_8F1DEE2C;
                ModelAnim_SetResourceAnimation(D_8F1DECA0, &D_8F1DECA8, -1);
                ModelAnim_SetResourceAnimation(D_8F1DECA0, &D_8F1DECA8, D_8F1DEE28);
            } else if (D_80087200->buttonsPressed & R_CBUTTONS) {
                D_8F1DEE34 = 2;
                D_8F1DEE28 = D_8F1DEE2C;
                ModelAnim_SetResourceAnimation(D_8F1DECA0, &D_8F1DECA8, -1);
                ModelAnim_SetResourceAnimation(D_8F1DECA0, &D_8F1DECA8, D_8F1DEE28);
            }
        }
        if (D_8F1DEE28 != -1) {
            switch (D_8F1DEE34) {
                case 1:
                    if (ModelAnim_IsFinished(&D_8F1DECA8) != 0) {
                        ModelAnim_SetResourceAnimation(D_8F1DECA0, &D_8F1DECA8, -1);
                        ModelAnim_SetResourceAnimation(D_8F1DECA0, &D_8F1DECA8, D_8F1DEE28);
                    }
                    break;

                case 2:
                    if (ModelAnim_IsFinished(&D_8F1DECA8) != 0) {
                        if (D_8F1DEE28 != 0) {
                            D_8F1DEE28 = 0;
                        } else {
                            D_8F1DEE28 = D_8F1DEE2C;
                        }
                        ModelAnim_SetResourceAnimation(D_8F1DECA0, &D_8F1DECA8, -1);
                        ModelAnim_SetResourceAnimation(D_8F1DECA0, &D_8F1DECA8, D_8F1DEE28);
                    }
                    break;
            }
        }
    }
}

void func_8F102394(void) {
    void *object;
    void *temp_v0;

    object = D_8F1DECB4;
    temp_v0 = (*(void *(**)(s32, s32))((u8 *)object + 0x2C))(0, 0);
    if (*(u8 *)((u8 *)temp_v0 + 5) > 0) {
        if ((D_80087200->buttonsRepeat) & 0x200) { D_8F1DEE3C--; }
        if ((D_80087200->buttonsRepeat) & 0x100) { D_8F1DEE3C++; }
        if (D_8F1DEE3C < 0) {
            D_8F1DEE3C = *(u8 *)((u8 *)temp_v0 + 5) - 1;
        } else if (D_8F1DEE3C >= (s32)*(u8 *)((u8 *)temp_v0 + 5)) {
            D_8F1DEE3C = 0;
        }
        if ((D_80087200->buttonsPressed) & 0x8000) {
            D_8F1DEE38 = D_8F1DEE3C;
            ModelAnim_SetEventTrack(&D_8F1DECA8, -1);
            ModelAnim_SetEventTrack(&D_8F1DECA8, D_8F1DEE38);
        }
    }
}

/* mkdraft:func_8F102488 begin */

// Func80041FA0State (union of the four state bytes) is declared above
// func_8F101FF4 in src/fragments/69/fragment69_code.c.

extern s32 SceneLoader_RequestModelLoad(s32, u16, Func80041FA0State, s32);
extern void SpeciesTable_SetNicknameHueLimit(s32 arg0, s32 arg1, s16 arg2);
// The packed state reaches SpeciesTable_SetShinyColorAdjustment as a 4-byte value; the union parameter
// makes IDO copy it to the outgoing argument slot as the ROM does.
extern void SpeciesTable_SetShinyColorAdjustment(s32 a, Func80041FA0State b);


void func_8F102488(void) {
    if (D_80087200->buttonsRepeat & 0x200) {
        *(s16 *)(D_8F1DEE48 + 0) -= 0x40;
        if (*(s16 *)(D_8F1DEE48 + 0) < -0x2D00) {
            *(s16 *)(D_8F1DEE48 + 0) = 0x2CC0;
        }
    }
    if (D_80087200->buttonsRepeat & 0x100) {
        *(s16 *)(D_8F1DEE48 + 0) += 0x40;
        if (*(s16 *)(D_8F1DEE48 + 0) > 0x2D00) {
            *(s16 *)(D_8F1DEE48 + 0) = -0x2CC0;
        }
    }
    if (D_8F1DEE24 >= 0x98) {
        if (D_80087200->buttonsPressed & 2) {
            SpeciesTable_SetNicknameHueLimit(D_8F1DEE24, 0, *(s16 *)(D_8F1DEE48 + 0) >> 6);
        }
        if (D_80087200->buttonsPressed & 1) {
            SpeciesTable_SetNicknameHueLimit(D_8F1DEE24, 1, *(s16 *)(D_8F1DEE48 + 0) >> 6);
        }
    }
    if (D_80087200->buttonsPressed & 0x8000) {
        SpeciesTable_SetShinyColorAdjustment(D_8F1DEE24, *(Func80041FA0State *)D_8F1DEE48);
    }
    if (D_8F1DEE44 != ((Func80041FA0State *)D_8F1DEE48)->word) {
        D_8F1DEE5C = 0;
        if (SceneLoader_RequestModelLoad(D_8F1DECA0, D_8F1DEE26,
                          *(Func80041FA0State *)D_8F1DEE48, 0) != 0) {
            D_8F1DEE44 = ((Func80041FA0State *)D_8F1DEE48)->word;
            D_8F1DEE30 = D_8F1DECF0;
        }
    }
}
/* mkdraft:func_8F102488 end */

extern s32 SceneLoader_RequestModelLoad(s32, u16, Func80041FA0State, s32);
void func_8F102618(void) {
    if (D_80087200->buttonsRepeat & 0x200) {
        D_8F1DEE48[3]--;
        if (D_8F1DEE48[3] < -8) {
            D_8F1DEE48[3] = 8;
        }
    }
    if (D_80087200->buttonsRepeat & 0x100) {
        D_8F1DEE48[3]++;
        if (D_8F1DEE48[3] >= 9) {
            D_8F1DEE48[3] = -8;
        }
    }
    if (D_8F1DEE44 != ((Func80041FA0State *)D_8F1DEE48)->word) {
        D_8F1DEE5C = 0;
        if (SceneLoader_RequestModelLoad(D_8F1DECA0, D_8F1DEE26, *(Func80041FA0State *)D_8F1DEE48, 0) != 0) {
            D_8F1DEE44 = ((Func80041FA0State *)D_8F1DEE48)->word;
            D_8F1DEE30 = D_8F1DECF0;
        }
    }
}

void func_8F102708(void) {
    if (D_80087200->buttonsRepeat & 0x200) {
        D_8F1DEE48[2]--;
        if (D_8F1DEE48[2] < -8) {
            D_8F1DEE48[2] = 8;
        }
    }
    if (D_80087200->buttonsRepeat & 0x100) {
        D_8F1DEE48[2]++;
        if (D_8F1DEE48[2] >= 9) {
            D_8F1DEE48[2] = -8;
        }
    }
    if (D_8F1DEE44 != ((Func80041FA0State *)D_8F1DEE48)->word) {
        D_8F1DEE5C = 0;
        if (SceneLoader_RequestModelLoad(D_8F1DECA0, D_8F1DEE26, *(Func80041FA0State *)D_8F1DEE48, 0) != 0) {
            D_8F1DEE44 = ((Func80041FA0State *)D_8F1DEE48)->word;
            D_8F1DEE30 = D_8F1DECF0;
        }
    }
}


void func_8F1027F8(void) {
    s32 temp_v0;

    temp_v0 = RomTable_GetArchiveAddress(9);
    Dma_CopyChunks((s32 *)D_8F1DEE68, temp_v0, temp_v0 + 0x408);
}


void func_8F10282C(void)
{
  void *temp_v0;
  if (((D_80094BB0 != NULL) && (D_8F1DEE24 >= 0x98)) && (D_8F1DEE24 < 0xFC))
  {
    temp_v0 = ((D_8F1DEE24 * 8) - 0x4C0) + (u8 *)D_8F1DEE68;
    if ((D_80087200->buttonsPressed) & 2)
    {
      D_8F1DEE60 ^= 1;
    }
    if (D_8F1DEE60 == 0)
    {
      if ((D_80087200->buttonsRepeat) & 0x200)
      {
        *((s16 *) (((u8 *) temp_v0) + 4)) = (s16) ((*((s16 *) (((u8 *) temp_v0) + 4))) - 0xA);
        if ((*((s16 *) (((u8 *) temp_v0) + 4))) < 0)
        {
          *((s16 *) (((u8 *) temp_v0) + 4)) = 0;
        }
      }
      if ((D_80087200->buttonsRepeat) & 0x100)
      {
        *((s16 *) (((u8 *) temp_v0) + 4)) = (s16) ((*((s16 *) (((u8 *) temp_v0) + 4))) + 0xA);
        if ((*((s16 *) (((u8 *) temp_v0) + 4))) >= 0xFA1)
        {
          *((s16 *) (((u8 *) temp_v0) + 4)) = 0xFA0;
        }
      }
    }
    else
    {
      if ((D_80087200->buttonsRepeat) & 0x200)
      {
        *((s16 *) (((u8 *) temp_v0) + 6)) = (s16) ((*((s16 *) (((u8 *) temp_v0) + 6))) - 0xA);
        if ((*((s16 *) (((u8 *) temp_v0) + 6))) < 0)
        {
          *((s16 *) (((u8 *) temp_v0) + 6)) = 0;
        }
      }
      if ((D_80087200->buttonsRepeat) & 0x100)
      {
        *((s16 *) (((u8 *) temp_v0) + 6)) = (s16) ((*((s16 *) (((u8 *) temp_v0) + 6))) + 0xA);
        if ((*((s16 *) (((u8 *) temp_v0) + 6))) >= 0xFA1)
        {
          *((s16 *) (((u8 *) temp_v0) + 6)) = 0xFA0;
        }
      }
    }
    if ((D_80087200->buttonsPressed) & 0x8000)
    {
      temp_v0 = temp_v0;
      func_8F1027F8();
    }
    *((s16 *) (((u8 *) D_80094BB0) + 0x1A)) = (s16) (*((s16 *) (((u8 *) temp_v0) + 4)));
    *((s16 *) (((u8 *) D_80094BB0) + 0x1C)) = (s16) (*((s16 *) (((u8 *) temp_v0) + 6)));
  }
}

void func_8F1029CC(void) {
    if ((D_80087200->buttonsRepeat) & 0x200) {
        (*(u8 *)((u8 *)(&D_8F1DECA8) + (0x1D))) = (u8) ((*(u8 *)((u8 *)(&D_8F1DECA8) + (0x1D))) - 1);
    }
    if ((D_80087200->buttonsRepeat) & 0x100) {
        (*(u8 *)((u8 *)(&D_8F1DECA8) + (0x1D))) = (u8) ((*(u8 *)((u8 *)(&D_8F1DECA8) + (0x1D))) + 1);
    }
}

void func_8F102A20(void) {
    if (D_80087200->buttonsRepeat & 0x200) {
        ((u8*)&D_8F1DECA8)[28]--;
        //!bug The byte is unsigned, so this lower clamp never executes.
        if (((u8*)&D_8F1DECA8)[28] < 0) {
            ((u8*)&D_8F1DECA8)[28] = 0;
        }
    }
    if (D_80087200->buttonsRepeat & 0x100) {
        ((u8*)&D_8F1DECA8)[28]++;
        if (((u8*)&D_8F1DECA8)[28] >= 3) {
            ((u8*)&D_8F1DECA8)[28] = 2;
        }
    }
}

extern s32 SceneLoader_RequestModelLoad(s32, u16, Func80041FA0State, s32);
void func_8F102A98(void) {
    s32 previous;
    s32 var_a3;

    previous = D_8F1DEE5C;
    if ((D_80087200->buttonsRepeat) & 0x200) {
        D_8F1DEE5C--;
        if (D_8F1DEE5C < 0) {
            D_8F1DEE5C = 0;
        }
    }
    if ((D_80087200->buttonsRepeat) & 0x100) {
        D_8F1DEE5C++;
        if (D_8F1DEE5C >= 2) {
            D_8F1DEE5C = 1;
        }
    }
    if (previous != D_8F1DEE5C) {
        if (D_8F1DEE5C != 0) {
            var_a3 = 1;
        } else {
            var_a3 = 0;
        }
        SceneLoader_RequestModelLoad(D_8F1DECA0, D_8F1DEE26, *(Func80041FA0State *)&D_8F1DEE44, var_a3);
    }
}

void func_8F102B48(void) {
    if ((D_80087200->buttonsRepeat) & 0x200) {
        (*(s8 *)((u8 *)(&D_8F1DECA8) + (0xA6))) = (s8) ((*(s8 *)((u8 *)(&D_8F1DECA8) + (0xA6))) - 1);
        if ((*(s8 *)((u8 *)(&D_8F1DECA8) + (0xA6))) < 0) {
            (*(s8 *)((u8 *)(&D_8F1DECA8) + (0xA6))) = 0;
        }
    }
    if ((D_80087200->buttonsRepeat) & 0x100) {
        (*(s8 *)((u8 *)(&D_8F1DECA8) + (0xA6))) = (s8) ((*(s8 *)((u8 *)(&D_8F1DECA8) + (0xA6))) + 1);
        if ((*(s8 *)((u8 *)(&D_8F1DECA8) + (0xA6))) >= 0x10) {
            (*(s8 *)((u8 *)(&D_8F1DECA8) + (0xA6))) = 0xF;
        }
    }
}

s32 func_8F102BC8(void) {
    s32 result = 0;

    if (*(u16 *)((u8 *)D_80087200 + 0xC) & 0x800) {
        D_8F1DEE58--;
        if (D_8F1DEE58 < 0) {
            D_8F1DEE58 = 11;
        }
    } else if (*(u16 *)((u8 *)D_80087200 + 0xC) & 0x400) {
        D_8F1DEE58++;
        if (D_8F1DEE58 >= 12) {
            D_8F1DEE58 = 0;
        }
    }

    switch (D_8F1DEE58) {
        case 0: func_8F101FF4(); break;
        case 1: func_8F1020A4(); break;
        case 2: func_8F102394(); break;
        case 4: func_8F102488(); break;
        case 5: func_8F102618(); break;
        case 6: func_8F102708(); break;
        case 7: func_8F10282C(); break;
        case 8: func_8F1029CC(); break;
        case 9: func_8F102A20(); break;
        case 10: func_8F102A98(); break;
        case 11: func_8F102B48(); break;
    }

    if (*(u16 *)((u8 *)D_80087200 + 8) & 0x8000) {
        if (*(u16 *)((u8 *)D_80087200 + 6) & 0x2000) {
            result = 3;
        } else {
            result = 2;
        }
    } else if (*(u16 *)((u8 *)D_80087200 + 8) & 0x4000) {
        result = 1;
    }
    return result;
}

extern s32 Species_GetByNameRank(s32);
s32 func_8F102D98(void) {
    s32 old_state;
    s32 state;

    old_state = D_8F1DEE24;
    state = func_8F100220(0);
    if (D_80087200->buttonsPressed & R_CBUTTONS) {
        D_8F1DEE18 ^= 1;
    }
    if (D_80087200->buttonsRepeat & L_JPAD) {
        D_8F1DEE1C -= 10;
    }
    if (D_80087200->buttonsRepeat & R_JPAD) {
        D_8F1DEE1C += 10;
    }
    if (D_80087200->buttonsRepeat & U_JPAD) {
        if (--D_8F1DEE20 < 0) {
            D_8F1DEE20 = 0;
            --D_8F1DEE1C;
        }
    }
    if (D_80087200->buttonsRepeat & D_JPAD) {
        if (++D_8F1DEE20 >= 10) {
            D_8F1DEE20 = 9;
            ++D_8F1DEE1C;
        }
    }
    if (D_8F1DEE1C < 0) {
        D_8F1DEE1C = 0;
    }
    if (D_8F1DEE1C >= 272) {
        D_8F1DEE1C = 271;
    }
    if (state >= 0) {
        if (D_8F1DEE18 == 0) {
            D_8F1DEE24 = D_8F1DEE1C + D_8F1DEE20;
        } else {
            D_8F1DEE24 = Species_GetByNameRank((D_8F1DEE1C + D_8F1DEE20) & 0xFF);
        }
        if (D_8F1DEE24 != old_state) {
            D_8F1DEE44 = 0;
            D_8F1DEE5C = 0;
            SceneLoader_RequestModelLoad(D_8F1DECA0, (u16)D_8F1DEE24, *(Func80041FA0State *)&D_8F1DEE44, 0);
        }
    }
    return state;
}


extern s32 func_8F100220(s32);
extern void SpeciesModel_WriteTableToRom(void);
s32 func_8F102F58(void) {
    s32 var_v1;

    var_v1 = func_8F100220(1);
    if (var_v1 == 1) {
        SpeciesModel_WriteTableToRom();
    }
    return var_v1;
}

extern s32 func_8F100220(s32 arg0);
// Returns the callee's value: the photo sub-screen result that state 7 of
// func_8F103478 switches on (-2/-1/0/1). func_8F100220 already leaves it in
// v0, so returning it emits the same instruction stream the void wrapper had.
s32 func_8F102F94(void) {
    return func_8F100220(2);
}


extern f32 SpeciesModel_GetScale(s32);
extern s32 SceneLoader_WaitModelLoad(s32);
extern s32 SceneLoader_PollModelLoad(s32);
extern void func_8F100D58(s32, void *);


void func_8F102FB4(s32 arg0, s32 arg1) {
    s32 var_v0;
    s32 z;
    s16 *values;

    if (arg0 != 0) {
        var_v0 = SceneLoader_WaitModelLoad(D_8F1DECA0);
    } else {
        var_v0 = SceneLoader_PollModelLoad(D_8F1DECA0);
    }
    if (var_v0 != 0) {
        ModelRenderer_ClearDisplayObject(&D_8F1DECA8);
        Model_InitDisplayObject(&D_8F1DECA8, 0, D_8F1DEE26, *(void **)(*(s32 *)(*(s32 *)((u8 *)D_8F1DECA0 + 0x38) + 8)));
        if (arg1 != 0) {
            *(s32 *)D_8F1DEE48 = 0;
            D_8F1DEE34 = 0;
            D_8F1DEE28 = 0;
            D_8F1DEE2C = 0;
            D_8F1DEE38 = 0;
            // FAKE: `z + z` (the target has no such source expression) is what
            // makes IDO schedule `or a2,zero,zero` before the D_8F1DEE3C store and
            // start the pointer-pair temps at t1 instead of t0. z is always 0 here
            // (D_8F1DEE38 was stored as 0 two statements above), so the value is
            // unchanged.
            z = D_8F1DEE38;
            D_8F1DEE3C = z + z;
            ModelAnim_SetResourceAnimation(D_8F1DECA0, &D_8F1DECA8, z);
            func_8003F3BC(&D_8F1DECA8, D_8F1DEE38);
            if (D_8F1DEE24 != 0) {
                D_8F1DEE4C = SpeciesModel_GetScale(D_8F1DEE24);
            } else {
                D_8F1DEE4C = 10.0f;
            }
            func_8F100D58(D_8F1DEE24, &D_8F1DECCC);
            if (D_80094BB0 != NULL) {
                if (D_8F1DEE24 >= 0x98) {
                    values = (s16 *)(((D_8F1DEE24 * 8) - 0x4C0) + (u8 *)D_8F1DEE68);
                    if ((values[2] == -1) && (values[3] == -1)) {
                        values[2] = *((s16 *)(((u8 *)D_80094BB0) + 0x1A));
                        values[3] = *((s16 *)(((u8 *)D_80094BB0) + 0x1C));
                    }
                }
            }
        } else {
            D_8F1DEE28 = -1;
            ModelAnim_SetResourceAnimation(D_8F1DECA0, &D_8F1DECA8, D_8F1DEE28);
            D_8F1DEE38 = -1;
            func_8003F3BC(&D_8F1DECA8, D_8F1DEE38);
        }
    }
}

extern void func_8F102FB4(s32, s32);


s32 func_8F103194(void)
{
  Unk8F103194_Obj *obj;
  Unk8F103194_Res *res;
  s32 done = 0;
  Unk8F101318_AnimRec *anim;
  s32 cur;
  u32 sum;
  s32 *pc;
  s32 *pq;
  if (D_8F1DEE28 == 0)
  {
    D_8F1DEE44 = 0;
    D_8F1DEE5C = D_8F1DEE24 * 0; // FAKE: a plain D_8F1DEE24 use for path 1's address register
    SceneLoader_RequestModelLoad(D_8F1DECA0, D_8F1DEE26, *((Func80041FA0State *) (&D_8F1DEE44)), 0);
    func_8F102FB4(1, 1);
    obj = D_8F1DECB4;
    res = obj->unk2C(0, 0);
    anim = D_8F1DECA0;
    D_8F1039A8 = anim->unk2C;
    if (D_8F1039BC < D_8F1039A8)
    {
      D_8F1039BC = D_8F1039A8;
      D_8F1039B4 = D_8F1DEE24;
    }
    D_8F1039C4 = 0;
    if (res->unk4 > 0)
    {
      ModelAnim_SetResourceAnimation(anim, &D_8F1DECA8, D_8F1DEE28);
      D_8F1039AC = D_8F1DECA0->unk34;
      if (D_8F1DEE24 == 0) // FAKE
      {
      }
      if (D_8F1039C0 < D_8F1039AC)
      {
        D_8F1039C0 = D_8F1039AC;
        D_8F1039B8 = (&D_8F1DEE20)[1]; // D_8F1DEE24 via its neighbour (keeps the address out of the CSE)
      }
      if (D_8F1039C4 < D_8F1039AC)
      {
        D_8F1039C4 = D_8F1039AC;
      }
      D_8F1DEE28++;
    }
    else
    {
      sum = D_8F1039A8 + D_8F1039C4;
      if (D_8F1039B0 < sum)
      {
        D_8F1039B0 = sum;
        D_8F1039A4 = D_8F1DEE24;
      }
      D_8F1DEE24++;
      if (D_8F1DEE24 >= 0x119)
      {
        done = 1;
      }
    }
  }
  else
  {
    obj = D_8F1DECB4;
    res = obj->unk2C(0, 0);
    ModelAnim_SetResourceAnimation(D_8F1DECA0, &D_8F1DECA8, D_8F1DEE28);
    D_8F1039AC = D_8F1DECA0->unk34;
    if (D_8F1039C0 < D_8F1039AC)
    {
      D_8F1039C0 = D_8F1039AC;
      D_8F1039B8 = (&D_8F1DEE20)[1];
    }
    if (D_8F1039C4 < D_8F1039AC)
    {
      D_8F1039C4 = D_8F1039AC;
    }
    D_8F1DEE28++;
    if (D_8F1DEE28 >= res->unk4)
    {
      pc = &D_8F1DEE24;
      pq = &D_8F1DEE24;
      cur = (&D_8F1DEE18)[3]; // FAKE: D_8F1DEE24 through a neighbour, so this load gets its own lui
      if (D_8F1039B0 < (D_8F1039A8 + D_8F1039C4))
      {
        D_8F1039B0 = D_8F1039A8 + D_8F1039C4;
        D_8F1039A4 = cur;
      }
      D_8F1DEE28 = 0;
      if (cur == 0) // FAKE
      {
      }
      *pc = cur + 1;
      if (cur == 0) // FAKE
      {
      }
      if (D_8F1DEE24 >= 0x119)
      {
        done = 1;
      }
    }
  }
  return done;
}

/* mkdraft:func_8F103478 begin */
extern s32 func_8F10018C(s32);
extern void func_8F100274(s32);
extern s32 func_8F1001D0(s32);
extern s32 func_8F103194(void);
extern s32 SceneLoader_RequestModelLoad(s32, u16, Func80041FA0State, s32);
extern s32 D_8F1039A4;
extern u32 D_8F1039A8;
extern u32 D_8F1039AC;
extern u32 D_8F1039B0;
extern s32 D_8F1039B4;
extern s32 D_8F1039B8;
extern u32 D_8F1039BC;
extern u32 D_8F1039C0;
// One step of the main-menu state machine: returns the state to run next, and the
// caller loops until it reports 8 (the state that leaves the menu). States 0 and 6
// wait for the stage fade, 1 handles a menu input result, 5 arms a fixed camera
// position, and 3, 4 and 7 wait on the sub-screens before falling back to state 1.
//@src/fragments/69/fragment69_code.c


s32 func_8F103478(s32 arg0) {
    s32 result = arg0;
    s32 temp_v0;

    switch (arg0) {
        case 0:
            if (StageContext_GetFadeMode() == 0) {
                result = 1;
            }
            break;
        case 1:
            switch (func_8F102BC8()) {
                case 1:
                    if (func_8F10018C(2) != 0) {
                        result = 7;
                        func_8F100274(2);
                    }
                    break;
                case 2:
                    switch (D_8F1DEE58) {
                        case 0:
                            if (func_8F10018C(0) != 0) {
                                result = 3;
                            }
                            break;
                        case 3:
                            // Clears the pending camera/anim state before showing the
                            // fixed-position view; the 5 is the state that arms it.
                            D_8F1DEE24 = 0;
                            D_8F1DEE28 = 0;
                            D_8F1039A4 = 0;
                            D_8F1039B4 = 0;
                            D_8F1039B8 = 0;
                            D_8F1039A8 = 0;
                            D_8F1039AC = 0;
                            D_8F1039B0 = 0;
                            D_8F1039BC = 0;
                            result = 5;
                            D_8F1039C0 = 0;
                            break;
                    }
                    break;
                case 3:
                    if (func_8F10018C(1) != 0) {
                        result = 4;
                    }
                    break;
            }
            break;
        case 3:
            if (func_8F102D98() != -2) {
                if (func_8F1001D0(0) != 0) {
                    result = 1;
                }
            }
            break;
        case 4:
            if (func_8F102F58() != -2) {
                if (func_8F1001D0(1) != 0) {
                    result = 1;
                }
            }
            break;
        case 5:
            if (func_8F103194() != 0) {
                result = 1;
                D_8F1DEE24 = 0x97;
                D_8F1DEE44 = 0;
                D_8F1DEE5C = 0;
                // FAKE: argument 2 is the u16 D_8F1DEE26 (0x8F1DEE26), but it is
                // reached off the D_8F1DEE24 base so the address folds into the
                // base register the 0x97 store already loaded; naming D_8F1DEE26
                // scores 1130.
                SceneLoader_RequestModelLoad(D_8F1DECA0, *(u16 *)((u8 *)&D_8F1DEE24 + 2), *(Func80041FA0State *)&D_8F1DEE44, 0);
            }
            break;
        case 7:
            temp_v0 = func_8F102F94();
            if (temp_v0 != -2) {
                switch (temp_v0) {
                    case 1:
                        result = 6;
                        StageFade_StartFromTransparent(5);
                        break;
                    case -1:
                    case 0:
                        if (func_8F1001D0(2) != 0) {
                            result = 1;
                        }
                        break;
                }
            }
            break;
        case 6:
            if (StageContext_GetFadeMode() == 1) {
                result = 8;
            }
            break;
    }
    return result;
}
/* mkdraft:func_8F103478 end */

extern void func_8F102FB4(s32, s32);
extern s32 func_8F103478(s32);
extern void func_8F1003EC(void);
void func_8F1036F4(void) {
    s32 var_a1;
    s32 temp_v0;
    s32 var_s0;

    var_s0 = 0;
    StageLoader_RunFrames(2);
    StageFade_StartFromOpaque(5);
    do {
        Game_ReadInputs();
        if ((4 != D_8F1DEE58) && (5 != D_8F1DEE58) && (6 != D_8F1DEE58)) {
            var_a1 = 1;
        } else {
            var_a1 = 0;
        }
        func_8F102FB4(0, var_a1);
        func_8F1003EC();
        func_8F101DA0();
        func_8F101CDC();
        temp_v0 = func_8F103478(var_s0);
        var_s0 = temp_v0;
    } while (temp_v0 != 8);
}

extern u8 D_1000000[];
extern u8 D_446E30[];
extern u8 D_447D00[];
s32 func_8F1037C4(s32 arg0, s32 arg1) {
    s32 sp34;
    u8 *var_s1;
    s32 var_s0;

    main_pool_push_state(0x4D444C56); // 'MDLV'
    Gfx_InitDisplayListBuffers(0x10000, 0);
    sp34 = StageContext_Allocate(0, 1, 3, 1, 2, 1);
    ResourceManager_Init(11);
    ResourceManager_LoadTextureFile(51);
    ResourceManager_LoadTextureFile(50);
    var_s1 = D_8F104D20;
    var_s0 = 1;
    do {
        Icon_LoadForPokemon(var_s1, var_s0, 0);
        var_s0++;
        var_s1 += 0xC80;
    } while (var_s0 != 280);
    Font_Init(63, 0);
    Asset_LoadToSegment(((u32)D_1000000 & 0x0F000000) >> 24, D_446E30, D_447D00, 0);
    func_8F100E78();
    StageContext_Activate(sp34);
    func_8F1036F4();
    StageContext_Deactivate();
    func_80047610();
    func_8004C398();
    Gfx_FreeDisplayListBuffers();
    main_pool_pop_state(0x4D444C56); // 'MDLV'
    return 0;
}
