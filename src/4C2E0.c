#include "global.h"
#include "4C2E0.h"
#include "4420.h"
#include "4CC20.h"
#include "36300.h"
#include "3280.h"


extern void _bcopy(u8 *, u8 *, s32);
s32 func_800356CC(s32 arg0);
s32 func_8004C4A4(void);
/* Decompresses the species model table (0xFD rows of 16 bytes) into
 * D_801270B0. Called once at boot. */
s32 SpeciesModel_LoadTable(void) {
    s32 pad_frame[2];
    s32 sp1C;
    u8 *sp18;
    s32 temp_v0;

    temp_v0 = func_800356CC(0xA);
    sp1C = temp_v0;
    sp18 = temp_v0 + 0xFD0;
    func_8004C4A4();
    main_pool_push_state(0x504D4442);
    _bcopy(Asset_LoadCompressed((u8 *) sp1C, sp18, 0, 0), &D_801270B0, 0xFD0);
    main_pool_pop_state(0x504D4442);
    return 0;
}

s32 SpeciesTable_GetIndex(s32 a) {
    s32 r = -1;
    if (a > 0 && a <= 0xfd)
        r = a - 1;
    else if (a >= 0xfe && a <= 0x116)
        r = 0xc8;
    else if (a == 0x117)
        r = 0x18;
    return r;
}

/* Returns the species name (text bank 0) for model id `arg0`; Unown forms and
 * the extra Pikachu model map to their species' row. NULL for invalid ids. */
void *SpeciesModel_GetName(s32 arg0) {
    void *result = NULL;
    s32 value = SpeciesTable_GetIndex(arg0);
    if (value >= 0) {
        result = Text_GetString(0, value);
    }
    return result;
}

/* Writes the default model rotation of model id `arg0`, unpacked from the
 * table's 10-bit angles, to `arg1`. Returns 1 when the id is valid. */
s32 SpeciesModel_GetRotation(s32 arg0, Vec3f *arg1) {
    s32 result = 0;
    s32 value;
    u32 packed;
    Vec3s vec;
    value = SpeciesTable_GetIndex(arg0);
    *arg1 = D_800948D0;
    if (value >= 0) {
        packed = ((unk_D_801270B0 *)&D_801270B0)[value].unk_0C;
        vec.x = (s16)(packed >> 16) >> 6;
        vec.y = (s16)(packed >> 6) >> 4;
        vec.z = (s16)(packed << 6) >> 6;
        Vec3f_FromVec3s(arg1, &vec);
        result = 1;
    }
    return result;
}

f32 func_8004B888(s32 arg0) {
    f32 result = 1.0f;
    s32 value = SpeciesTable_GetIndex(arg0);
    if (value >= 0) {
        result = (f32)((unk_D_801270B0 *)&D_801270B0)[value].unk_00 / 100;
    }
    return result;
}

s32 func_8004B8E4(s32 arg0) {
    s32 result = 0;
    s32 value = SpeciesTable_GetIndex(arg0);
    if (value >= 0) {
        result = ((unk_D_801270B0 *)&D_801270B0)[value].unk_02;
    }
    return result;
}

s16 SpeciesTable_GetNicknameHueLimit(s32 arg0, s32 arg1) {
    s16 result = 0;
    s32 value = SpeciesTable_GetIndex(arg0);
    if (value >= 0) {
        switch (arg1) {
        case 0:
            result = ((unk_D_801270B0 *)&D_801270B0)[value].unk_08;
            break;
        case 1:
            result = ((unk_D_801270B0 *)&D_801270B0)[value].unk_0A;
            break;
        }
        }
    return result;
}

s32 SpeciesTable_GetShinyModelVariant(s32 arg0) {
    s32 result = 0;
    s32 value = SpeciesTable_GetIndex(arg0);
    if (value >= 0) {
        result = ((unk_D_801270B0 *)&D_801270B0)[value].unk_04;
        if (result != -1) {
            result = 2;
        } else {
            result = 1;
        }
    }
    return result;
}

Result_8004B9E0 SpeciesTable_GetShinyHueShift(s32 arg0) {
    struct {
        s32 unused;
        Result_8004B9E0 result;
    } local;
    s32 index = SpeciesTable_GetIndex(arg0);

    local.result.value = 0;
    if (index >= 0) {
        local.result.value = ((unk_D_801270B0 *)&D_801270B0)[index].unk_04;
    }
    return local.result;
}

s32 func_8004BA34(s32 arg0) {
    s16 result = 0;
    s32 value = SpeciesTable_GetIndex(arg0);
    if (value >= 0) {
        result = ((unk_D_801270B0 *)&D_801270B0)[value].unk_03;
    }
    return result;
}

extern u8 D_447D00[];
/* Loads icon pose table `arg0` (0 or 1) from ROM: 12-byte rows of scale,
 * packed rotation and frame per species. */
u8 *PokeIcon_LoadPoseTable(s32 arg0) {
    u8 *result;

    result = 0;
    switch (arg0) {
    case 0:
        result = Asset_LoadToSegment(0, D_447D00, D_4488E0, 0);
        break;
    case 1:
        result = Asset_LoadToSegment(0, D_4488E0, D_4494C0, 0);
        break;
    }
    return result;
}

// The icon pose table (PokeIcon_LoadPoseTable) is ROM data: 12-byte big-endian rows of
// s16 scale (percent), s16 unk_02, u32 packed 10-bit rotation, u8 frame.
f32 func_8004BAE8(s32 arg0, s32 arg1) {
    f32 result = 1.0f;
    s32 value = SpeciesTable_GetIndex(arg1);
    if ((arg0 != 0) && (value >= 0)) {
        result = (f32)(value + (unk_func_8004BAE8 *)arg0)->unk_00 / 100;
    }
    return result;
}

