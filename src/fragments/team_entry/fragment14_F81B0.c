#include "global.h"
#include "fragment14.h"
#include "3280.h"
#include "4CC20.h"
#include "C180.h"
#include "6670.h"


/* Keep the original named rodata ahead of this file's seven switch tables. */
#pragma GLOBAL_ASM("asm/us/nonmatchings/fragments/team_entry/fragment14_F81B0/D_81312180.s")


extern void func_81310894(void *, s32);
extern s32 func_8131109C(void *);
extern void func_8130F7B8(s32, s32);
extern void _bzero(void *, s32);

extern void GbPak_EnablePullShutdown(u8);
extern s32 GbSave_LoadMainSaveAndBoxSpecies(s32);
void func_81300020(s32 arg0) {
    main_pool_pop_state(0x50504354);
    main_pool_push_state(0x50504354);
    GbPak_EnablePullShutdown((u8)arg0);
    GbSave_LoadMainSaveAndBoxSpecies(arg0);
}

s32 func_81300064(s32 arg0) {
    if ((arg0 >= 0) && (arg0 < 4) && (func_8005D92C(arg0) == 7) && (func_800606F4(arg0) > 0)) {
        return 1;
    }
    return 0;
}

// Requests phase arg1; Fragment14_EnterSelectionState runs at the start of the next update.
void func_813000BC(void *arg0, s32 arg1) {
    typedef struct {
        u8 pad_0[US_JP(0x1A141, 0x1A051)];
        s8 flag;
        u8 pad_1[0x2A];
        s32 value;
    } State;
    State *state = (State *)arg0;
    state->flag = arg1;
    state->value = 1;
}

void func_813000DC(u8 *arg0) {}

// Whether fewer than two slots are human players.
s32 func_813000E4(void *arg0) {
    s32 var_v1;
    s8 temp_a0;
    s8 temp_a0_2;
    s8 temp_a0_3;
    s8 temp_a1;
    void *temp_v0;

    temp_v0 = (*(void **)((u8 *)(arg0) + (US_JP(0x1A148, 0x1A058))));
    var_v1 = 0;
    temp_a1 = (*(s8 *)((u8 *)(temp_v0) + (US_JP(0x900, 0x8A0))));
    if ((temp_a1 >= 0) && (temp_a1 < 4)) {
        var_v1 = 1;
    }
    temp_a0 = (*(s8 *)((u8 *)(temp_v0) + (US_JP(0x901, 0x8A1))));
    if ((temp_a0 >= 0) && (temp_a0 < 4)) {
        var_v1 += 1;
    }
    temp_a0_2 = (*(s8 *)((u8 *)(temp_v0) + (US_JP(0x902, 0x8A2))));
    if ((temp_a0_2 >= 0) && (temp_a0_2 < 4)) {
        var_v1 += 1;
    }
    temp_a0_3 = (*(s8 *)((u8 *)(temp_v0) + (US_JP(0x903, 0x8A3))));
    if ((temp_a0_3 >= 0) && (temp_a0_3 < 4)) {
        var_v1 += 1;
    }
    return var_v1 < 2;
}

extern s32 func_81700B8C(s32, char *);
extern s32 func_81700CDC(s32);
void Fragment14_UpdateTitleText(void *arg0, s32 arg1) {
    char *text;

    if (arg1 != 0) {
        text = Text_GetString(0xF, 0x5D);
    } else {
        if ((*(u16 *)(*(u8 **)(((u8 *)arg0 + 0x18000) + US_JP(0x2148, 0x2058)) + US_JP(0x950, 0x8F0)) & 0xFF00) == 0x200) {
            arg1 = *(s16 *)(*(u8 **)(*(u8 **)(((u8 *)arg0 + 0x18000) + US_JP(0x2148, 0x2058)) + US_JP(0x940, 0x8E0)) +
                           0x3E);
            if (arg1 >= 0) {
                text = Text_GetString(0xF, arg1);
            } else {
                text = (char *)(*(u8 **)(*(u8 **)(((u8 *)arg0 + 0x18000) + US_JP(0x2148, 0x2058)) + US_JP(0x940, 0x8E0)));
            }
        } else {
            text = Text_GetString(0xF, 0x2B);
        }
    }
    if (text != *(char **)(((u8 *)arg0 + 0x18000) + US_JP(0x2164, 0x2074))) {
        func_81700B8C(1, text);
        func_81700CDC(1);
        ((Fragment14SetupState *)arg0)->title = text;
    }
}

extern void Fragment14_ResetGrid(u8 *, s32, s32, s32, void *);
extern void func_81601A38(s32 *, s32);
extern void func_81601A78(s32 *, s32);
extern void func_81601B00(s32 *, s32, s32);
// The grid's controller mask: bit 0, plus the slot's controller.
void func_81300244(s32 arg0, s32 arg1, s32 arg2) {
    func_81601A38(&D_81312A40, 0);
    func_81601A78(&D_81312A40, 1);
    if ((arg1 < 4) && (arg1 >= 0)) {
        func_81601B00(&D_81312A40, arg1, 1);
    }
    Fragment14_ResetGrid((u8 *)(arg0 + 0xD18), 0x9B, 0xE1, arg2, &D_81312A40);
}

/* mkdraft:func_813002D0 begin */


// The current slot's controller, or 0 for a computer slot.
s32 func_813002D0(void *arg0) {
    Fragment14SetupState *state;
    s8 value;
    s32 result;

    state = (Fragment14SetupState *)arg0;
    value = *(s8 *)(state->data + state->slot + US_JP(0x900, 0x8A0));
    if ((value < 4) && (value >= 0)) {
        result = value;
    } else {
        result = 0;
    }
    return result;
}
/* mkdraft:func_813002D0 end */

// The next slot from arg1 in direction arg2 that takes part (unk_900 >= -1), or one past either end.
s32 func_81300314(void *arg0, s32 arg1, s32 arg2) { u8 *base = (u8 *)arg0 + 0x18000; do { arg1 += arg2; if (arg1 < 0 || arg1 >= 4) break; if (*(s8 *)(*(u8 **)(base + US_JP(0x2148, 0x2058)) + arg1 + US_JP(0x900, 0x8A0)) >= -1) break; } while (1); return arg1; }

extern void GbPak_DisablePullShutdown(s32);

void func_81300350(void) {
    s32 var_s0;

    var_s0 = 0;
    do {
        GbPak_DisablePullShutdown(var_s0 & 0xFF);
        var_s0 += 1;
    } while (var_s0 != 4);
}

