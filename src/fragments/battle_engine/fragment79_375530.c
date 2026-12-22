#include "global.h"
#include "fragment79.h"
#include "3280.h"

void func_84105CA0(u8 *arg0) {}

void func_84105CA8(void) {}
void func_84105CB0(u8 *arg0) {}

void func_84105CB8(u8 *arg0) {}

void func_84105CC0(u8 *arg0) {}

void func_84105CC8(void) {}
void func_84105CC8_padding(void) {}
void func_84105CC8_padding2(void) {}
void func_84105CC8_padding3(void) {}

void func_84105CE8(void) {}
void func_84105CF0(void) {}

void func_84105CF8(u8 *arg0) {}

void func_84105D00(void) {
    D_84190150 = main_pool_alloc(64 * sizeof(unk_D_84190150), 0);
    _bzero(D_84190150, 64 * sizeof(unk_D_84190150));
    D_84190154 = 0;
}
unk_D_84190150 *func_84105D40(void) {
    s32 i;
    s32 index;
    unk_D_84190150 *ptr;
    index = D_84190154;
    ptr = &D_84190150[index];
    for (i = 0; i < 0x40; i++) {
        if ((ptr->unk_08 & 1) == 0)
            break;
        index++;
        if (index >= 0x40) {
            index = 0;
            ptr = D_84190150;
        } else
            ptr++;
    }
    if (i >= 0x40)
        ptr = NULL;
    else {
        D_84190154 = index + 1;
        if (D_84190154 >= 0x40)
            D_84190154 = 0;
    }
    return ptr;
}

