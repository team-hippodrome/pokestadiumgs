#include "global.h"
#include "fragment79.h"

/* Searches a u16 array of byte-length arg2 for value arg0, returning 1 if found and 0 otherwise. */
s32 BattleScene_U16ArrayContains(u16 arg0, u16 *arg1, s32 arg2) {
    arg2 >>= 1;
    while (arg2--) {
        if (arg0 == *arg1) {
            return 1;
        }
        arg1++;
    }
    return 0;
}

/* Computes an actor's fallback anchor position from its world XZ and base height unk_634.y, adding +200.0 when flying or forcing 0.0 when underground. */
void BattleActor_GetDefaultAnchorPosition(ActivePokemon *arg0, Vec3f *arg1) {
    s32 index;
    arg1->x = arg0->displayObject.unk_024.x;
    arg1->z = arg0->displayObject.unk_024.z;
    index = BattleActor_GetSideIndex(arg0);
    if ((sActiveSnapshotPtr->sides[index].flags & BATTLE_SNAPSHOT_SIDE_FLAG_FLYING) != 0) {
        arg1->y = arg0->unk_634.y + 200.0f;
    } else {
        index = BattleActor_GetSideIndex(arg0);
        if ((sActiveSnapshotPtr->sides[index].flags & BATTLE_SNAPSHOT_SIDE_FLAG_UNDERGROUND) != 0) {
            arg1->y = 0.0f;
        } else {
            arg1->y = arg0->unk_634.y;
        }
    }
}

// Old-style (K&R) definition: in the retail build BattleActor_GetCameraBoneAnchor calls
// BattleActor_GetSpeciesBoneAnchor() with no arguments (the retail object does not set a0/a1
// there; //!bug), so the declaration below and this definition cannot be
// prototypes with parameters.

/* Resolves a Pokémon's primary tracking bone world position using species-specific bone ID overrides, falling back from bone 100 to bone 9 (or sMainCamController->unk_50 for Onix 0x5F). */
void BattleActor_GetSpeciesBoneAnchor(arg0, arg1)
ActivePokemon *arg0;
Vec3f *arg1;
{
    s32 sp24;

    sp24 = sBone9TrackingSpecies;
    if ((arg0->displayObject.modelId) == 0x5F) {
        Vec3f_SetComponentsDuplicate(arg1, sMainCamController->unk_50.x, sMainCamController->unk_50.y, sMainCamController->unk_50.z);
        return;
    }
    if ((arg0->displayObject.modelId) == 0x33) {
        GeoRender_FindAnchorPosition(&arg0->displayObject, 9, arg1);
        return;
    }
    if ((arg0->displayObject.modelId) == 0x49) {
        GeoRender_FindAnchorPosition(&arg0->displayObject, 7, arg1);
        return;
    }
    if ((arg0->displayObject.modelId) == 0x57) {
        GeoRender_FindAnchorPosition(&arg0->displayObject, 7, arg1);
        return;
    }
    if ((arg0->displayObject.modelId) == 0x91) {
        GeoRender_FindAnchorPosition(&arg0->displayObject, 7, arg1);
        return;
    }
    if ((arg0->displayObject.modelId) == 0xB8) {
        GeoRender_FindAnchorPosition(&arg0->displayObject, 9, arg1);
        return;
    }
    if ((arg0->displayObject.modelId) == 0xD9) {
        GeoRender_FindAnchorPosition(&arg0->displayObject, 9, arg1);
        return;
    }
    if ((arg0->displayObject.modelId) == 0xDA) {
        GeoRender_FindAnchorPosition(&arg0->displayObject, 2, arg1);
        return;
    }
    if ((arg0->displayObject.modelId) == 0xE8) {
        GeoRender_FindAnchorPosition(&arg0->displayObject, 8, arg1);
        return;
    }
    if ((arg0->displayObject.modelId) == 0xE9) {
        GeoRender_FindAnchorPosition(&arg0->displayObject, 4, arg1);
        return;
    }
    if ((arg0->displayObject.modelId) == 0xE2) {
        GeoRender_FindAnchorPosition(&arg0->displayObject, 1, arg1);
        return;
    }
    if ((arg0->displayObject.modelId) == 0xF5) {
        GeoRender_FindAnchorPosition(&arg0->displayObject, 9, arg1);
        return;
    }
    if ((arg0->displayObject.modelId) == 0xB2) {
        GeoRender_FindAnchorPosition(&arg0->displayObject, 0xA, arg1);
        return;
    }
    if ((arg0->displayObject.modelId) == 0xE9) {
        GeoRender_FindAnchorPosition(&arg0->displayObject, 4, arg1);
        return;
    }
    if ((arg0->displayObject.modelId) == 0xF7) {
        GeoRender_FindAnchorPosition(&arg0->displayObject, 3, arg1);
        return;
    }
    if ((arg0->displayObject.modelId) == 0xF9) {
        GeoRender_FindAnchorPosition(&arg0->displayObject, 9, arg1);
        return;
    }
    if ((arg0->displayObject.modelId) == 0xFA) {
        GeoRender_FindAnchorPosition(&arg0->displayObject, 9, arg1);
        return;
    }
    if ((arg0->displayObject.modelId) == 0xD0) {
        GeoRender_FindAnchorPosition(&arg0->displayObject, 3, arg1);
        return;
    }
    if (BattleScene_U16ArrayContains((arg0->displayObject.modelId), &sp24, 4) != 0) {
        GeoRender_FindAnchorPosition(&arg0->displayObject, 9, arg1);
        return;
    }
    if (GeoRender_FindAnchorPosition(&arg0->displayObject, 0x64, arg1) == 0) {
        GeoRender_FindAnchorPosition(&arg0->displayObject, 9, arg1);
        return;
    }
    GeoRender_FindAnchorPosition(&arg0->displayObject, 0x64, arg1);
}

