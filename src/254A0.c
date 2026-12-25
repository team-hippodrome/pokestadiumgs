#include "229E0.h"
#include "254A0.h"


/* Reads the address of the voice cue bank table from its ROM header (8 bytes at
 * D_154F190 + 4) and makes it absolute. */
void Audio_LoadVoiceCueTable(void) {
    Audio_ReadRomBlocking((u32)D_154F190 + 4, (u8 *)&D_800D1900, 8);
    D_800D1900 += (u32)D_154F190;
}

/*
 * Relocates a table whose first byte is an entry count and whose u32 offsets start at +4: each
 * offset is increased by the table base address arg0. Sets byte +1 to 1 afterwards, which marks
 * the table as relocated.
 * Called by Audio_PlayVoiceCue (//@src/254A0.c).
 */
void func_800248EC(void *arg0) {
    u8 count = *(u8 *)arg0;
    u32 *ptr = (u32 *)((u8 *)arg0 + 4);
    u32 i = 0;
    while (i < count) {
        *ptr += (u32)arg0;
        i++;
        ptr++;
    }
    *((u8 *)arg0 + 1) = 1;
}

extern u8 D_80090A58[];
extern u8 D_800D17C0[][0xA0];
extern u8 D_80091B04;
typedef struct { u32 rom; u32 size; } AudioLoadInfo;
extern AudioLoadInfo D_800D1908;
/* Plays the Pokemon voice cue `arg1` of species `arg0` on sequence player 3,
 * loading the species' cue bank when needed, so the voice follows its model
 * animation. */
void Audio_PlayVoiceCue(u8 arg0, u32 arg1, u32 arg2, s32 arg3, u32 arg4) {
    s32 special;
    s32 bank;
    s32 found;
    u32 i;
    u8 *entry;
    u8 lo;
    u8 hi;
    u8 count;
    u8 pitch;
    u8 *range;
    u32 fine;
    s32 side = arg0;

    if (side >= 2) {
        return;
    }
    special = TRUE;
    if (arg1 >= 0xFE && arg1 < 0x117) {
        arg1 = 0xC9;
    }
    if (arg1 == 0x12C || arg1 == 0x117) {
        arg1 = 1;
    } else if (arg1 == 0 || arg1 >= 0xFC) {
        return;
    } else {
        special = FALSE;
    }
    arg1--;
    if (special && D_80091B04 != 0xFB) {
        Audio_PlayYellowPikachuCry(arg2);
    }
    D_80090A54 = 0;
    if (arg2 != 0 || side == D_80090A78) {
        AudioThread_QueueCmdS32(0x83030000, 0);
    }
    if (arg3 == 1 || arg3 == 2) {
        for (i = 0; i < 27; i++) {
            if (arg1 + 1 == D_80090A58[i]) {
                goto load;
            }
        }
        arg2 = 0;
    }
load:
    found = Audio_FindCachedVoiceCueSlot(arg1 + 1);
    if (found < 0) {
        found = Audio_GetOrCacheResourceId(arg1 + 1);
        Audio_ReadRomBlocking(D_800D1900 + 4 + arg1 * 8, (u8 *)(u32)&D_800D1908, 8); // FAKE: the (u32) step keeps uopt from giving the address an a1 param hint, so it can take v1 like retail
        D_800D1908.rom += D_800D1900;
        Audio_ReadRomBlocking(D_800D1908.rom, D_800D17C0[found], D_800D1908.size);
    }
    entry = D_800D17C0[found];
    if (entry[0] == 0 || arg2 >= entry[0]) {
        return;
    }
    if (entry[1] == 0) {
        func_800248EC(entry);
    }
    entry = ((u8 **)(entry + 4))[arg2];
    count = entry[0];
    if (count == 0) {
        return;
    }
    for (i = 0; i < count; i++) {
        range = entry + i * 3;
        lo = range[1];
        hi = range[2];
        pitch = range[3];
        if (arg4 >= lo && hi >= arg4) {
            goto play;
        }
    }
    return;
play:
    fine = hi - arg4;
    if (arg1 == 0xFA) {
        bank = 4;
    } else {
        bank = arg1 / 50;
    }
    AudioThread_QueueCmdS32(0x83030000, 0);
    bank += 0x23;
    if (bank != D_80090A50) {
        AudioThread_QueueCmdS32(0xE3000000, 0);
    }
    AudioThread_QueueCmdS32(((bank & 0xFF) << 8) | 0x82030000, 0);
    AudioThread_QueueCmdF32(0x41030000, US_JP(0.63f, 0.7f));
    D_80090A50 = bank;
    AudioThread_QueueCmdS8(0x06030000, pitch);
    fine *= 6;
    AudioThread_QueueCmdS8(0x06030002, ((fine & 0x7F00) >> 8) | 0x80);
    AudioThread_QueueCmdS8(0x06030003, fine & 0xFF);
    D_80090A78 = side;
    D_80090A54 = 1;
}

