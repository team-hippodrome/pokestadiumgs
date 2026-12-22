#include "global.h"
#include "fragment79.h"

s32 func_8411DC80(u16 arg0, s32 *arg1, s32 arg2) {
    arg2 >>= 1;
    while (arg2--) {
        if (arg0 == *(u16 *)arg1) {
            return 1;
        }
        arg1 = (s32 *)((u8 *)arg1 + 2);
    }
    return 0;
}

extern s32 func_8411E1F8(s32);
void func_8411DCCC(ActivePokemon *arg0, f32 *arg1) {
    s32 index;
    arg1[0] = arg0->displayObject.unk_024.x;
    arg1[2] = arg0->displayObject.unk_024.z;
    index = func_8411E1F8((s32)arg0);
    if ((D_84193DD0->sides[index].flags & BATTLE_SNAPSHOT_SIDE_FLAG_FLYING) != 0) {
        arg1[1] = arg0->unk_634.y + 200.0f;
    } else {
        index = func_8411E1F8((s32)arg0);
        if ((D_84193DD0->sides[index].flags & BATTLE_SNAPSHOT_SIDE_FLAG_UNDERGROUND) != 0) {
            arg1[1] = 0.0f;
        } else {
            arg1[1] = arg0->unk_634.y;
        }
    }
}

extern s32 func_8003C9B8();
extern void Vec3f_SetComponentsDuplicate(void *, f32, f32, f32);

// Old-style (K&R) definition: in the retail build func_8411E084 calls
// func_8411DD8C() with no arguments (the retail object does not set a0/a1
// there; //!bug), so the declaration below and this definition cannot be
// prototypes with parameters.

void func_8411DD8C(arg0, arg1)
ActivePokemon *arg0;
void *arg1;
{
    s32 sp24;

    sp24 = D_84183AB0;
    if ((arg0->displayObject.modelId) == 0x5F) {
        Vec3f_SetComponentsDuplicate(arg1, D_841911E0->unk_50.x, D_841911E0->unk_50.y, D_841911E0->unk_50.z);
        return;
    }
    if ((arg0->displayObject.modelId) == 0x33) {
        func_8003C9B8(arg0, 9, arg1);
        return;
    }
    if ((arg0->displayObject.modelId) == 0x49) {
        func_8003C9B8(arg0, 7, arg1);
        return;
    }
    if ((arg0->displayObject.modelId) == 0x57) {
        func_8003C9B8(arg0, 7, arg1);
        return;
    }
    if ((arg0->displayObject.modelId) == 0x91) {
        func_8003C9B8(arg0, 7, arg1);
        return;
    }
    if ((arg0->displayObject.modelId) == 0xB8) {
        func_8003C9B8(arg0, 9, arg1);
        return;
    }
    if ((arg0->displayObject.modelId) == 0xD9) {
        func_8003C9B8(arg0, 9, arg1);
        return;
    }
    if ((arg0->displayObject.modelId) == 0xDA) {
        func_8003C9B8(arg0, 2, arg1);
        return;
    }
    if ((arg0->displayObject.modelId) == 0xE8) {
        func_8003C9B8(arg0, 8, arg1);
        return;
    }
    if ((arg0->displayObject.modelId) == 0xE9) {
        func_8003C9B8(arg0, 4, arg1);
        return;
    }
    if ((arg0->displayObject.modelId) == 0xE2) {
        func_8003C9B8(arg0, 1, arg1);
        return;
    }
    if ((arg0->displayObject.modelId) == 0xF5) {
        func_8003C9B8(arg0, 9, arg1);
        return;
    }
    if ((arg0->displayObject.modelId) == 0xB2) {
        func_8003C9B8(arg0, 0xA, arg1);
        return;
    }
    if ((arg0->displayObject.modelId) == 0xE9) {
        func_8003C9B8(arg0, 4, arg1);
        return;
    }
    if ((arg0->displayObject.modelId) == 0xF7) {
        func_8003C9B8(arg0, 3, arg1);
        return;
    }
    if ((arg0->displayObject.modelId) == 0xF9) {
        func_8003C9B8(arg0, 9, arg1);
        return;
    }
    if ((arg0->displayObject.modelId) == 0xFA) {
        func_8003C9B8(arg0, 9, arg1);
        return;
    }
    if ((arg0->displayObject.modelId) == 0xD0) {
        func_8003C9B8(arg0, 3, arg1);
        return;
    }
    if (func_8411DC80((arg0->displayObject.modelId), &sp24, 4) != 0) {
        func_8003C9B8(arg0, 9, arg1);
        return;
    }
    if (func_8003C9B8(arg0, 0x64, arg1) == 0) {
        func_8003C9B8(arg0, 9, arg1);
        return;
    }
    func_8003C9B8(arg0, 0x64, arg1);
}