/* Wrapper around BattleActor_GetSpeciesBoneAnchor that resolves an actor's camera tracking bone world position. */
void BattleActor_GetCameraBoneAnchor(ActivePokemon *arg0, Vec3f *arg1) {
    BattleActor_GetSpeciesBoneAnchor(arg0, arg1);
}

/* Resolves an actor's tracking bone world position and applies the camera controller's vertical offset (unk_7C) and forward-facing offset (unk_78). */
void BattleActor_GetOffsetBoneAnchor(ActivePokemon *arg0, Vec3f *arg1, BattleCameraController *arg2) {
    BattleActor_GetSpeciesBoneAnchor(arg0, arg1);
    arg1->y += arg2->unk_7C;
    arg1->x += arg2->unk_78 * D_80087E50[(u16) arg0->displayObject.unk_01E.y >> 4];
    arg1->z += arg2->unk_78 * D_80088E50[(u16) arg0->displayObject.unk_01E.y >> 4];
}

/* Returns the default arena facing rotationY for an actor: 0x4000 for side 0 (sSide0BattleActor) and -0x4000 for side 1 (sSide1BattleActor). */
s32 BattleActor_GetDefaultFacingAngle(ActivePokemon *arg0) {
    if (arg0 == sSide0BattleActor) return 0x4000;
    return -0x4000;
}

/* Returns the opposing side's ActivePokemon pointer (sSide1BattleActor for side 0, sSide0BattleActor for side 1). */
ActivePokemon *BattleActor_GetOpponent(ActivePokemon *arg0) {
    if (arg0 == sSide0BattleActor) return sSide1BattleActor;
    return sSide0BattleActor;
}

/* Returns the ActivePokemon pointer for a signed side index (0 -> sSide0BattleActor, nonzero -> sSide1BattleActor). */
ActivePokemon *BattleActor_GetBySideIndex(s8 arg0) {
    if (arg0 == 0) return sSide0BattleActor;
    return sSide1BattleActor;
}

/* Returns the actor's model height metric stored at ActivePokemon.unk_648. */
f32 BattleActor_GetModelHeight(ActivePokemon *arg0) {
    return arg0->unk_648;
}

/* Returns the actor's height relative to its resting ground height (unk_648 - unk_650). */
f32 BattleActor_GetHeightAboveBase(ActivePokemon *arg0) {
    return arg0->unk_648 - arg0->unk_650;
}

/* Returns the actor's base camera framing distance stored at ActivePokemon.unk_64C. */
f32 BattleActor_GetCameraBaseDistance(ActivePokemon *arg0) {
    return arg0->unk_64C;
}

/* Returns the horizontal arena sign for an actor: +1 for side 0 (sSide0BattleActor) and -1 for side 1 (sSide1BattleActor). */
s32 BattleActor_GetSideSign(ActivePokemon *arg0) {
    if (arg0 == sSide0BattleActor) return 1;
    return -1;
}

/* Returns the 0-based battle side index for an actor (0 for sSide0BattleActor, 1 for sSide1BattleActor). */
s32 BattleActor_GetSideIndex(ActivePokemon *arg0) {
    if (arg0 == sSide0BattleActor) return 0;
    return 1;
}

