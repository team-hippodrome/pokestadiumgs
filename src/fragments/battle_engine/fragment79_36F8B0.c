#include "global.h"
#include "fragment79.h"
#include "fragments/model_callback_library/fragment26.h"
#include "3EA20.h"
#include "3E40.h"
#include "3280.h"
#include "geo.h"

/* Sets the specified bit flags in a particle record's unk_14 flag word. */
void Particle_SetFlags(Particle *arg0, s32 arg1) {
    arg0->unk_14 |= arg1;
}

/* Clears the specified bit flags in a particle record's unk_14 flag word. */
void Particle_ClearFlags(Particle *arg0, u32 arg1) {
    arg0->unk_14 &= ~arg1;
}

/* Toggles the specified bit flags in a particle record's unk_14 flag word. */
void Particle_ToggleFlags(Particle *arg0, s32 arg1) {
    arg0->unk_14 ^= arg1;
}

/* Returns 1 if any bit in arg1 is set in a particle record's unk_14 flag word, or 0 otherwise. */
s32 Particle_HasFlags(Particle *arg0, s32 arg1) {
    s32 result = 0;
    if ((s32) arg0->unk_14 & arg1) {
        result = 1;
    }
    return result;
}

/* Returns 1 if none of the bits in arg1 are set in a particle record's unk_14 flag word, or 0 otherwise. */
s32 Particle_LacksFlags(Particle *arg0, s32 arg1) {
    s32 result = 0;
    if (((s32) arg0->unk_14 & arg1) == 0) {
        result = 1;
    }
    return result;
}

/* Marks a particle record inactive by clearing its unk_92 active byte so the update loop destroys it. */
void Particle_MarkInactive(Particle *arg0) {
    arg0->unk_92 = 0;
}

/* Returns 1 if a particle should be freed: inactive (unk_92 == 0), expired at frame 255 without persist bit 1, or below y == 0 with ground-kill bit 0x20000. */
s32 Particle_ShouldDestroy(Particle *arg0) {
    s32 result;

    result = 0;
    if (arg0->unk_92 == 0) {
        result = 1;
    }
    if (arg0->unk_7F == 0xFF) {
        if (Particle_LacksFlags(arg0, 1) != 0) {
            result = 1;
        }
    }
    if ((Particle_HasFlags(arg0, 0x20000) != 0) && (arg0->unk_20.y <= 0.0f)) {
        result = 1;
    }
    return result;
}

/* Allocates and zeroes the 300-entry battle particle pool sParticlePool and resets the round-robin allocation cursor sParticlePoolCursor. */
void Particle_InitPool(void) {
    sParticlePool = main_pool_alloc(PARTICLE_COUNT * sizeof(Particle), 0);
    _bzero(sParticlePool, PARTICLE_COUNT * sizeof(Particle));
    sParticlePoolCursor = 0;
}

