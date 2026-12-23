#include "global.h"
#include "fragment79.h"
#include "3280.h"

/* Empty debug-message stub called on HMS effect display allocation or removal failure. */
void func_84105CA0(u8 *arg0) {}

/* Empty debug or lifecycle hook stub called at the end of BattleAnim_Initialize. */
void func_84105CA8(void) {}
/* Uncalled empty debug stub taking a pointer argument. */
void func_84105CB0(u8 *arg0) {}

/* Uncalled empty debug stub taking a pointer argument. */
void func_84105CB8(u8 *arg0) {}

/* Uncalled empty debug stub taking a pointer argument. */
void func_84105CC0(u8 *arg0) {}

/* Uncalled empty void debug stub. */
void func_84105CC8(void) {}
/* Empty padding stub following func_84105CC8. */
void func_84105CC8_padding(void) {}
/* Empty padding stub following func_84105CC8_padding. */
void func_84105CC8_padding2(void) {}
/* Empty padding stub following func_84105CC8_padding2. */
void func_84105CC8_padding3(void) {}

/* Empty debug or profiling stub called at the end of BattleAnim_UpdateFrame. */
void func_84105CE8(void) {}
/* Empty debug or profiling stub called on render pass 4 of BattleAnim_RenderPass. */
void func_84105CF0(void) {}

/* Uncalled empty debug stub taking a pointer argument. */
void func_84105CF8(u8 *arg0) {}

/* Allocates and zeroes the 64-entry particle emitter pool sParticleEmitterPool and resets the allocation cursor sParticleEmitterPoolCursor. */
void ParticleEmitter_InitPool(void) {
    sParticleEmitterPool = main_pool_alloc(64 * sizeof(unk_D_84190150), 0);
    _bzero(sParticleEmitterPool, 64 * sizeof(unk_D_84190150));
    sParticleEmitterPoolCursor = 0;
}
/* Claims the next unused slot from the 64-entry particle emitter pool sParticleEmitterPool round-robin, or returns NULL if full. */
unk_D_84190150 *ParticleEmitter_AllocSlot(void) {
    s32 i;
    s32 index;
    unk_D_84190150 *ptr;
    index = sParticleEmitterPoolCursor;
    ptr = &sParticleEmitterPool[index];
    for (i = 0; i < 0x40; i++) {
        if ((ptr->unk_08 & 1) == 0)
            break;
        index++;
        if (index >= 0x40) {
            index = 0;
            ptr = sParticleEmitterPool;
        } else
            ptr++;
    }
    if (i >= 0x40)
        ptr = NULL;
    else {
        sParticleEmitterPoolCursor = index + 1;
        if (sParticleEmitterPoolCursor >= 0x40)
            sParticleEmitterPoolCursor = 0;
    }
    return ptr;
}

/* Allocates a particle emitter slot, resets its wave timers and descriptor pointer, sets repeat count 1, and marks it active. */
unk_D_84190150 *ParticleEmitter_Create(void) {
    unk_D_84190150 *entry;

    entry = ParticleEmitter_AllocSlot();
    if (entry != NULL) {
        entry->unk_04 = 0;
        entry->unk_05 = 0;
        entry->unk_06 = 0;
        entry->unk_07 = 1;
        entry->unk_08 = 0;
        entry->unk_00 = NULL;
        entry->unk_08 |= 1;
    }
    return entry;
}
/* Resets an active particle emitter slot's counters and clears its in-use flags so the slot can be reused. */
void ParticleEmitter_Free(unk_D_84190150 *arg0) {
    arg0->unk_07 = 0;
    arg0->unk_08 = 0;
    arg0->unk_05 = 0;
    arg0->unk_04 = 0;
    arg0->unk_06 = arg0->unk_07 & 0xFF;
}

/* Frees all active particle emitters across the 64-entry pool sParticleEmitterPool. */
void ParticleEmitter_ClearAll(void) {
    unk_D_84190150 *ptr = sParticleEmitterPool;
    s32 i = 0;
    while (i != 0x40) {
        if (ptr->unk_08 & 1) {
            ParticleEmitter_Free(ptr);
        }
        i++;
        ptr++;
    }
}

/* Generates an unsigned (sign == 0) or signed (sign != 0) random s16 offset within range, promoting 0xFFFF to a full 0x10000 turn. */
s16 ParticleEmitter_RandomOffsetS16(s16 sign, u16 range) {
    s32 limit;

    if (!range) {
        return 0;
    } else {
        limit = range;
        if (range == 0xFFFF) {
            limit = 0x10000;
        }
        if (sign == 0) {
            return ParticleMath_RandomRange(limit);
        } else {
            return ParticleMath_RandomSigned(limit);
        }
    }
}

