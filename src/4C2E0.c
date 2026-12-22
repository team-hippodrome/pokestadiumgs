#include "global.h"
#include "4C2E0.h"
#include "4420.h"
#include "4CC20.h"
#include "36300.h"
#include "3280.h"


extern void _bcopy(u8 *, u8 *, s32);
s32 RomTable_GetArchiveAddress(s32 arg0);
s32 func_8004C4A4(void);
/* Decompresses the species model table (0xFD rows of 16 bytes) into
 * D_801270B0. Called once at boot. */
s32 SpeciesModel_LoadTable(void) {
    s32 pad_frame[2];
    s32 sp1C;
    u8 *sp18;
    s32 temp_v0;

    temp_v0 = RomTable_GetArchiveAddress(0xA);
    sp1C = temp_v0;
    sp18 = temp_v0 + 0xFD0;
    func_8004C4A4();
    main_pool_push_state(0x504D4442);
    _bcopy(Asset_LoadCompressed((u8 *) sp1C, sp18, 0, 0), &D_801270B0, 0xFD0);
    main_pool_pop_state(0x504D4442);
    return 0;
}

/* Returns the row of the 16-byte species table D_801270B0 (253 rows, 0xFD0 bytes) for species id arg0: ids 1-253
 * (the 251 Pokemon, 252 and the Egg 253) use row id - 1, the 25 Unown letter form ids 0xFE-0x116 share Unown's row
 * (200, species 201) and 0x117 uses Pikachu's row (24); -1 otherwise. Checked in pj64 by reading the table at
 * 0x801270B0: row 200 has hue range -180..180 and row 24 is Pikachu's. Called by every species-table accessor here. */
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

/* Returns the species name (text bank 0) for model id `arg0`; Unown forms and the extra Pikachu model map
 * to their species' row. NULL for invalid ids. */
void *Species_GetName(s32 arg0) {
    void *result = NULL;
    s32 value = SpeciesTable_GetIndex(arg0);
    if (value >= 0) {
        result = Text_GetString(0, value);
    }
    return result;
}

/* Writes the default model position of model id `arg0` to `arg1`, unpacked from the packed 10/12/10-bit
 * word at D_801270B0[index].unk_0C. Returns 1 when the id is valid. SpeciesModel_SetPosition packs the
 * same word; ModelPreview_RefreshSelection stores the result as the model's position (+0x24) and resets the
 * rotation separately. */
