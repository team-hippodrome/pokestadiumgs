#include "global.h"
#include "fragment79.h"
#include "fragments/model_callback_library/fragment26.h"
#include "3EA20.h"
#include "3E40.h"
#include "3280.h"
#include "geo.h"

void func_84100020(Particle *arg0, s32 arg1) {
    arg0->unk_14 |= arg1;
}

void func_84100030(Particle *arg0, u32 arg1) {
    arg0->unk_14 &= ~arg1;
}

void func_84100044(Particle *arg0, s32 arg1) {
    arg0->unk_14 ^= arg1;
}

s32 func_84100054(Particle *arg0, s32 arg1) {
    s32 result = 0;
    if ((s32) arg0->unk_14 & arg1) {
        result = 1;
    }
    return result;
}

s32 func_84100074(Particle *arg0, s32 arg1) {
    s32 result = 0;
    if (((s32) arg0->unk_14 & arg1) == 0) {
        result = 1;
    }
    return result;
}

void func_84100094(Particle *arg0) {
    arg0->unk_92 = 0;
}

s32 func_8410009C(Particle *arg0) {
    s32 result;

    result = 0;
    if (arg0->unk_92 == 0) {
        result = 1;
    }
    if (arg0->unk_7F == 0xFF) {
        if (func_84100074(arg0, 1) != 0) {
            result = 1;
        }
    }
    if ((func_84100054(arg0, 0x20000) != 0) && (arg0->unk_20.y <= 0.0f)) {
        result = 1;
    }
    return result;
}

void func_84100134(void) {
    D_8418C950 = main_pool_alloc(PARTICLE_COUNT * sizeof(Particle), 0);
    _bzero(D_8418C950, PARTICLE_COUNT * sizeof(Particle));
    D_8418C954 = 0;
}

// Resets a 0x9C-byte record that func_84100260 has just claimed from the pool at D_8418C950:
// clears its fields, sets the bytes at 0x83-0x88 and 0x8B-0x8F to 0xFF and the floats at 0x18
// and 0x1C to 1.0f, and sets byte 0x92, which func_84100094 clears and func_8410009C tests.
// The statement order matters: IDO starts a new block after 20 loads of arg0, so the copies
// from 0x4C re-read it, as in the target.
void func_84100174(Particle *arg0) {
    arg0->unk_92 = 1;
    arg0->unk_95 = 0;
    arg0->unk_08 = NULL;
    arg0->unk_0C = NULL;
    arg0->prev = NULL;
    arg0->next = NULL;
    arg0->unk_14 = 0;
    arg0->unk_60 = 0;
    arg0->unk_66 = 0;
    arg0->unk_7F = 0;
    arg0->unk_80 = 0;
    arg0->unk_81 = 0;
    arg0->unk_82 = 0;
    arg0->unk_83 = 0xFF;
    arg0->unk_87 = 0xFF;
    arg0->unk_86 = 0xFF;
    arg0->unk_85 = 0xFF;
    arg0->unk_84 = 0xFF;
    arg0->unk_6A.z = 0;
    arg0->unk_44.z = 0.0f;
    arg0->unk_70.z = 0;
    arg0->unk_44.x = arg0->unk_44.y = arg0->unk_44.z;
    arg0->unk_6A.x = arg0->unk_6A.y = arg0->unk_6A.z;
    arg0->unk_70.x = arg0->unk_70.y = arg0->unk_70.z;
    arg0->unk_8E = 0xFF;
    arg0->unk_8D = 0xFF;
    arg0->unk_8C = 0xFF;
    arg0->unk_8B = 0xFF;
    arg0->unk_88 = 0xFF;
    arg0->unk_89 = 0;
    arg0->unk_8F = 0xFF;
    arg0->unk_90 = 0;
    arg0->unk_20.z = 0.0f;
    arg0->unk_20.y = 0.0f;
    arg0->unk_20.x = 0.0f;
    arg0->unk_2C.z = 0.0f;
    arg0->unk_2C.y = 0.0f;
    arg0->unk_2C.x = 0.0f;
    arg0->unk_38.z = 0.0f;
    arg0->unk_38.y = 0.0f;
    arg0->unk_38.x = 0.0f;
    arg0->unk_50.z = 0.0f;
    arg0->unk_50.y = 0.0f;
    arg0->unk_50.x = 0.0f;
    arg0->unk_5C = 0.0f;
    arg0->unk_18 = 1.0f;
    arg0->unk_1C = 1.0f;
}

Particle *func_84100260(void) {
    s32 var_v1;
    s32 var_v0;
    Particle *var_a0_2;

    var_v0 = D_8418C954;
    var_v1 = 0;
    var_a0_2 = var_v0 + D_8418C950;
loop_1:
    if (var_a0_2->inUse != 0) {
        var_v0 += 1;
        var_v1 += 1;
        if (var_v0 >= PARTICLE_COUNT) {
            var_v0 = 0;
            var_a0_2 = D_8418C950;
        } else {
            var_a0_2++;
        }
        if (var_v1 != PARTICLE_COUNT) {
            goto loop_1;
        }
    }
    if (var_v1 == PARTICLE_COUNT) {
        var_a0_2 = NULL;
    } else {
        var_a0_2->inUse = 1;
        func_84100174(var_a0_2);
        D_8418C954 = var_v0 + 1;
        if (D_8418C954 >= PARTICLE_COUNT) {
            D_8418C954 = 0;
        }
    }
    return var_a0_2;
}
Particle *func_84100328(void) {
    return func_84100260();
}

void func_84100348(Particle *arg0) {
    arg0->unk_92 = 0;
}

void func_84100350(Particle *arg0) {
    Particle *next;
    Particle *prev;
    arg0->unk_14 = 0;
    func_84100348(arg0);
    next = arg0->next;
    if (next != NULL) {
        next->prev = arg0->prev;
    }
    prev = arg0->prev;
    if (prev != NULL) {
        prev->next = arg0->next;
    }
    arg0->next = NULL;
    arg0->prev = NULL;
    arg0->inUse = 0;
}

/* mkdraft:func_841003AC begin */

// Per-frame particle-system update: picks the audio channel group when the sound state byte at
// D_84193DD0+8 is one of 0x27/0x2B/0x86/0xB8, silences the 9 channel bytes of D_84190218, and then
// walks the 300 0x9C-byte records func_84100260 claims from D_8418C950, freeing (func_84104818) the
// object at 0xC and ticking (func_84100350) each active record that is not muted by its flags.