unk_D_84190150 *func_84105DD0(void) {
    unk_D_84190150 *entry;

    entry = func_84105D40();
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
void func_84105E20(unk_D_84190150 *arg0) {
    arg0->unk_07 = 0;
    arg0->unk_08 = 0;
    arg0->unk_05 = 0;
    arg0->unk_04 = 0;
    arg0->unk_06 = arg0->unk_07 & 0xFF;
}

void func_84105E3C(void) {
    unk_D_84190150 *ptr = D_84190150;
    s32 i = 0;
    while (i != 0x40) {
        if (ptr->unk_08 & 1) {
            func_84105E20(ptr);
        }
        i++;
        ptr++;
    }
}

s16 func_84105E9C(s16 sign, u16 range) {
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
void func_84105F10(Vec3f *pos, Vec3f velocity, f32 scale) {
    Vec3f rotated;

    ParticleMath_RotateVec3fY(&rotated, velocity, D_84190194->displayObject.unk_01E);
    pos->x += rotated.x * scale;
    pos->y += rotated.y * scale;
    pos->z += rotated.z * scale;
}

// Writes a three-component velocity to arg0. Modes 0 and 1 store
// func_84105E9C offsets drawn from range.x, range.y and range.z. Modes 2, 3 and
// 5 scale the unit direction of the Euler angles at arg4 + 0x6A/0x6C/0x6E by
// ParticleMath_RandomRange(range.x) + range.y; modes 2 and 3 rotate about all
// three axes (D_80087E50 holds sine, D_80088E50 cosine of angle >> 4), while
// mode 5 uses the x angle only.

void func_84105FC8(f32 *arg0, s16 arg1, ParticleEulerRange range, Particle *arg4) {
    f32 temp;

    if (arg1 == 0) {
        arg0[0] = func_84105E9C(0, range.x);
        arg0[1] = func_84105E9C(0, range.y);
        arg0[2] = func_84105E9C(0, range.z);
        return;
    }
    if (arg1 == 1) {
        arg0[0] = func_84105E9C(1, range.x);
        arg0[1] = func_84105E9C(1, range.y);
        arg0[2] = func_84105E9C(1, range.z);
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

// Adds func_84105E9C offsets to rect's first three halfwords: mode 0 draws them
// with sign 0 (ParticleMath_RandomRange), mode 1 with sign 1
// (ParticleMath_RandomSigned), and mode 4 adds the offsets cached in
// D_84190158, redrawing them with sign 0 first when keep is 0.
void func_841063D8(s16 *rect, s16 mode, RectJitterRange range, s16 keep) {
    if (mode == 0) {
        rect[0] += func_84105E9C(0, range.x);
        rect[1] += func_84105E9C(0, range.y);
        rect[2] += func_84105E9C(0, range.width);
    } else if (mode == 1) {
        rect[0] += func_84105E9C(1, range.x);
        rect[1] += func_84105E9C(1, range.y);
        rect[2] += func_84105E9C(1, range.width);
    } else if (mode == 4) {
        if (keep == 0) {
            D_84190158[0] = func_84105E9C(0, range.x);
            D_84190158[1] = func_84105E9C(0, range.y);
            D_84190158[2] = func_84105E9C(0, range.width);
        }
        rect[0] += D_84190158[0];
        rect[1] += D_84190158[1];
        rect[2] += D_84190158[2];
    }
}
s16 func_84106540(unk_D_84190150 *arg0, unk_Particle_10 *arg1, u16 arg2, unsigned long arg3) {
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

void func_841065E0(f32 *arg0, unk_Particle_10_010_00C_008 *arg1, s16 *arg2, s16 arg3, f32 arg4) {
    if (arg1 != NULL) {
        if (arg1->unk_00 == 1) {
            if (arg3 == 0) {
                *arg2 = func_84105E9C(1, arg1->unk_0C);
            }
        } else {
            *arg2 = func_84105E9C(1, arg1->unk_0C);
        }
        *arg0 += (f32)(arg1->unk_06 + *arg2) * arg4;
    }
}

void func_8410668C(Particle *arg0) {
    Particle *record;
    Particle *found;
    s32 i;

    record = D_8418C950;
    found = NULL;
    i = 0;
    do {
        if ((record->inUse != 0) && (record->unk_10 != NULL) &&
            (ParticleMath_HasBits(&(0, record->unk_10)->unk_04, 0x400000) != 0)) {
            if (func_84100054(record, 2) != 0) {
                if (func_84100054(arg0, 2) != 0) {
                    found = record;
                    break;
                }
            } else if (func_84100074(arg0, 2) != 0) {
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

void func_8410679C(Particle *arg0, unk_D_84190150 *arg1, u32 arg2, f32 arg3) {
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
        scale = func_84106540(arg1, root, index, arg2);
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
        scale = func_84106540(arg1, root, index, arg2);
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
            c2 += func_84106540(arg1, root, index, arg2);
            if (func_84100074(arg0, 0x2000)) {
                vel.x = c2->x;
                vel.y = c2->y;
                vel.z = c2->z;
                func_84105F10(&arg0->unk_2C, vel, arg3);
            } else {
                arg0->unk_2C.x += (f32)c2->x;
                arg0->unk_2C.y += (f32)c2->y;
            }
        }
    }
    c3 = root->unk_0C->unk_10;
    if (root->unk_0C->unk_10 != NULL) {
        index = (root->unk_0C->unk_00 >> 12) & 0xF;
        c3 += func_84106540(arg1, root, index, arg2);
        arg0->unk_87 = *c3;
        if (ParticleMath_LacksBits(&root->unk_04, 0x200) || ParticleMath_HasBits(&root->unk_04, 0x800)) {
            fragment27_main(&arg0->unk_14, 0x10);
        }
    }
}
void func_84106AC4(Particle *arg0, unk_Particle_10 *arg1, s32 arg2, f32 arg3) {
    extern s16 D_84190160[2], D_84190164;
    Vec3f velocity;
    unk_Particle_10_010_000 *range;
    s32 tmp;

    if (arg1->unk_10 == NULL)
        return;
    if (arg1->unk_10->unk_00 != NULL) {
        func_84100020(arg0, 0x800);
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
                func_841063D8(&arg0->unk_6A.x, jitter->unk_00, jitter->unk_02, arg2);
            }
            {
                unk_Particle_10_010_004_008 *euler = arg1->unk_10->unk_04->unk_08;
                if (euler != NULL) {
                    func_84105FC8(&velocity.x, euler->unk_00, euler->unk_02, arg0);
                    func_84105F10(&arg0->unk_2C, velocity, arg3);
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
            func_841065E0(&arg0->unk_44.x, axes[0], &D_84190160[0], arg2, arg3);
            func_841065E0(&arg0->unk_44.y, axes[1], &D_84190160[1], arg2, arg3);
            func_841065E0(&arg0->unk_44.z, axes[2], &D_84190164, arg2, arg3);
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

void func_84106F34(Particle *arg0, unk_Particle_10 *arg1) {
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

void func_84107170(unk_D_84190150 *arg0, Particle *arg1) {
    unk_Particle_10 *temp_s1;

    temp_s1 = arg0->unk_00;
    arg1->unk_10 = temp_s1;
    arg1->unk_7C = arg0->unk_09;
    arg1->unk_68 = arg0->unk_0A;
    arg1->unk_08 = D_84190194;
    if (temp_s1->unk_04 & 0x10) {
        func_84100020(arg1, 1);
    }
    if (temp_s1->unk_04 & 0x400) {
        func_84100020(arg1, 0x40);
    }
    if (temp_s1->unk_04 & 8) {
        func_84100020(arg1, 0x200);
    }
    if (temp_s1->unk_04 & 0x20000000) {
        func_84100020(arg1, 0x10000);
    }
    if (temp_s1->unk_04 & 4) {
        func_84100020(arg1, 0x100);
    }
    if (temp_s1->unk_04 & 0x100) {
        func_84100020(arg1, 0x400);
    }
    if (temp_s1->unk_04 & 0x10000000) {
        func_84100020(arg1, 0x20000);
    }
    if (temp_s1->unk_04 & 0x08000000) {
        func_84100020(arg1, 0x8000);
    }
    if (temp_s1->unk_04 & 0x80000000) {
        func_84100020(arg1, 0x40000);
    }
    if (temp_s1->unk_08 & 4) {
        func_84100020(arg1, 0x80000);
        D_841901A4 = 0;
    }
}
/* mkdraft:func_841072BC begin */

void func_841072BC(unk_D_84190150 *arg0, s32 mode, s32 updateFlag) {
    unk_Particle_10 *child;
    Particle *node;
    Vec3f offset;
    Vec3f rotated;
    s32 index;
    f32 scale;

    child = arg0->unk_00;
    if (child != NULL) {
        for (index = 0; index < child->unk_03; index++) {
            node = func_84100328();
            if (node == NULL) {
                break;
            }
            func_84107170(arg0, node);
            node->unk_7E = mode;
            if (updateFlag) {
                func_84100020(node, 2);
            }
            node->unk_6A.y = D_84190194->displayObject.unk_01E.y;
            if (child->unk_04 & 0x80) {
                scale = 1.0f;
            } else if (child->unk_04 & 8) {
                scale = (f32)func_8411E358(D_84190194, arg0->unk_0A) * 0.01f;
            } else {
                scale = (f32)func_8411EE54(D_84190194) * 0.01f;
            }
            if (ParticleMath_LacksBits(&child->unk_04, 0x800020)) {
                if (ParticleMath_LacksBits(&child->unk_04, 8)) {
                    offset.x = (f32)(s8)func_8411EE5C(D_84190194);
                    offset.y = (f32)(s8)func_8411EE64(D_84190194);
                    offset.z = (f32)(s8)func_8411EE6C(D_84190194);
                } else {
                    offset.x = (f32)(s8)func_8411E46C(D_84190194, arg0->unk_0A);
                    offset.y = (f32)(s8)func_8411E580(D_84190194, arg0->unk_0A);
                    offset.z = (f32)(s8)func_8411ED40(D_84190194, arg0->unk_0A);
                }
                ParticleMath_RotateVec3fY(&rotated, offset, D_84190194->displayObject.unk_01E);
                node->unk_2C.x += rotated.x;
                node->unk_2C.y += rotated.y;
                node->unk_2C.z += rotated.z;
            }
            func_8410679C(node, arg0, index, scale);
            func_84106AC4(node, child, index, scale);
            node->unk_18 = node->unk_1C * scale;
            func_84106F34(node, child);
            if (child->unk_14 != NULL) {
                if (arg0->unk_09 == 0) {
                    if (child->unk_14->unk_00 != 0) {
                        if (ParticleMath_HasBits(&child->unk_04, 1)) {
                            func_84104D28(arg0, node, 0xFF);
                        } else if (!func_84104D28(arg0, node, mode)) {
                            func_84100350(node);
                        }
                        if (func_84100054(node, 0x800)) {
                            node->unk_0C->unk_000.unk_01 &= ~1;
                            if (child->unk_14->unk_02 != 0) {
                                node->unk_0C->unk_000.unk_02 &= ~0x20;
                            }
                        }
                    }
                } else {
                    func_84100020(node, 0x1000);
                    if (ParticleMath_LacksBits(&child->unk_04, 0x800000)) {
                        func_84104A00(node);
                    } else {
                        func_8410668C(node);
                    }
                }
            }
        }
    }
}
/* mkdraft:func_841072BC end */

void func_841076B8(unk_D_84190150 *arg0) {
    unk_Particle_10 *child;
    Particle *node;
    s32 index;

    child = arg0->unk_00;
    if (child != NULL) {
        for (index = 0; index < child->unk_03; index++) {
            node = func_84100328();
            if (node == NULL) {
                break;
            }
            func_84107170(arg0, node);
            func_84100020(node, 0x3000);
            func_8410679C(node, arg0, index, 1.0f);
            func_84106AC4(node, child, index, 1.0f);
            node->unk_44.x = 160.0f;
            node->unk_18 = node->unk_1C;
            node->unk_44.y = 120.0f;
            node->unk_20.x += node->unk_2C.x + 160.0f;
            node->unk_20.y += node->unk_2C.y + 120.0f;
            func_84106F34(node, child);
        }
    }
}

s32 func_841077E8(unk_D_84190150 *arg0) {
    Particle *obj;

    if (arg0->unk_00 != NULL) {
        obj = func_84100328();
        if (obj == NULL) {
            return 0;
        }
        obj->unk_7C = arg0->unk_09;
        obj->unk_10 = arg0->unk_00;
    }
    return 0;
}

s32 func_84107838(unk_D_84190150 *arg0) {
    Particle *obj;

    if (arg0->unk_00 != NULL) {
        obj = func_84100328();
        if (obj == NULL) {
            return -1;
        }
        fragment27_main(&obj->unk_14, 8);
        fragment27_main(&obj->unk_14, 0x20);
        obj->unk_10 = arg0->unk_00;
        obj->unk_7C = arg0->unk_09;
        func_84104F54(obj);
    }
    return 0;
}

s32 func_841078B8(unk_D_84190150 *arg0) {
    Particle *obj;

    if (arg0->unk_00 != NULL) {
        obj = func_84100328();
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

s32 func_84107948(unk_D_84190150 *arg0) {
    Particle *obj;

    if (arg0->unk_00 != NULL) {
        obj = func_84100328();
        if (obj == NULL) {
            return 0;
        }
        obj->unk_7C = arg0->unk_09;
        obj->unk_10 = arg0->unk_00;
    }
    return 0;
}

// Queries an id for arg0 and dispatches it through func_841072BC. The record
// behind arg0 selects the query: bit 0 of record+8 gates the id lookups, bit 3
// of record+4 selects the second lookup path, and bit 25 of record+4 chooses
// between the two single-lookup paths. When bit 0 is clear, the ids live in the
// 0x10-byte elements at D_84190194+0xA8, counted by the byte at
// D_84190194+0xA7; ids 0xFF and 0x64 are skipped.

s32 func_84107998(unk_D_84190150 *arg0) {
    unk_Particle_10 *record;
    s32 id;
    s32 i;
    s16 count;

    record = arg0->unk_00;
    if (ParticleMath_LacksBits(&record->unk_08, 1)) {
        if (ParticleMath_LacksBits(&record->unk_04, 8)) {
            if (D_84190178 == 0) {
                id = func_8411E21C(D_84190194);
                if ((id ^ 0) != 0xFF) {
                    func_841072BC(arg0, id, 0);
                }
                id = func_8411E224(D_84190194);
                if ((id ^ 0) != 0xFF) {
                    func_841072BC(arg0, id, 1);
                }
            } else if (ParticleMath_LacksBits(&record->unk_04, 0x2000000)) {
                id = func_8411E21C(D_84190194);
                if ((id ^ 0) != 0xFF) {
                    func_841072BC(arg0, id, 0);
                }
            } else {
                id = func_8411E224(D_84190194);
                if ((id ^ 0) != 0xFF) {
                    func_841072BC(arg0, id, 1);
                }
            }
        } else {
            id = func_8411E244(D_84190194, arg0->unk_0A);
            if ((id ^ 0) != 0xFF) {
                func_841072BC(arg0, id, 0);
            }
        }
    } else {
        count = D_84190194->displayObject.anchorCount;
        if (count == 0) {
            return; //! bug: returns without a value
        }
        i = 0;
        if (count > 0) {
            do {
                id = D_84190194->displayObject.anchors[i].id;
                if ((id != 0xFF) && (id != 0x64)) {
                    func_841072BC(arg0, id, 0);
                }
                i++;
            } while ((s32)i != (s32)count);
        }
    }
}
void func_84107B68(void) {
    s32 i;
    unk_D_84190150 *entry;

    entry = D_84190150;
    i = 0;
loop:
    if ((entry->unk_08 & 1) != 0) {
        if (entry->unk_04 != 0) {
            entry->unk_04--;
        }
        if (entry->unk_04 == 0) {
            switch (entry->unk_09) {
            case 0:
                func_84107998(entry);
                break;
            case 1:
                func_84107998(entry);
                break;
            case 7:
                func_841076B8(entry);
                break;
            case 2:
                func_841077E8(entry);
                break;
            case 4:
                func_84107838(entry);
                break;
            case 5:
                func_84107948(entry);
                break;
            case 6:
                func_84107948(entry);
                break;
            case 8:
                func_841078B8(entry);
                break;
            }
            if (entry->unk_07 > 0) {
                //! bug: byte 7 is read as s8, so it never equals 255 and this branch never runs
                if (entry->unk_07 == 255) {
                    entry->unk_04 = entry->unk_05;
                } else {
                    entry->unk_06 += 1;
                    if (entry->unk_06 == entry->unk_07) {
                        func_84105E20(entry);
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