extern Vec3f *ParticleMath_RotateVec3fY(Vec3f *, Vec3f, Vec3s);
/* Rotates an offset vector by the current animation owner's rotationY, multiplies by scale, and adds it to pos. */
void ParticleEmitter_AddOwnerRotatedOffset(Vec3f *pos, Vec3f velocity, f32 scale) {
    Vec3f rotated;

    ParticleMath_RotateVec3fY(&rotated, velocity, sBattleAnimCurrentOwner->displayObject.unk_01E);
    pos->x += rotated.x * scale;
    pos->y += rotated.y * scale;
    pos->z += rotated.z * scale;
}

// Writes a three-component velocity to arg0. Modes 0 and 1 store
// ParticleEmitter_RandomOffsetS16 offsets drawn from range.x, range.y and range.z. Modes 2, 3 and
// 5 scale the unit direction of the Euler angles at arg4 + 0x6A/0x6C/0x6E by
// ParticleMath_RandomRange(range.x) + range.y; modes 2 and 3 rotate about all
// three axes (D_80087E50 holds sine, D_80088E50 cosine of angle >> 4), while
// mode 5 uses the x angle only.

/* Generates a 3D random spawn offset vector in Cartesian box (modes 0/1), 3D Euler radial (modes 2/3), or 2D circular (mode 5) coordinates. */
void ParticleEmitter_CalcRandomOffsetVec(f32 *arg0, s16 arg1, ParticleEulerRange range, Particle *arg4) {
    f32 temp;

    if (arg1 == 0) {
        arg0[0] = ParticleEmitter_RandomOffsetS16(0, range.x);
        arg0[1] = ParticleEmitter_RandomOffsetS16(0, range.y);
        arg0[2] = ParticleEmitter_RandomOffsetS16(0, range.z);
        return;
    }
    if (arg1 == 1) {
        arg0[0] = ParticleEmitter_RandomOffsetS16(1, range.x);
        arg0[1] = ParticleEmitter_RandomOffsetS16(1, range.y);
        arg0[2] = ParticleEmitter_RandomOffsetS16(1, range.z);
        return;
    }
    if (arg1 == 2) {
        temp = (f32)(u32)(ParticleMath_RandomRange(range.x) + range.y);
        arg0[0] = (D_80087E50[(u16) arg4->unk_6A.x >> 4] * D_80088E50[(u16) arg4->unk_6A.y >> 4] *
                       D_80087E50[(u16) arg4->unk_6A.z >> 4] +
                   D_80088E50[(u16) arg4->unk_6A.x >> 4] * D_80087E50[(u16) arg4->unk_6A.y >> 4]) *
                  temp;
        arg0[1] = (-temp * D_80087E50[(u16) arg4->unk_6A.x >> 4]) * D_80088E50[(u16) arg4->unk_6A.z >> 4];
        arg0[2] = (D_80088E50[(u16) arg4->unk_6A.x >> 4] * D_80088E50[(u16) arg4->unk_6A.y >> 4] -
                   (D_80087E50[(u16) arg4->unk_6A.x >> 4] * D_80087E50[(u16) arg4->unk_6A.y >> 4]) *
                       D_80087E50[(u16) arg4->unk_6A.z >> 4]) *
                  temp;
        return;
    }
    if (arg1 == 3) {
        temp = (f32)(u32)(ParticleMath_RandomRange(range.x) + range.y);
        arg0[0] = (D_80087E50[(u16) arg4->unk_6A.x >> 4] * D_80088E50[(u16) arg4->unk_6A.y >> 4] *
                       D_80087E50[(u16) arg4->unk_6A.z >> 4] +
                   D_80088E50[(u16) arg4->unk_6A.x >> 4] * D_80087E50[(u16) arg4->unk_6A.y >> 4]) *
                  temp;
        arg0[1] = (-temp * D_80087E50[(u16) arg4->unk_6A.x >> 4]) * D_80088E50[(u16) arg4->unk_6A.z >> 4];
        arg0[2] = (D_80088E50[(u16) arg4->unk_6A.x >> 4] * D_80088E50[(u16) arg4->unk_6A.y >> 4] -
                   (D_80087E50[(u16) arg4->unk_6A.x >> 4] * D_80087E50[(u16) arg4->unk_6A.y >> 4]) *
                       D_80087E50[(u16) arg4->unk_6A.z >> 4]) *
                  temp;
        return;
    }
    if (arg1 == 5) {
        temp = (f32)(u32)(ParticleMath_RandomRange(range.x) + range.y);
        arg0[0] = D_80087E50[(u16) arg4->unk_6A.x >> 4] * temp;
        arg0[1] = D_80088E50[(u16) arg4->unk_6A.x >> 4] * temp;
        arg0[2] = 0.0f;
    }
}