void func_841003AC(s32 arg0) {
    s32 flag;
    s32 i;
    Particle *record;
    ActivePokemon *handle1;
    ActivePokemon *handle2;

    record = D_8418C950;
    switch (D_84193DD0->moveId) {
        case 0x27:
            arg0 = 1;
            break;
        case 0x2B:
            arg0 = 1;
            break;
        case 0x86:
            arg0 = 1;
            break;
        case 0xB8:
            arg0 = 1;
            break;
    }

    D_84190218.tints[0].r = 0xFF;
    D_84190218.tints[0].g = 0xFF;
    D_84190218.tints[0].b = 0xFF;
    D_84190218.tints[1].r = 0xFF;
    D_84190218.tints[1].g = 0xFF;
    D_84190218.tints[1].b = 0xFF;
    D_84190218.r = 0xFF;
    D_84190218.g = 0xFF;
    D_84190218.b = 0xFF;

    if (arg0 == 1) {
        handle1 = func_8411E188(0);
        handle2 = func_8411E188(1);
        Audio_SetChannelGroupCounts(0xFF, 0xFF, 0xFF, 0);
        Model_SetFogBlendColor(handle1, 0xFF, 0xFF, 0xFF, 0);
        Model_SetFogBlendColor(handle2, 0xFF, 0xFF, 0xFF, 0);
        SceneObject_SetMaterialAlpha(handle1, 0xFF);
        SceneObject_SetMaterialAlpha(handle2, 0xFF);
    }

    for (i = 0; i < PARTICLE_COUNT; i++, record++) {
        if (record->inUse != 0) {
            flag = 1;
            // else-if, not a second `if`: the then-branch jumps past the flag&0x10000 test.
            if ((record->unk_14 & 1) && (arg0 == 0)) {
                flag = 0;
            } else if (record->unk_14 & 0x10000) {
                flag = 0;
            }
            if (flag != 0) {
                if (record->unk_0C != NULL) {
                    func_84104818(record->unk_0C);
                }
                func_84100350(record);
            }
        }
    }
}
/* mkdraft:func_841003AC end */

s32 Particle_CountActive(void) {
    s32 i;
    s32 var_v1 = 0;
    Particle *ptr = D_8418C950;
    for (i = 0; i < PARTICLE_COUNT; i++, ptr++) {
        if (ptr->inUse != 0) {
            var_v1++;
        }
    }
    return var_v1;
}

s16 func_841005E0(s16 x0, s16 x1, s16 y0, s16 y1, s16 x) {
    f32 fy0 = y0;
    f32 fx0 = x0;
    f32 fx = x;

    if (fx == fx0) {
        return y0;
    }
    return (y1 - fy0) / (x1 - fx0) * (fx - fx0) + fy0;
}

s16 func_84100688(Func84100688Table *arg0, u32 arg1) {
    s32 i;

    if (arg0->mode == 0) {
        arg1 %= arg0->divisor;
    }
    for (i = 0; i < arg0->count - 1; i++) {
        if (arg1 >= (u32)arg0->values[i] && arg1 < (u32)arg0->values[i + 1]) {
            return (s16)i;
        }
    }
    return arg0->count - 1;
}

u8 *func_84100710(u8 *out, unk_func_84100710 *anim, s32 time) {
    s16 index;
    Func84100688Table *table;
    s16 *frames;

    index = func_84100688(anim->unk_00, time);
    table = anim->unk_00;
    frames = table->values;
    if (index + 1 == table->count) {
        out[0] = anim->unk_04[index].r;
        out[1] = anim->unk_04[index].g;
        out[2] = anim->unk_04[index].b;
        out[3] = anim->unk_04[index].a;
    } else {
        out[0] = func_841005E0(((unk_Func84100688Table_04 *)&frames[index])->unk_00, ((unk_Func84100688Table_04 *)&frames[index])->unk_02,
                               anim->unk_04[index].r, anim->unk_04[index + 1].r, time);
        out[1] = func_841005E0(((unk_Func84100688Table_04 *)&frames[index])->unk_00, ((unk_Func84100688Table_04 *)&frames[index])->unk_02,
                               anim->unk_04[index].g, anim->unk_04[index + 1].g, time);
        out[2] = func_841005E0(((unk_Func84100688Table_04 *)&frames[index])->unk_00, ((unk_Func84100688Table_04 *)&frames[index])->unk_02,
                               anim->unk_04[index].b, anim->unk_04[index + 1].b, time);
        out[3] = func_841005E0(((unk_Func84100688Table_04 *)&frames[index])->unk_00, ((unk_Func84100688Table_04 *)&frames[index])->unk_02,
                               anim->unk_04[index].a, anim->unk_04[index + 1].a, time);
    }
    return out;
}

u8 *func_84100874(u8 *out, unk_func_84100710 *anim, s32 time) {
    s16 index;
    Func84100688Table *table;
    s16 *frames;

    index = func_84100688(anim->unk_00, time);
    table = anim->unk_00;
    frames = table->values;
    if (index + 1 == table->count) {
        out[0] = anim->unk_04[index].r;
        out[1] = anim->unk_04[index].g;
        out[2] = anim->unk_04[index].b;
        out[3] = anim->unk_04[index].a;
    } else {
        out[0] = func_841005E0(((unk_Func84100688Table_04 *)&frames[index])->unk_00, ((unk_Func84100688Table_04 *)&frames[index])->unk_02,
                               anim->unk_04[index].r, anim->unk_04[index + 1].r, time);
        out[1] = func_841005E0(((unk_Func84100688Table_04 *)&frames[index])->unk_00, ((unk_Func84100688Table_04 *)&frames[index])->unk_02,
                               anim->unk_04[index].g, anim->unk_04[index + 1].g, time);
        out[2] = func_841005E0(((unk_Func84100688Table_04 *)&frames[index])->unk_00, ((unk_Func84100688Table_04 *)&frames[index])->unk_02,
                               anim->unk_04[index].b, anim->unk_04[index + 1].b, time);
        out[3] = func_841005E0(((unk_Func84100688Table_04 *)&frames[index])->unk_00, ((unk_Func84100688Table_04 *)&frames[index])->unk_02,
                               anim->unk_04[index].a, anim->unk_04[index + 1].a, time);
    }
    return out;
}

u8 *func_841009D8(u8 *out, unk_func_84100710 *anim, s32 time) {
    s16 index;
    Func84100688Table *table;
    s16 *frames;

    index = func_84100688(anim->unk_00, time);
    table = anim->unk_00;
    frames = table->values;
    if (index + 1 == table->count) {
        out[0] = anim->unk_08[index].r;
        out[1] = anim->unk_08[index].g;
        out[2] = anim->unk_08[index].b;
        out[3] = anim->unk_08[index].a;
    } else {
        out[0] = func_841005E0(((unk_Func84100688Table_04 *)&frames[index])->unk_00, ((unk_Func84100688Table_04 *)&frames[index])->unk_02,
                               anim->unk_08[index].r, anim->unk_08[index + 1].r, time);
        out[1] = func_841005E0(((unk_Func84100688Table_04 *)&frames[index])->unk_00, ((unk_Func84100688Table_04 *)&frames[index])->unk_02,
                               anim->unk_08[index].g, anim->unk_08[index + 1].g, time);
        out[2] = func_841005E0(((unk_Func84100688Table_04 *)&frames[index])->unk_00, ((unk_Func84100688Table_04 *)&frames[index])->unk_02,
                               anim->unk_08[index].b, anim->unk_08[index + 1].b, time);
        out[3] = func_841005E0(((unk_Func84100688Table_04 *)&frames[index])->unk_00, ((unk_Func84100688Table_04 *)&frames[index])->unk_02,
                               anim->unk_08[index].a, anim->unk_08[index + 1].a, time);
    }
    return out;
}

