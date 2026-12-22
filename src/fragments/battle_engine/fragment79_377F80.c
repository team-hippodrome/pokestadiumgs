#include "global.h"
#include "fragment79.h"
#include "moves.h"

// Queues animation ID arg0 (a MoveAnimRecord index) for func_841052AC and stores the
// two participants it is played between in D_84190198 and D_8419019C.
// func_841088CC (mode 1) is called as (move, attacker, opponent) and func_841087B8
// (mode 2) as (move, opponent, attacker), so D_84190198 and D_8419019C swap roles
// between the modes; D_84190194 ends up as the attacker in both, the participant
// whose byte at 0x618 holds the move ID.
//@src/fragments/battle_engine/fragment79_381170.c
void func_841086F0(s32 arg0, ActivePokemon *arg1, ActivePokemon *arg2) {
    D_84190180 = arg0;
    D_84190184 = 1;
    D_84190194 = arg1;
    D_84190198 = arg1;
    D_8419019C = arg2;
    D_841901B8 = 0;
}

extern u32 D_84190188;
void func_84108728(s32 arg0, ActivePokemon *arg1, ActivePokemon *arg2) {
    func_841086F0(arg0, arg1, arg2);
    D_84190188 = 0;
}

extern u32 D_84190188;

void func_8410874C(s32 arg0, ActivePokemon *arg1, ActivePokemon *arg2) {
    func_841086F0(arg0, arg1, arg2);
    D_84190194 = arg2;
    D_84190188 = 2;
    D_841901B8 = 1;
}
void func_8410878C(s32 arg0, ActivePokemon *arg1, ActivePokemon *arg2) {
    D_84190194 = arg2;
    D_84190188 = 2;
    D_841901B8 = 1;
}
void func_841089D8(s32 arg0);
void func_841087B8(s32 arg0, ActivePokemon *arg1, ActivePokemon *arg2) {
    if ((D_84193DD0->animFlags & 7) == 1) {
        switch (arg0) { /* irregular */
        case GROWL:
            func_8410874C(arg0, arg1, arg2);
            return;
        case SING:
            func_8410874C(arg0, arg1, arg2);
            return;
        case SUPERSONIC:
            func_8410874C(arg0, arg1, arg2);
            return;
        case HYPNOSIS:
            func_8410874C(arg0, arg1, arg2);
            return;
        case SCREECH:
            func_8410874C(arg0, arg1, arg2);
            return;
        case SNORE:
            func_8410874C(arg0, arg1, arg2);
            return;
        case SURF:
            func_8410878C(arg0, arg1, arg2);
            return;
        case PERISH_SONG:
            func_8410874C(arg0, arg1, arg2);
            return;
        default:
            func_841089D8(1);
            return;
        }
    } else {
        func_8410874C(arg0, arg1, arg2);
    }
}

extern u32 D_84190188;
extern u32 D_841901A8;
void func_841088CC(s32 arg0, ActivePokemon *arg1, ActivePokemon *arg2) {
    func_841086F0(arg0, arg1, arg2);
    D_84190188 = 1;
    if (arg0 == DIG) {
        D_841901A8 = 1;
    }
}

// Second queue: animation ID arg0 for participant arg1, run by func_8410545C. Its IDs
// are the non-move records (252 and up).
void func_8410890C(s32 arg0, ActivePokemon *arg1) {
    D_8419018C = arg0;
    D_84190190 = 1;
    D_84190194 = arg1;
    if (arg0 == 0x12C) {
        D_841901A4 = 1;
    }
}

void func_84108940(Vec3f *arg0, s32 arg1) {
    Vec3f *p = &D_8418C958[arg1];
    arg0->x = p->x;
    arg0->y = p->y;
    arg0->z = p->z;
}

void func_84108974(s32 arg0) {
    s32 one = 1;
    if ((D_841901A8 != 0) && (arg0 == one) && (one == D_84190188) && (D_84190180 == DIG)) {
        func_8410890C(0x12D, D_84190194);
        D_841901A8 = 0;
    }
}
void func_841089D8(s32 arg0) {
    func_84105E3C(arg0);
    func_841003AC(arg0);
    func_84109460(arg0);
    func_84108974(arg0);
}