#ifdef CC_CHECK
extern void func_8411DD8C(ActivePokemon *, void *);
#else
extern void func_8411DD8C();
#endif
#ifdef CC_CHECK
void func_8411E084(ActivePokemon *arg0, void *arg1) {
    func_8411DD8C(arg0, arg1);
#else
void func_8411E084(void) {
    func_8411DD8C();
#endif
}

void func_8411E0A4(ActivePokemon *arg0, void *arg1, BattleCameraController *arg2) {
#ifndef CC_CHECK
    extern void func_8411DD8C();
#endif
    func_8411DD8C(arg0, arg1);
    *(f32 *)((u8 *)arg1 + 4) += arg2->unk_7C;
    *(f32 *)((u8 *)arg1 + 0) += arg2->unk_78 * D_80087E50[(u16) arg0->displayObject.unk_01E.y >> 4];
    *(f32 *)((u8 *)arg1 + 8) += arg2->unk_78 * D_80088E50[(u16) arg0->displayObject.unk_01E.y >> 4];
}

s32 func_8411E140(s32 arg0) {
    if (arg0 == (s32)D_84191208) return 0x4000;
    return -0x4000;
}

s32 func_8411E164(s32 arg0) {
    if (arg0 == (s32)D_84191208) return (s32)D_8419120C;
    return (s32)D_84191208;
}

s32 func_8411E188(s8 arg0) {
    if (arg0 == 0) return (s32)D_84191208;
    return (s32)D_8419120C;
}

f32 func_8411E1B4(ActivePokemon *arg0) {
    return arg0->unk_648;
}

f32 func_8411E1BC(ActivePokemon *arg0) {
    return arg0->unk_648 - arg0->unk_650;
}

f32 func_8411E1CC(ActivePokemon *arg0) {
    return arg0->unk_64C;
}

s32 func_8411E1D4(s32 arg0) {
    if (arg0 == (s32)D_84191208) return 1;
    return -1;
}

s32 func_8411E1F8(s32 arg0) {
    if (arg0 == (s32)D_84191208) return 0;
    return 1;
}

s32 func_8411E21C(ActivePokemon *arg0) {
    return arg0->unk_61C;
}

s32 func_8411E224(ActivePokemon *arg0) {
    return arg0->unk_61D;
}

s32 func_8411E22C(ActivePokemon *arg0) {
    return (arg0->unk_2D4)[254].unk_02;
}

s32 func_8411E238(u8 *arg0) {
    return *(u8 *)(*(u8 **)(arg0 + 0x2D4) + 0x13DB);
}

u8 func_8411E244(ActivePokemon *arg0, s32 arg1) {
    switch (arg1) {
    case 276:
    case 277:
    case 278:
    case 279:
        return arg0->unk_67C[13].unk_04;
    case 280:
        return arg0->unk_67C[12].unk_04;
    case 274:
    case 290:
    case 292:
    case 298:
    case 299:
        return arg0->unk_67C[14].unk_04;
    case 252:
    case 253:
    case 272:
    case 273:
        return arg0->unk_67C->unk_04;
    case 254:
        return arg0->unk_67C[1].unk_04;
    case 271:
    case 296:
        return arg0->unk_67C[2].unk_04;
    case 255:
        return arg0->unk_2D4[254].unk_02;
    case 281:
        return arg0->unk_2D4[253].unk_03;
    case 282:
    case 283:
    case 294:
        return arg0->unk_2D4[253].unk_02;
    case 256:
        return arg0->unk_67C[3].unk_04;
    case 257:
    case 258:
    case 259:
        return arg0->unk_67C[4].unk_04;
    case 260:
        return arg0->unk_67C[5].unk_04;
    case 261:
        return arg0->unk_67C[6].unk_04;
    case 264:
        return arg0->unk_67C[7].unk_04;
    case 265:
    case 266:
        return arg0->unk_67C[8].unk_04;
    case 267:
        return arg0->unk_67C[9].unk_04;
    case 268:
        return arg0->unk_67C[10].unk_04;
    case 269:
    case 270:
    case 295:
        return arg0->unk_67C[11].unk_04;
    case 291:
        return arg0->unk_67C[15].unk_04;
    default:
        return 0;
    }
}

u8 func_8411E358(ActivePokemon *arg0, s32 arg1) {
    switch (arg1) {
    case 276:
    case 277:
    case 278:
    case 279:
        return arg0->unk_67C[13].unk_03;
    case 280:
        return arg0->unk_67C[12].unk_03;
    case 274:
    case 290:
    case 292:
    case 298:
    case 299:
        return arg0->unk_67C[14].unk_03;
    case 252:
    case 253:
    case 272:
    case 273:
        return arg0->unk_67C->unk_03;
    case 254:
        return arg0->unk_67C[1].unk_03;
    case 271:
    case 296:
        return arg0->unk_67C[2].unk_03;
    case 255:
        return arg0->unk_2D4[82].unk_13;
    case 281:
        return arg0->unk_2D4[253].unk_13;
    case 282:
    case 283:
    case 294:
        return arg0->unk_2D4[253].unk_0F;
    case 256:
        return arg0->unk_67C[3].unk_03;
    case 257:
    case 258:
    case 259:
        return arg0->unk_67C[4].unk_03;
    case 260:
        return arg0->unk_67C[5].unk_03;
    case 261:
        return arg0->unk_67C[6].unk_03;
    case 264:
        return arg0->unk_67C[7].unk_03;
    case 265:
    case 266:
        return arg0->unk_67C[8].unk_03;
    case 267:
        return arg0->unk_67C[9].unk_03;
    case 268:
        return arg0->unk_67C[10].unk_03;
    case 269:
    case 270:
    case 295:
        return arg0->unk_67C[11].unk_03;
    case 291:
        return arg0->unk_67C[15].unk_03;
    default:
        return 0;
    }
}

u8 func_8411E46C(ActivePokemon *arg0, s32 arg1) {
    switch (arg1) {
    case 276:
    case 277:
    case 278:
    case 279:
        return arg0->unk_67C[13].unk_00;
    case 280:
        return arg0->unk_67C[12].unk_00;
    case 274:
    case 290:
    case 292:
    case 298:
    case 299:
        return arg0->unk_67C[14].unk_00;
    case 252:
    case 253:
    case 272:
    case 273:
        return arg0->unk_67C->unk_00;
    case 254:
        return arg0->unk_67C[1].unk_00;
    case 271:
    case 296:
        return arg0->unk_67C[2].unk_00;
    case 255:
        return arg0->unk_2D4[82].unk_10;
    case 281:
        return arg0->unk_2D4[253].unk_10;
    case 282:
    case 283:
    case 294:
        return arg0->unk_2D4[253].unk_0B[1];
    case 256:
        return arg0->unk_67C[3].unk_00;
    case 257:
    case 258:
    case 259:
        return arg0->unk_67C[4].unk_00;
    case 260:
        return arg0->unk_67C[5].unk_00;
    case 261:
        return arg0->unk_67C[6].unk_00;
    case 264:
        return arg0->unk_67C[7].unk_00;
    case 265:
    case 266:
        return arg0->unk_67C[8].unk_00;
    case 267:
        return arg0->unk_67C[9].unk_00;
    case 268:
        return arg0->unk_67C[10].unk_00;
    case 269:
    case 270:
    case 295:
        return arg0->unk_67C[11].unk_00;
    case 291:
        return arg0->unk_67C[15].unk_00;
    default:
        return 0;
    }
}

// 0x10-byte records at D_84193DD0 (see unk_D_84193DD0 in fragment79.h).

u8 func_8411E580(ActivePokemon *arg0, s32 arg1) {
    switch (arg1) {
    case 276:
    case 277:
    case 278:
    case 279:
        return arg0->unk_67C[13].unk_01;
    case 280:
        return arg0->unk_67C[12].unk_01;
    case 274:
    case 290:
    case 292:
    case 298:
    case 299:
        return arg0->unk_67C[14].unk_01;
    case 252:
    case 253:
    case 272:
    case 273:
        return arg0->unk_67C->unk_01;
    case 254:
        return arg0->unk_67C[1].unk_01;
    case 271:
    case 296:
        if (D_84193DD0->sides[func_8411E1F8((s32)arg0)].flags & BATTLE_SNAPSHOT_SIDE_FLAG_FLYING) {
            if (arg0->displayObject.modelId == 163) {
                return (u32)arg0->unk_67C[2].unk_01 + 35.0f;
            } else if (arg0->displayObject.modelId == 84) {
                return (u32)arg0->unk_67C[2].unk_01 + 45.0f;
            } else if (arg0->displayObject.modelId == 85) {
                return (u32)arg0->unk_67C[2].unk_01 + 40.0f;
            } else {
                return arg0->unk_67C[2].unk_01;
            }
        }
        return arg0->unk_67C[2].unk_01;
    case 255:
        return arg0->unk_2D4[82].unk_11;
    case 281:
        return arg0->unk_2D4[253].unk_11;
    case 282:
    case 283:
    case 294:
        return arg0->unk_2D4[253].unk_0B[2];
    case 256:
        return arg0->unk_67C[3].unk_01;
    case 257:
    case 258:
    case 259:
        return arg0->unk_67C[4].unk_01;
    case 260:
        if (D_84193DD0->sides[func_8411E1F8((s32)arg0)].flags & BATTLE_SNAPSHOT_SIDE_FLAG_FLYING) {
            if (arg0->displayObject.modelId == 163) {
                return (u32)arg0->unk_67C[5].unk_01 + 30.0f;
            } else if (arg0->displayObject.modelId == 84) {
                return (u32)arg0->unk_67C[5].unk_01 + 45.0f;
            } else if (arg0->displayObject.modelId == 85) {
                return (u32)arg0->unk_67C[5].unk_01 + 40.0f;
            } else {
                return arg0->unk_67C[5].unk_01;
            }
        }
        return arg0->unk_67C[5].unk_01;
    case 261:
        return arg0->unk_67C[6].unk_01;
    case 264:
        return arg0->unk_67C[7].unk_01;
    case 265:
    case 266:
        return arg0->unk_67C[8].unk_01;
    case 267:
        return arg0->unk_67C[9].unk_01;
    case 268:
        return arg0->unk_67C[10].unk_01;
    case 269:
    case 270:
    case 295:
        if (D_84193DD0->sides[func_8411E1F8((s32)arg0)].flags & BATTLE_SNAPSHOT_SIDE_FLAG_FLYING) {
            if (arg0->displayObject.modelId == 163) {
                return (u32)arg0->unk_67C[11].unk_01 + 35.0f;
            } else {
                return arg0->unk_67C[2].unk_01;
            }
        }
        return arg0->unk_67C[11].unk_01;
    case 291:
        return arg0->unk_67C[15].unk_01;
    default:
        return 0;
    }
}

u8 func_8411ED40(ActivePokemon *arg0, s32 arg1) {
    switch (arg1) {
    case 276:
    case 277:
    case 278:
    case 279:
        return arg0->unk_67C[13].unk_02;
    case 280:
        return arg0->unk_67C[12].unk_02;
    case 274:
    case 290:
    case 292:
    case 298:
    case 299:
        return arg0->unk_67C[14].unk_02;
    case 252:
    case 253:
    case 272:
    case 273:
        return arg0->unk_67C->unk_02;
    case 271:
    case 296:
        return arg0->unk_67C[2].unk_02;
    case 254:
        return arg0->unk_67C[1].unk_02;
    case 255:
        return arg0->unk_2D4[82].unk_12;
    case 281:
        return arg0->unk_2D4[253].unk_12;
    case 282:
    case 283:
    case 294:
        return arg0->unk_2D4[253].unk_0B[3];
    case 256:
        return arg0->unk_67C[3].unk_02;
    case 257:
    case 258:
    case 259:
        return arg0->unk_67C[4].unk_02;
    case 260:
        return arg0->unk_67C[5].unk_02;
    case 261:
        return arg0->unk_67C[6].unk_02;
    case 264:
        return arg0->unk_67C[7].unk_02;
    case 265:
    case 266:
        return arg0->unk_67C[8].unk_02;
    case 267:
        return arg0->unk_67C[9].unk_02;
    case 268:
        return arg0->unk_67C[10].unk_02;
    case 269:
    case 270:
    case 295:
        return arg0->unk_67C[11].unk_02;
    case 291:
        return arg0->unk_67C[15].unk_02;
    default:
        return 0;
    }
}

s32 func_8411EE54(ActivePokemon *arg0) {
    return arg0->unk_661;
}

s32 func_8411EE5C(ActivePokemon *arg0) {
    return *(u8 *)((u8 *) arg0 + 0x629);
}

s32 func_8411EE64(ActivePokemon *arg0) {
    return *(u8 *)((u8 *) arg0 + 0x62B);
}

s32 func_8411EE6C(ActivePokemon *arg0) {
    return *(u8 *)((u8 *) arg0 + 0x62D);
}

extern void func_84108E00(u8 *, s32);
void func_8411EE74(ActivePokemon *arg0) {
    s32 index;
    arg0->displayObject.unk_000.unk_01 &= 0xFFFE;
    index = func_8411E1F8(arg0);
    if ((D_84193DD0->sides[index].status & 7) != 0) {
        func_84108E00(arg0, 2);
    }
    index = func_8411E1F8(arg0);
    if (D_84193DD0->sides[index].status == 0x20) {
        func_84108E00(arg0, 1);
    }
}

void func_8411EF08(ActivePokemon *arg0) {
    arg0->displayObject.unk_000.unk_01 |= 1;
}

void func_8411EF18(ActivePokemon *arg0) {
    arg0->displayObject.animType = 0;
}

void func_8411EF20(ActivePokemon *arg0) {
    arg0->displayObject.animType = 3;
}

extern s32 func_8411E164(s32);
void func_8411EF2C(s32 arg0) {
    func_8411EF08((u8 *)arg0);
    func_8411EE74((u8 *)func_8411E164(arg0));
}

s32 func_8411EF5C(ActivePokemon *arg0) {
    return (u16) arg0->displayObject.modelId;
}

s32 func_8411EF64(s32 arg0) {
    if (arg0 == (s32)D_84191208) return D_84190414;
    return D_84190418;
}

#ifdef CC_CHECK
extern void func_8411E084(ActivePokemon *, void *);
#else
extern void func_8411E084(void);
#endif
f32 func_8411EF90(ActivePokemon *arg0) {
#ifndef CC_CHECK
    extern void func_8411E084();
#endif
    f32 values[2];
    f32 temp_fv1;
    f32 var_fa0;
    func_8411E084(arg0, values - 1);
    temp_fv1 = func_8411E1CC(arg0) * 0.5f;
    var_fa0 = values[0] - temp_fv1;
    if (values[0] < temp_fv1) {
        var_fa0 = 0.0f;
    }
    return var_fa0;
}

void func_8411EFE4(ActivePokemon *arg0) {
    if (arg0 == D_84191208) {
        Vec3s_SetComponents(&arg0->displayObject.unk_01E.x, 0, 0x4000, 0);
        arg0->displayObject.unk_024.y = arg0->unk_650;
        if (arg0->displayObject.modelId == 0xD0) {
            arg0->displayObject.unk_024.x = -325.0f;
        } else if (arg0->displayObject.modelId == 0x5F) {
            arg0->displayObject.unk_024.x = -225.0f;
        } else if (arg0->displayObject.modelId == 0x82) {
            arg0->displayObject.unk_024.x = -200.0f;
        } else if (arg0->displayObject.modelId == 0xF9) {
            arg0->displayObject.unk_024.x = -200.0f;
        } else if (arg0->displayObject.modelId == 0xFA) {
            arg0->displayObject.unk_024.x = -185.0f;
        } else if (arg0->displayObject.modelId == 3) {
            arg0->displayObject.unk_024.x = -185.0f;
        } else {
            arg0->displayObject.unk_024.x = -150.0f;
        }
        arg0->displayObject.unk_024.z = 0.0f;
    } else {
        Vec3s_SetComponents(&arg0->displayObject.unk_01E.x, 0, -0x4000, 0);
        arg0->displayObject.unk_024.y = arg0->unk_650;
        if (arg0->displayObject.modelId == 0xD0) {
            arg0->displayObject.unk_024.x = 325.0f;
        } else if (arg0->displayObject.modelId == 0x5F) {
            arg0->displayObject.unk_024.x = 225.0f;
        } else if (arg0->displayObject.modelId == 0x82) {
            arg0->displayObject.unk_024.x = 200.0f;
        } else if (arg0->displayObject.modelId == 0xF9) {
            arg0->displayObject.unk_024.x = 200.0f;
        } else if (arg0->displayObject.modelId == 0xFA) {
            arg0->displayObject.unk_024.x = 185.0f;
        } else if (arg0->displayObject.modelId == 3) {
            arg0->displayObject.unk_024.x = 185.0f;
        } else {
            arg0->displayObject.unk_024.x = 150.0f;
        }
        arg0->displayObject.unk_024.z = 0.0f;
    }
}

/* mkdraft:func_8411F1AC begin */

// Writes an x offset to arg1[0] (negated when arg0 is D_84191208) chosen by the
// s16 at arg0+0x1A. Read as National Dex numbers, the special-cased values are
// 208 Steelix, 95 Onix, 130 Gyarados, 249 Lugia, 250 Ho-Oh and 3 Venusaur
// (inferred from the numbering; the field has no confirmed name).
void func_8411F1AC(ActivePokemon *arg0, f32 *arg1)
{
    s16 val;

    if (arg0 == D_84191208) {
        arg1[1] = arg0->unk_650;
        val = arg0->displayObject.modelId;

        if (val == 208) {
            arg1[0] = -325.0f;
        } else if (val == 95) {
            arg1[0] = -225.0f;
        } else if (val == 130) {
            arg1[0] = -200.0f;
        } else if (val == 249) {
            arg1[0] = -200.0f;
        } else if (val == 250) {
            arg1[0] = -185.0f;
        } else if (val == 3) {
            arg1[0] = -185.0f;
        } else {
            arg1[0] = -150.0f;
        }
        arg1[2] = 0.0f;
    } else {
        arg1[1] = arg0->unk_650;
        val = arg0->displayObject.modelId;

        if (val == 208) {
            arg1[0] = 325.0f;
        } else if (val == 95) {
            arg1[0] = 225.0f;
        } else if (val == 130) {
            arg1[0] = 200.0f;
        } else if (val == 249) {
            arg1[0] = 200.0f;
        } else if (val == 250) {
            arg1[0] = 185.0f;
        } else if (val == 3) {
            arg1[0] = 185.0f;
        } else {
            arg1[0] = 150.0f;
        }
        arg1[2] = 0.0f;
    }
}
/* mkdraft:func_8411F1AC end */
