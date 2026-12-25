#include "global.h"
#include "fragment38.h"
#include "4CC20.h"
#include "638E0.h"
#include "641E0.h"
#include "fragments/pokemon_lab_support/fragment29.h"
#include "fragment30_globals.h"
#include "pokemon.h"
#include "items.h"


s32 func_88902B70(u8 *arg0) {
    s32 var_v1;

    var_v1 = 0;
loop_1:
    if ((*(u8 *)((u8 *)(&arg0[var_v1]) + (2))) != 0) {
        var_v1 = (var_v1 + 1) & 0xFF;
        if (var_v1 < 4) {
            goto loop_1;
        }
    }
    return var_v1;
}

s32 func_88902BA0(void *arg0, u8 arg1) {
    s32 index = 0;
loop:
    if (arg1 == ((u8 *)arg0)[index + 2]) {
        return 1;
    }
    index = (index + 1) & 0xFF;
    if (index < 4) {
        goto loop;
    }
    return 0;
}

extern s32 func_88902B70(u8 *); extern u8 Move_GetBasePp(u8); void func_88902BE0(u8 *arg0, u8 arg1) { s32 i = func_88902B70(arg0); if (i < 4) i &= 0xff; else i = (u8)D_889041A0; *(u8 *)(arg0 + i + 2) = arg1; *(u8 *)(arg0 + i + 0x18) = Move_GetBasePp(arg1); }

// The type-color helper writes three RGB bytes and returns their destination.
//@src/fragments/29/fragment29_166060.c
const char D_88903FE0[] = "<COL1,PUSH,%d,%d,%d,255>%s<COL1,POP>";
char *LabPC_FormatColoredMoveName(char *output, u8 move) {
    LabPCMoveNameColor color;

    func_88000510(&color, move == 252 ? 0 : Move_GetType(move));
    sprintf(output, D_88903FE0, color.red, color.green, color.blue,
        move == 252 ? Text_GetString(69, 19) : (const char *)Move_GetName(move));
    return output;
}

extern u8 func_8005D92C(s32 index);
s32 func_88902CF0(void *arg0, u8 *arg1, s8 arg2) {
    s32 dispatch;
    u8 *p;
    u8 ret;

    dispatch = func_8005D92C(arg2) & 0xFF;
    p = *(u8 **)arg0;
    while (p[0] != 0 && p[0] <= arg1[0x1D]) {
        if (arg1[0x1D] == p[0] && func_88902BA0(arg1, p[1]) == 0) {
            switch (dispatch) {
                case 1:
                case 2:
                case 3:
                    p = *(u8 **)arg0;
                    if (p[2] & 1) {
                        ret = p[1];
                        *(u8 **)arg0 = p + 3;
                        return ret;
                    }
                    break;
                case 4:
                    p = *(u8 **)arg0;
                    if (p[2] & 2) {
                        ret = p[1];
                        *(u8 **)arg0 = p + 3;
                        return ret;
                    }
                    break;
                case 5:
                case 6:
                    p = *(u8 **)arg0;
                    if (p[2] & 4) {
                        ret = p[1];
                        *(u8 **)arg0 = p + 3;
                        return ret;
                    }
                    break;
                default:
                    p = *(u8 **)arg0;
                    if (p[2] & 8) {
                        ret = p[1];
                        *(u8 **)arg0 = p + 3;
                        return ret;
                    }
                    break;
            }
        }
        *(u8 **)arg0 = *(u8 **)arg0 + 3;
        p = *(u8 **)arg0;
    }
    return 0;
}

s32 func_88902E4C(u32 *cursor, u8 *pokemon, s8 slot) {
    *cursor = Pokemon_GetLearnset(pokemon[0]);
    return func_88902CF0(cursor, pokemon, slot);
}

extern void GbSave_ReadRtcTimeWithSavedOffset(s32, s32, s32, s32, s32);