/* mkdraft:func_84108A10 begin */

void func_84108A10(ActivePokemon *arg0) {
    s32 i;
    Particle *record;
    S1_unk_D_86002F58_004_000 *obj;

    record = D_8418C950;
    for (i = 0; i < PARTICLE_COUNT; i++) {
        if ((record->inUse != 0) && (func_84100054(record, 0x10000) != 0) && (arg0 == record->unk_08)) {
            func_84100030(record, 0x10080U);
            if (func_84100054(record, 0x8000) != 0) {
                func_84100348(record);
                obj = record->unk_0C;
                if (obj != NULL) {
                    obj->unk_000.unk_01 &= ~1;
                }
            }
        }
        record++;
    }
}
/* mkdraft:func_84108A10 end */

/* mkdraft:func_84108AF8 begin */

void func_84108AF8(ActivePokemon *arg0) {
    s32 index;
    Particle *entry;
    unk_Particle_10 *child;
    unk_Particle_10 *object;
    u8 result;

    entry = D_8418C950;
    for (index = 0; index < PARTICLE_COUNT; index++, entry++) {
        if ((entry->inUse != 0) && (func_84100054(entry, 0x10000) != 0) && (entry->unk_08 == arg0)) {
            result = 0;
            // IDO folds the second read of unk_10 into a copy of the first, which keeps
            // the pointer live in a second callee-saved register across the
            // func_8411E1F8 calls.
            object = entry->unk_10;
            child = entry->unk_10;
            if (((D_84193DD0->sides[func_8411E1F8(arg0)].status & 7) != 0) &&
                (child != NULL) && (child->unk_14 != NULL)) {
                if (child->unk_14->unk_00 == 18) {
                    result = 1;
                }
            }
            if (((D_84193DD0->sides[func_8411E1F8(arg0)].status == 0x20) &&
                 (object != NULL) && (object->unk_14 != NULL)) &&
                (object->unk_14->unk_00 == 317)) {
                result = 1;
            }
            if (((D_84193DD0->sides[func_8411E1F8(arg0)].flags & BATTLE_SNAPSHOT_SIDE_FLAG_UNDERGROUND) != 0) &&
                (object != NULL) && (object->unk_14 != NULL)) {
                if (object->unk_14->unk_00 == 211) {
                    result = 1;
                }
            }
            if (result == 0) {
                func_84100030(entry, 0x10080);
                if (func_84100054(entry, 0x8000) != 0) {
                    func_84100348(entry);
                    if (entry->unk_0C != NULL) {
                        entry->unk_0C->unk_000.unk_01 &= ~1;
                    }
                }
            }
        }
    }
}
/* mkdraft:func_84108AF8 end */

/* mkdraft:func_84108CE8 begin */

void func_84108CE8(ActivePokemon *arg0) {
    unk_Particle_10_014 *temp_v1;
    s32 var_s1;
    Particle *var_s0;
    unk_Particle_10 *temp_v0;
    S1_unk_D_86002F58_004_000 *temp_v0_2;

    var_s0 = D_8418C950;
    for (var_s1 = 0; var_s1 != PARTICLE_COUNT; var_s0++) {
        if ((var_s0->inUse != 0) && (func_84100054(var_s0, 0x10000) != 0) && (arg0 == var_s0->unk_08) &&
            ((temp_v0 = var_s0->unk_10, (temp_v0 == NULL)) || (temp_v1 = temp_v0->unk_14, (temp_v1 == NULL)) ||
             (temp_v1->unk_00 != 0xD3))) {
            func_84100030(var_s0, 0x10080);
            if (func_84100054(var_s0, 0x8000) != 0) {
                func_84100348(var_s0);
                if (0) {
                } // karodo: empty block after the call; without it IDO colors the 0xC pointer v1 instead of v0
                temp_v0_2 = var_s0->unk_0C;
                if (temp_v0_2 != NULL) {
                    temp_v0_2->unk_000.unk_01 &= ~1;
                }
            }
        }
        var_s1 += 1;
    }
}
/* mkdraft:func_84108CE8 end */

