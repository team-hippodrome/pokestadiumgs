#include "global.h"
#include <PR/os_internal_reg.h>
#include "4F800.h"
#include "4CC20.h"
#include "56F90.h"
#include "585D0.h"
#include "615D0.h"
#include "65820.h"
#include "dp_intro.h"
#include "3280.h"
#include "3E40.h"
#include "47580.h"
#include "57C0.h"

extern void Sched_InitClientQueue();
extern void Sched_AddClient();
void GbTower_AudioThread(s32 arg0) {
    CallbackThread_80050700 callback = (CallbackThread_80050700)Util_ConvertAddrToVirtAddr(D_815097B0);
    __osSetFpcCsr(0x01000C01);
    Sched_InitClientQueue(gGbAudioClient, 0, 1);
    Sched_AddClient(gGbAudioClient);
loop:
    Sched_WaitClientQueue(gGbAudioClient);
    if (((unk_D_800CD020 *)D_800CD020)->unk_A38 >= 0x15) {
        goto loop;
    }
    callback(gGbAudioClient);
    goto loop;
}

void GbTower_EmuThread(s32 arg0) {
    CallbackThread_800507B8 callback1 = (CallbackThread_800507B8)Util_ConvertAddrToVirtAddr(D_81509440);
    CallbackThread_800507B8 callback2 = (CallbackThread_800507B8)Util_ConvertAddrToVirtAddr(D_81509674);
    __osSetFpcCsr(0x01000C01);
    Sched_InitClientQueue(gGbEmuClient, 0, 1);
    Sched_AddClient(gGbEmuClient);
    callback1(gGbEmuClient);
    osStartThread((OSThread *)gGbAudioClient);
loop:
    Sched_WaitClientQueue(gGbEmuClient);
    if (((unk_D_800CD020 *)D_800CD020)->unk_A38 >= 0x15) {
        goto loop;
    }
    callback2(gGbEmuClient);
    goto loop;
}


extern u8 *Icon_LoadForPokemon(u8 *, s32, u8 *);
extern void func_8004C398(void);
// Builds six 40-by-40 RGBA16 party-icon slots for the GB Tower state at +0x2204.
// Deck_ReadEntries supplies the party records; Icon_LoadForPokemon renders each icon.
//@src/615D0.c
//@src/4CC20.c
u8 *GbTower_LoadPartyIcons(void) {
    u8 *result;
    u8 *allocated;
    s32 port;
    u8 party[6][US_JP(88, 84)];
    u8 *handle;
    s32 count;
    s32 i;
    u8 *cursor;

    allocated = (u8 *)main_pool_alloc(19200, 0);
    result = NULL;
    if (allocated != NULL) {
        port = GbSave_GetActivePort();
        _bzero(allocated, 19200);
        if (port != -1) {
            main_pool_push_state(0x6769636E);
            if (GbSave_LoadMainSaveBuffer(port) != 0) {
                handle = Deck_Open(32, port, 0, 0);
                count = Deck_ReadEntries(party[0], 6, handle);
                Deck_Close(handle);
                ResourceManager_Init(8);
                cursor = allocated;
                for (i = 0; i < count; i++) {
                    Icon_LoadForPokemon(cursor, 0, party[i]);
                    cursor += 3200;
                }
                func_8004C398();
                result = allocated;
            }
            main_pool_pop_state(0x6769636E);
        }
    }
    return result;
}

extern void Fragment_Load(s32, void *, void *);

// Same code as Pokemon Stadium's GbTower_Start (src/gb_tower_audio.c): allocates the
// emulator state (gGbEmuClient) and audio thread (gGbAudioClient), loads the fragment at
// 0x81500000, and starts both threads. GS takes both fonts from the archive returned
// by Font_OpenArchive, stores GbTower_LoadPartyIcons's result at 0x2204, and keeps the poll mask
// in D_801281B8.
void GbTower_Start(void *arg0) {
    s32 archive;

    main_pool_push_state(0x4742454D);
    gGbEmuClient = main_pool_alloc(0x2210, 0);
    gGbAudioClient = main_pool_alloc(0x21E0, 0);
    Fragment_Load((((u32)D_81500000 & 0x0FF00000) >> 20) - 0x10, D_15877A0, D_15B9B60);
    archive = Font_OpenArchive();
    ((unk_D_801281B0 *)gGbEmuClient)->unk_21FC = Font_GetFontAsset(archive, 1);
    ((unk_D_801281B0 *)gGbEmuClient)->unk_2200 = Font_GetFontAsset(archive, 2);
    ((unk_D_801281B0 *)gGbEmuClient)->unk_2204 = GbTower_LoadPartyIcons();
    ((unk_D_801281B0 *)gGbEmuClient)->unk_2208 = *(Copy8_80050994 *)arg0;
    osCreateMesgQueue(&((unk_D_801281B0 *)gGbEmuClient)->unk_21E4, ((unk_D_801281B0 *)gGbEmuClient)->unk_21E0, 1);
    osCreateThread((OSThread *)gGbAudioClient, 10, GbTower_AudioThread, NULL, (u8 *)gGbAudioClient + 0x21E0, 17);
    osCreateThread((OSThread *)gGbEmuClient, 8, GbTower_EmuThread, NULL, (u8 *)gGbEmuClient + 0x21E0, 15);
    D_801281B8 = GbTower_SetPollMask(0);
    osStartThread((OSThread *)gGbEmuClient);
}


void *GbTower_RecvExitMesg(void) {
    void *sp1C;

    osRecvMesg(&((unk_D_801281B0 *)gGbEmuClient)->unk_21E4, &sp1C, 1);
    return sp1C;
}

extern void Sched_RemoveClient();
/* Stops the GB Tower emulator: restores the caller's state and poll mask,
 * blanks the screen, destroys both threads and frees their memory.
 * pj64 (Dec 20 hunt on a382167): hit exiting GB Tower back to White City, called from Game_State04_GbTower+0x17C. */
void GbTower_Stop(void *arg0) {
    *(Copy8_80050994 *)arg0 = ((unk_D_801281B0 *)gGbEmuClient)->unk_2208;
    GbTower_SetPollMask(D_801281B8);
    osViBlack(1);
    Display_ApplyPendingVideoMode();
    Sched_RemoveClient(gGbEmuClient);
    Sched_RemoveClient(gGbAudioClient);
    osDestroyThread((OSThread *)gGbEmuClient);
    osDestroyThread((OSThread *)gGbAudioClient);
    main_pool_pop_state(0x4742454D);
}