void func_84100B3C(Particle *arg0) {
    u32 mode;
    u8 *result;
    u8 buffer[4];
    unk_func_84100710 *anim_set;
    u32 count;
    u32 frame;
    Func84100688Table *table;

    count = arg0->unk_7F;
    result = NULL;
    if (((unk_func_84100B3C *)arg0->unk_10)->unk_04 != NULL) {
        anim_set = ((unk_func_84100B3C *)arg0->unk_10)->unk_04;
        table = anim_set->unk_00;
        if (table != NULL) {
            mode = table->unk_00;
            frame = count % table->divisor;
            if (arg0->unk_7F == table->divisor) {
                func_84100094(arg0);
            } else if (anim_set->unk_04 != NULL) {
                if (mode == 0) {
                    result = (u8 *)&anim_set->unk_04[frame];
                } else if (table->unk_00 == 1) {
                    result = func_84100710(buffer, anim_set, frame);
                }
            }
        } else {
            result = (u8 *)anim_set->unk_04;
        }
        if (result != NULL) {
            if (arg0->unk_7C == 2) {
                Audio_SetChannelGroupCounts(result[0], result[1], result[2], result[3]);
            } else {
                arg0->unk_8B = result[0];
                arg0->unk_8C = result[1];
                arg0->unk_8D = result[2];
                arg0->unk_8E = result[3];
            }
        }
    }
}

void func_84100C68(Particle *arg0) {
    u32 frame;
    unk_func_84100DE4 *state;
    unk_func_84100710 *anim;
    Func84100688Table *table;
    u32 index;
    s32 mode;
    u8 primBuf[4];
    u8 *prim;
    u8 envBuf[4];
    u8 *env;
    u8 *primTrack;
    u8 *envTrack;

    frame = arg0->unk_7F;
    state = (unk_func_84100DE4 *)arg0->unk_10;
    if (state->unk_04[0] != NULL) {
        anim = state->unk_04[0];
        if (state->unk_02 != 0 && frame == state->unk_02) {
            func_84100020(arg0, 0x280);
        }
        table = anim->unk_00;
        if (frame == table->divisor) {
            func_84100094(arg0);
            return;
        }
        index = frame % table->divisor;
        mode = table->unk_00;
        primTrack = (u8 *)anim->unk_04;
        if (primTrack != NULL) {
            if (mode == 0) {
                prim = (u8 *)&((Color_RGBA8 *)primTrack)[index];
            } else if (table->unk_00 == 1) {
                prim = func_84100874(primBuf, anim, index);
            }
            Model_SetFogBlendColor(D_84190194, prim[0], prim[1], prim[2], prim[3]);
        }
        envTrack = (u8 *)anim->unk_08;
        if (envTrack != NULL) {
            if (mode == 0) {
                env = (u8 *)&((Color_RGBA8 *)envTrack)[index];
            } else if (anim->unk_00->unk_00 == 1) {
                env = func_841009D8(envBuf, anim, index);
            }
            SceneObject_SetMaterialAlpha(D_84190194, env[3]);
        }
    }
}

/* mkdraft:func_84100DE4 begin */

// Copies the first three bytes of each active layer's colour entry into
// D_84190218: layer 0 into bytes 0-2, layer 1 into bytes 4-6, layer 2 into
// bytes 8-10. The entry is looked up by the frame time against the layer's
// count and mode byte, and a layer whose count is already exhausted uses its
// last entry and leaves `ended` set.

void func_84100DE4(Particle *arg0) {
    u16 end_time;
    // Declared second so the retail stack slots line up: end_time 0x5C,
    // index 0x58, ended 0x54, time 0x50, type 0x4C, layer0 0x48, ...,
    // color2 0x28. Only end_time, index and type stay in registers.
    s32 index;
    s32 ended;
    u32 time;
    s32 type;
    unk_func_84100710 *layer0;
    unk_func_84100710 *layer1;
    unk_func_84100710 *layer2;
    u8 buf0[4];
    u8 *color0;
    u8 buf1[4];
    u8 *color1;
    u8 buf2[4];
    u8 *color2;

    ended = 1;
    time = arg0->unk_7F;
    layer0 = ((unk_func_84100DE4 *)arg0->unk_10)->unk_04[0];
    layer1 = ((unk_func_84100DE4 *)arg0->unk_10)->unk_04[1];
    layer2 = ((unk_func_84100DE4 *)arg0->unk_10)->unk_04[2];
    end_time = ((unk_func_84100DE4 *)arg0->unk_10)->unk_02;
    if (end_time != 0 && time == end_time) {
        func_84100020(arg0, 0x280);
    }

    if (layer0 != NULL) {
        type = layer0->unk_00->unk_00;
        if (time > layer0->unk_00->divisor - 1) {
            index = layer0->unk_00->divisor - 1;
        } else {
            index = time % layer0->unk_00->divisor;
            ended = 0;
        }
        if (layer0->unk_04 != NULL) {
            if (type == 0) {
                color0 = (u8 *)&layer0->unk_04[index];
            } else if (layer0->unk_00->unk_00 == 1) {
                color0 = func_84100710(buf0, layer0, index);
            }
            D_84190218.tints[0].r = color0[0];
            D_84190218.tints[0].g = color0[1];
            D_84190218.tints[0].b = color0[2];
        }
    }
    if (layer1 != NULL) {
        type = layer1->unk_00->unk_00;
        if (time > layer1->unk_00->divisor - 1) {
            index = layer1->unk_00->divisor - 1;
        } else {
            index = time % layer1->unk_00->divisor;
            ended = 0;
        }
        if (layer1->unk_04 != NULL) {
            if (type == 0) {
                color1 = (u8 *)&layer1->unk_04[index];
            } else if (layer1->unk_00->unk_00 == 1) {
                color1 = func_84100710(buf1, layer1, index);
            }
            D_84190218.tints[1].r = color1[0];
            D_84190218.tints[1].g = color1[1];
            D_84190218.tints[1].b = color1[2];
        }
    }
    if (layer2 != NULL) {
        type = layer2->unk_00->unk_00;
        if (time > layer2->unk_00->divisor - 1) {
            index = layer2->unk_00->divisor - 1;
        } else {
            index = time % layer2->unk_00->divisor;
            ended = 0;
        }
        if (layer2->unk_04 != NULL) {
            if (type == 0) {
                color2 = (u8 *)&layer2->unk_04[index];
            } else if (layer2->unk_00->unk_00 == 1) {
                color2 = func_84100710(buf2, layer2, index);
            }
            D_84190218.r = color2[0];
            D_84190218.g = color2[1];
            D_84190218.b = color2[2];
        }
    }
    if (ended != 0) {
        func_84100094(arg0);
    }
}
/* mkdraft:func_84100DE4 end */