s32 LabPC_FindLevelUpEvolution(u8 *pokemon, s32 use_clock) {
    u8 *rule;
    u16 days;
    u8 hour;
    u8 minute;
    u8 second;

    rule = (u8 *)Pokemon_GetEvolutions(pokemon[0]);
    if (rule != NULL && pokemon[1] != EVERSTONE) {
        while (rule[0] != 0) {
            switch (rule[0]) {
            case 1:
                if (pokemon[29] >= rule[1]) {
                    return rule[2];
                }
                break;
            case 3:
                if (func_8800005C() != 0) {
                    break;
                }
                if (pokemon[28] >= 221) {
                    if (rule[1] == 1) {
                        return rule[2];
                    }
                    if (use_clock != 0) {
                        GbSave_ReadRtcTimeWithSavedOffset((u8)D_88006868, (s32)&days, (s32)&hour, (s32)&minute, (s32)&second);
                        if (hour >= 4 && hour < 18) {
                            return ESPEON;
                        }
                        return UMBREON;
                    }
                    return rule[2];
                }
                break;
            case 5:
                if (func_8800005C() != 0 || pokemon[29] < rule[1]) {
                    break;
                }
                if (*(u16 *)(pokemon + 44) < *(u16 *)(pokemon + 42)) {
                    return rule[2];
                }
                break;
            case 6:
                if (func_8800005C() != 0 || pokemon[29] < rule[1]) {
                    break;
                }
                if (*(u16 *)(pokemon + 42) < *(u16 *)(pokemon + 44)) {
                    return rule[2];
                }
                break;
            case 7:
                if (func_8800005C() != 0 || pokemon[29] < rule[1]) {
                    break;
                }
                if (*(u16 *)(pokemon + 44) == *(u16 *)(pokemon + 42)) {
                    return rule[2];
                }
                break;
            }
            rule += 3;
        }
    }
    return 0;
}

u8 func_88903084(u8 arg0) { u8 result = 0; switch (arg0) { case NIDORINA: result=NIDOQUEEN; break; case NIDORINO: result=NIDOKING; break; case CLEFAIRY: result=CLEFABLE; break; case JIGGLYPUFF: result=WIGGLYTUFF; break; default: break; } return result; }

u8 LabPC_FindFireStoneEvolution(u8 species) {
    u8 result = 0;

    switch (species) {
    case EEVEE:
        result = FLAREON;
        break;
    case VULPIX:
        result = NINETALES;
        break;
    case GROWLITHE:
        result = ARCANINE;
        break;
    }
    return result;
}

u8 func_8890311C(u8 arg0) {
    u8 result = 0;
    if (arg0 != PIKACHU) {
        if (arg0 == EEVEE) {
            result = JOLTEON;
        }
    } else {
        result = RAICHU;
    }
    return result;
}

u8 LabPC_FindWaterStoneEvolution(u8 species) {
    u8 result = 0;

    switch (species) {
    case EEVEE:
        result = VAPOREON;
        break;
    case POLIWHIRL:
        result = POLIWRATH;
        break;
    case SHELLDER:
        result = CLOYSTER;
        break;
    case STARYU:
        result = STARMIE;
        break;
    }
    return result;
}

u8 LabPC_FindLeafStoneEvolution(u8 species) {
    u8 result = 0;

    switch (species) {
    case WEEPINBELL:
        result = VICTREEBEL;
        break;
    case EXEGGCUTE:
        result = EXEGGUTOR;
        break;
    case GLOOM:
        result = VILEPLUME;
        break;
    }
    return result;
}

u8 func_889031EC(u8 arg0) { u8 result = 0; switch (arg0) { case GLOOM: result=BELLOSSOM; break; case SUNKERN: result=SUNFLORA; break; default: break; } return result; }

extern u8 func_8005D92C(s32 index);
s32 func_88903220(u8 *arg0, s8 arg1) {
    u8 result = 0;

    if ((arg0[0x1E] & 1) == 0) {
        if (arg0[1] != EVERSTONE) {
            switch (arg0[0]) {
                case KADABRA: result = ALAKAZAM; break;
                case MACHOKE: result = MACHAMP; break;
                case GRAVELER: result = GOLEM; break;
                case HAUNTER: result = GENGAR; break;
            }
            if (result == 0) {
                if (fragment29_main(func_8005D92C(arg1)) == 0) {
                    switch (arg0[0]) {
                        case POLIWHIRL:
                            if (arg0[1] == KINGS_ROCK) result = POLITOED;
                            break;
                        case SLOWPOKE:
                            if (arg0[1] == KINGS_ROCK) result = SLOWKING;
                            break;
                        case ONIX:
                            if (arg0[1] == METAL_COAT) result = STEELIX;
                            break;
                        case SCYTHER:
                            if (arg0[1] == METAL_COAT) result = SCIZOR;
                            break;
                        case SEADRA:
                            if (arg0[1] == DRAGON_SCALE) result = KINGDRA;
                            break;
                        case PORYGON:
                            if (arg0[1] == UP_GRADE) result = PORYGON2;
                            break;
                    }
                }
            }
        }
    }
    return result;
}
