#include "global.h"
#include "color_adjustment.h"
#include <stdarg.h>
#include "4CC20.h"
#include "3280.h"
#include "44E70.h"
#include "4C2E0.h"
#include "4EE50.h"
#include "641E0.h"
#include "40600.h"
#include "36220.h"

s32 BinArchive_Open(s32, s32, s32, s32);
extern void BinArchive_Free(s32);
void *BinArchive_GetFile(s32, s32);
/* Opens ROM archive 2 (text) at boot and keeps its files 0x41 and 0 resident in D_80097124 and
 * D_80097128, so every later resource manager can reuse them as cached files. */
void ResourceManager_LoadBootText(void) {
    s32 sp1C;
    s32 temp_v0;

    temp_v0 = BinArchive_Open(RomTable_GetArchiveAddress(2), 0, 2, 1);
    sp1C = temp_v0;
    D_80097124 = (s32)BinArchive_GetFile(temp_v0, 0x41);
    D_80097128 = (s32)BinArchive_GetFile(sp1C, 0);
    BinArchive_Free(sp1C);
}

/* Main-pool free callback of the texture archive state: clears D_80097120 when the pool frees that block.
 * ResourceManager_Init registers it with main_pool_set_func; it is not called directly. */
void func_8004C088(s32 arg0, s32 arg1) {
    D_80097120 = 0;
}

extern s32 main_pool_alloc(s32, s32);
extern u8* main_pool_set_func(u8*, s32, s32);
extern void Fragment_Load(s32, void *, void *);
extern u8 D_81000000[];
extern TextureSelectionState D_80128080;
extern u8 fragment26_ROM_START[];
extern u8 fragment27_ROM_START[];

/* Allocates the 0x22C-byte resource manager at D_80097120 (if none exists) and opens the ROM archives
 * selected by flags: 1 textures (archive 1), 2 text (archive 2, boot text files cached), 4 images
 * (archive 8), 8 icons (archives 4, 0x11, 0x12), 0x100 UI layout scripts (archive 3), 0x10 archive 0xD,
 * 0x20 model library (archive 0xC), 0x40 trainer images (archive 0xF). */
s32 ResourceManager_Init(u16 flags) {
    s32 cachedState;
    unk_D_80097120 *state;
    s32 i;

    cachedState = D_80097120;
    if (cachedState == 0) {
        if ((state = (unk_D_80097120 *)main_pool_alloc(0x22C, 0)) != NULL) {
            main_pool_set_func((u8 *)state, 0, (s32)func_8004C088);
            if ((state->unk_00 = flags) & 1) {
                state->unk_04 = BinArchive_Open(RomTable_GetArchiveAddress(1), 0, 1, 0);
            } else {
                state->unk_04 = 0;
            }
            if (state->unk_00 & 2) {
                state->unk_08 = BinArchive_Open(RomTable_GetArchiveAddress(2), 0, 1, 0);
                ((unk_func_8004C3B0 *)state->unk_08)->unk_10[0x41].unk_08 = D_80097124;
                ((unk_func_8004C3B0 *)state->unk_08)->unk_10[0].unk_08 = D_80097128;
            } else {
                state->unk_08 = 0;
            }
            for (i = 0; i < 128; i++) {
                state->unk_2C[i] = 0;
            }
            if (state->unk_00 & 4) {
                state->unk_0C = BinArchive_Open(RomTable_GetArchiveAddress(8), 0, 1, 0);
            } else {
                state->unk_0C = 0;
            }
            if (state->unk_00 & 8) {
                state->unk_10 = BinArchive_Open(RomTable_GetArchiveAddress(4), 0, 1, 0);
                state->unk_14 = BinArchive_Open(RomTable_GetArchiveAddress(0x11), 0, 1, 0);
                state->unk_18 = BinArchive_Open(RomTable_GetArchiveAddress(0x12), 0, 1, 0);
            } else {
                state->unk_10 = 0;
                state->unk_14 = 0;
                state->unk_18 = 0;
            }
            if (state->unk_00 & 0x100) {
                state->unk_1C = BinArchive_Open(RomTable_GetArchiveAddress(3), 0, 1, 0);
            } else {
                state->unk_1C = 0;
            }
            if (state->unk_00 & 0x10) {
                state->unk_20 = BinArchive_Open(RomTable_GetArchiveAddress(0xD), 0, 1, 0);
            } else {
                state->unk_20 = 0;
            }
            if (state->unk_00 & 0x20) {
                state->unk_24 = BinArchive_Open(RomTable_GetArchiveAddress(0xC), 0, 1, 1);
                Fragment_Load(((((u32)&D_81000000 & 0x0FF00000) >> 20) - 0x10), &fragment26_ROM_START, &fragment27_ROM_START);
            } else {
                state->unk_24 = 0;
            }
            if (state->unk_00 & 0x40) {
                state->unk_28 = BinArchive_Open(RomTable_GetArchiveAddress(0xF), 0, 1, 0);
            } else {
                state->unk_28 = 0;
            }
            D_80097120 = (s32)state;
            D_80128080.index = -1;
            D_80128080.spacing = 0;
            D_80128080.texture = NULL;
        }
    } else {
        state = (unk_D_80097120 *)cachedState;
    }
    return (s32)state;
}

extern s32 D_80097120; void func_8004C398(void) { D_80097120 = 0; }

// the pool function of a cached file: forgets it in the file table when the pool frees it
void func_8004C3A4(s32 unused, u8 *arg1) { *(s32 *)arg1 = 0; }

/* Returns the cached copy of file arg1 of archive arg0 (the pointer at 0x08 of its 0x10-byte entry, archive + 0x18 +
 * arg1 * 0x10), or 0 when arg1 is past the file count at 0x0C or the file is not loaded. That slot is the one
 * ResourceManager_LoadFile registers with main_pool_set_func and func_8004C3A4 zeroes when the pool frees the file.
 * Called by ResourceManager_LoadFile, ResourceManager_FreeFile, Text_LookupString, ResourceManager_GetTexture and
 * func_8004DE84. */
s32 BinArchive_GetLoadedFile(s32 arg0, s32 arg1) {
    s32 result;
    unk_func_8004C3B0_entry *entry;
    result = 0;
    if (arg0 != 0 && arg1 >= 0) {
        entry = &((unk_func_8004C3B0 *)arg0)->unk_10[arg1];
        if ((u32)arg1 < ((unk_func_8004C3B0 *)arg0)->unk_0C && entry != NULL) {
            result = entry->unk_08;
        }
    }
    return result;
}