// Adds ParticleEmitter_RandomOffsetS16 offsets to rect's first three halfwords: mode 0 draws them
// with sign 0 (ParticleMath_RandomRange), mode 1 with sign 1
// (ParticleMath_RandomSigned), and mode 4 adds the offsets cached in
// sParticleBurstRotationJitter, redrawing them with sign 0 first when keep is 0.
void ParticleEmitter_ApplyRotationJitter(s16 *rect, s16 mode, RectJitterRange range, s16 keep) {
    if (mode == 0) {
        rect[0] += ParticleEmitter_RandomOffsetS16(0, range.x);
        rect[1] += ParticleEmitter_RandomOffsetS16(0, range.y);
        rect[2] += ParticleEmitter_RandomOffsetS16(0, range.width);
    } else if (mode == 1) {
        rect[0] += ParticleEmitter_RandomOffsetS16(1, range.x);
        rect[1] += ParticleEmitter_RandomOffsetS16(1, range.y);
        rect[2] += ParticleEmitter_RandomOffsetS16(1, range.width);
    } else if (mode == 4) {
        if (keep == 0) {
            sParticleBurstRotationJitter[0] = ParticleEmitter_RandomOffsetS16(0, range.x);
            sParticleBurstRotationJitter[1] = ParticleEmitter_RandomOffsetS16(0, range.y);
            sParticleBurstRotationJitter[2] = ParticleEmitter_RandomOffsetS16(0, range.width);
        }
        rect[0] += sParticleBurstRotationJitter[0];
        rect[1] += sParticleBurstRotationJitter[1];
        rect[2] += sParticleBurstRotationJitter[2];
    }
}
/* Computes an element index into a per-particle spawn parameter table from indexing mode arg2 (1-6), emitter wave count, burst size, and particle index. */
s16 ParticleEmitter_ResolveTableIndex(unk_D_84190150 *arg0, unk_Particle_10 *arg1, u16 arg2, unsigned long arg3) {
    s16 result;

    switch (arg2) {
    case 1:
        result = 0;
        break;
    case 2:
        result = (arg0->unk_06 * arg1->unk_03) + arg3;
        break;
    case 3:
        result = arg3;
        break;
    case 4:
        result = arg3;
        break;
    case 5:
        result = (arg0->unk_06 * arg1->unk_03) + arg3;
        break;
    case 6:
        result = arg0->unk_06;
        break;
    default:
        result = 0;
        break;
    }
    return result;
}

/* Adds a base plus random signed offset along one axis scaled by arg4, optionally reusing one sample across all particles in a burst. */
void ParticleEmitter_ApplyAxisSpawnOffset(f32 *arg0, unk_Particle_10_010_00C_008 *arg1, s16 *arg2, s16 arg3, f32 arg4) {
    if (arg1 != NULL) {
        if (arg1->unk_00 == 1) {
            if (arg3 == 0) {
                *arg2 = ParticleEmitter_RandomOffsetS16(1, arg1->unk_0C);
            }
        } else {
            *arg2 = ParticleEmitter_RandomOffsetS16(1, arg1->unk_0C);
        }
        *arg0 += (f32)(arg1->unk_06 + *arg2) * arg4;
    }
}

/* Finds an active particle tagged with descriptor bit 0x400000 and matching flag bit 2, and adds its world position unk_20 to arg0->unk_2C. */
void ParticleEmitter_InheritTaggedPosition(Particle *arg0) {
    Particle *record;
    Particle *found;
    s32 i;

    record = sParticlePool;
    found = NULL;
    i = 0;
    do {
        if ((record->inUse != 0) && (record->unk_10 != NULL) &&
            (ParticleMath_HasBits(&(0, record->unk_10)->unk_04, 0x400000) != 0)) {
            if (Particle_HasFlags(record, 2) != 0) {
                if (Particle_HasFlags(arg0, 2) != 0) {
                    found = record;
                    break;
                }
            } else if (Particle_LacksFlags(arg0, 2) != 0) {
                found = record;
                break;
            }
        }
        i++;
        record++;
    } while (i != PARTICLE_COUNT);

    if (found != NULL) {
        arg0->unk_2C.x += found->unk_20.x;
        arg0->unk_2C.y += found->unk_20.y;
        arg0->unk_2C.z += found->unk_20.z;
    }
}

