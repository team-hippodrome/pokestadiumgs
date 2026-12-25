#include "global.h"
#include "fragment44.h"
#include "47580.h"
#include "638E0.h"
#include "641E0.h"
#include "4AC10.h"
#include "4F800.h"
#include "4C2E0.h"
#include "44E70.h"


s32 func_8AF0EFF0(void *arg0) {
    void *temp_v0;

    temp_v0 = (*(void **)((u8 *)(arg0) + (0x18)));
    Ui_DrawGradientQuad(0, 0, (*(u16 *)((u8 *)(temp_v0) + (4))), (*(u16 *)((u8 *)(temp_v0) + (6))), &D_8AF26450, &D_8AF26454);
    return 0;
}

extern s32 func_8004C594(s32, s32);
extern void *Text_GetString(s32, s32);
extern s32 func_8004C54C(u32, void *);
extern s16 func_8AF01530(s16);

s32 func_8AF0F040(s32 mode, void *record) {
    s16 index;
    u8 first;
    u8 second;
    char *first_name;
    s32 lookup;

    index = *(s16 *)((u8 *)record + 0x22);
    if (mode != 0 && mode == 1) {
        func_8004C594(3, index);
        lookup = index - 1;
        func_8004C54C(0x2C, (void *)Text_GetString(2, lookup));
        func_8004C54C(0x2D, (void *)Text_GetString(3, lookup));
        func_8004C54C(0x2E, (void *)Text_GetString(1, lookup));
        first = func_8AF01530(Pokemon_GetType1(index));
        second = func_8AF01530(Pokemon_GetType2(index));
        if (first == second) {
            func_8004C54C(0x2F, (void *)Text_GetString(0xC, D_8AF263C4[first]));
        } else {
            first_name = Text_GetString(0xC, D_8AF263C4[first]);
            sprintf(D_8AF26A30, "%s/%s", first_name, Text_GetString(0xC, D_8AF263C4[second]));
            func_8004C54C(0x2F, (void *)D_8AF26A30);
        }
    }
    return 0;
}


void func_8AF0F1A0(s32 mode, void *record) {
    s16 index;
    s16 values[2];
    s16 *entry;

    index = *(s16 *)((u8 *)record + 0x22);
    if (mode != 0 && mode == 1) {
        UiTree_GetDrawOrigin(values);
        entry = D_8AF2F9E0[index];
        entry[0] = index + 1;
        entry[1] = *(s16 *)((u8 *)record + 8) + values[0];
        entry[2] = *(s16 *)((u8 *)record + 0xA) + values[1];
    }
}

extern u8 *func_8AF12410(u8 *, s16);

void func_8AF0F220(u8 code) {
    struct EvolutionEntry {
        u8 method;
        u8 requirement;
        u8 species;
    };
    u8 *entry;
    u8 *copy;
    s16 index;

    entry = (u8 *)Pokemon_GetEvolutions(code);
    if (entry != NULL) {
        for (;;) {
            if (entry[0] == 0) {
                break;
            }
            D_8AF2F9DE++;
            index = D_8AF2F9DE;
            D_8AF2F9D0[index] = entry[2];
            copy = D_8AF2FA70[index];
            *(struct EvolutionEntry *)copy = *(struct EvolutionEntry *)entry;
            func_8AF0F220(entry[2]);
            entry += 3;
        }
    }
}

extern void _bzero(s32 *, s32);
extern void *func_8AF00504(s16);
extern s32 func_8AF003A8(s16);
extern void func_8AC06E98(void *);
extern s32 func_8AC06D8C(s32, s32);
extern void UiNode_SetCallback(void *, void *, void *);
extern void func_8AC02C80(s32, s32, s32, void *);
extern void func_8AF0F220(u8);

extern void func_8004C4B0();
extern s32 ResourceManager_LoadTextureFile(s32);
extern s32 ResourceManager_GetTexture(s32, s32);
extern s32 func_8AC00FAC(u8);
extern s32 PokeIcon_AllocLoadContext(s32);
extern s32 PokeIcon_CreateRenderList(void *, s32, s32, s32);
extern void PokeIcon_SetSlotSpecies(s32, s32, s32);
extern s32 PokeIcon_SetSlotBackdropCallback(s32, s32, s32 (*)(void *));
extern void func_8AC02770(s32, s32, void *, s16);
extern void func_8AF0F1A0(s32, void *);
extern s32 func_8AF0F040(s32, void *);
extern s32 func_8004C54C(u32, void *);
extern s16 D_8AF2D302;
extern void *D_8AF2BA88;
extern R2Obj *D_8AF2FA08[6];
extern R2Obj *D_8AF2FA20[6];
extern R2Obj *D_8AF2FA38[6];
extern R2Obj *D_8AF2FA50[7];
extern R2Obj *D_8AF2FA88;