extern void *func_81609530(s32);
extern void func_81307DC0(void *, s32, s32, s32, void *);
extern void GbSave_GetTrainerIdAndName(s32, void *);
extern void func_81302EE4(void *, void *, void *, s32, void *, void *);
extern s32 func_8130A460(void *, s32, s32, void *);
extern s32 func_81304178(u8 *, s32, s32, s32);
extern s32 func_8160A844(void *, void *, s32, s32);
extern void Fragment14_AdvanceSelectionSlot(void *, s32);
// Sets up the rental list and the party panel for the current slot. arg1: the controller; arg2: the Game Pak slot
// whose trainer name to show; arg3: start from an empty party (else the slot's saved one).
void Fragment14_ConfigureControllerSelection(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    char name[16];
    s32 id;
    s64 info[2];

    if (arg2 < 4 && arg2 >= 0) {
        func_81300020(arg2);
        ((Fragment14SetupState *)arg0)->status = func_81300064(arg2);
    }
    func_81300244((s32)arg0, arg2, arg1);
    func_81307DC0((u8 *)arg0 + 0xDA8, (s32)arg0, arg1, arg2,
                  *(void **)((u8 *)arg0 + US_JP(0x1A14C, 0x1A05C)));
    id = 0;
    name[0] = D_81312180;
    if (arg2 < 4 && arg2 >= 0) {
        GbSave_GetTrainerIdAndName(arg2, (s32 *)info);
        HAL_Strcpy((s8 *)name, (s8 *)info + 2);
        id = *(u16 *)info;
        if (func_81300064(arg2) != 0) {
            ((Fragment14SetupState *)arg0)->data[US_JP(0x955, 0x8F5)] |= 1 << ((Fragment14SetupState *)arg0)->slot;
        } else {
            ((Fragment14SetupState *)arg0)->data[US_JP(0x955, 0x8F5)] &= ~(1 << ((Fragment14SetupState *)arg0)->slot);
        }
    }
    if (arg3 != 0) {
        arg2 = 0;
    } else {
        arg2 = (s32)(((Fragment14SetupState *)arg0)->data +
                     ((Fragment14SetupState *)arg0)->slot * US_JP(0x240, 0x228));
    }
    func_81302EE4((u8 *)arg0 + US_JP(0x15370, 0x152B0), arg0, name, id, (void *)arg2, (u8 *)arg0 + US_JP(0x1A144, 0x1A054));
    func_8130A460((u8 *)arg0 + 0xDA8, arg4, arg6, func_81609530(3));
    if (arg3 != 0) {
        arg2 = func_81302290(arg0);
    } else {
        arg2 = -1;
    }
    func_81304178((u8 *)arg0 + US_JP(0x15370, 0x152B0), arg2, arg5, arg6);
}

/* mkdraft:func_81300570 begin */
extern void func_817000A4();
extern void func_81700974(s32, s32, s32, s32, s32, void *, void *, s32);
extern s32 func_81700C0C(s32 arg0);

// Draw the setup panel's name and description rows, then keep the description
// as the panel title. The 0x200/0x300 values in the 0xFF00-masked mode word at
// data+0x950 pick row `index` in D_81311D30/D_81311D3C, which hold one 3-byte
// entry per row.


void func_81300570(Fragment14SetupState *arg0) {
    s32 index = 0;
    u8 *name;
    u8 *text;

    func_817000A4(arg0);
    if ((*(u16 *)(arg0->data + US_JP(0x950, 0x8F0)) & 0xFF00) == 0x200) {
        name = Text_GetString(0xF, 0x30);
        if (*(s16 *)(*(u8 **)(arg0->data + US_JP(0x940, 0x8E0)) + 0x3E) >= 0) {
            text = Text_GetString(0xF, *(s16 *)(*(u8 **)(arg0->data + US_JP(0x940, 0x8E0)) + 0x3E));
        } else {
            text = *(u8 **)(arg0->data + US_JP(0x940, 0x8E0));
        }
        index = 1;
    } else {
        text = Text_GetString(0xF, 0x2B);
        if (*(s16 *)(*(u8 **)(arg0->data + US_JP(0x940, 0x8E0)) + 0x3E) >= 0) {
            name = Text_GetString(0xF, *(s16 *)(*(u8 **)(arg0->data + US_JP(0x940, 0x8E0)) + 0x3E));
        } else {
            name = *(u8 **)(arg0->data + US_JP(0x940, 0x8E0));
        }
        if ((*(u16 *)(arg0->data + US_JP(0x950, 0x8F0)) & 0xFF00) == 0x300) {
            index = 2;
        }
    }
    func_81700974(0, 0, 0x30, 0x10, name, D_81311D30 + index * 3, D_81311D3C + index * 3,
                  *(void **)(arg0->data + US_JP(0x94C, 0x8EC)));
    func_81700974(1, 0x280, 0x30, 8, text, D_81311D30 + index * 3,
                  D_81311D3C + index * 3, NULL);
    func_81700C0C(0);
    func_81700C0C(1);
    arg0->title = text;
}
/* mkdraft:func_81300570 end */

extern void func_813000BC(void *arg0, s32 arg1);
// Moves to the next taking-part slot in direction arg1 and picks its first phase.
void Fragment14_AdvanceSelectionSlot(void *arg0, s32 arg1) {
    s32 next;

    next = func_81300314(arg0, ((Fragment14SetupState *)arg0)->slot, arg1);
    if (next < 0) {
        func_813000BC(arg0, 8);
    } else if (next >= 4) {
        func_813000BC(arg0, 9);
    } else {
        ((Fragment14SetupState *)arg0)->slot = next;
        switch (*(u8 *)(((Fragment14SetupState *)arg0)->data + ((Fragment14SetupState *)arg0)->slot + US_JP(0x93C, 0x8DC))) {
        case 4:
            _bzero(((Fragment14SetupState *)arg0)->data + ((Fragment14SetupState *)arg0)->slot * US_JP(0x240, 0x228), US_JP(0x240, 0x228));
            func_813000BC(arg0, 5);
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 6:
            func_813000BC(arg0, 1);
            break;
        default:
            func_813000BC(arg0, 0);
            break;
        }
    }
}