/* Applies indexed initial scale/delay, rotation, owner-rotated offset, and alpha tables from descriptor unk_0C to a newly spawned particle. */
void ParticleEmitter_ApplyIndexedParams(Particle *arg0, unk_D_84190150 *arg1, u32 arg2, f32 arg3) {
    unk_Particle_10 *root;
    u16 index;
    u16 scale;
    Vec3f vel;
    Vec3f padA;
    s16 (*c0)[4];
    Vec3s *c1;
    Vec3s *c2;
    s16 *c3;
    root = arg1->unk_00;
    if (root->unk_0C == NULL) {
        return;
    }

    c0 = root->unk_0C->unk_04;
    if (root->unk_0C->unk_04 != NULL) {
        index = root->unk_0C->unk_00 & 0xF;
        scale = ParticleEmitter_ResolveTableIndex(arg1, root, index, arg2);
        arg0->unk_7D = scale;
        do {
        } while (0);
        c0 += (u8)scale;
        arg0->unk_80 = (*c0)[3];
        arg0->unk_1C = (f32)(*c0)[0] * 0.001f;
    }

    c1 = root->unk_0C->unk_08;
    if (root->unk_0C->unk_08 != NULL) {
        index = (root->unk_0C->unk_00 >> 4) & 0xF;
        scale = ParticleEmitter_ResolveTableIndex(arg1, root, index, arg2);
        if ((index == 4) || (index == 5)) {
            arg0->unk_6A.x += c1->x * scale;
            arg0->unk_6A.y += c1->y * scale;
            arg0->unk_6A.z += c1->z * scale;
        } else {
            c1 += scale;
            arg0->unk_6A.x += c1->x;
            arg0->unk_6A.y += c1->y;
            arg0->unk_6A.z += c1->z;
        }
    }
    c2 = root->unk_0C->unk_0C;
    if (root->unk_0C->unk_0C != NULL) {
        if ((root->unk_04 & 1) == 0) {
            index = (root->unk_0C->unk_00 >> 8) & 0xF;
            c2 += ParticleEmitter_ResolveTableIndex(arg1, root, index, arg2);
            if (Particle_LacksFlags(arg0, 0x2000)) {
                vel.x = c2->x;
                vel.y = c2->y;
                vel.z = c2->z;
                ParticleEmitter_AddOwnerRotatedOffset(&arg0->unk_2C, vel, arg3);
            } else {
                arg0->unk_2C.x += (f32)c2->x;
                arg0->unk_2C.y += (f32)c2->y;
            }
        }
    }
    c3 = root->unk_0C->unk_10;
    if (root->unk_0C->unk_10 != NULL) {
        index = (root->unk_0C->unk_00 >> 12) & 0xF;
        c3 += ParticleEmitter_ResolveTableIndex(arg1, root, index, arg2);
        arg0->unk_87 = *c3;
        if (ParticleMath_LacksBits(&root->unk_04, 0x200) || ParticleMath_HasBits(&root->unk_04, 0x800)) {
            fragment27_main(&arg0->unk_14, 0x10);
        }
    }
}
/* Initializes a spawned particle's start delay, rotation/position jitter, scale/speed random factors, axis offsets, and gravity variance from descriptor unk_10. */
void ParticleEmitter_ApplyMotionConfig(Particle *arg0, unk_Particle_10 *arg1, s32 arg2, f32 arg3) {
    extern s16 sParticleBurstAxisOffsetXY[2], sParticleBurstAxisOffsetZ;
    Vec3f velocity;
    unk_Particle_10_010_000 *range;
    s32 tmp;

    if (arg1->unk_10 == NULL)
        return;
    if (arg1->unk_10->unk_00 != NULL) {
        Particle_SetFlags(arg0, 0x800);
        range = arg1->unk_10->unk_00;
        if (range->unk_00 == 1)
            arg0->unk_81 = range->unk_02 * arg2 + 1;
        else if (range->unk_00 == 2)
            arg0->unk_81 = arg2 % range->unk_02 + 1;
        else if (range->unk_00 == 3)
            arg0->unk_81 = ParticleMath_RandomRange(range->unk_02);
        else
            arg0->unk_81 = range->unk_02;
    }
    {
        unk_Particle_10_010_004 *motion_cfg = arg1->unk_10->unk_04;
        if (motion_cfg != NULL) {
            unk_Particle_10_010_004_004 *jitter = motion_cfg->unk_04;
            if (jitter != NULL) {
                ParticleEmitter_ApplyRotationJitter(&arg0->unk_6A.x, jitter->unk_00, jitter->unk_02, arg2);
            }
            {
                unk_Particle_10_010_004_008 *euler = arg1->unk_10->unk_04->unk_08;
                if (euler != NULL) {
                    ParticleEmitter_CalcRandomOffsetVec(&velocity.x, euler->unk_00, euler->unk_02, arg0);
                    ParticleEmitter_AddOwnerRotatedOffset(&arg0->unk_2C, velocity, arg3);
                }
            }
        }
    }
    if (arg1->unk_10->unk_08 != NULL) {
        unk_func_84100688 *lifetime = *arg1->unk_10->unk_08;
        if (lifetime != NULL) {
            if (lifetime->unk_08 != 0) {
                tmp = lifetime->unk_08;
                arg0->unk_62 = lifetime->unk_0A + ParticleMath_RandomSigned(tmp);
            } else {
                arg0->unk_62 = 1000;
            }
        }
    }
    if (arg1->unk_10->unk_0C == NULL)
        return;
    if (arg1->unk_10->unk_0C->unk_00 != NULL) {
        unk_func_84100688 *size_range;
        unk_Particle_10_010_00C_000_000_004 *speed;
        if (arg1->unk_10->unk_0C->unk_00->unk_00 != NULL) {
            if (arg1->unk_10->unk_0C->unk_00->unk_00->unk_08 != NULL) {
                size_range = arg1->unk_10->unk_0C->unk_00->unk_00->unk_08;
                if (size_range->unk_08 != 0) {
                    tmp = size_range->unk_08;
                    arg0->unk_64 = size_range->unk_0A + ParticleMath_RandomSigned(tmp);
                } else {
                    arg0->unk_64 = 100;
                }
            } else {
                if (arg1->unk_10->unk_0C->unk_00->unk_00->unk_04 != NULL) {
                    speed = arg1->unk_10->unk_0C->unk_00->unk_00->unk_04;
                    tmp = speed->unk_00;
                    if (tmp == 1) {
                        arg0->unk_5C = speed->unk_04 * 0.01f;
                        if (speed->unk_0A != 0) {
                            tmp = speed->unk_0A;
                            arg0->unk_5C += 0.01f * (f32)(u32)ParticleMath_RandomRange(tmp);
                        }
                    } else if (tmp == 2) {
                        arg0->unk_5C = speed->unk_04 * 0.01f;
                        if (speed->unk_0A != 0) {
                            arg0->unk_5C += (0.01f * speed->unk_0A) * arg2;
                        }
                    }
                }
            }
        }
    }
    {
        unk_Particle_10_010_00C_008 **axes;
        if (arg1->unk_10->unk_0C->unk_08 != NULL) {
            axes = arg1->unk_10->unk_0C->unk_08;
            ParticleEmitter_ApplyAxisSpawnOffset(&arg0->unk_44.x, axes[0], &sParticleBurstAxisOffsetXY[0], arg2, arg3);
            ParticleEmitter_ApplyAxisSpawnOffset(&arg0->unk_44.y, axes[1], &sParticleBurstAxisOffsetXY[1], arg2, arg3);
            ParticleEmitter_ApplyAxisSpawnOffset(&arg0->unk_44.z, axes[2], &sParticleBurstAxisOffsetZ, arg2, arg3);
        }
    }
    if (arg1->unk_10->unk_0C->unk_00 != NULL) {
        if (arg1->unk_10->unk_0C->unk_00->unk_04 != NULL) {
            tmp = arg1->unk_10->unk_0C->unk_00->unk_04->unk_02;
            if (tmp != 0) {
                arg0->unk_96[1] = arg1->unk_10->unk_0C->unk_00->unk_04->unk_03 + ParticleMath_RandomSigned(tmp);
            } else {
                arg0->unk_96[1] = 100;
            }
        }
    }
}