void func_8AF0F2EC(void) {
    s16 *entry;
    s32 root;
    s16 *p;
    s16 a5a;
    s32 i;
    R2Obj *o;
    s16 count;
    s32 key;
    u8 *rec;
    s16 *e;

    func_8004C4B0(8);
    func_8004C4B0(2);
    func_8004C4B0(3);
    func_8004C4B0(1);
    ResourceManager_LoadTextureFile(0x138);
    Font_ClearItemGroups(D_8AF2FF18, 2);
    Font_SetItemGroups(D_8AF2FF18, 2);
    Font_SetItemGroupAsset(0, ResourceManager_GetTexture(0x138, 0), 0, 0);
    Font_SetItemGroupAsset(1, ResourceManager_GetTexture(0x138, 1), 0, 0);

    p = D_8AF2BAB4;
    p += D_8AF2D302;
    a5a = *--p;
    D_8AF2F9CE = a5a;
    ("ogSetPage_PM_SINKA() scr_ID = %d\n", a5a);
    entry = &D_8AF26A34[a5a];
    func_8AF00504(*entry);
    root = func_8AF003A8(*entry);
    func_8AC06E98((void *)root);
    D_8AF2FA8C = NULL;
    D_8AF2FA90 = NULL;
    _bzero((s32 *)D_8AF2F9D0, 0xE);
    D_8AF2F9CC = func_8AC00FAC(D_8AF2D303);
    D_8AF2F9DE = 0;
    D_8AF2F9D0[0] = D_8AF2F9CC;
    func_8AF0F220(D_8AF2F9CC);

    count = 0;
    for (i = 0; i < 7; i++) {
        if (D_8AF2F9D0[i] > 0) {
            ("SINKA POKEMON[%d] '%s'\n", i, Species_GetName(D_8AF2F9D0[i]));
            count++;
        }
    }

    if (D_8AF2F9CC == 0x3C || D_8AF2F9CC == 0x2B) {
        D_8AF2FA08[0] = (R2Obj *)func_8AC06D8C(root, 0x77695F32);
        D_8AF2FA08[1] = (R2Obj *)func_8AC06D8C(root, 0x77695F31);
    } else {
        D_8AF2FA08[0] = (R2Obj *)func_8AC06D8C(root, 0x77695F31);
        D_8AF2FA08[1] = (R2Obj *)func_8AC06D8C(root, 0x77695F32);
    }
    D_8AF2FA08[2] = (R2Obj *)func_8AC06D8C(root, 0x77695F33);
    D_8AF2FA08[3] = (R2Obj *)func_8AC06D8C(root, 0x77695F34);
    D_8AF2FA08[4] = (R2Obj *)func_8AC06D8C(root, 0x77695F35);
    D_8AF2FA08[5] = (R2Obj *)func_8AC06D8C(root, 0x77695F36);
    func_8AC02C80(root, 0x725F6C5F, 0x725F725F, D_8AF2F9A0);
    D_8AF2BA88 = (void *)PokeIcon_AllocLoadContext(1);

    switch (D_8AF2F9CE) {
    case 0:
    case 1:
        D_8AF26A44 = PokeIcon_CreateRenderList(D_8AF2BA88, count, 0x80, 0x80);
        break;
    case 2:
    case 6:
        D_8AF26A44 = PokeIcon_CreateRenderList(D_8AF2BA88, count, 0x54, 0x54);
        break;
    case 3:
    case 4:
    case 5:
        D_8AF26A44 = PokeIcon_CreateRenderList(D_8AF2BA88, count, 0x40, 0x40);
        break;
    default:
        D_8AF26A44 = PokeIcon_CreateRenderList(D_8AF2BA88, count, 0x40, 0x20);
        break;
    }

    for (i = 0; i < count; i++) {
        PokeIcon_SetSlotSpecies(D_8AF26A44, i, D_8AF2F9D0[i]);
    }
    e = D_8AF2F9E0[0];
    for (i = 0; i < 6; i++, e += 3) {
        *e = 0;
        if (D_8AF2FA08[i] != NULL) {
            ("pane_win[%d] = 0x%08x\n", i, D_8AF2FA08[i]);
            UiNode_SetCallback(D_8AF2FA08[i], func_8AF0F1A0, (void *)i);
            PokeIcon_SetSlotBackdropCallback(D_8AF26A44, i, func_8AF0EFF0);
        }
    }
    func_8004C54C(0x19, Species_GetName(D_8AF2D302));
    D_8AF2FA88 = (R2Obj *)func_8AC06D8C(root, 0x736C6966);
    D_8AF2FA88->x = 0x3B;
    D_8AF2FA88->y = a5a + 0x56;

    if (D_8AF2F9CC == 0x3C || D_8AF2F9CC == 0x2B) {
        D_8AF2FA20[1] = (R2Obj *)func_8AC06D8C(root, 0x706F5F31);
        D_8AF2FA20[0] = (R2Obj *)func_8AC06D8C(root, 0x706F5F32);
        D_8AF2FA38[1] = (R2Obj *)func_8AC06D8C(root, 0x64655F31);
        D_8AF2FA38[0] = (R2Obj *)func_8AC06D8C(root, 0x64655F32);
    } else {
        D_8AF2FA20[0] = (R2Obj *)func_8AC06D8C(root, 0x706F5F31);
        D_8AF2FA20[1] = (R2Obj *)func_8AC06D8C(root, 0x706F5F32);
        D_8AF2FA38[0] = (R2Obj *)func_8AC06D8C(root, 0x64655F31);
        D_8AF2FA38[1] = (R2Obj *)func_8AC06D8C(root, 0x64655F32);
    }
    D_8AF2FA20[2] = (R2Obj *)func_8AC06D8C(root, 0x706F5F33);
    D_8AF2FA20[3] = (R2Obj *)func_8AC06D8C(root, 0x706F5F34);
    D_8AF2FA20[4] = (R2Obj *)func_8AC06D8C(root, 0x706F5F35);
    D_8AF2FA20[5] = (R2Obj *)func_8AC06D8C(root, 0x706F5F36);
    D_8AF2FA38[2] = (R2Obj *)func_8AC06D8C(root, 0x64655F33);
    D_8AF2FA38[3] = (R2Obj *)func_8AC06D8C(root, 0x64655F34);
    D_8AF2FA38[4] = (R2Obj *)func_8AC06D8C(root, 0x64655F35);
    D_8AF2FA38[5] = (R2Obj *)func_8AC06D8C(root, 0x64655F36);

    for (i = 0; i < 6; i++) {
        if (D_8AF2FA20[i] != NULL && D_8AF2FA38[i] != NULL && D_8AF2F9D0[i] > 0) {
            D_8AF2FA20[i]->x = 0;
            D_8AF2FA20[i]->y = D_8AF2F9D0[i] - 1;
            UiNode_SetCallback(D_8AF2FA38[i], func_8AF0F040, (void *)(s32)D_8AF2F9D0[i]);
        }
    }

    D_8AF2FA50[0] = NULL;
    if (D_8AF2F9CC == 0x3C || D_8AF2F9CC == 0x2B) {
        D_8AF2FA50[1] = (R2Obj *)func_8AC06D8C(root, 0x6C765F32);
        D_8AF2FA50[2] = (R2Obj *)func_8AC06D8C(root, 0x6C765F33);
        D_8AF2FA50[3] = (R2Obj *)func_8AC06D8C(root, 0x6C765F31);
    } else if (D_8AF2F9CC == 0xEC) {
        D_8AF2FA50[1] = (R2Obj *)func_8AC06D8C(root, 0x6C765F33);
        D_8AF2FA50[2] = (R2Obj *)func_8AC06D8C(root, 0x6C765F32);
        D_8AF2FA50[3] = (R2Obj *)func_8AC06D8C(root, 0x6C765F31);
    } else {
        D_8AF2FA50[1] = (R2Obj *)func_8AC06D8C(root, 0x6C765F31);
        D_8AF2FA50[2] = (R2Obj *)func_8AC06D8C(root, 0x6C765F32);
        D_8AF2FA50[3] = (R2Obj *)func_8AC06D8C(root, 0x6C765F33);
    }
    D_8AF2FA50[4] = (R2Obj *)func_8AC06D8C(root, 0x6C765F34);
    D_8AF2FA50[5] = (R2Obj *)func_8AC06D8C(root, 0x6C765F35);

    switch (*entry) {
    case 0x2A:
        func_8AC02770(root, 0x79615F31, D_8AF2FB28, 0xA);
        if ((s16)D_8AF2F9CE == 0) {
            o = (R2Obj *)D_8AF2FA08[1];
            o->flags &= ~2;
            D_8AF2FA50[1]->flags &= ~2;
            D_8AF2FA38[1]->flags &= ~1;
            o = (R2Obj *)func_8AC06D8C(root, 0x79615F31);
            o->flags &= ~1;
            o = (R2Obj *)func_8AC06D8C(root, 0x6F6E6F66);
            o->flags &= ~1;
        } else {
            o = (R2Obj *)func_8AC06D8C(root, 0x6E617369);
            o->flags &= ~1;
        }
        break;
    case 0x33:
        func_8AC02770(root, 0x79615F31, D_8AF2FB28, 0xA);
        D_8AF2FA8C = (void *)func_8AC06D8C(root, 0x6F6E5F31);
        D_8AF2FA90 = (void *)func_8AC06D8C(root, 0x6F6E5F32);
        if (D_8AF2F9CC == 0x4F) {
            o = (R2Obj *)D_8AF2FA8C;
            o->flags &= ~2;
            D_8AF2FA50[2]->flags &= ~2;
            func_8AC02770(root, 0x6F6E5F32, D_8AF2FAC8, 0xA);
        } else {
            o = (R2Obj *)D_8AF2FA90;
            o->flags &= ~2;
            D_8AF2FA50[3]->flags &= ~2;
            func_8AC02770(root, 0x6F6E5F31, D_8AF2FA98, 0xA);
        }
        break;
    case 0x1F:
        func_8AC02770(root, 0x79616A69, D_8AF2FAF8, 0xA);
        func_8AC02770(root, 0x79615F32, D_8AF2FB58, 0xA);
        func_8AC02770(root, 0x79615F33, D_8AF2FB88, 0xA);
        break;
    case 0x25:
        func_8AC02770(root, 0x79615F31, D_8AF2FB28, 0xA);
        func_8AC02770(root, 0x79615F32, D_8AF2FB58, 0xA);
        func_8AC02770(root, 0x79615F33, D_8AF2FB88, 0xA);
        func_8AC02770(root, 0x79615F34, D_8AF2FBB8, 0xA);
        func_8AC02770(root, 0x79615F35, D_8AF2FBE8, 0xA);
        break;
    }

    for (i = 0; i < 7; i++) {
        if (D_8AF2FA50[i] == NULL) {
            continue;
        }
        rec = D_8AF2FA70[i];
        switch (rec[0]) {
        case 1:
            switch (i) {
            case 1:
                D_8AF2FA50[i]->x = 0x3B;
                D_8AF2FA50[i]->y = 0x48;
                sprintf(D_8AF2FC18, "%d", D_8AF2FA74);
                func_8004C54C(0x3B, (void *)D_8AF2FC18);
                break;
            case 2:
                D_8AF2FA50[i]->x = 0x3B;
                D_8AF2FA50[i]->y = 0x49;
                sprintf(D_8AF2FD18, "%d", D_8AF2FA77);
                func_8004C54C(0x3C, (void *)D_8AF2FD18);
                break;
            default:
                D_8AF2FA50[i]->x = 0;
                D_8AF2FA50[i]->y = 0;
                break;
            }
            break;
        case 2:
            D_8AF2FA50[i]->x = 8;
            D_8AF2FA50[i]->y = rec[1] - 1;
            break;
        case 3:
            D_8AF2FA50[i]->x = 0x3B;
            switch (rec[1]) {
            case 1:
                D_8AF2FA50[i]->y = 0x4A;
                break;
            case 2:
                D_8AF2FA50[i]->y = 0x4B;
                break;
            case 3:
                D_8AF2FA50[i]->y = 0x4C;
                break;
            }
            break;
        case 4:
            D_8AF2FA50[i]->x = 0x3B;
            switch (rec[1]) {
            case 0x52:
                D_8AF2FA50[i]->y = 0x4E;
                break;
            case 0x8F:
                D_8AF2FA50[i]->y = 0x4F;
                break;
            case 0x97:
                D_8AF2FA50[i]->y = 0x50;
                break;
            case 0xAC:
                D_8AF2FA50[i]->y = 0x51;
                break;
            default:
                D_8AF2FA50[i]->y = 0x4D;
                break;
            }
            break;
        case 5:
            D_8AF2FA50[i]->x = 0x3B;
            D_8AF2FA50[i]->y = 0x52;
            break;
        case 6:
            D_8AF2FA50[i]->x = 0x3B;
            D_8AF2FA50[i]->y = 0x53;
            break;
        case 7:
            D_8AF2FA50[i]->x = 0x3B;
            D_8AF2FA50[i]->y = 0x54;
            break;
        default:
            D_8AF2FA50[i]->x = 0;
            D_8AF2FA50[i]->y = D_8AF2F9D0[i] - 1;
            break;
        }
    }
    if (D_8AF2F9CC == 0x4F) {
        D_8AF2FA50[3]->x = 0x3B;
        *(s16 *)&D_8AF2FA50[3]->y = 0x4E;
    }
    ("ogSetPage_PM_SINKA() End.\n");
}