extern u8 D_8009F860[];
extern void PokeIcon_InitResourceArchives(void);
extern s32 PokeIcon_AllocLoadContext(s32);
extern s32 ModelPreview_Create(s32, s32, s32);
extern s32 Icon_LoadForPokemon(u8 *, s32, u8 *);
extern s32 Save_EnsureBankLoaded(s32);
extern s32 Save_SelectTeamGroup(s32);
extern void Deck_CompactRegisteredTeams(void);
extern u8 func_8005D8CC(s32);
extern void *func_81609530(s32);
extern void func_8130E99C(u8 *, s32, s32, u8 *);
extern void func_81311CFC(void *);


void func_81300830(void *arg0, void *arg1, void *arg2, s32 arg3) {
    typedef struct {
        u8 pad00000[US_JP(0x1A138, 0x1A048)];
        s32 mode;
        s32 unk1A13C;
        s8 active;
        s8 requested;
        s8 slot;
        u8 pad1A143[1];
        u8 unk1A144;
        u8 unk1A145;
        u8 unk1A146;
        u8 pad1A147[1];
        u8 *data;
        u8 *unk1A14C;
        s32 unk1A150;
        u8 pad1A154[8];
        u8 pad1A15C[8];
        s32 unk1A164;
        s32 unk1A168;
        s32 pending;
    } State;
    s32 resource;
    void *model;
    s32 i;
    B220J4Bytes position;
    s8 value;

    _bzero(arg0, US_JP(0x1A170, 0x1A080));
    if (D_8009F860[0] >= 4) {
        D_8009F860[0] = 1;
    } else if (D_8009F860[0] <= 0) {
        D_8009F860[0] = 1;
    }
    PokeIcon_InitResourceArchives();
    resource = PokeIcon_AllocLoadContext(1);
    model = (void *)ModelPreview_Create(resource, 0x38, 0x38);
    Icon_LoadForPokemon((u8 *)arg0 + 0x98, 0x84, NULL);
    ((State *)arg0)->data = (u8 *)arg2;
    *(u8 *)(*(u8 **)(((u8 *)arg0 + 0x18000) + US_JP(0x2148, 0x2058)) + US_JP(0x955, 0x8F5)) = 0;
    Cont_SetRepeatDelays(8, 2);
    if (*(s8 *)(*(u8 **)(((u8 *)arg0 + 0x18000) + US_JP(0x2148, 0x2058)) + US_JP(0x944, 0x8E4)) >= 0) {
        Save_EnsureBankLoaded(0);
        Save_EnsureBankLoaded(1);
        Save_SelectTeamGroup(*(s8 *)(*(u8 **)(((u8 *)arg0 + 0x18000) + US_JP(0x2148, 0x2058)) + US_JP(0x944, 0x8E4)));
        Deck_CompactRegisteredTeams();
    }
    ((State *)arg0)->unk1A13C = 0;
    ((State *)arg0)->mode = 0;
    position = *(B220J4Bytes *)func_81609530(7);
    *(B220J4Bytes *)((u8 *)arg0 + US_JP(0x1A15C, 0x1A06C)) = position;
    *(B220J4Bytes *)((u8 *)arg0 + US_JP(0x1A154, 0x1A064)) = *(B220J4Bytes *)&position;
    ((State *)arg0)->active = -1;
    ((State *)arg0)->requested = -1;
    ((State *)arg0)->unk1A150 = arg3;
    ((State *)arg0)->unk1A144 = 0xFF;
    ((State *)arg0)->unk1A145 = 0xFF;
    ((State *)arg0)->unk1A146 = 0xFF;
    ((State *)arg0)->unk1A14C = (u8 *)arg1;
    ((State *)arg0)->pending = 0;
    func_8130E99C(arg0,
                  ((((u32)*(u32 *)(*(u8 **)(*(u8 **)(((u8 *)arg0 + 0x18000) + US_JP(0x2148, 0x2058)) + US_JP(0x940, 0x8E0)) + 0x40) << 5) >> 0x1F) != 0)
                      ? (s32)((u8 *)arg0 + 0xD18)
                      : 0,
                  resource, (u8 *)model);
    i = 3;
    do {
        value = *(s8 *)(*(u8 **)(((u8 *)arg0 + 0x18000) + US_JP(0x2148, 0x2058)) + i + US_JP(0x93C, 0x8DC));
        if ((value >= 0) && (value < 4) && (func_8005D8CC(value) != 0)) {
            *(s8 *)(*(u8 **)(((u8 *)arg0 + 0x18000) + US_JP(0x2148, 0x2058)) + i + US_JP(0x93C, 0x8DC)) = -1;
        }
        if (*(s8 *)(*(u8 **)(((u8 *)arg0 + 0x18000) + US_JP(0x2148, 0x2058)) + i + US_JP(0x93C, 0x8DC)) < 0) {
            _bzero(*(u8 **)(((u8 *)arg0 + 0x18000) + US_JP(0x2148, 0x2058)) + i * US_JP(0x240, 0x228), US_JP(0x240, 0x228));
        }
        if (*(s8 *)(*(u8 **)(((u8 *)arg0 + 0x18000) + US_JP(0x2148, 0x2058)) + i + US_JP(0x900, 0x8A0)) >= -1) {
            ((State *)arg0)->slot = i;
        }
        i--;
    } while (i >= 0);
    ((State *)arg0)->slot = -1;
    Fragment14_AdvanceSelectionSlot(arg0, 1);
    func_81311CFC((u8 *)arg0 + 0x74);
    func_81300570(arg0);
    main_pool_push_state(0x50504354);
}

void func_81300B48(u8 *arg0) {}

s32 Fragment14_GetSelectionExitStatus(void *arg0) {
    switch (((Fragment14SetupState *)arg0)->active) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 5:
        return 0;
    case 8:
        return -1;
    case 9:
        return 1;
    }
    return 0;
}

extern void func_8130A570(s32, s32);
extern void func_81304208(s32);
extern void func_81311C18(s32);
void func_81300BA0(s32 arg0) { func_8130A570(arg0 + 0xDA8, 0); func_81304208(arg0 + US_JP(0x15370, 0x152B0)); func_81311C18(arg0 + 0x74); }