/* Initializes a spawned particle's primary RGBA, environment RGBA, and fade-in alpha state from descriptor unk_14 and sets corresponding color flags. */
void ParticleEmitter_ApplyColorConfig(Particle *arg0, unk_Particle_10 *arg1) {
    if (arg1->unk_14 != NULL) {
        if (arg1->unk_14->unk_08 != NULL) {
            if (arg1->unk_14->unk_08->unk_04 != NULL) {
                arg0->unk_84 = arg1->unk_14->unk_08->unk_04->r;
                arg0->unk_85 = arg1->unk_14->unk_08->unk_04->g;
                arg0->unk_86 = arg1->unk_14->unk_08->unk_04->b;
                arg0->unk_87 = arg1->unk_14->unk_08->unk_04->a;
                fragment27_main(&arg0->unk_14, 4);
                if (ParticleMath_LacksBits(&arg1->unk_04, 0x200) || ParticleMath_HasBits(&arg1->unk_04, 0x800)) {
                    fragment27_main(&arg0->unk_14, 0x10);
                }
            }
            if (arg1->unk_14->unk_08->unk_08 != NULL) {
                arg0->unk_8B = arg1->unk_14->unk_08->unk_08->r;
                arg0->unk_8C = arg1->unk_14->unk_08->unk_08->g;
                arg0->unk_8D = arg1->unk_14->unk_08->unk_08->b;
                arg0->unk_8E = arg1->unk_14->unk_08->unk_08->a;
                fragment27_main(&arg0->unk_14, 0x28);
            }
        }
        if (arg1->unk_14->unk_0C == NULL) {
            return;
        }
        if (arg1->unk_14->unk_0C->unk_00 == NULL) {
            return;
        }
        arg0->unk_87 = arg1->unk_14->unk_0C->unk_00[0];
        arg0->unk_88 = arg1->unk_14->unk_0C->unk_00[1];
        arg0->unk_89 = arg1->unk_14->unk_0C->unk_00[2];
        arg0->unk_8A = arg1->unk_14->unk_0C->unk_00[3];
        if (ParticleMath_LacksBits(&arg1->unk_04, 0x200) || ParticleMath_HasBits(&arg1->unk_04, 0x800)) {
            fragment27_main(&arg0->unk_14, 0x10);
        }
        if (ParticleMath_HasBits(&arg1->unk_04, 0x1000)) {
            arg0->unk_8E = arg1->unk_14->unk_0C->unk_00[0];
            arg0->unk_8F = arg1->unk_14->unk_0C->unk_00[1];
            arg0->unk_90 = arg1->unk_14->unk_0C->unk_00[2];
            arg0->unk_91 = arg1->unk_14->unk_0C->unk_00[3];
            fragment27_main(&arg0->unk_14, 0x20);
        }
    }
}