/* Returns file `arg1` of archive `arg0`: the cached copy when one exists and `arg2` is nonzero, else a new BinArchive_GetFile load whose pool free callback (func_8004C3A4) clears the cache slot at `arg0` + 0x18 + `arg1` * 0x10.
 * Used by the resource manager's per-archive loaders (texture, image, UI script and model library archives). */
s32 ResourceManager_LoadFile(s32 arg0, s32 arg1, s32 arg2) {
    s32 result;
    result = BinArchive_GetLoadedFile(arg0, arg1);
    if (result == 0 || arg2 == 0) {
        result = (s32)BinArchive_GetFile(arg0, arg1);
        if (result != 0) {
            main_pool_set_func((u8*)(u32)result, arg0 + 0x18 + arg1 * 0x10, (s32)func_8004C3A4);
        }
    }
    return result;
}

extern s32 BinArchive_GetLoadedFile(s32, s32);
/* Frees the cached copy of file `arg1` of archive `arg0` with main_pool_try_free. Returns 1 if one was cached, else 0. */
s32 ResourceManager_FreeFile(s32 arg0, s32 arg1) {
    s32 result;
    s32 value;
    result = 0;
    value = BinArchive_GetLoadedFile(arg0, arg1);
    if (value != 0) {
        main_pool_try_free(value);
        result = 1;
    }
    return result;
}

extern s32 D_80097120; s32 func_8004C4A4(void) { return D_80097120; }

extern s32 D_80097120; extern s32 ResourceManager_LoadFile(s32,s32,s32); s32 func_8004C4B0(s32 value){s32 result=0; unk_D_80097120 *ptr=(unk_D_80097120 *)D_80097120; if(ptr!=NULL&&ptr->unk_08!=0&&ResourceManager_LoadFile(ptr->unk_08,value,1)!=0)result=1; return result;}

extern s32 D_80097120; extern s32 ResourceManager_FreeFile(s32,s32); s32 func_8004C504(s32 value){s32 result=0; unk_D_80097120 *ptr=(unk_D_80097120 *)D_80097120; if(ptr!=NULL&&ptr->unk_08!=0)result=ResourceManager_FreeFile(ptr->unk_08,value); return result;}

extern s32 D_80097120; s32 func_8004C54C(s32 index,s32 value){s32 result=0; unk_D_80097120 *ptr=(unk_D_80097120 *)D_80097120; if(ptr!=NULL&&ptr->unk_08!=0&&index>=0xA&&index<0x80){ptr->unk_2C[index]=value; result=1;} return result;}

extern s32 D_80097120; s32 func_8004C594(s32 index,s32 value){s32 result=0; unk_D_80097120 *ptr=(unk_D_80097120 *)D_80097120; if(ptr!=NULL&&ptr->unk_08!=0&&index>0&&index<10&&value>=0){ptr->unk_2C[index]=value; result=1;} return result;}

/* Copies string `input` into `output` (at most `capacity` - 1 chars, always terminated), expanding "#NN" codes: 1-9 print resource manager variable +0x2C[NN] with "%d" (set by func_8004C594), 10-127 insert the string it points to (set by func_8004C54C).
 * Called by Text_LookupString when it is given a destination buffer. */
void Text_ExpandVariables(s8* output, s32 capacity, s8* input) {
    s8* number;
    s8* start;
    s8* cursor;
    s32 character;
    s32 code;
    s8 formatted[12];
    character = *input;
    start = output;
    cursor = input + 1;
    if (character != 0) {
        do {
            if (character == '#') {
                code = cursor[0] - '0';
                code = cursor[1] + code * 10 - '0';
                cursor += 2;
                if (code > 0 && (number = formatted, code < 10)) {
                    sprintf((char*)formatted, D_800A4520, ((unk_D_80097120 *)D_80097120)->unk_2C[code]);
                    if (*number != 0) {
                        do {
                            if (output - start < capacity - 1) {
                                *output++ = *number;
                            }
                            number++;
                        } while (*number != 0);
                    }
                } else if (code >= 10 && code < 128) {
                    s8* replacement = (s8*)((unk_D_80097120 *)D_80097120)->unk_2C[code];
                    if (replacement != NULL) {
                        s8* scan;
                        s32 value = *replacement;
                        do {
                            scan = replacement;
                            if (value == 0) {
                                break;
                            }
                            do {
                                if (output - start < capacity - 1) {
                                    *output++ = value;
                                }
                                value = scan[1];
                                scan++;
                            } while (value != 0);
                        } while (0);
                    }
                }
            } else if (output - start < capacity - 1) {
                *output++ = character;
            }
            character = *cursor++;
        } while (character != 0);
    }
    *output = 0;
}

// A text file: a big-endian count, then that many big-endian offsets of the strings from the file start
/* Returns entry `entryId` of text file `archiveId` (files 0x41 and 0 from the boot cache, others from the resource manager's text archive). With `destination` set, expands it there with Text_ExpandVariables and returns `destination`. Returns NULL for a missing file or entry.
 * Backs Text_GetString and Text_FormatString. */
void* Text_LookupString(void* destination, s32 capacity, s32 archiveId, s32 entryId) {
    void* result = NULL;
    unk_func_8004C7A0* table;
    u8* text;
    if (archiveId >= 0) {
        table = NULL;
        switch (archiveId) {
        case 0x41:
            table = (unk_func_8004C7A0*)D_80097124;
            break;
        case 0:
            table = (unk_func_8004C7A0*)D_80097128;
            break;
        default:
            if (D_80097120 != 0) {
                table = (unk_func_8004C7A0*)BinArchive_GetLoadedFile(((unk_D_80097120 *)D_80097120)->unk_08, archiveId);
            }
            break;
        }
        if (table != NULL && entryId >= 0 && (u32)entryId < table->unk_00) {
            text = (u8*)(table->unk_04[entryId] + (u32)table);
            if (destination == NULL) {
                result = text;
            } else {
                result = destination;
                Text_ExpandVariables(destination, capacity, (s8*)text);
            }
        }
    }
    return result;
}

extern void *Text_LookupString(void *, s32, s32, s32);
/* Returns string arg1 of text table arg0 of the text archive. */
void *Text_GetString(s32 arg0, s32 arg1) {
    return Text_LookupString(NULL, 0, arg0, arg1);
}

/* Copies string arg3 of text table arg2 into buffer arg0 (arg1 bytes), substituting the
 * resource manager's #n numbers and strings. */
void *Text_FormatString(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    return Text_LookupString(arg0, arg1, arg2, arg3);
}