void func_84101084(unk_func_84100688 *arg0, Particle *arg1) {
    Func84100688Table *table;
    s16 index;
    s16 *frames;

    table = arg0->unk_00;
    if (table == NULL) {
        arg1->unk_66 = arg0->unk_04[0];
        return;
    }
    if (table->unk_00 == 0) {
        arg1->unk_66 = arg0->unk_04[arg1->unk_7F % table->divisor];
        return;
    }
    index = func_84100688(table, arg1->unk_7F);
    table = arg0->unk_00;
    frames = table->values;
    if (index + 1 == table->divisor) {
        arg1->unk_66 = arg0->unk_04[index];
        return;
    }
    arg1->unk_66 = func_841005E0(((unk_Func84100688Table_04 *)&frames[index])->unk_00, ((unk_Func84100688Table_04 *)&frames[index])->unk_02,
                                  arg0->unk_04[index], arg0->unk_04[index + 1], arg1->unk_7F);
}

// Advances the scalar at arg0 + 0x5C from one of two descriptors hanging off arg1.
// arg1 + 4: six s16 fields; +0x00 selects the block (0), +0x02 is the frame at which
// it starts (arg0[0x7F]), +0x04 sets the base value, +0x0A jitters it, and +0x06/+0x08
// are the target and step of the move toward the target. arg1 + 8: a
// { Func84100688Table *, s16 * } pair whose index comes from arg0[0x7F]; the value is
// either the table entry itself or a func_841005E0 interpolation of the s16 pair, then
// scaled by arg0[0x64]. All 0.01f factors convert hundredths to a fraction.

void func_8410119C(Particle *arg0, unk_Particle_10_010_00C_000_000 *arg1) {
    s16 index;
    Func84100688Table *table;
    s16 *frames;

    if (arg1 == NULL) {
        return;
    }
    if (arg1->unk_04 != NULL) {
        if (arg1->unk_04->unk_00 == 0 && arg0->unk_7F == arg1->unk_04->unk_02) {
            arg0->unk_5C = arg1->unk_04->unk_04 * 0.01f;
            if (arg1->unk_04->unk_0A != 0) {
                s32 range = arg1->unk_04->unk_0A;
                arg0->unk_5C += 0.01f * (u32)ParticleMath_RandomRange(range);
            }
        }
        if (arg1->unk_04->unk_02 < arg0->unk_7F && arg1->unk_04->unk_08 != 0) {
            f32 target = arg1->unk_04->unk_06 * 0.01f;
            f32 step = arg1->unk_04->unk_08 * 0.01f;
            if (arg0->unk_5C < target) {
                arg0->unk_5C += step;
                if (target < arg0->unk_5C) {
                    arg0->unk_5C = target;
                }
            } else {
                arg0->unk_5C -= step;
                if (arg0->unk_5C < target) {
                    arg0->unk_5C = target;
                }
            }
        }
        return;
    }
    if (arg1->unk_08 != NULL) {
        index = func_84100688(arg1->unk_08->unk_00, arg0->unk_7F);
        table = arg1->unk_08->unk_00;
        frames = table->values;
        if (index + 1 == table->count) {
            arg0->unk_5C = arg1->unk_08->unk_04[index] * 0.01f;
        } else {
            arg0->unk_5C = func_841005E0(
                ((unk_Func84100688Table_04 *)&frames[index])->unk_00, ((unk_Func84100688Table_04 *)&frames[index])->unk_02,
                arg1->unk_08->unk_04[index],
                arg1->unk_08->unk_04[index + 1],
                arg0->unk_7F) * 0.01f;
        }
        arg0->unk_5C *= (u16) arg0->unk_64 * 0.01f;
    }
}

extern Vec3f *ParticleMath_RotateVec3fY(Vec3f *, Vec3f, Vec3s);

void func_841013F4(Particle *arg0, s16 arg1) {
    Vec3f velocity;
    Vec3f rotated;
    Vec3s angles;
    f32 scale;
    unk_Particle_10 *obj;

    obj = arg0->unk_10;
    velocity.x = 0.0f;
    velocity.y = 0.0f;
    velocity.z = arg0->unk_5C;
    rotated.x = 0.0f;
    rotated.y = 0.0f;
    rotated.z = 0.0f;
    angles.x = D_84190194->displayObject.unk_01E.x;
    angles.y = D_84190194->displayObject.unk_01E.y;
    angles.z = D_84190194->displayObject.unk_01E.z;
    switch (arg1) {
    case 0:
        ParticleMath_RotateVec3fY(&rotated, velocity, angles);
        break;
    case 1:
        angles.y += DEG_TO_BINANG(180);
        ParticleMath_RotateVec3fY(&rotated, velocity, angles);
        break;
    case 2:
        angles.y += DEG_TO_BINANG(90);
        ParticleMath_RotateVec3fY(&rotated, velocity, angles);
        break;
    case 3:
        angles.y += DEG_TO_BINANG(270);
        ParticleMath_RotateVec3fY(&rotated, velocity, angles);
        break;
    case 4:
        rotated.y = velocity.z;
        break;
    case 5:
        rotated.y = -velocity.z;
        break;
    case 6:
        ParticleMath_RotateVec3fY(&rotated, velocity, arg0->unk_6A);
        break;
    case 7:
        rotated.x = (arg0->unk_5C * D_80088E50[(s32)((u16) arg0->unk_6A.x) >> 4]) *
                   D_80087E50[(s32)((u16) arg0->unk_6A.y) >> 4];
        rotated.y = -arg0->unk_5C * D_80087E50[(s32)((u16) arg0->unk_6A.x) >> 4];
        rotated.z = (arg0->unk_5C * D_80088E50[(s32)((u16) arg0->unk_6A.x) >> 4]) *
                   D_80088E50[(s32)((u16) arg0->unk_6A.y) >> 4];
        break;
    case 8:
        rotated.x = (arg0->unk_5C * D_80088E50[(s32)((u16) arg0->unk_6A.x) >> 4]) *
                   D_80087E50[(s32)((u16) arg0->unk_6A.y) >> 4];
        rotated.y = -arg0->unk_5C * D_80087E50[(s32)((u16) arg0->unk_6A.x) >> 4];
        rotated.z = (arg0->unk_5C * D_80088E50[(s32)((u16) arg0->unk_6A.x) >> 4]) *
                   D_80088E50[(s32)((u16) arg0->unk_6A.y) >> 4];
        break;
    }
    if (func_84100074(arg0, 0x400) != 0) {
        if (obj->unk_04 & 8) {
            scale = func_8411E358(arg0->unk_08, arg0->unk_68);
        } else {
            scale = func_8411EE54(arg0->unk_08);
        }
        rotated.x *= scale * 0.01f;
        rotated.y *= scale * 0.01f;
        rotated.z *= scale * 0.01f;
    }
    if (arg1 == 8) {
        arg0->unk_44.x = rotated.x;
        arg0->unk_44.y = rotated.y;
        arg0->unk_44.z = rotated.z;
        return;
    }
    arg0->unk_44.x += rotated.x;
    arg0->unk_44.y += rotated.y;
    arg0->unk_44.z += rotated.z;
}