// Resets a 0x9C-byte record that Particle_Alloc has just claimed from the pool at sParticlePool:
// clears its fields, sets the bytes at 0x83-0x88 and 0x8B-0x8F to 0xFF and the floats at 0x18
// and 0x1C to 1.0f, and sets byte 0x92, which Particle_MarkInactive clears and Particle_ShouldDestroy tests.
// The statement order matters: IDO starts a new block after 20 loads of arg0, so the copies
// from 0x4C re-read it, as in the target.
void Particle_Reset(Particle *arg0) {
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

/* Claims the next unused slot from the 300-entry particle pool sParticlePool round-robin, marks it inUse, and resets its fields. */
Particle *Particle_Alloc(void) {
    s32 var_v1;
    s32 var_v0;
    Particle *var_a0_2;

    var_v0 = sParticlePoolCursor;
    var_v1 = 0;
    var_a0_2 = var_v0 + sParticlePool;
loop_1:
    if (var_a0_2->inUse != 0) {
        var_v0 += 1;
        var_v1 += 1;
        if (var_v0 >= PARTICLE_COUNT) {
            var_v0 = 0;
            var_a0_2 = sParticlePool;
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
        Particle_Reset(var_a0_2);
        sParticlePoolCursor = var_v0 + 1;
        if (sParticlePoolCursor >= PARTICLE_COUNT) {
            sParticlePoolCursor = 0;
        }
    }
    return var_a0_2;
}
/* Wrapper that allocates and resets a particle record from the battle particle pool. */
Particle *Particle_New(void) {
    return Particle_Alloc();
}

/* Clears a particle record's unk_92 active flag so it stops ticking and is reclaimed on the next pool pass. */
void Particle_Deactivate(Particle *arg0) {
    arg0->unk_92 = 0;
}

/* Clears a particle's flags, deactivates it, unlinks its prev/next chain pointers, and releases its pool slot. */
void Particle_Free(Particle *arg0) {
    Particle *next;
    Particle *prev;
    arg0->unk_14 = 0;
    Particle_Deactivate(arg0);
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

/* mkdraft:Particle_ClearActiveForMoveEnd begin */

// Per-frame particle-system update: picks the audio channel group when the sound state byte at
// sActiveSnapshotPtr+8 is one of 0x27/0x2B/0x86/0xB8, silences the 9 channel bytes of sBattleStageLightTints, and then
// walks the 300 0x9C-byte records Particle_Alloc claims from sParticlePool, freeing (BattleAnim_FreeEffectDisplayObject) the
// object at 0xC and ticking (Particle_Free) each active record that is not muted by its flags.

/* Resets stage light tints sBattleStageLightTints to white, optionally resets backdrop blend and both Pokemon fog/alpha (forced for Tail Whip, Leer, Kinesis, and Scary Face), and frees non-persistent particles. */
void Particle_ClearActiveForMoveEnd(s32 arg0) {
    s32 flag;
    s32 i;
    Particle *record;
    ActivePokemon *handle1;
    ActivePokemon *handle2;

    record = sParticlePool;
    switch (sActiveSnapshotPtr->moveId) {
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

    sBattleStageLightTints.tints[0].r = 0xFF;
    sBattleStageLightTints.tints[0].g = 0xFF;
    sBattleStageLightTints.tints[0].b = 0xFF;
    sBattleStageLightTints.tints[1].r = 0xFF;
    sBattleStageLightTints.tints[1].g = 0xFF;
    sBattleStageLightTints.tints[1].b = 0xFF;
    sBattleStageLightTints.r = 0xFF;
    sBattleStageLightTints.g = 0xFF;
    sBattleStageLightTints.b = 0xFF;

    if (arg0 == 1) {
        handle1 = BattleActor_GetBySideIndex(0);
        handle2 = BattleActor_GetBySideIndex(1);
        BattleStage_SetBackdropBlendColor(0xFF, 0xFF, 0xFF, 0);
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
                    BattleAnim_FreeEffectDisplayObject(record->unk_0C);
                }
                Particle_Free(record);
            }
        }
    }
}
/* mkdraft:Particle_ClearActiveForMoveEnd end */

/* Counts and returns the number of currently in-use Particle records in the 300-entry pool sParticlePool. */
s32 Particle_CountActive(void) {
    s32 i;
    s32 var_v1 = 0;
    Particle *ptr = sParticlePool;
    for (i = 0; i < PARTICLE_COUNT; i++, ptr++) {
        if (ptr->inUse != 0) {
            var_v1++;
        }
    }
    return var_v1;
}

/* Linearly interpolates an s16 value between keyframe endpoints (x0, y0) and (x1, y1) at sample time x. */
s16 Particle_LerpKeyframeS16(s16 x0, s16 x1, s16 y0, s16 y1, s16 x) {
    f32 fy0 = y0;
    f32 fx0 = x0;
    f32 fx = x;

    if (fx == fx0) {
        return y0;
    }
    return (y1 - fy0) / (x1 - fx0) * (fx - fx0) + fy0;
}

/* Finds the active keyframe interval index in a Func84100688Table for frame time arg1, wrapping modulo divisor when mode is 0. */
s16 Particle_FindKeyframeIndex(Func84100688Table *arg0, u32 arg1) {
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

/* Samples an RGBA8 color keyframe track at frame time, linearly interpolating all four channels between adjacent keyframes. */
u8 *Particle_SampleColorTrack(u8 *out, unk_func_84100710 *anim, s32 time) {
    s16 index;
    Func84100688Table *table;
    s16 *frames;

    index = Particle_FindKeyframeIndex(anim->unk_00, time);
    table = anim->unk_00;
    frames = table->values;
    if (index + 1 == table->count) {
        out[0] = anim->unk_04[index].r;
        out[1] = anim->unk_04[index].g;
        out[2] = anim->unk_04[index].b;
        out[3] = anim->unk_04[index].a;
    } else {
        out[0] = Particle_LerpKeyframeS16(((unk_Func84100688Table_04 *)&frames[index])->unk_00, ((unk_Func84100688Table_04 *)&frames[index])->unk_02,
                               anim->unk_04[index].r, anim->unk_04[index + 1].r, time);
        out[1] = Particle_LerpKeyframeS16(((unk_Func84100688Table_04 *)&frames[index])->unk_00, ((unk_Func84100688Table_04 *)&frames[index])->unk_02,
                               anim->unk_04[index].g, anim->unk_04[index + 1].g, time);
        out[2] = Particle_LerpKeyframeS16(((unk_Func84100688Table_04 *)&frames[index])->unk_00, ((unk_Func84100688Table_04 *)&frames[index])->unk_02,
                               anim->unk_04[index].b, anim->unk_04[index + 1].b, time);
        out[3] = Particle_LerpKeyframeS16(((unk_Func84100688Table_04 *)&frames[index])->unk_00, ((unk_Func84100688Table_04 *)&frames[index])->unk_02,
                               anim->unk_04[index].a, anim->unk_04[index + 1].a, time);
    }
    return out;
}

/* Samples an RGBA8 primary/fog color keyframe track from anim->unk_04 at frame time using linear interpolation. */
u8 *Particle_SamplePrimColorTrack(u8 *out, unk_func_84100710 *anim, s32 time) {
    s16 index;
    Func84100688Table *table;
    s16 *frames;

    index = Particle_FindKeyframeIndex(anim->unk_00, time);
    table = anim->unk_00;
    frames = table->values;
    if (index + 1 == table->count) {
        out[0] = anim->unk_04[index].r;
        out[1] = anim->unk_04[index].g;
        out[2] = anim->unk_04[index].b;
        out[3] = anim->unk_04[index].a;
    } else {
        out[0] = Particle_LerpKeyframeS16(((unk_Func84100688Table_04 *)&frames[index])->unk_00, ((unk_Func84100688Table_04 *)&frames[index])->unk_02,
                               anim->unk_04[index].r, anim->unk_04[index + 1].r, time);
        out[1] = Particle_LerpKeyframeS16(((unk_Func84100688Table_04 *)&frames[index])->unk_00, ((unk_Func84100688Table_04 *)&frames[index])->unk_02,
                               anim->unk_04[index].g, anim->unk_04[index + 1].g, time);
        out[2] = Particle_LerpKeyframeS16(((unk_Func84100688Table_04 *)&frames[index])->unk_00, ((unk_Func84100688Table_04 *)&frames[index])->unk_02,
                               anim->unk_04[index].b, anim->unk_04[index + 1].b, time);
        out[3] = Particle_LerpKeyframeS16(((unk_Func84100688Table_04 *)&frames[index])->unk_00, ((unk_Func84100688Table_04 *)&frames[index])->unk_02,
                               anim->unk_04[index].a, anim->unk_04[index + 1].a, time);
    }
    return out;
}

/* Samples an RGBA8 environment color keyframe track from anim->unk_08 at frame time using linear interpolation. */
u8 *Particle_SampleEnvColorTrack(u8 *out, unk_func_84100710 *anim, s32 time) {
    s16 index;
    Func84100688Table *table;
    s16 *frames;

    index = Particle_FindKeyframeIndex(anim->unk_00, time);
    table = anim->unk_00;
    frames = table->values;
    if (index + 1 == table->count) {
        out[0] = anim->unk_08[index].r;
        out[1] = anim->unk_08[index].g;
        out[2] = anim->unk_08[index].b;
        out[3] = anim->unk_08[index].a;
    } else {
        out[0] = Particle_LerpKeyframeS16(((unk_Func84100688Table_04 *)&frames[index])->unk_00, ((unk_Func84100688Table_04 *)&frames[index])->unk_02,
                               anim->unk_08[index].r, anim->unk_08[index + 1].r, time);
        out[1] = Particle_LerpKeyframeS16(((unk_Func84100688Table_04 *)&frames[index])->unk_00, ((unk_Func84100688Table_04 *)&frames[index])->unk_02,
                               anim->unk_08[index].g, anim->unk_08[index + 1].g, time);
        out[2] = Particle_LerpKeyframeS16(((unk_Func84100688Table_04 *)&frames[index])->unk_00, ((unk_Func84100688Table_04 *)&frames[index])->unk_02,
                               anim->unk_08[index].b, anim->unk_08[index + 1].b, time);
        out[3] = Particle_LerpKeyframeS16(((unk_Func84100688Table_04 *)&frames[index])->unk_00, ((unk_Func84100688Table_04 *)&frames[index])->unk_02,
                               anim->unk_08[index].a, anim->unk_08[index + 1].a, time);
    }
    return out;
}

/* Advances a color-overlay particle (modes 2, 4, 8), writing sampled RGBA either to the stage backdrop blend color D_80128C5C (mode 2) or particle env color unk_8B-8E. */
void Particle_UpdateColorOverlay(Particle *arg0) {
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
                Particle_MarkInactive(arg0);
            } else if (anim_set->unk_04 != NULL) {
                if (mode == 0) {
                    result = (u8 *)&anim_set->unk_04[frame];
                } else if (table->unk_00 == 1) {
                    result = Particle_SampleColorTrack(buffer, anim_set, frame);
                }
            }
        } else {
            result = (u8 *)anim_set->unk_04;
        }
        if (result != NULL) {
            if (arg0->unk_7C == 2) {
                BattleStage_SetBackdropBlendColor(result[0], result[1], result[2], result[3]);
            } else {
                arg0->unk_8B = result[0];
                arg0->unk_8C = result[1];
                arg0->unk_8D = result[2];
                arg0->unk_8E = result[3];
            }
        }
    }
}

