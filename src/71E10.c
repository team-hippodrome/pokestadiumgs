#include "global.h"
#include "71E10.h"
#include "728D0.h"


/* Returns bit 30 of rules arg0's flag word (+0x40), set when the same species may appear twice, or 0 for NULL.
 * func_800714E8 and TeamRules_ValidateSelection skip the duplicate-species check when it is set. */
s32 Rules_AllowsDuplicateSpecies(u8 *arg0) { return arg0 ? ((((unk_func_80071210 *)arg0)->unk_40 << 1) >> 31) : 0; }

/* Returns bit 29 of rules arg0's flag word (+0x40), set when two Pokemon may hold the same item, or 0 for NULL.
 * func_800714E8 and TeamRules_ValidateSelection skip the duplicate-item check when it is set. */
s32 Rules_AllowsDuplicateItems(u8 *arg0) { return arg0 ? ((((unk_func_80071210 *)arg0)->unk_40 << 2) >> 31) : 0; }

/* Returns 1 when rules arg0's id (+0x34) is 1-4. In D_8009F828 those four rule sets share cup image 11 and
 * have no level limits (the Challenge Cup's four classes); Fragment7_HandleTeamPartActions takes the rental part for them. */
s32 Rules_IsChallengeCup(u8 *arg0) {
    s16 value = ((unk_func_80071210 *)arg0)->unk_34;

    return value > 0 && value < 5;
}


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

s32 func_8007131C(R *arg0){s32 result=0; s32 count=0; s32 i,j,k; R *p=arg0; while(count<6){if(p->pad[0]==0||p->pad[0]>=0xFC)break;result+=p->value;count++;p++;} for(i=0;i<count;i++)for(j=i+1;j<count;j++)for(k=j+1;k<count;k++){s32 v=arg0[i].value+arg0[j].value+arg0[k].value;if(result>=v)result=v;}return result;}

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

/* Returns 1 when arg1 is within rules arg0's level-sum limit (+0x38), when the limit is 0 or arg0 is NULL.
 * TeamRules_ValidateSelection passes the sum of the three lowest levels. */
s32 Rules_IsLevelSumWithinLimit(void *arg0, s32 arg1) {
    u16 temp_v1;

    if ((arg0 == NULL) || (temp_v1 = ((unk_func_80071210 *)arg0)->unk_38, (temp_v1 == 0))) {
        return 1;
    }
    return (s32) temp_v1 >= arg1;
}

/* Returns preset battle rules `arg0` (0..14) from D_8009F828, or NULL. */
s32 BattleRules_GetPreset(s32 arg0) { extern s32 D_8009F828[]; if (arg0 < 0 || arg0 >= 0xF) return 0; return D_8009F828[arg0]; }

s32 func_800718E4(u8 *arg0) { return ResourceManager_LoadImage(arg0 != NULL ? ((unk_func_80071210 *)arg0)->unk_3A : 8); }

s16 func_80071914(void *arg0) {
    return arg0 ? ((unk_func_80071210 *)arg0)->unk_3C : -1;
}
