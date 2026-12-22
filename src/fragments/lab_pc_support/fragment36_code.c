#include "global.h"
#include "fragment36.h"
#include "44E70.h"
#include "47580.h"
#include "4AC10.h"
#include "4CC20.h"
#include "audio_cue_dispatch.h"
#include "dp_intro.h"
#include "35D40.h"
#include "3E40.h"
#include "3280.h"
#include "controller.h"
extern void _bzero(void *, s32);


/* The 412-byte name-entry state allocated by func_88700364. */

extern s32 Font_MeasureString(s32, s32, const char *);
#ifndef VERSION_JP
/* Center one glyph within a 16-pixel keyboard cell. */
void func_88700020(s32 x, s32 y, s32 character) {
    char text[2];
    s32 width;
    text[0] = character;
    text[1] = 0;
    width = Font_MeasureString(4, 0, text);
    x += (16 - width) >> 1;
    Font_DrawChar(x, y, character);
}
#endif


/* Advance a delay/rise/hold/fall cycle and return its rounded value. */
s16 func_88700080(Fragment36Envelope *envelope) {
    f32 bias;
    f32 delta;
    if (envelope->tick <= envelope->delay) {
        envelope->value = envelope->start;
    } else if (envelope->delay < envelope->tick && envelope->tick < envelope->delay + envelope->rise) {
        if (((f32)((envelope->end - envelope->start) * (envelope->tick - envelope->delay)) / envelope->rise) > 0.0f) {
            bias = 0.5f;
        } else {
            bias = -0.5f;
        }
        delta = (f32)((envelope->end - envelope->start) * (envelope->tick - envelope->delay)) / envelope->rise;
        envelope->value = (s32)(bias + delta) + envelope->start;
    } else if (envelope->delay + envelope->rise <= envelope->tick && envelope->tick <= envelope->delay + envelope->rise + envelope->hold) {
        envelope->value = envelope->end;
    } else {
        if (((f32)((envelope->start - envelope->end) * (envelope->tick - envelope->delay - envelope->rise - envelope->hold)) / envelope->fall) > 0.0f) {
            bias = 0.5f;
        } else {
            bias = -0.5f;
        }
        delta = (f32)((envelope->start - envelope->end) * (envelope->tick - envelope->delay - envelope->rise - envelope->hold)) / envelope->fall;
        envelope->value = (s32)(bias + delta) + envelope->end;
    }
    envelope->tick++;
    if (envelope->tick == envelope->delay + envelope->rise + envelope->hold + envelope->fall) {
        envelope->tick = 0;
    }
    return envelope->value;
}

void func_88700288(void *arg0, s16 arg1, s16 arg2, s16 arg3, u8 arg4, u8 arg5, u8 arg6, u8 arg7) {
    *(s16 *)((u8 *)arg0 + 0) = arg1;
    *(s16 *)((u8 *)arg0 + 4) = arg2;
    *(s16 *)((u8 *)arg0 + 6) = arg3;
    *(u8 *)((u8 *)arg0 + 8) = arg4;
    *(u8 *)((u8 *)arg0 + 9) = arg5;
    *(u8 *)((u8 *)arg0 + 10) = arg6;
    *(u8 *)((u8 *)arg0 + 11) = arg7;
    func_88700080(arg0);
}

s32 func_887002F4(void) {
    s32 result;
    switch (D_88701E00->mode) {
        case 0: result = US_JP(0xA7, 0x9F); break;
        case 3: result = 0x81; break;
        default: result = 0x81; break;
    }
    return result;
}

s32 func_8870032C(void) {
    s32 result;
    switch (D_88701E00->mode) {
        case 0: result = 0x6B; break;
        case 3: result = 0x60; break;
        default: result = 0x5A; break;
    }
    return result;
}