// Saves the party panel's six Pokemon (and its trainer name and id) into slot arg2 of the setup record.
void func_81300BE8(void *arg0, void *arg1, s32 arg2) {
    typedef struct {
        u8 species;
        u8 unk_01;
        u8 unk_02[2];
        s32 unk_04[US_JP(0x15, 0x14)];
    } MonData;
    typedef struct {
        s32 v;
    } WordStruct;
    typedef struct {
        MonData pokemon;
        WordStruct unk_58;
        u8 unk_5C[4];
    } Fragment14TransferRecord;
    typedef struct {
        u8 unk_00[0x20];
        MonData pokemon;
        WordStruct unk_78;
        u8 unk_7C[US_JP(0xCE8 - 0x7C, 0xCE0 - 0x78)];
    } Fragment14SourceRecord;
    typedef struct {
        u8 unk_00[0x40];
        struct {
            u32 pad0 : 5;
            u32 unk_26 : 1;
            u32 pad1 : 26;
        } bits;
    } Fragment14TransferFlags;
    s32 i;
    u8 *data;
    if (arg2 >= 0 && arg2 < 4) {
        for (i = 0; i < 6; i++) {
            ((Fragment14TransferRecord (*)[6])*(u8 **)((u8 *)arg0 + 0x18000 + US_JP(0x2148, 0x2058)))[arg2][i].pokemon =
                ((Fragment14SourceRecord *)arg1)[i].pokemon;
            ((Fragment14TransferRecord (*)[6])*(u8 **)((u8 *)arg0 + 0x18000 + US_JP(0x2148, 0x2058)))[arg2][i].unk_58 =
                ((Fragment14SourceRecord *)arg1)[i].unk_78;
        }
        if (!((Fragment14TransferFlags *)*(u8 **)(*(u8 **)((u8 *)arg0 + 0x18000 + US_JP(0x2148, 0x2058)) + US_JP(0x940, 0x8E0)))->bits.unk_26) {
            for (i = 0; i < 6; i++) {
                ((u8 *)&((Fragment14TransferRecord (*)[6])*(u8 **)((u8 *)arg0 + 0x18000 + US_JP(0x2148, 0x2058)))[arg2][i])[1] = 0;
            }
        }
        if (*(s8 *)((u8 *)arg1 + 17) != 0) {
            HAL_Strcpy((s8 *)(*(u8 **)((u8 *)arg0 + 0x18000 + US_JP(0x2148, 0x2058)) + arg2 * 12 + US_JP(0x904, 0x8A4)), (s8 *)arg1 + 17);
            *(u16 *)(*(u8 **)((u8 *)arg0 + 0x18000 + US_JP(0x2148, 0x2058)) + arg2 * 2 + US_JP(0x934, 0x8D4)) = *(u16 *)((u8 *)arg1 + US_JP(0x4D90, 0x4D60));
        } else {
            data = *(u8 **)((u8 *)arg0 + 0x18000 + US_JP(0x2148, 0x2058));
            if (((s8 *)data)[arg2 + US_JP(0x900, 0x8A0)] >= 0 && ((s8 *)data)[arg2 + US_JP(0x900, 0x8A0)] < 4) {
                HAL_Strcpy((s8 *)(*(u8 **)((u8 *)arg0 + 0x18000 + US_JP(0x2148, 0x2058)) + arg2 * 12 + US_JP(0x904, 0x8A4)), Text_GetString(15, ((s8 *)data)[arg2 + US_JP(0x900, 0x8A0)] + 98));
            }
            *(u16 *)(*(u8 **)((u8 *)arg0 + 0x18000 + US_JP(0x2148, 0x2058)) + arg2 * 2 + US_JP(0x934, 0x8D4)) = 0;
        }
    }
}
/* mkdraft:func_81300E34 begin */
extern void Fragment14_UpdateTitleText(void *, s32);
extern void func_8130FC80(void *, s32, s32, void *, s32);
extern void func_8130FD10(void *, s32, s32, s32, s32, s32, void *, void *, s32, s32);
extern void *func_81609530(s32);

// Resets the mode-14 setup state and hands both halves of the selection UI to the
// renderer pair: func_8130FC80 for the 0xF64C panel and func_8130FD10 for the
// selection grid. `idle` is true while mode is still 0, `control` is the caller's
// 0x1A15C control block except in slot 0 where func_81609530 supplies it, and
// `count` is func_81302290's entry count for the grid, passed as FD10's last
// argument (func_813010B0 does the same with `count`).


void func_81300E34(void *arg0) {
    s32 count;
    void *control;
    s32 idle;
    s32 result;

    func_81300350();
    ((Fragment14SetupState *)arg0)->status = 0;
    Fragment14_UpdateTitleText(arg0, 0);
    func_8130FC80((u8 *)arg0 + US_JP(0xF64C, 0xF5BC), *(s8 *)(((Fragment14SetupState *)arg0)->data + US_JP(0x944, 0x8E4)) >= 0,
                  *(s16 *)(*(u8 **)(((Fragment14SetupState *)arg0)->data + US_JP(0x940, 0x8E0)) + 0x34) != 14,
                  (u8 *)arg0 + US_JP(0x1A144, 0x1A054), *(s32 *)((u8 *)arg0 + US_JP(0x1A150, 0x1A060)));
    result = func_813002D0(arg0);
    idle = ((Fragment14SetupState *)arg0)->mode == 0;
    if (((Fragment14SetupState *)arg0)->slot == 0) {
        control = func_81609530(5);
    } else {
        control = (u8 *)arg0 + US_JP(0x1A15C, 0x1A06C);
    }
    count = func_81302290(arg0);
    func_8130FD10((u8 *)arg0 + US_JP(0xF64C, 0xF5BC), result,
                  *(s8 *)(((Fragment14SetupState *)arg0)->data + ((Fragment14SetupState *)arg0)->slot + US_JP(0x93C, 0x8DC)),
                  *(s8 *)(((Fragment14SetupState *)arg0)->data + ((Fragment14SetupState *)arg0)->slot + US_JP(0x900, 0x8A0)),
                  ((Fragment14SetupState *)arg0)->slot, idle, (u8 *)arg0 + US_JP(0x1A15C, 0x1A06C), control, 0, count);
    ((Fragment14SetupState *)arg0)->mode = 1;
}
/* mkdraft:func_81300E34 end */

extern void Fragment14_ConfigureControllerSelection(void *, s32, s32, s32, s32, s32, s32);
// Phase 1: the rental list.
void Fragment14_InitSelectionAdvance(void *arg0) {
    s32 selected;
    s32 exhausted;

    selected = *(s8 *)(((Fragment14SetupState *)arg0)->data +
                      ((Fragment14SetupState *)arg0)->slot + US_JP(0x93C, 0x8DC));
    exhausted = func_81300314(arg0, ((Fragment14SetupState *)arg0)->slot, 1) >= 4;
    Fragment14_UpdateTitleText(arg0, 0);
    func_81300350();
    ((Fragment14SetupState *)arg0)->status = 0;
    Fragment14_ConfigureControllerSelection(arg0, func_813002D0(arg0), selected, 0, 0, exhausted, exhausted);
    ((Fragment14SetupState *)arg0)->mode = 1;
}