extern void func_8AC007FC(void);
extern s32 PokeIcon_IsListIdle(s32);
extern void func_8AF00130(s32);
extern void func_8AC06D70(void *, u32, u32, s32);


s32 func_8AF1000C(void) {
    s16 result;

    ("ogDrawPage_PM_SINKA() icon_size = %d  pic_man = 0x%08x\n");
    func_8AC007FC();
    result = 12;
    if ((*(u16 *)((u8 *)D_8AF263C0 + 8) & 0x4000) && PokeIcon_IsListIdle(D_8AF26A44)) {
        func_8AF00130(3);
        result = 10;
        D_8AF26A44 = 0;
    }
    if (D_8AF2FA8C != NULL && *(s32 *)((u8 *)D_8AF2FA8C + 0x1C) != 0) {
        func_8AC06D70(D_8AF2FA98, (u32)0xB93732FF, (u32)0xC39B6EFF, 3);
    }
    if (D_8AF2FA90 != NULL && *(s32 *)((u8 *)D_8AF2FA90 + 0x1C) != 0) {
        func_8AC06D70(D_8AF2FAC8, (u32)0xB93732FF, (u32)0xC39B6EFF, 5);
    }
    switch ((s16)D_8AF2F9CE) {
    case 1:
        func_8AC06D70(D_8AF2FB28, (u32)0xB93732FF, (u32)0xC39B6EFF, 5);
        break;
    case 2: case 6:
        func_8AC06D70(D_8AF2FB28, (u32)0xB93732FF, (u32)0xC39B6EFF, 0);
        break;
    case 3: case 4:
        if (D_8AF2F9CC == 0xEC) {
            func_8AC06D70(D_8AF2FAF8, (u32)0xB93732FF, (u32)0xC39B6EFF, 3);
        } else {
            func_8AC06D70(D_8AF2FAF8, (u32)0xB93732FF, (u32)0xC39B6EFF, 0);
        }
        func_8AC06D70(D_8AF2FB58, (u32)0xB93732FF, (u32)0xC39B6EFF, 0);
        func_8AC06D70(D_8AF2FB88, (u32)0xB93732FF, (u32)0xC39B6EFF, 5);
        break;
    case 5:
        func_8AC06D70(D_8AF2FB28, (u32)0xB93732FF, (u32)0xC39B6EFF, 3);
        func_8AC06D70(D_8AF2FB58, (u32)0xB93732FF, (u32)0xC39B6EFF, 3);
        func_8AC06D70(D_8AF2FB88, (u32)0xB93732FF, (u32)0xC39B6EFF, 0);
        func_8AC06D70(D_8AF2FBB8, (u32)0xB93732FF, (u32)0xC39B6EFF, 5);
        func_8AC06D70(D_8AF2FBE8, (u32)0xB93732FF, (u32)0xC39B6EFF, 5);
        break;
    }
    return result;
}