/* Advances a mode-5 tint particle by applying its primary color track to sBattleAnimCurrentOwner's fog blend color and its env alpha track to material alpha. */
void Particle_UpdateOwnerModelTint(Particle *arg0) {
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
            Particle_SetFlags(arg0, 0x280);
        }
        table = anim->unk_00;
        if (frame == table->divisor) {
            Particle_MarkInactive(arg0);
            return;
        }
        index = frame % table->divisor;
        mode = table->unk_00;
        primTrack = (u8 *)anim->unk_04;
        if (primTrack != NULL) {
            if (mode == 0) {
                prim = (u8 *)&((Color_RGBA8 *)primTrack)[index];
            } else if (table->unk_00 == 1) {
                prim = Particle_SamplePrimColorTrack(primBuf, anim, index);
            }
            Model_SetFogBlendColor(sBattleAnimCurrentOwner, prim[0], prim[1], prim[2], prim[3]);
        }
        envTrack = (u8 *)anim->unk_08;
        if (envTrack != NULL) {
            if (mode == 0) {
                env = (u8 *)&((Color_RGBA8 *)envTrack)[index];
            } else if (anim->unk_00->unk_00 == 1) {
                env = Particle_SampleEnvColorTrack(envBuf, anim, index);
            }
            SceneObject_SetMaterialAlpha(sBattleAnimCurrentOwner, env[3]);
        }
    }
}