extern void func_81304C3C(u8 *, s32, s32);
extern void func_8130B220(void *, void *, s32, s32);
extern void func_8130B320(void *, void *, s32, s32);
// Phase 2: the confirm panel.
void Fragment14_InitSelectionPreview(void *arg0) {
    Fragment14_UpdateTitleText(arg0, 1);
    func_81300350();
    ((Fragment14SetupState *)arg0)->status = 0;
    func_81304C3C(((u8 *)arg0 + US_JP(0xF630, 0xF5A0)), (s32)arg0, func_813002D0(arg0));
    func_81304C58(((u8 *)arg0 + US_JP(0xF630, 0xF5A0)), ((u8 *)arg0 + US_JP(0x1A15C, 0x1A06C)));
    ((Fragment14SetupState *)arg0)->mode = 0;
}

extern void func_8130FC80(void *, s32, s32, void *, s32);
extern void func_8130FD10(void *, s32, s32, s32, s32, s32, void *, void *, s32, s32);
// Phase 3: the controller dialog.
void func_813010B0(Fragment14SetupState *arg0) {
    s32 count;
    s32 idle;
    s32 result;

    Fragment14_UpdateTitleText(arg0, 1);
    func_81300350();
    arg0->status = 0;
    func_8130FC80((u8 *)arg0 + US_JP(0xF64C, 0xF5BC), 0,
                  *(s16 *)(*(u8 **)(arg0->data + US_JP(0x940, 0x8E0)) + 0x34) != 14,
                  (u8 *)arg0 + US_JP(0x1A144, 0x1A054), *(s32 *)((u8 *)arg0 + US_JP(0x1A150, 0x1A060)));
    result = func_813002D0(arg0);
    idle = arg0->mode == 0;
    count = func_81302290(arg0);
    func_8130FD10((u8 *)arg0 + US_JP(0xF64C, 0xF5BC), result,
                  *(s8 *)(arg0->data + arg0->slot + US_JP(0x93C, 0x8DC)), *(s8 *)(arg0->data + arg0->slot + US_JP(0x900, 0x8A0)),
                  arg0->slot, idle, (u8 *)arg0 + US_JP(0x1A15C, 0x1A06C), (u8 *)arg0 + US_JP(0x1A15C, 0x1A06C), 1, count);
    arg0->mode = 1;
}

// Phase 4: the rental list for the controller picked in phase 3.
void Fragment14_InitSelectedController(void *arg0) {
    Fragment14SetupState *state = arg0;
    s32 selected = state->selected;

    Fragment14_UpdateTitleText(arg0, 1);
    func_81300350();
    state->status = 0;
    if (selected >= 0 && selected < 4) {
        GbPak_EnablePullShutdown(selected);
    }
    Fragment14_ConfigureControllerSelection(arg0, func_813002D0(arg0), selected, 1, 0, 1, 0);
    state->mode = 1;
}

// The remembered box, when one player picks for everyone.
s8 func_8130125C(void *arg0, s32 arg1) {
    s32 sp1C;
    s8 temp_v1;
    sp1C = func_81302290(arg0);
    if (func_813000E4(arg0) != 0) {
        temp_v1 = *(s8 *)((u8 *)(*(void **)((u8 *)arg0 + US_JP(0x1A148, 0x1A058))) + US_JP(0x954, 0x8F4));
        if ((temp_v1 >= 0) && (temp_v1 < sp1C)) {
            return temp_v1;
        }
    }
    return -1;
}

// Phase 5: the box view (pick a team).
void Fragment14_InitSelectionPanelMode0(void *arg0) {
    s32 selected = 0;

    Fragment14_UpdateTitleText(arg0, 0);
    func_81300350();
    ((Fragment14SetupState *)arg0)->status = 0;
    if (((Fragment14SetupState *)arg0)->slot == 0 &&
        *(s8 *)(((Fragment14SetupState *)arg0)->data + ((Fragment14SetupState *)arg0)->slot + US_JP(0x93C, 0x8DC)) == 4) {
        selected = func_8130125C(arg0, (s32)(((Fragment14SetupState *)arg0)->data +
                                          ((Fragment14SetupState *)arg0)->slot * US_JP(0x240, 0x228)));
        if (selected < 0) {
            selected = 0;
        }
    }
    func_8130B220(((u8 *)arg0 + 0xD18), arg0, func_813002D0(arg0), selected);
    func_8130B320(((u8 *)arg0 + 0xD18), (u8 *)arg0 + US_JP(0x1A154, 0x1A064), 0,
                 func_81300314(arg0, ((Fragment14SetupState *)arg0)->slot, 1) >= 4);
    ((Fragment14SetupState *)arg0)->mode = 0;
}

// Phase 6: the box view (store a team).
void Fragment14_InitSelectionPanelMode2(void *arg0) {
    func_81300350();
    ((Fragment14SetupState *)arg0)->status = 0;
    Fragment14_UpdateTitleText(arg0, 1);
    func_8130B220(((u8 *)arg0 + 0xD18), arg0, func_813002D0(arg0), 0);
    func_8130B320(((u8 *)arg0 + 0xD18), ((u8 *)arg0 + US_JP(0x1A154, 0x1A064)), 2, 0);
    ((Fragment14SetupState *)arg0)->mode = 0;
}

// Phase 7: the box view (delete a team).
void Fragment14_InitSelectionPanelMode1(void *arg0) {
    Fragment14_UpdateTitleText(arg0, 1);
    func_81300350();
    ((Fragment14SetupState *)arg0)->status = 0;
    func_8130B220(((u8 *)arg0 + 0xD18), arg0, func_813002D0(arg0), 0);
    func_8130B320(((u8 *)arg0 + 0xD18), ((u8 *)arg0 + US_JP(0x1A154, 0x1A064)), 1, 0);
    ((Fragment14SetupState *)arg0)->mode = 0;
}

void func_813014D0(void *arg0) {
    s32 temp_a0;
    temp_a0 = (s32)arg0;
    Fragment14_UpdateTitleText(arg0, 0);
    func_81300350();
    *(s32 *)((u8 *)temp_a0 + US_JP(0x1A168, 0x1A078)) = 0;
}

void func_8130150C(void *arg0) {
    s32 temp_a0;
    temp_a0 = (s32)arg0;
    Fragment14_UpdateTitleText(arg0, 0);
    func_81300350();
    *(s32 *)((u8 *)temp_a0 + US_JP(0x1A168, 0x1A078)) = 0;
}