extern s32 func_8004C4B0(s32);
extern void _bcopy(void *, void *, s32);
extern void func_8000612C(void);
extern u16 D_88701B00[], D_88701BD4[], D_88701CC4[];
/* Allocate the name-entry state and select its keyboard, sounds and pulse. */
void func_88700364(u32 mode, u8 *output, u32 callback) {
#ifndef VERSION_JP
    s32 i;
    u16 *cell;
    s32 excluded_index;
#endif

    main_pool_push_state(0x4E414D45);
    D_88701E00 = Util_Malloc(sizeof(*D_88701E00));
    func_8004C4B0(36);
    ResourceManager_LoadTextureFile(27);
    ResourceManager_LoadTextureFile(29);
    ResourceManager_LoadTextureFile(47);
    D_88701E00->mode = mode;
    D_88701E00->output = output;
    D_88701E00->unk_08 = callback;
    D_88701E00->panel_x = func_887002F4();
    D_88701E00->panel_y = func_8870032C();
    D_88701E00->keyboard_row = 0;
    D_88701E00->keyboard_column = D_88701E00->keyboard_row;
    switch (mode) {
    default:
        D_88701E00->entry_x = D_88701E00->panel_x + 31;
        D_88701E00->entry_y = D_88701E00->panel_y + 47;
        D_88701E00->capacity = 32;
        break;
    case 2:
        D_88701E00->entry_x = D_88701E00->panel_x + 111;
        D_88701E00->entry_y = D_88701E00->panel_y + 60;
        D_88701E00->capacity = 8;
        break;
    case 3:
        D_88701E00->entry_x = D_88701E00->panel_x + 101;
        D_88701E00->entry_y = D_88701E00->panel_y + 60;
        D_88701E00->capacity = 9;
        break;
    }
    if (mode == 3) {
        D_88701E00->unk_78 = 1;
        D_88701E00->insert_sound = 2;
        D_88701E00->delete_sound = 3;
        D_88701E00->invalid_sound = 5;
        D_88701E00->confirm_sound = 146;
    } else {
        D_88701E00->unk_78 = 70;
        D_88701E00->insert_sound = 63;
        D_88701E00->delete_sound = 64;
        D_88701E00->invalid_sound = 73;
        D_88701E00->confirm_sound = 98;
    }
#ifndef VERSION_JP
    switch (Game_GetLanguageMode()) {
    case 1:
        D_88701E00->keyboard_y = 127;
        D_88701E00->keyboard_rows = 7;
        D_88701E00->keyboard = D_88701B00;
        break;
    case 2:
    case 3:
        D_88701E00->keyboard_y = 119;
        D_88701E00->keyboard_rows = 8;
        D_88701E00->keyboard = D_88701BD4;
        break;
    case 4:
    case 5:
        D_88701E00->keyboard_y = 105;
        D_88701E00->keyboard_rows = 9;
        D_88701E00->keyboard = D_88701CC4;
        break;
    }
    if (mode == 2) {
        _bcopy(D_88701E00->keyboard, D_88701E00->keyboard_copy, D_88701E00->keyboard_rows * 30);
        D_88701E00->keyboard = D_88701E00->keyboard_copy;
        cell = D_88701E00->keyboard;
        for (i = 0; i < D_88701E00->keyboard_rows * 15; i++, cell++) {
            for (excluded_index = 4; excluded_index >= 0; excluded_index--) {
                if (*cell == D_88701DD4[excluded_index]) {
                    *cell = 32;
                    break;
                }
            }
        }
    }
    D_88701E00->slide_offset = D_88701E00->keyboard_y + D_88701E00->keyboard_rows * 16 + D_88701E00->keyboard_rows * 6 + 11;
    D_88701E00->indicator_x = 340 - Font_MeasureString(4, 0, Text_GetString(36, 5));
    D_88701E00->label_x = D_88701E00->indicator_x - 18;
#endif
    D_88701E00->cursor = 0;
    _bzero(D_88701E00->characters, D_88701E00->capacity * 2);
    func_8000612C();
    /* Scale 60 Hz pulse durations to the TV rate, rounding to nearest. */
    func_88700288(&D_88701E00->pulse, 0, 255, 0,
        (s32)(((13.0f * (f32)Display_GetRefreshRate()) / 60.0f) + ((((13.0f * (f32)Display_GetRefreshRate()) / 60.0f) > 0.0f) ? 0.5f : -0.5f)),
        (s32)(((10.0f * (f32)Display_GetRefreshRate()) / 60.0f) + ((((10.0f * (f32)Display_GetRefreshRate()) / 60.0f) > 0.0f) ? 0.5f : -0.5f)),
        (s32)(((5.0f * (f32)Display_GetRefreshRate()) / 60.0f) + ((((5.0f * (f32)Display_GetRefreshRate()) / 60.0f) > 0.0f) ? 0.5f : -0.5f)),
        (s32)(((7.0f * (f32)Display_GetRefreshRate()) / 60.0f) + ((((7.0f * (f32)Display_GetRefreshRate()) / 60.0f) > 0.0f) ? 0.5f : -0.5f)));
    D_88701E00->error_flash = 0;
}

void Util_Free(s32 arg0);
s32 Display_IsFrameReady(void);
void func_887009A0(void) {
    Util_Free((s32) D_88701E00);
    if (Display_IsFrameReady() == 0) {
        do {

        } while (Display_IsFrameReady() == 0);
    }
    main_pool_pop_state(0x4E414D45);
}

void func_887009F0(void) {
    D_88701E00->keyboard_column = US_JP(0, 14);
    D_88701E00->keyboard_row = US_JP(D_88701E00->keyboard_rows, 9);
}

