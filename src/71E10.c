#include "global.h"
#include "71E10.h"
#include "728D0.h"


/* Returns bit 30 of rules arg0's flag word (+0x40), or 0 for NULL. When it is 0 the team checks (event battle team
 * validation, team entry) reject a team that holds the same species twice. */
s32 Rules_AllowsDuplicateSpecies(u8 *arg0) { return arg0 ? ((((unk_func_80071210 *)arg0)->unk_40 << 1) >> 31) : 0; }

/* Returns bit 29 of rules arg0's flag word (+0x40), or 0 for NULL. When it is 0 the team checks (event battle team
 * validation, team entry) reject two Pokemon holding the same item. */
s32 Rules_AllowsDuplicateItems(u8 *arg0) { return arg0 ? ((((unk_func_80071210 *)arg0)->unk_40 << 2) >> 31) : 0; }

/* Returns 1 when rules arg0's id (+0x34) is 1-4: the four rule sets of the Stadium cup with four classes and no level
 * limits (BattleSetup_GetRulesForRoom gives them to cup 2's rooms 1-4), the Challenge Cup with its rental Pokemon. The
 * mobile stadium team swap copies the rental part for them. */
s32 Rules_IsChallengeCup(u8 *arg0) {
    s16 value = ((unk_func_80071210 *)arg0)->unk_34;

    return value > 0 && value < 5;
}


/*
 * Returns 0 when arg1 >= 0xFB. When arg0 is nonzero, returns 1 only if arg2 lies between the struct's unk_36 and unk_37 bytes and
 * BitArray_Test accepts arg1 for the table at unk_14. When arg0 is 0, returns 1.
 * Called by func_800712DC (same file), func_8130456C (//@src/fragments/team_entry/fragment14_FAD40.c) and
 * func_81307600 (//@src/fragments/team_entry/fragment14_FF070.c).
 */
s32 func_8007126C(s32 arg0, s32 arg1, s32 arg2) {
    if (arg1 >= 0xFB) {
        return 0;
    }
    if (arg0 != 0) {
        return arg2 >= ((unk_func_80071210 *)arg0)->unk_36 &&
               arg2 <= ((unk_func_80071210 *)arg0)->unk_37 &&
               BitArray_Test((s32)((unk_func_80071210 *)arg0)->unk_14, arg1) != 0;
    } else {
        return 1;
    }
}

/*
 * Reads the entry's pad[0] byte as a 1-based index; returns 0 when it is zero, otherwise func_8007126C(arg0, index - 1, value).
 * Called by func_800714E8 (same file).
 * Unreachable in US: only caller func_800714E8 (same file) has no static callers.
 */
s32 func_800712DC(s32 arg0, void *arg1) {
    u8 value = ((R *)arg1)->pad[0];
    s32 result = 0;
    if (value <= 0) goto empty;
    result = func_8007126C(arg0, value - 1, ((R *)arg1)->value);
    goto finish;
empty:
    result = 0;
finish:
    return result;
}

/*
 * Sums the value field of up to six consecutive entries, stopping at an entry whose pad[0] is 0 or at least 0xFC. Returns the sum.
 * Called by func_800714E8 (same file).
 * Unreachable in US: only caller func_800714E8 (same file) has no static callers.
 */
s32 func_8007131C(R *arg0){s32 result=0; s32 count=0; s32 i,j,k; R *p=arg0; while(count<6){if(p->pad[0]==0||p->pad[0]>=0xFC)break;result+=p->value;count++;p++;} for(i=0;i<count;i++)for(j=i+1;j<count;j++)for(k=j+1;k<count;k++){s32 v=arg0[i].value+arg0[j].value+arg0[k].value;if(result>=v)result=v;}return result;}