void func_84108E00(ActivePokemon *arg0, s32 arg1) {
    unk_Particle_10_014 *temp_v1;
    s32 var_s1;
    unk_Particle_10 *temp_v0;
    S1_unk_D_86002F58_004_000 *temp_v0_2;
    Particle *var_s0;

    var_s0 = D_8418C950;
    var_s1 = 0;
    do {
        if ((var_s0->inUse != 0) && (arg0 == var_s0->unk_08)) {
            switch (arg1) {
            case 0:
                temp_v0 = var_s0->unk_10;
                if (temp_v0 != NULL) {
                    temp_v1 = temp_v0->unk_14;
                    if ((temp_v1 != NULL) && (temp_v1->unk_00 == 0xD3)) {
                        temp_v0_2 = var_s0->unk_0C;
                        if (temp_v0_2 != NULL) {
                            temp_v0_2->unk_000.unk_01 &= ~1;
                        }
                    }
                }
                break;
            case 1:
                temp_v0 = var_s0->unk_10;
                if (temp_v0 != NULL) {
                    temp_v1 = temp_v0->unk_14;
                    if ((temp_v1 != NULL) && (temp_v1->unk_00 == 0x13D)) {
                        temp_v0_2 = var_s0->unk_0C;
                        if (temp_v0_2 != NULL) {
                            temp_v0_2->unk_000.unk_01 &= ~1;
                        }
                    }
                }
                break;
            case 2:
                temp_v0 = var_s0->unk_10;
                if (temp_v0 != NULL) {
                    temp_v1 = temp_v0->unk_14;
                    if ((temp_v1 != NULL) && (temp_v1->unk_00 == 0x12)) {
                        func_84100020(var_s0, 0x100000);
                    }
                }
                break;
            }
        }
        var_s1 += 1;
        var_s0++;
    } while (var_s1 != PARTICLE_COUNT);
}
void func_84108F88(ActivePokemon *arg0, s32 arg1) {
    Particle *record;
    unk_Particle_10 *temp;
    S1_unk_D_86002F58_004_000 *obj;
    unk_Particle_10_014 *id;
    s32 found;
    s32 i;

    record = D_8418C950;
    found = 0;
    i = 0;
    do {
        if ((record->inUse != 0) && (record->unk_08 == arg0)) {
            switch (arg1) {
            case 0:
                temp = record->unk_10;
                if (temp != NULL) {
                    id = temp->unk_14;
                    if ((id != NULL) && (id->unk_00 == 211)) {
                        obj = record->unk_0C;
                        if (obj != NULL) {
                            obj->unk_000.unk_01 |= 1;
                            found = 1;
                        }
                    }
                }
                break;
            case 1:
                temp = record->unk_10;
                if (temp != NULL) {
                    id = temp->unk_14;
                    if ((id != NULL) && (id->unk_00 == 317)) {
                        obj = record->unk_0C;
                        if (obj != NULL) {
                            obj->unk_000.unk_01 |= 1;
                            found = 1;
                        }
                    }
                }
                break;
            case 2:
                temp = record->unk_10;
                if (temp != NULL) {
                    id = temp->unk_14;
                    if ((id != NULL) && (id->unk_00 == 18)) {
                        func_84100030(record, 0x100000);
                        found = 1;
                    }
                }
                break;
            }
        }
        i++;
        if (found) {
            return;
        }
        record++;
    } while (i != PARTICLE_COUNT);
}

void func_84109118(s32 arg0) {
    Particle *record;
    s32 i;
    s32 flag;

    record = D_8418C950;
    if (arg0 == 1) {
        func_84105E3C();
        func_8410890C(287, D_84190194);
        return;
    }
    flag = 0x40080;
    for (i = 0; i != PARTICLE_COUNT; i++) {
        if (record->inUse != 0) {
            if (func_84100054(record, 0x40000) != 0) {
                func_84100030(record, flag);
            }
        }
        record++;
    }
}