#ifdef VERSION_JP
/* Put a sound mark on the previous kana, or fill empty positions with spaces and insert. */
void func_88700A10(u16 character) {
    s8 i;
#ifdef VERSION_JP
    u16 previous;
#endif
    if (character == 0x212B) {
        if (D_88701E00->cursor != 0) {
#ifdef VERSION_JP
            previous = D_88701E00->characters[D_88701E00->cursor - 1];
#endif
            for (i = 0; i < 40; i++) {
#ifdef VERSION_JP
                if (previous == D_jp_88701B80[i]) {
#else
                if (D_88701E00->characters[D_88701E00->cursor - 1] == D_jp_88701B80[i]) {
#endif
                    Audio_PlayCue(D_88701E00->insert_sound);
                    D_88701E00->characters[D_88701E00->cursor - 1]++;
                    break;
                }
            }
        }
    } else if (character == 0x212C) {
        if (D_88701E00->cursor != 0) {
#ifdef VERSION_JP
            previous = D_88701E00->characters[D_88701E00->cursor - 1];
#endif
            for (i = 0; i < 10; i++) {
#ifdef VERSION_JP
                if (previous == D_jp_88701BD0[i]) {
#else
                if (D_88701E00->characters[D_88701E00->cursor - 1] == D_jp_88701BD0[i]) {
#endif
                    Audio_PlayCue(D_88701E00->insert_sound);
                    D_88701E00->characters[D_88701E00->cursor - 1] += 2;
                    break;
                }
            }
        }
    } else if (D_88701E00->characters[D_88701E00->capacity - 1] != 0 || D_88701E00->cursor == D_88701E00->capacity) {
        Audio_PlayCue(D_88701E00->invalid_sound);
        D_88701E00->error_flash = 2;
    } else {
        Audio_PlayCue(D_88701E00->insert_sound);
        for (i = 0; i < D_88701E00->cursor; i++) {
            if (D_88701E00->characters[i] == 0) {
                D_88701E00->characters[i] = 0xA1A1;
            }
        }
        for (i = D_88701E00->capacity - 1; i > D_88701E00->cursor; i--) {
            D_88701E00->characters[i] = D_88701E00->characters[i - 1];
        }
        D_88701E00->characters[D_88701E00->cursor] = character;
        D_88701E00->cursor++;
        if (D_88701E00->cursor == D_88701E00->capacity) {
            func_887009F0();
        }
    }
}
#else
/* Fill empty positions before the cursor with spaces, then insert. */
void func_88700A10(u16 character) {
    s8 i;
    if (D_88701E00->characters[D_88701E00->capacity - 1] != 0 || D_88701E00->cursor == D_88701E00->capacity) {
        Audio_PlayCue(D_88701E00->invalid_sound);
        D_88701E00->error_flash = 2;
    } else {
        Audio_PlayCue(D_88701E00->insert_sound);
        for (i = 0; i < D_88701E00->cursor; i++) {
            if (D_88701E00->characters[i] == 0) {
                D_88701E00->characters[i] = 32;
            }
        }
        for (i = D_88701E00->capacity - 1; i > D_88701E00->cursor; i--) {
            D_88701E00->characters[i] = D_88701E00->characters[i - 1];
        }
        D_88701E00->characters[D_88701E00->cursor] = character;
        D_88701E00->cursor++;
        if (D_88701E00->cursor == D_88701E00->capacity) {
            func_887009F0();
        }
    }
}
#endif

/* Delete the nonempty character immediately before the cursor. */
void func_88700B58(void) {
    u8 i;
    if (D_88701E00->cursor == 0 || D_88701E00->characters[D_88701E00->cursor - 1] == 0) {
        Audio_PlayCue(D_88701E00->invalid_sound);
    } else {
        Audio_PlayCue(D_88701E00->delete_sound);
        for (i = D_88701E00->cursor - 1; i < D_88701E00->capacity - 1; i++) {
            D_88701E00->characters[i] = D_88701E00->characters[i + 1];
        }
        D_88701E00->characters[D_88701E00->capacity - 1] = 0;
        D_88701E00->cursor--;
    }
}

/* Encode nonzero character codes high byte first; wrap modes 0 and 1 every 16 characters. */
void func_88700C34(void) {
    u8 i;
    u16 *character;
    u8 *output;
    output = D_88701E00->output;
    i = 0;
    character = D_88701E00->characters;
    for (; i < D_88701E00->capacity; i++, character++) {
        if (*character == 0) {
            break;
        }
        switch (D_88701E00->mode) {
        case 0:
        case 1:
            if (i != 0 && (i & 15) == 0) {
                *output = 10;
                output++;
            }
            break;
        }
        if ((s32)*character >= 256) {
            *output = ((s32)*character >> 8) & 0xFF;
            output++;
        }
        *output++ = *character & 0xFF;
    }
    *output = 0;
}

/* mkdraft:func_88700CE4 begin */



void func_88700CE4(void) {
#ifdef VERSION_JP
    u16 character;
#endif
    s16 previous_position[2];
    s16 old_cursor;
    s32 next_cursor;
    s32 mode;
    s32 pressed;
    s32 repeat;
    u32 callback;

    // D_80087200 points at a ControllerState record; its 0x08 field is buttonsPressed and its
    // 0x0C field is buttonsRepeat. Both are read raw because only those two words of the record
    // are used here.
    //@include/controller.h
    pressed = *(u16 *) ((u8 *)D_80087200 + 8);
    if (pressed & 0x8000) {
#ifdef VERSION_JP
        if (D_88701E00->keyboard_row == 9) {
            if (D_88701E00->keyboard_column >= 10) {
                if (D_88701E00->characters[0] == 0) {
                    Audio_PlayCue(D_88701E00->delete_sound);
                } else {
                    Audio_PlayCue(D_88701E00->confirm_sound);
                }
                func_88700C34();
                callback = D_88701E00->unk_08;
                if (callback != 0) {
                    ((void (*)(void)) callback)();
                }
            } else {
                func_88700B58();
            }
        } else {
            character = D_jp_88701A70[D_88701E00->keyboard_row][D_88701E00->keyboard_column];
            // R adds a voiced sound mark (the next code), L a semi-voiced one.
            if (*(u16 *) ((u8 *)D_80087200 + 6) & 0x10) {
                if ((character >= 0xA4AB && character < 0xA4C9) || (character >= 0xA4CF && character < 0xA4DC) ||
                    (character >= 0xA5AB && character < 0xA5C9) || (character >= 0xA5CF && character < 0xA5DC)) {
                    character += 1;
                }
            } else if (*(u16 *) ((u8 *)D_80087200 + 6) & 0x20) {
                if ((character >= 0xA4CF && character < 0xA4DC) || (character >= 0xA5CF && character < 0xA5DC)) {
                    character += 2;
                }
            }
            func_88700A10(character);
        }
#else
        if (D_88701E00->keyboard_row == D_88701E00->keyboard_rows) {
            if (D_88701E00->keyboard_column < 5) {
                if (D_88701E00->characters[0] == 0) {
                    Audio_PlayCue(D_88701E00->delete_sound);
                } else {
                    Audio_PlayCue(D_88701E00->confirm_sound);
                }
                func_88700C34();
                callback = D_88701E00->unk_08;
                if (callback != 0) {
                    ((void (*)(void)) callback)();
                }
            } else {
                func_88700B58();
            }
        } else {
            func_88700A10(D_88701E00->keyboard[D_88701E00->keyboard_column + D_88701E00->keyboard_row * 15]);
        }
#endif
    } else {
        if (pressed & 0x1000) {
            Audio_PlayCue(D_88701E00->insert_sound);
            func_887009F0();
            return;
        }
        if (pressed & 0x4000) {
            if (D_88701E00->characters[0] == 0) {
                mode = D_88701E00->mode;
                if ((mode == 0) || (mode == 1)) {
                    Audio_PlayCue(D_88701E00->invalid_sound);
                    return;
                }
                Audio_PlayCue(D_88701E00->delete_sound);
                func_88700C34();
                callback = D_88701E00->unk_08;
                if (callback != 0) {
                    ((void (*)(void)) callback)();
                }
            } else {
                func_88700B58();
            }
        } else {
            repeat = *(u16 *) ((u8 *)D_80087200 + 0xC);
            if (repeat & 2) {
                old_cursor = D_88701E00->cursor;
                if (old_cursor != 0) {
                    D_88701E00->cursor = old_cursor - 1;
                    Audio_PlayCue(0x42);
                }
            } else if (repeat & 1) {
                if (D_88701E00->cursor != D_88701E00->capacity) {
                    D_88701E00->cursor = D_88701E00->cursor + 1;
                    Audio_PlayCue(0x42);
                }
            } else if (repeat & 8) {
                mode = D_88701E00->mode;
                if ((mode == 0) || (mode == 1)) {
                    if ((D_88701E00->cursor != D_88701E00->capacity) && ((D_88701E00->cursor / 16) != 0)) {
                        D_88701E00->cursor = D_88701E00->cursor - 0x10;
                        Audio_PlayCue(0x42);
                    }
                }
            } else if (repeat & 4) {
                mode = D_88701E00->mode;
                if ((mode == 0) || (mode == 1)) {
                    next_cursor = D_88701E00->cursor + 0x10;
                    if (next_cursor < (s32) D_88701E00->capacity) {
                        D_88701E00->cursor = next_cursor;
                        Audio_PlayCue(0x42);
                    }
                }
            } else {
                // Two s16 slots: index 0 is the keyboard column, index 1 the keyboard row. They
                // hold the position from before this frame's D-pad handling so the move sound
                // plays only when the keyboard position actually changed.
                previous_position[0] = D_88701E00->keyboard_column;
                previous_position[1] = D_88701E00->keyboard_row;
                repeat = *(u16 *) ((u8 *)D_80087200 + 0xC);
#ifdef VERSION_JP
                if (repeat & 0x200) {
                    if (D_88701E00->keyboard_row == 9) {
                        if (D_88701E00->keyboard_column >= 10) {
                            D_88701E00->keyboard_column = 9;
                        }
                    } else {
                        D_88701E00->keyboard_column--;
                        if (D_88701E00->keyboard_column < 0) {
                            D_88701E00->keyboard_column = 14;
                        }
                    }
                } else if (repeat & 0x100) {
                    if (D_88701E00->keyboard_row == 9) {
                        if (D_88701E00->keyboard_column < 10) {
                            D_88701E00->keyboard_column = 10;
                        }
                    } else {
                        D_88701E00->keyboard_column++;
                        if (D_88701E00->keyboard_column >= 15) {
                            D_88701E00->keyboard_column = 0;
                        }
                    }
                }
                repeat = *(u16 *) ((u8 *)D_80087200 + 0xC);
                if (repeat & 0x800) {
                    D_88701E00->keyboard_row--;
                    if (D_88701E00->keyboard_row < 0) {
                        if (D_88701E00->keyboard_column >= 5) {
                            D_88701E00->keyboard_row = 9;
                        } else {
                            D_88701E00->keyboard_row = 8;
                        }
                    }
                } else if (repeat & 0x400) {
                    D_88701E00->keyboard_row++;
                    if ((D_88701E00->keyboard_row >= 9) &&
                       ((D_88701E00->keyboard_column < 5) || (D_88701E00->keyboard_row >= 10))) {
                        D_88701E00->keyboard_row = 0;
                    }
                }
#else
                if (repeat & 0x200) {
                    if (D_88701E00->keyboard_row == D_88701E00->keyboard_rows) {
                        if (D_88701E00->keyboard_column >= 5) {
                            D_88701E00->keyboard_column = 4;
                        }
                    } else {
                        D_88701E00->keyboard_column--;
                        if (D_88701E00->keyboard_column < 0) {
                            D_88701E00->keyboard_column = 14;
                        }
                    }
                } else if (repeat & 0x100) {
                    if (D_88701E00->keyboard_row == D_88701E00->keyboard_rows) {
                        if (D_88701E00->keyboard_column < 5) {
                            D_88701E00->keyboard_column = 5;
                        }
                    } else {
                        D_88701E00->keyboard_column++;
                        if (D_88701E00->keyboard_column >= 15) {
                            D_88701E00->keyboard_column = 0;
                        }
                    }
                }
                repeat = *(u16 *) ((u8 *)D_80087200 + 0xC);
                if (repeat & 0x800) {
                    D_88701E00->keyboard_row--;
                    if (D_88701E00->keyboard_row < 0) {
                        if (D_88701E00->keyboard_column < 13) {
                            D_88701E00->keyboard_row = D_88701E00->keyboard_rows;
                        } else {
                            D_88701E00->keyboard_row = D_88701E00->keyboard_rows - 1;
                        }
                    }
                } else if (repeat & 0x400) {
                    D_88701E00->keyboard_row++;
                    {
                        s32 rows = (s32) D_88701E00->keyboard_rows;
                        if ((D_88701E00->keyboard_row >= rows) &&
                           ((D_88701E00->keyboard_column >= 13) || (D_88701E00->keyboard_row > rows))) {
                            D_88701E00->keyboard_row = 0;
                        }
                    }
                }
#endif
                if ((previous_position[0] != *(s16 *) ((u8 *) D_88701E00 + 0x58)) ||
                   (previous_position[1] != *(s16 *) ((u8 *) D_88701E00 + 0x5A))) {
                    Audio_PlayCue(D_88701E00->unk_78);
                }
            }
        }
    }
}
/* mkdraft:func_88700CE4 end */

s16 func_8870118C(s16 arg0) {
    return (s16) ((*(s16 *)((u8 *)(D_88701E00) + (0xC))) + (arg0 * 0x16) + ((arg0 / US_JP(13, 5)) * 0xC) + US_JP(0x17, 0x11));
}

s16 func_887011E8(s16 arg0)
{
#ifdef VERSION_JP
  return (s16) (*((s16 *) (((u8 *) D_88701E00) + 0xE)) + (arg0 * 0x16) + ((arg0 / 4) * 4) + 0x69);
#else
  return (s16) ((((*((s16 *) (((u8 *) D_88701E00) + 0xE))) + (*((s16 *) (((u8 *) D_88701E00) + 0x5C)))) + (arg0 * 0x16)) + ((arg0 / 5) * 4));
#endif
}

#ifdef VERSION_JP
void func_88701240(void) {
    u8 pad[16];  // FAKE: the function has no 16-byte object of its own; the local only
                 // widens the frame from 0x58 to retail's 0x68 while texture stays at 0x54.
    u16 *texture;
    u16 *character;
    s16 x;
    s16 y;
    s16 width;
    u8 i;
    u8 row;
    s32 mode;

    texture = (u16 *) ResourceManager_GetTexture(0x1D, 0);
    gSPDisplayList(D_800D0510++, D_80094DE0);
#ifndef VERSION_JP
    if (D_88701E00->mode == 0) {
    }  // FAKE: empty branch. Its presence alone puts x in s3 and y in s1; without it
       // the color assignment of the whole function shifts.
#endif
    x = D_88701E00->panel_x + 0xB;
    y = D_88701E00->panel_y + 0x21;
    for (i = 0; i < 2; i++, y++) {
        gDPPipeSync(D_800D0510++);
        if (i == 0) {
            gDPSetFillColor(D_800D0510++, 0x10001);
        } else {
            gDPSetFillColor(D_800D0510++, -1);
        }
        gDPFillRectangle(D_800D0510++, x, y, x + 0x167, y);
    }
    Font_ResetDrawState();
    Font_SetActive(4, 1);
    switch (D_88701E00->mode) {
    case 2:
        mode = 1;
        break;
    case 3:
        mode = 2;
        break;
    default:
        mode = 0;
        break;
    }
    Font_DrawAlignedText(D_88701E00->panel_x + 0xB, D_88701E00->panel_y + 0xB, 0, Text_GetString(0x24, mode));
    Font_DrawAlignedText(D_88701E00->panel_x + 0x138, D_88701E00->panel_y + 0x13A, 1, Text_GetString(0x24, 3));
    Font_DrawAlignedText(D_88701E00->panel_x + 0xBE, D_88701E00->panel_y + 0x13A, 1, Text_GetString(0x24, 4));
    Font_SetEnvColor(0xFF, 0xFF, 0, 0xFF);
    Font_DrawAlignedText(D_88701E00->panel_x + 0x35, D_88701E00->panel_y + 0x13A, 0, Text_GetString(0x24, 5));
    Font_SetEnvColor(0xFF, 0xFF, 0xFF, 0xFF);
    for (row = 0; row < 9; row++) {
        for (i = 0; i < 15; i++) {
            Font_DrawChar(func_8870118C(i), func_887011E8(row), D_jp_88701A70[row][i]);
        }
    }
    Font_SetActive(8, 2);
    y = D_88701E00->entry_y;
    character = D_88701E00->characters;
    x = D_88701E00->entry_x;
    for (i = 0; i < D_88701E00->capacity; i++, character++, x += 0x14) {
        if ((D_88701E00->mode == 0 || D_88701E00->mode == 1) && i != 0 && (i & 0xF) == 0) {
            x = D_88701E00->entry_x;
            y += 0x1A;
        }
        if (*character == 0) {
            Font_DrawChar(x + 3, y, 0xA1A6);
        } else {
            Font_DrawChar(x, y, *character);
        }
    }
    Font_EndDraw();
    gSPDisplayList(D_800D0510++, D_80094E38);
    gDPSetEnvColor(D_800D0510++, 0xFF, 0xFF, 0, 0xFF);
    Texture_Draw(D_88701E00->panel_x + 0x11, D_88701E00->panel_y + 0x13A,
                  ResourceManager_GetTexture(0x2F, 0), 0, 0);
    gDPPipeSync(D_800D0510++);
    gDPSetEnvColor(D_800D0510++, 0xFF, 0xFF, 0, func_88700080(&D_88701E00->pulse));
    Texture_LoadBlock((u8 *) texture);
    GfxRect_DrawTextured(D_88701E00->panel_x + 0x23, D_88701E00->panel_y + 0x145,
                         texture[0], texture[1], 0, 0, 0x400, 0x400, 0);
    if (D_88701E00->cursor != D_88701E00->capacity) {
        if (D_88701E00->mode != 2 && D_88701E00->mode != 3) {
            x = D_88701E00->entry_x + (D_88701E00->cursor % 16) * 0x14 + 1;
            y = D_88701E00->entry_y + (D_88701E00->cursor / 16) * 0x1A + 0x12;
        } else {
            x = D_88701E00->entry_x + D_88701E00->cursor * 0x14 + 1;
            y = D_88701E00->entry_y + 0x12;
        }
        GfxRect_DrawTextured(x, y, texture[0], texture[1], 0, 0, 0x400, 0x400, 0);
    }
    if (D_88701E00->cursor == D_88701E00->capacity || D_88701E00->error_flash != 0) {
        if (D_88701E00->mode != 2 && D_88701E00->mode != 3) {
            x = D_88701E00->entry_x + 0x140;
            y = D_88701E00->entry_y + (D_88701E00->capacity / 16) * 0x1A - 0x17;
        } else {
            x = D_88701E00->entry_x + D_88701E00->capacity * 0x14;
            y = D_88701E00->entry_y + 3;
        }
        if (D_88701E00->error_flash) {
            D_88701E00->error_flash--;
            gDPPipeSync(D_800D0510++);
            gDPSetEnvColor(D_800D0510++, 0xFF, 0xFF, 0, 0xFF);
        }
        {
            Gfx *_g = (Gfx *) D_800D0510++;
            // w0 and w1 stay on one source line: as1 orders their two sw/or groups by
            // .loc line, and splitting the statements swaps the two sw instructions.
            // The x addend is written x - (0 - texture[1]) because uopt folds a
            // subtracted negation back into addu while keeping x as the left operand,
            // which is the retail encoding; a direct + emits the lhu result first.
            _g->words.w0 = _SHIFTL(0xE5, 24, 8) | _SHIFTL((y + ((u16 *) texture)[0]) * 4, 0, 12) | _SHIFTL((x - (0 - ((u16 *) texture)[1])) * 4, 12, 12);             _g->words.w1 = _SHIFTL(0, 24, 3) | _SHIFTL(x * 4, 12, 12) | _SHIFTL(y * 4, 0, 12);
            gImmp1(D_800D0510++, G_RDPHALF_1, (_SHIFTL(0, 16, 16) | _SHIFTL(0, 0, 16)));
            gImmp1(D_800D0510++, G_RDPHALF_2, (_SHIFTL(0x400, 16, 16) | _SHIFTL(0x400, 0, 16)));
        }
    }
    if (D_88701E00->keyboard_row == 9) {
        if (D_88701E00->keyboard_column >= 10) {
            width = Font_MeasureString(4, 1, Text_GetString(0x24, 3));
            Ui_DrawGoldCorners(D_88701E00->panel_x - (width >> 1) + 0x130,
                          D_88701E00->panel_y + 0x132, width + 0x10, 0x20);
            return;
        }
        width = Font_MeasureString(4, 1, Text_GetString(0x24, 4));
        Ui_DrawGoldCorners(D_88701E00->panel_x - (width >> 1) + 0xB6,
                      D_88701E00->panel_y + 0x132, width + 0x10, 0x20);
        return;
    }
    Ui_DrawGoldCorners(func_8870118C(D_88701E00->keyboard_column) - 8,
                  func_887011E8(D_88701E00->keyboard_row) - 8, 0x20, 0x20);
}
#else
void func_88701240(void) {
    u8 pad[16];  // FAKE: the function has no 16-byte object of its own; the local only
                 // widens the frame from 0x58 to retail's 0x68 while texture stays at 0x54.
    u16 *texture;
    u16 *character;
    s16 x;
    s16 y;
    s16 width;
    u8 i;
    u8 row;
    s32 mode;

    texture = (u16 *) ResourceManager_GetTexture(0x1D, 0);
    gSPDisplayList(D_800D0510++, D_80094DE0);
    if (D_88701E00->mode == 0) {
    }  // FAKE: empty branch. Its presence alone puts x in s3 and y in s1; without it
       // the color assignment of the whole function shifts.
    x = D_88701E00->panel_x + 0xB;
    y = D_88701E00->panel_y + 0x21;
    for (i = 0; i < 2; i++, y++) {
        gDPPipeSync(D_800D0510++);
        if (i == 0) {
            gDPSetFillColor(D_800D0510++, 0x10001);
        } else {
            gDPSetFillColor(D_800D0510++, -1);
        }
        gDPFillRectangle(D_800D0510++, x, y, x + 0x167, y);
    }
    Font_ResetDrawState();
    Font_SetActive(4, 1);
    switch (D_88701E00->mode) {
    case 2:
        mode = 1;
        break;
    case 3:
        mode = 2;
        break;
    default:
        mode = 0;
        break;
    }
    Font_DrawAlignedText(D_88701E00->panel_x + 0xB, D_88701E00->panel_y + 0xB, 0, Text_GetString(0x24, mode));
    Font_DrawAlignedText(D_88701E00->panel_x + 0x4B, D_88701E00->slide_offset + D_88701E00->panel_y, 1, Text_GetString(0x24, 3));
    Font_DrawAlignedText(D_88701E00->panel_x + 0xB9, D_88701E00->slide_offset + D_88701E00->panel_y, 1, Text_GetString(0x24, 4));
    Font_SetEnvColor(0xFF, 0xFF, 0, 0xFF);
    Font_DrawAlignedText(D_88701E00->panel_x + 0x166, D_88701E00->slide_offset + D_88701E00->panel_y, 2, Text_GetString(0x24, 5));
    Font_SetEnvColor(0xFF, 0xFF, 0xFF, 0xFF);
    for (row = 0; row < D_88701E00->keyboard_rows; row++) {
        for (i = 0; i < 15; i++) {
            func_88700020(func_8870118C(i), func_887011E8(row), D_88701E00->keyboard[row * 15 + i]);
        }
    }
    Font_SetActive(8, 2);
    y = D_88701E00->entry_y;
    character = D_88701E00->characters;
    x = D_88701E00->entry_x;
    for (i = 0; i < D_88701E00->capacity; i++, character++, x += 0x14) {
        if ((D_88701E00->mode == 0 || D_88701E00->mode == 1) && i != 0 && (i & 0xF) == 0) {
            x = D_88701E00->entry_x;
            y += 0x1A;
        }
        if (*character == 0) {
            func_88700020(x, y, 0xB7);
        } else {
            func_88700020(x, y, *character);
        }
    }
    Font_EndDraw();
    gSPDisplayList(D_800D0510++, D_80094E38);
    gDPSetEnvColor(D_800D0510++, 0xFF, 0xFF, 0, 0xFF);
    Texture_Draw(D_88701E00->label_x + D_88701E00->panel_x, D_88701E00->slide_offset + D_88701E00->panel_y,
                  ResourceManager_GetTexture(0x2F, 0), 0, 0);
    gDPPipeSync(D_800D0510++);
    gDPSetEnvColor(D_800D0510++, 0xFF, 0xFF, 0, func_88700080(&D_88701E00->pulse));
    Texture_LoadBlock((u8 *) texture);
    GfxRect_DrawTextured(D_88701E00->indicator_x + D_88701E00->panel_x,
                         D_88701E00->slide_offset + D_88701E00->panel_y + 0xB,
                         texture[0], texture[1], 0, 0, 0x400, 0x400, 0);
    if (D_88701E00->cursor != D_88701E00->capacity) {
        if (D_88701E00->mode != 2 && D_88701E00->mode != 3) {
            x = D_88701E00->entry_x + (D_88701E00->cursor % 16) * 0x14 + 1;
            y = D_88701E00->entry_y + (D_88701E00->cursor / 16) * 0x1A + 0x12;
        } else {
            x = D_88701E00->entry_x + D_88701E00->cursor * 0x14 + 1;
            y = D_88701E00->entry_y + 0x12;
        }
        GfxRect_DrawTextured(x, y, texture[0], texture[1], 0, 0, 0x400, 0x400, 0);
    }
    if (D_88701E00->cursor == D_88701E00->capacity || D_88701E00->error_flash != 0) {
        if (D_88701E00->mode != 2 && D_88701E00->mode != 3) {
            x = D_88701E00->entry_x + 0x140;
            y = D_88701E00->entry_y + (D_88701E00->capacity / 16) * 0x1A - 0x17;
        } else {
            x = D_88701E00->entry_x + D_88701E00->capacity * 0x14;
            y = D_88701E00->entry_y + 3;
        }
        if (D_88701E00->error_flash) {
            D_88701E00->error_flash--;
            gDPPipeSync(D_800D0510++);
            gDPSetEnvColor(D_800D0510++, 0xFF, 0xFF, 0, 0xFF);
        }
        {
            Gfx *_g = (Gfx *) D_800D0510++;
            // w0 and w1 stay on one source line: as1 orders their two sw/or groups by
            // .loc line, and splitting the statements swaps the two sw instructions.
            // The x addend is written x - (0 - texture[1]) because uopt folds a
            // subtracted negation back into addu while keeping x as the left operand,
            // which is the retail encoding; a direct + emits the lhu result first.
            _g->words.w0 = _SHIFTL(0xE5, 24, 8) | _SHIFTL((y + ((u16 *) texture)[0]) * 4, 0, 12) | _SHIFTL((x - (0 - ((u16 *) texture)[1])) * 4, 12, 12);             _g->words.w1 = _SHIFTL(0, 24, 3) | _SHIFTL(x * 4, 12, 12) | _SHIFTL(y * 4, 0, 12);
            gImmp1(D_800D0510++, G_RDPHALF_1, (_SHIFTL(0, 16, 16) | _SHIFTL(0, 0, 16)));
            gImmp1(D_800D0510++, G_RDPHALF_2, (_SHIFTL(0x400, 16, 16) | _SHIFTL(0x400, 0, 16)));
        }
    }
    if (D_88701E00->keyboard_row == D_88701E00->keyboard_rows) {
        if (D_88701E00->keyboard_column < 5) {
            width = Font_MeasureString(4, 1, Text_GetString(0x24, 3));
            Ui_DrawGoldCorners(D_88701E00->panel_x - (width >> 1) + 0x43,
                          D_88701E00->slide_offset + D_88701E00->panel_y - 8, width + 0x10, 0x20);
            return;
        }
        width = Font_MeasureString(4, 1, Text_GetString(0x24, 4));
        Ui_DrawGoldCorners(D_88701E00->panel_x - (width >> 1) + 0xB1,
                      D_88701E00->slide_offset + D_88701E00->panel_y - 8, width + 0x10, 0x20);
        return;
    }
    Ui_DrawGoldCorners(func_8870118C(D_88701E00->keyboard_column) - 8,
                  func_887011E8(D_88701E00->keyboard_row) - 8, 0x20, 0x20);
}
#endif