s32 func_8AF1025C(s16 code) {
    s32 result;

    switch (code) {
    case 0: case 1:
        result = 0x80;
        break;
    case 2: case 6:
        result = 0x54;
        break;
    case 3: case 4: case 5:
        result = 0x40;
        break;
    default:
        result = -1;
        break;
    }
    return result;
}


/* Preserve one logical source line for IDO's instruction scheduling. */
void func_8AF102AC(s16 x, s16 y, u8 *image) { \
    s32 row; \
    s32 i; \
    u8 *texture; \
    switch (D_8AF2F9CE) { \
    case 0: case 1: \
        row = y; \
        i = 0; \
        texture = image; \
        do { \
            Gfx_DrawTextureRgba16(x, row, 128, 16, texture, 128, 0); \
            i += 4096; \
            row += 16; \
            texture += 4096; \
        } while (i != 32768); \
        break; \
    case 2: case 6: \
        row = y; \
        i = 0; \
        texture = image; \
        do { \
            Gfx_DrawTextureRgba16(x, row, 84, 21, texture, 84, 0); \
            i += 3528; \
            row += 21; \
            texture += 3528; \
        } while (i != 14112); \
        break; \
    case 3: case 4: case 5: \
        Gfx_DrawTextureRgba16(x, y, 64, 32, image, 64, 0); \
        Gfx_DrawTextureRgba16(x, y + 32, 64, 32, image + 0x1000, 64, 0); \
        break; \
    } \
}

struct B4410State;
extern s32 PokeIcon_GetImage(struct B4410State *, s32);

void func_8AF1043C(void) {
    s32 i;

    func_8AF1025C((s16)D_8AF2F9CE);
    if (D_8AF26A44 != 0) {
        gSPDisplayList(D_800D0510++, D_80094E38);
        gDPSetRenderMode(D_800D0510++, G_RM_AA_OPA_SURF, G_RM_AA_OPA_SURF2);
        for (i = 0; i < 6UL; i++) {
            if (D_8AF2F9E0[i][0] != 0) {
                if (D_8AF2F9D0[i] == 0) {
                    continue;
                }

                func_8AF102AC(D_8AF2F9E0[i][1], D_8AF2F9E0[i][2], (u8 *)PokeIcon_GetImage((struct B4410State *)D_8AF26A44, i));
            }
        }
    }
}

extern void PokeIcon_UpdateListLoads(s32, s32);

void func_8AF10540(void) {
    if (D_8AF26A44 != 0) {
        PokeIcon_UpdateListLoads(D_8AF26A44, 0);
    }
}

extern void func_8AC015B0(s16, s16, s32, s32, s16);

s32 func_8AF10570(s32 mode, void *record) {
    s16 x;
    s16 y;
    void *preserved;
    s16 values[2];

    preserved = record;
    switch (mode) {
    case 0:
        *(u16 *)((u8 *)preserved + 2) &= 0xFFFD;
        break;
    case 1:
        UiTree_GetDrawOrigin(values);
        x = *(s16 *)((u8 *)preserved + 8) + values[0];
        y = *(s16 *)((u8 *)preserved + 0xA) + values[1];
        func_8AC015B0(x, y, (s32)(D_8AF26A58), D_8AF26F1C, D_8AF30FF8);
        break;
    }
    return 0;
}

s32 func_8AF1060C(s32 mode, void *record) {
    s16 x;
    s16 y;
    void *preserved;
    s16 values[2];

    preserved = record;
    switch (mode) {
    case 0:
        *(u16 *)((u8 *)preserved + 2) &= 0xFFFD;
        break;
    case 1:
        UiTree_GetDrawOrigin(values);
        x = *(s16 *)((u8 *)preserved + 8) + values[0];
        y = *(s16 *)((u8 *)preserved + 0xA) + values[1];
        func_8AC015B0(x, y, (s32)(D_8AF26B98), D_8AF26F24, D_8AF30FFC);
        break;
    }
    return 0;
}

extern void func_8AC01574(s16, s16, s32, s32, s16);

s32 func_8AF106A8(s32 mode, void *record) {
    void *preserved;
    s16 x;
    s16 y;
    s16 values[2];

    preserved = record;
    switch (mode) {
    case 0:
        *(u16 *)((u8 *)preserved + 2) &= 0xFFFD;
        break;
    case 1:
        UiTree_GetDrawOrigin(values);
        x = *(s16 *)((u8 *)preserved + 8) + values[0];
        y = *(s16 *)((u8 *)preserved + 0xA) + values[1];
        if (D_8AF31000 == 3) {
            func_8AC01574(x, y, (s32)D_8AF26DD8, D_8AF26F20, D_8AF30FFA);
        } else {
            func_8AC015B0(x, y, (s32)D_8AF26DD8, D_8AF26F20, D_8AF30FFA);
        }
        break;
    }
    return 0;
}