extern s32 ResourceManager_LoadFile(s32 arg0, s32 arg1, s32 arg2);
#ifdef CC_CHECK
// Loads texture file arg0 and masks its entry offsets to 20 bits (the top bits hold flags)
s32 ResourceManager_LoadTextureFile(u16 arg0) {
#else
s32 ResourceManager_LoadTextureFile(arg0)
s32 arg0;
{
#endif
    s32 sp18;
    s32 result;
    s32 i;
    unk_func_8004C7A0 *value;
    result = 0;
    if (D_80097120 != 0) {
        sp18 = 0;
        value = (unk_func_8004C7A0 *)ResourceManager_LoadFile(((unk_D_80097120 *)D_80097120)->unk_04, arg0, 1);
        result = sp18;
        if (value != NULL) {
            i = 0;
            if (value->unk_00 != 0) {
                do {
                    i++;
                    ((s32 *)value)[i] &= 0xFFFFF;
                } while ((u32)i < value->unk_00);
            }
            result = 1;
        }
    }
    return result;
}

/* Frees cached file arg0 of the texture archive (D_80097120 offset 0x04) through ResourceManager_FreeFile; returns 1 when it was
 * loaded. Called by BattleUi_PreloadTeamMoveDescriptions in the battle engine (//@src/fragments/battle_engine/fragment79_3ADCA0.c) and
 * func_883051E4 in the Pokedex (//@src/fragments/pokedex/fragment32_1B1330.c). */
s32 func_8004C948(s32 arg0) {
    s32 temp_a0;
    s32 var_v1;

    var_v1 = 0;
    if (D_80097120 != 0) {
        temp_a0 = ((unk_D_80097120 *)D_80097120)->unk_04;
        if (temp_a0 != 0) {
            var_v1 = ResourceManager_FreeFile(temp_a0, arg0);
        }
    }
    return var_v1;
}

extern s32 BinArchive_GetLoadedFile(s32, s32);
// Texture arg1 of texture file arg0: the entry offsets count from 8 bytes before their own word
s32 ResourceManager_GetTexture(s32 arg0, s32 arg1) {
    s32 var_v1;
    unk_func_8004C7A0 *temp_v0;
    var_v1 = 0;
    if (D_80097120 != 0) {
        temp_v0 = (unk_func_8004C7A0 *)BinArchive_GetLoadedFile(((unk_D_80097120 *)D_80097120)->unk_04, arg0);
        if (temp_v0 != NULL && arg1 >= 0 && (u32)arg1 < temp_v0->unk_00) {
            var_v1 = (s32)temp_v0->unk_04[arg1] + (s32)temp_v0 - 8;
        }
    }
    return var_v1;
}

/* Returns the width of a TextureRenderHeader texture, or 0 for NULL. */
s32 Texture_GetWidth(u16 *arg0) { u16 value = 0; if (arg0 != NULL) { value = *arg0; } return value; }

/* Returns the height of a TextureRenderHeader texture, or 0 for NULL. */
s32 Texture_GetHeight(u16 *arg0) { u16 value = 0; if (arg0 != NULL) { value = arg0[1]; } return value; }

/* Returns the G_IM_FMT format of a TextureRenderHeader texture, or -1 for NULL. */
s32 Texture_GetFormat(u8 *arg0) { s32 value = -1; if (arg0 != NULL) { value = arg0[4]; } return value; }

/* Returns the G_IM_SIZ texel size of a TextureRenderHeader texture, or -1 for NULL. */
s32 Texture_GetSize(u8 *arg0) { s32 value = -1; if (arg0 != NULL) { value = arg0[5]; } return value; }

/* Returns the texel data after a texture's 8-byte TextureRenderHeader, or NULL. */
u8 *Texture_GetData(u8 *arg0) { u8 *value = NULL; if (arg0 != NULL) { value = arg0 + 8; } return value; }

/* Returns the byte size of the pixel data of texture arg0: width * height at 4, 8, 16 or 32 bits per texel for size
 * field 0-3 (G_IM_SIZ_4b..G_IM_SIZ_32b); 0 for NULL or another size. Only caller: Texture_GetPalette.
 * pj64 (Dec 20 hunt on a382167): hit rendering the Eager Eevee pause overlay, called from func_8004CB28+0x2C. */
s32 Texture_GetPixelDataSize(u8 *arg0) {
    s32 result = 0;
    if (arg0 != NULL) {
        switch (((TextureRenderHeader *)arg0)->size) {
        case 0: result = (((TextureRenderHeader *)arg0)->width * ((TextureRenderHeader *)arg0)->height) / 2; break;
        case 1: result = ((TextureRenderHeader *)arg0)->width * ((TextureRenderHeader *)arg0)->height; break;
        case 2: result = (((TextureRenderHeader *)arg0)->width * ((TextureRenderHeader *)arg0)->height) * 2; break;
        case 3: result = (((TextureRenderHeader *)arg0)->width * ((TextureRenderHeader *)arg0)->height) * 4; break;
        default: break;
        }
    }
    return result;
  }

extern s32 Texture_GetPixelDataSize(u8 *);
/* Returns the palette of texture arg0, which sits 8 bytes after the end of its pixel data
 * (Texture_GetData + Texture_GetPixelDataSize + 8), or NULL when the format byte 4 is not 2 (G_IM_FMT_CI, the only
 * format that has a palette). Called by Texture_DrawChunked. */
u8 *Texture_GetPalette(u8 *arg0) {
    u8 *result;
    u8 *base;
    s32 offset;
    result = NULL;
    if (arg0 != NULL && arg0[4] == 2) {
        base = Texture_GetData(arg0);
        offset = Texture_GetPixelDataSize(arg0);
        result = base + offset + 8;
    }
    return result;
}

extern void Gfx_LoadTextureBlock(u8*, u8, u8, u16, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void GfxRect_DrawTextured(s16, s16, s16, s16, s16, s16, s16, s16, s32);
// Texture data begins after this eight-byte header; CI palettes follow the pixels.

/* Draws texture arg4 at (arg0, arg1) as texture rectangles of as many rows as fit in TMEM,
 * loading the CI palette when needed. arg6 holds flip flags (2 flips T). */
s32 Texture_DrawChunked(s32 arg0, s32 arg1, s32 arg2, s32 arg3, TextureRenderHeader *arg4, s32 arg5, s32 arg6, s32 arg7) {
    s32 result;
    u8 *data;
    u8 *palette;
    s32 texture_size;
    s32 bytes_per_texel;
    s32 max_texels;
    s32 rows_per_chunk;
    s32 current_y;
    s32 x_origin;
    s32 draw_y;
    s32 s_start;
    s32 dsdx;
    s32 t_start;
    s32 dtdy;
    s32 remaining_width;
    s32 remaining_height;
    s32 chunk_height;
    s32 remaining_rows;
    u8 *chunk;
    result = 0;
    if (arg4 != NULL) {
        data = Texture_GetData((u8 *)arg4);
        palette = Texture_GetPalette((u8 *)arg4);
        s_start = 0;
        dsdx = dtdy = 1024;
        remaining_width = arg4->width - arg2;
        remaining_height = arg4->height - arg3;
        texture_size = arg4->size;
        switch (texture_size) {
        case 0: bytes_per_texel = 0; break;
        case 1: bytes_per_texel = 1; break;
        case 2: bytes_per_texel = 2; break;
        case 3: bytes_per_texel = 4; break;
        }
        if (bytes_per_texel != 0) {
            max_texels = 4096 / bytes_per_texel;
        } else {
            max_texels = 8192;
        }
        if (palette != NULL) {
            max_texels /= 2;
            if (arg4->size == 0) {
                gDPLoadTLUT_pal16(D_800D0510++, 0, palette);
            } else {
                gDPLoadTLUT_pal256(D_800D0510++, palette);
            }
        }
        rows_per_chunk = max_texels / arg4->width;
        rows_per_chunk &= ~1;
        x_origin = arg0;
        switch (arg5) {
        case 1: x_origin = arg0 - arg4->width / 2; break;
        case 2: x_origin = arg0 - arg4->width; break;
        }
        if (remaining_width < 0) {
            remaining_width = arg4->width;
        }
        if (remaining_height < 0) {
            remaining_height = arg4->height;
        }
        if ((u16)arg6 & 1) {
            s_start = (arg4->width - 1) << 5;
            dsdx = -1024;
        }
        if ((u16)arg6 & 2) {
            dtdy = -1024;
        }
        for (current_y = 0; current_y < remaining_height; current_y += rows_per_chunk) {
            remaining_rows = remaining_height - current_y;
            chunk_height = remaining_rows < rows_per_chunk ? remaining_rows : rows_per_chunk;
            if (bytes_per_texel != 0) {
                chunk = data + arg4->width * current_y * bytes_per_texel;
            } else {
                chunk = data + arg4->width * current_y / 2;
            }
            if (!((u16)arg6 & 2)) {
                t_start = 0;
                draw_y = arg1 + current_y;
            } else {
                t_start = (chunk_height - 1) << 5;
                draw_y = remaining_rows - chunk_height + arg1 - 1;
            }
            Gfx_LoadTextureBlock(chunk, arg4->format, arg4->size, arg4->width, chunk_height, 1, 0, 2, 2, 0, 0, 0, 0);
            GfxRect_DrawTextured((s16)x_origin, (s16)draw_y, (s16)remaining_width, (s16)chunk_height,
                         (s16)s_start, (s16)t_start, (s16)dsdx, (s16)dtdy, arg7);
            if ((u16)arg6 & 0x100) {
                //!bug Horizontal flips can make the mirrored s shift count negative.
                s32 mirror_s = (arg4->width - 1) << (5 - s_start);
                GfxRect_DrawTextured((s16)(arg4->width + x_origin), (s16)draw_y, (s16)arg4->width, (s16)chunk_height,
                             mirror_s, (s16)t_start, -dsdx, (s16)dtdy, arg7);
            }
        }
        result = 1;
    }
    return result;
}

extern s32 Texture_DrawChunked(s32, s32, s32, s32, TextureRenderHeader *, s32, s32, s32);
/* Draws texture arg2 at (arg0, arg1) with flip flags arg4 through Texture_DrawChunked. */
s32 Texture_DrawFlipped(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    return Texture_DrawChunked(arg0, arg1, 0, 0, arg2, arg3, (s32) (u16) arg4, arg5);
}

extern s32 Texture_DrawFlipped(s32, s32, s32, s32, s32, s32);
/* Draws texture a2 at (a0, a1) unflipped through Texture_DrawChunked. */
s32 Texture_Draw(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4) {
    return Texture_DrawFlipped(a0, a1, a2, a3, 0, a4);
}

/* Draws texture arg4 at (arg0, arg1) from texel offset (arg2, arg3) with alignment arg5 and no flip, through
 * Texture_DrawChunked. Called by func_8260CF84 and func_8260D440 in battle prep (//@src/fragments/battle_prep/fragment20_12C460.c). */
void func_8004D1C4(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6) {
    Texture_DrawChunked(a0, a1, a2, a3, a4, a5, 0, a6);
}

/* Loads a TextureRenderHeader texture into TMEM tile 0 with clamp addressing. Returns 0 for NULL. */
s32 Texture_LoadBlock(u8 *arg0) {
    s32 sp4C;

    sp4C = 0;
    if (arg0 != NULL) {
        sp4C = 1;
        Gfx_LoadTextureBlock(Texture_GetData(arg0), ((TextureRenderHeader *)arg0)->format, ((TextureRenderHeader *)arg0)->size, ((TextureRenderHeader *)arg0)->width, (s32)((TextureRenderHeader *)arg0)->height, 1, 0, 2, 2, 0, 0, 0, 0);
    }
    return sp4C;
}

extern void Gfx_LoadMultiBlock(u8 *, s32, s32, u8, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
/* Loads TextureRenderHeader texture `arg0` into TMEM address `arg1` for render tile `arg2` with Gfx_LoadMultiBlock (clamped, no mask). Returns 0 for NULL, else 1. */
s32 Texture_LoadMultiBlock(u8 *arg0, s32 arg1, s32 arg2) {
    s32 sp54;
    sp54 = 0;
    if (arg0 != NULL) {
        sp54 = 1;
        Gfx_LoadMultiBlock(Texture_GetData(arg0), arg1, arg2,
                      ((TextureRenderHeader *)arg0)->format, (s32)((TextureRenderHeader *)arg0)->size,
                      (s32)((TextureRenderHeader *)arg0)->width, (s32)((TextureRenderHeader *)arg0)->height,
                      1, 0, 2, 2, 0, 0, 0, 0);
    }
    return sp54;
}

/* Returns the strip-font index of texture file arg0 entry arg1: 0 for archive file 0xEF entry 0, -1 for anything else.
 * Called by TextureFont_Begin.
 * pj64 (Dec 20 hunt on a382167): hit in scene "lab pc list", called from TextureFont_Begin+0x40. */
s32 func_8004D314(s32 arg0, s32 arg1) { s32 result = -1; if (arg0 == 0xEF && arg1 == 0) result = 0; return result; }

/* Selects texture arg1 of texture file arg0 as the image font for TextureFont_Printf and loads it
 * into TMEM. Only file 0xEF entry 0 has glyph widths (D_8009712C). Returns 1 on success. */
s32 TextureFont_Begin(s32 archive, s32 entry) {
    s32 result;
    result = 0;
    D_80128080.texture = (u8*)ResourceManager_GetTexture(archive, entry);
    if (D_80128080.texture != NULL && ((unk_D_80097120 *)D_80097120)->unk_04 != 0) {
        D_80128080.index = func_8004D314(archive, entry);
        if (D_80128080.index >= 0) {
            result = 1;
            Gfx_LoadTextureBlock(Texture_GetData(D_80128080.texture),
                           ((TextureRenderHeader *)D_80128080.texture)->format, ((TextureRenderHeader *)D_80128080.texture)->size, ((TextureRenderHeader *)D_80128080.texture)->width,
                           (s32)((TextureRenderHeader *)D_80128080.texture)->height, 1, 0, 2, 2, 0, 0, 0, 0);
        }
    }
    return result;
}

extern s16 D_80128082;

/* Sets the letter spacing of the image font. */
void TextureFont_SetSpacing(s32 arg0) {
    D_80128082 = (s16)arg0;
}

extern void *memcpy(void *, const void *, s32); void *func_8004D418(void *dest, const void *src, s32 size) { return (u8 *)memcpy(dest, src, size) + size; }

extern s8 *D_80097140[];
/* Returns the glyph index of character arg1 in strip font arg0 (its position in the font's character string
 * D_80097140[arg0]), or -1. Called by TextureFont_DrawString.
 * pj64 (Dec 20 hunt on a382167): hit in scene "lab pc list", called from TextureFont_DrawString+0x50. */
s32 func_8004D43C(s32 arg0, s32 arg1)
{
  s8 *base = D_80097140[arg0];
  s32 result = -1;
  s8 *p = base;
  if ((*p) != 0)
  {
    do
    {
      if (arg1 == (*p))
      {
        result = p - base;
      }
      p++;
    }
    while ((*p) != 0);
  }
  return result;
}

extern s16 D_8009712C[];
/* Draws `text` at (`x`, `y`) with the image font selected by TextureFont_Begin: each character found by func_8004D43C is a fixed-width cell (D_8009712C[font]) of the font texture, followed by the font spacing.
 * Called by TextureFont_Printf. */
void TextureFont_DrawString(s32 x, s32 y, u8* text) {
    s32 width = D_8009712C[D_80128080.index];
    u32 character = *text;
    u8* cursor = text + 1;
    s32 glyph;
    u32 nextCharacter;
    if (character != 0) {
        do {
            glyph = func_8004D43C(D_80128080.index, character);
            if (glyph >= 0) {
                GfxRect_DrawTextured((s16)x, (s16)y, (s16)width,
                              (s16)((TextureRenderHeader *)D_80128080.texture)->height,
                              (width * glyph) << 5, 0, 0x400, 0x400, 0);
            }
            nextCharacter = *cursor;
            x += width;
            if (nextCharacter != 0) {
                x += D_80128080.spacing;
            }
            character = nextCharacter;
            cursor++;
        } while (character != 0);
    }
}

/* Returns the width in pixels of string arg2 drawn in strip font arg0 with arg1 pixels between glyphs.
 * Called by the formatted text draw after TextureFont_DrawString to center (alignment 1) or right-align (2) the text.
 * pj64 (Dec 20 hunt on a382167): hit in scene "lab pc list sort", called from TextureFont_Printf+0xA8. */
s32 func_8004D570(s32 arg0, s32 arg1, u8 *arg2) {
    s32 result = 0;
    s32 width = D_8009712C[arg0];
    u8 value = *arg2;
    u8 *cursor = arg2 + 1;
    while (value != 0) {
        value = *cursor++;
        result += width + arg1;
    }
    if (result != 0) {
        result -= arg1;
    }
    return result;
}

extern s32 _Printf(void* (*)(void*, const void*, s32), void*, const char*, va_list);
extern void TextureFont_DrawString(s32, s32, u8*);
/* Draws printf-style text with the image font selected by TextureFont_Begin;
 * alignment 1 centers it on x, 2 right-aligns it. */
void TextureFont_Printf(s32 x, s32 y, s32 alignment, const char* format, ...) {
    char text[256];
    va_list args;
    s32 length;
    if (D_80128080.index >= 0) {
        va_start(args, format);
        length = _Printf(func_8004D418, text, format, args);
        va_end(args);
        if (length > 0) {
            text[length] = 0;
            switch (alignment) {
            case 1:
                x -= func_8004D570(D_80128080.index, D_80128080.spacing, (u8*)text) / 2;
                break;
            case 2:
                x -= func_8004D570(D_80128080.index, D_80128080.spacing, (u8*)text);
                break;
            }
            TextureFont_DrawString(x, y, (u8*)text);
        }
    }
}

extern s32 ResourceManager_LoadFile(s32, s32, s32);
/* Loads (and caches) file arg0 of the image archive (ROM archive 8), or returns 0. */
s32 ResourceManager_LoadImage(s32 value) { s32 result = 0; unk_D_80097120 *ptr = (unk_D_80097120 *)D_80097120; if (ptr != NULL && ptr->unk_0C != 0) result = ResourceManager_LoadFile(ptr->unk_0C, value, 1); return result; }

extern s32 ResourceManager_FreeFile(s32, s32);
/* Frees cached file `value` of the image archive (resource manager +0x0C, ROM archive 8) through ResourceManager_FreeFile; counterpart of ResourceManager_LoadImage. Returns 1 if it was cached. No caller found statically. */
s32 ResourceManager_FreeImage(s32 value) { s32 result = 0; unk_D_80097120 *ptr = (unk_D_80097120 *)D_80097120; if (ptr != NULL && ptr->unk_0C != 0) result = ResourceManager_FreeFile(ptr->unk_0C, value); return result; }

extern void Dma_ReadRomChunks(u8*, u8*, u8*, s32);
/* Reads the 40x40 RGBA16 menu icon of display species `id` (1-0x117) from ROM archive 4 into `destination`, or from archive 0x11 when `alternate` is set (shiny icons); Smeargle (0xEB) takes entry `variant` of archive 0x12. Returns `destination`, or NULL for an invalid id or missing archive.
 * The copy is a ROM-to-RAM DMA (Dma_ReadRomChunks). Called by Icon_LoadForPokemon, whose icons Icon_Draw draws at 40x40. */
u8* Icon_LoadImage(u8* destination, s32 id, s32 alternate, s32 variant) {
    u8* result = NULL;
    unk_func_8004C3B0* normalArchive = (unk_func_8004C3B0*)((unk_D_80097120 *)D_80097120)->unk_10;
    unk_func_8004C3B0* alternateArchive = (unk_func_8004C3B0*)((unk_D_80097120 *)D_80097120)->unk_14;
    unk_func_8004C3B0* specialArchive = (unk_func_8004C3B0*)((unk_D_80097120 *)D_80097120)->unk_18;
    unk_func_8004C3B0_entry* entry;
    u8* start;
    u8* end;
    if (normalArchive != NULL && alternateArchive != NULL && specialArchive != NULL) {
        if (id > 0 && id < 0x118) {
            if (id == 0xEB) {
                entry = &specialArchive->unk_10[(u32)variant];
                start = (u8*)(entry->unk_00 + specialArchive->unk_04);
                end = entry->unk_04 + start;
            } else if (alternate != 0) {
                entry = &((unk_func_8004C3B0_entry*)alternateArchive)[(u32)id];
                start = (u8*)(entry->unk_00 + alternateArchive->unk_04);
                end = entry->unk_04 + start;
            } else {
                entry = &((unk_func_8004C3B0_entry*)normalArchive)[(u32)id];
                start = (u8*)(entry->unk_00 + normalArchive->unk_04);
                end = entry->unk_04 + start;
            }
            Dma_ReadRomChunks(destination, start, end, 0);
            result = destination;
        }
    }
    return result;
}

typedef ColorAdjustment S1_arg1_func_80010CA8;
void PokeIcon_AdjustImageColors(u16* arg0, s32 a1, S1_arg1_func_80010CA8 arg2) {
    s32 cond;
    s32 arg1 = a1;

    if (!arg0) {}

    arg1 *= 2;
    osInvalDCache(arg0, arg1);

    cond = arg1 >= 2;
    arg1 -= 2;
    // clang-format off
    while (cond != 0) {
        *arg0 = Color_AdjustRGB5551(*arg0, arg2);        cond = arg1 >= 2;        arg1 -= 2;
        arg0++;
    }
    // clang-format on
}

typedef union ResourceIconTint {
    S1_arg1_func_80010CA8 tint;
    Result_8004B9E0 result;
} ResourceIconTint;
extern S1_arg1_func_80010CA8 Model_ComputeNicknameColorVariant(u8*);
extern s32 func_80064728(u8*);
extern s32 func_8003F954(u16);
typedef struct ResourceIconWork {
    s32 mode;
    ResourceIconTint color;
    s32 variant;
} ResourceIconWork;
/* Loads the menu icon of Pokemon mon (or of species id when mon is NULL) into destination,
 * applying its color tint and Unown form, and the alternate icon set when Pokemon_IsShinyDvs says so. */
u8* Icon_LoadForPokemon(u8* destination, s32 id, u8* mon) {
    u8* result = NULL;
    ResourceIconWork* selected;
    ResourceIconWork work;
    u8* record;
    work.variant = 0;
    if (D_80097120 != 0) {
        if (mon == NULL) {
            result = Icon_LoadImage(destination, id, 0, 0);
        } else {
            work.color.tint = Model_ComputeNicknameColorVariant(mon);
            work.mode = 0;
            id = func_80064728(mon);
            if (id == 0xEB) {
                work.variant = func_8003F954(((unk_func_8004D878 *)mon)->unk_16);
            }
            if (Pokemon_IsShinyDvs(((unk_func_8004D878 *)mon)->unk_16) != 0) {
                work.mode = SpeciesTable_GetShinyModelVariant(id);
                switch (work.mode) {
                case 1:
                    work.color.tint.raw = 0;
                    break;
                case 2:
                    work.color.result = SpeciesTable_GetShinyColorAdjustment(id);
                    break;
                }
            }
            selected = &work;
            record = mon;
            result = Icon_LoadImage(destination, func_80064728(record), selected->mode == 1, selected->variant);
            if (result != NULL && selected->color.tint.raw != 0) {
                PokeIcon_AdjustImageColors((u16*)destination, 0x640, selected->color.tint);
            }
        }
    }
    return result;
}

/* Draws a 40x40 RGBA16 icon at (arg0, arg1); arg3 = 1 centers it on arg0, 2 right-aligns it. */
void Icon_Draw(s32 arg0, s32 arg1, u8 *arg2, s32 arg3, s32 arg4) {
    s32 var_v0;

    var_v0 = arg0;
    if (arg2 != NULL) {
        switch (arg3) {
        case 1:
            var_v0 = arg0 - 0x14;
            break;
        case 2:
            var_v0 = arg0 - 0x28;
            break;
        }
        Gfx_DrawTextureRgba16((s16)var_v0, (s16)arg1, 0x28, 0x28, arg2, 0x28, arg4);
    }
}

s32 ResourceManager_LoadTextureFile(u16);
// Checks that the four border images of a panel command (0x11) are loaded.
s32 func_8004DA18(void *arg0) {
    s32 var_s0;

    var_s0 = 1;
    if (ResourceManager_LoadTextureFile(((unk_func_8004DA18 *)arg0)->unk_18) == 0) {
        var_s0 = 0;
    }
    if (ResourceManager_LoadTextureFile(((unk_func_8004DA18 *)arg0)->unk_1C) == 0) {
        var_s0 = 0;
    }
    if (ResourceManager_LoadTextureFile(((unk_func_8004DA18 *)arg0)->unk_20) == 0) {
        var_s0 = 0;
    }
    if (ResourceManager_LoadTextureFile(((unk_func_8004DA18 *)arg0)->unk_24) == 0) {
        var_s0 = 0;
    }
    return var_s0;
}

extern s32 ResourceManager_LoadTextureFile(u16); extern s32 func_8004DD1C(s32);
// Checks the image of an image command (0x12).
s32 func_8004DA8C(u8 *arg0) {
    s32 result = 1;
    if (((unk_func_8004DA8C *)arg0)->unk_15 == 0) {
        if (ResourceManager_LoadTextureFile(((unk_func_8004DA8C *)arg0)->unk_10) == 0) result = 0;
    } else if (func_8004DD1C(((unk_func_8004DA8C *)arg0)->unk_12) == 0) {
        result = 0;
    }
    return result;
}

extern s32 func_8004EB1C(s32);

/* Checks the resources of a layout command 0x13: ORs the flags func_8004EB1C reports for its 0x10 field into *arg1 and
 * returns 0 when func_8004C4B0 fails for its 0x20 field. Called by func_8004DB5C. */
s32 func_8004DAF0(void *arg0, s32 *arg1) {
    struct {
        s32 unused;
        s32 value;
    } result;
    s32 flags;

    result.value = 1;
    flags = func_8004EB1C(((unk_func_8004DAF0 *)arg0)->unk_10);
    if (func_8004C4B0(((unk_func_8004DAF0 *)arg0)->unk_20) == 0) {
        result.value = 0;
    }
    if (arg1 != NULL) {
        *arg1 |= flags;
    }
    return result.value;
}

/* Walks the layout command list at arg0 and returns 1 only if every panel (0x11), image (0x12) and 0x13 command has its
 * resources loaded; the 0x13 commands' flags are combined into *arg1. Called by UiScript_LoadResources. */
s32 func_8004DB5C(u8* cursor, s32* errors) {
    s32 result = 1;
    u8* scan = cursor;
    u16 kind;
    if (errors != NULL) {
        *errors = 0;
    }
    kind = func_8004EB38((u16*)cursor);
    if (kind != 0) {
        do {
            switch (kind) {
            case 0x11:
                if (func_8004DA18(scan) == 0 && result != 0) {
                    result = 0;
                }
                break;
            case 0x12:
                if (func_8004DA8C(scan) == 0 && result != 0) {
                    result = 0;
                }
                break;
            case 0x13:
                if (func_8004DAF0(scan, errors) == 0 && result != 0) {
                    result = 0;
                }
                break;
            }
            scan += func_8004EB40((u16*)scan);
            kind = func_8004EB38((u16*)scan);
        } while (kind != 0);
    }
    return result;
}

/* Loads (and caches) file arg0 of the UI layout script archive (resource manager +0x1C, ROM archive 3). */
s32 UiScript_Load(s32 arg0) {
    s32 temp_a0;
    s32 var_v1;

    var_v1 = 0;
    if (D_80097120 != 0) {
        temp_a0 = ((unk_D_80097120 *)D_80097120)->unk_1C;
        if (temp_a0 != 0) {
            var_v1 = ResourceManager_LoadFile(temp_a0, arg0, 1);
        }
    }
    return var_v1;
}

/* Frees cached file arg0 of the archive at D_80097120 offset 0x1C. No caller found in code or data. */
s32 func_8004DCB4(s32 arg0) {
    s32 temp_a0;
    s32 var_v1;

    var_v1 = 0;
    if (D_80097120 != 0) {
        temp_a0 = ((unk_D_80097120 *)D_80097120)->unk_1C;
        if (temp_a0 != 0) {
            var_v1 = ResourceManager_FreeFile(temp_a0, arg0);
        }
    }
    return var_v1;
}

/* Walks UI layout script `cursor` and loads every texture, tiled image and text bank its commands use
 * (func_8004DB5C). When `font_sizes` is not NULL, ORs the font sizes the script needs into it; callers pass
 * that mask to Font_Init. CupSelect_InitScreen and the Gym Leader Castle pass NULL to only load. */
void UiScript_LoadResources(u8* cursor, s32* font_sizes) {
    func_8004DB5C(cursor, font_sizes);
}

/* Loads (or returns the cached) file arg0 of the archive at D_80097120 offset 0x20. Called by func_8004DA8C for image
 * commands that use that archive.
 * pj64 (Dec 20 hunt on a382167): hit in scene "academy lib controls", called from func_8004DA8C+0x3C. */
s32 func_8004DD1C(s32 arg0) {
    s32 temp_a0;
    s32 var_v1;

    var_v1 = 0;
    if (D_80097120 != 0) {
        temp_a0 = ((unk_D_80097120 *)D_80097120)->unk_20;
        if (temp_a0 != 0) {
            var_v1 = ResourceManager_LoadFile(temp_a0, arg0, 1);
        }
    }
    return var_v1;
}

/* Frees cached file arg0 of the archive at D_80097120 offset 0x20. No caller found in code or data. */
s32 func_8004DD64(s32 arg0) {
    s32 temp_a0;
    s32 var_v1;

    var_v1 = 0;
    if (D_80097120 != 0) {
        temp_a0 = ((unk_D_80097120 *)D_80097120)->unk_20;
        if (temp_a0 != 0) {
            var_v1 = ResourceManager_FreeFile(temp_a0, arg0);
        }
    }
    return var_v1;
}

s32 BinArchive_GetLoadedFile(s32, s32);

/* Returns cached file `arg0` of ROM archive 0xD (resource manager +0x20) without loading it, or 0.
 * UiImageNode_DrawTiled (//@src/4F800.c) draws it as a grid of 16x16 RGBA16 tiles; func_8004DD1C loads these files for tiled image commands of UI layout scripts. */
s32 ResourceManager_GetCachedTiledImage(s32 arg0) {
    s32 temp_a0;
    s32 var_v1;

    var_v1 = 0;
    if (D_80097120 != 0) {
        temp_a0 = ((unk_D_80097120 *)D_80097120)->unk_20;
        if (temp_a0 != 0) {
            var_v1 = BinArchive_GetLoadedFile(temp_a0, arg0);
        }
    }
    return var_v1;
}

/* Loads file arg0 of the model library archive (resource manager +0x24, ROM archive 0xC) without
 * caching it. */
s32 ModelLibrary_Load(s32 arg0) {
    s32 temp_a0;
    s32 var_v1;

    var_v1 = 0;
    if (D_80097120 != 0) {
        temp_a0 = ((unk_D_80097120 *)D_80097120)->unk_24;
        if (temp_a0 != 0) {
            var_v1 = ResourceManager_LoadFile(temp_a0, arg0, 0);
        }
    }
    return var_v1;
}

extern s32 func_80004B78(s32, s32, s32);
/* Calls func_80004B78 with arg0, the archive at D_80097120 offset 0x24 and arg1; returns 0 without that archive.
 * Called by func_87C03370 (//@src/fragments/minigame_actor_framework/fragment48_258D80.c).
 * Unreachable in US: only caller func_87C03370 (//@src/fragments/minigame_actor_framework/fragment48_258D80.c) has no callers. */
s32 func_8004DE3C(s32 arg0, s32 arg1) {
    s32 temp_a1;
    s32 var_v1;
    var_v1 = 0;
    if (D_80097120 != 0) {
        temp_a1 = ((unk_D_80097120 *)D_80097120)->unk_24;
        if (temp_a1 != 0) {
            var_v1 = func_80004B78(arg0, temp_a1, arg1);
        }
    }
    return var_v1;
}

extern s32 BinArchive_GetLoadedFile(s32, s32);
typedef struct HandlerResult_DE84D { u8 pad[8]; s32 *table; } HandlerResult_DE84D;
/* Calls the loaded file arg0 of the archive at D_80097120 offset 0x24 as a function and returns entry arg1 of the
 * table it returns. Called by the two accessors after it in this file. */
s32 func_8004DE84(s32 arg0, s32 arg1) {
    s32 var_v1;
    s32 temp_a0;
    s32 temp_v0;
    var_v1 = 0;
    if (D_80097120 != 0) {
        temp_a0 = ((unk_D_80097120 *)D_80097120)->unk_24;
        if (temp_a0 != 0) {
            temp_v0 = BinArchive_GetLoadedFile(temp_a0, arg0);
            if (temp_v0 != 0) {
                var_v1 = ((HandlerResult_DE84D *(*)(s32, s32))(u32)temp_v0)(0, 0)->table[arg1];
            }
        }
    }
    return var_v1;
}

/* Returns entry 0 of the layout table of model library file `arg0` (func_8004DE84 calls the loaded file to get its descriptor). Before the model is built this entry is the geo layout that ModelLibrary_BuildModel passes to process_geo_layout; ModelLibrary_BuildModel then stores the built node in the same slot when the index is below the descriptor's count byte.
 * Declared void here; the value stays in v0. Called by func_80071984 (//@src/72540.c) and the Scyther mini-game. */
s32 ModelLibrary_GetFirstLayout(s32 arg0) {
    return func_8004DE84(arg0, 0);
}

extern u8* ModelLibrary_BuildModel(s32, s32, s32);

/* Builds layout 0 of model library file arg1 in pool arg0 through ModelLibrary_BuildModel and returns
 * the built node. Untinted counterpart of ModelLibrary_BuildFirstTintedModel. Called by func_80071984
 * (src/72540.c) and most mini-game fragments. */
s32 ModelLibrary_BuildFirstModel(s32 arg0, s32 arg1) {
    return (s32)ModelLibrary_BuildModel(arg0, arg1, 0);
}

/* Builds geo layout index of model library file id in pool and caches the node in the file's
 * layout table. */
u8* ModelLibrary_BuildModel(s32 pool, s32 id, s32 index) {
    u8* result = NULL;
    HandlerResult_DE84D* descriptor;
    s32 archive;
    s32 callback;
    s32 entry;

    entry = func_8004DE84(id, index);
    if (entry != 0) {
        archive = ((unk_D_80097120 *)D_80097120)->unk_24;
        result = process_geo_layout(pool, (void*)(u32)entry);
        if (result != NULL) {
            callback = BinArchive_GetLoadedFile(archive, id);
            descriptor = ((HandlerResult_DE84D* (*)(s32,s32))(u32)callback)(0, 0);
            ((unk_func_8004DF38 *)result)->unk_2C = callback;
            if (index < ((u8*)descriptor)[3]) {
                descriptor->table[index] = (s32)result;
            }
        }
    }
    return result;
}

typedef ColorAdjustment Func8004DFECArg;
extern void *ModelLibrary_BuildTintedModel(s32 arg0, s32 arg1, s32 arg2, Func8004DFECArg arg3);
/* Builds layout 0 of model library file `arg1` in pool `arg0` with color adjustment `arg2` through ModelLibrary_BuildTintedModel.
 * Used by the mini-game scene setups for per-player tinted models. */
void *ModelLibrary_BuildFirstTintedModel(s32 arg0, s32 arg1, Func8004DFECArg arg2) {
    return ModelLibrary_BuildTintedModel(arg0, arg1, 0, arg2);
}

extern void Model_AdjustTextureColors(u8*, Func8004DFECArg);
/* Builds geo layout index of model library file id in pool, applies color adjustment tint to its
 * textures and caches the node in the file's layout table. */
void* ModelLibrary_BuildTintedModel(s32 pool, s32 id, s32 index, Func8004DFECArg tint) {
    s32 entry;
    u8* result = NULL;
    s32 archive;
    s32 callback;
    HandlerResult_DE84D* descriptor;
    entry = func_8004DE84(id, index);
    if (entry != 0) {
        archive = ((unk_D_80097120 *)D_80097120)->unk_24;
        result = process_geo_layout(pool, (void*)(u32)entry);
        if (result != NULL) {
            callback = BinArchive_GetLoadedFile(archive, id);
            descriptor = ((HandlerResult_DE84D* (*)(s32,s32))(u32)callback)(0, 0);
            ((unk_func_8004DF38 *)result)->unk_2C = callback;
            if (tint.raw != 0) {
                Model_AdjustTextureColors(result, tint);
            }
            if (index < ((u8*)descriptor)[3]) {
                descriptor->table[index] = (s32)result;
            }
        }
    }
    return result;
}

/* DMAs texture index of file id of the trainer image archive (resource manager +0x28) into
 * destination (0x2008 bytes, allocated when NULL). */
u8* ResourceManager_LoadTrainerImage(u8* destination, s32 id, s32 index) {
    s32 allocated = 0;
    s32 loaded = 0;
    u32 archiveAddress;
    s32 lookup;
    u8* chunk;
    u8* end;
    unk_func_8004C7A0* header;
    if (D_80097120 != 0) {
        lookup = ((unk_D_80097120 *)D_80097120)->unk_28;
        if (lookup != 0) {
            archiveAddress = (u32)lookup;
            lookup = (u32)id;
            if (destination == NULL) {
                destination = (u8*)(u32)main_pool_alloc(0x2008, 0);
                allocated = 1;
            }
            if (destination != NULL && id >= 0 && (u32)lookup < ((unk_func_8004C3B0 *)archiveAddress)->unk_0C) {
                chunk = (u8*)(u32)((s32)((unk_func_8004C3B0 *)archiveAddress)->unk_10[(u32)id].unk_00 + *(s32*)((u8*)(u32)archiveAddress + 4));
                header = (unk_func_8004C7A0*)(u32)main_pool_alloc(0x10, 1);
                if (header != NULL) {
                    end = chunk + 0x10;
                    Dma_ReadRomChunks((u8*)header, chunk, end, 0);
                    if (index >= 0 && index < (s32)header->unk_00) {
                        u8* start = (s32)header->unk_04[index] + chunk - 8;
                        end = start;
                        end = end + 0x2008;
                        Dma_ReadRomChunks(destination, start, end, 0);
                        loaded = 1;
                    }
                    main_pool_try_free((s32)header);
                }
            }
            if (loaded == 0) {
                if (allocated != 0) {
                    main_pool_try_free((s32)destination);
                }
                destination = NULL;
            }
        }
    }
    return destination;
}