/* mkdraft:func_84101888 begin */
extern s32 ParticleMath_RandomSignedOffsetBySign(u32, s32);
extern s32 func_81100120(u32, s32);
extern s32 func_81100144(u32, s32);

// The callees take two arguments and are defined with s32 formals in fragment27_code.c; their
// first formal is spelled u32 here because retail loads state->step into v0 and copies it with
// `or a0,v0,zero` at each call. With an s32 first formal IDO loads step straight into a0 instead
// (diff score 695).
//@src/fragments/27/fragment27_code.c

void func_84101888(s16 *arg0, unk_func_84101888 *arg1, u8 arg2, s16 *arg3) {
    unk_func_84101888 *state = arg1;
    if (arg1->unk_04 == 0 || arg2 < arg1->unk_04) {
        if (arg2 == state->unk_02) {
            if (state->unk_08 == 0) {
                *arg3 = state->unk_0A;
            } else if ((state->unk_00 & 0xFF00) == 0x200) {
                *arg3 = ParticleMath_RandomSignedOffsetBySign(state->unk_08, state->unk_0A);
            } else if ((state->unk_00 & 0xFF00) == 0x100) {
                *arg3 = func_81100120(state->unk_08, state->unk_0A);
            } else {
                *arg3 = func_81100144(state->unk_08, state->unk_0A);
            }
        }
        if (arg2 >= state->unk_02) {
            if (state->unk_00 == 0) {
                if (state->unk_06 != *arg0) {
                    if (state->unk_06 < *arg0) {
                        *arg0 -= *arg3;
                        if (*arg0 < state->unk_06) {
                            *arg0 = state->unk_06;
                        }
                    } else {
                        *arg0 += *arg3;
                        if (state->unk_06 < *arg0) {
                            *arg0 = state->unk_06;
                        }
                    }
                }
            } else {
                *arg0 += *arg3;
            }
        }
    }
}
/* mkdraft:func_84101888 end */

void func_84101A08(f32 *arg0, unk_Particle_10_010_00C_008 *arg1, u8 arg2) {
    f32 value;
    if (arg1->unk_04 != 0 && arg2 >= arg1->unk_04) {
        return;
    }
    if (arg2 < arg1->unk_02) {
        return;
    }
    value = (f32)arg1->unk_08;
    if (value == *arg0) {
        return;
    }
    if (value < *arg0) {
        *arg0 -= (f32)arg1->unk_0A;
        if (*arg0 < (f32)arg1->unk_08) {
            *arg0 = (f32)arg1->unk_08;
        }
    } else {
        *arg0 += (f32)arg1->unk_0A;
        if ((f32)arg1->unk_08 < *arg0) {
            *arg0 = (f32)arg1->unk_08;
        }
    }
}

void func_84101AF4(Particle *arg0, unk_Particle_10 *arg1) {
    f32 scale;

    scale = 1.0f;
    if (ParticleMath_LacksBits(&arg0->unk_14, 0x2000) && arg0->unk_08 != NULL &&
        ParticleMath_LacksBits(&arg1->unk_04, 0x80) && ParticleMath_LacksBits(&arg1->unk_04, 0x40)) {
        if (arg1->unk_04 & 8) {
            scale = func_8411E358(arg0->unk_08, arg0->unk_68) * 0.01f;
        } else {
            scale = func_8411EE54(arg0->unk_08) * 0.01f;
        }
    }
    arg0->unk_18 = arg0->unk_1C * scale;
}

/* mkdraft:func_84101C00 begin */

// Samples the animation table pair at *arg1 and writes the record's size at 0x1C, which
// func_84100174 initializes to 1.0f and func_84101AF4 multiplies into the scale at 0x18.
// A NULL arg1 leaves 0x1C untouched. func_84100688 maps the phase byte 0x7F to a keyframe
// interval of the table; on the last interval (index + 1 == count) the value is the anim
// sample anim[1][index], otherwise func_841005E0 interpolates between the table's keyframe
// times (the s16 * values at offset 4) and the anim samples, sampling at the phase. The
// phase is 0x7F, or 0x7F % table->divisor while table->mode is 0 - the same modulo
// func_84100688 applies internally; it is only passed to func_841005E0 and is not written
// back to 0x7F. The sampled value is then scaled by the record's u16 at 0x62 and by the
// 0.001f factor twice (retail folds both uses into one load of .late_rodata float
// D_84188B94). func_84101084 performs the same sampling into s16 0x66 with no scaling.

void func_84101C00(Particle *arg0, unk_func_84100688 *arg1, unk_Particle_10 *arg2) {
    Func84100688Table *table;
    s16 index;
    s16 *frames;
    s32 phase;

    if (arg1 != NULL) {
        index = func_84100688(arg1->unk_00, arg0->unk_7F);
        table = arg1->unk_00;
        frames = table->values;
        if (table->mode == 0) {
            phase = arg0->unk_7F % table->divisor;
        } else {
            phase = arg0->unk_7F;
        }
        if (index + 1 == table->count) {
            arg0->unk_1C = (f32)arg1->unk_04[index];
        } else {
            arg0->unk_1C = (f32)func_841005E0(((unk_Func84100688Table_04 *)&frames[index])->unk_00, ((unk_Func84100688Table_04 *)&frames[index])->unk_02,
                                                       arg1->unk_04[index], arg1->unk_04[index + 1],
                                                       phase);
        }
        arg0->unk_1C *= (f32)(u16) arg0->unk_62 * 0.001f * 0.001f;
        func_84101AF4(arg0, arg2);
    }
}
/* mkdraft:func_84101C00 end */