/* Binds descriptor, mode, move/event ID, and active owner to a spawned particle and translates descriptor option bits into particle runtime flags. */
void ParticleEmitter_CopyDescriptorFlags(unk_D_84190150 *arg0, Particle *arg1) {
    unk_Particle_10 *temp_s1;

    temp_s1 = arg0->unk_00;
    arg1->unk_10 = temp_s1;
    arg1->unk_7C = arg0->unk_09;
    arg1->unk_68 = arg0->unk_0A;
    arg1->unk_08 = sBattleAnimCurrentOwner;
    if (temp_s1->unk_04 & 0x10) {
        Particle_SetFlags(arg1, 1);
    }
    if (temp_s1->unk_04 & 0x400) {
        Particle_SetFlags(arg1, 0x40);
    }
    if (temp_s1->unk_04 & 8) {
        Particle_SetFlags(arg1, 0x200);
    }
    if (temp_s1->unk_04 & 0x20000000) {
        Particle_SetFlags(arg1, 0x10000);
    }
    if (temp_s1->unk_04 & 4) {
        Particle_SetFlags(arg1, 0x100);
    }
    if (temp_s1->unk_04 & 0x100) {
        Particle_SetFlags(arg1, 0x400);
    }
    if (temp_s1->unk_04 & 0x10000000) {
        Particle_SetFlags(arg1, 0x20000);
    }
    if (temp_s1->unk_04 & 0x08000000) {
        Particle_SetFlags(arg1, 0x8000);
    }
    if (temp_s1->unk_04 & 0x80000000) {
        Particle_SetFlags(arg1, 0x40000);
    }
    if (temp_s1->unk_08 & 4) {
        Particle_SetFlags(arg1, 0x80000);
        sForcedSwitchFadeTrigger = 0;
    }
}
/* mkdraft:ParticleEmitter_SpawnWorldBurst begin */

/* Spawns a burst of child->unk_03 3D particles at anchor ID mode, applying owner offsets/scale, configs, and creating display models or billboard markers. */
void ParticleEmitter_SpawnWorldBurst(unk_D_84190150 *arg0, s32 mode, s32 updateFlag) {
    unk_Particle_10 *child;
    Particle *node;
    Vec3f offset;
    Vec3f rotated;
    s32 index;
    f32 scale;

    child = arg0->unk_00;
    if (child != NULL) {
        for (index = 0; index < child->unk_03; index++) {
            node = Particle_New();
            if (node == NULL) {
                break;
            }
            ParticleEmitter_CopyDescriptorFlags(arg0, node);
            node->unk_7E = mode;
            if (updateFlag) {
                Particle_SetFlags(node, 2);
            }
            node->unk_6A.y = sBattleAnimCurrentOwner->displayObject.unk_01E.y;
            if (child->unk_04 & 0x80) {
                scale = 1.0f;
            } else if (child->unk_04 & 8) {
                scale = (f32)BattleActor_GetSpecialCueScale(sBattleAnimCurrentOwner, arg0->unk_0A) * 0.01f;
            } else {
                scale = (f32)BattleActor_GetEffectScale(sBattleAnimCurrentOwner) * 0.01f;
            }
            if (ParticleMath_LacksBits(&child->unk_04, 0x800020)) {
                if (ParticleMath_LacksBits(&child->unk_04, 8)) {
                    offset.x = (f32)(s8)BattleActor_GetEffectOffsetX(sBattleAnimCurrentOwner);
                    offset.y = (f32)(s8)BattleActor_GetEffectOffsetY(sBattleAnimCurrentOwner);
                    offset.z = (f32)(s8)BattleActor_GetEffectOffsetZ(sBattleAnimCurrentOwner);
                } else {
                    offset.x = (f32)(s8)BattleActor_GetSpecialCueOffsetX(sBattleAnimCurrentOwner, arg0->unk_0A);
                    offset.y = (f32)(s8)BattleActor_GetSpecialCueOffsetY(sBattleAnimCurrentOwner, arg0->unk_0A);
                    offset.z = (f32)(s8)BattleActor_GetSpecialCueOffsetZ(sBattleAnimCurrentOwner, arg0->unk_0A);
                }
                ParticleMath_RotateVec3fY(&rotated, offset, sBattleAnimCurrentOwner->displayObject.unk_01E);
                node->unk_2C.x += rotated.x;
                node->unk_2C.y += rotated.y;
                node->unk_2C.z += rotated.z;
            }
            ParticleEmitter_ApplyIndexedParams(node, arg0, index, scale);
            ParticleEmitter_ApplyMotionConfig(node, child, index, scale);
            node->unk_18 = node->unk_1C * scale;
            ParticleEmitter_ApplyColorConfig(node, child);
            if (child->unk_14 != NULL) {
                if (arg0->unk_09 == 0) {
                    if (child->unk_14->unk_00 != 0) {
                        if (ParticleMath_HasBits(&child->unk_04, 1)) {
                            BattleAnim_CreateParticleModel(arg0, node, 0xFF);
                        } else if (!BattleAnim_CreateParticleModel(arg0, node, mode)) {
                            Particle_Free(node);
                        }
                        if (Particle_HasFlags(node, 0x800)) {
                            node->unk_0C->unk_000.unk_01 &= ~1;
                            if (child->unk_14->unk_02 != 0) {
                                node->unk_0C->unk_000.unk_02 &= ~0x20;
                            }
                        }
                    }
                } else {
                    Particle_SetFlags(node, 0x1000);
                    if (ParticleMath_LacksBits(&child->unk_04, 0x800000)) {
                        BattleAnim_UpdateParticleAnchor(node);
                    } else {
                        ParticleEmitter_InheritTaggedPosition(node);
                    }
                }
            }
        }
    }
}
/* mkdraft:ParticleEmitter_SpawnWorldBurst end */