/*
 * Validates the roster array against the rules record at arg0 (unk_38 limit, unk_40 flag bits). Counts the entries with
 * pad[0] != 0 and requires each to pass func_800712DC. Compares the level sum (or func_8007131C) with unk_38, and when
 * the flag bits allow, rejects duplicate pad[0] values and duplicate pad[1] items. Returns 0 on the first failed check,
 * otherwise 1. No caller found in code or data statically.
 */
s32 func_800714E8(void *rules, R *roster) {
    s32 index_or_limit;
    s32 other_index;
    s32 team_count;
    s32 level_sum;

    // Between roster passes, the index temporary carries the chosen level limit.
    level_sum = 0;
    team_count = 0;
    while (team_count < 6) {
        if (roster[team_count].pad[0] == 0) {
            break;
        }
        team_count++;
    }
    if (team_count == 0) {
        return 0;
    }
    if ((((unk_func_80071210 *)rules)->unk_40 >> 31) != 0 && team_count < 6) {
        return 0;
    }
    for (index_or_limit = 0; index_or_limit < team_count; index_or_limit++) {
        level_sum += roster[index_or_limit].value;
        if (func_800712DC((s32)rules, &roster[index_or_limit]) == 0) {
            return 0;
        }
    }
    if ((((unk_func_80071210 *)rules)->unk_40 >> 31) != 0) {
        index_or_limit = level_sum;
    } else {
        index_or_limit = func_8007131C(roster);
    }
    if (((unk_func_80071210 *)rules)->unk_38 < index_or_limit) {
        return 0;
    }
    if (((((unk_func_80071210 *)rules)->unk_40 << 1) >> 31) == 0) {
        for (index_or_limit = 0; index_or_limit < team_count; index_or_limit++) {
            for (other_index = index_or_limit + 1; other_index < team_count; other_index++) {
                if (roster[index_or_limit].pad[0] == roster[other_index].pad[0]) {
                    return 0;
                }
            }
        }
    }
    if (((((unk_func_80071210 *)rules)->unk_40 << 2) >> 31) == 0) {
        for (index_or_limit = 0; index_or_limit < team_count; index_or_limit++) {
            u8 item = roster[index_or_limit].pad[1];
            if (item == 0) {
                continue;
            }
            for (other_index = index_or_limit + 1; other_index < team_count; other_index++) {
                if (roster[other_index].pad[1] == 0) {
                    continue;
                }
                if (item == roster[other_index].pad[1]) {
                    return 0;
                }
            }
        }
    }
    return 1;
}

/* Returns 1 when arg1 is within rules arg0's level-sum limit (+0x38; 155 for the Poke Cup classes), when the limit is
 * 0 or when arg0 is NULL. The event battle team check passes the sum of the three lowest levels of the team. */
s32 Rules_IsLevelSumWithinLimit(void *arg0, s32 arg1) {
    u16 temp_v1;

    if ((arg0 == NULL) || (temp_v1 = ((unk_func_80071210 *)arg0)->unk_38, (temp_v1 == 0))) {
        return 1;
    }
    return (s32) temp_v1 >= arg1;
}

/* Returns preset battle rules `arg0` (0..14) from D_8009F828, or NULL. */
s32 BattleRules_GetPreset(s32 arg0) { extern s32 D_8009F828[]; if (arg0 < 0 || arg0 >= 0xF) return 0; return D_8009F828[arg0]; }

/*
 * Returns ResourceManager_LoadImage applied to the unk_3A byte of arg0, or to 8 when arg0 is NULL. No caller found in code or data statically.
 */
s32 func_800718E4(u8 *arg0) { return ResourceManager_LoadImage(arg0 != NULL ? ((unk_func_80071210 *)arg0)->unk_3A : 8); }

/*
 * Returns the s16 unk_3C field of arg0, or -1 when arg0 is NULL.
 * Called by func_8130251C (//@src/fragments/team_entry/fragment14_FA520.c).
 */
s16 func_80071914(void *arg0) {
    return arg0 ? ((unk_func_80071210 *)arg0)->unk_3C : -1;
}
