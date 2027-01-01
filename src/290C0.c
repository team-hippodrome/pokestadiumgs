#include "229E0.h"
#include "290C0.h"
#include "libaudio/thread.h"
#include "26CC0.h"
#include "638E0.h"
#include "63CF0.h"
#include "audio_cue_dispatch.h"


// Audio command queue at 0x800D1A90, first in this file's .bss.
s32 gAudioCommandQueue[10];

// Queued event state at 0x800D1AB8. Announcer_Reset and Announcer_CommentOnTurnResult each share one
// `lui $at` between constant-index accesses to it, which IDO emits only for a symbol
// defined in the same file.
AudioQueuedState gAudioQueuedState;

// Announcer_RecordRecentLine shifts these 24 IDs toward the oldest entry.
u32 gAudioRecentSoundHistory[24];


AudioHistorySelection gAudioHistorySelection;

extern BattleMetadata84 D_800D1B98[];


extern AudioBattleState *D_800D1B70;
extern AudioBattleState D_800D1C48[], D_800D2128[];
extern u8 D_80091A48, D_80091A4C;
extern u8 D_80091A38, D_80091AEC, D_80091AD0, D_80091A44, D_80091A84, D_80091A88, D_80091AF4;
extern u8 D_800D2680[2][12], D_800D2648[], D_800D1B3A;
extern u8 D_800D2698[], D_800D269A[], D_800D269C[];
extern u8 D_800D1B5E[], D_800D1B60[], D_800D1B62[], D_800D1B66[], D_800D1B68[], D_800D1B6A[];
extern u8 D_800D1B6C[], D_800D1B6E[], D_800D1ACC[], D_800D1ACE[], D_800D1AD0[];
extern u8 D_800D26A0[], D_800D26A2[], D_800D26A4[], D_800D26A6[], D_800D26A8[], D_800D26AA[];
extern u8 *D_800D2608[];
extern u8 D_80091F08[], D_80091F18[], D_80091F20[], D_80091F28[], D_80091F30[], D_80091F38[], D_80091F40[];
extern u8 D_80091F48[], D_80091F50[], D_80091F58[], D_80091F6C[];
// This file defines the audio run 0x800D1A90..0x800D2630 in .bss: the command queue, the
// queued state, the 24-word history, the selection and the remaining state.
// IDO lays .bss out in the order each symbol is first declared, so these definitions sit
// ahead of every extern use. datamig_bss.ld retains all runtime addresses.
// Announcer_CommentOnTurnResult shares one `lui`
// between constant-index accesses to D_800D1B64 ([0] and [1]), D_800D2610 ([0] and [1])
// and D_800D2620 ([0][0], [0][1] and [1][0]); IDO emits that only for symbols defined in
// the same file. The other arrays below cover the bytes between them, so the individual
// sizes and types of those variables are not established; labels inside the spans are
// aliases in linker_scripts/us/aliases.ld. IDO places a BSS array of 8 bytes or more on
// an 8-byte boundary, which leaves 0x800D1B3C..0x800D1B3F unused and is why 0x800D1B66
// is a separate 2-byte array.
//@linker_scripts/us/aliases.ld
u8 D_800D1B40[36];
u8 D_800D1B64[2];
u8 D_800D1B66[2];
u8 D_800D1B68[US_JP(2720, 2624)];
u8 *D_800D2608[2];
s32 D_800D2610[2];
s32 D_800D2618[2];
u8 D_800D2620[2][7];
u8 D_800D262E[2];

u8 Audio_LookupScaledRatio(u16 numerator, u16 denominator) {
    s32 scaled = (numerator * 48) / denominator;
    s32 index = 0;
    for (; index < 6; index++) {
        if (D_8009210C[index * 2] >= scaled) {
            break;
        }
    }
    return D_8009210C[index * 2 + 1];
}

/* Estimates the damage move arg1 used by side arg0 would deal to the other side's active Pokemon
 * (power, STAB, type effectiveness, attack/defense or special stats), for choosing commentary. */
u32 Announcer_EstimateMoveDamage(u8 arg0, u32 arg1) {

    u8 effect;
    u8 base_power;
    u8 type;
    f32 damage;
    u32 defense;
    f32 effectiveness;
    f32 multiplier = 1.0f;
    u32 attack;
    s32 special = 0;
    u8 *attacker;
    u8 *defender;
    unk_D_800D1B88 *own;
    unk_D_800D1B88 *other;

    if (arg0 >= 2) {
        return 0;
    }
    if (arg1 == 0 || arg1 >= 252) {
        return 0;
    }
    attacker = D_800D1B80[arg0];
    defender = D_800D1B80[arg0 ^ 1];
    own = D_800D1B88[arg0];
    other = D_800D1B88[arg0 ^ 1];
    arg1 = (u8)arg1;
    effect = Move_GetEffect(arg1);
    base_power = Move_GetPower(arg1);
    type = Move_GetType(arg1);
    if (type >= 20) {
        special = 1;
    }

    switch (effect) {
    case 29:
        multiplier = 3.0f;
        break;
    case 104:
        multiplier = 3.0f;
        break;
    case 44:
    case 77:
        multiplier = 2.0f;
        break;
    case 99:
        base_power = Audio_LookupScaledRatio(own->unk26, own->unk28);
        break;
    case 40:
        return (s32)other->unk26 / 2;
    case 41:
        return base_power;
    case 87:
        return own->unk00[29];
    case 88:
        return own->unk00[29];
    case 126:
        base_power = 64;
        break;
    case 121:
        base_power = 51;
        break;
    case 123:
        base_power = 51;
        break;
    case 89:
    case 144:
        return -2;
    case 38:
        return -1;
    case 7:
        return -3;
    case 154:
        return -6;
    case 135:
        return -7;
    case 26:
        return -8;
    case 122:
        return -9;
    case 91:
        return -10;
    case 127:
        return -11;
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 30:
    case 32:
    case 35:
    case 46:
    case 47:
    case 50:
    case 51:
    case 52:
    case 53:
    case 54:
    case 55:
    case 56:
    case 57:
    case 65:
    case 79:
    case 82:
    case 83:
    case 85:
    case 93:
    case 95:
    case 97:
    case 102:
    case 111:
    case 115:
    case 116:
    case 124:
    case 132:
    case 133:
    case 134:
    case 136:
    case 137:
    case 142:
    case 143:
    case 153:
    case 156:
        return -5;
    case 1:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 28:
    case 33:
    case 49:
    case 58:
    case 59:
    case 60:
    case 61:
    case 62:
    case 63:
    case 64:
    case 66:
    case 67:
    case 84:
    case 86:
    case 90:
    case 94:
    case 98:
    case 100:
    case 106:
    case 107:
    case 109:
    case 112:
    case 113:
    case 114:
    case 118:
    case 120:
        return -4;
    case 0:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 8:
    case 17:
    case 27:
    case 31:
    case 34:
    case 36:
    case 39:
    case 42:
    case 45:
    case 48:
    case 68:
    case 69:
    case 70:
    case 71:
    case 72:
    case 73:
    case 74:
    case 75:
    case 76:
    case 80:
    case 81:
    case 92:
    case 101:
    case 103:
    case 105:
    case 108:
    case 117:
    case 119:
    case 125:
    case 128:
    case 129:
    case 138:
    case 139:
    case 140:
    case 145:
    case 146:
    case 147:
    case 148:
    case 149:
    case 150:
    case 151:
    case 152:
    case 155:
        break;
    default:
        return 0;
    }

    if (special == 0) {
        attack = ((AudioRosterMember *)attacker)->unk_32;
        defense = ((AudioRosterMember *)defender)->unk_34;
    } else {
        attack = ((AudioRosterMember *)attacker)->unk_38;
        defense = ((AudioRosterMember *)defender)->unk_3A;
    }
    damage = (f32)(u32)(((own->unk00[29] * 2 / 5 + 2) * base_power * attack) / defense / 50);
    effectiveness = (f32)(u32)Type_GetEffectiveness(type, defender[1], defender[2], 0) / 10.0f;
    damage *= effectiveness;
    if (type == attacker[1] || type == attacker[2]) {
        damage *= 1.5;
    }
    damage *= multiplier;
    defense = (u32)damage;
    if (defense >= 999) {
        defense = 998;
    }

    // FAKE: IDO retains the unreferenced 0.18f word after the jump table.
    if (damage < 0.18f) {
        if (damage < 0.18f) {
        }
    }
    return defense;
}

void Audio_SwapSoundCandidates(u8 *arg0, u8 *arg1) { if (*arg0 != *arg1) { u8 temp = *arg0; *arg0 = *arg1; *arg1 = temp; } }

u16 Audio_FilterRecentSoundId(u16 arg0) {
    s32 i;
    for (i = 0; i < 24; i++) {
        if (arg0 == gAudioRecentSoundHistory[i]) return 0;
    }
    return arg0;
}

/* mkdraft:Announcer_RecordRecentLine begin */
/* Shifts the 24-entry recent-line history gAudioRecentSoundHistory down by one and stores announcer line `arg0` in the last slot.
 * Called by Announcer_SelectLineAvoidingRecent for the line it picks; Audio_FilterRecentSoundId rejects lines still in the history.
 * Runtime: in a Free Battle turn it received 0x2000 ("Here's the first move!", diaulos translation/port.csv), a sound font 6 announcer line. */
void Announcer_RecordRecentLine(u16 arg0) {
    s32 i;

    for (i = 0; i < 23; i++) {
        gAudioRecentSoundHistory[i] = gAudioRecentSoundHistory[i + 1];
    }
    gAudioRecentSoundHistory[23] = arg0;
}
/* mkdraft:Announcer_RecordRecentLine end */

void Audio_RemoveRecentSoundAt(u16 arg0) {
    u32 i;
    for (i = arg0; i > 0; i--) gAudioRecentSoundHistory[i] = gAudioRecentSoundHistory[i - 1];
    gAudioRecentSoundHistory[0] = 0;
}

extern u8 D_800D1B40[];

/* Shuffles the announcer line list arg0 (count, then line ids) and plays the first line not heard
 * recently. Returns its id, or 0 if every line was recent. */
s32 Announcer_SelectLineAvoidingRecent(const void *arg0) {
 u32 i;
 u32 j;
 u16 count;
 u16 sound;
 count = (u16)(((const u16 *)arg0)[0] & 0xFF);
 for (i = 0; i < count; i++) {
  D_800D1B40[i] = i + 1;
 }
 for (i = 0; i < count * 3; i++) Audio_SwapSoundCandidates(D_800D1B40, (AudioThread_NextRandom() % count) + D_800D1B40);
 for (i = 0; i < count; i++) {
  sound = Audio_FilterRecentSoundId(((const u16 *)arg0)[D_800D1B40[i]]);
  if (sound != 0) { Announcer_RecordRecentLine(sound); return (u16)sound; }
 }
 for (i = 0; i < 24; i++) {
  for (j = 1; j <= count; j++) {
   sound = ((const u16 *)arg0)[j];
   if ((u32)sound == gAudioRecentSoundHistory[i]) {
    Audio_RemoveRecentSoundAt(i); Announcer_RecordRecentLine(sound); return sound;
   }
  }
 }
 return 0;
}
/* Picks a line from candidate list `sound_candidates` (u16 count, then line ids) with Announcer_SelectLineAvoidingRecent and passes it to Audio_QueueCommand unless the pick is 0.
 * The lists passed by the commentary code in this file hold announcer line ids (0x2xxx: sound font 6, 0x3xxx: sound font 5; see the PC port's subtitles.c). Example: D_80091D10 = {0x2000 "Here's the first move!", 0x2001}, queued during a Free Battle turn. */
void Announcer_QueueLineAvoidingRecent(const void *sound_candidates) {
    s32 v0;
    s32 masked;

    v0 = Announcer_SelectLineAvoidingRecent(sound_candidates);
    masked = v0 & 0xFFFF;
    if (v0 != 0) {
        Audio_QueueCommand(masked);
    }
}

/**
 * Empty function that pads the gap after Announcer_QueueLineAvoidingRecent; no references.
 * No caller in code or data found statically.
 */
void func_80028CA8_padding(void) {}

/**
 * Empty function that pads the gap after func_80028CA8_padding; no references.
 * No caller in code or data found statically.
 */
void func_80028CA8_padding2(void) {}

/**
 * Returns the node at position arg1 of a singly linked list (root->next, node fields: a, b = sound candidate list, next), stopping early at the last node. Used by Audio_QueueSoundFromTieredPool to pick a random entry.
 * Called by Audio_QueueSoundFromTieredPool (//@src/290C0.c).
 * Unreachable in US: only caller is func_80028EA8, which has no callers in US code or data.
 */
s32 Audio_GetListNode(void *arg0, s32 arg1) {
    struct Node { u32 a; u32 b; struct Node *next; };
    struct Root { u32 a; struct Node *next; };
    struct Node *node = ((struct Root *)arg0)->next;
    s32 i = 0;
    while (i != arg1) {
        if (node->next == 0) return (s32)node;
        node = node->next;
        i++;
    }
    return (s32)node;
}

/* mkdraft:Audio_QueueSoundFromTieredPool begin */


/* `arg0` is {use count, current node}; nodes are {threshold, candidate list, next}. Queues a sound from a random node among the current one and the zero-threshold nodes after it (Audio_GetListNode, Announcer_QueueLineAvoidingRecent), counts the use, and moves to the next node once the count reaches that node's threshold.
 * Only caller: func_80028EA8 with pool D_80091B90, which has no static caller; that pool's candidate lists (0x80091B14-0x80091B40) hold sound ids 1-0x19 rather than announcer line ids.
 * pj64: never hit in title, menus, a Poke Cup battle turn, minigames or the Lab PC.
 * Unreachable in US: no code or data references to func_80028EA8 exist in the US ROM. */
void Audio_QueueSoundFromTieredPool(void *arg0) {
    struct Node { u32 a; u32 b; struct Node *next; };
    struct Root { u32 a; struct Node *next; };
    u32 pad0;                        // FAKE: unused; holds frame word 0x2c above count; diff score 24 without it.
    u32 count;
    u32 pad1[3];                     // FAKE: unused; holds frame words 0x24-0x1c below count; diff score 66 without it.
    struct Node *found;              // FAKE: second name for the matched node; keeps it in a stack home across the
                                     // two calls so uopt emits one reload after Announcer_QueueLineAvoidingRecent; diff score 100 without it.
    struct Node *node;

    node = ((struct Root *)arg0)->next;
    count = 1;
    if (node->a == 0) {
loop:
        if (node->next != 0) {
            node = node->next;
            count++;
            if (node->a == 0) {
                goto loop;
            }
        }
    }
    found = node;
    Announcer_QueueLineAvoidingRecent((const void *)((struct Node *)Audio_GetListNode(arg0, AudioThread_NextRandom() % count))->b);
    node = found;
    ((struct Root *)arg0)->a++;
    if (node->next != 0 && ((struct Root *)arg0)->a >= node->a) {
        ((struct Root *)arg0)->next = node->next;
    }
}
/* mkdraft:Audio_QueueSoundFromTieredPool end */

/**
 * Tests and sets bit (arg0 - 1) of the 256-bit bitmap D_800D2660: returns 1 if the bit was already set, otherwise sets it and returns 0. The battle audio handler passes the move id (arg1) and plays a different sound (case 14 vs 4 or 5) depending on whether the move was used before; Audio_ResetQueueAndBitmap clears the bitmap.
 * Called by Announcer_ClassifyMove (//@src/290C0.c).
 * The id is the move: the caller's caller switches on it with 0xAE, 0x2E and 0x12, which are CURSE, ROAR and WHIRLWIND
 * in pret pokecrystal constants/move_constants.asm.
 */
s32 Audio_TestAndSetMoveUsed(u32 arg0)
{
  u8 *ptr;
  int value;
  u32 mask;
  s32 result;
  arg0--;
  ptr = &D_800D2660[arg0 >> 3];
  value = *ptr;
  mask = 1U << (arg0 & 7);
  result = value & mask;
  value |= mask;
  if ((mask = result) != 0U)
  {
    return 1;
  }
  *ptr = value;
  return mask != (mask = 0);
}

/**
 * Runs Audio_QueueSoundFromTieredPool on the phrase list D_80091B90: plays a random sound candidate list from the leading nodes and advances the list. Which battle event owns that list is not identified.
 * No caller in code or data found statically.
 */
void func_80028EA8(void) { extern u8 D_80091B90[]; Audio_QueueSoundFromTieredPool(D_80091B90); }

extern u8 D_80091C14[], D_80091CB8[], D_80091CE0[], D_80091CA8[], D_80091CD8[], D_80091CA0[], D_80091C90[], D_80091C1C[];
extern u8 D_80091BBC[], D_80091BCC[], D_80091CF8[], D_80091D08[], D_80091D00[], D_80091CB0[], D_80091CE8[], D_80091CF0[];
extern u8 D_80091C34[], D_80091C3C[], D_80091CD0[], D_80091C60[], D_80091C68[], D_80091C98[], D_80091C70[], D_80091C78[];
extern u8 D_80091CC0[], D_80091CC8[], D_80091BDC[], D_80091C00[], D_80091BEC[];
extern u8 D_800D2698[], D_800D269A[];
extern u8 D_80091AA0, D_80091AA4;
extern u8 D_800D26AA[];
extern u8 D_800D1B62[];
extern u8 D_80091A70, D_80091A74, D_80091A78;
extern u8 D_80091AB8, D_80091ABC, D_80091AC0;