void func_841091CC(void) {
    s32 index;

    D_841901B4 = 0;
    for (index = 0; index < 8; index++) {
        D_841901C0[index] = NULL;
        D_841901E0[index] = NULL;
    }
    D_841901AC = 0;
    D_841901B0 = 0;
}
/* mkdraft:func_8410922C begin */

void func_8410922C(s32 arg0) {
    D_84183700[arg0](arg0);
    if (D_841901B4 >= 8) {
        D_841901B4 = 0;
    }
    // FAKE: dead address comparison forces IDO to materialize the destination base with `la`
    // (lui+addiu+addu) while the source load stays folded (lui %hi + addu + lw %lo); without
    // this line the store folds too and the function is 34 instructions (score 955).
    if (&D_841901C0[D_841901B4] == NULL) {
    }
    D_841901C0[D_841901B4] = D_84183778[arg0];
    D_841901E0[D_841901B4] = D_841837F0[arg0];
    D_841901B4 += 1;
}
/* mkdraft:func_8410922C end */

/* mkdraft:func_841092B8 begin */
void func_841092B8(S1_unk_D_86002F34_00C *arg0) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if ((D_841901C0[i] != NULL) && (D_841901C0[i]() != 0)) {
            D_841901C0[i] = NULL;
            D_841901E0[i] = NULL;
        }
    }
}
/* mkdraft:func_841092B8 end */

/* mkdraft:func_8410933C begin */
void func_8410933C(S1_unk_D_86002F34_00C *arg0) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (D_841901E0[i] != NULL) {
            D_841901E0[i]();
        }
    }
}
/* mkdraft:func_8410933C end */

void func_84109394(void) {
    s32 i;

    D_841901B4 = 0;
    for (i = 0; i < 8; i++) {
        D_841901C0[i] = NULL;
        D_841901E0[i] = NULL;
    }
}

void func_841093E8(void) {
    s32 var_v0;

    D_841901B4 = 0;
    for (var_v0 = 0; var_v0 < 8; var_v0++) {
        D_841901C0[var_v0] = NULL;
        D_841901E0[var_v0] = NULL;
    }
    D_841901AC = 0;
    D_841901B0 = 0;
    func_84156820();
}

void func_84109460(s32 arg0) {
    if (arg0 == 0) {
        if (D_841901AC == 0) {
            func_84109394();
        }
    } else {
        func_841093E8();
    }
}
S1_unk_D_86002F34_00C *func_841094A4(void) { return D_84190090; }
s32 BattleAnim_GetSecondaryOwnerSpecies(void) { return func_8411EF5C(D_84190198); }
void func_841094D4(u32 arg0) { D_841901B0 = arg0; }
u32 func_841094E0(void) { return D_841901B0; }
u32 func_841094EC(void) { return D_841901B8; }
f32 func_841094F8(void) {
    f32 var_ft1;
    u32 temp_v0;

    temp_v0 = func_8411EE54(D_84190194);
    var_ft1 = (f32)temp_v0;
    return var_ft1 * D_84188E20;
}
f32 func_84109544(void) {
    f32 var_ft1;
    u32 temp_v0;

    temp_v0 = func_8411EE54(D_84190198);
    var_ft1 = (f32)temp_v0;
    return var_ft1 * D_84188E24;
}
f32 func_84109590(void) {
    f32 var_ft1;
    u32 temp_v0;

    temp_v0 = func_8411EE54(D_8419019C);
    var_ft1 = (f32)temp_v0;
    return var_ft1 * D_84188E28;
}
f32 func_841095DC(void) {
    f32 var_ft1;
    u32 temp_v0;

    temp_v0 = func_8411E358(D_84190194, D_8419018C);
    var_ft1 = (f32)temp_v0;
    return var_ft1 * D_84188E2C;
}