extern void func_813000BC(void *arg0, s32 arg1);
extern void Fragment14_AdvanceSelectionSlot(void *arg0, s32 arg1);
extern void func_8130F7B8(s32, s32);
extern void func_81310894(void *, s32);
extern s32 func_8131109C(void *);
void Fragment14_UpdateSlotDialog(void *arg0, s32 arg1) {
    s32 result;

    func_81310894(((u8 *)arg0 + US_JP(0xF64C, 0xF5BC)), arg1);
    result = func_8131109C(((u8 *)arg0 + US_JP(0xF64C, 0xF5BC)));
    func_8130F7B8((s32)((u8 *)arg0 + US_JP(0xF64C, 0xF5BC)), (s32)((u8 *)arg0 + US_JP(0x1A154, 0x1A064)));
    switch (result) {
    case 4:
        func_813000BC(arg0, 5);
        break;
    case 5:
        func_813000BC(arg0, 2);
        break;
    case -1:
        *(s8 *)(*(u8 **)(((u8 *)arg0 + 0x18000) + US_JP(0x2148, 0x2058)) +
                *(s8 *)(((u8 *)arg0 + 0x18000) + US_JP(0x2142, 0x2052)) + US_JP(0x93C, 0x8DC)) = -1;
        Fragment14_AdvanceSelectionSlot(arg0, -1);
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 6:
        *(s8 *)(*(u8 **)(((u8 *)arg0 + 0x18000) + US_JP(0x2148, 0x2058)) +
                *(s8 *)(((u8 *)arg0 + 0x18000) + US_JP(0x2142, 0x2052)) + US_JP(0x93C, 0x8DC)) = result;
        func_813000BC(arg0, 1);
        break;
    case -2:
    default:
        break;
    }
}

extern void func_81300BE8(void *, void *, s32);
extern void func_8130F2C4(void *, s32);
extern s32 func_81304AD0(void *);
extern void func_81306F74(void *, void *);
extern void func_813069BC(void *, s32);
extern void func_81303EF4(void *, s32);
extern void func_8130A044(void *, s32);
extern void func_81311AAC(void *, s32);
void func_81301648(Fragment14SetupState *arg0, s32 arg1) {
    s32 result;

    func_8130A044((u8 *)arg0 + 0xDA8, arg1);
    func_81303EF4((u8 *)arg0 + US_JP(0x15370, 0x152B0), arg1);
    func_813000DC((u8 *)arg0 + US_JP(0x15370, 0x152B0));
    func_8130F2C4(arg0, arg1);
    func_813069BC((u8 *)arg0 + 0xD18, arg1);
    func_81311AAC((u8 *)arg0 + 0x74, arg1);
    func_81306F74((u8 *)arg0 + 0xDA8, (u8 *)arg0 + US_JP(0x1A154, 0x1A064));
    result = func_81304AD0((u8 *)arg0 + US_JP(0x15370, 0x152B0));
    if (result == 0) {
        return;
    }
    if (result > 0) {
        func_81300BE8(arg0, (u8 *)arg0 + US_JP(0x15370, 0x152B0), arg0->slot);
        Fragment14_AdvanceSelectionSlot(arg0, 1);
    } else if (result < 0) {
        _bzero(arg0->data + arg0->slot * US_JP(0x240, 0x228), US_JP(0x240, 0x228));
        *(s8 *)(arg0->data + arg0->slot + US_JP(0x93C, 0x8DC)) = -1;
        func_813000BC(arg0, 0);
    }
}

extern void func_813000BC(void *arg0, s32 arg1);
extern void func_81311AAC(void *, s32);
void Fragment14_UpdateSelectionPreview(void *arg0, s32 arg1) {
    s32 result;

    Fragment14_UpdatePanelState((u8 *)arg0 + US_JP(0xF630, 0xF5A0), (void *)arg1);
    result = Fragment14_GetPanelResult(((u8 *)arg0 + US_JP(0xF630, 0xF5A0)));
    if (result < 0) {
        func_813000BC(arg0, 0);
    } else if (result > 0) {
        switch (result) {
            case 1:
                func_813000BC(arg0, 3);
                break;
            case 2:
                func_813000BC(arg0, 6);
                break;
            case 3:
                func_813000BC(arg0, 7);
                break;
        }
    }
    Fragment14_InterpolatePanelRectangle(((u8 *)arg0 + US_JP(0xF630, 0xF5A0)), (u8 *)arg0 + US_JP(0x1A154, 0x1A064));
    func_81311AAC((u8 *)arg0 + 0x74, arg1);
}

void Fragment14_UpdateSelectionPage(void *arg0, s32 arg1) {
    u8 *panel;

    panel = (u8 *)arg0 + 0xDA8;
    func_8130A044(panel, arg1);
    func_81303EF4(((u8 *)arg0 + US_JP(0x15370, 0x152B0)), arg1);
    func_8130F2C4(arg0, arg1);
    Fragment14_UpdateGridState((u8 *)arg0 + 0xD18, (void *)arg1);
    func_81311AAC((u8 *)arg0 + 0x74, arg1);
    func_81306F74(panel, (u8 *)arg0 + US_JP(0x1A154, 0x1A064));
    arg1 = func_81304AD0(((u8 *)arg0 + US_JP(0x15370, 0x152B0)));
    if (arg1 != 0) {
        if (arg1 > 0) {
            func_813000BC(arg0, 2);
        } else if (arg1 < 0) {
            func_813000BC(arg0, 3);
        }
    }
}

void Fragment14_UpdateControllerDialog(void *arg0, s32 arg1) {
    s32 result;

    func_81310894(((u8 *)arg0 + US_JP(0xF64C, 0xF5BC)), arg1);
    result = func_8131109C(((u8 *)arg0 + US_JP(0xF64C, 0xF5BC)));
    func_8130F7B8((s32)((u8 *)arg0 + US_JP(0xF64C, 0xF5BC)), (s32)((u8 *)arg0 + US_JP(0x1A154, 0x1A064)));
    switch (result) {
    case -1:
        func_813000BC(arg0, 2);
        break;
    case 0:
    case 1:
    case 2:
    case 3:
        ((Fragment14SetupState *)arg0)->selected = result;
        func_813000BC(arg0, 4);
        break;
    case 6:
        ((Fragment14SetupState *)arg0)->selected = -1;
        func_813000BC(arg0, 4);
        break;
    case -2:
    default:
        break;
    }
}