/* Compares the two sides' HP percentages and remaining Pokemon and queues an announcer comment
 * on who is ahead. */
void Announcer_CommentOnSituation(void) {
    u16 pad; // FAKE: frame slot above the flag bytes
    u8 w1;
    u8 w0;
    u8 sp23;
    u8 sp22;
    u8 sp21;
    u8 sp20;
    u8 sp1F;
    u8 sp1E;
    s8 sp1D;
    s32 pct0;
    u16 h0;
    s32 hp0;
    s32 max0;
    s16 tmp;
    f32 ratio;
    f32 fa;
    u16 h1;

    sp1D = -1;
    if (D_800D1B88[0]->unk26 == 0) {} // FAKE
    if (D_800D1B88[w0] == 0) {} // FAKE
    if ((D_800D1B88[0]->unk26 * 100U) / D_800D1B88[0]->unk28 >= ((u32)D_800D1B88[1]->unk26 * 100U) / (u32)D_800D1B88[1]->unk28) {
    if ((u32)D_800D1B88[1]->unk26 == 0) {} // FAKE
        w1 = 0;
        w0 = 1;
    } else {
        w1 = 1;
        w0 = 0;
        if ((f32)sp1D < 0.0f) {} // FAKE
    }
    if (D_800D1B78[0][9] >= D_800D1B78[1][9]) {
        sp23 = 0;
        sp22 = 1;
    } else {
        sp23 = 1;
        sp22 = 0;
    }
    if ((D_800D1B78[0][8] - D_800D1B78[0][9]) >= (D_800D1B78[1][8] - D_800D1B78[1][9])) {
        sp21 = 0;
        sp20 = 1;
    } else {
        sp21 = 1;
        sp20 = 0;
    }
    if (D_800D1B88[0]->unk00[29] >= D_800D1B88[1]->unk00[29]) {
        sp1F = 0;
        sp1E = 1;
    } else {
        sp1F = 1;
        sp1E = 0;
    }
    if (D_800D1B88[0]->unk26 == 0) {
        sp1D = 0;
    } else if (D_800D1B88[1]->unk26 == 0) {
        sp1D = 1;
    }
    if (D_800D2640[0] >= 2 && D_800D2640[1] >= 2) {
        D_800D1B3B = 0;
    }
    if (D_800D2640[0] >= 2 && D_800D2640[1] >= 2) {
        D_800D1B3A = 0;
    }
    D_80091AC4 = 0;
    if (sp1D == 0) {} // FAKE
    if (sp1D == 0) {} // FAKE
    if (sp1D == 0) {} // FAKE
    if (sp1D == 0) {} // FAKE
    if (sp1D == 0) {} // FAKE
    if (sp1D == 0) {} // FAKE
    Audio_QueueDelay(0xF);
    if (D_80091A44 != 0 || D_800D2638 == 0) {
        goto done;
    }
    if (D_800D1B88[0]->unk26 == 0 || D_800D1B88[1]->unk26 == 0) {
        if (sp1D >= 0) {
            if (D_800D2638 == 1 && D_80091AD0 != 2) {
                Announcer_QueueLineAvoidingRecent(D_80091C14);
                goto end;
            }
            if (D_80091AD0 == 2) {
                Announcer_QueueLineAvoidingRecent(D_80091CB8);
                goto end;
            }
            if (D_800D2698[sp1D] != 0 && D_800D269A[sp1D] != 0) {
                Announcer_QueueLineAvoidingRecent(D_80091CE0);
                goto end;
            }
            if (D_800D1B78[sp23][9] == 1) {
                Announcer_QueueLineAvoidingRecent(D_80091CA8);
                goto end;
            }
            if (D_800D1B78[sp20][9] == D_800D1B78[sp20][8]
                && (D_800D1B78[sp21][8] - D_800D1B78[sp21][9]) >= 2
                && D_800D2640[sp20] >= D_800D2638 - 2 && D_800D2638 < 7) {
                if (D_800D1B88[1] == 0) {} // FAKE
                if (D_800D1B88[0] == 0) {} // FAKE
                Announcer_QueueLineAvoidingRecent(D_80091CD8);
                goto end;
            }
            if (D_800D1B78[sp22][9] == 1 && D_800D1B88[sp22]->unk26 == 0) {
            if (D_800D1B88[1] == 0) {} // FAKE
                if (D_800D2638 == 0) {} // FAKE
                Announcer_QueueLineAvoidingRecent(D_80091CA0);
                goto end;
            }
            if (D_800D1B78[sp23][9] - D_800D1B78[sp22][9] >= 2) {
                Announcer_QueueLineAvoidingRecent(D_80091C90);
            } else {
                Announcer_QueueLineAvoidingRecent(D_80091C1C);
            }
            goto end;
        }
    }
    if (D_800D1B3B != 0) {
        D_800D1B3B = 0;
        if ((u8)D_80091A18 == 0) {
            switch (D_800D1B78[0][9]) {
                case 3:
                    switch (D_800D1B78[1][9]) {
                        case 2:
                            Audio_QueueCommand(0x2130);
                            Audio_QueueDelay(6);
                            Audio_QueueCommand(0x2138);
                            break;
                        case 1:
                            Audio_QueueCommand(0x2131);
                            Audio_QueueDelay(6);
                            Audio_QueueCommand(0x2139);
                            break;
                        default:
                            Audio_QueueDelay(0xA);
                            if (D_800D2652 != 0) {
                                Announcer_QueueLineAvoidingRecent(D_80091BBC);
                            } else {
                                Announcer_QueueLineAvoidingRecent(D_80091BCC);
                            }
                            break;
                    }
                    goto end;
                case 2:
                    switch (D_800D1B78[1][9]) {
                        case 3:
                            Audio_QueueCommand(0x2132);
                            Audio_QueueDelay(6);
                            Audio_QueueCommand(0x213B);
                            break;
                        case 2:
                            Audio_QueueCommand(0x2133);
                            Audio_QueueDelay(6);
                            Audio_QueueCommand(0x213F);
                            break;
                        case 1:
                            Audio_QueueCommand(0x2134);
                            Audio_QueueDelay(6);
                            Audio_QueueCommand(0x213A);
                            break;
                        default:
                            Audio_QueueDelay(0xA);
                            if (D_800D2652 != 0) {
                                Announcer_QueueLineAvoidingRecent(D_80091BBC);
                            } else {
                                Announcer_QueueLineAvoidingRecent(D_80091BCC);
                            }
                            break;
                    }
                    goto end;
                case 1:
                    switch (D_800D1B78[1][9]) {
                        case 3:
                            Audio_QueueCommand(0x2135);
                            Audio_QueueDelay(6);
                            Audio_QueueCommand(0x213C);
                            break;
                        case 2:
                            Audio_QueueCommand(0x2136);
                            Audio_QueueDelay(6);
                            Audio_QueueCommand(0x213D);
                            break;
                        case 1:
                            Audio_QueueCommand(0x2137);
                            Audio_QueueDelay(6);
                            Audio_QueueCommand(0x213E);
                            break;
                        default:
                            Audio_QueueDelay(0xA);
                            if (D_800D2652 != 0) {
                                Announcer_QueueLineAvoidingRecent(D_80091BBC);
                            } else {
                                Announcer_QueueLineAvoidingRecent(D_80091BCC);
                            }
                            break;
                    }
                    goto end;
                default:
                    if (D_800D1B80[0][1] != D_800D1B80[1][1] && D_800D1B80[0][1] != D_800D1B80[1][2]
                        && D_800D1B80[0][2] != D_800D1B80[1][1] && D_800D1B80[0][2] != D_800D1B80[1][2]) {
                        if ((AudioThread_NextRandom() & 3) != 0) {
                            Announcer_QueueLineAvoidingRecent(D_80091CF8);
                        } else {
                            Audio_QueueCommand(0x2153);
                            Audio_QueueDelay(0xA);
                            Audio_QueueCommand(0x2154);
                            Audio_QueueDelay(6);
                            Audio_QueueCommand(0x2155);
                            Audio_QueueDelay(6);
                            Announcer_QueueLineAvoidingRecent(D_80091D08);
                        }
                    } else {
                        if ((f32)D_800D1B88[sp1E]->unk00[29] * 1.2f < (f32)D_800D1B88[sp1F]->unk00[29]) {
                            if ((AudioThread_NextRandom() & 1) != 0) {
                                Announcer_QueueLineAvoidingRecent(D_80091D00);
                            } else {
                                Audio_QueueCommand(0x2151);
                                Audio_QueueDelay(6);
                                Audio_QueueCommand(0x2152);
                                Audio_QueueDelay(6);
                                Announcer_QueueLineAvoidingRecent(D_80091D08);
                            }
                        } else {
                            Audio_QueueDelay(0xA);
                            if (D_800D2652 != 0) {
                                Announcer_QueueLineAvoidingRecent(D_80091BBC);
                            } else {
                                Announcer_QueueLineAvoidingRecent(D_80091BCC);
                            }
                        }
                    }
                    goto end;
            }
        } else {
            if (D_800D1B80[0][1] != D_800D1B80[1][1] && D_800D1B80[0][1] != D_800D1B80[1][2]
                && D_800D1B80[0][2] != D_800D1B80[1][1] && D_800D1B80[0][2] != D_800D1B80[1][2]) {
                if ((AudioThread_NextRandom() & 3) != 0) {
                    Announcer_QueueLineAvoidingRecent(D_80091CF8);
                } else {
                    Audio_QueueCommand(0x2153);
                    Audio_QueueDelay(0xA);
                    Audio_QueueCommand(0x2154);
                    Audio_QueueDelay(6);
                    Audio_QueueCommand(0x2155);
                    Audio_QueueDelay(6);
                    Announcer_QueueLineAvoidingRecent(D_80091D08);
                }
            } else {
                if ((f32)D_800D1B88[sp1E]->unk00[29] * 1.2f < (f32)D_800D1B88[sp1F]->unk00[29]) {
                    if ((AudioThread_NextRandom() & 1) != 0) {
                        Announcer_QueueLineAvoidingRecent(D_80091D00);
                    } else {
                        Audio_QueueCommand(0x2151);
                        Audio_QueueDelay(6);
                        Audio_QueueCommand(0x2152);
                        Audio_QueueDelay(6);
                        Announcer_QueueLineAvoidingRecent(D_80091D08);
                    }
                } else {
                    Audio_QueueDelay(0xA);
                    if (D_800D2652 != 0) {
                        Announcer_QueueLineAvoidingRecent(D_80091BBC);
                    } else {
                        Announcer_QueueLineAvoidingRecent(D_80091BCC);
                    }
                }
            }
            goto end;
        }
    }
    if (D_80091AC8 != 0) {
        Announcer_QueueLineAvoidingRecent(D_80091CB0);
        goto end;
    }
    if (D_80091AA0 != 0) {
        Announcer_QueueLineAvoidingRecent(D_80091CE8);
        goto end;
    }
    if (D_80091AA4 != 0) {
        Announcer_QueueLineAvoidingRecent(D_80091CF0);
        goto end;
    }
    fa = (f32)D_800D1B88[0]->unk28;
    if (fa * 0.7f < 0.0f && (f32)D_800D1B88[1]->unk28 * 0.7f < 0.0f) {
        if (D_800D2638 == 1) {
            Announcer_QueueLineAvoidingRecent(D_80091C34);
        } else {
            Announcer_QueueLineAvoidingRecent(D_80091C3C);
        }
        goto end;
    }
    if (D_800D2638 == 1) {
        if ((f32)D_800D1B88[w0]->unk00[29] * 1.2f < (f32)D_800D1B88[w1]->unk00[29]
            && (f32)D_800D1B88[w1]->unk28 * 0.7f < 0.0f
            && 0.0f < (f32)D_800D1B88[w0]->unk28 * 0.3f) {
            Announcer_QueueLineAvoidingRecent(D_80091CD0);
            goto end;
        }
        if (D_800D1B78[0] == 0) {} // FAKE
    }
    max0 = D_800D1B88[0]->unk28;
    if (max0 == 0) {} // FAKE
    if (max0 == 0) {} // FAKE
    if (sp1D == 0) {} // FAKE
    hp0 = D_800D1B88[0]->unk26;
    if (hp0 == max0) {} // FAKE
    pct0 = hp0 * 100 / max0;
    if (pct0 >= 71) {
        if (D_800D1B88[1]->unk26 * 100 / D_800D1B88[1]->unk28 >= 71) {
            if (hp0 != max0) {
                if (D_800D1B88[1]->unk26 != D_800D1B88[1]->unk28) {
                    Announcer_QueueLineAvoidingRecent(D_80091C60);
                    goto end;
                }
            }
        }
    }
    if (D_800D1B88[w1]->unk26 * 100 / D_800D1B88[w1]->unk28 >= 71) {
        if (D_800D1B88[w0]->unk26 * 100 / D_800D1B88[w0]->unk28 < 20) {
            if ((f32)D_800D1B88[w0]->unk26 < (f32)D_800D1B88[w1]->unk26 * 0.3f) {
                if (D_800D1B78[sp22][9] == 1 && sp22 == w0) {
                    Announcer_QueueLineAvoidingRecent(D_80091C98);
                } else {
                    Announcer_QueueLineAvoidingRecent(D_80091C68);
                }
                goto end;
            }
            if (D_800D1B88[1] == 0) {} // FAKE
        }
    }
    if (pct0 < 20) {
        if (D_800D1B88[1]->unk26 * 100 / D_800D1B88[1]->unk28 < 20) {
            if (D_800D1B78[0][9] == 1 && D_800D1B78[1][9] == 1 && D_800D1B88[0]->unk00[36] == 0
                && D_800D1B88[1]->unk00[36] == 0) {
                Announcer_QueueLineAvoidingRecent(D_80091C78);
            } else {
                Announcer_QueueLineAvoidingRecent(D_80091C70);
            }
            goto end;
        }
    }
    if (D_80091AF8 == 0) {} // FAKE
    switch (D_80091AF8) {
        case 1:
            Audio_QueueCommand(0x2164);
            break;
        case 2:
            Audio_QueueCommand(0x2165);
            break;
        case 3:
            Audio_QueueCommand(0x2166);
            break;
        case 0:
            if (D_800D26AA[0] != 0 && D_800D26AA[1] != 0) {
                Announcer_QueueLineAvoidingRecent(D_80091CC0);
                goto end;
            }
            if (D_800D2638 == 1 && D_800D1B62[0] != 0 && D_800D1B62[1] != 0) {
                Announcer_QueueLineAvoidingRecent(D_80091CC8);
                goto end;
            }
            Audio_QueueDelay(0xA);
            if (D_80091B0C != 0) {
                ratio = (f32)(u32)D_80091B08 / (f32)(u32)D_80091B0C;
                if (0.1f < ratio && ratio < 0.3f && D_80091A70 == 0) {
                    Audio_QueueCommand(0x2223);
                    D_80091A70 = 1;
                    goto end;
                }
                if (0.5f < ratio && ratio < 0.55f && D_80091A74 == 0) {
                    Audio_QueueCommand(0x2224);
                    D_80091A74 = 1;
                    goto end;
                }
                if (0.85f < ratio && ratio < 0.98f && D_80091A78 == 0) {
                    Audio_QueueCommand(0x2225);
                    D_80091A78 = 1;
                    goto end;
                }
                if (D_800D2652 != 0) {
                    Announcer_QueueLineAvoidingRecent(D_80091BBC);
                } else {
                    Announcer_QueueLineAvoidingRecent(D_80091BCC);
                }
            } else {
                if (D_800D2652 != 0) {
                    Announcer_QueueLineAvoidingRecent(D_80091BBC);
                } else {
                    Announcer_QueueLineAvoidingRecent(D_80091BCC);
                }
            }
            if (D_800D1B88[0] == 0) {} // FAKE
            break;
    }
end:
    if (D_800D2652 != 0 && ((u8 *)D_800D1B70)[US_JP(0x9C4, 0x964)] == 1 && D_80091AB8 == 0) {
        Audio_QueueDelay(200);
        Audio_QueueCommand(0x215E);
        Audio_QueueDelay(10);
        Audio_QueueCommand(0x215F);
        D_80091AB8 = 1;
    } else if (D_800D2652 != 0 && ((u8 *)D_800D1B70)[US_JP(0x9C4, 0x964)] == 2 && D_80091ABC == 0) {
        Audio_QueueDelay(200);
        Audio_QueueCommand(0x2162);
        Audio_QueueDelay(10);
        Audio_QueueCommand(0x2163);
        D_80091ABC = 1;
    } else if (D_800D2652 != 0 && ((u8 *)D_800D1B70)[US_JP(0x9C4, 0x964)] == 3 && D_80091AC0 == 0) {
        Audio_QueueDelay(200);
        Audio_QueueCommand(0x2160);
        Audio_QueueDelay(10);
        Audio_QueueCommand(0x2161);
        D_80091AC0 = 1;
    }
    if (D_800D2652 != 0) {
        if (AudioThread_NextRandom() % 15 == 1 && D_800D2638 >= 3) {
            Audio_QueueDelay(200);
            Announcer_QueueLineAvoidingRecent(D_80091BDC);
            Audio_QueueDelay(10);
            if (D_800D2651 == 8) {
                Announcer_QueueLineAvoidingRecent(D_80091C00);
            } else {
                Announcer_QueueLineAvoidingRecent(D_80091BEC);
            }
        }
    }
done:
    Audio_QueueDelay(0x258);
    Audio_QueueCommand(0x20000000);
}