void func_84101D54(Particle *arg0) {
    f32 scale;
    unk_Particle_10 *state;
    s32 target;
    s16 *size_track;
    f32 step, end;
    unk_Particle_10_010_00C *motion;
    unk_Particle_10_010_00C_000 *dynamics;
    unk_func_84101888 **rotation;
    unk_Particle_10_010_00C_008 **position;
    unk_func_84100688 *velocity;
    Vec3f vector;
    u32 frame;
    u32 raw;
    unk_func_84100710 *colors;
    u32 mode;
    u8 prim_buf[4];
    u8 *prim;
    u8 env_buf[4];
    u8 *env;
    unk_Particle_10_014_00C *fade_pair;
    s32 current;
    s32 changed;
    unk_Particle_10_014_00C_004 *fade;
    s32 start;
    u8 *fade_out;
    state = arg0->unk_10;
    if (state != NULL) {
        if (ParticleMath_HasBits(&state->unk_04, 0x20000))
            func_84104A00(arg0);
        if (ParticleMath_HasBits(&state->unk_04, 1))
            BattleAnim_GetPointAlongCameraRay(&arg0->unk_38, (f32)state->unk_14->unk_06);
        if (state->unk_0C && state->unk_0C->unk_04) {
            size_track = state->unk_0C->unk_04[arg0->unk_7D];
            if (size_track && size_track[2]) {
                if (arg0->unk_7F >= size_track[3]) {
                    step = size_track[2] * 0.001f;
                    end = size_track[1] * 0.001f;
                    if (arg0->unk_1C < end) {
                        arg0->unk_1C += step;
                        if (end < arg0->unk_1C)
                            arg0->unk_1C = end;
                    } else if (end < arg0->unk_1C) {
                        arg0->unk_1C -= step;
                        if (arg0->unk_1C < end)
                            arg0->unk_1C = end;
                    }
                }
                func_84101AF4(arg0, state);
            }
        }
        if (state->unk_10) {
            motion = state->unk_10->unk_0C;
            if (motion) {
                dynamics = motion->unk_00;
                rotation = motion->unk_04;
                position = motion->unk_08;
                velocity = motion->unk_0C;
                if (state->unk_04 & 8)
                    scale = func_8411E358(arg0->unk_08, arg0->unk_68) * 0.01f;
                else
                    scale = func_8411EE54(arg0->unk_08) * 0.01f;
                if (rotation) {
                    if (rotation[0])
                        func_84101888(&arg0->unk_6A.x, rotation[0], arg0->unk_7F, &arg0->unk_70.x);
                    if (rotation[1])
                        func_84101888(&arg0->unk_6A.y, rotation[1], arg0->unk_7F, &arg0->unk_70.y);
                    if (rotation[2])
                        func_84101888(&arg0->unk_6A.z, rotation[2], arg0->unk_7F, &arg0->unk_70.z);
                }
                if (position) {
                    if (position[0])
                        func_84101A08(&arg0->unk_44.x, position[0], arg0->unk_7F);
                    if (position[1])
                        func_84101A08(&arg0->unk_44.y, position[1], arg0->unk_7F);
                    if (position[2])
                        func_84101A08(&arg0->unk_44.z, position[2], arg0->unk_7F);
                }
                if (velocity) {
                    vector.x = vector.y = vector.z = 0.0f;
                    func_84101084(velocity, arg0);
                    vector.z = arg0->unk_66 * scale;
                    ParticleMath_RotateVec3fY(&arg0->unk_50, vector, arg0->unk_6A);
                }
                if (dynamics) {
                    if (dynamics->unk_00) {
                        func_8410119C(arg0, dynamics->unk_00);
                        func_841013F4(arg0, dynamics->unk_00->unk_00);
                    }
                    if (dynamics->unk_04) {
                        if (arg0->unk_7F == dynamics->unk_04->unk_00 && dynamics->unk_04->unk_01 == 0)
                            arg0->unk_60 = dynamics->unk_04->unk_04;
                        if (arg0->unk_7F >= dynamics->unk_04->unk_00) {
                            if (dynamics->unk_04->unk_01 > 0) {
                                arg0->unk_60 += dynamics->unk_04->unk_01;
                                if (arg0->unk_60 > dynamics->unk_04->unk_04)
                                    arg0->unk_60 = dynamics->unk_04->unk_04;
                            } else if (dynamics->unk_04->unk_01 < 0) {
                                arg0->unk_60 += dynamics->unk_04->unk_01;
                                if (arg0->unk_60 < dynamics->unk_04->unk_04)
                                    arg0->unk_60 = dynamics->unk_04->unk_04;
                            }
                            if (arg0->unk_96[1] == 100)
                                arg0->unk_44.y += 0.01f * (arg0->unk_60) * scale;
                            else
                                arg0->unk_44.y +=
                                    ((u32)arg0->unk_96[1] / 100.0f) * 0.01f * (arg0->unk_60) * scale;
                        }
                    }
                    if (dynamics->unk_08 && arg0->unk_7F >= dynamics->unk_08->unk_00)
                        arg0->unk_44.y -= 0.01f * (dynamics->unk_08->unk_02) * scale;
                }
            }
            if (state->unk_10->unk_08)
                func_84101C00(arg0, *state->unk_10->unk_08, state);
        }
        if (ParticleMath_HasBits(&state->unk_04, 0x10000))
            func_84105A0C(&arg0->unk_6A.y);
        if (state->unk_14) {
            if (ParticleMath_HasBits(&state->unk_04, 2)) {
                if (arg0->unk_7F == state->unk_14->unk_04)
                    func_84100020(arg0, 128);
            } else {
                if (state->unk_14->unk_04 && arg0->unk_7F == state->unk_14->unk_04)
                    func_84100094(arg0);
            }
            if (state->unk_14->unk_08 && state->unk_14->unk_08->unk_00) {
                colors = state->unk_14->unk_08;
                mode = colors->unk_00->unk_00;
                raw = arg0->unk_7F;
                if (raw >= colors->unk_00->divisor)
                    raw = colors->unk_00->divisor - 1;
                frame = raw % colors->unk_00->divisor;
                if (colors->unk_04) {
                    if (mode == 0)
                        prim = (u8 *)&colors->unk_04[frame];
                    else if (colors->unk_00->unk_00 == 1)
                        prim = func_84100874(prim_buf, colors, frame);
                    arg0->unk_84 = prim[0];
                    arg0->unk_85 = prim[1];
                    arg0->unk_86 = prim[2];
                    arg0->unk_87 = prim[3];
                }
                if (colors->unk_08) {
                    if (mode == 0)
                        env = (u8 *)&colors->unk_08[frame];
                    else if (colors->unk_00->unk_00 == 1)
                        env = func_841009D8(env_buf, colors, frame);
                    arg0->unk_8B = env[0];
                    arg0->unk_8C = env[1];
                    arg0->unk_8D = env[2];
                    arg0->unk_8E = env[3];
                }
            }
            fade_pair = state->unk_14->unk_0C;
            if (fade_pair) {
                changed = 0;
                if (fade_pair->unk_04) {
                    fade = fade_pair->unk_04;
                    start = 0;
                    if (arg0->unk_14 & 0x80000) {
                        if (D_841901A4)
                            start = 1;
                    } else if (arg0->unk_14 & 1) {
                        if (func_841094EC()) {
                            arg0->unk_82++;
                            if (arg0->unk_82 >= fade->unk_02)
                                start = 1;
                        }
                    } else if (arg0->unk_7F >= fade->unk_02)
                        start = 1;
                    if (start) {
                        changed = 1;
                        if (ParticleMath_LacksBits(&state->unk_04, 512) ||
                            ParticleMath_HasBits(&state->unk_04, 2048))
                            fragment27_main(&arg0->unk_14, 16);
                        current = arg0->unk_87;
                        target = fade->unk_00;
                        if (current < target) {
                            current += fade->unk_01;
                            if (target < current)
                                current = target;
                        } else if (target < current) {
                            current -= fade->unk_01;
                            if (current < target)
                                current = target;
                        }
                        arg0->unk_87 = current;
                        if (ParticleMath_HasBits(&state->unk_04, 0x40000000) && arg0->unk_87 == fade->unk_00)
                            func_84100094(arg0);
                        if (ParticleMath_HasBits(&state->unk_04, 4096)) {
                            fragment27_main(&arg0->unk_14, 32);
                            arg0->unk_8E = arg0->unk_87;
                        }
                    }
                }
                if (state->unk_14->unk_0C->unk_00 && !changed) {
                    fade_out = state->unk_14->unk_0C->unk_00;
                    if (arg0->unk_7F >= fade_out[3]) {
                        if (ParticleMath_LacksBits(&state->unk_04, 512) ||
                            ParticleMath_HasBits(&state->unk_04, 2048))
                            fragment27_main(&arg0->unk_14, 16);
                        current = arg0->unk_87;
                        target = fade_out[1];
                        if (current < target) {
                            current += fade_out[2];
                            if (target < current)
                                current = target;
                        } else if (target < current) {
                            current -= fade_out[2];
                            if (current < target)
                                current = target;
                        }
                        arg0->unk_87 = current;
                        if (ParticleMath_HasBits(&state->unk_04, 4096)) {
                            fragment27_main(&arg0->unk_14, 32);
                            arg0->unk_8E = arg0->unk_87;
                        }
                    }
                }
            }
        }
    }
}
void func_84102750(S1_unk_D_86002F58_004_000 *arg0, unk_Particle_10 *arg1) {
    unk_Particle_10_010_010 *temp_v0;
    unk_Particle_10_010 *temp_v1;

    if (arg1 != NULL) {
        temp_v1 = arg1->unk_10;
        if (temp_v1 != NULL) {
            temp_v0 = temp_v1->unk_10;
            if ((temp_v0 != NULL) && (temp_v0->unk_00 == 0)) {
                GeoRender_FindAnchorPosition(arg0, 1, &D_8418C958[temp_v0->unk_02]);
            }
        }
    }
}