/* Spawns a burst of child->unk_03 2D orthographic particles centered at screen coordinates (160, 120) with flags 0x3000. */
void ParticleEmitter_SpawnOrthoBurst(unk_D_84190150 *arg0) {
    unk_Particle_10 *child;
    Particle *node;
    s32 index;

    child = arg0->unk_00;
    if (child != NULL) {
        for (index = 0; index < child->unk_03; index++) {
            node = Particle_New();
            if (node == NULL) {
                break;
            }
            ParticleEmitter_CopyDescriptorFlags(arg0, node);
            Particle_SetFlags(node, 0x3000);
            ParticleEmitter_ApplyIndexedParams(node, arg0, index, 1.0f);
            ParticleEmitter_ApplyMotionConfig(node, child, index, 1.0f);
            node->unk_44.x = 160.0f;
            node->unk_18 = node->unk_1C;
            node->unk_44.y = 120.0f;
            node->unk_20.x += node->unk_2C.x + 160.0f;
            node->unk_20.y += node->unk_2C.y + 120.0f;
            ParticleEmitter_ApplyColorConfig(node, child);
        }
    }
}

/* Spawns a single mode-2 particle record that animates the stage backdrop RGBA blend color D_80128C5C. */
s32 ParticleEmitter_SpawnBackdropBlend(unk_D_84190150 *arg0) {
    Particle *obj;

    if (arg0->unk_00 != NULL) {
        obj = Particle_New();
        if (obj == NULL) {
            return 0;
        }
        obj->unk_7C = arg0->unk_09;
        obj->unk_10 = arg0->unk_00;
    }
    return 0;
}

/* Spawns a single mode-4 particle with env-color flags and attaches the camera-ray overlay display model via BattleAnim_CreateCameraOverlayModel. */
s32 ParticleEmitter_SpawnCameraOverlay(unk_D_84190150 *arg0) {
    Particle *obj;

    if (arg0->unk_00 != NULL) {
        obj = Particle_New();
        if (obj == NULL) {
            return -1;
        }
        fragment27_main(&obj->unk_14, 8);
        fragment27_main(&obj->unk_14, 0x20);
        obj->unk_10 = arg0->unk_00;
        obj->unk_7C = arg0->unk_09;
        BattleAnim_CreateCameraOverlayModel(obj);
    }
    return 0;
}

/* Spawns a single mode-8 orthographic particle at screen center (160, 120) with flags 0x7028 to draw the full-screen color quad sBattleAnimScreenQuadAsset. */
s32 ParticleEmitter_SpawnScreenColorQuad(unk_D_84190150 *arg0) {
    Particle *obj;

    if (arg0->unk_00 != NULL) {
        obj = Particle_New();
        if (obj == NULL) {
            return -1;
        }
        fragment27_main(&obj->unk_14, 0x7028);
        obj->unk_10 = arg0->unk_00;
        obj->unk_7C = arg0->unk_09;
        obj->unk_44.x = 160.0f;
        obj->unk_44.y = 120.0f;
        obj->unk_20.x = 160.0f;
        obj->unk_20.y = 120.0f;
    }
    return 0;
}

/* Spawns a single mode-5 or mode-6 particle that animates owner model fog/alpha or 3-layer stage lighting tints. */
s32 ParticleEmitter_SpawnTintEffect(unk_D_84190150 *arg0) {
    Particle *obj;

    if (arg0->unk_00 != NULL) {
        obj = Particle_New();
        if (obj == NULL) {
            return 0;
        }
        obj->unk_7C = arg0->unk_09;
        obj->unk_10 = arg0->unk_00;
    }
    return 0;
}