void Audio_ResetQueueAndBitmap(void) {
    s32 i;
    for (i = 0; i < 10; i++) {
        gAudioCommandQueue[i] = 0;
    }
    D_80091A24 = 0;
    D_80091A28 = 0;
    for (i = 0; i < 32; i++) {
        D_800D2660[i] = 0;
    }
}

extern void Audio_ResetQueueAndBitmap(void);
extern u8 D_80091AF4, D_800D1B68[], D_800D26AA[], D_800D262E[], D_800D1B66[], D_800D1ACC[], D_800D1B6A[], D_800D1B6C[], D_800D1B6E[];
extern u8 D_800D2680[2][12], D_800D26AC[], D_800D26AE[], D_800D2698[], D_800D269A[], D_800D269C[], D_800D2648[], D_800D269E[];
extern u8 D_800D1B5E[], D_800D1B60[], D_800D1B62[], D_800D1B64[], D_800D1ACE[], D_800D1AD0[], D_800D26A0[], D_800D26A2[], D_800D26A4[], D_800D26A6[], D_800D26A8[];
extern u8 D_800D2620[2][7];
extern u32 D_80091A2C;
extern u8 D_80091A34;
extern u8 D_80091AFC;
extern u8 D_80091B04;
extern s16 D_80091B10;
extern u32 D_80091A30;
extern u8 D_80091A40;
extern u8 D_80091AAC;
extern u8 D_800D1B3B;
extern u8 D_80091ACC;
extern u8 D_80091AB8;
extern u8 D_80091ABC;
extern u8 D_80091AC0;
extern u8 D_80091A50;
extern u8 D_80091A3C;
extern u8 D_80091A54;
extern u8 D_80091A58;
extern u8 D_80091A5C;
extern u8 D_80091A60;
extern u8 D_80091A64;
extern u8 D_80091A68;
extern u8 D_80091A6C;
extern u8 D_80091A70;
extern u8 D_80091A74;
extern u8 D_80091A78;
extern u8 D_80091A7C;
extern u8 D_80091AA0;
extern u8 D_80091AA4;
extern u8 D_80091AE8;
extern u8 D_80091AEC;
extern u8 D_80091AF0;
extern u8 D_80091A80;
extern u8 D_80091A44;
extern u8 D_80091AD4;
extern u8 D_80091AD8;
extern u8 D_80091ADC;
extern u8 D_80091AE0;
extern u8 D_80091AE4;
extern u8 D_80091A8C;
extern u8 D_80091A90;
extern u8 D_80091A94;
extern u8 D_80091A98;
extern u8 D_80091A9C;
extern u8 D_80091A84;
extern u8 D_80091A88;
extern u8 D_80091AB0;

/* Clears the announcer's queued lines, recent line history and per-battle state. */
void Announcer_Reset(void) {
    s32 i;
    s32 j;
    Audio_ResetQueueAndBitmap();
    D_80091A14 = 0;
    D_80091A34 = 0;
    D_800D2638 = 0;
    D_80091B08 = 0;
    D_80091B0C = 0;
    D_80091AFC = 0;
    D_80091B00 = 0;
    D_80091B04 = 0;
    D_80091B10 = 0;
    D_80091A30 = 0;
    D_80091A40 = 0;
    D_80091AAC = 0;
    D_800D1B3A = 0;
    D_800D1B3B = 0;
    D_80091ACC = 0;
    D_80091AB8 = 0;
    D_80091ABC = 0;
    D_80091AC0 = 0;
    D_80091A50 = 0;
    D_80091A3C = 0;
    D_80091A54 = 0;
    D_80091A58 = 0;
    D_80091A5C = 0;
    D_80091A60 = 0;
    D_80091A64 = 0;
    D_80091A68 = 0;
    D_80091A6C = 0;
    D_80091A70 = 0;
    D_80091A74 = 0;
    D_80091A78 = 0;
    D_80091A7C = 0;
    D_80091AA0 = 0;
    D_80091AA4 = 0;
    D_80091AF8 = 0;
    D_80091AE8 = 0;
    D_80091AEC = 0;
    D_80091AF0 = 0;
    D_80091A80 = 0;
    D_80091A44 = 0;
    D_80091AD0 = 0;
    D_80091AD4 = 0;
    D_80091AD8 = 0;
    D_80091ADC = 0;
    D_80091AE0 = 0;
    D_80091AE4 = 0;
    D_80091A8C = 0;
    D_80091A90 = 0;
    D_80091A94 = 0;
    D_80091A98 = 0;
    D_80091A9C = 0;
    D_80091A84 = 0;
    D_80091A88 = 0;
    D_80091AB0 = 0;
    D_80091AB4 = -1;
    D_80091AF4 = 0;
    for (i = 0; i < 2; i++) {
        D_800D1B90[i] = 0;
        D_800D2698[i] = 0;
        D_800D269A[i] = 0;
        D_800D269C[i] = 0;
        D_800D2648[i] = 0;
        D_800D269E[i] = 0;
        D_800D1B5E[i] = 0;
        D_800D1B60[i] = 0;
        D_800D1B62[i] = 0;
        D_800D1B64[i] = 0;
        D_800D1ACE[i] = 0;
        D_800D1AD0[i] = 0;
        D_800D26A0[i] = 0;
        D_800D26A2[i] = 0;
        D_800D26A4[i] = 0;
        D_800D26A6[i] = 0;
        D_800D26A8[i] = 0;
        D_800D26AA[i] = 0;
        D_800D262E[i] = 0;
        D_800D1B66[i] = 0;
        D_800D1B68[i] = 0;
        D_800D1B6C[i] = 0;
        D_800D1B6A[i] = 0;
        D_800D1ACC[i] = 0;
        D_800D1B6E[i] = 0;
        D_800D26AC[i] = 0;
        D_800D26AE[i] = 0;
        gAudioHistorySelection.active_slot[i] = 0;
        for (j = 0; j < 12U; j++) {
            D_800D2680[i][j] = 0;
        }
        for (j = 0; j < 7; j++) {
            D_800D2620[i][j] = 7;
        }
    }
    D_80091A2C = 0;
    for (i = 0; i < 10; i++) {
        gAudioQueuedState.event_queue[i] = 0;
    }
}

/* Stores the battle audio category `arg0` and request `arg1` that Audio_StartModeChange receives for audio mode 8 (battle) in D_800D2650[0]/[1]; [3] = mode-table value D_80090BA0 and [2] = (D_80090BA0 == 1); clears [4] and the word at +8.
 * The category comes from func_8006A51C (rule set to category, //@src/6AA80.c) and the request is the battle index. Commentary code reads [2] (D_800D2652) to choose between candidate lists and [1] (D_800D2651).
 * Called only by Audio_StartModeChange (//@src/26CC0.c). */
void Announcer_SetBattleCategory(s32 arg0, s32 arg1) { D_800D2650[0] = arg0; D_800D2650[1] = arg1; D_800D2650[3] = D_80090BA0; if (D_80090BA0 == 1) D_800D2650[2] = 1; else D_800D2650[2] = 0; D_800D2650[4] = 0; ((unk_D_800D2650 *)D_800D2650)->unk_08 = 0; }

/* Turns the announcer's queued lines on or off; set from the saved options at boot. */
void Announcer_SetEnabled(s32 arg0) {
    if (arg0 != 0) {
        D_80091A0C = 1;
        return;
    }
    D_80091A0C = 0;
}

/* Turns the announcer on or off for the current scene; Audio_QueueCommand only queues lines while
 * both this and Announcer_SetEnabled are on. */
void Announcer_SetActive(s32 arg0) {
    if (arg0 != 0) {
        D_80091A10 = 1;
        return;
    }
    D_80091A10 = 0;
}

/* Points the announcer at the battle state arg0: both sides' rosters and their per-side metadata. */
void Announcer_AttachBattleState(AudioBattleState *arg0) {
    extern BattleMetadata84 D_800D1BEC[];

    D_800D1B70 = arg0;
    D_800D1B78[0] = (u8 *)D_800D1B70;
    D_800D1B78[1] = (u8 *)(D_800D1B70 + 1);
    D_800D1B98[0] = ((AudioRoster *)D_800D1B78[0])->metadata;
    D_800D1BEC[0] = ((AudioRoster *)D_800D1B78[1])->metadata;
    D_800D1B80[0] = (u8 *)D_800D1B98;
    D_800D1B80[1] = (u8 *)D_800D1BEC;
    D_800D1C40[0] = (u8 *)&((AudioRoster *)D_800D1B78[0])->metadata;
    D_800D1C40[1] = (u8 *)&((AudioRoster *)D_800D1B78[1])->metadata;
    D_800D1C48[0] = D_800D1B70[0];
    D_800D2128[0] = D_800D1B70[1];
    D_800D2608[0] = (u8 *)D_800D1C48;
    D_800D2608[1] = (u8 *)D_800D2128;
    if (D_800D1B78[0][18] != 0 || D_800D1B78[1][18] != 0) {
        func_8002AAD0(1);
    } else {
        func_8002AAD0(0);
    }
}
/**
 * Stores arg0 in D_800D2630. No reader of D_800D2630 found.
 * No caller in code or data found statically.
 */
void func_8002A9C0(s32 arg0) {
    D_800D2630 = arg0;
}

/**
 * Stores arg0 in D_800D2634. No reader of D_800D2634 found.
 * No caller in code or data found statically.
 */
void func_8002A9CC(s32 arg0) {
    D_800D2634 = arg0;
}

/* Prints each side's selected move, Pokemon and moves with osSyncPrintf. Has no callers. */
void Announcer_DebugPrintParties(void) {
    s32 i;
    for (i = 0; i < 2; i++) {
        osSyncPrintf("party[%d]", i);
        osSyncPrintf("   select_waza = %d\n", D_800D1B78[i][1]);
        osSyncPrintf("   mons = %d\n", D_800D1B80[i][0]);
        osSyncPrintf("   waza = %d\n", D_800D1B80[i][3]);
        osSyncPrintf("   waza = %d\n", D_800D1B80[i][4]);
    }
}

/* Sets D_80091A18 to 1 when `arg0` is nonzero, else 0. Announcer_AttachBattleState and Announcer_UpdateBattleState pass whether roster byte 0x12 of either side is set.
 * While it is on, Announcer_UpdateBattleState counts each side's living Pokemon with Party_CountLivingGroupMembers, which counts only the group (roster entries below or from byte 3) that holds the active member, and the remaining-Pokemon lines (0x2130/0x2131/0x2138/0x2139) are skipped.
 * Which battle setup sets roster byte 0x12 (a side split between two players) is inferred, not observed.
 * pj64: in a 1P vs COM Poke Cup battle a0 was 0 from both callers and roster byte 0x12 was clear on both sides; a nonzero a0 was never observed, so the purpose of D_80091A18 is not named. */
void func_8002AAD0(u8 arg0) {
    if (arg0) {
        D_80091A18 = 1;
        return;
    }
    D_80091A18 = 0;
}

extern BattleMetadata84 D_800D1BEC[];
extern const u8 D_80091BA0[], D_80091BB0[];
/* Refreshes the announcer's view of the active Pokemon and HP of both sides; with arg0 set it starts
 * a new battle, otherwise it also comments on the situation. */
void Announcer_UpdateBattleState(s32 arg0) {
 s32 i;
 u32 *counter;
 s32 j;
 if (arg0) {
  Audio_PlayCue(0);
  D_80091A1C = 1;
  D_80091A20 = 0;
  D_80091A34 = 0;
  gAudioHistorySelection.active_slot[0] = D_800D1B78[0][10];
  gAudioHistorySelection.active_slot[1] = D_800D1B7C[10];
  D_800D1B88[0] = &((AudioRoster *)D_800D1B78[0])->members[D_800D1B78[0][10]].member;
  D_800D1B88[1] = &((AudioRoster *)D_800D1B7C)->members[D_800D1B7C[10]].member;
  D_800D1B98[0] = ((AudioRoster *)D_800D1B78[0])->metadata;
  D_800D1BEC[0] = ((AudioRoster *)D_800D1B7C)->metadata;
  D_800D1C48[0] = D_800D1B70[0];
  D_800D2128[0] = D_800D1B70[1];
  D_800D262E[0] = ((u8 *)D_800D1B88[0])[1];
  D_800D262E[1] = ((u8 *)D_800D1B88[1])[1];
  D_800D2610[0] = D_800D1B88[0]->unk26;
  D_800D2610[1] = D_800D1B88[1]->unk26;
  counter = &D_800D2638;
  if (*counter == 0) {
   D_800D2618[0] = D_800D1B88[0]->unk28;
   D_800D2618[1] = D_800D1B88[1]->unk28;
   if (D_800D1B78[0][18] || D_800D1B7C[18]) func_8002AAD0(1);
   else func_8002AAD0(0);
  }
  D_800D26AC[0] = D_800D1B78[0][9];
  D_800D26AC[1] = D_800D1B7C[9];
  if (*(u8 *)&D_80091A18) {
   D_800D26AE[0] = Party_CountLivingGroupMembers(D_800D1B78[0]);
   D_800D26AE[1] = Party_CountLivingGroupMembers(D_800D1B7C);
  }
  if (((u8 *)D_800D1B70)[US_JP(0x9C4, 0x964)] == 1) Audio_PlayBattleSfx(27,0,0);
  else if (((u8 *)D_800D1B70)[US_JP(0x9C4, 0x964)] == 3) Audio_PlayBattleSfx(28,0,0);
  else Audio_PlayBattleSfx(0,0,0);
  Announcer_CommentOnSituation();
  D_800D2618[0] = D_800D1B88[0]->unk26;
  D_800D2618[1] = D_800D1B88[1]->unk26;
  for (i=0;i<7;i++) D_800D2620[0][i]=D_800D1B80[0][30+i];
  for (i=0;i<7;i++) D_800D2620[1][i]=D_800D1B80[1][30+i];
  D_80091AEC = 0;
 } else {
  D_80091A1C = 0;
  D_80091A20 = 0;
  D_80091A34 = 0;
  D_80091A38 = 0;
  D_80091ACC = 0;
  D_80091AC8 = 0;
  D_80091A4C = 0;
  D_80091A48 = 0;
  D_80091B10 = 0;
  D_80091AAC = 0;
  D_80091A50 = 0;
  D_80091A7C = 0;
  D_80091A3C = 0;
  D_80091A84 = 0;
  D_80091A88 = 0;
  D_80091AA0 = 0;
  D_80091AA4 = 0;
  D_80091AF8 = 0;
  D_80091A8C = 0;
  D_80091A80 = 0;
  D_80091A90 = 0;
  D_80091AD0 = 0;
  D_80091AD4 = 0;
  D_80091AD8 = 0;
  D_80091ADC = 0;
  D_80091AE0 = 0;
  D_80091AE4 = 0;
  D_80091AB0 = 0;
  D_80091AB4 = -1;
  D_80091AE8 = 0;
  D_80091AF0 = 0;
  D_80091AF4 = 0;
  Audio_StopBattleSfx(0,0);
  Audio_ClearCommandQueue();
  if (D_80091A14 && !AudioThread_GetSamplePosUntilEnd(4,1,0)) {
   if (D_800D1B88[0]->unk26 && D_800D1B88[1]->unk26) {
    if (AudioThread_NextRandom()%3 == 1) {
     Audio_QueueDelay(5);
     Announcer_QueueLineAvoidingRecent(D_80091BA0);
    }
   } else {
    Audio_QueueDelay(5);
    Announcer_QueueLineAvoidingRecent(D_80091BB0);
   }
  }
  counter = &D_800D2638;
  (*counter)++;
  for (j=0;j!=2;j++) {
   D_800D2640[j]++;
   if (D_800D1B5E[j]) D_800D1B5E[j]--;
   if (D_800D1B60[j]) D_800D1B60[j]--;
   if (D_800D1B62[j]>=3) D_800D1B62[j]=2;
   if (D_800D1B62[j]) D_800D1B62[j]--;
   if (D_800D1B64[j]) D_800D1B64[j]--;
   if (D_800D26A6[j]) D_800D26A6[j]--;
   if (D_800D26A8[j]) D_800D26A8[j]--;
   if (D_800D1B66[j] && D_800D1B66[j]<126) D_800D1B66[j]++;
   if (D_800D1B68[j]) D_800D1B68[j]--;
   D_800D26AA[j]=0;
   D_800D1ACC[j]=0;
  }
 }
}
/**
 * Resets the battle audio state (Announcer_Reset) and calls Audio_StopBattleSfx(0, 0). Runs first in Audio_FadeOutAll, which then queues audio commands 0x83000000-0x83040000 with arg0 * 3 as their value.
 * Called by Audio_FadeOutAll (//@src/26850.c).
 */