/* mkdraft:func_841027B4 begin */
void func_841027B4(Particle *arg0) {
    unk_Particle_10 *sp24 = arg0->unk_10;

    switch (arg0->unk_7C) {
    case 0:
        func_84101D54(arg0);
        break;
    case 1:
        func_84101D54(arg0);
        break;
    case 7:
        func_84101D54(arg0);
        break;
    }
    arg0->unk_20.x = arg0->unk_38.x + arg0->unk_2C.x + arg0->unk_44.x + arg0->unk_50.x;
    arg0->unk_20.y = arg0->unk_38.y + arg0->unk_2C.y + arg0->unk_44.y + arg0->unk_50.y;
    arg0->unk_20.z = arg0->unk_38.z + arg0->unk_2C.z + arg0->unk_44.z + arg0->unk_50.z;
    func_84102750(arg0->unk_0C, sp24);
    if (arg0->unk_0C != NULL) {
        arg0->unk_0C->unk_024.x = arg0->unk_20.x;
        arg0->unk_0C->unk_024.y = arg0->unk_20.y;
        arg0->unk_0C->unk_024.z = arg0->unk_20.z;
        arg0->unk_0C->unk_030.x = arg0->unk_18;
        arg0->unk_0C->unk_030.y = arg0->unk_18;
        arg0->unk_0C->unk_030.z = arg0->unk_18;
        arg0->unk_0C->unk_01E.x = arg0->unk_6A.x;
        arg0->unk_0C->unk_01E.y = arg0->unk_6A.y;
        arg0->unk_0C->unk_01E.z = arg0->unk_6A.z;
        arg0->unk_0C->materialAlpha = arg0->unk_87;
    }
}
/* mkdraft:func_841027B4 end */

void func_8410291C(Particle *arg0) {
    unk_Particle_10 *state = arg0->unk_10;
    if (arg0->unk_0C == NULL) return;
    if (state == NULL) return;
    if (arg0->unk_0C->unk_040.unk_04 == NULL) return;
    if ((arg0->unk_0C->unk_040.unk_04->unk_00 & 2) == 0) return;
    if (ParticleMath_LacksBits(&state->unk_04, 0x2000) == 0) return;
    if (ParticleMath_HasBits(&state->unk_04, 0x4000) != 0) {
        if (arg0->unk_0C->unk_040.unk_08 == 0) func_84100094(arg0);
    } else if (ModelAnim_IsFinished(arg0->unk_0C) != 0) func_84100094(arg0);
}

// Updates each active record (nonzero byte 0x98) of the 300 156-byte records at
// D_8418C950 according to its mode byte unk_7C.
void func_841029DC(void) {
    s32 i;
    Particle *record = D_8418C950;

    for (i = 0; i < PARTICLE_COUNT; i++, record++) {
        if (record->inUse == 0) {
            continue;
        }
        switch (record->unk_7C) {
            case 0:
                func_841027B4(record);
                func_8410291C(record);
                break;
            case 1:
                if (func_84100074(record, 0x800)) {
                    func_841027B4(record);
                }
                break;
            case 7:
                if (func_84100074(record, 0x800)) {
                    func_841027B4(record);
                }
                break;
            case 2:
                func_84100B3C(record);
                break;
            case 4:
                BattleAnim_GetPointAlongCameraRay(&record->unk_0C->unk_024, 50.0f);
                func_84100B3C(record);
                break;
            case 8:
                func_84100B3C(record);
                break;
            case 5:
                func_84100C68(record);
                break;
            case 6:
                func_84100DE4(record);
                break;
            case 3:
                break;
        }
        if (func_8410009C(record)) {
            func_8410488C(record);
            func_84100350(record);
        }
    }
}