extern Vec3f *ParticleMath_RotateVec3fY(Vec3f *, Vec3f, Vec3s);
void func_84109630(ActivePokemon *arg0, Vec3f *pos) {
    Vec3f offset;
    Vec3f rotated;

    offset.x = (s8)func_8411EE5C(arg0);
    offset.y = (s8)func_8411EE64(arg0);
    offset.z = (s8)func_8411EE6C(arg0);
    ParticleMath_RotateVec3fY(&rotated, offset, arg0->displayObject.unk_01E);
    pos->x += rotated.x;
    pos->y += rotated.y;
    pos->z += rotated.z;
}
void func_8410971C(Vec3f *arg0) {
    if (GeoRender_FindAnchorPosition(&D_84190194->displayObject, func_8411E21C(D_84190194), arg0) == NULL) {
        func_8411DCCC(D_84190194, arg0);
    }
    func_84109630(D_84190194, arg0);
}
void func_84109780(Vec3f *arg0) {
    if (GeoRender_FindAnchorPosition(&D_84190198->displayObject, func_8411E21C(D_84190198), arg0) == NULL) {
        func_8411DCCC(D_84190198, arg0);
    }
    func_84109630(D_84190198, arg0);
}
s32 func_841097E4(Vec3f *arg0) {
    if (GeoRender_FindAnchorPosition(&D_8419019C->displayObject, func_8411E22C(D_8419019C), arg0) == NULL) {
        func_8411DCCC(D_8419019C, arg0);
    }
    func_84109630(D_8419019C, arg0);
}

void func_84109848(Vec3f *arg0) {
    func_8411DCCC(D_84190194, arg0);
    func_84109630(D_84190194, arg0);
}

void func_84109884(Vec3f *arg0) {
    func_8411DCCC(D_84190198, arg0);
    func_84109630(D_84190198, arg0);
}

void func_841098C0(Vec3f *arg0) {
    func_8411DCCC(D_8419019C, arg0);
    func_84109630(D_8419019C, arg0);
}
/* mkdraft:func_841098FC begin */

void func_841098FC(Vec3f *arg0) {
    if (GeoRender_FindAnchorPosition(&D_8419019C->displayObject, func_8411E22C(D_8419019C), arg0) == 0) {
        arg0->x = D_8419019C->displayObject.unk_024.x;
        arg0->z = D_8419019C->displayObject.unk_024.z;
    }
    arg0->y = D_8419019C->displayObject.unk_024.y + func_8411E1BC(D_8419019C);
    func_84109630(D_8419019C, arg0);
    if (D_84193DD0->sides[func_8411E1F8(D_8419019C)].flags & 4) {
        arg0->z = 0.0f;
        if (arg0->y >= 30.0f) {
            arg0->y = 30.0f;
        }
    }
    if (arg0->y < 0.0f) {
        arg0->y = 0.0f;
    } else if (arg0->y > 200.0f) {
        arg0->y = 200.0f;
    }
}
/* mkdraft:func_841098FC end */

void func_84109A18(ActivePokemon *arg0, Vec3f *pos) {
    Vec3f offset;
    Vec3f rotated;

    offset.x = (s8)func_8411E46C(arg0, D_8419018C);
    offset.y = (s8)func_8411E580(arg0, D_8419018C);
    offset.z = (s8)func_8411ED40(arg0, D_8419018C);
    ParticleMath_RotateVec3fY(&rotated, offset, arg0->displayObject.unk_01E);
    pos->x += rotated.x;
    pos->y += rotated.y;
    pos->z += rotated.z;
}

void func_84109B1C(Vec3f *arg0) {
    if (GeoRender_FindAnchorPosition(&D_84190194->displayObject, func_8411E244(D_84190194, D_8419018C), arg0) == NULL) {
        func_8411DCCC(D_84190194, arg0);
    }
    func_84109A18(D_84190194, arg0);
}
// OwnerLinkedFourStream_Start passes position by value and consumes a particle handle.
//@src/fragments/79/fragment79_3D4060.c
//! bug Retail stub falls through without defining its return value.
u8 *func_84109B88(Vec3f position, u8 kind) {}
void func_84109B9C(u8 *arg0) {}

void func_84109BA4(u8 *particle, Vec3f position) {}