s32 func_8AF10784(s32 mode, void *record) {
    s16 x;
    s16 y;
    void *preserved;
    s16 values[2];

    preserved = record;
    switch (mode) {
    case 0:
        *(u16 *)((u8 *)preserved + 2) &= 0xFFFD;
        break;
    case 1:
        UiTree_GetDrawOrigin(values);
        x = *(s16 *)((u8 *)preserved + 8) + values[0];
        y = *(s16 *)((u8 *)preserved + 0xA) + values[1];
        func_8AC015B0(x, y, (s32)(D_8AF30158 + D_8AF30FFA * 0x1A0), D_8AF26F28, D_8AF30FFE);
        break;
    }
    return 0;
}


void func_8AF10840(void) {
    *(u16 *)((u8 *)D_8AF3011C + 2) &= ~2;
    *(u16 *)((u8 *)D_8AF30128 + 2) &= ~2;
    *(u16 *)((u8 *)D_8AF30120 + 2) &= ~2;
    *(u16 *)((u8 *)D_8AF3012C + 2) &= ~2;
    *(u16 *)((u8 *)D_8AF30124 + 2) &= ~2;
    *(u16 *)((u8 *)D_8AF30130 + 2) &= ~2;
}

void func_8AF108BC(void) {
    (*(u16 *)((u8 *)(D_8AF3011C) + (2))) = (u16) ((*(u16 *)((u8 *)(D_8AF3011C) + (2))) | 2);
    (*(u16 *)((u8 *)(D_8AF30128) + (2))) = (u16) ((*(u16 *)((u8 *)(D_8AF30128) + (2))) | 2);
    (*(u16 *)((u8 *)(D_8AF30120) + (2))) = (u16) ((*(u16 *)((u8 *)(D_8AF30120) + (2))) | 2);
    (*(u16 *)((u8 *)(D_8AF3012C) + (2))) = (u16) ((*(u16 *)((u8 *)(D_8AF3012C) + (2))) | 2);
    (*(u16 *)((u8 *)(D_8AF30124) + (2))) = (u16) ((*(u16 *)((u8 *)(D_8AF30124) + (2))) | 2);
    (*(u16 *)((u8 *)(D_8AF30130) + (2))) = (u16) ((*(u16 *)((u8 *)(D_8AF30130) + (2))) | 2);
}

void func_8AF10938(u8 *arg0, s32 arg1, s32 arg2) {
    *(s32 *)(arg0 + 0x28) = arg1;
    *(s32 *)(arg0 + 0x2C) = arg2;
}


void func_8AF10944(void) {
    D_8AF300C8->unk_02 &= ~1;
    D_8AF300CC->unk_02 &= ~1;
    D_8AF300D0->unk_02 &= ~1;
    func_8AF10938(D_8AF30128, (s32)0xC3A05AFF, (s32)0xE1C38CFF);
    func_8AF10938(D_8AF3012C, (s32)0xC3A05AFF, (s32)0xE1C38CFF);
    func_8AF10938(D_8AF30130, (s32)0xC3A05AFF, (s32)0xE1C38CFF);
    if (D_8AF31000 == 0) {
        switch (D_8AF300C4) {
        case 0:
            D_8AF300C8->unk_02 |= 1;
            func_8AF10938(D_8AF30128, (s32)0xFFFF00FF, (s32)0xFFFF00FF);
            break;
        case 2:
            D_8AF300CC->unk_02 |= 1;
            func_8AF10938(D_8AF3012C, (s32)0xFFFF00FF, (s32)0xFFFF00FF);
            break;
        case 1:
            D_8AF300D0->unk_02 |= 1;
            func_8AF10938(D_8AF30130, (s32)0xFFFF00FF, (s32)0xFFFF00FF);
            break;
        }
    }
}

extern void _bzero(s32 *, s32);
extern Color_RGBA8 D_8AF26A50;
extern Color_RGBA8 D_8AF26A54;

void func_8AF10AB8(void) {
    u8 *bank;
    u8 *record;
    s32 count;
    s32 first;
    s32 i;
    s16 *descriptor;
    s32 group;

    _bzero((s32 *)D_8AF30158, 0xEA0);
    descriptor = &D_8AF26EF8[0][0];
    for (group = 0; group < 9; group++) {
        count = descriptor[1];
        first = descriptor[0];
        bank = D_8AF30158 + group * 0x1A0;
        record = bank;
        for (i = 0; i < count; i++) {
            *(s16 *)(record + 0) = 1;
            *(s16 *)(record + 2) = 0;
            *(s16 *)(record + 4) = i * 0x18;
            *(s32 *)(record + 8) = 0x3B;
            *(s32 *)(record + 0xC) = first + i;
            *(Color_RGBA8 *)(record + 0x16) = D_8AF26A50;
            *(Color_RGBA8 *)(record + 0x1A) = D_8AF26A54;
            record += 0x20;
        }
        descriptor += 2;
    }
}

void func_8AF10CD4(void) {
    D_8AF31000 = 0;
    D_8AF30FF8 = 0;
    D_8AF30FFC = 0;
    D_8AF30FFA = 0;
    D_8AF30FFE = 0;
    D_8AF300C4 = 0;
}

extern void *func_8AF00504(s16);
extern s32 func_8AF003A8(s16);
extern void func_8AC06E98(void *);
extern void func_8AC05E40(s32, s32, s32);
extern s32 func_8AC06D8C(s32, s32);
extern void func_8AC02C80(s32, s32, s32, void *);
extern s16 func_8AC01354(void *, s32);
extern void func_8AC0080C(s16);
extern s32 func_8AF013D8(s32, void *);
extern s32 func_8AF10570(s32, void *);
extern s32 func_8AF1060C(s32, void *);
extern s32 func_8AF106A8(s32, void *);
extern s32 func_8AF10784(s32, void *);