s32 SpeciesModel_GetPosition(s32 arg0, Vec3f *arg1) {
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

/* Returns the model scale of display species `arg0` from the species model table D_801270B0 (s16 percent at +0, divided by 100), or 1.0 for an invalid id.
 * PokeIcon_SetSlotSubject (//@src/44300.c) stores it in the icon slot and PokeIcon_RenderSlot applies it to all three axes of the model scale; also used by model previews, the prize and move relearner scenes and the debug viewers. */
f32 SpeciesModel_GetScale(s32 arg0) {
    f32 result = 1.0f;
    s32 value = SpeciesTable_GetIndex(arg0);
    if (value >= 0) {
        result = (f32)((unk_D_801270B0 *)&D_801270B0)[value].unk_00 / 100;
    }
    return result;
}

/* Returns byte 0x02 of species arg0's species-table row. Called by func_8F100D58 in the debug model viewer
 * (//@src/fragments/debug_model_viewer/fragment69_code.c).
 * pj64 (Dec 20 hunt on a382167, debug menu patch): hit in scene "model viewer", called from func_8F100D58+0x38. */
s32 func_8004B8E4(s32 arg0) {
    s32 result = 0;
    s32 value = SpeciesTable_GetIndex(arg0);
    if (value >= 0) {
        result = ((unk_D_801270B0 *)&D_801270B0)[value].unk_02;
    }
    return result;
}

/* Returns one end (arg1 0: low, 1: high) of species arg0's nickname hue range (species table s16 fields 0x08/0x0A).
 * Model_ComputeNicknameColorForSpecies (//@src/3FBE0.c) computes hue = low + (high - low) * sum / 255 from a byte sum
 * of the OT ID, nickname and OT name, only when the nickname differs from the species name and the species is not
 * Smeargle. Table read in pj64 at 0x801270B0: Bulbasaur -45..70, Pikachu -15..25, Smeargle -25..25, Unown -180..180. */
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

/* Returns 2 when species arg0 has a shiny hue shift (species table 0x04 != -1) and 1 when its shiny uses separate
 * textures. SceneLoader_RequestModelLoad (//@src/41B60.c) puts it in the model load request of a shiny Pokemon.
 * Also called by ResourceManager_LoadTextureFile and the mini-game shared library. */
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

/* Returns species arg0's shiny color adjustment word (species table +0x04: hue, saturation, value), which
 * SceneLoader_RequestModelLoad applies to a shiny Pokemon's model. Also called by
 * ResourceManager_LoadTextureFile, the mini-game shared library and the debug model viewer. */
Result_8004B9E0 SpeciesTable_GetShinyColorAdjustment(s32 arg0) {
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

/* Returns the default animation frame byte (0x03) of species arg0's species-table row. Called by PokeIcon_SetSlotSubject
 * (//@src/44300.c) and the debug icon creator (//@src/fragments/debug_creating_icon/fragment72_code.c, passed to ModelAnim_SetFrame). */
s32 SpeciesModel_GetFrame(s32 arg0) {
    s16 result = 0;
    s32 value = SpeciesTable_GetIndex(arg0);
    if (value >= 0) {
        result = ((unk_D_801270B0 *)&D_801270B0)[value].unk_03;
    }
    return result;
}

extern u8 D_447D00[];
/* Loads icon pose table `arg0` (0 or 1) from ROM: 12-byte rows of scale,
 * packed 10/12/10-bit position and frame per species. */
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
// s16 scale (percent), s16 rotationY (IconPose_GetRotationY), u32 packed 10/12/10-bit position (IconPose_GetPosition), u8 frame.
/* Returns the scale (percent / 100) of species arg1's row in icon pose table arg0, or 1.0 when arg0 is NULL.
 * Called by PokeIcon_SetSlotPose (//@src/44300.c) and the debug icon creator. */
f32 IconPose_GetScale(s32 arg0, s32 arg1) {
    f32 result = 1.0f;
    s32 value = SpeciesTable_GetIndex(arg1);
    if ((arg0 != 0) && (value >= 0)) {
        result = (f32)(value + (unk_func_8004BAE8 *)arg0)->unk_00 / 100;
    }
    return result;
}

/* Returns the Y rotation (s16 at 0x02) of species arg1's row in icon pose table arg0. Passed to PokeIcon_SetSlotRotationY
 * by PokeIcon_SetSlotPose (//@src/44300.c) and edited by the debug icon creator. */
s16 IconPose_GetRotationY(s32 arg0, s32 arg1) {
    s16 result = 0;
    s32 value = SpeciesTable_GetIndex(arg1);
    if ((arg0 != 0) && (value >= 0)) {
        result = (value + (unk_func_8004BAE8 *)arg0)->unk_02;
    }
    return result;
}

/* Unpacks the 10/12/10-bit word at +4 of display species `arg1`'s row in icon pose table `arg0` (PokeIcon_LoadPoseTable) into `arg2`; returns 1, or 0 with `arg2` = D_800948D0 when `arg0` is NULL or the id is invalid.
 * PokeIcon_SetSlotPose stores it with PokeIcon_SetSlotPosition, and PokeIcon_RenderSlot copies that slot field to the model's position (+0x24). */
s32 IconPose_GetPosition(s32 arg0, s32 arg1, Vec3f *arg2) {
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

/* Returns the frame byte (0x08) of species arg1's row in icon pose table arg0. Called by PokeIcon_SetSlotPose and the debug
 * icon creator. */
s32 IconPose_GetFrame(s32 arg0, s32 arg1) {
    s16 result = 0;
    s32 value = SpeciesTable_GetIndex(arg1);
    if ((arg0 != 0) && (value >= 0)) {
        result = (value + (unk_func_8004BAE8 *)arg0)->unk_08;
    }
    return result;
}

/* Packs Vec3f `arg1` into the 10/12/10-bit position word (+0xC) of display species `arg0`'s row in the species model table D_801270B0. SpeciesModel_GetPosition unpacks the same word into the model position used by PokeIcon_SetSlotSubject.
 * Used by the debug icon creator (//@src/fragments/debug_creating_icon/fragment72_code.c). */
void SpeciesModel_SetPosition(s32 arg0, s32 arg1) {
    s32 value = SpeciesTable_GetIndex(arg0);
    struct { Vec3s vec; s16 pad[3]; } storage;
    if (value >= 0) {
        Vec3s_FromVec3f(&storage.vec, (Vec3f *)(u32)arg1);
        ((unk_D_801270B0 *)&D_801270B0)[value].unk_0C =
            ((((unsigned short)(storage.vec.x ^ 0)) << 22) |
             ((storage.vec.y & 0xFFF) << 10)) | (storage.vec.z & 0x3FF);
    }
}

/* Stores arg1 * 100 as the scale (s16 at 0x00, counterpart of SpeciesModel_GetScale) of species arg0's species-table row.
 * Called by the debug icon creator (//@src/fragments/debug_creating_icon/fragment72_code.c).
 * pj64 (Dec 20 hunt on a382167): hit in Debug Creating Icon, called from func_8F4001CC+0x644. */
void SpeciesModel_SetScale(s32 arg0, f32 arg1) {
    s32 value = SpeciesTable_GetIndex(arg0);
    if (value >= 0) {
        ((unk_D_801270B0 *)&D_801270B0)[value].unk_00 = (s16)(arg1 * 100.0f);
    }
}

/* Stores arg1 as the default animation frame byte (0x03, counterpart of SpeciesModel_GetFrame) of species arg0's species-table row.
 * Called by the debug icon creator (//@src/fragments/debug_creating_icon/fragment72_code.c).
 * pj64 (Dec 20 hunt on a382167): hit in Debug Creating Icon, called from func_8F4001CC+0x77C. */
void SpeciesModel_SetFrame(s32 a, s16 b) {
    s32 i = SpeciesTable_GetIndex(a);
    if (i >= 0)
        ((unk_D_801270B0 *)&D_801270B0)[i].unk_03 = (u8)b;
}

/* Sets one end (arg1 0: low, 1: high) of species arg0's nickname hue range (species table 0x08/0x0A, the fields
 * SpeciesTable_GetNicknameHueLimit returns) to arg2. Only caller: func_8F102488 in the debug model viewer
 * (//@src/fragments/debug_model_viewer/fragment69_code.c), which edits the range live.
 * pj64 (Dec 20 hunt on a382167): hit editing nickname hue in Debug Model Viewer, called from func_8F102488+0xBC. */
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

/* Sets species arg0's shiny color adjustment word to arg1. Called by func_8F102488 in the debug model
 * viewer.
 * pj64 (Dec 20 hunt on a382167): hit editing shiny color in Debug Model Viewer, called from func_8F102488+0x11C. */
void SpeciesTable_SetShinyColorAdjustment(s32 a, s32 b) {
    s32 i = SpeciesTable_GetIndex(a);
    if (i >= 0)
        ((unk_D_801270B0 *)&D_801270B0)[i].unk_04 = b;
}

s32 RomTable_GetArchiveAddress(s32);

/* Writes the in-RAM species model table D_801270B0 (0xFD0 bytes) back to the start of ROM archive 10 with Dma_CopyChunks, whose Storage_QueueRomWrite requests are served by Storage_WriteRom as cartridge-domain PI writes (osEPiStartDma direction OS_WRITE). This only has an effect on writable development hardware.
 * Called by the debug model viewer (func_8F102F58) and the debug icon creator, which saves an edited icon pose table to archive 9 the same way (func_8F400198); SpeciesModel_LoadTable is the reader.
 * pj64 (Dec 20 hunt on a382167): hit saving species table to ROM in Debug Model Viewer, called from func_8F102F58+0x1C. */
void SpeciesModel_WriteTableToRom(void) {
    s32 temp_v0;

    temp_v0 = RomTable_GetArchiveAddress(0xA);
    Dma_CopyChunks(&D_801270B0, temp_v0, temp_v0 + 0xFD0);
}

/* Stores arg2 * 100 as the scale of species arg1's row in icon pose table arg0. Called by the debug icon creator.
 * pj64 (Dec 20 hunt on a382167): hit in Debug Creating Icon, called from func_8F4001CC+0x5DC. */
void IconPose_SetScale(s32 arg0, s32 arg1, f32 arg2) {
    s32 value = SpeciesTable_GetIndex(arg1);
    if ((arg0 != 0) && (value >= 0)) {
        (value + (unk_func_8004BAE8 *)arg0)->unk_00 = (s16)(arg2 * 100.0f);
    }
}

s32 SpeciesTable_GetIndex(s32);
/* Stores arg2 as the Y rotation (s16 at 0x02, counterpart of IconPose_GetRotationY) of species arg1's row in icon pose table arg0.
 * Called by the debug icon creator (//@src/fragments/debug_creating_icon/fragment72_code.c).
 * pj64 (Dec 20 hunt on a382167): hit in Debug Creating Icon, called from func_8F4001CC+0x55C. */
void IconPose_SetRotationY(s32 arg0, s32 arg1, s16 arg2) {
    s32 temp_v0;

    temp_v0 = SpeciesTable_GetIndex(arg1);
    if ((arg0 != 0) && (temp_v0 >= 0)) {
        (temp_v0 + (unk_func_8004BAE8 *)arg0)->unk_02 = arg2;
    }
}

/* Packs Vec3f `arg2` into the 10/12/10-bit position word (+4) of display species `arg1`'s row in icon pose table `arg0`; counterpart of IconPose_GetPosition.
 * Used by the debug icon creator (//@src/fragments/debug_creating_icon/fragment72_code.c). */
void IconPose_SetPosition(s32 arg0, s32 arg1, s32 arg2) {
    s32 value = SpeciesTable_GetIndex(arg1);
    struct { Vec3s vec; s16 pad[3]; } storage;
    if ((arg0 != 0) && (value >= 0)) {
        Vec3s_FromVec3f(&storage.vec, (Vec3f *)(u32)arg2);
        (value + (unk_func_8004BAE8 *)arg0)->unk_04 =
            ((((unsigned short)(storage.vec.x ^ 0)) << 22) |
             ((storage.vec.y & 0xFFF) << 10)) | (storage.vec.z & 0x3FF);
    }
}

/* Stores arg2 as the frame byte of species arg1's row in icon pose table arg0. Called by the debug icon creator.
 * pj64 (Dec 20 hunt on a382167): hit in Debug Creating Icon, called from func_8F4001CC+0x6E8. */
void IconPose_SetFrame(s32 arg0, s32 arg1, s16 arg2) {
    s32 temp_v0;

    temp_v0 = SpeciesTable_GetIndex(arg1);
    if ((arg0 != 0) && (temp_v0 >= 0)) {
        (temp_v0 + (unk_func_8004BAE8 *)arg0)->unk_08 = (u8) arg2;
    }
}