// Passes the record's position (0x20), rotation (0x6A) and scale (0x18) to the
// handler for type, all defined in fragment79_372DE0.
//@src/fragments/79/fragment79_372DE0.c
void func_84102B3C(Particle *record, S1_unk_D_86002F34_00C *matrix, s32 type) {
    switch (type) {
        case 0:
            func_841043AC(record->unk_20, record->unk_6A, record->unk_18);
            break;
        case 1:
            func_84104528(matrix, record->unk_20, record->unk_18);
            break;
        case 2:
            func_84104428(record->unk_20, record->unk_6A, record->unk_18);
            break;
        case 3:
            func_84104668(matrix, record->unk_20, record->unk_18, record->unk_6A.z);
            break;
        case 4:
            func_84104590(matrix, record->unk_20, record->unk_18, record->unk_6A.z);
            break;
        case 5:
            func_841039AC(record->unk_20.x, record->unk_20.y, record->unk_6A.z, record->unk_18);
            break;
        case 6:
            func_841039F4(record->unk_20.x, record->unk_20.y, record->unk_6A.z, record->unk_18);
            break;
    }
}

// Load the other player's color buffer as an RGBA16 texture.
//@src/fragments/79/fragment79_38D510.c
//@src/7A50.c
Gfx *func_84102D38(Gfx *arg0, Particle *arg1) {
    GfxImage *image;
    u32 width;
    u32 height;

    image = func_8411EF64(func_8411E164(arg1->unk_08));
    width = image->width;
    height = image->height;
    gDPSetCombineMode(arg0++, G_CC_MODULATEI_PRIM, G_CC_PASS2);
    gDPLoadTextureTile(arg0++, image->img_p, G_IM_FMT_RGBA, G_IM_SIZ_16b,
                      width, height, 0, 0, width - 1, height - 1, 0,
                      G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK,
                      G_TX_NOLOD, G_TX_NOLOD);
    gDPSetRenderMode(D_800D0510++, 0x0C184A50, 0);
    return arg0;
}

/* mkdraft:func_84102E84 begin */
void func_84102E84(u16 arg0, Particle *arg1) {
    u16 flags = arg0;

    switch (flags & 0x3F) {
    case 0x3F:
        D_800D0510 = func_84102D38(D_800D0510, arg1);
        return;
    case 1:
        switch (((flags & 0x40) >> 6) + ((flags & 0x80) >> 6)) {
        case 0:
            gDPSetRenderMode(D_800D0510++, 0x0F0A4000, 0);
            break;
        case 1:
            gDPSetRenderMode(D_800D0510++, 0x0C192048, 0);
            break;
        case 2:
            gDPSetRenderMode(D_800D0510++, 0x0C192230, 0);
            break;
        case 3:
            gDPSetRenderMode(D_800D0510++, 0x0C192078, 0);
            break;
        }
        return;
    case 6:
        switch (((flags & 0x40) >> 6) + ((flags & 0x80) >> 6)) {
        case 0:
            gDPSetRenderMode(D_800D0510++, 0x0C184240, 0);
            break;
        case 1:
            gDPSetRenderMode(D_800D0510++, 0x0C1841C8, 0);
            break;
        case 2:
            gDPSetRenderMode(D_800D0510++, 0x0C184A50, 0);
            break;
        case 3:
            gDPSetRenderMode(D_800D0510++, 0x0C1849D8, 0);
            break;
        }
        return;
    case 4:
        switch (((flags & 0x40) >> 6) + ((flags & 0x80) >> 6)) {
        case 0:
            gDPSetRenderMode(D_800D0510++, 0x0F0A7008, 0);
            break;
        case 1:
            gDPSetRenderMode(D_800D0510++, 0x0C193048, 0);
            break;
        case 2:
            gDPSetRenderMode(D_800D0510++, 0x0C193078, 0);
            break;
        case 3:
            gDPSetRenderMode(D_800D0510++, 0x0C193078, 0);
            break;
        }
        return;
    }
    gDPSetRenderMode(D_800D0510++, 0x0C184240, 0);
}
/* mkdraft:func_84102E84 end */

void func_841031F4(Particle *record, unk_Particle_10 *arg1, S1_unk_D_86002F34_00C *matrix) {
    unk_Particle_10_014 *id;
    unk_D_8418CA20 *entry;
    unk_D_8418CA20_004 *model;
    u16 type;
    u16 count;
    void (*draw)(u8 *, s32);
    s32 i;

    if (arg1 != NULL && (id = arg1->unk_14) != NULL && id->unk_00 != 0) {
        entry = (unk_D_8418CA20 *)D_8418CA20[id->unk_00];
        model = entry->unk_04;
        type = entry->unk_00;
        count = entry->unk_02;
        draw = (void (*)(u8 *, s32))Util_ConvertAddrToVirtAddr(func_8100348C);
        func_84102B3C(record, matrix, type);
        for (i = 0; i < count; i++) {
            draw(record, model->unk_00);
            func_84102E84(model->unk_06, record);
            gSPDisplayList(D_800D0510++, model->unk_08);
            model++;
        }
    }
}

void func_841032F0(Particle *record, S1_unk_D_86002F34_00C *matrix) {
    s32 pad[2];
    unk_D_8418CA20_004 *model;
    u16 type;
    void (*draw)(u8 *, s32);

    model = D_8418CB88->unk_04;
    type = D_8418CB88->unk_00;
    draw = (void (*)(u8 *, s32))Util_ConvertAddrToVirtAddr(func_8100348C);
    func_84102B3C(record, matrix, type);
    draw(record, model->unk_00);
    func_84102E84(model->unk_06, record);
    gSPDisplayList(D_800D0510++, model->unk_08);
}

void func_84103394(S1_unk_D_86002F34_00C *arg0) {
    s32 i;
    s32 result;
    Particle *record;
    unk_Particle_10 *child;

    record = D_8418C950;
    for (i = 0; i < PARTICLE_COUNT; i++, record++) {
        if (record->inUse != 0) {
            if (func_84100074(record, 0x102800) != 0) {
                if (func_84100054(record, 0x1000) != 0) {
                    child = record->unk_10;
                    result = 0;
                    if ((child != NULL) && ((child->unk_08 & 2) != 0)) {
                        result = 3;
                    }
                    if (result == D_80094910->unk_18) {
                        func_841031F4(record, child, arg0);
                    }
                }
            }
        }
    }
}

void func_84103478(S1_unk_D_86002F34_00C *arg0) {
    s32 mask = 0x100800;
    s32 i;
    Particle *record;

    record = D_8418C950;
    for (i = 0; i < PARTICLE_COUNT; i++, record++) {
        if ((record->inUse != 0) && (func_84100074(record, mask) != 0) && (func_84100054(record, 0x1000) != 0) && (func_84100054(record, 0x2000) != 0)) {
            if (func_84100074(record, 0x4000) != 0) {
                unk_Particle_10 *child = record->unk_10;
                func_841031F4(record, child, arg0);
            } else {
                func_841032F0(record, arg0);
            }
        }
    }
}