void func_8AF10D08(void) {
    s32 page;

    func_8AF00504(0x1B);
    func_8AF00504(0x35);
    page = func_8AF003A8(0x1B);
    func_8AC06E98((void *)page);
    func_8AC05E40(page, 0x6E616D65, (s32)D_8AF2FF40);
    func_8AC05E40(page, 0x74797065, (s32)D_8AF2FFB8);
    func_8AC05E40(page, 0x6B6F6B61, (s32)D_8AF30030);
    D_8AF300A8 = D_8AF2FF40;
    D_8AF300AC = D_8AF2FFB8;
    D_8AF300B0 = D_8AF30030;
    D_8AF300D8 = (void *)func_8AC06D8C(page, 0x6E616D65);
    D_8AF300DC = (void *)func_8AC06D8C(page, 0x74797065);
    D_8AF300E0 = (void *)func_8AC06D8C(page, 0x6B6F6B61);
    D_8AF300C8 = (void *)func_8AC06D8C(page, 0x74655F31);
    D_8AF300CC = (void *)func_8AC06D8C(page, 0x74655F32);
    D_8AF300D0 = (void *)func_8AC06D8C(page, 0x74655F33);
    UiNode_SetCallback((void *)D_8AF300C8, (void *)func_8AF013D8, NULL);
    UiNode_SetCallback((void *)D_8AF300CC, (void *)func_8AF013D8, NULL);
    UiNode_SetCallback((void *)D_8AF300D0, (void *)func_8AF013D8, NULL);
    D_8AF300D4 = (void *)func_8AC06D8C(page, 0x626F6F6B);
    D_8AF3011C = (void *)func_8AC06D8C(page, 0x6E5F7769);
    D_8AF30120 = (void *)func_8AC06D8C(page, 0x745F7769);
    D_8AF30124 = (void *)func_8AC06D8C(page, 0x6B5F7769);
    D_8AF30128 = (void *)func_8AC06D8C(page, 0x6E5F3230);
    D_8AF3012C = (void *)func_8AC06D8C(page, 0x745F3230);
    D_8AF30130 = (void *)func_8AC06D8C(page, 0x6B5F3230);
    D_8AF30134 = (void *)func_8AC06D8C(page, 0x6E6E6E6E);
    D_8AF30138 = (void *)func_8AC06D8C(page, 0x6E5F6E5F);
    D_8AF30134->unk_02 &= 0xFFFE;
    D_8AF30134->unk_02 &= 0xFFFD;
    D_8AF3013C = (void *)func_8AC06D8C(page, 0x74747474);
    D_8AF30140 = (void *)func_8AC06D8C(page, 0x745F745F);
    D_8AF3013C->unk_02 &= 0xFFFE;
    D_8AF3013C->unk_02 &= 0xFFFD;
    D_8AF30144 = (void *)func_8AC06D8C(page, 0x6B6B6B6B);
    D_8AF30148 = (void *)func_8AC06D8C(page, 0x6B5F6B5F);
    D_8AF30144->unk_02 &= 0xFFFE;
    D_8AF30144->unk_02 &= 0xFFFD;
    D_8AF3014C = (void *)func_8AC06D8C(page, 0x6B326B32);
    D_8AF30150 = (void *)func_8AC06D8C(page, 0x6B5F325F);
    D_8AF3014C->unk_02 &= 0xFFFE;
    D_8AF3014C->unk_02 &= 0xFFFD;
    UiNode_SetCallback((void *)D_8AF30138, (void *)func_8AF10570, NULL);
    UiNode_SetCallback((void *)D_8AF30140, (void *)func_8AF1060C, NULL);
    UiNode_SetCallback((void *)D_8AF30148, (void *)func_8AF106A8, NULL);
    UiNode_SetCallback((void *)D_8AF30150, (void *)func_8AF10784, NULL);
    page = func_8AF003A8(0x35);
    func_8AC02C80(page, 0x74697431, 0x74697432, D_8AF300E8);
    D_8AF30114 = (void *)func_8AC06D8C(page, 0x7469746C);
    D_8AF30114->unk_30 = 0x36;
    D_8AF30114->unk_32 = 0x10;
    D_8AF26F1C = func_8AC01354(D_8AF26A58, 10);
    D_8AF26F20 = func_8AC01354(D_8AF26DD8, 9);
    D_8AF26F24 = func_8AC01354(D_8AF26B98, 18);
    func_8AF10AB8();
    func_8AC01354(D_8AF30158 + D_8AF30FFA * 0x1A0, 13);
    func_8AF10944();
    switch (D_8AF31000) {
    case 1:
        D_8AF300B8 = D_8AF300A8;
        D_8AF300BC = D_8AF300AC;
        D_8AF300C0 = D_8AF300B0;
        func_8AF10840();
        goto scale;
    case 4:
        D_8AF300BC = D_8AF300A8;
        D_8AF300B8 = D_8AF300AC;
        D_8AF300C0 = D_8AF300B0;
        func_8AF10840();
        goto scale;
    case 2: case 3:
        D_8AF300BC = D_8AF300A8;
        D_8AF300C0 = D_8AF300AC;
        D_8AF300B8 = D_8AF300B0;
        func_8AF10840();
        goto scale;
    case 0:
    default:
        break;
    }
scale:
    if (D_8AF31000 != 0) {
        D_8AF300B8->unk_40 = 0.6f;
        D_8AF300B8->unk_44 = 0.6f;
        D_8AF300BC->unk_40 = 0.01f;
        D_8AF300BC->unk_44 = 0.01f;
        D_8AF300C0->unk_40 = 0.01f;
        D_8AF300C0->unk_44 = 0.01f;
        D_8AF300B8->unk_48 = 120.0f;
        D_8AF300B8->unk_4C = 180.0f;
    }
#ifndef VERSION_JP
    func_8AC0080C(4);
#endif
}

void func_8AF11358(f32 *arg0, f32 arg1, f32 arg2) {
    f32 value = *arg0;
    if (arg1 < value) {
        value -= arg2;
        if (value < arg1) value = arg1;
        *arg0 = value;
    }
}

void func_8AF11398(f32 *arg0, f32 arg1, f32 arg2) {
    f32 value = *arg0;
    if (value < arg1) {
        value += arg2;
        if (arg1 < value) value = arg1;
        *arg0 = value;
    }
}

extern void func_8AF124A8(s16);
extern u8 *func_8AF125D0(s16);
extern void func_8AF127E8(s16, s16);
extern void func_8AC06400(void *, void *);
extern void func_8AF11358(f32 *, f32, f32);
extern void func_8AF11398(f32 *, f32, f32);