s16 func_8004BB58(s32 arg0, s32 arg1) {
    s16 result = 0;
    s32 value = SpeciesTable_GetIndex(arg1);
    if ((arg0 != 0) && (value >= 0)) {
        result = (value + (unk_func_8004BAE8 *)arg0)->unk_02;
    }
    return result;
}

s32 func_8004BBA8(s32 arg0, s32 arg1, Vec3f *arg2) {
    s32 result = 0;
    s32 value;
    u32 packed;
    Vec3s vec;

    value = SpeciesTable_GetIndex(arg1);
    *arg2 = D_800948D0;
    if ((arg0 != 0) && (value >= 0)) {
        vec.x = (s16)((value + (unk_func_8004BAE8 *)arg0)->unk_04 >> 16) >> 6;
        vec.y = (s16)((value + (unk_func_8004BAE8 *)arg0)->unk_04 >> 6) >> 4;
        vec.z = (s16)((value + (unk_func_8004BAE8 *)arg0)->unk_04 << 6) >> 6;
        Vec3f_FromVec3s(arg2, &vec);
        result = 1;
    }
    return result;
}

s32 func_8004BC6C(s32 arg0, s32 arg1) {
    s16 result = 0;
    s32 value = SpeciesTable_GetIndex(arg1);
    if ((arg0 != 0) && (value >= 0)) {
        result = (value + (unk_func_8004BAE8 *)arg0)->unk_08;
    }
    return result;
}

void func_8004BCBC(s32 arg0, s32 arg1) {
    s32 value = SpeciesTable_GetIndex(arg0);
    struct { Vec3s vec; s16 pad[3]; } storage;
    if (value >= 0) {
        Vec3s_FromVec3f(&storage.vec, (Vec3f *)(u32)arg1);
        ((unk_D_801270B0 *)&D_801270B0)[value].unk_0C =
            ((((unsigned short)(storage.vec.x ^ 0)) << 22) |
             ((storage.vec.y & 0xFFF) << 10)) | (storage.vec.z & 0x3FF);
    }
}

void func_8004BD28(s32 arg0, f32 arg1) {
    s32 value = SpeciesTable_GetIndex(arg0);
    if (value >= 0) {
        ((unk_D_801270B0 *)&D_801270B0)[value].unk_00 = (s16)(arg1 * 100.0f);
    }
}

void func_8004BD78(s32 a, s16 b) {
    s32 i = SpeciesTable_GetIndex(a);
    if (i >= 0)
        ((unk_D_801270B0 *)&D_801270B0)[i].unk_03 = (u8)b;
}

void SpeciesTable_SetNicknameHueLimit(s32 arg0, s32 arg1, s16 arg2) {
    s32 value = SpeciesTable_GetIndex(arg0);
    if (value >= 0) {
        switch (arg1) {
        case 0:
            ((unk_D_801270B0 *)&D_801270B0)[value].unk_08 = arg2;
            break;
        case 1:
            ((unk_D_801270B0 *)&D_801270B0)[value].unk_0A = arg2;
            break;
        }
    }
}

void SpeciesTable_SetShinyHueShift(s32 a, s32 b) {
    s32 i = SpeciesTable_GetIndex(a);
    if (i >= 0)
        ((unk_D_801270B0 *)&D_801270B0)[i].unk_04 = b;
}

s32 func_800356CC(s32);

void func_8004BE50(void) {
    s32 temp_v0;

    temp_v0 = func_800356CC(0xA);
    Dma_CopyChunks(&D_801270B0, temp_v0, temp_v0 + 0xFD0);
}

void func_8004BE84(s32 arg0, s32 arg1, f32 arg2) {
    s32 value = SpeciesTable_GetIndex(arg1);
    if ((arg0 != 0) && (value >= 0)) {
        (value + (unk_func_8004BAE8 *)arg0)->unk_00 = (s16)(arg2 * 100.0f);
    }
}

s32 SpeciesTable_GetIndex(s32);
void func_8004BEEC(s32 arg0, s32 arg1, s16 arg2) {
    s32 temp_v0;

    temp_v0 = SpeciesTable_GetIndex(arg1);
    if ((arg0 != 0) && (temp_v0 >= 0)) {
        (temp_v0 + (unk_func_8004BAE8 *)arg0)->unk_02 = arg2;
    }
}

void func_8004BF3C(s32 arg0, s32 arg1, s32 arg2) {
    s32 value = SpeciesTable_GetIndex(arg1);
    struct { Vec3s vec; s16 pad[3]; } storage;
    if ((arg0 != 0) && (value >= 0)) {
        Vec3s_FromVec3f(&storage.vec, (Vec3f *)(u32)arg2);
        (value + (unk_func_8004BAE8 *)arg0)->unk_04 =
            ((((unsigned short)(storage.vec.x ^ 0)) << 22) |
             ((storage.vec.y & 0xFFF) << 10)) | (storage.vec.z & 0x3FF);
    }
}

void func_8004BFC4(s32 arg0, s32 arg1, s16 arg2) {
    s32 temp_v0;

    temp_v0 = SpeciesTable_GetIndex(arg1);
    if ((arg0 != 0) && (temp_v0 >= 0)) {
        (temp_v0 + (unk_func_8004BAE8 *)arg0)->unk_08 = (u8) arg2;
    }
}