void func_8002B1A0(void) { Announcer_Reset(); Audio_StopBattleSfx(0, 0); }

/* mkdraft:Announcer_PlayBattleOpening begin */


/* Queues the announcer's opening line(s) for battle category D_80090B94 and request D_80090B98 and sets D_80091A14: request 0x28 gives only 0x3117 ("Are you ready? This battle is for eager people..."); for categories outside 10-15, request 10/11 first queue 0x310C ("This free battle is about to get underway!") / 0x3116 ("The competition has just started here at the event battle site.") and categories 16/17 end with 0x3115 / 0x3114 ("...rules that have been created by the competitors."); otherwise the line is D_80091900[func_800265B0(category, request)].
 * Line texts: SUBTITLE_ANNOUNCER_<id> in the PC port's translation/port.csv. Called when the battle engine's first turn starts. */
void Announcer_PlayBattleOpening(void) {
    s32 index;
    s32 sel;

    D_80091A14 = 1;
    if (D_80090B98 == 0x28) {
        Audio_QueueCommand(0x3117);
        return;
    }
    if ((D_80090B94 < 0xA) || (D_80090B94 >= 0x10)) {
        if (D_80090B98 == 0xA) {
            Audio_QueueCommand(0x310C);
            Audio_QueueDelay(6);
        } else if (D_80090B98 == 0xB) {
            Audio_QueueCommand(0x3116);
            Audio_QueueDelay(6);
        }
        if (D_80090B94 == 0x10) {
            Audio_QueueCommand(0x3115);
            return;
        }
        if (D_80090B94 == 0x11) {
            Audio_QueueCommand(0x3114);
            return;
        }
    }
    sel = D_80090B98;
    if ((D_80090B98 == 0xB) && ((D_80090B94 < 0xA) || (D_80090B94 >= 0x10))) {
        sel = 0xA;
    }
    index = func_800265B0(D_80090B94, sel);
    if (index < 0) {
        index = 0;
    }
    Audio_QueueCommand(D_80091900[index]);
}
/* mkdraft:Announcer_PlayBattleOpening end */
/* Battle end: plays battle sounds 70 and 3 and song 38 (sound 70 and the song are skipped when
 * D_80090B94 is 19), then queues announcer line 0x20A6, or one of 0x20A7-0x20AA for some
 * D_80090B94/D_80090B98 combinations when D_800D1B78[0][9] is set. Battle animation command 105
 * calls it (Announcer_CommentOnTimeUp is command 104). The two mode dispatch tables are shared with
 * the original loaded rodata. */
void Announcer_CommentOnBattleEnd(void) {
    D_80091A18 = 0;
    if (D_80090B94 != 19) {
        Audio_PlayBattleSfx(70, 0, 0);
    }
    Audio_PlayBattleSfx(3, 0, 0);
    if (D_80090B94 != 19) {
        Audio_PlayMusic(38);
    }
    if (D_800D1B78[0][9] != 0) {
        switch (D_80090B94) {
        case 14:
            Audio_QueueCommand(8362);
            return;
        case 12:
            Audio_QueueCommand(8361);
            return;
        case 13:
            Audio_QueueCommand(8360);
            return;
        case 10:
            switch (D_80090B98) {
            case 1: case 4: case 7: case 10: case 12: case 13: case 17: case 20: case 23:
                Audio_QueueCommand(8360);
                return;
            }
            break;
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9:
            if (D_80090B98 == 8) {
                Audio_QueueCommand(8359);
                return;
            }
            break;
        }
    }
    Audio_QueueCommand(8358);
}
/* Clears D_80091A18, refreshes the announcer battle state (Announcer_UpdateBattleState(0)), plays jingle 3 and queues line 0x2226 ("Time's up! The battle is over!").
 * Battle animation command 104 calls it (//@src/fragments/battle_engine/fragment79_381170.c) where command 105 calls Announcer_CommentOnBattleEnd. */
void Announcer_CommentOnTimeUp(void) {
    D_80091A18 = 0;
    Announcer_UpdateBattleState(0);
    Audio_PlayBattleSfx(3, 0, 0);
    Audio_QueueCommand(0x2226);
}

/* Stores the battle timer's elapsed value `arg0` and limit `arg1` (words +0xE and +0x10 of D_8419A008, passed by BattleThread_RequestTurnChoices in //@src/fragments/battle_engine/fragment79_3A4250.c) in D_80091B08/D_80091B0C.
 * Announcer_CommentOnSituation queues 0x2223 ("There's still plenty of time."), 0x2224 ("We've still got half the time left.") and 0x2225 ("We're almost out of time!") once each when elapsed / limit is in 0.1-0.3, 0.5-0.55 and 0.85-0.98. */
void Announcer_SetBattleTimerProgress(s32 arg0, s32 arg1) {
    D_80091B08 = arg0;
    D_80091B0C = arg1;
}

void Audio_RequestSlot(u8 slot) {
    if (D_80091AC8 != 0) {
        if (D_800D1B3B == 0)
        {
            Audio_QueueCommand(0x2028);
        }
        if (D_800D2640[slot] < 2U) {
            D_800D269E[slot] = 1;
        }
    } else {
        if (D_800D2640[slot] < 2U) {
            if (*(D_800D269E + slot) != 0) {
                if (D_800D1B3B == 0) {
                    Announcer_QueueLineAvoidingRecent(D_80091F00);
                }
            } else if (D_800D1B3B == 0) {
                Announcer_QueueLineAvoidingRecent(D_80091EF8);
            }
            *(D_800D269E + slot) = 1;
        } else if (D_800D1B3B == 0) {
            Announcer_QueueLineAvoidingRecent(D_80091EEC);
        }
    }
    D_80091AC8 = 1;
}


u32 AudioThread_NextRandom(void);

/* Comments on side arg0 sending out species arg1 (Unown forms and Pikachu variants map to their
 * base species), noting whether it is the Pokemon's first appearance. */