s16 func_8AF113D8(void) {
    s16 ret;
    s32 v1;
    s16 sub;
    s16 prev;
    f32 scale;

    prev = D_8AF31000;
    if (D_8AF31000 == 1 || D_8AF31000 == 2 || D_8AF31000 == 3 || D_8AF31000 == 4) {
        func_8AC007FC();
    }
    ret = 13;
    switch (D_8AF31000) {
    case 0:
        v1 = *(u16 *)((u8 *)D_8AF263C0 + 8);
        if (v1 & 0x4000) {
            func_8AF00130(3);
            return 7;
        }
        sub = D_8AF300C4;
        switch (D_8AF300C4) {
        case 0:
            if (v1 & 0x100) {
                D_8AF300C4 = 2;
            } else if (v1 & 0x8000) {
                func_8AF00130(0xC0);
                D_8AF31000 = 5;
                D_8AF30FF8 = 0;
                D_8AF30118 = (s32)D_8AF300A8->unk_48;
                D_8AF3011A = (s32)D_8AF300A8->unk_4C;
                func_8AF10840();
            }
            break;
        case 2:
            if (v1 & 0x200) {
                D_8AF300C4 = 0;
            } else if (v1 & 0x100) {
                D_8AF300C4 = 1;
            } else if (v1 & 0x8000) {
                func_8AF00130(0xC0);
                D_8AF31000 = 7;
                D_8AF30FFC = 0;
                D_8AF31002 = 0;
                D_8AF31004 = 0;
                D_8AF30118 = (s32)D_8AF300AC->unk_48;
                D_8AF3011A = (s32)D_8AF300AC->unk_4C;
                func_8AF10840();
            }
            break;
        case 1:
            if (v1 & 0x200) {
                D_8AF300C4 = 2;
            } else if (v1 & 0x8000) {
                func_8AF00130(0xC0);
                D_8AF31000 = 6;
                D_8AF30FFA = 0;
                D_8AF30FFE = 0;
                D_8AF30118 = (s32)D_8AF300B0->unk_48;
                D_8AF3011A = (s32)D_8AF300B0->unk_4C;
                func_8AF10840();
            }
            break;
        }
        if (sub != D_8AF300C4) {
            func_8AF00130(1);
        }
        break;
    case 1:
        v1 = *(u16 *)((u8 *)D_8AF263C0 + 8);
        if (v1 & 0x8000) {
            func_8AF00130(0xC1);
            ret = 14;
            func_8AF12E7C();
            func_8AF124A8(D_8AF30FF8);
        } else if (v1 & 0x4000) {
            func_8AF00130(3);
            D_8AF31000 = 8;
        } else {
            v1 = *(u16 *)((u8 *)D_8AF263C0 + 0xC);
            if ((v1 & 0x800) && D_8AF30FF8 > 0) {
                func_8AF00130(1);
                D_8AF30FF8 -= 1;
            } else if ((v1 & 0x400) && D_8AF30FF8 < D_8AF26F1C - 1) {
                func_8AF00130(1);
                D_8AF30FF8 += 1;
            }
        }
        break;
    case 4:
        v1 = *(u16 *)((u8 *)D_8AF263C0 + 8);
        if (v1 & 0x8000) {
            func_8AF00130(0xC1);
            ret = 14;
            func_8AF12E7C();
            func_8AF125D0(D_8AF30FFC);
        } else if (v1 & 0x4000) {
            func_8AF00130(3);
            D_8AF31000 = 10;
        } else {
            v1 = *(u16 *)((u8 *)D_8AF263C0 + 0xC);
            if ((v1 & 0x800) && D_8AF31004 > 0) {
                D_8AF31004 -= 1;
                func_8AF00130(1);
            } else if ((v1 & 0x400) && D_8AF31004 < 8) {
                D_8AF31004 += 1;
                func_8AF00130(1);
            } else if ((v1 & 0x200) && D_8AF31002 > 0) {
                D_8AF31002 -= 1;
                func_8AF00130(1);
            } else if ((v1 & 0x100) && D_8AF31002 <= 0) {
                D_8AF31002 += 1;
                func_8AF00130(1);
            }
        }
        D_8AF30FFC = D_8AF31004 + D_8AF31002 * 9;
        break;
    case 2:
        v1 = *(u16 *)((u8 *)D_8AF263C0 + 8);
        if (v1 & 0x8000) {
            func_8AF00130(0xC1);
            D_8AF26F28 = D_8AF26EFA[D_8AF30FFA][0];
            func_8AC01354(D_8AF30158 + D_8AF30FFA * 0x1A0, D_8AF26F28);
            if (D_8AF26F28 > 0) {
                D_8AF30FFE = 0;
                D_8AF31000 = 3;
            } else {
                ret = 14;
                func_8AF12E7C();
                func_8AF127E8(D_8AF30FFA, -1);
            }
        } else if (v1 & 0x4000) {
            func_8AF00130(3);
            D_8AF31000 = 9;
        } else {
            v1 = *(u16 *)((u8 *)D_8AF263C0 + 0xC);
            if ((v1 & 0x800) && D_8AF30FFA > 0) {
                func_8AF00130(1);
                D_8AF30FFA -= 1;
            } else if ((v1 & 0x400) && D_8AF30FFA < D_8AF26F20 - 1) {
                func_8AF00130(1);
                D_8AF30FFA += 1;
            }
        }
        break;
    case 3:
        v1 = *(u16 *)((u8 *)D_8AF263C0 + 8);
        if (v1 & 0x8000) {
            func_8AF00130(0xC1);
            ret = 14;
            func_8AF12E7C();
            func_8AF127E8(D_8AF30FFA, D_8AF30FFE);
        } else if (v1 & 0x4000) {
            func_8AF00130(3);
            D_8AF31000 = 2;
        } else {
            v1 = *(u16 *)((u8 *)D_8AF263C0 + 0xC);
            if ((v1 & 0x800) && D_8AF30FFE > 0) {
                func_8AF00130(1);
                D_8AF30FFE -= 1;
            } else if ((v1 & 0x400) && D_8AF30FFE < D_8AF26F28 - 1) {
                func_8AF00130(1);
                D_8AF30FFE += 1;
            }
        }
        break;
    }

    if (prev != D_8AF31000) {
        if (D_8AF31000 == 1 || D_8AF31000 == 2 || D_8AF31000 == 3 || D_8AF31000 == 4) {
            func_8AC0080C(4);
        }
    }

    switch (D_8AF31000) {
    case 0:
        func_8AC06400(D_8AF300A8, D_8AF300D8);
        func_8AC06400(D_8AF300AC, D_8AF300DC);
        func_8AC06400(D_8AF300B0, D_8AF300E0);
        switch (D_8AF300C4) {
        case 0:
            D_8AF300B4 = D_8AF300A8;
            break;
        case 2:
            D_8AF300B4 = D_8AF300AC;
            break;
        case 1:
            D_8AF300B4 = D_8AF300B0;
            break;
        default:
            D_8AF300B4 = D_8AF300A8;
            break;
        }
        scale = 1.1f;
        D_8AF300B4->unk_40 = scale;
        D_8AF300B4->unk_44 = scale;
        break;
    case 1:
    case 5:
    case 8:
        D_8AF300B8 = D_8AF300A8;
        D_8AF300BC = D_8AF300AC;
        D_8AF300C0 = D_8AF300B0;
        scale = 1.1f;
        break;
    case 4:
    case 7:
    case 10:
        D_8AF300BC = D_8AF300A8;
        D_8AF300B8 = D_8AF300AC;
        D_8AF300C0 = D_8AF300B0;
        scale = 1.1f;
        break;
    case 2:
    case 3:
    case 6:
    case 9:
        D_8AF300BC = D_8AF300A8;
        D_8AF300C0 = D_8AF300AC;
        D_8AF300B8 = D_8AF300B0;
        scale = 1.1f;
        break;
    default:
        scale = 1.1f;
        break;
    }

    switch (D_8AF31000) {
    case 5:
    case 6:
    case 7:
        func_8AF11358((f32 *)((u8 *)D_8AF300B8 + 0x40), 0.6f, 0.1f);
        func_8AF11358((f32 *)((u8 *)D_8AF300BC + 0x40), 0.01f, 0.4f);
        func_8AF11358((f32 *)((u8 *)D_8AF300C0 + 0x40), 0.01f, 0.4f);
        func_8AF11358((f32 *)((u8 *)D_8AF300B8 + 0x44), 0.6f, 0.1f);
        func_8AF11358((f32 *)((u8 *)D_8AF300BC + 0x44), 0.01f, 0.4f);
        func_8AF11358((f32 *)((u8 *)D_8AF300C0 + 0x44), 0.01f, 0.4f);
        *(f32 *)((u8 *)D_8AF300B8 + 0x48) += (120.0f - *(f32 *)((u8 *)D_8AF300B8 + 0x48)) * 0.25f;
        *(f32 *)((u8 *)D_8AF300B8 + 0x4C) += (180.0f - *(f32 *)((u8 *)D_8AF300B8 + 0x4C)) * 0.25f;
        if (-0.2f < 120.0f - *(f32 *)((u8 *)D_8AF300B8 + 0x48)) {
            *(f32 *)((u8 *)D_8AF300B8 + 0x48) = 120.0f;
        }
        if (-0.2f < 180.0f - *(f32 *)((u8 *)D_8AF300B8 + 0x4C)) {
            *(f32 *)((u8 *)D_8AF300B8 + 0x4C) = 180.0f;
        }
        if ((s16)(s32)*(f32 *)((u8 *)D_8AF300B8 + 0x48) == 120 &&
            (s16)(s32)*(f32 *)((u8 *)D_8AF300B8 + 0x4C) == 180) {
            switch (D_8AF31000) {
            case 5:
                D_8AF31000 = 1;
                break;
            case 7:
                D_8AF31000 = 4;
                break;
            case 6:
                D_8AF31000 = 2;
                break;
            }
        }
        break;
    case 8:
    case 9:
    case 10:
        func_8AF11398((f32 *)((u8 *)D_8AF300B8 + 0x40), scale, 0.1f);
        func_8AF11398((f32 *)((u8 *)D_8AF300BC + 0x40), 1.0f, 0.4f);
        func_8AF11398((f32 *)((u8 *)D_8AF300C0 + 0x40), 1.0f, 0.4f);
        func_8AF11398((f32 *)((u8 *)D_8AF300B8 + 0x44), 1.1f, 0.1f);
        func_8AF11398((f32 *)((u8 *)D_8AF300BC + 0x44), 1.0f, 0.4f);
        func_8AF11398((f32 *)((u8 *)D_8AF300C0 + 0x44), 1.0f, 0.4f);
        *(f32 *)((u8 *)D_8AF300B8 + 0x48) += ((f32)D_8AF30118 - *(f32 *)((u8 *)D_8AF300B8 + 0x48)) * 0.25f;
        *(f32 *)((u8 *)D_8AF300B8 + 0x4C) += ((f32)D_8AF3011A - *(f32 *)((u8 *)D_8AF300B8 + 0x4C)) * 0.25f;
        if ((f32)D_8AF30118 - *(f32 *)((u8 *)D_8AF300B8 + 0x48) < 1.0f) {
            *(f32 *)((u8 *)D_8AF300B8 + 0x48) = (f32)D_8AF30118;
        }
        if ((f32)D_8AF3011A - *(f32 *)((u8 *)D_8AF300B8 + 0x4C) < 1.0f) {
            *(f32 *)((u8 *)D_8AF300B8 + 0x4C) = (f32)D_8AF3011A;
        }
        if (D_8AF30118 == (s16)(s32)*(f32 *)((u8 *)D_8AF300B8 + 0x48) &&
            D_8AF3011A == (s16)(s32)*(f32 *)((u8 *)D_8AF300B8 + 0x4C)) {
            D_8AF31000 = 0;
            func_8AF108BC();
        }
        break;
    }

    func_8AF10944();
    switch (*(u16 *)&D_8AF31000) {
    case 1:
        D_8AF30134->unk_02 |= 1;
        D_8AF3013C->unk_02 &= 0xFFFE;
        D_8AF30144->unk_02 &= 0xFFFE;
        D_8AF3014C->unk_02 &= 0xFFFE;
        break;
    case 4:
        D_8AF30134->unk_02 &= 0xFFFE;
        D_8AF3013C->unk_02 |= 1;
        D_8AF30144->unk_02 &= 0xFFFE;
        D_8AF3014C->unk_02 &= 0xFFFE;
        break;
    case 2:
        D_8AF30134->unk_02 &= 0xFFFE;
        D_8AF3013C->unk_02 &= 0xFFFE;
        D_8AF30144->unk_02 |= 1;
        D_8AF3014C->unk_02 &= 0xFFFE;
        break;
    case 3:
        D_8AF30134->unk_02 &= 0xFFFE;
        D_8AF3013C->unk_02 &= 0xFFFE;
        D_8AF30144->unk_02 |= 1;
        D_8AF3014C->unk_02 |= 1;
        break;
    case 0:
    default:
        D_8AF30134->unk_02 &= 0xFFFE;
        D_8AF3013C->unk_02 &= 0xFFFE;
        D_8AF30144->unk_02 &= 0xFFFE;
        D_8AF3014C->unk_02 &= 0xFFFE;
        break;
    }
    return ret;
}


void func_8AF12398(void) {
    Font_ResetDrawState();
    Font_EndDraw();
}