extern void func_8130B3B8(void *, void *);
extern void func_8130C334(void *);
// Phase 5: a team was picked from a box (or the view was cancelled).
void Fragment14_UpdateSelectionCommit(void *arg0, s32 arg1) {
    s32 result;
    u8 *panel;

    panel = (u8 *)arg0 + 0xD18;
    func_8130C334(panel);
    func_81311AAC((u8 *)arg0 + 0x74, arg1);
    func_8130F2C4(arg0, arg1);
    func_8130B3B8(panel, (u8 *)arg0 + US_JP(0x1A154, 0x1A064));
    result = func_8130CDD4(panel);
    if (result < 0) {
        if (func_813000E4(arg0) != 0 && ((Fragment14SetupState *)arg0)->slot == 0) {
            ((Fragment14SetupState *)arg0)->data[US_JP(0x954, 0x8F4)] = 0;
        }
        func_813000BC(arg0, 0);
    } else if (result > 0) {
        if (func_813000E4(arg0) != 0 && ((Fragment14SetupState *)arg0)->slot == 0) {
            ((Fragment14SetupState *)arg0)->data[US_JP(0x954, 0x8F4)] = result - 1;
        }
        if (func_8160A844(((Fragment14SetupState *)arg0)->data + ((Fragment14SetupState *)arg0)->slot * US_JP(0x240, 0x228),
                         ((Fragment14SetupState *)arg0)->data + ((Fragment14SetupState *)arg0)->slot * 12 + US_JP(0x904, 0x8A4),
                         *(s8 *)(((Fragment14SetupState *)arg0)->data + US_JP(0x944, 0x8E4)), result - 1) != 0) {
            ((Fragment14SetupState *)arg0)->data[US_JP(0x955, 0x8F5)] |= 1 << ((Fragment14SetupState *)arg0)->slot;
        } else {
            ((Fragment14SetupState *)arg0)->data[US_JP(0x955, 0x8F5)] &= ~(1 << ((Fragment14SetupState *)arg0)->slot);
        }
        if (*(s8 *)(((Fragment14SetupState *)arg0)->data + ((Fragment14SetupState *)arg0)->slot * 12 + US_JP(0x904, 0x8A4)) == 0) {
            HAL_Strcpy((s8 *)((Fragment14SetupState *)arg0)->data + ((Fragment14SetupState *)arg0)->slot * 12 + US_JP(0x904, 0x8A4),
                       Text_GetString(0xF, *(s8 *)(((Fragment14SetupState *)arg0)->data + ((Fragment14SetupState *)arg0)->slot + US_JP(0x900, 0x8A0)) + 0x62));
        }
        ((Fragment14SetupState *)arg0)->data[((Fragment14SetupState *)arg0)->slot + US_JP(0x93C, 0x8DC)] = 4;
        Fragment14_AdvanceSelectionSlot(arg0, 1);
        ((Fragment14SetupState *)arg0)->mode = 1;
    }
}

void func_8130C334(void *);
void func_81311AAC(void *, s32);
void func_8130F2C4(void *, s32);
void func_8130B3B8(void *, void *);
void func_813000BC(void *, s32);
// Phases 6 and 7.
void func_81301BDC(s32 arg0, s32 arg1) {
    s32 sub = arg0 + 0xD18;
    func_8130C334((void *)sub);
    func_81311AAC((void *)(arg0 + 0x74), arg1);
    func_8130F2C4((void *)arg0, arg1);
    func_8130B3B8((void *)sub, (void *)(arg0 + US_JP(0x1A154, 0x1A064)));
    if (func_8130CDD4((void *)sub)) {
        func_813000BC((void *)arg0, 2);
    }
}

void func_81301C54(s32 arg0, s32 arg1) {
    s32 sub = arg0 + 0xD18;
    func_8130C334((void *)sub);
    func_81311AAC((void *)(arg0 + 0x74), arg1);
    func_8130F2C4((void *)arg0, arg1);
    func_8130B3B8((void *)sub, (void *)(arg0 + US_JP(0x1A154, 0x1A064)));
    if (func_8130CDD4((void *)sub)) {
        func_813000BC((void *)arg0, 2);
    }
}

void func_81301CCC(u8 *arg0, s32 arg1) {}

void func_81301CD8(u8 *arg0, s32 arg1) {}

extern void func_81311030(s32);
extern void func_8130F7B8(s32, s32);
void func_81301CE4(s32 arg0) {
    s32 temp_a0 = arg0 + US_JP(0xF64C, 0xF5BC);
    func_81311030(temp_a0);
    func_8130F7B8(temp_a0, arg0 + US_JP(0x1A154, 0x1A064));
}

extern void func_8130881C(s32);
extern void func_8130302C(s32, s32);
extern void func_8130DEB8(s32, s32);
extern void func_813060C8(s32, s32);
extern void func_81311650(s32, s32);
void func_81301D28(s32 arg0, s32 arg1)
{
  func_8130881C(arg0 + 0xDA8);
  func_8130302C(arg0 + US_JP(0x15370, 0x152B0), arg1);
  func_8130DEB8(arg0, arg1);
  func_813060C8(arg0 + 0xD18, arg1);
  func_81311650(arg0 + 0x74, arg1);
  if (!arg1)
  {
  }
}

void func_81301D94(s32 arg0) {
    s32 temp_a0 = arg0 + US_JP(0xF64C, 0xF5BC);
    func_81311030(temp_a0);
    func_8130F7B8(temp_a0, arg0 + US_JP(0x1A154, 0x1A064));
}


void func_81301DD8(s32 arg0, s32 arg1) {
    Fragment14_DrawSelectionPanel((u8 *)arg0 + US_JP(0xF630, 0xF5A0), (void *)arg1);
    func_81311650(arg0 + 0x74, arg1);
}

void func_81301E14(s32 arg0, s32 arg1)
{
  func_8130881C(arg0 + 0xDA8);
  func_8130302C(arg0 + US_JP(0x15370, 0x152B0), arg1);
  if (arg1)
  {
  }
  func_8130DEB8(arg0, arg1);
  func_813060C8(arg0 + 0xD18, arg1);
  func_81311650(arg0 + 0x74, arg1);
 dummy_label_321312: ;
}

extern void func_8130CB5C(s32);
void func_81301E80(s32 arg0, s32 arg1) {
    func_8130CB5C(arg0 + 0xD18);
    func_81311650(arg0 + 0x74, arg1);
    func_8130DEB8(arg0, arg1);
}