// Queries an id for arg0 and dispatches it through ParticleEmitter_SpawnWorldBurst. The record
// behind arg0 selects the query: bit 0 of record+8 gates the id lookups, bit 3
// of record+4 selects the second lookup path, and bit 25 of record+4 chooses
// between the two single-lookup paths. When bit 0 is clear, the ids live in the
// 0x10-byte elements at sBattleAnimCurrentOwner+0xA8, counted by the byte at
// sBattleAnimCurrentOwner+0xA7; ids 0xFF and 0x64 are skipped.

/* Resolves the target owner bone/anchor IDs from sBattleAnimCurrentOwner according to descriptor flags and spawns a world particle burst at each valid anchor. */
s32 ParticleEmitter_EmitAtOwnerAnchors(unk_D_84190150 *arg0) {
    unk_Particle_10 *record;
    s32 id;
    s32 i;
    s16 count;

    record = arg0->unk_00;
    if (ParticleMath_LacksBits(&record->unk_08, 1)) {
        if (ParticleMath_LacksBits(&record->unk_04, 8)) {
            if (sBattleAnimSingleAnchorMode == 0) {
                id = BattleActor_GetMoveAnchorBoneId(sBattleAnimCurrentOwner);
                if ((id ^ 0) != 0xFF) {
                    ParticleEmitter_SpawnWorldBurst(arg0, id, 0);
                }
                id = BattleActor_GetAltMoveAnchorBoneId(sBattleAnimCurrentOwner);
                if ((id ^ 0) != 0xFF) {
                    ParticleEmitter_SpawnWorldBurst(arg0, id, 1);
                }
            } else if (ParticleMath_LacksBits(&record->unk_04, 0x2000000)) {
                id = BattleActor_GetMoveAnchorBoneId(sBattleAnimCurrentOwner);
                if ((id ^ 0) != 0xFF) {
                    ParticleEmitter_SpawnWorldBurst(arg0, id, 0);
                }
            } else {
                id = BattleActor_GetAltMoveAnchorBoneId(sBattleAnimCurrentOwner);
                if ((id ^ 0) != 0xFF) {
                    ParticleEmitter_SpawnWorldBurst(arg0, id, 1);
                }
            }
        } else {
            id = BattleActor_GetSpecialCueBoneId(sBattleAnimCurrentOwner, arg0->unk_0A);
            if ((id ^ 0) != 0xFF) {
                ParticleEmitter_SpawnWorldBurst(arg0, id, 0);
            }
        }
    } else {
        count = sBattleAnimCurrentOwner->displayObject.anchorCount;
        if (count == 0) {
            return; //! bug: returns without a value
        }
        i = 0;
        if (count > 0) {
            do {
                id = sBattleAnimCurrentOwner->displayObject.anchors[i].id;
                if ((id != 0xFF) && (id != 0x64)) {
                    ParticleEmitter_SpawnWorldBurst(arg0, id, 0);
                }
                i++;
            } while ((s32)i != (s32)count);
        }
    }
}
/* Ticks all 64 active particle emitters in sParticleEmitterPool, firing mode 0-8 spawners when their countdown reaches 0 and freeing completed emitters. */
void ParticleEmitter_TickAll(void) {
    s32 i;
    unk_D_84190150 *entry;

    entry = sParticleEmitterPool;
    i = 0;
loop:
    if ((entry->unk_08 & 1) != 0) {
        if (entry->unk_04 != 0) {
            entry->unk_04--;
        }
        if (entry->unk_04 == 0) {
            switch (entry->unk_09) {
            case 0:
                ParticleEmitter_EmitAtOwnerAnchors(entry);
                break;
            case 1:
                ParticleEmitter_EmitAtOwnerAnchors(entry);
                break;
            case 7:
                ParticleEmitter_SpawnOrthoBurst(entry);
                break;
            case 2:
                ParticleEmitter_SpawnBackdropBlend(entry);
                break;
            case 4:
                ParticleEmitter_SpawnCameraOverlay(entry);
                break;
            case 5:
                ParticleEmitter_SpawnTintEffect(entry);
                break;
            case 6:
                ParticleEmitter_SpawnTintEffect(entry);
                break;
            case 8:
                ParticleEmitter_SpawnScreenColorQuad(entry);
                break;
            }
            if (entry->unk_07 > 0) {
                //! bug: byte 7 is read as s8, so it never equals 255 and this branch never runs
                if (entry->unk_07 == 255) {
                    entry->unk_04 = entry->unk_05;
                } else {
                    entry->unk_06 += 1;
                    if (entry->unk_06 == entry->unk_07) {
                        ParticleEmitter_Free(entry);
                    } else {
                        entry->unk_04 = entry->unk_05;
                    }
                }
            }
        }
    }
    i++;
    entry++;
    if (i != 64)
        goto loop;
}