/* Clears the D_80090A54 playing flag and fades sequence player 3 out over arg0 * 3 frames (command
 * 0x83030000). Player 3 plays the voice cues that Audio_PlayVoiceCue starts; Audio_PlayMoveSound calls
 * this with 0x14 before a move's sound. */
void Audio_FadeOutVoiceCue(s32 arg0) {
    D_80090A54 = 0;
    AudioThread_QueueCmdS32(0x83030000U, arg0 * 3, arg0);
}

/* Clears the voice cue state: no cue playing and no bank loaded. */
void Audio_ResetVoiceCues(void) {
    D_80090A50 = 0;
    (*(s8 *)((u8 *)(&D_80090A74) + (0))) = 0;
    (*(s8 *)((u8 *)(&D_80090A74) + (1))) = 0;
    D_80090A78 = -1;
}

s32 Audio_GetOrCacheResourceId(u32 id) {
    s32 found;
    s32 slot;
    u8 replacement;
    AudioResourceCacheView *cache;
    if ((id == 0 || id >= 0xFC) && id != 0x12C) { return -1; }
    found = Audio_FindCachedVoiceCueSlot(id);
    if (found == 0 || found == 1) { return found; }
    cache = (AudioResourceCacheView *)D_80090A74;
    for (slot = 0; slot < 2; slot++) {
        if (cache->ids[slot] == 0) {
            cache->ids[slot] = id;
            return slot;
        }
    }
    replacement = cache->lastSlot ^ 1;
    cache->ids[replacement] = id;
    cache->lastSlot = replacement;
    return replacement;
}

/*
 * Empty function used as padding between functions in this file. No caller found.
 */
void func_80024D6C_padding(void) {}

/* Returns the slot (0 or 1) of the two-entry voice cue cache D_80090A74 that holds the cue table of species id arg0
 * (1-251, or 0x12C), -2 when neither slot holds it, or -1 for an invalid id. Audio_PlayVoiceCue calls it, and on a miss
 * Audio_GetOrCacheResourceId picks a slot and Audio_PlayVoiceCue loads the species' cue table from ROM into D_800D17C0[slot];
 * those cues play on sequence player 3 (cue bank sequences 0x23-0x27). */
s32 Audio_FindCachedVoiceCueSlot(u32 arg0) {
    s32 var_v1;
    u8 *var_v0;

    if (((arg0 == 0) || (arg0 >= 0xFCU)) && (arg0 != 0x12C)) {
        return -1;
    }
    var_v0 = D_80090A74;
    var_v1 = 0;
loop_5:
    if (arg0 == *var_v0) {
        return var_v1;
    }
    var_v1 += 1;
    var_v0 += 1;
    if (var_v1 == 2) {
        return -2;
    }
    goto loop_5;
}

/*
 * Stores arg0 in D_80090A80 and returns early for 0, 1, 11, 12 and any other value. For arg0 2-10
 * it maps to a sound ID in 0x100-0x109 (2->0x100, 3->0x107, 4->0x106, 5->0x102, 6->0x103,
 * 7->0x108, 8->0x105, 9->0x109, 10->0x104) and passes it with 0xA to Audio_PlayCry.
 * Called by Audio_PlayVoiceCue (//@src/254A0.c) when the special-sound path is taken.
 * pj64 (Dec 20 hunt on a382167): hit when Pokemon Yellow's Partner Pikachu (display species 279 / 0x117) entered battle in Prime Cup, called from Audio_PlayVoiceCue+0x74.
 */
void Audio_PlayYellowPikachuCry(s32 arg0) {
    D_80090A80 = arg0;
    switch (arg0) {
    case 0:
    case 1:
    case 11:
    case 12:
    default:
        return;
    case 2:
        arg0 = 0x100;
        break;
    case 3:
        arg0 = 0x107;
        break;
    case 4:
        arg0 = 0x106;
        break;
    case 5:
        arg0 = 0x102;
        break;
    case 6:
        arg0 = 0x103;
        break;
    case 7:
        arg0 = 0x108;
        break;
    case 8:
        arg0 = 0x105;
        break;
    case 9:
        arg0 = 0x109;
        break;
    case 10:
        arg0 = 0x104;
        break;
    }
    Audio_PlayCry(arg0, 0xA);
}