void Announcer_CommentOnSendOut(u8 arg0, u32 arg1) {
    u8 first_visit;
    u8 roster_kind;
    u8 active_index;
    u8 roster_changed;
    s32 i;

    first_visit = 0;
    roster_changed = 0;
    if (arg0 < 2) {
        if (arg1 == 300 || arg1 == 279) {
            arg1 = 25;
        }
        if (arg1 >= 254 && arg1 < 279) {
            arg1 = 201;
        }
        D_800D2640[arg0] = 0;
        if (D_800D2680[arg0][D_800D1B78[arg0][10]] == 0) {
            first_visit = 1;
            D_800D2680[arg0][D_800D1B78[arg0][10]] = 1;
        }
        active_index = D_800D1B78[arg0][10];
        gAudioHistorySelection.active_slot[arg0] = active_index;
        D_800D1B88[arg0] = (unk_D_800D1B88 *)&((AudioRoster *)D_800D1B78[arg0])->members[active_index];
        D_800D1B98[arg0] = ((AudioRoster *)D_800D1B78[arg0])->metadata;
        if (D_800D1B78[arg0][10] < D_800D1B78[arg0][3]) {
            roster_kind = 0;
        } else {
            roster_kind = 1;
        }
        if (roster_kind != D_800D2648[arg0] && D_800D2638 != 0) {
            roster_changed = 1;
        }
        D_800D2648[arg0] = roster_kind;
        for (i = 0; i < 7; i++) {
            D_800D2620[arg0][i] = D_800D1B80[arg0][i + 30];
        }
        if (D_800D2638 != 0) {
            D_800D2618[arg0] = D_800D1B88[arg0]->unk26;
            D_800D2610[arg0] = D_800D1B88[arg0]->unk26;
            D_80091A38 = 0;
            D_800D1B66[arg0] = 0;
            D_800D1B68[arg0] = 0;
            arg1--;
            if (first_visit != 0) {
                D_800D1B3A = 1;
                Audio_QueueCommand(arg1 + 12608);
                if ((f32)(u32)D_800D1B88[arg0]->unk00[29] <= (f32)(u32)D_800D1B88[arg0 ^ 1]->unk00[29] * 1.2f) {
                    D_800D2698[arg0] = 0;
                }
            } else {
                if (D_80091AEC != 0) {
                    Announcer_QueueLineAvoidingRecent(D_80091F18);
                } else {
                    if ((D_800D1B88[arg0]->unk00[36] & 0x20) || (D_800D1B88[arg0]->unk00[36] & 7)) {
                        Announcer_QueueLineAvoidingRecent(D_80091F6C);
                    } else {
                        Announcer_QueueLineAvoidingRecent(D_80091F58);
                    }
                }
            }
            if (roster_changed != 0) {
                Audio_QueueDelay(5);
                Announcer_QueueLineAvoidingRecent(D_80091F08);
            }
            Audio_QueueDelay(5);
            if (D_800D2608[arg0][9] == 1 && (u8)D_80091A18 == 0) {
                Announcer_QueueLineAvoidingRecent(D_80091F20);
            } else {
                if (D_800D1B88[arg0]->unk00[36] & 0x20) {
                    Announcer_QueueLineAvoidingRecent(D_80091F28);
                } else if (D_800D1B88[arg0]->unk00[36] & 7) {
                    Announcer_QueueLineAvoidingRecent(D_80091F30);
                    D_800D1B66[arg0] = 1;
                } else if (D_800D1B88[arg0]->unk00[36] & 8) {
                    Audio_QueueCommand(8368);
                } else if (D_800D1B88[arg0]->unk00[36] & 0x10) {
                    Audio_QueueCommand(8369);
                } else {
                    if ((f32)(u32)D_800D1B88[arg0]->unk26 <
                        ((f32)(u32)D_800D1B88[arg0]->unk28) * 0.2f) {
                        Announcer_QueueLineAvoidingRecent(D_80091F38);
                    } else if (!(D_800D1B88[arg0]->unk00[36] & 0x7F)) {
                        if (D_800D1B6C[arg0] != 0 && D_800D1B6C[arg0 ^ 1] == 0 && D_80091A44 == 0) {
                            Audio_QueueCommand(8687);
                        } else {
                            if (D_800D1B3A != 0 &&
                                (f32)(u32)D_800D1B88[arg0 ^ 1]->unk00[29] * 1.2f <
                                (f32)(u32)D_800D1B88[arg0]->unk00[29]) {
                                if (D_800D2698[arg0] == 0) {
                                    Audio_QueueCommand(8374);
                                    D_800D2698[arg0] = 1;
                                } else {
                                    Announcer_QueueLineAvoidingRecent(D_80091F48);
                                }
                            } else {
                                if (D_80091AEC != 0) {
                                    if (!(AudioThread_NextRandom() & 1)) {
                                        Audio_QueueCommand(8388);
                                    }
                                } else {
                                    if (D_800D269A[arg0] != 0) {
                                        Announcer_QueueLineAvoidingRecent(D_80091F50);
                                    } else {
                                        if (D_800D1B78[arg0][9] + 2 == D_800D1B78[arg0 ^ 1][9] &&
                                            D_800D1B3A != 0 &&
                                            D_800D269C[arg0] == 0 &&
                                            (u8)D_80091A18 == 0 &&
                                            D_800D1B78[arg0][8] == D_800D1B78[arg0 ^ 1][8]) {
                                            Audio_QueueCommand(8377);
                                            D_800D269C[arg0] = 1;
                                        } else {
                                            if ((f32)(u32)D_800D1B88[arg0 ^ 1]->unk26 <
                                                ((f32)(u32)D_800D1B88[arg0]->unk28) * 0.1f &&
                                                D_800D1B88[arg0 ^ 1]->unk26 > 0) {
                                                Announcer_QueueLineAvoidingRecent(D_80091F40);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            D_800D269A[arg0] = 0;
            D_800D1B5E[arg0] = 0;
            D_800D1B60[arg0] = 0;
            D_800D1B62[arg0] = 0;
            D_800D1B64[arg0] = 0;
            D_800D1ACE[arg0] = 0;
            D_800D1AD0[arg0] = 0;
            D_800D26A0[arg0] = 0;
            D_800D26A2[arg0] = 0;
            D_800D26A4[arg0] = 0;
            D_800D26A6[arg0] = 0;
            D_800D26A8[arg0] = 0;
            D_800D26AA[arg0] = 0;
            D_800D1B6A[arg0] = 0;
            if (D_80091A44 == 0) {
                D_800D1B6C[arg0] = 0;
            }
            D_800D1B6E[arg0] = 0;
            D_800D1ACC[arg0] = 0;
            D_800D262E[arg0] = D_800D1B88[arg0]->unk00[1];
            D_80091AEC = 0;
            D_80091AD0 = 0;
            D_80091A44 = 0;
            D_80091A84 = 0;
            D_80091A88 = 0;
            D_80091AF4 = 0;
        }
    }
}

extern u8 D_80091AD0, D_80091AD4, D_80091AD8, D_80091ADC, D_80091AE0, D_80091AE8;
extern u8 D_800D1ACC[], D_800D1B6A[], D_800D1B6C[], D_800D269A[];
extern s32 D_800D2618[];
extern u8 D_80091EA8[], D_80091EB8[], D_80091EC4[], D_80091ECC[], D_80091ED4[], D_80091EDC[], D_80091EE4[];

/* Battle message 111 (a Pokemon fainted): marks side arg0's Pokemon as fainted and queues the matching
 * announcer line (double KO, Destiny Bond, one-hit KO, last Pokemon down, ...). */
void Announcer_CommentOnFaint(u8 arg0) {
    D_800D1B3B = 1;
    D_800D1B6C[arg0] = 0;
    if (D_80091AD4 != 0) {
        if (D_80091AD0 == 0) {
            Announcer_QueueLineAvoidingRecent(D_80091EA8);
        } else {
            Audio_QueueCommand(8414);
        }
    } else if (D_80091AD0 != 0) {
        if (D_80091AD8 != 0) {
            Audio_QueueCommand(8412);
        } else {
            Announcer_QueueLineAvoidingRecent(D_80091EDC);
        }
    } else if (D_80091ADC != 0) {
        Audio_QueueCommand(8411);
    } else if (D_800D2638 < 2U &&
            arg0 + 1 != D_80091AE8 &&
            D_800D1B78[arg0][1] != 174 &&
            D_800D1B80[arg0][1] != 8 &&
            D_800D1B80[arg0][2] != 8) {
        Announcer_QueueLineAvoidingRecent(D_80091ECC);
    } else {
        if ((u8)D_80091A18 == 0 &&
            D_800D1B78[arg0][9] == 0 &&
            D_800D1B78[arg0][8] >= 2 &&
            D_800D1B78[arg0 ^ 1][9] != 0 &&
            D_800D1ACC[arg0] == 0 &&
            D_80091AE8 == 0) {
            Audio_QueueDelay(70);
            Announcer_QueueLineAvoidingRecent(D_80091EE4);
        } else if ((u8)D_80091A18 != 0 &&
            Party_CountLivingGroupMembers(D_800D1B78[arg0]) == 0 &&
            Party_CountLivingGroupMembers(D_800D1B78[arg0 ^ 1]) > 0 &&
            D_800D1ACC[arg0] == 0 &&
            D_80091AE8 == 0) {
            Audio_QueueDelay(70);
            Audio_QueueCommand(8417);
        } else {
            if (D_800D2618[arg0] >= (s32)D_800D1B88[arg0]->unk28) {
                if (D_80091AE8 == 0 &&
                    D_800D1B6A[arg0] == 0 &&
                    D_800D1B78[arg0][1] != 174 &&
                    D_800D1B80[arg0][1] != 8 &&
                    D_800D1B80[arg0][2] != 8) {
                    D_800D269A[arg0] = 1;
                    if ((f32)(u32)D_800D1B88[arg0]->unk00[29] * 1.2f < (f32)(u32)D_800D1B88[arg0 ^ 1]->unk00[29]) {
                        Announcer_QueueLineAvoidingRecent(D_80091EC4);
                    } else {
                        Announcer_QueueLineAvoidingRecent(D_80091EB8);
                    }
                } else {
                    Announcer_QueueLineAvoidingRecent(D_80091EA8);
                }
            } else if ((u32)D_800D2640[arg0] >= 13U) {
                if (D_80091AE8 == 0) {
                    if (D_80091AE0 != 0) {
                        Audio_QueueCommand(8408);
                    } else {
                        Announcer_QueueLineAvoidingRecent(D_80091ED4);
                    }
                } else {
                    Announcer_QueueLineAvoidingRecent(D_80091EA8);
                }
            } else {
                Announcer_QueueLineAvoidingRecent(D_80091EA8);
            }
        }
    }
    D_80091AD0++;
}

/* Appends battle event id `arg0` to gAudioQueuedState.event_queue (10 slots; when full the last slot is overwritten).
 * Announcer_CommentOnTurnResult switches on the queued ids to pick commentary. BattleAnnouncer_DispatchTextId (//@src/fragments/battle_engine/fragment79_3A4250.c) sends the events that have no dedicated announcer call (send-out, removal). */
void Announcer_QueueTurnEvent(unsigned short arg0)
{
  gAudioQueuedState.event_queue[D_80091A2C] = arg0;
  D_80091A2C = D_80091A2C + 1;
  if (((u32) D_80091A2C) >= 10U)
  {
    D_80091A2C = D_80091A2C - 1;
  }
}

extern u8 D_80091A48, D_80091A4C, D_80091A50, D_80091A54, D_80091A58, D_80091A5C, D_80091A60;
extern u8 D_80091A64, D_80091A68, D_80091A6C, D_80091A80, D_80091A8C, D_80091A90, D_80091A94;
extern u8 D_80091A98, D_80091A9C, D_80091AA0, D_80091AA4, D_80091AAC, D_80091ACC, D_80091AE4;
extern u8 D_80091AF0, D_80091AF8, D_80091AFC, D_80091B00, D_80091B04, D_800D1AD2;
// Commentary candidate lists passed to Announcer_QueueLineAvoidingRecent.
extern u8 D_80091D68[], D_80091D78[], D_80091D80[], D_80091D88[], D_80091D98[], D_80091DA8[];
extern u8 D_80091DC4[], D_80091DD0[], D_80091DDC[], D_80091DE4[], D_80091DF4[], D_80091DFC[];
extern u8 D_80091E04[], D_80091E0C[], D_80091E18[], D_80091E20[], D_80091E28[], D_80091E30[];
extern u8 D_80091E38[], D_80091E40[], D_80091E48[], D_80091E50[], D_80091E58[], D_80091E60[];
extern u8 D_80091E68[], D_80091E70[], D_80091E78[], D_80091E80[], D_80091E88[], D_80091E90[];
extern u8 D_80091E98[], D_80091F64[], D_80091F78[], D_80091F80[], D_80091F88[], D_80091F90[];
extern u8 D_80091F98[], D_80091FA0[], D_80091FA8[], D_80091FB0[], D_80091FB8[], D_80091FC0[];
extern u8 D_80091FC8[], D_80091FD0[], D_80091FD8[], D_80091FE0[], D_80091FE8[], D_80091FF0[];
extern u8 D_80091FF8[], D_80092000[], D_80092008[], D_80092010[], D_80092018[], D_80092020[];
extern u8 D_80092028[], D_80092030[], D_80092038[], D_80092040[], D_80092048[], D_80092050[];
extern u8 D_80092058[], D_80092060[], D_80092068[], D_80092070[], D_80092078[], D_80092080[];
extern u8 D_80092088[], D_80092090[], D_80092098[], D_800920A0[], D_800920A8[], D_800920B0[];
extern u8 D_800920B8[], D_800920C0[], D_800920C8[], D_800920D0[], D_800920D8[], D_800920E0[];
extern u8 D_800920E8[], D_800920F0[], D_800920F8[], D_80092100[];
void Audio_ClearCommandQueue(void);

/* After a battle message batch for side arg0: comments on stat changes, status conditions and other
 * move effects of the turn. */
void Announcer_CommentOnTurnResult(u8 arg0) {
    u32 i;
    u32 j;
    u8 raised_count;
    u8 lowered_count;
    u8 seen_event_41;
    u8 seen_event_37;
    u8 seen_event_68;
    u8 unused_62;
    u8 followup_kind;
    u8 check_stat_drops;
    s32 percent;

    seen_event_41 = 0;
    seen_event_37 = 0;
    seen_event_68 = 0;
    followup_kind = 0;
    check_stat_drops = 0;
    if (arg0 >= 2) {
        D_80091A2C = 0;
        return;
    }
    for (i = 0; i < D_80091A2C; i++) {
        switch (gAudioQueuedState.event_queue[i]) {
        case 30:
            Audio_QueueCommand(8649);
            Audio_PlayBattleSfx(2, 0, 0);
            break;
        case 31:
            D_800D2610[arg0] = (D_800D1B88[arg0])->unk26;
            Announcer_QueueLineAvoidingRecent(D_80091F78);
            break;
        case 32:
            if (D_800D26A6[arg0] == 0) {
                Announcer_QueueLineAvoidingRecent(D_80091E80);
            } else {
                Announcer_QueueLineAvoidingRecent(D_80091E88);
            }
            D_800D26A6[arg0] = 2;
            break;
        case 33:
            Audio_QueueCommand(8671);
            D_80091AF8 = 1;
            break;
        case 34:
            if ((D_80091A90 == 0) && (D_80091A94 == 0) && !(AudioThread_NextRandom() & 1)) {
                Announcer_QueueLineAvoidingRecent(D_80091F88);
            }
            D_80091A94 = 1;
            break;
        case 35:
            Announcer_QueueLineAvoidingRecent(D_80091F80);
            Audio_PlayBattleSfx(2, 0, 0);
            D_80091A90 = 1;
            break;
        case 36:
            if (D_800D1B5E[arg0] == 0) {
                Audio_QueueCommand(8636);
                D_800D1B5E[arg0] = 3;
            } else {
                Announcer_QueueLineAvoidingRecent(D_80092020);
                D_800D1B5E[arg0] = 3;
            }
            D_80091A4C = 1;
            Audio_PlayBattleSfx(2, 0, 0);
            break;
        case 37:
            seen_event_37 = 1;
            continue;
        case 38:
            D_80091AF0 = 1;
            D_800D2610[arg0] = D_800D1B88[arg0]->unk26;
            continue;
        case 40:
            if (D_80091A50 == 0) {
                switch (D_800D1C40[arg0][23]) {
                case 1:
                    Audio_QueueCommand(8685);
                    D_80091A50 = 1;
                    break;
                case 0:
                    if (D_80091A50 != 2) {
                        Audio_QueueCommand(8686);
                    }
                    D_80091A50 = 2;
                    D_80091AD4 = 1;
                    break;
                }
            }
            if (D_800D1B80[arg0][23] == 0) {
                Audio_PlayBattleSfx(2, 0, 0);
            }
            break;
        case 41:
            seen_event_41 = 1;
            continue;
        case 42:
            Audio_QueueCommand(8608);
            break;
        case 44:
            D_800D2610[arg0] = D_800D1B88[arg0]->unk26;
            if ((f32) D_800D1B88[arg0]->unk26 < ((f32) D_800D1B88[arg0]->unk28 * 0.2f)) {
                Announcer_QueueLineAvoidingRecent(D_80092018);
            }
            break;
        case 45:
            Audio_QueueCommand(8661);
            D_800D262E[0] = D_800D1B88[0]->unk00[1];
            D_800D262E[1] = D_800D1B88[1]->unk00[1];
            Audio_PlayBattleSfx(2, 0, 0);
            break;
        case 46:
            Audio_QueueCommand(8735);
            break;
        case 47:
            Audio_QueueCommand(8736);
            break;
        case 49:
            Audio_QueueCommand(8653);
            break;
        case 50:
            Audio_QueueCommand(8652);
            break;
        case 51:
            Announcer_QueueLineAvoidingRecent(D_80091F90);
            Audio_PlayBattleSfx(2, 0, 0);
            break;
        case 53:
            Announcer_QueueLineAvoidingRecent(D_80092028);
            D_80091A48 = 1;
            break;
        case 54:
            Audio_QueueCommand(8643);
            D_80091A48 = 1;
            break;
        case 55:
            Audio_QueueCommand(8640);
            break;
        case 56:
            D_80091AF0 = 1;
            D_800D2610[arg0] = (D_800D1B88[arg0])->unk26;
            Audio_ClearCommandQueue();
            break;
        case 57:
            Audio_QueueCommand(8666);
            Audio_PlayBattleSfx(2, 0, 0);
            break;
        case 58:
            Audio_QueueCommand(8674);
            D_80091AF8 = 3;
            break;
        case 59:
            if ((D_80091A90 == 0) && (D_80091A98 == 0) && !(AudioThread_NextRandom() & 1)) {
                Announcer_QueueLineAvoidingRecent(D_800920A0);
            }
            D_80091A98 = 1;
            break;
        case 60:
            Audio_QueueCommand(8683);
            break;
        case 61:
            Audio_QueueCommand(8631);
            Audio_PlayBattleSfx(2, 0, 0);
            break;
        case 62:
            Announcer_QueueLineAvoidingRecent(D_80091DF4);
            Audio_PlayBattleSfx(2, 0, 0);
            break;
        case 63:
            Audio_QueueCommand(8684);
            Audio_PlayBattleSfx(2, 0, 0);
            D_800D1B6C[0] = 1;
            D_800D1B6C[1] = 1;
            break;
        case 64:
            if (D_800D1ACE[arg0] == 0) {
                Audio_QueueCommand(8732);
                D_800D1ACE[arg0] = 1;
            }
            D_800D1B6A[arg0] = 1;
            D_800D2610[arg0] = D_800D1B88[arg0]->unk26;
            break;
        case 65:
            D_80091AA4 = 1;
            followup_kind = 5;
            break;
        case 66:
            if (D_80091ACC != 0) {
                Announcer_QueueLineAvoidingRecent(D_80092098);
            } else if ((D_800D1B78[0][9] < 2) && (D_800D1B78[1][9] < 2) && (((f32) D_800D1B88[0]->unk26 / (f32) D_800D1B88[0]->unk28) < 0.1f) && (((f32) D_800D1B88[1]->unk26 / (f32) D_800D1B88[1]->unk28) < 0.1f)) {
                Audio_QueueCommand(8622);
            } else if (D_800D26A2[arg0] == 0) {
                Announcer_QueueLineAvoidingRecent(D_80091FE0);
            } else {
                Announcer_QueueLineAvoidingRecent(D_80091FE8);
            }
            D_800D26A2[arg0] = 1;
            D_80091ACC = 1;
            break;
        case 67:
            Audio_QueueCommand(8639);
            break;
        case 68:
            seen_event_68 = 1;
            continue;
        case 70:
            Audio_QueueCommand(8654);
            Audio_PlayBattleSfx(2, 0, 0);
            D_800D2610[0] = D_800D1B88[0]->unk26;
            D_800D2610[1] = D_800D1B88[1]->unk26;
            break;
        case 71:
            Audio_QueueCommand(8737);
            break;
        case 72:
            switch (D_800D262E[arg0]) {
            case 74:
                Announcer_QueueLineAvoidingRecent(D_80092030);
                break;
            case 78:
                Announcer_QueueLineAvoidingRecent(D_80092038);
                break;
            case 79:
                Announcer_QueueLineAvoidingRecent(D_80092040);
                D_80091AA4 = 0;
                break;
            case 80:
                Announcer_QueueLineAvoidingRecent(D_80092048);
                break;
            case 83:
                Announcer_QueueLineAvoidingRecent(D_80092050);
                break;
            case 84:
                Announcer_QueueLineAvoidingRecent(D_80092058);
                D_80091AA0 = 0;
                break;
            case 109:
                Announcer_QueueLineAvoidingRecent(D_80092060);
                D_80091AA0 = 0;
                D_80091AA4 = 0;
                break;
            case 139:
                Announcer_QueueLineAvoidingRecent(D_80092068);
                D_800D1B6A[arg0] = 1;
                D_800D2610[arg0] = D_800D1B88[arg0]->unk26;
                break;
            case 173:
                Announcer_QueueLineAvoidingRecent(D_80092070);
                D_800D1B6A[arg0] = 1;
                D_800D2610[arg0] = D_800D1B88[arg0]->unk26;
                break;
            case 174:
                Announcer_QueueLineAvoidingRecent(D_80092078);
                D_800D1B6A[arg0] = 1;
                D_800D2610[arg0] = D_800D1B88[arg0]->unk26;
                break;
            case 150:
                Announcer_QueueLineAvoidingRecent(D_80092080);
                break;
            default:
                Audio_QueueCommand(8689);
                break;
            }
            break;
        case 73:
            Audio_QueueCommand(8682);
            break;
        case 74:
            if (D_80091A88 == 0) {
                Audio_QueueCommand(8591);
                D_80091A88 = 1;
            }
            break;
        case 75:
            Audio_QueueCommand(8589);
            break;
        case 76:
            Audio_QueueCommand(8590);
            break;
        case 77:
            Audio_QueueCommand(8571);
            D_800D26A2[arg0] = 0;
            D_80091AA4 = 0;
            Audio_PlayBattleSfx(2, 0, 0);
            continue;
        case 78:
        case 79:
            Audio_QueueCommand(8573);
            D_800D1B66[arg0] = 1;
            D_800D1B6A[arg0] = 1;
            D_800D2610[arg0] = D_800D1B88[arg0]->unk26;
            break;
        case 80:
            if (D_80091A80 != 0) {
                Audio_QueueCommand(8720);
            } else {
                Audio_QueueCommand(8572);
            }
            D_800D1B6A[arg0] = 1;
            D_800D2610[arg0] = D_800D1B88[arg0]->unk26;
            break;
        case 81:
            Audio_QueueCommand(8640);
            break;
        case 82:
            Audio_QueueCommand(8607);
            break;
        case 83:
            D_80091A8C = 1;
            continue;
        case 84:
            if (D_80091ACC != 0) {
                Announcer_QueueLineAvoidingRecent(D_80092098);
            } else if ((D_800D1B78[0][9] < 2) && (D_800D1B78[1][9] < 2) && (((f32) D_800D1B88[0]->unk26 / (f32) D_800D1B88[0]->unk28) < 0.1f) && (((f32) D_800D1B88[1]->unk26 / (f32) D_800D1B88[1]->unk28) < 0.1f)) {
                Audio_QueueCommand(8622);
            } else if (D_800D26A4[arg0] == 0) {
                Audio_QueueCommand(8617);
            } else {
                Announcer_QueueLineAvoidingRecent(D_80091FC8);
            }
            D_800D26A4[arg0] = 1;
            D_80091ACC = 1;
            continue;
        case 85:
        case 86:
            if (D_800D26A8[arg0] == 0) {
                if (D_800D1AD2 == 15) {
                    Announcer_QueueLineAvoidingRecent(D_80091E40);
                } else {
                    Announcer_QueueLineAvoidingRecent(D_80091E30);
                }
            } else {
                if (D_800D1AD2 == 15) {
                    Announcer_QueueLineAvoidingRecent(D_80091E48);
                } else {
                    Announcer_QueueLineAvoidingRecent(D_80091E38);
                }
                D_800D26AA[arg0] = 1;
            }
            D_800D26A8[arg0] = 2;
            break;
        case 87:
            if (D_800D26A8[arg0] == 0) {
                // FAKE: 15U on the three compares below lets IDO hold 15 in a register for this case; diff score 115 without it.
                if (D_800D1AD2 == 15U) {
                    Announcer_QueueLineAvoidingRecent(D_80091E40);
                    D_800D26A8[arg0] = 2;
                } else if (D_800D1B78[arg0 ^ 1][1] == 73) {
                    // FAKE: the multiply by 0 keeps 15 in $a1 for the D_800D1AD2 compares in this case; diff score 71 without it.
                    if (D_800D26A8[arg0] == (D_800D1B62[arg0] * 0)) {
                        if (D_800D1AD2 == 15U) {
                            Announcer_QueueLineAvoidingRecent(D_80091E40);
                        } else {
                            Announcer_QueueLineAvoidingRecent(D_80091E30);
                        }
                    } else {
                        if (D_800D1AD2 == 15U) {
                            Announcer_QueueLineAvoidingRecent(D_80091E48);
                        } else {
                            Announcer_QueueLineAvoidingRecent(D_80091E38);
                        }
                        D_800D26AA[arg0] = 1;
                    }
                    D_800D26A8[arg0] = 2;
                } else {
                    Announcer_QueueLineAvoidingRecent(D_80091E70);
                    D_800D26A8[arg0] = 2;
                }
            } else {
                if (D_800D1AD2 == 15) {
                    Announcer_QueueLineAvoidingRecent(D_80091E48);
                } else {
                    Announcer_QueueLineAvoidingRecent(D_80091E38);
                }
                D_800D26AA[arg0] = 1;
                D_800D26A8[arg0] = 2;
            }
            break;
        case 88:
            Audio_QueueCommand(8644);
            break;
        case 89:
            Audio_QueueCommand(8692);
            break;
        case 90:
            if (D_80091ACC != 0) {
                Announcer_QueueLineAvoidingRecent(D_80092098);
            } else if ((D_800D1B78[0][9] < 2) && (D_800D1B78[1][9] < 2) && (((f32) D_800D1B88[0]->unk26 / (f32) D_800D1B88[0]->unk28) < 0.1f) && (((f32) D_800D1B88[1]->unk26 / (f32) D_800D1B88[1]->unk28) < 0.1f)) {
                Audio_QueueCommand(8622);
            } else if (D_800D26A4[arg0] == 0) {
                Audio_QueueCommand(8655);
            } else {
                Announcer_QueueLineAvoidingRecent(D_80091FC8);
            }
            D_800D26A4[arg0] = 1;
            D_80091ACC = 1;
            break;
        case 92:
            if (D_800D26A0[arg0] == 0) {
                Announcer_QueueLineAvoidingRecent(D_80091FA8);
                D_800D26A0[arg0] = 1;
            } else {
                Announcer_QueueLineAvoidingRecent(D_80091FB0);
            }
            D_80091AF0 = 1;
            D_80091ADC = 1;
            D_800D2610[arg0] = (D_800D1B88[arg0])->unk26;
            Audio_PlayBattleSfx(2, 0, 0);
            break;
        case 93:
            Audio_QueueCommand(8629);
            D_800D26A0[arg0] = 0;
            continue;
        case 94:
            followup_kind = 1;
            continue;
        case 95:
            if (D_800D262E[arg0] == 83) {
                Announcer_QueueLineAvoidingRecent(D_80092050);
            } else if (D_800D262E[arg0] == 109) {
                Announcer_QueueLineAvoidingRecent(D_80092060);
            } else {
                Audio_QueueCommand(8689);
            }
            break;
        case 96:
            if (D_800D26A8[arg0] == 0) {
                Announcer_QueueLineAvoidingRecent(D_80091E18);
            } else {
                Announcer_QueueLineAvoidingRecent(D_80091E78);
                D_800D26AA[arg0] = 1;
            }
            D_800D26A8[arg0] = 2;
            break;
        case 97:
            Announcer_QueueLineAvoidingRecent(D_800920B8);
            break;
        case 98:
            Announcer_QueueLineAvoidingRecent(D_800920C0);
            break;
        case 99:
            if (D_800D26A6[arg0] == 0) {
                Announcer_QueueLineAvoidingRecent(D_80091E80);
            } else {
                Announcer_QueueLineAvoidingRecent(D_80091E88);
            }
            D_800D26A6[arg0] = 2;
            break;
        case 100:
            if (D_800D26A8[arg0] == 0) {
                Announcer_QueueLineAvoidingRecent(D_80091E18);
            } else {
                Announcer_QueueLineAvoidingRecent(D_80091E78);
                D_800D26AA[arg0] = 1;
            }
            D_800D26A8[arg0] = 2;
            break;
        case 102:
            if ((D_800D1B80[arg0 ^ 1][1] == 8) || (D_800D1B80[arg0 ^ 1][2] == 8)) {
                Announcer_QueueLineAvoidingRecent(D_80091E58);
            } else {
                Announcer_QueueLineAvoidingRecent(D_80091E50);
            }
            break;
        case 104:
            Audio_QueueCommand(8648);
            Audio_PlayBattleSfx(2, 0, 0);
            D_800D1B64[1] = D_800D1B64[0] = 0;
            for (j = 0; j < 7; j++) {
                D_800D2620[0][j] = D_800D1B80[0][j + 30];
                D_800D2620[1][j] = D_800D1B80[1][j + 30];
            }
            break;
        case 105:
            if (D_800D1B60[arg0] == 0) {
                Audio_QueueCommand(8633);
                D_800D1B60[arg0] = 3;
            } else {
                Announcer_QueueLineAvoidingRecent(D_80092088);
                D_800D1B60[arg0] = 3;
            }
            D_80091A4C = 1;
            Audio_PlayBattleSfx(2, 0, 0);
            break;
        case 106:
            Announcer_QueueLineAvoidingRecent(D_80091FB8);
            break;
        case 108:
            followup_kind = 6;
            continue;
        case 109:
            if (D_80091ACC != 0) {
                Announcer_QueueLineAvoidingRecent(D_80092098);
            } else if ((D_800D1B78[0][9] < 2) && (D_800D1B78[1][9] < 2) && (((f32) D_800D1B88[0]->unk26 / (f32) D_800D1B88[0]->unk28) < 0.1f) && (((f32) D_800D1B88[1]->unk26 / (f32) D_800D1B88[1]->unk28) < 0.1f)) {
                Audio_QueueCommand(8622);
            } else if (D_800D26A4[arg0] == 0) {
                Announcer_QueueLineAvoidingRecent(D_80091FC0);
            } else {
                Announcer_QueueLineAvoidingRecent(D_80091FC8);
            }
            D_800D26A4[arg0] = 1;
            D_80091ACC = 1;
            break;
        case 110:
            if (D_800D26A8[arg0] == 0) {
                Announcer_QueueLineAvoidingRecent(D_80091E18);
            } else {
                Announcer_QueueLineAvoidingRecent(D_80091E78);
                D_800D26AA[arg0] = 1;
            }
            D_800D26A8[arg0] = 2;
            break;
        case 112:
            Audio_QueueCommand(8699);
            break;
        case 113:
            Announcer_QueueLineAvoidingRecent(D_80091F64);
            Audio_PlayBattleSfx(2, 0, 0);
            break;
        case 114:
            D_80091A8C = 1;
            continue;
        case 115:
            if (D_800D1AD0[arg0] == 0) {
                Audio_QueueCommand(8691);
                D_800D1AD0[arg0] = 1;
            } else {
                if (D_800D26A8[arg0] == 0) {
                    Announcer_QueueLineAvoidingRecent(D_80091E18);
                } else {
                    Announcer_QueueLineAvoidingRecent(D_80091E78);
                    D_800D26AA[arg0] = 1;
                }
                D_800D26A8[arg0] = 2;
            }
            break;
        case 116:
            Audio_QueueCommand(8700);
            break;
        case 117:
            Announcer_QueueLineAvoidingRecent(D_80091E68);
            break;
        case 118:
            if (D_800D26A6[arg0] == 0) {
                Announcer_QueueLineAvoidingRecent(D_80091E80);
            } else {
                Announcer_QueueLineAvoidingRecent(D_80091E88);
            }
            D_800D26A6[arg0] = 2;
            break;
        case 119:
            Audio_QueueCommand(8571);
            D_800D26A2[arg0] = 0;
            D_80091AA4 = 0;
            Audio_PlayBattleSfx(2, 0, 0);
            break;
        case 121:
            Announcer_QueueLineAvoidingRecent(D_80091FF0);
            break;
        case 122:
            Audio_QueueCommand(8701);
            break;
        case 123:
            D_800D1B6E[arg0] = 0;
            Announcer_QueueLineAvoidingRecent(D_80091FF8);
            break;
        case 124:
            D_800D1B6E[arg0] = 1;
            Audio_QueueCommand(8632);
            Audio_PlayBattleSfx(2, 0, 0);
            break;
        case 125:
            if (1) {} // karodo
            seen_event_41 = 0;
            seen_event_37 = 0;
            seen_event_68 = 0;
            Audio_ClearCommandQueue();
            Audio_QueueDelay(25);
            Announcer_QueueLineAvoidingRecent(D_80091E28);
            break;
        case 126:
            if (D_800D26A6[arg0] == 0) {
                Announcer_QueueLineAvoidingRecent(D_80091E80);
            } else {
                Announcer_QueueLineAvoidingRecent(D_80091E88);
            }
            D_800D26A6[arg0] = 2;
            break;
        case 127:
            if (D_800D26A6[arg0] == 0) {
                Announcer_QueueLineAvoidingRecent(D_80091E80);
            } else {
                Announcer_QueueLineAvoidingRecent(D_80091E88);
            }
            D_800D26A6[arg0] = 2;
            break;
        case 128:
            Audio_QueueCommand(8704);
            break;
        case 129:
            if (D_80091AAC == 248) {
                Audio_QueueCommand(8705);
                Audio_PlayBattleSfx(2, 0, 0);
                D_80091AAC = 0;
            break;
            }
            continue;
        case 130:
            Audio_QueueCommand(8706);
            break;
        case 131:
            Audio_QueueCommand(8707);
            Audio_PlayBattleSfx(2, 0, 0);
            D_80091AD8 = 1;
            break;
        case 132:
            Audio_QueueCommand(8708);
            break;
        case 133:
            Audio_QueueCommand(8645);
            break;
        case 134:
            Audio_QueueCommand(8709);
            break;
        case 135:
            if ((D_80091AFC == arg0) && (D_800D1B78[arg0][1] == 150)) {
                Announcer_QueueLineAvoidingRecent(D_80092000);
            } else {
                if (D_800D26A6[arg0] == 0) {
                    Announcer_QueueLineAvoidingRecent(D_80091E80);
                } else {
                    Announcer_QueueLineAvoidingRecent(D_80091E88);
                }
                D_800D26A6[arg0] = 2;
            }
            break;
        case 137:
            Announcer_QueueLineAvoidingRecent(D_80092010);
            Audio_PlayBattleSfx(2, 0, 0);
            break;
        case 138:
            Audio_QueueCommand(8672);
            Audio_PlayBattleSfx(2, 0, 0);
            D_80091A90 = 1;
            break;
        case 139:
            Announcer_QueueLineAvoidingRecent(D_80092008);
            D_800D2610[arg0] = D_800D1B88[arg0]->unk26;
            break;
        case 140:
            if (D_800D26A6[arg0] == 0) {
                Announcer_QueueLineAvoidingRecent(D_80091E80);
            } else {
                Announcer_QueueLineAvoidingRecent(D_80091E88);
            }
            D_800D26A6[arg0] = 2;
            break;
        case 141:
        case 142:
            if ((D_800D1B78[arg0][1] == 174) && (D_80091B00 == arg0)) {
                if (D_800D1B62[arg0] == 0) {
                    Audio_QueueCommand(8665);
                } else {
                    Announcer_QueueLineAvoidingRecent(D_80092090);
                }
                for (j = 0; j < 7; j++) {
                    D_800D2620[arg0][j] = D_800D1B80[arg0][j + 30];
                }
                D_80091AF4 = 1;
                D_800D1B62[arg0] = 3;
                break;
            }
            check_stat_drops = 1;
            continue;
        case 143:
        case 144:
            if ((D_800D1B78[arg0 ^ 1][1] == 207) && (D_80091AFC != arg0) && (D_800D1B6E[arg0] == 0)) {
                if (gAudioQueuedState.event_queue[i + 1] == 94) {
                    Audio_QueueCommand(8738);
                } else {
                    Audio_QueueCommand(8582);
                }
                for (j = 0; j < 7; j++) {
                    D_800D2620[arg0][j] = D_800D1B80[arg0][j + 30];
                }
            } else if ((D_800D1B62[arg0 ^ 1] >= 3) && (D_800D1B62[arg0] == 0)) {
                Audio_QueueCommand(8594);
                D_800D1B62[arg0] = 3;
            } else if (D_800D1B62[arg0] >= 4) {
                if (D_800D1B62[arg0] == 4) {
                    Audio_QueueCommand(8595);
                } else if (D_800D1B62[arg0] == 8) {
                    Audio_QueueCommand(8660);
                }
                D_800D1B62[arg0]++;
            } else if (D_800D1B62[arg0] == 1) {
                Announcer_QueueLineAvoidingRecent(D_80092090);
                D_800D1B62[arg0] = 3;
            } else {
                if (D_800D1B62[arg0] < 3) {
                    D_800D1B62[arg0] = 3;
                } else {
                    D_800D1B62[arg0]++;
                }
                if ((D_800D1B78[arg0][1] == 174) && (D_80091B00 == arg0)) {
                    Audio_QueueCommand(8596);
                    break;
                }
                raised_count = 0;
                for (j = 0; j < 7; j++) {
                    if (D_800D2620[arg0][j] < D_800D1B80[arg0][j + 30]) {
                        raised_count++;
                    }
                }
                if (raised_count >= 2) {
                    if (raised_count == 7) {
                        Audio_QueueCommand(8660);
                    } else {
                        Audio_QueueCommand(8596);
                    }
                } else {
                    for (j = 0; j < 7; j++) {
                        if (D_800D2620[arg0][j] < D_800D1B80[arg0][j + 30]) {
                            switch (j) {
                            case 0:
                                Announcer_QueueLineAvoidingRecent(D_800920C8);
                                break;
                            case 1:
                                Announcer_QueueLineAvoidingRecent(D_800920D0);
                                break;
                            case 2:
                                Announcer_QueueLineAvoidingRecent(D_800920D8);
                                break;
                            case 3:
                                Announcer_QueueLineAvoidingRecent(D_800920E0);
                                break;
                            case 4:
                                Announcer_QueueLineAvoidingRecent(D_800920E8);
                                break;
                            case 5:
                                Announcer_QueueLineAvoidingRecent(D_800920F0);
                                break;
                            case 6:
                                Announcer_QueueLineAvoidingRecent(D_800920F8);
                                break;
                            }
                            D_800D2620[arg0][j] = D_800D1B80[arg0][j + 30];
                            break;
                        }
                    }
                }
            }
            break;
        case 145:
            Audio_QueueCommand(8733);
            break;
        case 146:
        case 147:
            Audio_QueueCommand(8734);
            break;
        case 148:
            followup_kind = 3;
            continue;
        case 149:
            Announcer_QueueLineAvoidingRecent(D_80091E60);
            break;
        case 150:
            if (D_800D26A8[arg0] == 0) {
                Announcer_QueueLineAvoidingRecent(D_80091E18);
            } else {
                Announcer_QueueLineAvoidingRecent(D_80091E78);
                D_800D26AA[arg0] = 1;
            }
            D_800D26A8[arg0] = 2;
            break;
        case 151:
            Audio_QueueCommand(8713);
            break;
        case 152:
            Audio_QueueCommand(8719);
            break;
        case 153:
            Announcer_QueueLineAvoidingRecent(D_80092080);
            break;
        case 154:
            if (D_800D26A8[arg0] == 0) {
                Audio_QueueCommand(8715);
            } else {
                Announcer_QueueLineAvoidingRecent(D_80091E78);
                D_800D26AA[arg0] = 1;
            }
            D_800D26A8[arg0] = 2;
            break;
        case 155:
            if (D_80091A84 == 0) {
                Audio_QueueCommand(8592);
                D_80091A84 = 1;
            }
            break;
        case 157:
            Audio_QueueCommand(8712);
            Audio_PlayBattleSfx(2, 0, 0);
            break;
        case 158:
            Audio_QueueCommand(8640);
            break;
        case 159:
            Audio_QueueCommand(8609);
            continue;
        case 160:
            D_80091A8C = 1;
            continue;
        case 161:
            if (D_80091A8C == 0) {
                Announcer_QueueLineAvoidingRecent(D_80092100);
            }
            D_800D2610[arg0] = D_800D1B88[arg0]->unk26;
            break;
        case 162:
            // FAKE: an empty test of D_80091E98; diff score 10 without it.
            if (!D_80091E98) {}
            Audio_QueueCommand(8606);
            break;
        case 163:
            Audio_QueueCommand(8690);
            break;
        case 164:
        case 165:
            if (D_800D26A8[arg0] == 0) {
                Announcer_QueueLineAvoidingRecent(D_80091E18);
            } else {
                Announcer_QueueLineAvoidingRecent(D_80091E78);
                D_800D26AA[arg0] = 1;
            }
            D_800D26A8[arg0] = 2;
            break;
        case 167:
            if (D_800D1B68[arg0] != 0) {
                Audio_QueueCommand(8318);
            } else {
                Audio_QueueCommand(8317);
                D_80091AA0 = 1;
            }
            Audio_PlayBattleSfx(2, 0, 0);
            D_800D1B66[arg0] = 1;
            break;
        case 168:
            if (D_800D1B90[arg0] != 214) {
                if (D_80091ACC != 0) {
                    Announcer_QueueLineAvoidingRecent(D_80092098);
                } else if ((D_800D1B78[0][9] < 2) && (D_800D1B78[1][9] < 2) && (((f32) D_800D1B88[0]->unk26 / (f32) D_800D1B88[0]->unk28) < 0.1f) && (((f32) D_800D1B88[1]->unk26 / (f32) D_800D1B88[1]->unk28) < 0.1f)) {
                    Audio_QueueCommand(8622);
                } else if (D_800D1B66[arg0] >= 3) {
                    Announcer_QueueLineAvoidingRecent(D_80091FD8);
                } else {
                    Announcer_QueueLineAvoidingRecent(D_80091FD0);
                }
                D_80091ACC = 1;
            }
            break;
        case 169:
            if (D_800D1B66[arg0] == 1) {
                Audio_QueueCommand(8570);
            } else if (D_800D1B66[arg0] >= 5) {
                Audio_QueueCommand(8569);
            } else {
                Audio_QueueCommand(8568);
            }
            D_800D1B66[arg0] = 0;
            D_800D1B68[arg0] = 3;
            Audio_PlayBattleSfx(2, 0, 0);
            break;
        case 170:
            Audio_QueueCommand(8640);
            break;
        case 171:
            Audio_QueueCommand(8606);
            break;
        case 172:
            Audio_QueueCommand(8716);
            Audio_PlayBattleSfx(2, 0, 0);
            break;
        case 173:
            Audio_QueueCommand(8717);
            Audio_PlayBattleSfx(2, 0, 0);
            break;
        case 174:
            Announcer_QueueLineAvoidingRecent(D_80091F98);
            break;
        case 175:
            D_800D1B6A[arg0] = 1;
            D_800D2610[arg0] = D_800D1B88[arg0]->unk26;
            continue;
        case 176:
            Audio_QueueCommand(8679);
            D_80091AF8 = 2;
            break;
        case 177:
            if ((D_80091A90 == 0) && (D_80091A9C == 0) && !(AudioThread_NextRandom() & 1)) {
                Announcer_QueueLineAvoidingRecent(D_800920A8);
            }
            D_80091A9C = 1;
            break;
        case 178:
            Audio_QueueCommand(8676);
            Audio_PlayBattleSfx(2, 0, 0);
            D_80091A90 = 1;
            break;
        case 179:
            Announcer_QueueLineAvoidingRecent(D_800920B0);
            D_800D1ACC[arg0] = 1;
            D_800D2610[arg0] = D_800D1B88[arg0]->unk26;
            break;
        case 180:
            Announcer_QueueLineAvoidingRecent(D_80091FA0);
            break;
        case 181:
        case 182:
            if (D_800D26A6[arg0] == 0) {
                Announcer_QueueLineAvoidingRecent(D_80091E80);
            } else {
                Announcer_QueueLineAvoidingRecent(D_80091E88);
            }
            D_800D26A6[arg0] = 2;
            break;
        case 183:
            Audio_QueueCommand(8718);
            Audio_PlayBattleSfx(2, 0, 0);
            D_80091A8C = 1;
            break;
        case 186:
            Audio_QueueCommand(8312);
            break;
        case 187:
            D_800D1B6A[arg0 ^ 1] = 1;
            D_800D2610[arg0] = D_800D1B88[arg0]->unk26;
            continue;
        case 188:
            followup_kind = 4;
            continue;
        case 189:
            D_800D2610[arg0] = D_800D1B88[arg0]->unk26;
            continue;
        case 190:
            D_800D1B6A[arg0] = 1;
            D_800D2610[arg0] = D_800D1B88[arg0]->unk26;
            continue;
        case 191:
            Announcer_QueueLineAvoidingRecent(D_80091E50);
            break;
        case 43:
        case 101:
        case 166:
        case 184:
        case 185:
            D_80091B00 = arg0;
            D_80091B04 = D_800D1B78[arg0][1];
            D_80091A2C = 0;
            return;
        default:
            continue;
        }
        goto tail;
    }
tail:
    D_80091A2C = 0;
    for (i = 0; i < 10; i++) {
        gAudioQueuedState.event_queue[i] = 0;
    }
    if (D_800D1B88[arg0]->unk28 != 0) {
        percent = D_800D1AD4 * 100 / D_800D1B88[arg0]->unk28;
        if (percent == 0 && D_800D1AD4 > 0) {
            percent = 1;
        }
    } else {
        percent = 100;
    }
    if (seen_event_41 != 0) {
        Audio_ClearCommandQueue();
        if (D_800D1AD2 == 15) {
            if (D_800D1B88[arg0]->unk26 != 0) {
                Announcer_QueueLineAvoidingRecent(D_80091E90);
            } else {
                Announcer_QueueLineAvoidingRecent(D_80091DFC);
            }
            Audio_PlayBattleSfx(2, 0, 0);
        } else if (seen_event_37 != 0) {
            if (percent < 30) {
                if (D_800D1B88[arg0]->unk26 != 0) {
                    Announcer_QueueLineAvoidingRecent(D_80091DDC);
                } else {
                    Announcer_QueueLineAvoidingRecent(D_80091E04);
                }
            } else {
                if (D_800D2638 < 2) {
                    Announcer_QueueLineAvoidingRecent(D_80091D80);
                } else if (D_800D2640[arg0] < 2) {
                    Announcer_QueueLineAvoidingRecent(D_80091D78);
                } else {
                    Announcer_QueueLineAvoidingRecent(D_80091D68);
                }
                D_80091AE4 = 1;
            }
            D_80091A4C = 1;
            if ((f32)D_800D1B88[arg0]->unk26 / (f32)D_800D1B88[arg0]->unk28 < 0.05f &&
                D_800D1B88[arg0]->unk26 != 0 && D_800D1B78[arg0][1] != 203) {
                Audio_QueueDelay(13);
                Announcer_QueueLineAvoidingRecent(D_80091E98);
            }
            Audio_PlayBattleSfx(2, 0, 0);
        } else {
            if (percent < 31) {
                if (D_800D1B88[arg0]->unk26 != 0) {
                    Announcer_QueueLineAvoidingRecent(D_80091DD0);
                } else {
                    Announcer_QueueLineAvoidingRecent(D_80091E04);
                    Audio_PlayBattleSfx(2, 0, 0);
                }
            } else {
                Announcer_QueueLineAvoidingRecent(D_80091D88);
                D_80091AE4 = 1;
                Audio_PlayBattleSfx(2, 0, 0);
            }
            D_80091A4C = 1;
            if ((f32)D_800D1B88[arg0]->unk26 / (f32)D_800D1B88[arg0]->unk28 < 0.05f &&
                D_800D1B88[arg0]->unk26 != 0 && D_800D1B78[arg0][1] != 203) {
                Audio_QueueDelay(13);
                Announcer_QueueLineAvoidingRecent(D_80091E98);
            }
        }
    } else if (seen_event_37 != 0) {
        Audio_ClearCommandQueue();
        if (D_800D1AD2 == 15) {
            if (D_800D1B88[arg0]->unk26 != 0) {
                Announcer_QueueLineAvoidingRecent(D_80091E90);
            } else {
                Announcer_QueueLineAvoidingRecent(D_80091DFC);
            }
        } else if (percent < 31) {
            if (D_800D1B88[arg0]->unk26 != 0) {
                Announcer_QueueLineAvoidingRecent(D_80091DDC);
            } else {
                Announcer_QueueLineAvoidingRecent(D_80091E04);
            }
        } else {
            Announcer_QueueLineAvoidingRecent(D_80091D98);
            D_80091AE4 = 1;
        }
        if ((f32)D_800D1B88[arg0]->unk26 / (f32)D_800D1B88[arg0]->unk28 < 0.05f &&
            D_800D1B88[arg0]->unk26 != 0 && D_800D1B78[arg0][1] != 203) {
            Audio_QueueDelay(13);
            Announcer_QueueLineAvoidingRecent(D_80091E98);
        }
        Audio_PlayBattleSfx(2, 0, 0);
        D_80091A4C = 1;
    } else if (seen_event_68 != 0) {
        if (percent >= 30) {
            Audio_ClearCommandQueue();
            if (D_800D1AD2 == 15) {
                if (D_800D1B88[arg0]->unk26 != 0) {
                    Announcer_QueueLineAvoidingRecent(D_80091E90);
                } else {
                    Announcer_QueueLineAvoidingRecent(D_80091DFC);
                }
                Audio_PlayBattleSfx(2, 0, 0);
            } else if (percent >= 71) {
                Announcer_QueueLineAvoidingRecent(D_80091DE4);
                D_80091AE4 = 1;
                Audio_PlayBattleSfx(2, 0, 0);
            } else if (D_800D1B88[arg0]->unk26 != 0) {
                Announcer_QueueLineAvoidingRecent(D_80091DA8);
            } else {
                Announcer_QueueLineAvoidingRecent(D_80091DC4);
            }
            if ((f32)D_800D1B88[arg0]->unk26 / (f32)D_800D1B88[arg0]->unk28 < 0.05f &&
                D_800D1B88[arg0]->unk26 != 0 && D_800D1B78[arg0][1] != 203) {
                Audio_QueueDelay(13);
                Announcer_QueueLineAvoidingRecent(D_80091E98);
            }
            D_80091A4C = 1;
        } else {
            switch (followup_kind) {
            case 1:
                Audio_QueueCommand(8321);
                D_80091A4C = 1;
                Audio_PlayBattleSfx(2, 0, 0);
                break;
            case 3:
                Audio_QueueCommand(8322);
                D_80091A4C = 1;
                Audio_PlayBattleSfx(2, 0, 0);
                break;
            case 4:
                Audio_QueueCommand(8323);
                D_80091A4C = 1;
                Audio_PlayBattleSfx(2, 0, 0);
                break;
            case 6:
                Audio_QueueCommand(8320);
                D_80091A4C = 1;
                Audio_PlayBattleSfx(2, 0, 0);
                break;
            case 5:
                Audio_QueueCommand(8319);
                D_80091A4C = 1;
                Audio_PlayBattleSfx(2, 0, 0);
                break;
            default:
                if (D_800D1B88[arg0]->unk26 != 0) {
                    Announcer_QueueLineAvoidingRecent(D_80091DA8);
                } else {
                    Announcer_QueueLineAvoidingRecent(D_80091E04);
                }
                break;
            }
            D_80091A4C = 1;
        }
    } else if (percent < 30) {
        switch (followup_kind) {
        case 1:
            Audio_QueueCommand(8321);
            D_80091A4C = 1;
            Audio_PlayBattleSfx(2, 0, 0);
            break;
        case 3:
            Audio_QueueCommand(8322);
            D_80091A4C = 1;
            Audio_PlayBattleSfx(2, 0, 0);
            break;
        case 4:
            Audio_QueueCommand(8323);
            D_80091A4C = 1;
            Audio_PlayBattleSfx(2, 0, 0);
            break;
        case 6:
            Audio_QueueCommand(8320);
            D_80091A4C = 1;
            Audio_PlayBattleSfx(2, 0, 0);
            break;
        case 5:
            Audio_QueueCommand(8319);
            D_80091A4C = 1;
            Audio_PlayBattleSfx(2, 0, 0);
            break;
        }
    }
    if (check_stat_drops != 0) {
        if (D_800D1B64[arg0] != 0) {
            Announcer_QueueLineAvoidingRecent(D_80091E20);
        } else {
            lowered_count = 0;
            for (j = 0; j < 7; j++) {
                if (D_800D1B80[arg0][j + 30] < D_800D2620[arg0][j]) {
                    lowered_count++;
                }
            }
            if (lowered_count >= 2) {
                Audio_QueueCommand(8352);
            } else if (D_80091AF4 != 0) {
                Announcer_QueueLineAvoidingRecent(D_80091E0C);
            } else {
                for (j = 0; j < 7; j++) {
                    if (D_800D1B80[arg0][j + 30] < D_800D2620[arg0][j]) {
                        switch (j) {
                        case 0:
                            if (D_80091A54 == 0) {
                                Audio_QueueCommand(8344);
                                D_80091A54 = 1;
                            } else {
                                Announcer_QueueLineAvoidingRecent(D_80091E0C);
                            }
                            break;
                        case 1:
                            if (D_80091A58 == 0) {
                                Audio_QueueCommand(8345);
                                D_80091A58 = 1;
                            } else {
                                Announcer_QueueLineAvoidingRecent(D_80091E0C);
                            }
                            break;
                        case 2:
                            if (D_80091A5C == 0) {
                                Audio_QueueCommand(8350);
                                D_80091A5C = 1;
                            } else {
                                Announcer_QueueLineAvoidingRecent(D_80091E0C);
                            }
                            break;
                        case 3:
                            if (D_80091A60 == 0) {
                                Audio_QueueCommand(8346);
                                D_80091A60 = 1;
                            } else {
                                Announcer_QueueLineAvoidingRecent(D_80091E0C);
                            }
                            break;
                        case 4:
                            if (D_80091A64 == 0) {
                                Audio_QueueCommand(8347);
                                D_80091A64 = 1;
                            } else {
                                Announcer_QueueLineAvoidingRecent(D_80091E0C);
                            }
                            break;
                        case 5:
                            if (D_80091A68 == 0) {
                                Audio_QueueCommand(8348);
                                D_80091A68 = 1;
                            } else {
                                Announcer_QueueLineAvoidingRecent(D_80091E0C);
                            }
                            break;
                        case 6:
                            if (D_80091A6C == 0) {
                                Audio_QueueCommand(8349);
                                D_80091A6C = 1;
                            } else {
                                Announcer_QueueLineAvoidingRecent(D_80091E0C);
                            }
                            break;
                        }
                        D_800D2620[arg0][j] = D_800D1B80[arg0][j + 30];
                        break;
                    }
                }
            }
        }
        D_80091A4C = 1;
        D_800D1B64[arg0] = 2;
        for (j = 0; j < 7; j++) {
            D_800D2620[arg0][j] = D_800D1B80[arg0][j + 30];
        }
    }
}


/* mkdraft:Announcer_HandleMoveEvent begin */
extern u8 D_80091A3C, D_80091AAC, D_80091AB0, D_80091AE4, D_80091AEC, D_80091AE0;
extern u8 D_80091B00, D_80091AF0, D_80091A40, D_80091AFC, D_80091A4C;
extern s16 D_80091B10;
extern u8 D_800D1AD2;
extern u8 D_80091DB4[], D_80091EA0[], D_80091E90[], D_80091DFC[];
extern u8 D_80091E98[], D_80091DD0[], D_80091E04[], D_80092010[], D_80091F90[];
u8 Move_GetEffect(u8 arg0);

/* Announcer handler for a move event of side arg0 (move arg1, species arg2). Kind arg3: 0/2 = move
 * started (Announcer_ClassifyMove), 1/11 = after impact (damage, KO and Endure commentary), 3/4 = the
 * charge turn of Fly or Dig. Stadium 1's equivalent is HandleMoveEvent. */
void Announcer_HandleMoveEvent(u8 arg0, s32 arg1, u32 arg2, u32 arg3) {
    u32 lim = 0x12C;
    unk_D_800D1B88 **slot;
    s32 percent;
    s32 ret;
    f32 padf[2]; // FAKE: never read or written; holds open the 0x20..0x40 stack hole so slot/percent land on 0x1C/0x34

    if ((arg2 >= 0xFE) && (arg2 < 0x117)) {
        arg2 = 0xC9;
    }
    if ((arg2 == lim) || (arg2 == 0x117)) {
        arg2 = 0x19;
    }
    if ((arg2 != 0) && (arg2 < 0xFC) && (arg1 != lim)) {
        switch (arg3) {
        case 1:
        case 11:
            if (D_80091AF0 != 0) {
                D_80091AF0 = 0;
                return;
            }
            slot = &D_800D1B88[arg0];
            D_80091AAC = arg1;
            if ((*slot)->unk28 != 0) {
                percent = D_800D1AD4 * 0x64 / (*slot)->unk28;
                if ((percent == 0) && (D_800D1AD4 > 0)) {
                    percent = 1;
                }
            } else {
                percent = 0x64;
            }
            ret = Move_GetEffect(arg1);
            switch (ret) {
                case 0x1D:
                case 0x2C:
                case 0x4D:
                case 0x68:
                case 0x9A:
                    D_80091A3C = 1;
                    break;
                default:
                    D_80091A3C = 0;
                    break;
            }
            if (D_80091A3C != 0) {
                if (D_80091A4C == 0) {
                    Audio_ClearCommandQueue();
                    Audio_QueueDelay(0x19);
                }
            } else {
                Audio_QueueDelay(0xA);
            }
            if (D_80091A4C == 0) {
                if (D_800D1AD2 == 0xF) {
                    if ((*slot)->unk26 != 0) {
                        Announcer_QueueLineAvoidingRecent(D_80091E90);
                    } else {
                        if (arg1 == 0xD9) {
                            Audio_QueueDelay(0x3F);
                        }
                        Announcer_QueueLineAvoidingRecent(D_80091DFC);
                    }
                    Audio_PlayBattleSfx(2, 0, 0);
                } else if (percent >= 0x47) {
                    if (arg1 == 0xD9) {
                        Audio_QueueDelay(0x3F);
                    }
                    Announcer_QueueLineAvoidingRecent(D_80091DB4);
                    D_80091AE4 = 1;
                    if ((f32)(u32)(*slot)->unk26 / (f32)(u32)(*slot)->unk28 < 0.05f &&
                        (*slot)->unk26 != 0 && D_800D1B78[arg0][1] != 0xCB) {
                        Audio_QueueDelay(0xD);
                        Announcer_QueueLineAvoidingRecent(D_80091E98);
                    }
                    Audio_PlayBattleSfx(2, 0, 0);
                } else if (percent >= 0x1F) {
                    if (arg1 == 0xD9) {
                        Audio_QueueDelay(0x3F);
                    }
                    Announcer_QueueLineAvoidingRecent(D_80091DC4);
                    if ((f32)(u32)(*slot)->unk26 / (f32)(u32)(*slot)->unk28 < 0.05f &&
                        (*slot)->unk26 != 0 && D_800D1B78[arg0][1] != 0xCB) {
                        Audio_QueueDelay(0xD);
                        Announcer_QueueLineAvoidingRecent(D_80091E98);
                    }
                    if ((*slot)->unk26 == 0) {
                        Audio_PlayBattleSfx(2, 0, 0);
                    }
                } else if (percent > 0) {
                    if (arg1 == 0xD9) {
                        Audio_QueueDelay(0x3F);
                    }
                    if ((*slot)->unk26 != 0) {
                        Announcer_QueueLineAvoidingRecent(D_80091DD0);
                        if ((f32)(u32)(*slot)->unk26 / (f32)(u32)(*slot)->unk28 < 0.05f &&
                            (*slot)->unk26 != 0 && D_800D1B78[arg0][1] != 0xCB) {
                            Audio_QueueDelay(0xD);
                            Announcer_QueueLineAvoidingRecent(D_80091E98);
                        }
                    } else {
                        Announcer_QueueLineAvoidingRecent(D_80091E04);
                        Audio_PlayBattleSfx(2, 0, 0);
                    }
                    D_80091AE0 = 1;
                } else if ((percent == 0) && (D_800D1B78[arg0 ^ 1][1] == 0xCE)) {
                    Announcer_QueueLineAvoidingRecent(D_80091EA0);
                }
            }
            switch (arg1) {
            case 0xAE:
                if (D_80091B00 != arg0) {
                    Audio_QueueCommand(0x21D6);
                }
                break;
            case 0x2E:
                Announcer_QueueLineAvoidingRecent(D_80092010);
                Audio_PlayBattleSfx(2, 0, 0);
                D_80091AEC = 1;
                break;
            case 0x12:
                Announcer_QueueLineAvoidingRecent(D_80091F90);
                Audio_PlayBattleSfx(2, 0, 0);
                D_80091AEC = 1;
                break;
            }
            D_80091A4C = 0;
            return;
        case 0:
        case 2:
            D_80091B10 = arg1;
            if (D_80091AB0 == 0) {
                Announcer_ClassifyMove(arg0, arg1, arg2);
                D_80091AB0 = 1;
                return;
            }
            D_80091AB0 = 0;
            return;
        case 3:
            D_80091A40 = arg0;
            D_80091AFC = arg0;
            D_800D26A4[arg0] = 0;
            Audio_ClearCommandQueue();
            return;
        case 4:
            D_80091A40 = arg0;
            D_80091AFC = arg0;
            D_800D26A4[arg0] = 0;
            break;
        }
    }
}
/* mkdraft:Announcer_HandleMoveEvent end */

extern u8 D_80091A40, D_80091AFC, D_80091A4C, D_80091AF0, D_80091A80, D_80091A7C, D_80091A48, D_800D1AD2;
extern s32 D_80091AA8, D_800D1AD4;
extern u8 D_800D269E[], D_800D26AC[], D_800D26AE[];
void Audio_PlayMoveSound(s32, u32, s32, u8);
u32 Announcer_EstimateMoveDamage(u8, u32);

/* Called when side arg0 starts move arg1: resets the per-move announcer state, records the opponent's
 * HP lost so far (D_800D1AD4) and sorts the move into a commentary category 1-16 (D_800D1AD2) from
 * Announcer_EstimateMoveDamage. It queues no line itself; Announcer_CommentOnMove speaks from the
 * category later. Plays the move sound only for move 185. */
void Announcer_ClassifyMove(u8 arg0, u32 arg1, u32 arg2) {
    u32 amount;
    u32 percent;
    s32 old_hp[2];

    D_80091A40 = arg0;
    D_80091AFC = arg0;
    D_80091A4C = 0;
    D_80091ADC = 0;
    D_80091AE0 = 0;
    D_80091AF0 = 0;
    D_80091A80 = 0;
    if (gAudioHistorySelection.active_slot[arg0] == D_800D1B78[arg0][10]) {
        D_800D1B88[arg0] = (unk_D_800D1B88 *)&((AudioRoster *)D_800D1B78[arg0])->members[D_800D1B78[arg0][10]];
        D_800D1B98[arg0] = ((AudioRoster *)D_800D1B78[arg0])->metadata;
    }
    if (gAudioHistorySelection.active_slot[arg0 ^ 1] == D_800D1B78[arg0 ^ 1][10]) {
        D_800D1B88[arg0 ^ 1] = (unk_D_800D1B88 *)&((AudioRoster *)D_800D1B78[arg0 ^ 1])->members[D_800D1B78[arg0 ^ 1][10]];
        D_800D1B98[arg0 ^ 1] = ((AudioRoster *)D_800D1B78[arg0 ^ 1])->metadata;
    }
    if (D_80091AB4 != arg0) {
        D_80091AB4 = arg0;
        D_80091A7C = 0;
    }
    if (arg1 == 185) {
        Audio_PlayMoveSound(185, arg2, 10, arg0);
    }
    if (D_80091A48 == 0) {
        Audio_ClearCommandQueue();
    }
    D_80091A48 = 0;
    D_800D269E[arg0] = 0;
    D_800D26A4[arg0] = 0;
    if (D_80091A7C == 0) {
        D_80091AA8 = D_800D1AD4 = D_800D2610[arg0 ^ 1] - D_800D1B88[arg0 ^ 1]->unk26;
    } else {
        D_800D1AD4 = D_80091AA8;
    }
    old_hp[0] = D_800D2610[0];
    old_hp[1] = D_800D2610[1];
    D_800D2610[0] = D_800D1B88[0]->unk26;
    D_800D2610[1] = D_800D1B88[1]->unk26;
    amount = Announcer_EstimateMoveDamage(arg0, arg1);
    switch (amount) {
    case (u32)-1:
        D_800D1B62[arg0] = 0;
        if (Audio_TestAndSetMoveUsed(arg1) == 0) {
            D_800D1AD2 = 14;
        } else {
            D_800D1AD2 = 4;
        }
        return;
    case (u32)-2:
        D_800D1B62[arg0] = 0;
        if (Audio_TestAndSetMoveUsed(arg1) == 0) {
            D_800D1AD2 = 14;
        } else {
            D_800D1AD2 = 5;
        }
        return;
    case (u32)-3:
        D_800D1B62[arg0] = 0;
        D_80091AE8 = arg0 + 1;
        if (Audio_TestAndSetMoveUsed(arg1) == 0) {
            D_800D1AD2 = 14;
        } else {
            D_800D1AD2 = 6;
        }
        return;
    case (u32)-4:
        D_800D1B62[arg0] = 0;
        if (Audio_TestAndSetMoveUsed(arg1) == 0) {
            D_800D1AD2 = 14;
        } else {
            D_800D1AD2 = 7;
        }
        return;
    case (u32)-5:
        D_800D1AD2 = 8;
        return;
    case (u32)-6:
        D_800D1B62[arg0] = 0;
        if (Audio_TestAndSetMoveUsed(arg1) == 0) {
            D_800D1AD2 = 14;
        } else if (D_800D26AC[arg0] == 1) {
            D_800D1AD2 = 14;
        } else {
            D_800D1AD2 = 9;
        }
        return;
    case (u32)-7:
        D_800D1B62[arg0] = 0;
        if (Audio_TestAndSetMoveUsed(arg1) == 0) {
            D_800D1AD2 = 14;
        } else {
            D_800D1AD2 = 10;
        }
        return;
    case (u32)-8:
        D_800D1B62[arg0] = 0;
        D_800D1AD2 = 11;
        return;
    case (u32)-9:
        D_800D1B62[arg0] = 0;
        if (Audio_TestAndSetMoveUsed(arg1) == 0) {
            D_800D1AD2 = 14;
        } else {
            D_800D1AD2 = 12;
        }
        return;
    case (u32)-10:
        D_800D1B62[arg0] = 0;
        if (Audio_TestAndSetMoveUsed(arg1) == 0) {
            D_800D1AD2 = 14;
        } else {
            D_800D1AD2 = 13;
        }
        return;
    case (u32)-11:
        D_800D1B62[arg0] = 0;
        D_800D1AD2 = 14;
        return;
    default:
        D_800D1B62[arg0] = 0;
        if (amount >= (u32)old_hp[arg0 ^ 1]) {
            if (Audio_TestAndSetMoveUsed(arg1) == 0) {
                D_800D1AD2 = 14;
                return;
            }
            if ((u8)D_80091A18 == 0 && D_800D26AC[arg0 ^ 1] < 2) {
                if ((f32)(s32)old_hp[arg0 ^ 1] * 1.3f < (f32)amount) {
                    D_800D1AD2 = 15;
                    return;
                }
            }
            if ((u8)D_80091A18 != 0 && D_800D26AE[arg0 ^ 1] < 2) {
                if ((f32)(s32)old_hp[arg0 ^ 1] * 1.3f < (f32)amount) {
                    D_800D1AD2 = 15;
                    return;
                }
            }
        }
        if ((D_800D1B88[arg0 ^ 1]->unk28) != 0) {
            percent = amount * 100 / (D_800D1B88[arg0 ^ 1]->unk28);
        } else {
            percent = 0;
        }
        if (percent >= 91) {
            D_800D1AD2 = 1;
        } else if (percent >= 41) {
            D_800D1AD2 = 2;
        } else if (percent != 0) {
            D_800D1AD2 = 3;
        } else {
            D_800D1AD2 = 16;
        }
        return;
    }
}

extern u8 D_80091D10[], D_80091D18[], D_80091D20[], D_80091D30[], D_80091D40[], D_80091D4C[], D_80091D54[], D_80091D60[], D_80091F10[];

/* Comments on move arg1 of species arg2 by side arg0, picking a line list from the move's category
 * (D_800D1AD2) and special-casing a few moves. */
void Announcer_CommentOnMove(u8 arg0, u32 arg1, u32 arg2) {
    u32 sound[2];
    if (arg2 >= 254 && arg2 < 279) { arg2 = 201; }
    if (arg2 == 300 || arg2 == 279) { arg2 = 25; }
    if (arg2 == 0 || arg2 >= 252 || arg1 == 300) { return; }
    if (D_80091AB0 == 0) {
        Announcer_ClassifyMove(arg0, arg1, arg2);
        D_80091AB0 = 1;
    } else { D_80091AB0 = 0; }
    if (arg1 == 251) {
        if (D_80091A7C != 0) {
            Audio_ClearCommandQueue();
            return;
        }
        Audio_PlayBattleSfx(2, 0, 0);
        D_80091A7C = 1;
    } else { D_80091A7C = 0; }
    if (arg1 == 164) {
        D_80091A38 = 1;
        return;
    }
    switch (D_800D1AD2) {
    case 0:
    case 1:
    case 4:
        if (D_80091AE4 != 0) { Announcer_QueueLineAvoidingRecent(D_80091D4C); }
        else { Announcer_QueueLineAvoidingRecent(D_80091D40); }
        break;
    case 2:
        Announcer_QueueLineAvoidingRecent(D_80091D30);
        break;
    case 3:
    case 5:
    case 7:
    case 10:
    case 12:
    case 13:
    case 16:
        if (D_800D2638 == 1) {
            if (D_80091A38 == 0) { Announcer_QueueLineAvoidingRecent(D_80091D10); }
            else { Announcer_QueueLineAvoidingRecent(D_80091D18); }
        } else { Announcer_QueueLineAvoidingRecent(D_80091D20); }
        break;
    case 15:
        if (D_800D26A8[D_80091A40] != 0) { Announcer_QueueLineAvoidingRecent(D_80091D60); }
        else { Announcer_QueueLineAvoidingRecent(D_80091D54); }
        break;
    case 14:
        sound[0] = arg1 + 12287;
        Audio_QueueCommand((u16)sound[0]);
        if (sound[0] == 12513) {
            Audio_QueueDelay(6);
            Announcer_QueueLineAvoidingRecent(D_80091F10);
            D_80091A44 = 1;
            D_80091AC8 = 1;
        }
        break;
    case 6:
        Audio_QueueCommand(8630);
        Audio_PlayBattleSfx(2, 0, 0);
        break;
    case 9:
        Audio_QueueCommand(8223);
        Audio_PlayBattleSfx(2, 0, 0);
        break;
    case 8:
    case 11:
    case 17:
    default:
        break;
    }
    D_80091A38 = 1;
}
/* Adds announcer line arg0 to the 10-entry command queue while the announcer is enabled and active. */
void Audio_QueueCommand(s32 arg0) {
    if ((u8)D_80091A0C != 0) {
        if ((u8)D_80091A10 != 0) {
            if (arg0 != 0) {
                gAudioCommandQueue[D_80091A24 % 10] = arg0;
                D_80091A24++;
            }
        }
    }
}

/**
 * Queues a delay of the given length in the battle audio command queue: enqueues 0x10000000 | frames, which
 * Audio_UpdateCommandQueue loads into the wait counter D_80091A30 before it plays the next entry.
 * Called by 8 functions: Announcer_CommentOnSituation, Announcer_UpdateBattleState, Announcer_PlayBattleOpening (+5
 * more) in //@src/290C0.c.
 * Seen at runtime in a battle, called from Announcer_CommentOnSituation with 15 and 600.
 */
void Audio_QueueDelay(u16 a) {
    Audio_QueueCommand(a | 0x10000000);
}

/**
 * Empty function that pads the gap after Audio_QueueDelay; no references.
 * No caller in code or data found statically.
 */
void func_80031530_padding(void) {}

void Audio_ClearCommandQueue(void) {
    s32 i;

    if ((u8)D_80091A0C != 0 && (u8)D_80091A10 != 0) {
        for (i = 0; i < 10; i++) {
            gAudioCommandQueue[i] = 0;
        }
        D_80091A24 = 0;
        D_80091A28 = 0;
        if (D_80091A30 != 0) {
            D_80091A30 = 1;
        }
    }
}

void Audio_DisableCommandQueue(void) {
    s32 i;

    D_80091A10 = 0;
    for (i = 0; i < 10; i++) {
        gAudioCommandQueue[i] = 0;
    }
    D_80091A24 = 0;
    D_80091A28 = 0;
}

void Audio_UpdateCommandQueue(void) {
    u32 command;

    if ((u8)D_80091A0C && (u8)D_80091A10 && D_80091A28 < D_80091A24) {
        if (D_80091A30 != 0) {
            D_80091A30--;
        } else if (AudioThread_GetSamplePosUntilEnd(4, 1, 0) == 0) {
            command = gAudioCommandQueue[D_80091A28 % 10];
            if (command >= 0x10000) {
                switch (command & 0xFFFF0000) {
                    case 0x10000000:
                        D_80091A30 = command & 0xFFFF;
                        break;
                    case 0x20000000:
                        D_80091A34 = 1;
                        break;
                }
            } else if (command != 0) {
                Audio_QueueDeferredSound(command, 0, 127);
            }
            D_80091A28++;
        }
    }
    if (D_80091A1C && D_80091A34) {
        if (D_80091A20 == 0) {
            if (D_800D1B88[0]->unk26 == 0 || D_800D1B88[1]->unk26 == 0 || D_80091A44 != 0) {
                D_80091A20 = 598;
            }
        }
        if (D_80091A20 == 1) {
            Audio_QueueCommand(0x20E2);
        } else if (D_80091A20 == 600) {
            Audio_QueueCommand(0x20E3);
        } else if (D_80091A20 == 1200) {
            Audio_QueueCommand(0x20E4);
            D_80091A20 = 2;
        }
        D_80091A20++;
    }
}

/* Stores move `arg1` (0 when not positive) as side `arg0`'s selected move in D_800D1B90 (sides 0 and 1 only).
 * BattleMove_ResolveSelectedMoves (//@src/fragments/battle_engine/fragment79_393CA0.c) passes the move each side resolved this turn; Announcer_CommentOnTurnResult compares it with 214 (Sleep Talk) when it handles battle event 168. */
void Announcer_SetSelectedMove(s32 arg0, s32 arg1) { s32 *p0 = &arg0; *p0 = arg0; arg0 &= 0xFF; if (arg0 < 2) { if (arg1 <= 0) D_800D1B90[arg0] = 0; else D_800D1B90[arg0] = arg1; } }

/* Queues announcer line arg0 in the battle audio command queue, ORing in the voice bank chosen by arg1
 * (1: 0x3000, 2: 0x2000, 0: none); any other arg1 queues nothing. No caller found. */
void Announcer_QueueLineWithBank(s32 arg0, s32 arg1) {
    switch (arg1) {
        case 1:
            arg0 |= 0x3000;
            break;
        case 2:
            arg0 |= 0x2000;
            break;
        case 0:
            break;
        default:
            return;
    }
    Audio_QueueCommand(arg0);
}

/* Returns 1 while sequence player 4, channel 1, layer 0 still has samples left to play (AudioThread_GetSamplePosUntilEnd(4, 1, 0)), else 0.
 * Announcer lines play on that channel (the PC port's subtitles.c observes them there) and Audio_UpdateCommandQueue waits on the same check before the next line. No caller found statically. */
s32 Announcer_IsSpeaking(void) {
    if (AudioThread_GetSamplePosUntilEnd(4, 1, 0) != 0) {
        return 1;
    }
    return 0;
}

s32 Party_CountLivingGroupMembers(u8 *party) {
    u32 i;
    u8 first_count;
    s32 same_group;
    u8 count;

    count = 0;
    if (party[0x12] != 0) {
        first_count = party[3];
        if (party[0xA] < first_count) {
            same_group = 0;
        } else {
            same_group = 1;
        }
        if (same_group == 0) {
            s32 prefix_limit;
            i = 0;
            prefix_limit = first_count;
            if (first_count != 0) {
                do {
                    if (((PartyCountMember *)(party + 24))[i].hp > 0) {
                        count++;
                    }
                    i++;
                } while (i < prefix_limit);
            }
        } else {
            for (i = first_count; i < party[7]; i++) {
                if (((PartyCountMember *)(party + 24))[i].hp > 0) {
                    count++;
                }
            }
        }
    } else {
        count = party[9];
    }
    return count;
}