/* Returns the active move's primary effect anchor bone ID stored at ActivePokemon.unk_61C. */
s32 BattleActor_GetMoveAnchorBoneId(ActivePokemon *arg0) {
    return arg0->unk_61C;
}

/* Returns the active move's alternate effect anchor bone ID stored at ActivePokemon.unk_61D. */
s32 BattleActor_GetAltMoveAnchorBoneId(ActivePokemon *arg0) {
    return arg0->unk_61D;
}

/* Returns the actor's default hit-reaction anchor bone ID from cue entry unk_2D4[254].unk_02. */
s32 BattleActor_GetHitAnchorBoneId(ActivePokemon *arg0) {
    return (arg0->animationRecords)[254].unk_02;
}

/* Returns the actor's alternate hit-reaction anchor bone ID from cue entry unk_2D4[254].unk_03. */
s32 BattleActor_GetAltHitAnchorBoneId(ActivePokemon *arg0) {
    return arg0->animationRecords[254].unk_03;
}

/* Maps a battle effect/status cue ID (252..299) to the actor's anchor bone ID from unk_67C[0..15].unk_04 or unk_2D4[253..254]. */
u8 BattleActor_GetSpecialCueBoneId(ActivePokemon *arg0, s32 arg1) {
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
        return arg0->animationRecords[254].unk_02;
    case 281:
        return arg0->animationRecords[253].unk_03;
    case 282:
    case 283:
    case 294:
        return arg0->animationRecords[253].unk_02;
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

/* Maps a battle effect/status cue ID (252..299) to the actor's effect scale percentage byte from unk_67C[0..15].unk_03 or unk_2D4. */
u8 BattleActor_GetSpecialCueScale(ActivePokemon *arg0, s32 arg1) {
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
        return arg0->animationRecords[82].unk_13;
    case 281:
        return arg0->animationRecords[253].unk_13;
    case 282:
    case 283:
    case 294:
        return arg0->animationRecords[253].unk_0F;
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

/* Maps a battle effect/status cue ID (252..299) to the actor's local X anchor offset byte from unk_67C[0..15].unk_00 or unk_2D4. */
u8 BattleActor_GetSpecialCueOffsetX(ActivePokemon *arg0, s32 arg1) {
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
        return arg0->animationRecords[82].unk_10;
    case 281:
        return arg0->animationRecords[253].unk_10;
    case 282:
    case 283:
    case 294:
        return arg0->animationRecords[253].unk_0B[1];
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

// 0x10-byte records at sActiveSnapshotPtr (see unk_D_84193DD0 in fragment79.h).

/* Maps a battle effect/status cue ID (252..299) to the actor's local Y anchor offset byte from unk_67C[0..15].unk_01 or unk_2D4, adding Fly height bonuses for Hoothoot (163), Doduo (84), and Dodrio (85). */
u8 BattleActor_GetSpecialCueOffsetY(ActivePokemon *arg0, s32 arg1) {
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
        if (sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].flags & BATTLE_SNAPSHOT_SIDE_FLAG_FLYING) {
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
        return arg0->animationRecords[82].unk_11;
    case 281:
        return arg0->animationRecords[253].unk_11;
    case 282:
    case 283:
    case 294:
        return arg0->animationRecords[253].unk_0B[2];
    case 256:
        return arg0->unk_67C[3].unk_01;
    case 257:
    case 258:
    case 259:
        return arg0->unk_67C[4].unk_01;
    case 260:
        if (sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].flags & BATTLE_SNAPSHOT_SIDE_FLAG_FLYING) {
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
        if (sActiveSnapshotPtr->sides[BattleActor_GetSideIndex(arg0)].flags & BATTLE_SNAPSHOT_SIDE_FLAG_FLYING) {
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

/* Maps a battle effect/status cue ID (252..299) to the actor's local Z anchor offset byte from unk_67C[0..15].unk_02 or unk_2D4. */
u8 BattleActor_GetSpecialCueOffsetZ(ActivePokemon *arg0, s32 arg1) {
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
        return arg0->animationRecords[82].unk_12;
    case 281:
        return arg0->animationRecords[253].unk_12;
    case 282:
    case 283:
    case 294:
        return arg0->animationRecords[253].unk_0B[3];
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

/* Returns the actor's default effect scale percentage stored at ActivePokemon.unk_661. */
u32 BattleActor_GetEffectScale(ActivePokemon *arg0) {
    return arg0->unk_661;
}

/* Returns the actor's default local effect offset X byte from ActivePokemon.unk_628. */
s32 BattleActor_GetEffectOffsetX(ActivePokemon *arg0) {
    return (u8)arg0->unk_628;
}

/* Returns the actor's default local effect offset Y byte from ActivePokemon.unk_62A. */
s32 BattleActor_GetEffectOffsetY(ActivePokemon *arg0) {
    return (u8)arg0->unk_62A;
}

/* Returns the actor's default local effect offset Z byte from ActivePokemon.unk_62C. */
s32 BattleActor_GetEffectOffsetZ(ActivePokemon *arg0) {
    return (u8)arg0->unk_62C;
}

/* Hides an actor's display object (clears flag bit 0) and pauses active sleep (type 2) or freeze (type 1) status VFX attached to that actor. */
void BattleActor_HideAndPauseStatusVfx(ActivePokemon *arg0) {
    s32 index;
    arg0->displayObject.unk_000.unk_01 &= 0xFFFE;
    index = BattleActor_GetSideIndex(arg0);
    if ((sActiveSnapshotPtr->sides[index].status & 7) != 0) {
        BattleAnim_HideOwnerStatusEffect(arg0, 2);
    }
    index = BattleActor_GetSideIndex(arg0);
    if (sActiveSnapshotPtr->sides[index].status == 0x20) {
        BattleAnim_HideOwnerStatusEffect(arg0, 1);
    }
}

/* Makes an actor's 3D display object visible by setting flag bit 0 on displayObject.unk_000.unk_01. */
void BattleActor_ShowModel(ActivePokemon *arg0) {
    arg0->displayObject.unk_000.unk_01 |= 1;
}

/* Resets an actor display object's animType field to 0 (normal single-camera rendering). */
void BattleActor_ClearAnimType(ActivePokemon *arg0) {
    arg0->displayObject.animType = 0;
}

/* Sets an actor display object's animType field to 3 for secondary split-screen camera rendering. */
void BattleActor_SetSplitAnimType(ActivePokemon *arg0) {
    arg0->displayObject.animType = 3;
}

/* Shows the given actor's model and hides the opposing side's model along with its sleep/freeze status VFX. */
void BattleActor_ShowSelfHideOpponent(ActivePokemon *arg0) {
    BattleActor_ShowModel(arg0);
    BattleActor_HideAndPauseStatusVfx(BattleActor_GetOpponent(arg0));
}

/* Returns the actor's current display species/model ID (u16 displayObject.modelId). */
s32 BattleActor_GetSpecies(ActivePokemon *arg0) {
    return (u16) arg0->displayObject.modelId;
}

/* Returns the off-screen 32x32 thumbnail GfxImage buffer for an actor (sSide0ThumbnailImage for side 0, sSide1ThumbnailImage for side 1). */
GfxImage *BattleActor_GetThumbnailImage(ActivePokemon *arg0) {
    if (arg0 == sSide0BattleActor) return sSide0ThumbnailImage;
    return sSide1ThumbnailImage;
}

/* Computes the vertical clearance beneath an actor's tracking bone (boneY - 0.5 * baseDistance), clamped to at least 0.0. */
f32 BattleActor_GetGroundClearanceY(ActivePokemon *arg0) {
    Vec3f values;
    f32 var_fa0;
    BattleActor_GetCameraBoneAnchor(arg0, &values);
    values.x = BattleActor_GetCameraBaseDistance(arg0) * 0.5f;
    var_fa0 = values.y - values.x;
    if (values.y < values.x) {
        var_fa0 = 0.0f;
    }
    return var_fa0;
}

/* Resets an actor's facing rotationY (0x4000 or -0x4000), resting height Y (unk_650), Z=0, and species-adjusted X stage position. */
void BattleActor_ResetStagePosition(ActivePokemon *arg0) {
    if (arg0 == sSide0BattleActor) {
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

/* mkdraft:BattleActor_GetDefaultStagePosition begin */

// Writes an x offset to arg1[0] (negated when arg0 is sSide0BattleActor) chosen by the
// s16 at arg0+0x1A. Read as National Dex numbers, the special-cased values are
// 208 Steelix, 95 Onix, 130 Gyarados, 249 Lugia, 250 Ho-Oh and 3 Venusaur
// (inferred from the numbering; the field has no confirmed name).
void BattleActor_GetDefaultStagePosition(ActivePokemon *arg0, f32 *arg1)
{
    s16 val;

    if (arg0 == sSide0BattleActor) {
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
/* mkdraft:BattleActor_GetDefaultStagePosition end */