void func_81301EC4(s32 arg0, s32 arg1) {
    func_8130CB5C(arg0 + 0xD18);
    func_81311650(arg0 + 0x74, arg1);
    func_8130DEB8(arg0, arg1);
}

void func_81301F08(s32 arg0, s32 arg1) {
    func_8130CB5C(arg0 + 0xD18);
    func_81311650(arg0 + 0x74, arg1);
    func_8130DEB8(arg0, arg1);
}

void func_81301F4C(u8 *arg0, s32 arg1) {}

void func_81301F58(u8 *arg0, s32 arg1) {}

void Fragment14_EnterSelectionState(void *arg0, s32 arg1) {
    ((Fragment14SetupState *)arg0)->pending = 0;
    ((Fragment14SetupState *)arg0)->requested = arg1;
    ((Fragment14SetupState *)arg0)->active = arg1;
    *(B220J4Bytes *)((u8 *)arg0 + US_JP(0x1A15C, 0x1A06C)) = *(B220J4Bytes *)((u8 *)arg0 + US_JP(0x1A154, 0x1A064));
    switch (((Fragment14SetupState *)arg0)->active) {
    case 0: func_81300E34(arg0); break;
    case 1: Fragment14_InitSelectionAdvance(arg0); break;
    case 2: Fragment14_InitSelectionPreview(arg0); break;
    case 3: func_813010B0(arg0); break;
    case 4: Fragment14_InitSelectedController(arg0); break;
    case 5: Fragment14_InitSelectionPanelMode0(arg0); break;
    case 6: Fragment14_InitSelectionPanelMode2(arg0); break;
    case 7: Fragment14_InitSelectionPanelMode1(arg0); break;
    case 8: func_813014D0(arg0); break;
    case 9: func_8130150C(arg0); break;
    default: break;
    }
}

extern void func_81301648(Fragment14SetupState *, s32);
extern void func_81609CB8(void);
/* Renamed callees invoked through their func_ address symbols so the jal
 * relocations keep the retail spelling (Fragment14_UpdateSlotDialog is
 * Fragment14_UpdateSlotDialog, etc.). */
extern void Fragment14_EnterSelectionState(void *, s32);
extern void Fragment14_UpdateSlotDialog(void *, s32);
extern void Fragment14_UpdateSelectionPreview(void *, s32);
extern void Fragment14_UpdateSelectionPage(void *, s32);
extern void Fragment14_UpdateControllerDialog(void *, s32);
extern void Fragment14_UpdateSelectionCommit(void *, s32);

void func_8130209C(void *arg0, s32 arg1) {
    if (*(s32 *)(((u8 *)arg0 + 0x18000) + US_JP(0x216C, 0x207C)) != 0) {
        Fragment14_EnterSelectionState(arg0, *(s8 *)(((u8 *)arg0 + 0x18000) + US_JP(0x2141, 0x2051)));
    }
    switch (*(u8 *)(((u8 *)arg0 + 0x18000) + US_JP(0x2140, 0x2050))) {
    case 0:
        Fragment14_UpdateSlotDialog(arg0, arg1);
        break;
    case 1:
        func_81301648(arg0, arg1);
        break;
    case 2:
        Fragment14_UpdateSelectionPreview(arg0, arg1);
        break;
    case 3:
        Fragment14_UpdateControllerDialog(arg0, arg1);
        break;
    case 4:
        Fragment14_UpdateSelectionPage(arg0, arg1);
        break;
    case 5:
        Fragment14_UpdateSelectionCommit(arg0, arg1);
        break;
    case 6:
        func_81301BDC((s32)arg0, arg1);
        break;
    case 7:
        func_81301C54((s32)arg0, arg1);
        break;
    case 8:
        func_81301CCC((u8 *)arg0, arg1);
        break;
    case 9:
        func_81301CD8((u8 *)arg0, arg1);
        break;
    }
    func_81609CB8();
}
void Fragment14_DrawSelectionState(void *arg0, s32 arg1) {
    switch (((Fragment14SetupState *)arg0)->active) {
    case 0: func_81301CE4((s32)arg0); break;
    case 1: func_81301D28((s32)arg0, arg1); break;
    case 2: func_81301DD8((s32)arg0, arg1); break;
    case 3: func_81301D94((s32)arg0); break;
    case 4: func_81301E14((s32)arg0, arg1); break;
    case 5: func_81301E80((s32)arg0, arg1); break;
    case 6: func_81301EC4((s32)arg0, arg1); break;
    case 7: func_81301F08((s32)arg0, arg1); break;
    case 8: func_81301F4C((u8 *)arg0, arg1); break;
    case 9: func_81301F58((u8 *)arg0, arg1); break;
    default: break;
    }
}

extern s32 Save_SelectTeamGroup(s32);
extern s32 Deck_FindFirstFreeTeamSlot(void);
// The number of teams in the selected box (0 when none is selected).
s32 func_81302290(void *arg0) {
    s8 value = *(s8 *)((u8 *)(*(void **)((u8 *)arg0 + US_JP(0x1A148, 0x1A058))) + US_JP(0x944, 0x8E4));
    if (value < 0) {
        return 0;
    }
    Save_SelectTeamGroup(value);
    return Deck_FindFirstFreeTeamSlot();
}

s32 func_813022D8(void *arg0) {
    s8 value = *(s8 *)((u8 *)(*(void **)((u8 *)arg0 + US_JP(0x1A148, 0x1A058))) + US_JP(0x944, 0x8E4));
    return value >= 0;
}

extern void func_8160A270(void *);
extern void func_8160A384(void *, s32, s32, s32);
extern void Save_FlushDirtyBanks(void);
// Stores the party panel arg1 as a new team in the selected box, if it has room.
s32 func_813022F4(void *arg0, void *arg1) {
    typedef struct {
        u8 pad_0[US_JP(0x1A13C, 0x1A04C)];
        s32 status;
    } State;
    s32 sp1C;
    s8 value;
    if (func_813022D8(arg0) != 0) {
        sp1C = func_81302290(arg0);
        if (sp1C < 0xA) {
            func_8160A270(arg1);
            value = *(s8 *)((u8 *)(*(void **)((u8 *)arg0 + US_JP(0x1A148, 0x1A058))) + US_JP(0x944, 0x8E4));
            func_8160A384(arg1, value, sp1C, *(s32 *)((u8 *)arg0 + US_JP(0x1A168, 0x1A078)));
            ((State *)arg0)->status = 1;
            Save_FlushDirtyBanks();
            return 1;
        }
    }
    return 0;
}
