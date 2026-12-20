#include "global.h"
#include "654A0.h"
extern void _bzero(s32 *, s32);


extern u8 D_8009DE50[]; u8 func_800648A0(u8 index) { return D_8009DE50[index]; }

/*
 * Switch lookup on arg0 returning 12 for arg0 0, 1, 52 and 255; 4 for 81, 87, 91, 92, 94 and 95; and 8 for any other value.
 * Called by RoomDecor_AssignSpriteTileOffsets (same file).
 */
s32 func_800648B8(u8 arg0) {
    s32 result;
    switch (arg0) {
    default:
        return 8;
    case 0:
    case 1:
    case 52:
    case 255:
        result = 12;
        break;
    case 81:
    case 87:
    case 91:
    case 92:
    case 94:
    case 95:
        return 4;
    }
    return result;
}

/*
 * Returns 4 for arg0 81, 87, 91, 92, 94 and 95, and 12 otherwise.
 * Called by RoomDecor_AssignSpriteTileOffsets (same file).
 * pj64 (Dec 20 hunt on a382167): hit in scene "my room bedroom save", called from RoomDecor_AssignSpriteTileOffsets+0x3C. */
s32 func_80064940(u8 arg0) {
    switch (arg0) {
        case 81:
        case 87:
        case 91:
        case 92:
        case 94:
        case 95:
            return 4;
    }
    return 12;
}

/*
 * Switch lookup on arg0 returning a class value: 0 for arg0 0; 2 for 51, 71 and 80; 3 for 81, 87, 91, 92, 94 and 95; 1 for any other value.
 * Called by RoomDecor_AddSprite (same file), which stores the result in the table at D_80128B5A.
 * pj64 (Dec 20 hunt on a382167): hit in scene "my room bedroom save", called from RoomDecor_AddSprite+0x34. */
s32 func_80064980(u8 arg0) {
    s32 result;

    switch (arg0) {
        case 0:
            result = 0;
            break;
        default:
            result = 1;
            break;
        case 51:
        case 71:
        case 80:
            result = 2;
            break;
        case 81:
        case 87:
        case 91:
        case 92:
        case 94:
        case 95:
            result = 3;
            break;
    }
    return result;
}

/* Empties the room sprite list D_80128B58 (32 entries of {sprite id, graphics id, class, VRAM tile
 * offset}). */
void RoomDecor_ClearSpriteList(void) {
    D_80128B50 = 0;
    _bzero(&D_80128B58, 0x80);
}

/* Appends sprite `arg0` with graphics id `arg1` to the room sprite list, with its class from
 * func_80064980 (0-3). My Room adds the player (1, 1) and the four variable sprites 240-243. */
void RoomDecor_AddSprite(u8 arg0, u8 arg1) {
    (&D_80128B58)[(u8)D_80128B50 * 4] = arg0;
    (&D_80128B58)[(u8)D_80128B50 * 4 + 1] = arg1;
    (&D_80128B5A)[(u8)D_80128B50 * 4] = func_80064980(arg1);
    D_80128B50 = (u8)D_80128B50 + 1;
}

/* Returns the VRAM tile offset (byte 3, set by RoomDecor_AssignSpriteTileOffsets) of sprite `arg0` in
 * the room sprite list, or 0 when it is not in the list. */
u8 RoomDecor_GetSpriteTileOffset(u8 arg0)
{
 do { register u8 *ptr = &D_80128B58; loop: if ((*ptr) != 0) { if (arg0 == (*ptr)) { return ptr[3]; } ptr += 4; if (ptr != (&D_80128BD8)) { goto loop; } } } while (0);
  return 0;
}


/* Sorts the used entries of the 32-entry Game Boy room sprite list D_80128B58 by their class byte (+2), lowest first.
 * The class comes from func_80064980 by pokecrystal sprite id: 1 for ordinary sprites, 2 for the big dolls (SPRITE_BIG_SNORLAX,
 * BIG_LAPRAS, BIG_ONIX), 3 for the still decorations (N64, Virtual Boy, SNES, Famicom, gold and silver trophies). My Room
 * calls it for Crystal saves before RoomDecor_AssignSpriteTileOffsets. */
void RoomDecor_SortSpritesByClass(void) {
    s32 last_index = 31;
    s32 index;
    unk_func_80064AC8 temporary;

    while (((unk_func_80064AC8 *)&D_80128B58)[last_index].unk_00 == 0 && last_index != 0) {
        last_index--;
    }
    for (; last_index > 0; last_index--) {
        for (index = 0; index < last_index; index++) {
            if (((unk_func_80064AC8 *)&D_80128B58)[last_index].unk_02 <
                ((unk_func_80064AC8 *)&D_80128B58)[index].unk_02) {
                temporary = ((unk_func_80064AC8 *)&D_80128B58)[index];
                ((unk_func_80064AC8 *)&D_80128B58)[index] = ((unk_func_80064AC8 *)&D_80128B58)[last_index];
                ((unk_func_80064AC8 *)&D_80128B58)[last_index] = temporary;
            }
        }
    }
}

/* Gives each of the 32 entries of the room sprite list D_80128B58 its first sprite tile (+3) as the running total of
 * the earlier entries' tile counts: func_80064940 (4 for the still decoration sprites, else 12) when arg0 (Crystal) is set,
 * else func_800648B8 (the Gold/Silver counts 12, 8 or 4). My Room calls it after the list is built. */
void RoomDecor_AssignSpriteTileOffsets(u8 arg0) {
    u8 sum = 0;
    s32 i = 0;
    for (; i != 32; i++) {
        (&D_80128B58)[i * 4 + 3] = sum;
        if (arg0) {
            sum += func_80064940((&D_80128B58)[i * 4 + 1]);
        } else {
            sum += func_800648B8((&D_80128B58)[i * 4 + 1]);
        }
    }
}

