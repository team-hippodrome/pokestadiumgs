#include "global.h"
#include "fragment32.h"
#include "3280.h"
#include "3A00.h"
#include "585D0.h"
#include "641E0.h"
#include "fragments/pokemon_lab_support/fragment29.h"
#include "fragment30_globals.h"
extern void _bzero(void *, s32);
extern void _bzero(void *, s32);



extern s32 func_886000F0(u16);
extern u8 *Deck_Open(s32, s32, s32, s32);
extern s32 Deck_ReadEntries(u8 *, s32, u8 *);
extern void Deck_Close(u8 *);
// Build species flags and Unown form flags for D_88601890. Saved dex entries
// mark forms with 2; species-201 records in the selector-32/33 archives mark 3.
void func_88308080(void) {
    u32 i;
    s32 form;
    u8 *record;
    void *pool;
    u8 *records;
    u8 *handle;
    s32 first_capacity;
    s32 box_capacity;
    u32 boxes;
    u32 total;
    s32 capacity;
    s32 count;

    GbSave_BuildSpeciesBitmap(D_88006868);
    for (i = 0; i < 251; i++) {
        D_88601890[628 + i] = GbSave_GetSpeciesProgressLevel(D_88006868, i + 1);
    }
    for (i = 1; i < 252; i++) {
        if (func_886000F0(Pokemon_GetSpeciesByJohtoDexNumber(i)) != 0) {
            D_88601890[905] = i;
        }
        if (func_886000F0(i) != 0) {
            D_88601890[906] = i;
        }
    }
    if (func_8800005C() != 0) {
        sPokedexResultCount = D_88601890[906];
    } else {
        sPokedexResultCount = D_88601890[905];
    }
    D_88601890[907] = GbSave_CountSeenSpecies(D_88006868);
    D_88601890[908] = GbSave_CountOwnedSpecies(D_88006868);
    D_88601890[909] = GbSave_CountSpeciesInPartyAndBoxes(D_88006868);
    _bzero(D_88601890 + 879, 26);
    D_88601890[911] = 0;
    D_88601890[910] = D_88601890[911];
    if (func_8800005C() == 0) {
        for (i = 0; i < 26; i++) {
            form = GbSave_GetUnownDexEntry(D_88006868, i);
            if (form == 0) {
                break;
            }
            D_88601890[878 + (u8)form] = 2;
        }
        D_88601890[910] = i;
        main_pool_push_state(0x554E4B4E);
        pool = (void *)mem_pool_try_init(0x8000, 0);
        first_capacity = GbSave_GetRecordCapacity(32);
        box_capacity = GbSave_GetRecordCapacity(33);
        boxes = GbSave_GetRecordListCount(D_88006868, 33);
        total = 0;
        records = mem_pool_alloc(pool, (boxes * box_capacity + first_capacity) * US_JP(88, 84));
        for (i = 0, record = records; i < boxes + 1; i++) {
            if (i == 0) {
                handle = Deck_Open(32, D_88006868, 0, 0);
                capacity = first_capacity;
            } else {
                handle = Deck_Open(33, D_88006868, i - 1, 0);
                capacity = box_capacity;
            }
            if (handle != NULL) {
                count = Deck_ReadEntries(record, capacity, handle);
                total += count;
                record += count * US_JP(88, 84);
                Deck_Close(handle);
            }
        }
        for (i = 0, record = records; i != total; i++, record += US_JP(88, 84)) {
            if (record[0] == 201) {
                D_88601890[878 + Unown_GetLetter(*(u16 *)(record + 22))] = 3;
            }
        }
        for (i = 0; i != 26; i++) {
            if ((D_88601890 + 879)[i] == 3) {
                D_88601890[911]++;
            }
        }
        main_pool_pop_state(0x554E4B4E);
    }
}

extern s32 func_886000F0(u16);
u8 func_883083C8(u8 *arg0) {
    s32 at_first;
    s32 count;
    s32 i;

    if (*(s16 *)(arg0 + 8) == 0) {
        at_first = 1;
    } else {
        at_first = 0;
    }
    if (at_first) {
        return 0;
    }
    count = 1;
    i = *(s16 *)(arg0 + 8) - 1;
    while (TRUE) {
        if (func_886000F0(*(u16 *)D_88601898[i])) {
            return count;
        }
        if (i == 0) {
            return 0;
        }
        count++;
        i--;
    }
}

/* mkdraft:func_88308464 begin */
extern s32 func_886000F0(u16);


u8 func_88308464(const u8 *arg0) {
    s32 at_last;
    s32 count;
    s32 i;

    do {
        if (*(u16 *)(arg0 + 12) == *(s16 *)(arg0 + 8) + 1) {
            at_last = 1;
        } else {
            at_last = 0;
        }
        if (at_last) {
            return 0;
        }
        i = *(s16 *)(arg0 + 8);
        i++;
        count = 1; while (TRUE) {
            if (func_886000F0(*(u16 *)D_88601898[i])) {
                return count;
            }
            if (i == *(u16 *)(arg0 + 12) - 1) {
                return 0;
            }
            i++;
            count++;
        }
    } while (0);
}
/* mkdraft:func_88308464 end */