/* mkdraft:Particle_UpdateStageLightTints begin */

// Copies the first three bytes of each active layer's colour entry into
// sBattleStageLightTints: layer 0 into bytes 0-2, layer 1 into bytes 4-6, layer 2 into
// bytes 8-10. The entry is looked up by the frame time against the layer's
// count and mode byte, and a layer whose count is already exhausted uses its
// last entry and leaves `ended` set.

/* Advances a mode-6 stage lighting particle by sampling up to three RGB color tracks into sBattleStageLightTints for directional lights 0/1 and ambient light. */
void Particle_UpdateStageLightTints(Particle *arg0) {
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
        Particle_SetFlags(arg0, 0x280);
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
                color0 = Particle_SampleColorTrack(buf0, layer0, index);
            }
            sBattleStageLightTints.tints[0].r = color0[0];
            sBattleStageLightTints.tints[0].g = color0[1];
            sBattleStageLightTints.tints[0].b = color0[2];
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
                color1 = Particle_SampleColorTrack(buf1, layer1, index);
            }
            sBattleStageLightTints.tints[1].r = color1[0];
            sBattleStageLightTints.tints[1].g = color1[1];
            sBattleStageLightTints.tints[1].b = color1[2];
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
                color2 = Particle_SampleColorTrack(buf2, layer2, index);
            }
            sBattleStageLightTints.r = color2[0];
            sBattleStageLightTints.g = color2[1];
            sBattleStageLightTints.b = color2[2];
        }
    }
    if (ended != 0) {
        Particle_MarkInactive(arg0);
    }
}
/* mkdraft:Particle_UpdateStageLightTints end */

/* Samples a scalar keyframe track into particle->unk_66 for computing radial offset vector unk_50. */
void Particle_UpdateRadialOffset(unk_func_84100688 *arg0, Particle *arg1) {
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
    index = Particle_FindKeyframeIndex(table, arg1->unk_7F);
    table = arg0->unk_00;
    frames = table->values;
    if (index + 1 == table->divisor) {
        arg1->unk_66 = arg0->unk_04[index];
        return;
    }
    arg1->unk_66 = Particle_LerpKeyframeS16(((unk_Func84100688Table_04 *)&frames[index])->unk_00, ((unk_Func84100688Table_04 *)&frames[index])->unk_02,
                                  arg0->unk_04[index], arg0->unk_04[index + 1], arg1->unk_7F);
}

// Advances the scalar at arg0 + 0x5C from one of two descriptors hanging off arg1.
// arg1 + 4: six s16 fields; +0x00 selects the block (0), +0x02 is the frame at which
// it starts (arg0[0x7F]), +0x04 sets the base value, +0x0A jitters it, and +0x06/+0x08
// are the target and step of the move toward the target. arg1 + 8: a
// { Func84100688Table *, s16 * } pair whose index comes from arg0[0x7F]; the value is
// either the table entry itself or a Particle_LerpKeyframeS16 interpolation of the s16 pair, then
// scaled by arg0[0x64]. All 0.01f factors convert hundredths to a fraction.

/* Updates a particle's forward speed scalar unk_5C from either a timed ramp/jitter descriptor or a scaled keyframe curve. */
void Particle_UpdateSpeed(Particle *arg0, unk_Particle_10_010_00C_000_000 *arg1) {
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
        index = Particle_FindKeyframeIndex(arg1->unk_08->unk_00, arg0->unk_7F);
        table = arg1->unk_08->unk_00;
        frames = table->values;
        if (index + 1 == table->count) {
            arg0->unk_5C = arg1->unk_08->unk_04[index] * 0.01f;
        } else {
            arg0->unk_5C = Particle_LerpKeyframeS16(
                ((unk_Func84100688Table_04 *)&frames[index])->unk_00, ((unk_Func84100688Table_04 *)&frames[index])->unk_02,
                arg1->unk_08->unk_04[index],
                arg1->unk_08->unk_04[index + 1],
                arg0->unk_7F) * 0.01f;
        }
        arg0->unk_5C *= (u16) arg0->unk_64 * 0.01f;
    }
}

extern Vec3f *ParticleMath_RotateVec3fY(Vec3f *, Vec3f, Vec3s);

/* Projects particle speed unk_5C into a 3D velocity vector according to direction mode 0-8, applies optional owner scale, and adds or assigns it to unk_44. */
void Particle_ApplyDirectionalVelocity(Particle *arg0, s16 arg1) {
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
    angles.x = sBattleAnimCurrentOwner->displayObject.unk_01E.x;
    angles.y = sBattleAnimCurrentOwner->displayObject.unk_01E.y;
    angles.z = sBattleAnimCurrentOwner->displayObject.unk_01E.z;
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
    if (Particle_LacksFlags(arg0, 0x400) != 0) {
        if (obj->unk_04 & 8) {
            scale = BattleActor_GetSpecialCueScale(arg0->unk_08, arg0->unk_68);
        } else {
            scale = BattleActor_GetEffectScale(arg0->unk_08);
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

/* mkdraft:Particle_StepRotationAxis begin */
extern s32 ParticleMath_RandomSignedOffsetBySign(u32, s32);
extern s32 func_81100120(u32, s32);
extern s32 func_81100144(u32, s32);

// The callees take two arguments and are defined with s32 formals in fragment27_code.c; their
// first formal is spelled u32 here because retail loads state->step into v0 and copies it with
// `or a0,v0,zero` at each call. With an s32 first formal IDO loads step straight into a0 instead
// (diff score 695).
//@src/fragments/27/fragment27_code.c

/* Advances one s16 particle rotation axis by initializing its angular step at start frame (with optional random sign/range) and either approaching target or accumulating. */
void Particle_StepRotationAxis(s16 *arg0, unk_func_84101888 *arg1, u8 arg2, s16 *arg3) {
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
/* mkdraft:Particle_StepRotationAxis end */

/* Moves one f32 particle position component toward a target coordinate by a fixed step during the descriptor's active frame window. */
void Particle_StepTranslationAxis(f32 *arg0, unk_Particle_10_010_00C_008 *arg1, u8 arg2) {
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

/* Computes a particle's world scale unk_18 by multiplying its base size unk_1C by its owning Pokemon's move or species scale factor. */
void Particle_UpdateWorldScale(Particle *arg0, unk_Particle_10 *arg1) {
    f32 scale;

    scale = 1.0f;
    if (ParticleMath_LacksBits(&arg0->unk_14, 0x2000) && arg0->unk_08 != NULL &&
        ParticleMath_LacksBits(&arg1->unk_04, 0x80) && ParticleMath_LacksBits(&arg1->unk_04, 0x40)) {
        if (arg1->unk_04 & 8) {
            scale = BattleActor_GetSpecialCueScale(arg0->unk_08, arg0->unk_68) * 0.01f;
        } else {
            scale = BattleActor_GetEffectScale(arg0->unk_08) * 0.01f;
        }
    }
    arg0->unk_18 = arg0->unk_1C * scale;
}

/* mkdraft:Particle_SampleScaleTrack begin */

// Samples the animation table pair at *arg1 and writes the record's size at 0x1C, which
// Particle_Reset initializes to 1.0f and Particle_UpdateWorldScale multiplies into the scale at 0x18.
// A NULL arg1 leaves 0x1C untouched. Particle_FindKeyframeIndex maps the phase byte 0x7F to a keyframe
// interval of the table; on the last interval (index + 1 == count) the value is the anim
// sample anim[1][index], otherwise Particle_LerpKeyframeS16 interpolates between the table's keyframe
// times (the s16 * values at offset 4) and the anim samples, sampling at the phase. The
// phase is 0x7F, or 0x7F % table->divisor while table->mode is 0 - the same modulo
// Particle_FindKeyframeIndex applies internally; it is only passed to Particle_LerpKeyframeS16 and is not written
// back to 0x7F. The sampled value is then scaled by the record's u16 at 0x62 and by the
// 0.001f factor twice (retail folds both uses into one load of .late_rodata float
// D_84188B94). Particle_UpdateRadialOffset performs the same sampling into s16 0x66 with no scaling.

/* Samples a particle's scale keyframe curve into unk_1C, multiplies by random scale factor unk_62, and updates world scale unk_18. */
void Particle_SampleScaleTrack(Particle *arg0, unk_func_84100688 *arg1, unk_Particle_10 *arg2) {
    Func84100688Table *table;
    s16 index;
    s16 *frames;
    s32 phase;

    if (arg1 != NULL) {
        index = Particle_FindKeyframeIndex(arg1->unk_00, arg0->unk_7F);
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
            arg0->unk_1C = (f32)Particle_LerpKeyframeS16(((unk_Func84100688Table_04 *)&frames[index])->unk_00, ((unk_Func84100688Table_04 *)&frames[index])->unk_02,
                                                       arg1->unk_04[index], arg1->unk_04[index + 1],
                                                       phase);
        }
        arg0->unk_1C *= (f32)(u16) arg0->unk_62 * 0.001f * 0.001f;
        Particle_UpdateWorldScale(arg0, arg2);
    }
}
/* mkdraft:Particle_SampleScaleTrack end */

/* Runs per-frame simulation for a standard particle (modes 0, 1, 7): anchor/camera-ray tracking, size ramp, rotation/translation/radial/velocity/gravity motion, color tracks, and alpha fades. */
void Particle_UpdateStandard(Particle *arg0) {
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
            BattleAnim_UpdateParticleAnchor(arg0);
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
                Particle_UpdateWorldScale(arg0, state);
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
                    scale = BattleActor_GetSpecialCueScale(arg0->unk_08, arg0->unk_68) * 0.01f;
                else
                    scale = BattleActor_GetEffectScale(arg0->unk_08) * 0.01f;
                if (rotation) {
                    if (rotation[0])
                        Particle_StepRotationAxis(&arg0->unk_6A.x, rotation[0], arg0->unk_7F, &arg0->unk_70.x);
                    if (rotation[1])
                        Particle_StepRotationAxis(&arg0->unk_6A.y, rotation[1], arg0->unk_7F, &arg0->unk_70.y);
                    if (rotation[2])
                        Particle_StepRotationAxis(&arg0->unk_6A.z, rotation[2], arg0->unk_7F, &arg0->unk_70.z);
                }
                if (position) {
                    if (position[0])
                        Particle_StepTranslationAxis(&arg0->unk_44.x, position[0], arg0->unk_7F);
                    if (position[1])
                        Particle_StepTranslationAxis(&arg0->unk_44.y, position[1], arg0->unk_7F);
                    if (position[2])
                        Particle_StepTranslationAxis(&arg0->unk_44.z, position[2], arg0->unk_7F);
                }
                if (velocity) {
                    vector.x = vector.y = vector.z = 0.0f;
                    Particle_UpdateRadialOffset(velocity, arg0);
                    vector.z = arg0->unk_66 * scale;
                    ParticleMath_RotateVec3fY(&arg0->unk_50, vector, arg0->unk_6A);
                }
                if (dynamics) {
                    if (dynamics->unk_00) {
                        Particle_UpdateSpeed(arg0, dynamics->unk_00);
                        Particle_ApplyDirectionalVelocity(arg0, dynamics->unk_00->unk_00);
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
                Particle_SampleScaleTrack(arg0, *state->unk_10->unk_08, state);
        }
        if (ParticleMath_HasBits(&state->unk_04, 0x10000))
            BattleAnim_GetCameraEyeRotationY(&arg0->unk_6A.y);
        if (state->unk_14) {
            if (ParticleMath_HasBits(&state->unk_04, 2)) {
                if (arg0->unk_7F == state->unk_14->unk_04)
                    Particle_SetFlags(arg0, 128);
            } else {
                if (state->unk_14->unk_04 && arg0->unk_7F == state->unk_14->unk_04)
                    Particle_MarkInactive(arg0);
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
                        prim = Particle_SamplePrimColorTrack(prim_buf, colors, frame);
                    arg0->unk_84 = prim[0];
                    arg0->unk_85 = prim[1];
                    arg0->unk_86 = prim[2];
                    arg0->unk_87 = prim[3];
                }
                if (colors->unk_08) {
                    if (mode == 0)
                        env = (u8 *)&colors->unk_08[frame];
                    else if (colors->unk_00->unk_00 == 1)
                        env = Particle_SampleEnvColorTrack(env_buf, colors, frame);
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
                        if (sForcedSwitchFadeTrigger)
                            start = 1;
                    } else if (arg0->unk_14 & 1) {
                        if (BattleAnim_GetImpactPhaseFlag()) {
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
                            Particle_MarkInactive(arg0);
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
/* Writes anchor 1's world position from a particle's display object into the shared anchor array sParticleSharedAnchors when configured by its descriptor. */
void Particle_RecordAnchorPosition(S1_unk_D_86002F58_004_000 *arg0, unk_Particle_10 *arg1) {
    unk_Particle_10_010_010 *temp_v0;
    unk_Particle_10_010 *temp_v1;

    if (arg1 != NULL) {
        temp_v1 = arg1->unk_10;
        if (temp_v1 != NULL) {
            temp_v0 = temp_v1->unk_10;
            if ((temp_v0 != NULL) && (temp_v0->unk_00 == 0)) {
                GeoRender_FindAnchorPosition(arg0, 1, &sParticleSharedAnchors[temp_v0->unk_02]);
            }
        }
    }
}

/* mkdraft:Particle_UpdateTransformAndModel begin */
void Particle_UpdateTransformAndModel(Particle *arg0) {
    unk_Particle_10 *sp24 = arg0->unk_10;

    switch (arg0->unk_7C) {
    case 0:
        Particle_UpdateStandard(arg0);
        break;
    case 1:
        Particle_UpdateStandard(arg0);
        break;
    case 7:
        Particle_UpdateStandard(arg0);
        break;
    }
    arg0->unk_20.x = arg0->unk_38.x + arg0->unk_2C.x + arg0->unk_44.x + arg0->unk_50.x;
    arg0->unk_20.y = arg0->unk_38.y + arg0->unk_2C.y + arg0->unk_44.y + arg0->unk_50.y;
    arg0->unk_20.z = arg0->unk_38.z + arg0->unk_2C.z + arg0->unk_44.z + arg0->unk_50.z;
    Particle_RecordAnchorPosition(arg0->unk_0C, sp24);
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
/* mkdraft:Particle_UpdateTransformAndModel end */

/* Marks a mode-0 model particle inactive once its non-looping display-object transform animation finishes forward or in reverse. */
void Particle_CheckModelAnimEnd(Particle *arg0) {
    unk_Particle_10 *state = arg0->unk_10;
    if (arg0->unk_0C == NULL) return;
    if (state == NULL) return;
    if (arg0->unk_0C->unk_040.unk_04 == NULL) return;
    if ((arg0->unk_0C->unk_040.unk_04->unk_00 & 2) == 0) return;
    if (ParticleMath_LacksBits(&state->unk_04, 0x2000) == 0) return;
    if (ParticleMath_HasBits(&state->unk_04, 0x4000) != 0) {
        if (arg0->unk_0C->unk_040.unk_08 == 0) Particle_MarkInactive(arg0);
    } else if (ModelAnim_IsFinished(arg0->unk_0C) != 0) Particle_MarkInactive(arg0);
}

// Updates each active record (nonzero byte 0x98) of the 300 156-byte records at
// sParticlePool according to its mode byte unk_7C.
void Particle_UpdatePool(void) {
    s32 i;
    Particle *record = sParticlePool;

    for (i = 0; i < PARTICLE_COUNT; i++, record++) {
        if (record->inUse == 0) {
            continue;
        }
        switch (record->unk_7C) {
            case 0:
                Particle_UpdateTransformAndModel(record);
                Particle_CheckModelAnimEnd(record);
                break;
            case 1:
                if (Particle_LacksFlags(record, 0x800)) {
                    Particle_UpdateTransformAndModel(record);
                }
                break;
            case 7:
                if (Particle_LacksFlags(record, 0x800)) {
                    Particle_UpdateTransformAndModel(record);
                }
                break;
            case 2:
                Particle_UpdateColorOverlay(record);
                break;
            case 4:
                BattleAnim_GetPointAlongCameraRay(&record->unk_0C->unk_024, 50.0f);
                Particle_UpdateColorOverlay(record);
                break;
            case 8:
                Particle_UpdateColorOverlay(record);
                break;
            case 5:
                Particle_UpdateOwnerModelTint(record);
                break;
            case 6:
                Particle_UpdateStageLightTints(record);
                break;
            case 3:
                break;
        }
        if (Particle_ShouldDestroy(record)) {
            BattleAnim_ReleaseParticleDisplayObject(record);
            Particle_Free(record);
        }
    }
}

// Passes the record's position (0x20), rotation (0x6A) and scale (0x18) to the
// handler for type, all defined in fragment79_372DE0.
//@src/fragments/79/fragment79_372DE0.c
void Particle_PushDrawMatrix(Particle *record, S1_unk_D_86002F34_00C *matrix, s32 type) {
    switch (type) {
        case 0:
            ParticleGfx_PushTransformMatrix(record->unk_20, record->unk_6A, record->unk_18);
            break;
        case 1:
            ParticleGfx_PushBillboardMatrix(matrix, record->unk_20, record->unk_18);
            break;
        case 2:
            ParticleGfx_PushTransformMatrixYScaled(record->unk_20, record->unk_6A, record->unk_18);
            break;
        case 3:
            ParticleGfx_PushBillboardRotatedMatrixYScaled(matrix, record->unk_20, record->unk_18, record->unk_6A.z);
            break;
        case 4:
            ParticleGfx_PushBillboardRotatedMatrix(matrix, record->unk_20, record->unk_18, record->unk_6A.z);
            break;
        case 5:
            ParticleGfx_Push2DTransform(record->unk_20.x, record->unk_20.y, record->unk_6A.z, record->unk_18);
            break;
        case 6:
            ParticleGfx_Push2DTransformYScaled(record->unk_20.x, record->unk_20.y, record->unk_6A.z, record->unk_18);
            break;
    }
}

// Load the other player's color buffer as an RGBA16 texture.
//@src/fragments/79/fragment79_38D510.c
//@src/7A50.c
Gfx *Particle_LoadOpponentPortraitTex(Gfx *arg0, Particle *arg1) {
    GfxImage *image;
    u32 width;
    u32 height;

    image = BattleActor_GetThumbnailImage(BattleActor_GetOpponent(arg1->unk_08));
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

/* mkdraft:Particle_SetRenderMode begin */
void Particle_SetRenderMode(u16 arg0, Particle *arg1) {
    u16 flags = arg0;

    switch (flags & 0x3F) {
    case 0x3F:
        D_800D0510 = Particle_LoadOpponentPortraitTex(D_800D0510, arg1);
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
/* mkdraft:Particle_SetRenderMode end */

/* Pushes a particle's transform matrix and renders each display-list sub-part of its sBattleAnimAssetPointers asset with material callback func_8100348C and render mode. */
void Particle_DrawModel(Particle *record, unk_Particle_10 *arg1, S1_unk_D_86002F34_00C *matrix) {
    unk_Particle_10_014 *id;
    unk_D_8418CA20 *entry;
    unk_D_8418CA20_004 *model;
    u16 type;
    u16 count;
    void (*draw)(u8 *, s32);
    s32 i;

    if (arg1 != NULL && (id = arg1->unk_14) != NULL && id->unk_00 != 0) {
        entry = (unk_D_8418CA20 *)sBattleAnimAssetPointers[id->unk_00];
        model = entry->unk_04;
        type = entry->unk_00;
        count = entry->unk_02;
        draw = (void (*)(u8 *, s32))Util_ConvertAddrToVirtAddr(func_8100348C);
        Particle_PushDrawMatrix(record, matrix, type);
        for (i = 0; i < count; i++) {
            draw(record, model->unk_00);
            Particle_SetRenderMode(model->unk_06, record);
            gSPDisplayList(D_800D0510++, model->unk_08);
            model++;
        }
    }
}

/* Pushes a particle's 2D transform matrix and draws the fixed full-screen overlay quad asset sBattleAnimScreenQuadAsset. */
void Particle_DrawScreenOverlayQuad(Particle *record, S1_unk_D_86002F34_00C *matrix) {
    s32 pad[2];
    unk_D_8418CA20_004 *model;
    u16 type;
    void (*draw)(u8 *, s32);

    model = sBattleAnimScreenQuadAsset->unk_04;
    type = sBattleAnimScreenQuadAsset->unk_00;
    draw = (void (*)(u8 *, s32))Util_ConvertAddrToVirtAddr(func_8100348C);
    Particle_PushDrawMatrix(record, matrix, type);
    draw(record, model->unk_00);
    Particle_SetRenderMode(model->unk_06, record);
    gSPDisplayList(D_800D0510++, model->unk_08);
}

/* Renders all visible 3D world particles whose render-layer assignment matches the active viewport layer D_80094910->unk_18. */
void Particle_RenderWorld(S1_unk_D_86002F34_00C *arg0) {
    s32 i;
    s32 result;
    Particle *record;
    unk_Particle_10 *child;

    record = sParticlePool;
    for (i = 0; i < PARTICLE_COUNT; i++, record++) {
        if (record->inUse != 0) {
            if (Particle_LacksFlags(record, 0x102800) != 0) {
                if (Particle_HasFlags(record, 0x1000) != 0) {
                    child = record->unk_10;
                    result = 0;
                    if ((child != NULL) && ((child->unk_08 & 2) != 0)) {
                        result = 3;
                    }
                    if (result == D_80094910->unk_18) {
                        Particle_DrawModel(record, child, arg0);
                    }
                }
            }
        }
    }
}

/* Renders all visible 2D orthographic particles, drawing normal assets via Particle_DrawModel or the full-screen quad via Particle_DrawScreenOverlayQuad when flag 0x4000 is set. */
void Particle_RenderOrtho(S1_unk_D_86002F34_00C *arg0) {
    s32 mask = 0x100800;
    s32 i;
    Particle *record;

    record = sParticlePool;
    for (i = 0; i < PARTICLE_COUNT; i++, record++) {
        if ((record->inUse != 0) && (Particle_LacksFlags(record, mask) != 0) && (Particle_HasFlags(record, 0x1000) != 0) && (Particle_HasFlags(record, 0x2000) != 0)) {
            if (Particle_LacksFlags(record, 0x4000) != 0) {
                unk_Particle_10 *child = record->unk_10;
                Particle_DrawModel(record, child, arg0);
            } else {
                Particle_DrawScreenOverlayQuad(record, arg0);
            }
        }
    }
}
