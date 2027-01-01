#include "global.h"
#include "fragment7.h"
#include "47580.h"
#include "8470.h"
#include "615D0.h"
#include "4CC20.h"
#include "3280.h"
#include "fragments/minigame_shared_math/fragment3.h"
#include "517E0.h"
#include "71E10.h"
#include "3A00.h"
#include "78D0.h"
#include "641E0.h"
#include "audio_cue_dispatch.h"
#include "44E70.h"
#include "4AC10.h"
#include "C180.h"
#include "4F800.h"
#include "4EE50.h"
#include "65820.h"
#include "fragments/menu_widget_library/fragment11.h"
#include "26850.h"
#include "4420.h"

#pragma GLOBAL_ASM("asm/us/nonmatchings/fragments/mobile_stadium/fragment7_BA250/D_8300F950.s")
#pragma GLOBAL_ASM("asm/us/nonmatchings/fragments/mobile_stadium/fragment7_BA250/D_8300F954.s")


void func_83000020(s32 arg0) { struct State { u8 pad[US_JP(0x4E038, 0x4DBA0)]; u8 f0; u8 f1; u8 pad2[2]; f32 f2; }; struct State *p0 = (struct State *)(u32)arg0; struct State *p1 = (struct State *)(u32)arg0; p0->f1 = 0; p1->f0 = p1->f1; p0->f2 = 0.0f; }

s32 func_83000058(void *arg0) { struct Record { u8 pad[0x1D]; u8 value; u8 tail[US_JP(0x3A, 0x36)]; }; s32 best = 0; s32 count = 0; s32 i; s32 j; s32 k; struct Record *p = (struct Record *)arg0; while (count < 6) { if (p->pad[0] == 0) break; best += p->value; count++; p++; } for (i = 0; i < count; i++) for (j = i + 1; j < count; j++) for (k = j + 1; k < count; k++) { struct Record *q = (struct Record *)arg0; s32 sum = q[i].value + q[j].value + q[k].value; if (best >= sum) best = sum; } return best; }

extern void _bzero(void *, s32);
void func_8300021C(s32 arg0) {
    _bzero((u8 *)(u32)arg0 + US_JP(0x3FF18, 0x3FA80), 8);
    _bzero((u8 *)(u32)arg0 + US_JP(0x3FF20, 0x3FA88), 8);
    *(s32 *)((u8 *)(u32)arg0 + US_JP(0x3FF28, 0x3FA90)) = 0;
}

/* mkdraft:func_83000274 begin */
// Team validation. Fills the 8 bytes at arg0: +0 the arg1 pointer, +4 a status
// byte, +5 a seen mask, +6 a same-species conflict mask, +7 an out-of-range
// level mask. arg1 carries a flags word at +0x40 (bit31 makes the level sum
// stand in for func_83000058, bit29 enables the same-species scan, bit30 the
// duplicate scan), the accepted level window at +0x36/+0x37, a u16 level cap at
// +0x38, and the species bit array at +0x14 read by BitArray_Test. arg2 is the
// six-record team, stride 0x58: +0 species, +1 item, +0x1D level, +0x1E flags
// bit0.
//
// Byte-identical to the retail object: try_candidate scores 0 and the full ROM
// gate prints "pokestadiumgs-us.z64: OK".
//
// The flags word is read as a shift followed by a sign test, not as a mask. That
// is the spelling func_800714E8 in the sibling team-rules file uses for the same
// word: (flags << 1) >> 31 gates its duplicate scan and (flags << 2) >> 31 its
// item scan, with Rules_AllowsDuplicateSpecies/Rules_AllowsDuplicateItems as the two accessors. The mask
// forms ((flags & 0x20000000) == 0, (flags & 0x40000000) == 0) reach the same
// branch but let IDO reuse a temp, and the t0..t9 round-robin then runs one step
// behind the retail allocation for every later instruction.
//@{src/71E10.c}


s32 func_83000274(void *arg0, void *arg1, void *arg2)
{
  struct
  {
    s32 total;  // level sum of the non-empty records, read as st.total
    s32 a;      // never read: the three reserve words size this slot so total
    s32 b;      // lands at 0x40(sp), the accumulator address the retail object
    s32 c;      // uses
  } st;
  s32 n;
  s32 i;
  s32 j;
  s32 conflict;
  s32 duplicate;
  s32 best;
  u32 *new_var;
  u8 *record;
  u8 *other;
  st.total = 0;
  _bzero(arg0, 8);
  *((void **) arg0) = arg1;
  record = arg2;
  n = 0;
  while (n < 6)
  {
    if ((*((u8 *) record)) == 0)
    {
      break;
    }
    st.total += *((u8 *) (record + 0x1D));
    record += US_JP(0x58, 0x54);
    n++;
  }

  if (n == 0)
  {
    *((u8 *) (((u8 *) arg0) + 4)) = 1;
    return 0;
  }
  if ((((*((u32 *) (((u8 *) arg1) + 0x40))) >> 31) == 0) && (n < 6))
  {
    *((u8 *) (((u8 *) arg0) + 4)) = 2;
    return 0;
  }
  // bit29 gates the same-species scan.
  if ((((*((u32 *) (((u8 *) arg1) + 0x40))) << 2) >> 31) == 0)
  {
    conflict = 0;
    for (i = 0; i < n; i++)
    {
      record = ((u8 *) arg2) + (i * US_JP(0x58, 0x54));
      if ((*((u8 *) (record + 1))) == 0)
      {
        continue;
      }
      if (func_81601EAC(*((u8 *) (record + 1)), *((u8 *) record)) == 0)
      {
        continue;
      }
      for (j = i + 1; j < n; j++)
      {
        other = ((u8 *) arg2) + (j * US_JP(0x58, 0x54));
        if ((*((u8 *) (other + 1))) == 0)
        {
          continue;
        }
        if (func_81601EAC(*((u8 *) (other + 1)), *((u8 *) other)) == 0)
        {
          continue;
        }
        if ((*((u8 *) (record + 1))) == (*((u8 *) (other + 1))))
        {
          *((u8 *) (((u8 *) arg0) + 6)) |= (1 << i) | (1 << j);
          conflict = 1;
        }
      }

    }

    if (conflict)
    {
      *((u8 *) (((u8 *) arg0) + 4)) = 7;
    }
  }
  // bit30 gates the duplicate-species scan.
  if ((((*((u32 *) (((u8 *) arg1) + 0x40))) << 1) >> 31) == 0)
  {
    duplicate = 0;
    for (i = 0; i < n; i++)
    {
      for (j = i + 1; j < n; j++)
      {
        if ((*(((u8 *) arg2) + (i * US_JP(0x58, 0x54)))) == (*((u8 *) (((u8 *) arg2) + (j * US_JP(0x58, 0x54))))))
        {
          *((u8 *) (((u8 *) arg0) + 5)) |= (1 << i) | (1 << j);
          duplicate = 1;
        }
      }

    }

    if (duplicate)
    {
      *((u8 *) (((u8 *) arg0) + 4)) = 6;
    }
  }
  for (i = 0; i < n; i++)
  {
    if (((*((u8 *) ((((u8 *) arg2) + (i * US_JP(0x58, 0x54))) + 0x1D))) < (*((u8 *) (((u8 *) arg1) + 0x36)))) || ((*((u8 *) (((u8 *) arg1) + 0x37))) < (*((u8 *) ((((u8 *) arg2) + (i * US_JP(0x58, 0x54))) + 0x1D)))))
    {
      *((u8 *) (((u8 *) arg0) + 4)) = 3;
      *((u8 *) (((u8 *) arg0) + 7)) |= 1 << i;
    }
  }

  for (i = 0; i < n; i++)
  {
    if (BitArray_Test((s32) (((u8 *) arg1) + 0x14), (*((u8 *) (((u8 *) arg2) + (i * US_JP(0x58, 0x54))))) - 1) == 0)
    {
      *((u8 *) (((u8 *) arg0) + 4)) = 4;
      *((u8 *) (((u8 *) arg0) + 5)) |= 1 << i;
    }
  }

  for (i = 0; i < n; i++)
  {
    record = ((u8 *) arg2) + (i * US_JP(0x58, 0x54));
    if ((((*((u8 *) (record + 0x1E))) & 1) != 0) || ((*((u8 *) record)) >= 0xFC))
    {
      *((u8 *) (((u8 *) arg0) + 4)) = 4;
      *((u8 *) (((u8 *) arg0) + 5)) |= 1 << i;
    }
  }

  // The same flags word, re-read for its bit31.
  new_var = (u32 *) (((u8 *) arg1) + 0x40);
  if ((*((u8 *) (((u8 *) arg0) + 4))) != 0)
  {
    return 0;
  }
  if (((*new_var) >> 31) != 0)
  {
    best = st.total;
  }
  else
  {
    best = func_83000058(arg2);
  }
  if ((*((u16 *) (((u8 *) arg1) + 0x38))) < best)
  {
    *((u8 *) (((u8 *) arg0) + 7)) |= 0x3F;
    *((u8 *) (((u8 *) arg0) + 4)) = 5;
    return 0;
  }
  return (*((u8 *) (((u8 *) arg0) + 4))) == 0;
}
/* mkdraft:func_83000274 end */

extern void func_8300021C(s32 arg0);
extern s32 func_83000274(void *, void *, void *);
void func_830009D8(s32 arg0, void *arg1, void *arg2) {
    typedef struct {
        void *ptr;
        u8 status;
        u8 pad5[3];
    } SubState;
    typedef struct {
        u8 pad_00[US_JP(0x3FB60, 0x3F6E0)];
        u8 unk_3FB60[US_JP(0x3B8, 0x3A0)];
        SubState unk_3FF18;
        SubState unk_3FF20;
        s32 unk_3FF28;
    } State;
    State *state = (State *)(u32)arg0;
    SubState *sp20;
    s32 pad[5];

    func_8300021C(arg0);
    sp20 = &state->unk_3FF18;
    func_83000274(sp20, arg1, state->unk_3FB60);
    if (arg2 != NULL) {
        func_83000274(&state->unk_3FF20, arg1, (u8 *)arg2 + 0x10);
    }
    func_8004C594(1, *(u16 *)((u8 *)arg1 + 0x38));
    if (sp20->status != 0) {
        state->unk_3FF28 = 2;
    }
    if (arg2 != NULL) {
        if (state->unk_3FF20.status != 0) {
            state->unk_3FF28 = 2;
        }
    }
}

s32 Fragment7_ClassifyHeldItem(u8 item) {
    u8 effect;
    switch (item) {
    case 146:
    case 152:
        return 3;
    case 30:
    case 35:
    case 105:
    case 118:
    case 163:
        return 5;
    case 78:
    case 79:
    case 80:
    case 83:
    case 84:
    case 173:
        return 1;
    case 91:
    case 94:
    case 106:
        return 0;
    default:
        effect = Item_GetEffect(item);
        if (effect == 0) return 0;
        if (effect >= 50 && effect < 67) return 4;
        if (effect < 17) return 2;
        return 3;
    }
}

extern s32 Fragment7_ClassifyHeldItem(u8);
s32 func_83000BC0(u8 arg0, u8 arg1) {
    s32 result = Fragment7_ClassifyHeldItem(arg0);
    u8 value = result;
    if (result < 5) return value != 0;
    if (arg1 == 0x19 && arg0 == 0xA3) return 1;
    if (arg1 == 0x71 && arg0 == 0x1E) return 1;
    if (arg1 == 0x68 && arg0 == 0x76) return 1;
    if (arg1 == 0x69 && arg0 == 0x76) return 1;
    if (arg1 == 0x53 && arg0 == 0x69) return 1;
    if (arg1 == 0x84 && arg0 == 0x23) return 1;
    return 0;
}

typedef struct { u8 bytes[68]; } Fragment7RuleRecord;
typedef struct {
    u8 unk_00000[US_JP(0x3A06D, 0x39E2D)];
    u8 saved_count;
    u8 unk_3A06E[2];
    Fragment7RuleRecord saved[8];
    u8 unk_3A290[US_JP(0x3FB60, 0x3F6E0) - US_JP(0x3A290, 0x3A050)];
    u8 entries[6][US_JP(88, 84)];
    u8 unk_3FD70[4];
    Fragment7RuleRecord fixed[4];
    u8 unk_3FE84[US_JP(0x3FED0, 0x3FA38) - US_JP(0x3FE84, 0x3F9EC)];
    s32 fixed_status[4];
    s32 saved_status[8];
} Fragment7RuleCheckState;
void Fragment7_RefreshCollectionCompatibility(Fragment7RuleCheckState *state, Fragment7RuleDeck *other) {
    s32 i;
    Fragment7CheckResult check;
    for (i = 0; i < 4; i++) {
        state->fixed_status[i] = func_83000274(&check, &state->fixed[i], state->entries);
        if (other != 0) {
            state->fixed_status[i] = state->fixed_status[i] && func_83000274(&check, &state->fixed[i], other->entries);
        }
    }
    for (i = 0; i < state->saved_count; i++) {
        state->saved_status[i] = func_83000274(&check, &state->saved[i], state->entries);
        if (other != 0) {
            state->saved_status[i] = state->saved_status[i] && func_83000274(&check, &state->saved[i], other->entries);
        }
    }
    for (; i < 8; i++) {
        state->saved_status[i] = 0;
    }
}

void func_83000E38(void) {
}

extern u8 *Icon_LoadForPokemon(u8 *, s32, u8 *);
void func_83000E40(s32 arg0, s32 arg1)
{
  struct Record { u8 data[0x3C]; };
  struct Group { u8 pad[US_JP(0x28, 0x20)]; struct Record records[6]; u8 tail[0x4C]; };
  struct Slot { u8 data[0xC80]; };
  struct State { u8 pad[US_JP(0x3FF38, 0x3FAA0)]; struct Slot slots[6]; };
  u8 buffer[US_JP(0x64, 0x60)];
  struct Group *a;
  struct State *b;
 a = (struct Group *)(u32)arg0; b = (struct State *)(u32)arg1; arg0 = 0; do { arg1 = 0; do { func_80051830(buffer, &a->records[arg1]);
      Icon_LoadForPokemon(&b->slots[arg1], 0, buffer);
      arg1++;
    } while (arg1 < 6);
    arg0++;
    a++;
    b = (struct State *)((u8 *)b + 0x4B00);
  } while (arg0 != 2);
}

void func_83000F04(s32 arg0, s32 arg1, s32 arg2)
{
    struct Source { u8 pad[0x10]; u8 data[US_JP(0x48, 0x44)]; };
    struct Slot { u8 data[0xC80]; };
    struct State { u8 pad[US_JP(0x3FF38, 0x3FAA0)]; struct Slot slots[6]; };
    struct Source *p;
    struct State *q;
    q = (struct State *)((u32)arg1); arg2 = 0; p = (struct Source *)((u32)arg0); do {
        if (p->data[0] > 0) {
            Icon_LoadForPokemon(&q->slots[arg2], 0, p->data);
        }
        arg2++;
        p++;
    } while (arg2 < 6);
}

extern void func_83000F04(s32, s32, s32);
extern void Fragment7_RefreshCollectionCompatibility(Fragment7RuleCheckState *, Fragment7RuleDeck *);
void func_83000F98(s32 arg0, s32 arg1, s32 arg2) {
    func_83000F04(arg1, arg0, arg2);
    if (arg2 != 0) {
        Fragment7_RefreshCollectionCompatibility(arg0, arg1);
    } else {
        _bzero((u8 *)(u32)arg0 + US_JP(0x3FF20, 0x3FA88), 8);
    }
}

extern u8 *ResourceManager_LoadTrainerImage(u8 *, s32, s32);
void Fragment7_LoadTeamVisualResources(Fragment7TeamVisualState *state) {
    s32 bank;
    s32 row;
    s32 part;
    Fragment7TeamRecordPart *parts;
    Fragment7TeamVisualBank *team;

    for (bank = 0; bank < 2; bank++) {
        team = &state->teams[bank];
        for (row = 0; row < 6 && row < team->count; row++) {
            parts = team->records[row].parts;
            for (part = 0; part < 2; part++) {
                ResourceManager_LoadTrainerImage(state->visuals[bank][row][part].bytes,
                    parts[part].resource,
                    parts[part].entry);
            }
        }
    }
}

extern u8 func_8005D8CC(s32);
extern void GbSave_GetTrainerIdAndName(s32, void *);
void Fragment7_LoadControllerDeck(Fragment7DeckReadState *state) {
    s32 count;
    s32 loaded;
    s32 controller;
    u8 *handle;
    Fragment7DeckEntry entry;
    Fragment7DeckVisual *visual;

    controller = state->controller;
    count = 0;
    loaded = 0;
    handle = 0;
    if (controller >= 0 && controller < 4 && func_8005D8CC(controller) == 0) {
        handle = Deck_Open(0x20, state->controller, 0, 0);
    }
    if (handle != 0) {
        while (count < 6 && Deck_ReadEntries((u8 *)&entry, 1, handle) != 0) {
            Pokemon_HealFully((u8 *)&entry);
            if ((entry.flags & 1) == 0 && entry.species > 0 && entry.species < 252) {
#ifdef VERSION_JP
                *(Fragment7DeckEntry *)((s32)state + count * sizeof(Fragment7DeckEntry) + US_JP(0x3FB60, 0x3F6E0)) = entry; count++;
#else
                *(Fragment7DeckEntry *)((s32)state + count * sizeof(Fragment7DeckEntry) + US_JP(0x3FB60, 0x3F6E0)) = entry;
                count++;
#endif
            }
        }
        loaded = count;
        Deck_Close(handle);
    }
    for (; count < 6; count++) {
        state->entries[count].species = 0;
    }
    if (state->panel_open != 0 && loaded > 0) {
#ifdef VERSION_JP
        u8 *record = (u8 *)state->entries; visual = state->visuals; do {
#else
        u8 *record = (u8 *)state->entries, *end =
            (u8 *)(loaded * sizeof(Fragment7DeckVisual) + (u32)state + US_JP(0x49538, 0x490A0));
        visual = state->visuals;
        do {
#endif
            Icon_LoadForPokemon(visual->bytes, 0, record);
            visual++;
            record += sizeof(Fragment7DeckEntry);
#ifdef VERSION_JP
        } while ((u8 *)visual != (u8 *)(loaded * sizeof(Fragment7DeckVisual) + (u32)state + 0x490A0));
#else
        } while ((u8 *)visual != end);
#endif
    }
    if (controller >= 0 && controller < 4) {
        GbSave_GetTrainerIdAndName(controller, state->identity);
    } else {
        _bzero(state->identity, 16);
    }
}

extern void WidgetTexture_TileViewport(void *, s32, s32, s32);
void func_8300136C(s32 arg0, s32 arg1, s32 arg2) {
    WidgetTexture_TileViewport(D_8300F84C, 0x6E, 0x8C, 0xD2);
  }

extern Fragment7TextRecord D_8300BEBC;
extern u8 D_8300BE3C[], D_8300BE5C[], D_8300BE7C[], D_8300BE9C[];
extern f32 func_818055E0(void *, u8 *);
extern void WidgetTexture_DrawRecord(u8 *, u8 *, f32, s32);
extern void WidgetText_DrawRecordWithSetup(void *, void *, f32, s32);
extern void func_81800020(f32, f32, f32, f32, s32, s32, f32, f32);
void Fragment7_DrawModeHeader(s32 definition, u8 *state, Vec2s *origin) {
    Gfx *command;
    f32 weight;
    Fragment7TextRecord record;
    weight = func_818055E0((void *)definition, state);
    record = D_8300BEBC;
    switch (state[31]) {
    case 9:
        record.entry = 60;
        break;
    case 2:
    case 10:
    case 11:
    case 12:
    case 13:
        record.entry = state[62] < 2 ? 23 : 24;
        break;
    case 3:
    case 16:
    case 17:
    case 18:
    case 19:
        record.entry = state[63] < 2 ? 28 : 29;
        break;
    case 6:
        if (state[61] == 1) {
            record.entry = state[62] < 2 ? 23 : 24;
        } else {
            record.entry = state[63] < 2 ? 28 : 29;
        }
        break;
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
        record.entry = 30;
        break;
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
        record.entry = 31;
        break;
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
    case 41:
    case 42:
        record.entry = 32;
        break;
    case 0:
    case 1:
        break;
    }
    WidgetTexture_DrawRecord(D_8300BE3C, (u8 *)origin, 1.0f, 0);
    WidgetTexture_DrawRecord(D_8300BE5C, (u8 *)origin, 1.0f, 0);
    command = D_800D0510++;
    gSPDisplayList(command, D_80094E38);
    gDPSetEnvColor(D_800D0510++, 0, 0, 0, 80);
    func_81800020(origin->x + 158, origin->y + 6, 379.0f, 44.0f, 0, 0, 0.0f, 1.0f);
    gDPSetRenderMode(D_800D0510++, 0x0F0A7008, 0);
    gDPSetEnvColor(D_800D0510++, 255, 255, 255, 255);
    func_81800020(origin->x + 152, origin->y, 379.0f, 44.0f, 0, 0, 0.0f, 1.0f);
    WidgetTexture_DrawRecord(D_8300BE7C, (u8 *)origin, 1.0f, 0);
    WidgetTexture_DrawRecord(D_8300BE9C, (u8 *)origin, 1.0f, 0);
    WidgetText_DrawRecordWithSetup(&record, origin, weight, 0);
}

void func_830016BC(void *arg0, s32 arg1) { u8 *p = (u8 *)arg0; s32 *status; if (arg1 == -1) { p[0x1E] = 0x23; Audio_PlayCue(3); } else if (arg1 > 0) { if (arg1 < (s32)p[US_JP(0x39E49, 0x39C09)] + 1) { if (p[0x46] == 1) { status = (s32 *)(p + US_JP(0x4E040, 0x4DBA8)); *status = func_8300AED8(p + US_JP(0x3A06C, 0x39E2C)); status = (s32 *)(p + US_JP(0x4E040, 0x4DBA8)); if (*status != 0) p[0x1E] = 0x28; else p[0x1E] = 0x29; Audio_PlayCue(0x90); } } else { Audio_PlayCue(5); } } }

void func_83001788(void *arg0, s32 arg1) {
    s32 temp_v0;
    s32 temp_v0_2;
    if (arg1 == -1) {
        *(u8 *)((u8 *)arg0 + 0x1E) = 0x23;
        *(u8 *)((u8 *)arg0 + 0x52) = 0;
        Audio_PlayCue(3);
        return;
    }
    if (arg1 > 0) {
        if (arg1 < ((s32)*(u8 *)((u8 *)(u32)arg0 + US_JP(0x3A06D, 0x39E2D)) + 1)) {
            temp_v0 = *(u8 *)((u8 *)arg0 + 0x46);
            switch (temp_v0) {
            case 1:
                *(u8 *)((u8 *)arg0 + 0x1E) = 0x29;
                Audio_PlayCue(0x90);
                return;
            case 3:
                temp_v0_2 = *(u8 *)((u8 *)arg0 + 0x52);
                if (temp_v0_2 == 0) {
                    *(u8 *)((u8 *)arg0 + 0x52) = (u8)arg1;
                    Audio_PlayCue(0x90);
                    return;
                }
                Fragment7_SwapRuleRecords((u8 *)(u32)arg0 + US_JP(0x3A06C, 0x39E2C), temp_v0_2 - 1, arg1 - 1);
                *(u8 *)((u8 *)arg0 + 0x52) = 0;
                *(u8 *)((u8 *)arg0 + 0x1E) = 0x23;
                Audio_PlayCue(0x44);
                return;
            case 4:
                *(u8 *)((u8 *)arg0 + 0x1E) = 0x29;
                Audio_PlayCue(0x90);
                return;
            }
        } else {
            Audio_PlayCue(5);
        }
    }
}

extern void WidgetResources_DrawRecords(s32, s32, s32);
extern void func_830043F0(void *, void *, void *, Vec2s *, f32, s32);
extern void func_81800C18(s32, s32, s32, s32);
extern void func_818006FC(s32, s32, s32, f32);
void Fragment7_DrawSavedRecordList(u8 *records, s32 x, s32 y, f32 weight) {
    s32 i;

    func_818006FC(x + 13, y + 37, 188, weight);
    Font_ResetDrawState();
    Font_SetActive(8, 1);
    Font_SetEnvColor(255, 255, 255, (s32)(255.0f * weight));
    for (i = 0; i < records[1]; i++) {
        Font_Printf(x + 23, y + 45 + i * 26, (char *)(records + 4 + i * 68));
    }
    Font_EndDraw();
    gSPDisplayList(D_800D0510++, D_80094D90);
    for (i = 0; i < records[0] - 1; i++) {
        Gfx_FillRectRgb((s16)(x + 23), (s16)(y + 67 + i * 26), 172, 1, 70, 120, 70);
    }
}

extern Fragment7ListRect D_8300C0F4;
extern Fragment7ListRect D_8300C0FC;
extern void func_81801854(void *, void *, void *);
extern void WidgetResources_DrawSelection(s32, s32, s32);
void Fragment7_DrawFirstRecordListPanel(s32 definition, void *memory, Vec2s *origin) {
    u8 *state = memory;
    f32 weight;
    Fragment7ListRect rect;

    weight = func_818055E0((void *)definition, state);
    WidgetResources_DrawRecords(definition, (s32)state, (s32)origin);
    if (weight > 0.01f) {
        Fragment7_DrawSavedRecordList(state + US_JP(0x39E48, 0x39C08), origin->x, origin->y, weight);
    }
    rect = D_8300C0F4;
    if (state[70] == 1 && (state[31] == 40 || state[31] == 41)) {
        rect = *(Fragment7ListRect *)(D_8300C01C + state[76] * 24 - 18);
    }
    if (weight > 0.99f && rect.width > 0) {
        func_81801854(&rect, &rect, origin);
        Ui_DrawSelectionCorners(rect.x, rect.y, rect.width, rect.height, 150, 150, 90, 0);
    }
    WidgetResources_DrawSelection(definition, (s32)state, (s32)origin);
}

void Fragment7_DrawSecondRecordListPanel(s32 definition, void *memory, Vec2s *origin) {
    u8 *state = memory;
    f32 weight;
    Fragment7ListRect rect;

    weight = func_818055E0((void *)definition, state);
    WidgetResources_DrawRecords(definition, (s32)state, (s32)origin);
    if (weight > 0.01f) Fragment7_DrawSavedRecordList(state + US_JP(0x3A06C, 0x39E2C), origin->x, origin->y, weight);
    rect = D_8300C0FC;
    if (state[82] > 0) {
        rect = *(Fragment7ListRect *)(D_8300C01C + state[82] * 24 - 18);
    }
    if (state[31] == 41 && state[70] == 4) {
        rect = *(Fragment7ListRect *)(D_8300C01C + state[77] * 24 - 18);
    }
    if (state[31] == 41 && state[70] == 1 && func_8300AED8(state + US_JP(0x3A06C, 0x39E2C))) {
        rect = *(Fragment7ListRect *)(D_8300C01C + state[77] * 24 - 18);
    }
    if (weight > 0.99f && rect.width > 0) {
        func_81801854(&rect, &rect, origin);
        Ui_DrawSelectionCorners(rect.x, rect.y, rect.width, rect.height, 150, 150, 90, 0);
    }
    WidgetResources_DrawSelection(definition, (s32)state, (s32)origin);
}

void func_83001DAC(void *arg0, s32 arg1) { u8 *p = (u8 *)arg0; s32 *status; if (arg1 == -1) { p[0x1E] = 0x14; Audio_PlayCue(3); } else if (arg1 > 0) { if (arg1 < (s32)((u8 *)(u32)arg0)[US_JP(0x3A291, 0x3A051)] + 1) { if (p[0x46] == 1) { status = (s32 *)(p + US_JP(0x4E040, 0x4DBA8)); *status = func_8300B31C((u8 *)(u32)arg0 + US_JP(0x3BDF4, 0x3BB54)); status = (s32 *)((u8 *)(u32)arg0 + US_JP(0x4E040, 0x4DBA8)); if (*status != 0) p[0x1E] = 0x19; else p[0x1E] = 0x1A; Audio_PlayCue(0x90); } } else { Audio_PlayCue(5); } } }

void func_83001E78(void *arg0, s32 arg1) {
    u8 temp_v0;
    s32 temp_v0_2;
    if (arg1 == -1) {
        *(u8 *)((u8 *)arg0 + 0x1E) = 0x14;
        *(u8 *)((u8 *)arg0 + 0x52) = 0;
        Audio_PlayCue(3);
        return;
    }
    if (arg1 > 0) {
        arg1 += *(u8 *)((u8 *)arg0 + 0x57);
        if (arg1 < ((s32)*(u8 *)((u8 *)(u32)arg0 + US_JP(0x3BDF5, 0x3BB55)) + 1)) {
            temp_v0 = *(u8 *)((u8 *)arg0 + 0x46);
            switch (temp_v0) {
            case 1:
                Audio_PlayCue(0x90);
                *(u8 *)((u8 *)arg0 + 0x1E) = 0x1A;
                return;
            case 3:
                temp_v0_2 = *(u8 *)((u8 *)arg0 + 0x52);
                if (temp_v0_2 == 0) {
                    *(u8 *)((u8 *)arg0 + 0x52) = (u8)arg1;
                    Audio_PlayCue(0x90);
                    return;
                }
                Fragment7_SwapTeamRecords((u8 *)(u32)arg0 + US_JP(0x3BDF4, 0x3BB54), arg1 - 1, temp_v0_2 - 1);
                *(u8 *)((u8 *)arg0 + 0x52) = 0;
                *(u8 *)((u8 *)arg0 + 0x1E) = 0x14;
                Audio_PlayCue(0x44);
                return;
            case 4:
                *(u8 *)((u8 *)arg0 + 0x1E) = 0x1A;
                Audio_PlayCue(0x90);
                return;
            }
        } else {
            Audio_PlayCue(5);
        }
    }
}

void func_83001FA4(void *arg0, s32 arg1) {
    u8 temp_v0;
    if (arg1 == -1) {
        *(u8 *)((u8 *)arg0 + 0x1E) = 0x1C;
        Audio_PlayCue(3);
        *(u8 *)((u8 *)arg0 + 0x52) = 0;
        return;
    }
    if (arg1 > 0) {
        if (arg1 < ((s32)*(u8 *)((u8 *)(u32)arg0 + US_JP(0x3EA5D, 0x3E69D)) + 1)) {
            temp_v0 = *(u8 *)((u8 *)arg0 + 0x46);
            switch (temp_v0) {
            case 1:
                *(u8 *)((u8 *)arg0 + 0x1E) = 0x21;
                Audio_PlayCue(0x90);
                return;
            case 3:
                if (*(u8 *)((u8 *)arg0 + 0x52) == 0) {
                    *(u8 *)((u8 *)arg0 + 0x52) = (u8)arg1;
                    Audio_PlayCue(0x90);
                    return;
                }
                Audio_PlayCue(0x44);
                Fragment7_SwapProfileRecords((u8 *)(u32)arg0 + US_JP(0x3EA5C, 0x3E69C), arg1 - 1, (s32)*(u8 *)((u8 *)arg0 + 0x52) - 1);
                *(u8 *)((u8 *)arg0 + 0x52) = 0;
                *(u8 *)((u8 *)arg0 + 0x1E) = 0x1C;
                return;
            case 4:
                *(u8 *)((u8 *)arg0 + 0x1E) = 0x21;
                Audio_PlayCue(0x90);
                return;
            }
        } else {
            Audio_PlayCue(5);
        }
    }
}

extern void func_8180351C(void *);
extern char *WidgetText_GetString(void *);
void func_830020CC(void *arg0, f32 arg1, s32 arg2, s32 arg3, f32 arg4) {
    s32 start = (s32)arg1;
    s32 i;
    u8 *record;
    Font_ResetDrawState();
    for (i = start; i < start + 4; i++) {
        if (i >= ((u8 *)arg0)[1]) break;
        record = (u8 *)arg0 + i * US_JP(0x490, 0x480) + 4;
        func_8180351C(D_8300F86C);
        Font_PrintfAligned(arg2 + 0x7E, (s32)((f32)(arg3 + 0x32) + 71.0f * (i - arg1)), D_8300F86C[0], record + US_JP(0x468, 0x458));
        func_8180351C(D_8300F874);
        Font_PrintfAligned(arg2 + 0x13, (s32)((f32)(arg3 + 0x48) + 71.0f * (i - arg1)), D_8300F874[0], record + US_JP(0xD, 0x8));
        func_8180351C(D_8300F87C);
        Font_PrintfAligned(arg2 + 0xE9, (s32)((f32)(arg3 + 0x48) + 71.0f * (i - arg1)), D_8300F87C[0], record + US_JP(0x1E9, 0x1DC));
        func_8180351C(D_8300F884);
        Font_PrintfAligned(arg2 + 0x7E, (s32)((f32)(arg3 + 0x50) + 71.0f * (i - arg1)), D_8300F884[0], WidgetText_GetString(D_8300F88C));
    }
    Font_EndDraw();
}

extern f32 func_818006B4(void);
extern void func_81805524(void *, void *);
s32 Fragment7_HandleTeamGridScroll(void *definition, Fragment7GridScrollState *state) {
    s32 current;
    s32 target;

    current = state->current;
    target = state->target;
    if (target != current) {
        state->progress += func_818006B4() * 0.125f;
        if (state->progress > 1.0f) {
            state->progress = 0.0f;
            state->current = state->target;
        }
    } else if (current > 0 && ((state->row < 2 && (state->buttons & 0x800)) || (state->buttons & 8))) {
        state->target = target - 1;
        Audio_PlayCue(1);
    } else if (current < 3 && ((state->row >= 3 && (state->buttons & 0x400)) || (state->buttons & 4))) {
        state->target = target + 1;
        Audio_PlayCue(1);
    } else {
        func_81805524(definition, state);
    }
    return 1;
}

extern Rect02424 D_8300C3EC;
extern void func_830020CC(void *, f32, s32, s32, f32);
void func_83002424(s32 arg0, void *arg1, void *arg2) {
    void *state = arg1;
    s32 pad;
    Rect02424 rect;
    f32 alpha;
    alpha = func_818055E0((void *)arg0, (u8 *)arg1);
    WidgetResources_DrawRecords(arg0, (s32)state, (s32)arg2);
    func_818006FC(((s16 *)arg2)[0] + 0xD, ((s16 *)arg2)[1] + 0x25, 0xE2, alpha);
    if (alpha > 0.01f) {
        func_830020CC((u8 *)state + US_JP(0x3A290, 0x3A050), 0.0f, ((s16 *)arg2)[0], ((s16 *)arg2)[1], alpha);
    }
    rect = D_8300C3EC;
    if (((u8 *)state)[0x46] == 1 && (((u8 *)state)[0x1F] == 0x19 || ((u8 *)state)[0x1F] == 0x1A)) {
        rect = *(Rect02424 *)(D_8300C29C + ((u8 *)state)[0x4A] * 0x18 - 0x12);
    }
    if (alpha > 0.99f && rect.w > 0) {
        func_81801854(&rect, &rect, arg2);
        Ui_DrawSelectionCorners(rect.x, rect.y, rect.w, rect.h, 0x96, 0x96, 0x5A, 0);
    }
    WidgetResources_DrawSelection(arg0, (s32)state, (s32)arg2);
}

extern Fragment7ListRect D_8300C3F4;
extern u8 D_8300C2A2[], D_8300C3FC[], D_8300C41C[];
extern void func_81800D70(s32, s32);
extern void func_81801D04(u8 *);
extern void func_818017A8(void);
extern void WidgetResources_DrawSelection(s32, s32, s32);
extern void func_830020CC(void *arg0, f32 arg1, s32 arg2, s32 arg3, f32 arg4);
void Fragment7_DrawSecondTeamListPanel(s32 definition, void *memory, Vec2s *origin) {
    Fragment7SecondTeamPanelState *state = memory;
    f32 weight;
    f32 position;

    weight = func_818055E0((void *)definition, (u8 *)state);
    position = (f32)(state->target_scroll - state->scroll) * state->progress
               + (f32)(u32)state->scroll;
    WidgetResources_DrawRecords(definition, (s32)state, (s32)origin);
    func_818006FC(origin->x + 13, origin->y + 37, 226, weight);
    gSPDisplayList(D_800D0510++, D_80094E38);
    gDPSetEnvColor(D_800D0510++, 0xFF, 0xFF, 0xFF, 255.0f * weight);
    {
        Fragment7ListRect clip;
        s32 selected;
        Fragment7ListRect rect;

        func_81800C18(origin->x + 211, origin->y + 17, 1, state->bank.count);
        func_81800D70(origin->x + 220, origin->y + 17);
        func_81800C18(origin->x + 229, origin->y + 17, 1, state->bank.capacity);
        clip = D_8300C3F4;
        func_81801854(&clip, &clip, origin);
        func_81801D04((u8 *)&clip);
        if (weight > 0.01f) {
            func_830020CC(&state->bank, position, origin->x, origin->y, weight);
        }
        selected = state->selection;
        if (state->mode == 26 && state->operation == 4) {
            selected = state->row + state->scroll;
        }
        if (state->mode == 26 && state->operation == 1 && func_8300B31C(&state->bank)) {
            selected = state->row + state->scroll;
        }
        if (weight > 0.99f && selected >= 0) {
            rect = *(Fragment7ListRect *)D_8300C2A2;
            rect.y = (s16)((f32)rect.y + 71.0f * (((f32)selected - 1.0f) - position));
            func_81801854(&rect, &rect, origin);
            Ui_DrawSelectionCorners(rect.x, rect.y, rect.width, rect.height, 0x96, 0x96, 0x5A, 0);
        }
    }
    func_818017A8();
    WidgetResources_DrawSelection(definition, (s32)state, (s32)origin);
    if (state->scroll > 0) {
        WidgetTexture_DrawRecord(D_8300C3FC, (u8 *)origin, weight, 0);
    }
    if (state->scroll < 3) {
        WidgetTexture_DrawRecord(D_8300C41C, (u8 *)origin, weight, 0);
    }
}

extern void func_81805644(s32, s32, s32);
void Fragment7_DrawRecordSummary(void *definition, u8 *state, Vec2s *origin) {
    void *entry;
    f32 weight;
    s32 alpha;
    Vec2s position;

    weight = func_818055E0(definition, state);
    entry = NULL;
    func_81805644((s32)definition, (s32)state, (s32)origin);
    func_818006FC(origin->x + 13, origin->y + 37, 226, weight);
    if (state[US_JP(0x3D959, 0x3D659)] > 0) {
        entry = state + US_JP(0x3D95C, 0x3D65C);
    }
    if (entry != NULL) {
        Font_ResetDrawState();
        func_8180351C(D_8300F890);
        alpha = (s32)(255.0f * weight);
        Font_SetEnvColor(255, 255, 255, alpha);
        Font_PrintfAligned(origin->x + 126, origin->y + 50, D_8300F890[0], entry);
        Font_EndDraw();
        position = *origin;
        position.x += 95;
        position.y += 76;
        WidgetTexture_DrawRecord(D_8300C43C, &position, weight, 0);
        func_81800C18(origin->x + 114, origin->y + 76, 5, *(u16 *)((u8 *)entry + 12));
    }
}

extern Rect02424 D_8300C45C;


void func_83002ADC(s32 arg0, void *arg1, Vec2s *arg2) {
    s32 pad9;
    u8 *state = arg1;
    s32 padA;
    f32 scale;
    s32 i;
    Vec2s rect2;
    s32 padB;
    Rect02424 rect;

    scale = func_818055E0((void *)arg0, state);
    WidgetResources_DrawRecords(arg0, (s32)state, (s32)arg2);
    func_818017A8();
    func_818006FC(arg2->x + 13, arg2->y + 37, 226, scale);
    if (state[US_JP(0x3EA5D, 0x3E69D)] <= 0) {
        return;
    }
    if (scale > 0.01f) {
        Font_ResetDrawState();
        func_8180351C(&D_8300F898);
        Font_SetEnvColor(255, 255, 255, (s32)(255.0f * scale));
        for (i = 0; i < state[US_JP(0x3EA5D, 0x3E69D)]; i++) {
            Font_PrintfAligned(arg2->x + (i % 2) * 122 + 65, arg2->y + (i / 2) * 53 + 50,
                D_8300F898, state + US_JP(0x3EA60, 0x3E6A0) + i * US_JP(544, 520));
        }
        Font_EndDraw();
        for (i = 0; i < state[US_JP(0x3EA5D, 0x3E69D)]; i++) {
            rect2 = *arg2;
            rect2.x += (i % 2) * 122 + 34;
            rect2.y += (i / 2) * 53 + 76;
            WidgetTexture_DrawRecord(D_8300C43C, (u8 *)&rect2, scale, 0);
            // FAKE: dead block. The doubled reference to one s16 load is what
            // moves the spilled `state + 0x38000` temp from 0x54(sp) to the
            // target's 0x50(sp); a single mention of a field, or two different
            // fields, do not. Differ score without it: 16.
            if ((!arg2->x) && (!arg2->x)) {
            }
        }
        for (i = 0; i < state[US_JP(0x3EA5D, 0x3E69D)]; i++) {
            func_81800C18((i % 2) * 122 + arg2->x + 53, (i / 2) * 53 + arg2->y + 76, 5,
                *(u16 *)(state + US_JP(0x3EA6C, 0x3E6AC) + i * US_JP(544, 520)));
        }
    }
    rect = D_8300C45C;
    if (state[0x52] > 0) {
        rect = *(Rect02424 *)(D_8300C314 + state[0x52] * 24 - ((0, 18)));
    }
    if (state[0x1F] == 33 && state[0x46] == 4) {
        rect = *(Rect02424 *)(D_8300C314 + state[0x50] * 24 - ((0, 18)));
    }
    if (state[0x1F] == 33 && state[0x46] == 1 && func_8300B988(state + US_JP(0x3EA5C, 0x3E69C))) {
        rect = *(Rect02424 *)(D_8300C314 + state[0x50] * 24 - ((0, 18)));
    }
    if (scale > 0.99f && rect.w > 0) {
        func_81801854(&rect, &rect, arg2);
        Ui_DrawSelectionCorners(rect.x, rect.y, rect.w, rect.h, 150, 150, 90, 0);
    }
    WidgetResources_DrawSelection(arg0, (s32)state, (s32)arg2);
}

void func_83002F50(void *arg0, s32 arg1) {
    void *temp_a2;
    u8 temp_v0;

    temp_a2 = arg0;
    if (arg1 == -1) {
        temp_v0 = *(u8 *)((u8 *)arg0 + 0x3F);
        switch (temp_v0) {
        case 1:
            *(u8 *)((u8 *)temp_a2 + 0x1E) = 3;
            Audio_PlayCue(3);
            return;
        case 2:
            *(u8 *)((u8 *)temp_a2 + 0x1E) = 0x10;
            Audio_PlayCue(3);
            return;
        }
    } else if (arg1 > 0) {
        if (*(s32 *)((u8 *)(u32)temp_a2 + (arg1 * 4) + US_JP(0x3FECC, 0x3FA34)) != 0) {
            *(u8 *)((u8 *)temp_a2 + 0x1E) = 0x13;
            Audio_PlayCue(0x8D);
            return;
        }
        Audio_PlayCue(5);
    }
}

extern void WidgetResources_DrawSelection(s32,s32,s32);
void Fragment7_DrawRuleSelectionList(s32 definition, void *memory, void *origin_memory) {
    Vec2s *origin = origin_memory;
    Fragment7RuleDrawState *state = memory;
    f32 weight;
    s32 index;
    s32 alpha;

    weight = func_818055E0((void *)definition, (u8 *)state);
    WidgetResources_DrawRecords(definition, (s32)state, (s32)origin);
    func_818017A8();
    if (weight > 0.01f) {
        Font_ResetDrawState();
        Font_SetActive(4, 1);
        alpha = 255.0f * weight;
        for (index = 0; index < 4; index++) {
            if (state->fixed_status[index] == 0) {
                Font_SetEnvColor(0x96, 0x96, 0x96, alpha);
            } else if (state->selection == index + 1) {
                Font_SetEnvColor(0xFF, 0xFF, 0, alpha);
            } else {
                Font_SetEnvColor(0xFF, 0xFF, 0xFF, alpha);
            }
            Font_Printf(origin->x + 13, origin->y + index * 21 + 10,
                          state->fixed[index].resource_id >= 0 ? Text_GetString(15, state->fixed[index].resource_id)
                                                               : state->fixed[index].text);
        }
        for (index = 0; index < state->saved_count; index++) {
            if (state->saved_status[index] == 0) {
                Font_SetEnvColor(0x96, 0x96, 0x96, alpha);
            } else if (index + 5 == state->selection) {
                Font_SetEnvColor(0xFF, 0xFF, 0, alpha);
            } else {
                Font_SetEnvColor(0xFF, 0xFF, 0xFF, alpha);
            }
            Font_Printf(origin->x + 13, origin->y + index * 21 + 94, state->saved[index].text);
        }
        Font_EndDraw();
        gSPDisplayList(D_800D0510++, D_80094D90);
        for (index = 0; index < 11; index++) {
            Gfx_FillRectRgb((s16)(origin->x + 12), (s16)(origin->y + index * 21 + 28), 136, 1, 0x64, 0x64, 0x64);
        }
    }
    WidgetResources_DrawSelection(definition, (s32)state, (s32)origin);
}

extern s32 func_81804A20(void *);
void func_83003320(void *arg0, void *arg1) {
    struct Record { s32 words[17]; };
    struct State {
        u8 pad0[0x14];
        u16 flags;
        u8 pad16[0x51 - 0x16];
        u8 selection;
        u8 pad52[US_JP(0x3A06D, 0x39E2D) - 0x52];
        u8 count;
        u8 pad3A06E[2];
        struct Record records[1];
        u8 pad3A0B4[US_JP(0x3FD74, 0x3F8DC) - US_JP(0x3A0B4, 0x39E74)];
        struct Record fixed[4];
        struct Record selected;
        s32 state;
        u8 active;
    };
    struct State *p = arg1;
    s32 index = p->selection - 1;
    if (func_81804A20(p) != 0) {
        if (p->flags & 0x10) {
            if (index < 4) {
                p->selected = p->fixed[index];
                p->state = 0x700;
                p->active = 1;
                Audio_PlayCue(0xD2);
                return;
            }
            index -= 4;
            if (index < p->count) {
                p->selected = p->records[index];
                p->state = 0x700;
                p->active = 1;
                Audio_PlayCue(0xD2);
                return;
            }
            Audio_PlayCue(5);
            return;
        }
        func_81805524(arg0, p);
    }
}

extern u8 D_8300BC40[];
extern void func_818011EC(s16, s16, u16, u16, void *);
extern f32 func_818014A8(void);
extern void Icon_Draw(s32, s32, u8 *, s32, s32);
extern u8 D_8300F8A0[], D_8300F8A8[], D_8300CEC0[], D_8300CEE0[], D_8300CF20[], D_8300F82C[];
extern u8 *WidgetTexture_GetDescriptor(void *);
#define ENT(o) (record + j * US_JP(0x58, 0x54))[o]
void func_830034C8(u8 *state, u8 *record, Vec2s *origin, f32 weight) {
    u8 *flags = state + US_JP(0x3FF20, 0x3FA88);
    s32 j;

    if (weight < 0.01) {
        return;
    }
    if (record[0x10] == 0) {
        return;
    }
    Font_ResetDrawState();
    func_8180351C(D_8300F8A0);
    Font_SetEnvColor(255, 255, 255, 255.0f * weight);
    Font_PrintfAligned(origin->x + 121, origin->y + 23, 3, record);
    Font_EndDraw();
    WidgetTexture_DrawRecord(D_8300CEC0, (u8 *)origin, weight, 0);
    func_81800C18(origin->x + 109, origin->y + 51, 5, *(u16 *)(record + 0xC));
    gSPDisplayList(D_800D0510++, D_80094E38);
    gDPSetEnvColor(D_800D0510++, 255, 255, 255, 255.0f * weight);
    func_818011EC(origin->x + 11, origin->y + 15, 56, 56, state + 0x32128);
    gSPDisplayList(D_800D0510++, D_80094F50);
    for (j = 0; j < 6; j++) {
        Vec2s rect;
        rect = *origin;
        if (ENT(0x10) != 0) {
            rect.x += (j % 2) * 82 + 52;
            rect.y += (j / 2) * 59 + 109;
            if (flags[7] & (1 << j)) {
                WidgetTexture_DrawRecord(D_8300CF20, (u8 *)&rect, func_818014A8() * weight, 0);
            } else {
                WidgetTexture_DrawRecord(D_8300CEE0, (u8 *)&rect, weight, 0);
            }
        }
    }
    WidgetTexture_DrawRecord(D_8300BC40, (u8 *)origin, weight, 0);
    gSPDisplayList(D_800D0510++, D_80094E38);
    gDPSetEnvColor(D_800D0510++, 255, 255, 255, 255.0f * weight);
    for (j = 0; j < 6; j++) {
        s32 x0 = (j % 2) * 82 + origin->x + 11;
        s32 y0 = (j / 2) * 59 + origin->y + 83;
        s32 x = (j % 2) * 82 + origin->x + 61;
        s32 y = (j / 2) * 59 + origin->y + 109;
        s32 digits = 3;
        f32 f = weight;
        if (ENT(0x10) != 0) {
            if (ENT(0x2D) < 10) {
                digits = 1;
            } else if (ENT(0x2D) < 100) {
                digits = 2;
            }
            if (flags[5] & (1 << j)) {
                f *= func_818014A8();
            }
            gDPSetEnvColor(D_800D0510++, 255, 255, 255, 255.0f * f);
            Icon_Draw(x0, y0, state + US_JP(0x3FF38, 0x3FAA0) + j * 0xC80, 0, 1);
            if (flags[7] & (1 << j)) {
                gDPSetEnvColor(D_800D0510++, 255, 255, 0, func_818014A8() * (255.0f * weight));
            } else {
                gDPSetEnvColor(D_800D0510++, 255, 255, 255, 255.0f * weight);
            }
            func_81800C18(x, y, digits, ENT(0x2D));
        }
    }
    if (*(u8 **)flags == NULL || ((F7TeamFlagsA *)(*(u8 **)flags + 0x40))->flag) {
        F7DescA *desc;
        desc = (F7DescA *)WidgetTexture_GetDescriptor(D_8300F82C);
        Texture_LoadBlock((u8 *)desc);
        for (j = 0; j < 6; j++) {
            s32 x = (j % 2) * 82 + origin->x + 71;
            s32 y = (j / 2) * 59 + origin->y + 91;
            f32 f = weight;
            if (ENT(0x10) != 0 && ENT(0x11) != 0) {
                if (flags[6] & (1 << j)) {
                    f *= func_818014A8();
                }
                if (desc == 0) {} // FAKE
                if (x == 0) {} // FAKE
                if (func_83000BC0(ENT(0x11), ENT(0x10))) {
                    gDPSetEnvColor(D_800D0510++, 255, 170, 0, 255.0f * f);
                } else {
                    gDPSetEnvColor(D_800D0510++, 130, 130, 130, 255.0f * f);
                }
                func_81800020(x, y, desc->w, desc->h, 0, 0, 1.0f, 1.0f);
            }
        }
    }
    gSPDisplayList(D_800D0510++, D_80094F50);
    Font_ResetDrawState();
    Font_SetEnvColor(255, 255, 255, 255.0f * weight);
    func_8180351C(D_8300F8A8);
    for (j = 0; j < 6; j++) {
        s32 x = (j % 2) * 82 + origin->x + 11;
        s32 y = (j / 2) * 59 + origin->y + 124;
        if (ENT(0x10) != 0) {
            if (flags[5] & (1 << j)) {
                Font_SetEnvColor(255, 255, 0, func_818014A8() * (255.0f * weight));
            } else {
                Font_SetEnvColor(255, 255, 255, 255.0f * weight);
            }
            Font_Printf(x, y, (char *)(record + 0x44 + j * US_JP(0x58, 0x54)));
        }
    }
    Font_EndDraw();
}
#undef ENT

extern u8 D_8300CD00[];
extern u8 D_8300F8B0[], D_8300CEA0[];
extern void func_830034C8(u8 *, u8 *, Vec2s *, f32);
extern void func_818011EC(s16, s16, u16, u16, void *);
void Fragment7_DrawProfileRecordRow(Fragment7ProfileRowDefinition *definition, void *memory, void *origin_memory) {
    Fragment7ProfileDisplayState *state = memory;
    Vec2s *origin = origin_memory;

    s32 row;
    f32 weight;
    Fragment7ProfileDisplayRecord *record;
    weight = func_818055E0(definition, (u8 *)state);
    row = definition - (Fragment7ProfileRowDefinition *)D_8300CD00 + 1;
    record = (Fragment7ProfileDisplayRecord *)((u8 *)state + state->bank * sizeof(Fragment7ProfileDisplayBank) + row * sizeof(Fragment7ProfileDisplayRecord) + US_JP(0x3C638, 0x3C410));
    WidgetResources_DrawRecords((s32)definition, (s32)state, (s32)origin);
    if (row <= state->banks[state->bank - 1].count) {
        if (state->mode < 17) {
            Font_ResetDrawState();
            func_8180351C(D_8300F8B0);
            Font_SetEnvColor(255, 255, 255, (s32)(255.0f * weight));
            Font_PrintfAligned(origin->x + 121, origin->y + 13, 3, record);
            Font_EndDraw();
            WidgetTexture_DrawRecord(D_8300CEA0, (u8 *)origin, weight, 0);
            func_81800C18(origin->x + 104, origin->y + 37, 5, record->trainer_id);
            gSPDisplayList(D_800D0510++, D_80094E38);
            gDPSetEnvColor(D_800D0510++, 255, 255, 255, 255.0f * weight);
            func_818011EC((s16)(origin->x + 11), (s16)(origin->y + 9), 44, 44, (u8 *)state + 0x32128);
            gSPDisplayList(D_800D0510++, D_80094F50);
        } else {
            func_830034C8(state, record, origin, weight);
        }
    }
}

extern void func_81801CB8(u8 *, u8 *, u8 *, s32);
void func_83004218(s32 a,u8 *b,u8 *c){extern u8 *func_818054D0(void *,u8);extern void func_81801CB8(u8 *,u8 *,u8 *,s32);extern u8 D_8300CD00[];extern u8 D_8300F8C0[];struct L{s32 x;s32 y;};struct L l;u8 *p;u8 *q;l.x=0;p=func_818054D0((void *)a,b[0x1C])+0x10;q=func_818054D0((void *)a,b[0x1D])+0x10;if(((a-(s32)D_8300CD00)/0x34)+1==b[0x43]){switch(b[0x1C]){case 0x11:case 0x12:case 0x13:p=D_8300F8C0;break;}switch(b[0x1D]){case 0x11:case 0x12:case 0x13:q=D_8300F8C0;break;}}func_81801CB8(c,p,q,*(s32 *)(b+0x2C));}

u8 D_8300F8D0[8] = { 0x01, 0x6B, 0x00, 0x70, 0x00, 0xB8, 0x01, 0x0F };
extern u8 *func_818054D0(void *, u8);
void func_830042F0(s32 arg0, void *arg1, u8 *arg2) {
    s32 pad;
    u8 *sp24;
    u8 *var_a1;
    u8 *var_a2;
    sp24 = func_818054D0((void *)arg0, *(u8 *)((u8 *)arg1 + 0x1C)) + 0x10;
    var_a1 = sp24;
    var_a2 = func_818054D0((void *)arg0, *(u8 *)((u8 *)arg1 + 0x1D)) + 0x10;
    if ((((arg0 - (s32)D_8300D164) / 0x34) + 1) == *(u8 *)((u8 *)arg1 + 0x40)) {
        switch (*(u8 *)((u8 *)arg1 + 0x1C)) {
        case 0x0B:
        case 0x0C:
            var_a1 = D_8300F8C8;
            break;
        case 0x0D:
            var_a1 = D_8300F8D0;
            break;
        }
        switch (*(u8 *)((u8 *)arg1 + 0x1D)) {
        case 0x0B:
        case 0x0C:
            var_a2 = D_8300F8C8;
            break;
        case 0x0D:
            var_a2 = D_8300F8D0;
            break;
        }
    }
    func_81801CB8(arg2, var_a1, var_a2, *(s32 *)((u8 *)arg1 + 0x2C));
}

/* Text style slot read by func_8180351C (bytes 4-6) and passed by value as its first word. */
extern void Icon_Draw(s32, s32, u8 *, s32, s32);
extern u8 *WidgetTexture_GetDescriptor(void *);
extern u8 D_8300BC40[], D_8300BC80[], D_8300BCC0[];
extern void func_81800C18(s32, s32, s32, s32);
void func_830043F0(void *state, void *team, void *visual, Vec2s *origin, f32 weight, s32 compact) {
    static F7TextSlot D_8300F8D8 = { 3, {0x08,0xFF,0x1A,0x00} };
    static F7TextSlot D_8300F8E0 = { 0, {0x08,0xFF,0x1A,0x00} };
    static F7TextSlot D_8300F8E8 = { 4, {0x08,0xFF,0x1A,0x00} };
    static F7TextSlot D_8300F8F0 = { 0, {0x04,0xFF,0x1A,0x00} };
    s32 i;
    s32 j;

    if (weight < 0.01f) {
        return;
    }
    Font_ResetDrawState();
    Font_SetEnvColor(255, 255, 255, 255.0f * weight);
    func_8180351C(&D_8300F8D8);
    Font_PrintfAligned(origin->x + 213, origin->y + 11, D_8300F8D8.value, (u8 *)team + US_JP(0x468, 0x458));
    func_8180351C(&D_8300F8E0);
    Font_PrintfAligned(origin->x + 73, origin->y + 35, D_8300F8E0.value, (u8 *)team + US_JP(0xD, 0x8));
    func_8180351C(&D_8300F8E8);
    Font_PrintfAligned(origin->x + 352, origin->y + 35, D_8300F8E8.value, (u8 *)team + US_JP(0x1E9, 0x1DC));
    Font_EndDraw();
    gSPDisplayList(D_800D0510++, D_80094E38);
    gDPSetEnvColor(D_800D0510++, 255, 255, 255, 255.0f * weight);
    func_818011EC(origin->x + 11, origin->y + 25, 56, 56, visual);
    func_818011EC(origin->x + 359, origin->y + 25, 56, 56, (u8 *)visual + 0x2008);
    gSPDisplayList(D_800D0510++, D_80094F50);
    WidgetTexture_DrawRecord(D_8300BC40, (u8 *)origin, weight, 0);
    if (compact == 0) {
        return;
    }
    for (i = 0; i < 2; i++) {
        Vec2s rect;
        rect = *origin;
        rect.x += i * 246 + 106;
        rect.y += 88;
        WidgetTexture_DrawRecord(D_8300BCC0, (u8 *)&rect, weight, 0);
        for (j = 0; j < 6; j++) {
            Vec2s rect2;
            rect2 = *origin;
            if (((F7Slot *)team)[i].mons[j].species != 0) {
                rect2.x += (j % 2) * 82 + i * 246 + 11;
                rect2.y += (j / 2) * 59 + 109;
                WidgetTexture_DrawRecord(D_8300BC80, (u8 *)&rect2, weight, 0);
            }
        }
    }
    WidgetTexture_DrawRecord(D_8300BC40, (u8 *)origin, weight, 0);
    gSPDisplayList(D_800D0510++, D_80094E38);
    gDPSetEnvColor(D_800D0510++, 255, 255, 255, 255.0f * weight);
    func_81800C18(origin->x + 125, origin->y + 88, 5, ((F7Slot *)team)[0].u24);
    func_81800C18(origin->x + 371, origin->y + 88, 5, ((F7Slot *)team)[1].u24);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 6; j++) {
            s32 x0 = (j % 2) * 82 + i * 246 + origin->x + 11;
            s32 y0 = (j / 2) * 59 + origin->y + 109;
            s32 x1 = (j % 2) * 82 + i * 246 + origin->x + 61;
            s32 y1 = (j / 2) * 59 + origin->y + 135;
            s32 digits = 3;
            if (((F7Slot *)team)[i].mons[j].species != 0) {
                if (((F7Slot *)team)[i].mons[j].level < 10) {
                    digits = 1;
                } else if (((F7Slot *)team)[i].mons[j].level < 100) {
                    digits = 2;
                }
                Icon_Draw(x0, y0, ((T4B00 *)state)[i].b + j * 0xC80 + US_JP(0x3FF38, 0x3FAA0), 0, 1);
                func_81800C18(x1, y1, digits, ((F7Slot *)team)[i].mons[j].level);
            }
        }
    }
    if (compact == 0) {} // FAKE
    if (((F7TeamFlagsA *)((u8 *)team + US_JP(0x464, 0x454)))->flag) {
        F7DescA *desc;
        desc = (F7DescA *)WidgetTexture_GetDescriptor(D_8300F82C);
        Texture_LoadBlock((u8 *)desc);
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 6; j++) {
                s32 x = (j % 2) * 82 + i * 246 + origin->x + 71;
                s32 y = (j / 2) * 59 + origin->y + 117;
                if (((F7Slot *)team)[i].mons[j].item != 0) {
                    if (func_83000BC0(((F7Slot *)team)[i].mons[j].item, ((F7Slot *)team)[i].mons[j].species)) {
                        gDPSetEnvColor(D_800D0510++, 255, 170, 0, 255.0f * weight);
                    } else {
                        gDPSetEnvColor(D_800D0510++, 130, 130, 130, 255.0f * weight);
                    }
                    func_81800020(x, y, desc->w, desc->h, 0, 0, 1.0f, 1.0f);
                }
            }
        }
    }
    gSPDisplayList(D_800D0510++, D_80094F50);
    {
    u8 buf[0x80];
    Font_ResetDrawState();
    Font_SetEnvColor(255, 255, 255, 255.0f * weight);
    func_8180351C(&D_8300F8F0);
    for (i = 0; i < 2; i++) {
        GbText_DecodeTrainerName(buf, (u8 *)&((F7Slot *)team)[i]);
        Font_Printf(origin->x + i * 246 + 11, origin->y + 87, (char *)buf);
        for (j = 0; j < 6; j++) {
            s32 x = (j % 2) * 82 + i * 246 + origin->x + 11;
            s32 y = (j / 2) * 59 + origin->y + 150;
            GbText_DecodeTrainerName(buf, (u8 *)((F7Slot *)team)[i].mons[j].name);
            Font_Printf(x, y, (char *)buf);
        }
    }
    }
    Font_EndDraw();
}

void Fragment7_DrawTeamListRows(s32 definition, Fragment7TeamRenderState *state, void *origin_memory) {
    Fragment7ListRect *origin = origin_memory;
    s32 compact;
    f32 weight;
    f32 scroll_position;
    f32 row_base;
    f32 visible_row;
    s32 index;
    Fragment7ListRect rect;
    Fragment7TeamRenderBank *bank;
    compact = state->mode_selector >= 11;
    weight = func_818055E0((void *)definition, (u8 *)state);
    scroll_position = (state->target_scroll - state->scroll) * state->scroll_progress + state->scroll;
    index = (s32)scroll_position;
    bank = &state->banks[state->bank - 1];
    WidgetResources_DrawRecords(definition, (s32)state, (s32)origin);
    row_base = (definition - (s32)D_8300D164) / 52;
    visible_row = index;
    visible_row = row_base + visible_row;
    if (state->target_mode >= 11 && state->target_mode < 13 && state->previous_mode >= 11 && state->previous_mode < 13) {
        weight = 1.0f;
    }
    if (weight < 0.01) return;
    for (index = (s32)visible_row; index < visible_row + (compact ? 1 : 2); index++) {
        rect = *origin;
        if (index < bank->count) {
            rect.y = rect.y + 100.0f * (index - row_base - scroll_position);
            func_830043F0(state, bank->records[index], state->visuals[state->bank - 1][index], &rect, weight, compact);
        }
    }
}

extern u8 D_8300BCC0[];
extern u8 D_8300CEE0[];
extern void Icon_Draw(s32, s32, u8 *, s32, s32);
extern u8 *WidgetTexture_GetDescriptor(void *);
#define ENTS ((u8 *)((T1DC *)team + slot))
#define SL ((F7Slot *)team + slot)
#define M (SL->mons[i])
void func_83004FC0(s32 definition, void *memory, Vec2s *origin) {
    static F7TextSlot D_8300F8F8 = { 3, {0x08,0xFF,0x1A,0x00} };
    static F7TextSlot D_8300F900 = { 0, {0x04,0xFF,0x1A,0x00} };
    u8 *state = memory;
    s32 slot;
    u8 *bank;
    F7DescA *desc;
    s32 i;
    u8 *team;
    f32 weight;
    Vec2s rect;
    Vec2s rect2;
    if (i == 0) {} // FAKE

    weight = func_818055E0((void *)definition, state);
    bank = ((T1B64 *)state)[state[0x3E]].b + US_JP(0x3872C, 0x3854C);
    team = ((T490 *)((T490 *)bank)[state[0x40]].b)[state[0x59]].b - US_JP(0x48C, 0x47C);
    slot = state[0x4E] - 1;
    WidgetResources_DrawRecords(definition, (s32)state, (s32)origin);
    if (weight < 0.01) {
        return;
    }
    if (bank[1] < state[0x59] + state[0x40]) {
        return;
    }
    rect = *origin;
    rect.x += 90;
    rect.y += 51;
    WidgetTexture_DrawRecord(D_8300BCC0, (u8 *)&rect, weight, 0);
    for (i = 0; i < 6; i++) {
    if (state == 0) {} // FAKE
        rect2 = *origin;
        if (*((u8 *)SL + US_JP(0x28, 0x20) + i * 0x3C) != 0) { // species, read as raw bytes for the IV shape
            rect2.x += (i % 2) * 82 + 52;
            rect2.y += (i / 2) * 59 + 109;
            WidgetTexture_DrawRecord(D_8300CEE0, (u8 *)&rect2, weight, 0);
        }
    }
    gSPDisplayList(D_800D0510++, D_80094E38);
    gDPSetEnvColor(D_800D0510++, 255, 255, 255, 255.0f * weight);
    func_818011EC(origin->x + 11, origin->y + 15, 56, 56,
                  &((T4010 *)(state + state[0x3E] * 0x18060))[state[0x40]].b[state[0x59] * 0x4010 + slot * 0x2008 - 0x1C010]);
    func_81800C18(origin->x + 109, origin->y + 51, 5, SL->u24);
    for (i = 0; i < 6; i++) {
        s32 x0 = (i % 2) * 82 + origin->x + 11;
        s32 y0 = (i / 2) * 59 + origin->y + 83;
        s32 x = (i % 2) * 82 + origin->x + 61;
        s32 y = (i / 2) * 59 + origin->y + 109;
        s32 digits = 3;
        if (M.species != 0) {
            if (M.level < 10) {
                digits = 1;
            } else if (M.level < 100) {
                digits = 2;
            }
            Icon_Draw(x0, y0, ((T4B00 *)state)[slot].b + i * 0xC80 + US_JP(0x3FF38, 0x3FAA0), 0, 1);
            func_81800C18(x, y, digits, M.level);
        }
    }
    if (((F7TeamFlagsA *)(team + US_JP(0x464, 0x454)))->flag) {
        desc = (F7DescA *)WidgetTexture_GetDescriptor(D_8300F82C);
        Texture_LoadBlock((u8 *)desc);
        for (i = 0; i < 6; i++) {
            s32 x = (i % 2) * 82 + origin->x + 71;
            s32 y = (i / 2) * 59 + origin->y + 91;
            if (M.item != 0) {
                if (func_83000BC0(M.item, M.species)) {
                    gDPSetEnvColor(D_800D0510++, 255, 170, 0, 255.0f * weight);
                } else {
                    gDPSetEnvColor(D_800D0510++, 130, 130, 130, 255.0f * weight);
                }
                func_81800020(x, y, desc->w, desc->h, 0, 0, 1.0f, 1.0f);
            }
        }
        gSPDisplayList(D_800D0510++, D_80094F50);
        {
        char buf[132];
        Font_ResetDrawState();
        Font_SetEnvColor(255, 255, 255, 255.0f * weight);
        GbText_DecodeName(buf, ENTS);
        func_8180351C(&D_8300F8F8);
        Font_PrintfAligned(origin->x + 121, origin->y + 23, D_8300F8F8.value, buf);
        func_8180351C(&D_8300F900);
        for (i = 0; i < 6; i++) {
            s32 x = (i % 2) * 82 + origin->x + 11;
            s32 y = (i / 2) * 59 + origin->y + 124;
            GbText_DecodeName(buf, M.name);
            Font_Printf(x, y, buf);
        }
        }
    }
    Font_EndDraw();
}
#undef M
#undef SL
#undef ENTS


extern f32 func_818014A8(void);
extern u8 D_8300CF20[];
/* Byte `o` of party entry i in the 0x58-stride table at state + 0x38000. */
#define ENTRY(o) (state + 0x38000 + i * US_JP(0x58, 0x54))[o]
void func_83005740(s32 definition, void *memory, Vec2s *origin) {
    s32 pad; // FAKE: frame slot
    static F7TextSlot D_8300F908 = { 3, {0x08,0xFF,0x1A,0x00} };
    static F7TextSlot D_8300F910 = { 0, {0x04,0xFF,0x1A,0x00} };
    u8 *state = memory;
    u8 *flags = state + US_JP(0x3FF18, 0x3FA80);
    F7DescA *desc;
    s32 i;
    f32 weight;
    Vec2s rect;
    Vec2s rect2;

    if (desc == 0) {} // FAKE
    weight = func_818055E0((void *)definition, state);
    WidgetResources_DrawRecords(definition, (s32)state, (s32)origin);
    if (weight < 0.01) {
        return;
    }
    if (state[US_JP(0x3FB60, 0x3F6E0)] == 0) {
        return;
    }
    rect = *origin;
    rect.x += 90;
    rect.y += 51;
    WidgetTexture_DrawRecord(D_8300BCC0, (u8 *)&rect, weight, 0);
    for (i = 0; i < 6; i++) {
        rect2 = *origin;
        if (ENTRY(US_JP(0x7B60, 0x76E0)) != 0) {
            rect2.x += (i % 2) * 82 + 52;
            rect2.y += (i / 2) * 59 + 109;
            if (flags[7] & (1 << i)) {
                WidgetTexture_DrawRecord(D_8300CF20, (u8 *)&rect2, func_818014A8() * weight, 0);
            } else {
                WidgetTexture_DrawRecord(D_8300CEE0, (u8 *)&rect2, weight, 0);
            }
        }
    }
    gSPDisplayList(D_800D0510++, D_80094E38);
    gDPSetEnvColor(D_800D0510++, 255, 255, 255, 255.0f * weight);
    func_818011EC(origin->x + 11, origin->y + 15, 56, 56, state + 0x30120);
    func_81800C18(origin->x + 109, origin->y + 51, 5, *(u16 *)(state + US_JP(0x3FF08, 0x3FA70)));
    for (i = 0; i < 6; i++) {
        s32 x0 = (i % 2) * 82 + origin->x + 11;
        s32 y0 = (i / 2) * 59 + origin->y + 83;
        s32 x = (i % 2) * 82 + origin->x + 61;
        s32 y = (i / 2) * 59 + origin->y + 109;
        s32 pad2; // FAKE: frame slot
        s32 digits = 3;
        f32 f = weight;
        if (ENTRY(US_JP(0x7B60, 0x76E0)) != 0) {
            if (ENTRY(US_JP(0x7B7D, 0x76FD)) < 10) {
                digits = 1;
            } else if (ENTRY(US_JP(0x7B7D, 0x76FD)) < 100) {
                digits = 2;
            }
            if (flags[5] & (1 << i)) {
                f *= func_818014A8();
            }
            gDPSetEnvColor(D_800D0510++, 255, 255, 255, 255.0f * f);
            Icon_Draw(x0, y0, state + US_JP(0x49538, 0x490A0) + i * 0xC80, 0, 1);
            if (flags[7] & (1 << i)) {
                gDPSetEnvColor(D_800D0510++, 255, 255, 0, func_818014A8() * 255.0f * weight);
            } else {
                gDPSetEnvColor(D_800D0510++, 255, 255, 255, 255.0f * weight);
            }
            func_81800C18(x, y, digits, ENTRY(US_JP(0x7B7D, 0x76FD)));
        }
    }
    if (*(u8 **)flags == NULL || ((F7TeamFlagsA *)(*(u8 **)flags + 0x40))->flag) {
        desc = (F7DescA *)WidgetTexture_GetDescriptor(D_8300F82C);
        Texture_LoadBlock((u8 *)desc);
        for (i = 0; i < 6; i++) {
            f32 f = weight;
            s32 x = (i % 2) * 82 + origin->x + 71;
            s32 y = (i / 2) * 59 + origin->y + 91;
            if (ENTRY(US_JP(0x7B61, 0x76E1)) != 0) {
                if (flags[6] & (1 << i)) {
                    f *= func_818014A8();
                }
                if (func_83000BC0(ENTRY(US_JP(0x7B61, 0x76E1)), ENTRY(US_JP(0x7B60, 0x76E0)))) {
                    gDPSetEnvColor(D_800D0510++, 255, 170, 0, 255.0f * f);
                } else {
                    gDPSetEnvColor(D_800D0510++, 130, 130, 130, 255.0f * f);
                }
                func_81800020(x, y, desc->w, desc->h, 0, 0, 1.0f, 1.0f);
            }
        }
    }
    gSPDisplayList(D_800D0510++, D_80094F50);
    Font_ResetDrawState();
    Font_SetEnvColor(255, 255, 255, 255.0f * weight);
    func_8180351C(&D_8300F908);
    Font_PrintfAligned(origin->x + 121, origin->y + 23, D_8300F908.value, state + US_JP(0x3FF0A, 0x3FA72));
    func_8180351C(&D_8300F910);
    if (weight == 0) {} // FAKE
    for (i = 0; i < 6; i++) {
        s32 x = (i % 2) * 82 + origin->x + 11;
        s32 y = (i / 2) * 59 + origin->y + 124;
        if (ENTRY(US_JP(0x7B60, 0x76E0)) != 0) {
            if (flags[5] & (1 << i)) {
                Font_SetEnvColor(255, 255, 0, func_818014A8() * (255.0f * weight));
            } else {
                Font_SetEnvColor(255, 255, 255, 255.0f * weight);
            }
            Font_Printf(x, y, (char *)(state + US_JP(0x3FB94, 0x3F714) + i * US_JP(0x58, 0x54)));
        }
    }
    Font_EndDraw();
}
#undef ENTRY

extern void func_8300021C(s32);
extern void func_830009D8(s32, void *, void *);
void Fragment7_RefreshRecordCompatibility(s32 definition, void *memory) {
    Fragment7RecordComparisonState *state = memory;
    s32 row;
    void *record;

    if (state->mode == 17 || state->selection > state->saved_count + 4) {
        func_8300021C((s32)state);
        return;
    }
    if (state->selection >= 5) {
        record = (u8 *)state + state->selection * 68 + US_JP(0x39F1C, 0x39CDC);
        if (state->bank == 2) {
            row = state->row - 1;
        } else {
            row = 0;
        }
        func_830009D8((s32)state, record,
            (u8 *)state + state->bank * US_JP(4356, 4164) + row * US_JP(544, 520) + US_JP(0x3C858, 0x3C618));
    } else {
        record = (u8 *)state + state->selection * 68 + US_JP(0x3FD30, 0x3F898);
        if (state->bank == 2) {
            row = state->row - 1;
        } else {
            row = 0;
        }
        func_830009D8((s32)state, record,
            (u8 *)state + state->bank * US_JP(4356, 4164) + row * US_JP(544, 520) + US_JP(0x3C858, 0x3C618));
    }
}

extern void WidgetSelection_ResetFlaggedVariant(s32, s32);
void func_83006308(s32 arg0, s32 arg1) {
    WidgetSelection_ResetFlaggedVariant(arg0, arg1);
    Fragment7_LoadControllerDeck(arg1);
}

/* mkdraft:func_83006330 begin */

// Each record category has a source and a target bank; the category in state[0x45]
// picks the pair: 1 = team (0x3A290, 0x3BDF4), 2 = profile (0x3D958, 0x3EA5C),
// 3 = saved record (0x39E48, 0x3A06C). A bank's capacity and count are its first
// two bytes, so the count is at base + 1.


void func_83006330(void *arg0, s32 arg1) {
    u8 *state = arg0;
    s32 *status;

    switch (arg1) {
    case -1:
        state[0x1E] = 4;
        state[0x52] = 0;
        Audio_PlayCue(3);
        break;
    case 1:
        switch (state[0x45]) {
        case 1:
            if (state[US_JP(0x3A291, 0x3A051)] <= 0) {
                state[0x1E] = 21;
                Audio_PlayCue(5);
            } else {
                state[0x1E] = 24;
                Audio_PlayCue(2);
            }
            break;
        case 2:
            if (state[US_JP(0x3D959, 0x3D659)] <= 0) {
                state[0x1E] = 29;
                Audio_PlayCue(5);
            } else {
                status = (s32 *)(state + US_JP(0x4E040, 0x4DBA8));
                *status = func_8300B988(state + US_JP(0x3EA5C, 0x3E69C));
                // FAKE: the repeated assignment forces a reload of the status word;
                // written once, IDO reuses the stored pointer and the score is 340.
                status = (s32 *)(state + US_JP(0x4E040, 0x4DBA8));
                state[0x1E] = *status != 0 ? 32 : 33;
                Audio_PlayCue(2);
            }
            break;
        case 3:
            if (state[US_JP(0x39E49, 0x39C09)] <= 0) {
                state[0x1E] = 36;
                Audio_PlayCue(5);
            } else {
                state[0x1E] = 39;
                Audio_PlayCue(2);
            }
            break;
        }
        break;
    case 2:
        switch (state[0x45]) {
        case 1:
            if (state[US_JP(0x3A291, 0x3A051)] + state[US_JP(0x3BDF5, 0x3BB55)] > 0) {
                state[0x1E] = 22;
                Audio_PlayCue(2);
            } else {
                state[0x1E] = 21;
                Audio_PlayCue(5);
            }
            break;
        case 2:
            if (state[US_JP(0x3D959, 0x3D659)] + state[US_JP(0x3EA5D, 0x3E69D)] > 0) {
                state[0x1E] = 30;
                Audio_PlayCue(2);
            } else {
                state[0x1E] = 29;
                Audio_PlayCue(5);
            }
            break;
        case 3:
            if (state[US_JP(0x39E49, 0x39C09)] + state[US_JP(0x3A06D, 0x39E2D)] > 0) {
                state[0x1E] = 37;
                Audio_PlayCue(2);
            } else {
                state[0x1E] = 36;
                Audio_PlayCue(5);
            }
            break;
        }
        break;
    case 3:
        switch (state[0x45]) {
        case 1:
            if (state[US_JP(0x3BDF5, 0x3BB55)] >= 2) {
                state[0x1E] = 25;
                state[0x52] = 0;
                Audio_PlayCue(2);
            } else {
                state[0x1E] = 21;
                Audio_PlayCue(5);
            }
            break;
        case 2:
            if (state[US_JP(0x3EA5D, 0x3E69D)] >= 2) {
                state[0x1E] = 32;
                state[0x52] = 0;
                Audio_PlayCue(2);
            } else {
                state[0x1E] = 29;
                Audio_PlayCue(5);
            }
            break;
        case 3:
            if (state[US_JP(0x3A06D, 0x39E2D)] >= 2) {
                state[0x1E] = 40;
                state[0x52] = 0;
                Audio_PlayCue(2);
            } else {
                state[0x1E] = 36;
                Audio_PlayCue(5);
            }
            break;
        }
        break;
    case 4:
        switch (state[0x45]) {
        case 1:
            if (state[US_JP(0x3BDF5, 0x3BB55)] > 0) {
                state[0x1E] = 25;
                Audio_PlayCue(2);
            } else {
                state[0x1E] = 21;
                Audio_PlayCue(5);
            }
            break;
        case 2:
            if (state[US_JP(0x3EA5D, 0x3E69D)] > 0) {
                state[0x1E] = 32;
                Audio_PlayCue(2);
            } else {
                state[0x1E] = 29;
                Audio_PlayCue(5);
            }
            break;
        case 3:
            if (state[US_JP(0x3A06D, 0x39E2D)] > 0) {
                state[0x1E] = 40;
                Audio_PlayCue(2);
            } else {
                state[0x1E] = 36;
                Audio_PlayCue(5);
            }
            break;
        }
        break;
    }
}
/* mkdraft:func_83006330 end */

extern Fragment7TextRecord D_8300D4CC;
void func_83006798(s32 definition, u8 *state, s32 origin) {
    f32 weight;
    s32 pad;
    Fragment7TextRecord record;
    F7Head4 (*tab)[4] = (F7Head4 (*)[4])D_8300D4EC;

    weight = func_818055E0((void *)definition, state);
    func_81805644(definition, (s32)state, origin);
    pad = (s32)&D_8300D4CC + state[0] * 0;
    if (state[0x46] > 0 && state[0x46] < 5) {
        state += (s32)D_8300D4EC * 0 + (s32)&record * 0;
        do {
            record = D_8300D4CC;
        } while (record.blend * 0);
        *(F7Head4 *)&record = tab[state[0x45]][state[0x46] - 5];
        switch (state[0x1F]) {
    case 26:
        *(F7Head4 *)&record = tab[state[0x45]][state[0x46] + 19];
        if (state[0x46] == 1 && *(s32 *)(state + US_JP(0x4E040, 0x4DBA8)) != 0) {
            record.entry = 0x53;
        }
        record.blend = 1;
        break;
    case 33:
        *(F7Head4 *)&record = tab[state[0x45]][state[0x46] + 19];
        if (state[0x46] == 1 && *(s32 *)(state + US_JP(0x4E040, 0x4DBA8)) != 0) {
            record.entry = 0x53;
        }
        record.blend = 1;
        break;
    case 41:
        *(F7Head4 *)&record = tab[state[0x45]][state[0x46] + 19];
        if (state[0x46] == 1 && *(s32 *)(state + US_JP(0x4E040, 0x4DBA8)) != 0) {
            record.entry = 0x53;
        }
        record.blend = 1;
        break;
    case 21:
        if (state[0x46] == 1 && !(state[US_JP(0x3A291, 0x3A051)] > 0)) {
            record.entry = 0x33;
        } else {
            *(F7Head4 *)&record = tab[state[0x45]][state[0x46] + 7];
        }
        record.blend = 1;
        break;
    case 29:
        if (state[0x46] == 1 && !(state[US_JP(0x3D959, 0x3D659)] > 0)) {
            record.entry = 0x33;
        } else {
            *(F7Head4 *)&record = tab[state[0x45]][state[0x46] + 7];
        }
        record.blend = 1;
        break;
    case 36:
        if (state[0x46] == 1 && !(state[US_JP(0x39E49, 0x39C09)] > 0)) {
            record.entry = 0x33;
        } else {
            *(F7Head4 *)&record = tab[state[0x45]][state[0x46] + 7];
        }
        record.blend = 1;
        break;
    case 25:
    case 32:
    case 40:
        if (state[0x46] == 1) {
            record.entry = 0x52 + pad * 0;
            record.blend = 1;
        }
        break;
        }
        WidgetText_DrawRecordWithSetup(&record, (void *)origin, weight, 0);
    }
}

extern void func_818042E4(s32 *, s32, s32, f32, s32);

void func_83006AF0(s32 arg0, s32 arg1, s32 arg2) {
    f32 sp24;

    sp24 = func_818055E0((void *)arg0, (u8 *)arg1);
    func_83006798(arg0, (u8 *)arg1, arg2);
    func_818042E4(&D_8300D4B4, arg2, arg1, sp24, 0);
}

extern void func_8300AB58(void *, void *, s32);
extern void Fragment7_RemoveRuleRecord(void *, s32);
extern void func_8300AFD8(void *, void *, s32);
extern void Fragment7_RemoveTeamRecord(void *, s32);
extern void func_8300B410(void *, void *, s32);
extern void Fragment7_RemoveProfileRecord(void *, s32);
void Fragment7_HandleBankTransferActions(void *memory, s32 event) {
    Fragment7BankTransferState *state = memory;
    void *team_record;
    void *destination;
    void *rule_record;

    if (event == -1 || event == 2) {
        Audio_PlayCue(3);
    }
    switch (state->category) {
    case 1:
        state->target_mode = 20;
        if (event == 1) {
            switch (state->operation) {
            case 1:
                if (state->validation_status != 0) {
                    state->target_mode = 27;
                    Audio_PlayCue(68);
                    break;
                }
                team_record = (u8 *)state + state->team_source * US_JP(1168, 1152) + US_JP(0x39E04, 0x39BD4);
                destination = (u8 *)state + US_JP(0x3BDF4, 0x3BB54);
                if (func_8300B31C(destination)) {
                    func_8300AFD8(destination, team_record, state->team_target + state->scroll - 1);
                } else {
                    func_8300AF68(destination, team_record);
                }
                Fragment7_RemoveTeamRecord((u8 *)state + US_JP(0x3A290, 0x3A050), state->team_source - 1);
                Audio_PlayCue(68);
                break;
            case 4:
                Fragment7_RemoveTeamRecord((u8 *)state + US_JP(0x3BDF4, 0x3BB54), state->team_target + state->scroll - 1);
                Audio_PlayCue(67);
                break;
            }
        }
        break;
    case 2:
        state->target_mode = 28;
        if (event == 1) {
            switch (state->operation) {
            case 1:
                destination = (u8 *)state + US_JP(0x3EA5C, 0x3E69C);
                if (state->validation_status != 0) {
                    state->target_mode = 34;
                    Audio_PlayCue(68);
                    break;
                }
                if (func_8300B988(destination)) {
                    func_8300B410(destination, (u8 *)state + US_JP(0x3D95C, 0x3D65C), state->profile_target - 1);
                } else {
                    func_8300B3A8(destination, (u8 *)state + US_JP(0x3D95C, 0x3D65C));
                }
                Fragment7_RemoveProfileRecord((u8 *)state + US_JP(0x3D958, 0x3D658), 0);
                Audio_PlayCue(68);
                break;
            case 4:
                Fragment7_RemoveProfileRecord((u8 *)state + US_JP(0x3EA5C, 0x3E69C), state->profile_target - 1);
                Audio_PlayCue(67);
                break;
            }
        }
        break;
    case 3:
        state->target_mode = 35;
        if (event == 1) {
            switch (state->operation) {
            case 1:
                if (state->validation_status != 0) {
                    state->target_mode = 42;
                    Audio_PlayCue(68);
                    break;
                }
                rule_record = (u8 *)state + state->rule_source * 68 + US_JP(0x39E08, 0x39BC8);
                destination = (u8 *)state + US_JP(0x3A06C, 0x39E2C);
                if (func_8300AED8(destination)) {
                    func_8300AB58(destination, rule_record, state->rule_target - 1);
                } else {
                    func_8300AAD4(destination, rule_record);
                }
                Fragment7_RemoveRuleRecord((u8 *)state + US_JP(0x39E48, 0x39C08), state->rule_source - 1);
                Audio_PlayCue(68);
                break;
            case 4:
                Fragment7_RemoveRuleRecord((u8 *)state + US_JP(0x3A06C, 0x39E2C), state->rule_target - 1);
                Audio_PlayCue(67);
                break;
            }
        }
        break;
    }
}

void func_83006EB0(void *arg0, s32 arg1) {
    u8 temp_v0;

    if ((arg1 == -1) || (arg1 == 1)) {
        Audio_PlayCue(3);
        temp_v0 = (*(u8 *)((u8 *)(arg0) + (0x45)));
        switch (temp_v0) {                          /* irregular */
        case 1:
            (*(s8 *)((u8 *)(arg0) + (0x1E))) = 0x14;
            return;
        case 2:
            (*(s8 *)((u8 *)(arg0) + (0x1E))) = 0x1C;
            return;
        case 3:
            (*(s8 *)((u8 *)(arg0) + (0x1E))) = 0x23;
            break;
        }
    }
}

Pair D_8300F918 = { 0x008D005F, 0x016C0030 };
s8 D_8300F920[4] = { 0 };
u8 D_8300F924[4] = { 0 };
extern u8 * func_818054D0(void *,u8);
void func_83006F30(s32 arg0, void *arg1, u8 *arg2) {
    struct Arg { u8 pad[0x1C]; u8 a; u8 b; u8 pad2[0xE]; s32 c; u8 pad3[0xE]; u8 flag; };
    u8 *sp28;
    Pair sp2C;
    u8 *var_a1; u8 *var_a2;
    struct Arg *p = arg1;
    sp2C = D_8300F918;
    sp28 = func_818054D0((void *)arg0, p->a) + 0x10;
    var_a1 = sp28;
    var_a2 = func_818054D0((void *)arg0, p->b) + 0x10;
    if (p->flag == 1) { if (p->a == 10) var_a1 = (u8 *)&sp2C; if (p->b == 10) var_a2 = (u8 *)&sp2C; }
    func_81801CB8(arg2, var_a1, var_a2, p->c);
}

void func_83006FDC(s32 arg0, s32 arg1, s32 arg2) {
    s32 pad;
    f32 temp_fv0;

    temp_fv0 = func_818055E0((void *)arg0, (u8 *)arg1);
    func_81805644(arg0, arg1, arg2);
    WidgetText_DrawRecordWithSetup(D_8300D908 + ((*(u8 *)((u8 *)(u32)arg1 + 0x3D) << 5) - 0x20), (void *)arg2, temp_fv0, 0);
}


void func_83007044(void *arg0, s32 arg1) {
    switch (arg1) {
        case -1:
            *(u8 *)((u8 *)(u32)arg0 + US_JP(0x3FECD, 0x3FA35)) = 1;
            *(u8 *)((u8 *)(u32)arg0 + 0x1E) = 0;
            Audio_PlayCue(3);
            return;
        case 0:
            return;
        case 1:
            *(u8 *)((u8 *)(u32)arg0 + 0x1E) = 2;
            Audio_PlayCue(0xA3);
            return;
        case 2:
            *(u8 *)((u8 *)(u32)arg0 + 0x1E) = 3;
            Audio_PlayCue(0xA3);
            return;
        case 3:
            *(u8 *)((u8 *)(u32)arg0 + 0x1E) = 4;
            Audio_PlayCue(0xA3);
            return;
        case 4:
            *(u8 *)((u8 *)(u32)arg0 + 0x1E) = 5;
            Audio_PlayCue(0xA3);
            return;
    }
}

void func_83007100(s32 arg0, void *arg1, void *arg2) {
    void *state = arg1;
    func_81805644(arg0, (s32)arg1, (s32)arg2);
    if (((u8 *)state)[0x3D] > 0 && ((u8 *)state)[0x3D] < 5) {
        WidgetText_DrawRecordWithSetup((u8 *)D_8300DBE4 + ((((u8 *)state)[0x3D] << 5) - 0x20), arg2, *(f32 *)((u8 *)state + 0x28), 0);
    }
}

void func_83007160(void *arg0, s32 arg1) {
    u8 *p = arg0;
    s32 a = 10;
    s32 b = 6;
    switch (arg1) { case -1: p[0x1E] = 1; Audio_PlayCue(3); return; case 1: case 2:
        if ((s32)((u8 *)arg0 + arg1 * US_JP(0x1B64, 0x1B04))[US_JP(0x3872D, 0x3854D)] > 0) { p[0x1E] = a; Audio_PlayCue(0xA3); return; }
        p[0x1E] = b; Audio_PlayCue(5); return; }
}

void func_83007218(void *arg0, s32 arg1) {
    u8 *q;
    switch (arg1) {
    case -1:
        ((u8 *)arg0)[0x1E] = 1;
        Audio_PlayCue(3);
        break;
    case 1:
        if ((s32)((u8 *)arg0)[US_JP(0x3D959, 0x3D659)] > 0) {
            ((u8 *)arg0)[0x1E] = 0x11;
            q = (u8 *)arg0 + US_JP(0x3D95C, 0x3D65C);
            Fragment7_RefreshCollectionCompatibility(arg0, q);
            ((u8 *)arg0)[0x43] = 1;
            func_83000F98((s32)arg0, q, 0);
            Audio_PlayCue(0xA3);
        } else {
            ((u8 *)arg0)[0x1E] = 6;
            Audio_PlayCue(5);
        }
        break;
    case 2:
        if ((s32)((u8 *)arg0)[US_JP(0x3EA5D, 0x3E69D)] > 0) {
            ((u8 *)arg0)[0x1E] = 0x10;
            Audio_PlayCue(0xA3);
        } else {
            ((u8 *)arg0)[0x1E] = 6;
            Audio_PlayCue(5);
        }
        break;
    }
}

extern s32 _bcmp(void *, void *, s32);
void func_83007318(void *arg0, s32 arg1) { switch (arg1) { case -1: if (_bcmp((u8 *)(u32)arg0 + US_JP(0x39E48, 0x39C08), (u8 *)(u32)arg0 + 0x34130, US_JP(0x5D18, 0x5AD8)) != 0) { *(u8 *)((u8 *)(u32)arg0 + 0x1E) = 7; Audio_PlayCue(3); return; } *(u8 *)((u8 *)(u32)arg0 + 0x1E) = 1; Audio_PlayCue(3); return; case 1: *(u8 *)((u8 *)(u32)arg0 + 0x1E) = 0x14; Audio_PlayCue(0xA3); return; case 2: *(u8 *)((u8 *)(u32)arg0 + 0x1E) = 0x1C; Audio_PlayCue(0xA3); return; case 3: *(u8 *)((u8 *)(u32)arg0 + 0x1E) = 0x23; Audio_PlayCue(0xA3); return; } }

void func_830073F8(void *arg0, s32 arg1) {
    struct Buffer {
        s32 data[US_JP(0x5D18, 0x5AD8) / 4];
    };
    struct State {
        u8 pad0[0x1E];
        u8 unk1E;
        u8 pad1F[0x34130 - 0x1F];
        struct Buffer buf[2];
    };
    struct State *state = (struct State *)arg0;

    switch (arg1) {
    case -1:
    case 3:
        state->unk1E = 4;
        Audio_PlayCue(3);
        break;
    case 1:
        Audio_PlayCue(0x11);
        Fragment7_LoadTeamVisualResources(state);
        state->unk1E = 8;
        break;
    case 2:
        Audio_PlayCue(0x14);
        state->buf[1] = state->buf[0];
        state->unk1E = 1;
        break;
    }
}

extern void Fragment7_OpenRecordPanel(Fragment7PanelOpenState *, s32);
void func_830074C8(void *arg0, s32 arg1) {
    switch (arg1) {
        case -1:
            *(u8 *)((u8 *)(u32)arg0 + 0x1E) = 1;
            Audio_PlayCue(3);
            return;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            main_pool_pop_state(0x4D535243);
            Fragment7_OpenRecordPanel(arg0, D_8300F7BC[arg1][0]);
            *(u8 *)((u8 *)(u32)arg0 + 0x1E) = 9;
            Audio_PlayCue(0xA3);
            return;
    }
}

void Fragment7_HandleTeamActions(Fragment7TeamActionState *state, s32 selection) {
    Fragment7ActionTeam *team;
    switch (selection) {
    case -1:
        state->mode = 10;
        Audio_PlayCue(3);
        break;
    case 1:
        state->team_pending = 1;
        *state->panel->team = *(state->banks[state->bank - 1].teams + (state->row - 1 + state->scroll));
        state->panel->changed = 1;
        Audio_PlayCue(147);
        break;
    case 2:
        state->mode = 12;
        Audio_PlayCue(2);
        break;
    case 3:
        team = (Fragment7ActionTeam *)((u8 *)state->banks[state->bank - 1].teams + (state->row - 1) * (s32)sizeof(Fragment7ActionTeam) + state->scroll * sizeof(Fragment7ActionTeam));
        state->edit_rule = team->rule;
        state->rule_flags = 0x700;
        state->rule_pending = 1;
        Audio_PlayCue(210);
        break;
    }
}

extern s32 GbSave_GetTrainerId(s32);
extern s32 GbSave_GetPlayerName(s32, s32);
extern void func_80051864(s32, s32);
void Fragment7_BuildControllerTeam(Fragment7ExportTeam *destination, Fragment7ExportSource *source, void *unused_rule) {
    s8 name[11];
    s32 count;
    s32 i;
    s32 controller;
    controller = source->controller;
    if (controller >= 0 && controller < 4) {
        destination->trainer_id = GbSave_GetTrainerId(controller);
        GbText_EncodeString(destination->name, (s8 *)GbSave_GetPlayerName(source->controller, (s32)name));
    } else {
        destination->trainer_id = 0;
        GbText_EncodeString(destination->name, D_8300F920);
    }
    for (count = 0; count < 6; count++) {
        if (source->entries[count].species == 0) {
            break;
        }
    }
    for (i = 0; i < count; i++) {
        func_80051864((s32)&source->entries[i], (s32)&destination->entries[i]);
    }
    for (; i < 6; i++) {
        destination->entries[i].species = 0;
    }
    destination->active = 1;
    destination->flags = 0x40;
    HAL_Strcpy((s8 *)destination->label, Text_GetString(41, 41));
}

void Fragment7_HandleTeamPartActions(void *memory, s32 selection) {
    Fragment7TeamActionState *state = memory;
    Fragment7SwapTeam *team;
    Fragment7ActionRule *rule;
    Fragment7ExportTeam *previous;
    Fragment7ActionTeam *source;
    switch (selection) {
    case -1:
    case 3:
        state->mode = 12;
        Audio_PlayCue(3);
        break;
    case 2:
        team = (Fragment7SwapTeam *)((u8 *)state->banks[state->bank - 1].teams + (state->row - 1) * (s32)sizeof(Fragment7ActionTeam) + state->scroll * sizeof(Fragment7ActionTeam));
        previous = (Fragment7ExportTeam *)state->panel->team;
        Audio_PlayCue(140);
        *state->panel->team = *(Fragment7ActionTeam *)team;
        state->panel->changed = 2;
        rule = &team->rule;
        if (Rules_IsChallengeCup((u8 *)rule) != 0) {
            *(Fragment7SwapPart *)state->panel->team = team->parts[2 - state->side];
        } else {
            Fragment7_BuildControllerTeam(previous, (Fragment7ExportSource *)state, rule);
        }
        ((Fragment7SwapTeam *)state->panel->team)->parts[1] = team->parts[state->side - 1];
        state->team_pending = 1;
        break;
    case 1:
        source = (Fragment7ActionTeam *)((u8 *)state->banks[state->bank - 1].teams + (state->row - 1) * (s32)sizeof(Fragment7ActionTeam) + state->scroll * sizeof(Fragment7ActionTeam));
        state->edit_rule = source->rule;
        state->rule_flags = 0x700;
        state->rule_pending = 1;
        Audio_PlayCue(210);
        break;
    }
}

void func_83007BE4(void *arg0, s32 arg1) {
    void *temp_a2;

    temp_a2 = arg0;
    switch (arg1) {
    case -1:
        (*(u8 *)((u8 *)(temp_a2) + 0x1E)) = 0x10;
        Audio_PlayCue(3);
        return;
    case 1:
    case 2:
    case 3:
        (*(u8 *)((u8 *)(u32)temp_a2 + US_JP(0x3FECD, 0x3FA35))) = 1;
        Audio_PlayCue(2);
        return;
    }
}

void func_83007C5C(s32 arg0, void *arg1, void *arg2) {
    f32 sp1C;

    sp1C = func_818055E0((void *)arg0, (u8 *)arg1);
    WidgetResources_DrawRecords(arg0, (s32)arg1, (s32)arg2);
    Font_ResetDrawState();
    Font_SetActive(8, 1);
    Font_SetEnvColor(0xFF, 0xFF, 0xFF, (s32) (255.0f * sp1C));
    Font_SetLineHeight(0x1A);
    Font_Printf((*(s16 *)((u8 *)(arg2) + (0))) + 0x11, (*(s16 *)((u8 *)(arg2) + (2))) + 0xB, (*(s32 **)((u8 *)(arg1) + (US_JP(0x3FD70, 0x3F8D8)))));
    Font_EndDraw();
}


void func_83007D10(void *arg0, s32 arg1) {
    if (arg1 == -1) {
        (*(s8 *)((u8 *)(arg0) + (0x1E))) = 5;
        Audio_PlayCue(3);
    }
}

void Fragment7_DrawSlidingRecordPanel(s32 definition, void *memory, void *origin) {
    Fragment7PanelPositionState *state = memory;
    f32 weight;
    f32 position;
    u8 target;

    weight = func_818055E0((void *)definition, (u8 *)state);
    position = ((f32)state->target - (f32)state->current) * state->progress + (f32)state->current;
    WidgetResources_DrawRecords(definition, (s32)state, (s32)origin);
    state->panel[5] = (s16)(s32)(114.0f - 311.0f * position);
    if (func_81804A20(state) != 0) {
        UiTree_Draw(state->panel);
    }
    func_818017A8();
    target = state->target;
    if (target > 0) {
        WidgetTexture_DrawRecord(D_8300EA14, origin, weight, 0);
        target = state->target;
    }
    if (target < D_8300F7BE[state->record_group][0] - 1) {
        WidgetTexture_DrawRecord(D_8300EA34, origin, weight, 0);
    } else if (state->current == target) {
        WidgetTexture_DrawRecord(D_8300EA54, origin, weight, 0);
    }
}

s32 func_83007ECC(s32 arg0, void *arg1) {
    struct State { u8 pad[US_JP(0x4E038, 0x4DBA0)]; u8 current; u8 target; u8 pad2[2]; f32 scroll_progress; };
    s32 limit;
    func_81805524((void *)arg0, arg1);
    if (((struct State *)arg1)->current != ((struct State *)arg1)->target) {
        ((struct State *)arg1)->scroll_progress += func_818006B4() * 0.0625f;
        if (((struct State *)arg1)->scroll_progress > 1.0f) {
            ((struct State *)arg1)->current = ((struct State *)arg1)->target;
            ((struct State *)arg1)->scroll_progress = 0.0f;
        }
    } else if (func_81804A20(arg1) != 0) {
        arg0 = ((struct State *)arg1)->current;
        if ((arg0 > 0) && ((*(u16 *)((u8 *)arg1 + 0x18) & 0x800) != 0)) {
            ((struct State *)arg1)->target = ((struct State *)arg1)->target - 1;
            Audio_PlayCue(1);
            goto done;
        }
        limit = D_8300F7BE[*(u8 *)((u8 *)arg1 + 0x4F)][0] - 1;
        if (arg0 < limit) {
            if (((*(u16 *)((u8 *)arg1 + 0x18) & 0x400) != 0) || ((*(u16 *)((u8 *)arg1 + 0x14) & 0x8000) != 0)) {
                ((struct State *)arg1)->target = ((struct State *)arg1)->target + 1;
                Audio_PlayCue(1);
                goto done;
            }
        }
        if ((arg0 == limit) && ((*(u16 *)((u8 *)arg1 + 0x14) & 0x8000) != 0)) {
            *(u8 *)((u8 *)arg1 + 0x1E) = 5;
            Audio_PlayCue(3);
        }
    }
done:
    return 1;
}

void func_83008070(void *arg0, s32 arg1) {
    if ((arg1 == -1) || (arg1 == 1)) {
        (*(s8 *)((u8 *)(arg0) + (0x1E))) = 0x1E;
        Audio_PlayCue(2);
    }
}

void func_830080AC(s32 arg0, void *arg1, void *arg2) { struct Locals { void *ptr; u32 pad; f32 value; }; struct Locals local; void *base = arg1; u8 index; local.value = func_818055E0((void *)arg0, (u8 *)arg1); index = *((u8 *)base + 0x48); if (index >= 2) local.ptr = (u8 *)base + index * US_JP(0x220, 0x208) + US_JP(0x3E620, 0x3E290); else local.ptr = (u8 *)base + US_JP(0x3D95C, 0x3D65C); WidgetResources_DrawRecords(arg0, (s32)base, (s32)arg2); func_830034C8(base, local.ptr, arg2, local.value); }

void func_8300814C(void *arg0, s32 arg1) {
    if ((arg1 == -1) || (arg1 == 1)) {
        (*(s8 *)((u8 *)(arg0) + (0x1E))) = 0x16;
        Audio_PlayCue(2);
    }
}

void Fragment7_DrawSelectedRecordView(void *definition, u8 *state, void *origin) {
    f32 weight;
    s32 index;
    void *records;
    void *data;

    weight = func_818055E0(definition, state);
    if (state[71] >= 4) {
        index = state[71];
        index += state[87];
        records = (void *)((s32)state + index * US_JP(1168, 1152) + US_JP(0x3ABB8, 0x3A958));
        data = (void *)((s32)state + index * 16400 + 0x8080);
    } else {
        index = state[71];
        records = (void *)((s32)state + index * US_JP(1168, 1152) + US_JP(0x39E04, 0x39BD4));
        data = (void *)((s32)state + index * 16400 - 0x3FB0);
    }
    WidgetResources_DrawRecords((s32)definition, (s32)state, (s32)origin);
    func_830043F0(state, records, data, origin, weight, 1);
}

// 88-byte rule row: the word view makes each row assignment a lw/sw copy.


void func_83008290(void *arg0v, void *arg1v) {
    Fragment7RuleDeckView *deck = arg0v;
    Fragment7RuleCheckView *state = arg1v;
    s32 selection = state->unk_00000[0x3C];
    s32 i;

    for (i = 0; i < 6; i++) {
        deck->rows[i] = state->rows[i];
    }
    if ((selection >= 0) && (selection < 4)) {
        *(s16 *)((u8 *)arg0v + 0xC) = GbSave_GetTrainerId(selection);
        GbSave_GetPlayerName(selection, (s32)arg0v);
    } else {
        *(s16 *)((u8 *)arg0v + 0xC) = 0;
        // FAKE: a plain u8 assignment loads D_8300F924 through a fresh address
        // temporary (lbu t7); the one-byte struct copy reuses the address
        // temporary the sh zero above already holds (lbu t8). Plain u8 scores 10.
        *(Fragment7RuleByte *)arg0v = *(Fragment7RuleByte *)((u32)D_8300F924);
    }
}

void Fragment7_HandleRecordActions(Fragment7OtherActionState *state, s32 selection) {
    s32 bank;
    s32 record;
    s32 selected;
    switch (selection) {
    case -1:
        state->mode = 18;
        if (state->bank == 2) {
            record = state->record - 1;
        } else {
            record = 0;
        }
        Fragment7_RefreshCollectionCompatibility((Fragment7RuleCheckState *)state,
            (Fragment7RuleDeck *)&state->banks[state->bank - 1].records[record]);
        Audio_PlayCue(3);
        break;
    case 1:
    case 2:
    case 3:
        Audio_PlayCue(147);
        bank = state->bank;
        record = bank == 2 ? state->record - 1 : 0;
        *state->panel->record = state->banks[bank - 1].records[record];
        func_83008290(state->panel->profile, state);
        selected = state->selection;
        if (selected >= 5) {
            *state->panel->rule = state->saved_rules[selected - 5];
        } else {
            *state->panel->rule = state->fixed_rules[selected - 1];
        }
        state->panel->side = 3 - selection;
        state->panel->changed = 3;
        state->team_pending = 1;
        break;
    }
}

void func_83008700(void *arg0, s32 arg1) {
    if ((arg1 == -1) || (arg1 == 1)) {
        (*(u8 *)((u8 *)(arg0) + (0x1E))) = (u8) (*(u8 *)((u8 *)(arg0) + (0x21)));
        Audio_PlayCue(2);
    }
}

extern Fragment7TextRecord D_8300EE88;
void Fragment7_DrawRecordStatus(s32 definition, void *memory, void *origin) {
    Fragment7TextRecord record;
    Fragment7NavigationState *state = memory;
    f32 weight;

    record = D_8300EE88;
    weight = func_818055E0((void *)definition, (u8 *)state);
    switch (state->message_selector) {
    case 1:
        record.entry = 79;
        break;
    case 2:
        record.entry = 80;
        break;
    case 3:
    case 4:
    case 6:
    case 7:
        record.entry = 78;
        break;
    case 5:
        record.entry = 81;
        WidgetResources_DrawRecords(definition, (s32)state, (s32)origin);
        break;
    default:
        return;
    }
    WidgetText_DrawRecordWithSetup(&record, origin, weight, 0);
}

s32 func_83008844(s32 arg0, u8 arg1) { s32 selector; s32 result = 0; selector = arg1; if (arg0 == 13) { switch (selector) { case 1: result = 1; break; case 2: result = 2; break; case 3: case 4: case 6: case 7: result = 3; break; case 5: result = 4; break; } } return result; }

Table088A0 D_8300F928 = { {
    { 0x01, 0x40, 0x00, 0x50, 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x40, 0x00, 0x4C, 0x02, 0x00, 0x00, 0x30 },
    { 0x00, 0x40, 0x00, 0x4C, 0x02, 0x00, 0x00, 0x30 },
    { 0x00, 0x40, 0x00, 0x4C, 0x02, 0x00, 0x00, 0x30 },
    { 0x00, 0x40, 0x00, 0xBE, 0x02, 0x00, 0x00, 0x64 },
} };
void func_830088A0(s32 arg0, void *arg1, u8 *arg2) {
    Table088A0 table = D_8300F928;
    u8 *second;
    u8 *state = arg1;
    u8 *first;
    s32 unused;
    first = table.data[func_83008844(state[0x1C], state[US_JP(0x3FF1C, 0x3FA84)])];
    second = table.data[func_83008844(state[0x1D], state[US_JP(0x3FF1C, 0x3FA84)])];
    func_81801CB8(arg2, first, second, *(s32 *)(state + 0x2C));
}

void func_83008960(void *arg0, s32 arg1) {
    if (arg1 == -1) {
        *((u8 *)arg0 + 0x1E) = 0x1C;
        Audio_PlayCue(3);
        return;
    }
    if (arg1 == 1) {
        if (*((u8 *)arg0 + US_JP(0x3D959, 0x3D659)) > 0) {
            *((u8 *)arg0 + 0x1E) = 0x1F;
            func_83000F98((s32)arg0, (s32)((u8 *)arg0 + US_JP(0x3D95C, 0x3D65C)), 0);
            Audio_PlayCue(0x90);
            return;
        }
        Audio_PlayCue(5);
        return;
    }
    if (arg1 >= 2) {
        arg1 -= 2;
        if (arg1 < *((u8 *)arg0 + US_JP(0x3EA5D, 0x3E69D))) {
            *((u8 *)arg0 + 0x1E) = 0x1F;
            func_83000F98((s32)arg0, (s32)((u8 *)arg0 + arg1 * US_JP(0x220, 0x208) + US_JP(0x3EA60, 0x3E6A0)), 0);
            Audio_PlayCue(0x90);
            return;
        }
        Audio_PlayCue(5);
    }
}

extern void func_83000E40(s32 arg0, s32 arg1);
void Fragment7_SelectTeamRecord(Fragment7NavigationState *state, s32 selected) {
    if (selected == -1) {
        state->mode = 20;
        Audio_PlayCue(3);
    } else if (selected >= 4) {
        if (selected + state->team_scroll < ((u8 *)state)[US_JP(0x3BDF5, 0x3BB55)] + 4) {
            func_83000E40((s32)((u8 *)(((Fragment7TeamRecord *)((u8 *)state + US_JP(0x3BDF8, 0x3BB58)) + (selected - 4)) + state->team_scroll)), (s32)state);
            Fragment7_LoadTeamVisualResources(state);
            state->mode = 23;
            Audio_PlayCue(144);
        } else {
            Audio_PlayCue(5);
        }
    } else if (selected > 0) {
        if (selected < ((u8 *)state)[US_JP(0x3A291, 0x3A051)] + 1) {
            func_83000E40((s32)(((Fragment7TeamRecord *)((u8 *)state + US_JP(0x3A294, 0x3A054)) + (selected - 1))), (s32)state);
            Fragment7_LoadTeamVisualResources(state);
            Audio_PlayCue(2);
            state->mode = 23;
        } else {
            Audio_PlayCue(5);
        }
    }
}

s32 Fragment7_HandleTeamListScroll(void *definition, Fragment7NavigationState *state) {
    if (state->team_scroll != state->target_team_scroll) {
        state->scroll_progress += func_818006B4() * 0.125f;
        if (state->scroll_progress > 1.0f) {
            state->scroll_progress = 0.0f;
            state->team_scroll = state->target_team_scroll;
        }
    } else if (func_81804A20(state) != 0) {
        if (state->team_scroll > 0 && ((state->selection == 4 && (state->buttons & 0x800)) || (state->buttons & 8))) {
            state->target_team_scroll--;
            Audio_PlayCue(1);
        } else if (state->team_scroll < 3 && ((state->selection >= 6 && (state->buttons & 0x400)) || (state->buttons & 4))) {
            state->target_team_scroll++;
            Audio_PlayCue(1);
        } else {
            func_81805524(definition, state);
        }
    }
    return 1;
}

void func_83008D18(s32 arg0, void *arg1, void *arg2) {
    s32 pad;
    f32 temp_fv0;

    temp_fv0 = func_818055E0((void *)arg0, (u8 *)arg1);
    WidgetResources_DrawRecords(arg0, (s32)arg1, (s32)arg2);
    WidgetResources_DrawSelection(arg0, (s32)arg1, (s32)arg2);
    if (*(u8 *)((u8 *)arg1 + 0x3E) == 2) {
        if ((s32)(*(u8 *)((u8 *)arg1 + 0x57)) > 0) {
            WidgetTexture_DrawRecord(D_8300F118, arg2, temp_fv0, 0);
        }
        if ((s32)(*(u8 *)((u8 *)arg1 + 0x57)) < 2) {
            WidgetTexture_DrawRecord(D_8300F138, arg2, temp_fv0, 0);
        }
    }
}

void Fragment7_SelectSavedRecord(Fragment7RecordSelectionState *state, s32 selected) {
    if (selected == -1) {
        state->mode = 35;
        Audio_PlayCue(3);
        return;
    }
    if (selected >= 6) {
        if (selected <= state->lists[1].count + 5) {
            state->active = 1;
            Audio_PlayCue(144);
            state->selected_record = state->lists[1].records[selected - 6];
            state->action = 0x700;
        } else {
            Audio_PlayCue(5);
        }
    } else if (selected > 0) {
        if (selected <= state->lists[0].count) {
            state->active = 1;
            Audio_PlayCue(144);
            state->selected_record = state->lists[0].records[selected - 1];
            state->action = 0x700;
        } else {
            Audio_PlayCue(5);
        }
    }
}

void func_83008F84(void *arg0, s32 arg1)
{
  u8 *p = arg0;

  switch (arg1)
  {
    case -1:
      p[0x1E] = 2;
      Audio_PlayCue(3);
      return;
    case 1:
    case 2:
    case 3:
      if ((arg1 + p[0x59]) < (((u8 (*)[US_JP(0x1B64, 0x1B04)])(p + US_JP(0x3872D, 0x3854D)))[p[0x3E]][0] + 1))
      {
        Audio_PlayCue(0x90);
        p[0x1E] = 0xB;
        func_83000E40((((p + (((s32) p[0x3E]) * US_JP(0x1B64, 0x1B04))) + (((s32) p[0x40]) * US_JP(0x490, 0x480))) + (((u32) p[0x59]) * US_JP(0x490, 0x480))) + ((0, US_JP(0x382A0, 0x380D0))), arg0);
        return;
      }
      Audio_PlayCue(5);
      return;
  }
}

s32 Fragment7_HandleRecordListScroll(void *definition, void *memory) {
    Fragment7NavigationState *state = memory;
    s32 limit;

    limit = (s32)((u8 *)state)[state->source_bank * US_JP(7012, 6916) + US_JP(0x3872C, 0x3854C)] - 3;
    if (limit < state->record_scroll) {
        state->target_record_scroll = limit;
        state->record_scroll = limit;
    }
    if (state->record_scroll != state->target_record_scroll) {
        state->scroll_progress += func_818006B4() * 0.125f;
        if (state->scroll_progress > 1.0f) {
            state->scroll_progress = 0.0f;
            state->record_scroll = state->target_record_scroll;
        }
    } else if (func_81804A20(state) != 0) {
        if (state->record_scroll > 0 && ((state->source_row < 2 && (state->buttons & 0x800)) || (state->buttons & 8))) {
            state->target_record_scroll--;
            Audio_PlayCue(1);
        } else if (state->record_scroll < limit && ((state->source_row >= 3 && (state->buttons & 0x400)) || (state->buttons & 4))) {
            state->target_record_scroll++;
            Audio_PlayCue(1);
        } else {
            func_81805524(definition, state);
        }
    }
    return 1;
}

void Fragment7_DrawRecordListIndicators(s32 definition, void *memory, void *origin) {
    Fragment7ListIndicatorState *state = memory;
    f32 weight;

    weight = func_818055E0((void *)definition, (u8 *)state);
    WidgetResources_DrawRecords(definition, (s32)state, (s32)origin);
    WidgetResources_DrawSelection(definition, (s32)state, (s32)origin);
    if (((u8 *)state)[state->source_bank * US_JP(7012, 6916) + US_JP(0x3872C, 0x3854C)] >= 4) {
        gSPDisplayList(D_800D0510++, D_80094E38);
        gDPSetEnvColor(D_800D0510++, 255, 255, 255, (u32)(255.0f * weight));
        func_81800C18(0x1D3, 0x6D, 1, state->count);
        func_81800D70(0x1DC, 0x6D);
        func_81800C18(0x1E5, 0x6D, 1, state->header0);
    }
    if (state->scroll > 0) {
        WidgetTexture_DrawRecord(D_8300F360, origin, weight, 0);
    }
    if (state->scroll < ((u8 *)state)[state->source_bank * US_JP(7012, 6916) + US_JP(0x3872C, 0x3854C)] - 3) {
        WidgetTexture_DrawRecord(D_8300F380, origin, weight, 0);
    }
}

extern void func_830009D8(s32 arg0, void *arg1, void *arg2);
void func_830094C8(void *arg0, s32 arg1) {
    u8 *p = arg0;
    u8 *q;
    switch (arg1) {
        case -1:
            p[0x1E] = 0xB;
            Audio_PlayCue(3);
            return;
        case 1:
        case 2:
            q = (((p + ((s32)p[0x3E] * US_JP(0x1B64, 0x1B04))) + ((s32)p[0x40] * US_JP(0x490, 0x480))) + ((u32)p[0x59] * US_JP(0x490, 0x480))) + (0, US_JP(0x382A0, 0x380D0));
            func_830009D8((s32)arg0, q + US_JP(0x424, 0x414), 0);
            p[0x1E] = 0xD;
            Audio_PlayCue(2);
            return;
    }
}

void Fragment7_SelectOtherRecord(void *memory, s32 selected) {
    Fragment7NavigationState *state = memory;
    void *record;

    switch (selected) {
    case -1:
        state->mode = 3;
        Audio_PlayCue(3);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        if (selected <= ((Fragment7OtherRecordList *)((u8 *)state + US_JP(0x3D958, 0x3D658)))[state->other_bank - 1].count) {
            record = &((Fragment7OtherRecordList *)((u8 *)state + US_JP(0x3D958, 0x3D658)))[state->other_bank - 1].records[selected - 1];
            Fragment7_LoadControllerDeck((s32)state);
            func_83000F98((s32)state, (s32)record, 1);
            state->mode = 17;
            Audio_PlayCue(144);
        } else {
            Audio_PlayCue(5);
        }
        break;
    }
}

extern s32 GbSave_LoadAllBuffers(s32);
extern void GbSave_LoadRequestedBuffersFlag10(s32);
extern void GbSave_LoadRequestedBuffersFlag08(s32);
extern u8 func_8005D92C(s32);
extern u8 *GbSave_GetEmptyText(u8 *);
extern u8 func_800606F4(s32);
extern void Fragment7_InitializeTeamBank(void *, s32, s32);
extern void Fragment7_LoadTeamBank(void *);
extern void Fragment7_InitializeRuleBank(void *, s32, s32);
extern void Fragment7_LoadRuleBank(void *);
extern void Fragment7_InitializeProfileBank(void *, s32, s32);
extern void Fragment7_LoadProfileBank(void *);
void Fragment7_InitializeRecordCollections(Fragment7RecordInitializeState *state) {
    s32 controller;
    void *first;

    controller = state->controller;
    state->title = D_8300F950;
    state->parent->flag = 0;
    if (controller >= 0 && controller < 4) {
        GbSave_LoadAllBuffers(state->controller);
        GbSave_LoadRequestedBuffersFlag10(state->controller);
        GbSave_LoadRequestedBuffersFlag08(state->controller);
        if (func_8005D92C(controller) == 7 && func_800606F4(controller) > 0) {
            state->parent->flag = 1;
        }
        first = GbSave_GetEmptyText((u8 *)(u32)controller);
        if (first != NULL) {
            state->title = first;
        } else {
            state->title = D_8300F954;
        }
    }
    first = &state->collections.teams[0];
    Fragment7_InitializeTeamBank(first, 0, controller);
    Fragment7_InitializeTeamBank(&state->collections.teams[1], 1, 0);
    Fragment7_LoadTeamBank(first);
    Fragment7_LoadTeamBank(&state->collections.teams[1]);
    first = &state->collections.saved[0];
    Fragment7_InitializeRuleBank(first, 0, controller);
    Fragment7_InitializeRuleBank(&state->collections.saved[1], 1, 0);
    Fragment7_LoadRuleBank(first);
    Fragment7_LoadRuleBank(&state->collections.saved[1]);
    Fragment7_InitializeProfileBank(&state->collections.other[0], 0, controller);
    Fragment7_InitializeProfileBank(&state->collections.other[1], 1, 0);
    Fragment7_LoadProfileBank(&state->collections.other[0]);
    Fragment7_LoadProfileBank(&state->collections.other[1]);
    state->snapshot = *(Fragment7RecordCollections *)first;
    Fragment7_LoadControllerDeck((s32)state);
}

extern s32 GbSave_IsGoldSilver(s32 arg0);
extern s32 GbSave_IsGen1Cartridge(s32);
extern s32 GbSave_IsGoldSilver(s32);
extern void WidgetState_Initialize(void *, s32, s32, void *, s32);
extern u8 D_8300F6C8[], D_8300F738[];

void Fragment7_InitializeRecordPanel(void *memory, s32 parent, void *panel_memory, s32 controller) {
    Fragment7PanelInitializeState *state;
    Fragment7ResumePanel *panel;
    state = memory;
    panel = panel_memory;
    _bzero(state, sizeof(*state));
    if (!(controller >= 0 && controller < 4 && GbSave_IsGen1Cartridge(controller) == 0 && GbSave_IsGoldSilver(controller) == 0)) {
        state->invalid_controller = 1;
        state->controller_mask = 7;
        state->controller_flags = 1;
        state->result_mask = 31;
    }
    WidgetState_Initialize(state, 0, 43, state->invalid_controller ? D_8300F6C8 : D_8300F738, parent);
    state->panel = panel;
    state->settings.unk_16 = 0;
    panel->changed = 0;
    state->mode = 1;
    state->settings.controller = controller;
    state->fixed_rules[0] = *(Fragment7ActionRule *)(u32)BattleRules_GetPreset(5);
    state->fixed_rules[1] = *(Fragment7ActionRule *)(u32)BattleRules_GetPreset(12);
    state->fixed_rules[2] = *(Fragment7ActionRule *)(u32)BattleRules_GetPreset(10);
    state->fixed_rules[3] = *(Fragment7ActionRule *)(u32)BattleRules_GetPreset(0);
    state->rule_pending = 0;
    state->team_pending = 0;
    state->pending = 0;
    state->scroll_progress = 0.0f;
    if (state->panel->settings.mode) {
        state->settings = state->panel->settings;
        state->mode_selector = state->settings.mode;
        state->previous_mode = state->mode_selector;
        state->target_mode = state->mode_selector;
        state->mode = state->mode_selector;
    }
    Fragment7_InitializeRecordCollections((Fragment7RecordInitializeState *)state);
}

extern s32 func_8004C4B0(s32);
extern void func_81801F60(u8 *);
extern void WidgetTree_OpenMessagePanel_fragment4(u8 *);
extern s32 UiScript_Load(s32);
extern void UiScript_LoadResources(u8 *, s32 *);
void Fragment7_OpenRecordPanel(Fragment7PanelOpenState *state, s32 resource_id) {
    u8 *sync;

    main_pool_push_state(0x4D535243);
    ResourceManager_Init(0x15F);
    func_8004C4B0(0x3F);
    func_8004C4B0(0x0F);
    func_8004C4B0(0x29);
    ResourceManager_LoadTextureFile(0xF0);
    ResourceManager_LoadTextureFile(0x76);
    ResourceManager_LoadTextureFile(0x33);
    ResourceManager_LoadTextureFile(0xEF);
    ResourceManager_LoadTextureFile(0xFE);
    ResourceManager_LoadTextureFile(0x9A);
    ResourceManager_LoadTextureFile(0xF0);
    sync = (u8 *)state + US_JP(0x4E044, 0x4DBAC);
    fragment3_main(sync);
    func_81A005F0(sync);
    func_81801F60(D_8300F84C);
    WidgetTree_OpenMessagePanel_fragment4(state);
    Fragment7_LoadTeamVisualResources(state);
    ResourceManager_LoadTrainerImage((u8 *)state + 0x30120, 0x40, 1 - *(s32 *)(*(u8 **)((u8 *)state + 56) + 20));
    ResourceManager_LoadTrainerImage((u8 *)state + 0x32128, 0x40, 1);
    switch (state->mode) {
    case 13:
        func_830009D8((s32)state, (s32)((u8 *)state + state->source_bank * US_JP(7012, 6916) + state->source_row * US_JP(1168, 1152) + state->record_scroll * US_JP(1168, 1152) + US_JP(0x386C4, 0x384E4)), 0);
    case 10:
    case 11:
    case 12:
        func_83000E40((s32)((u8 *)state + state->source_bank * US_JP(7012, 6916) + state->source_row * US_JP(1168, 1152) + state->record_scroll * US_JP(1168, 1152) + US_JP(0x382A0, 0x380D0)), (s32)state);
        break;
    case 16:
    case 18:
    case 19:
        func_83000F98((s32)state, (s32)((u8 *)state + state->other_bank * US_JP(4356, 4164) + state->other_row * US_JP(544, 520) + US_JP(0x3C638, 0x3C410)), 1);
        break;
    }
    {
        u8 *allocation;
        s32 data;
        data = UiScript_Load((s16)resource_id);
        UiScript_LoadResources((u8 *)data, 0);
        allocation = MainPool_AllocState(main_pool_get_available(), 0);
        state->panel = (Fragment7PanelNode *)UiScript_Build((s32)allocation, data);
        state->panel->coord_08 += 86;
        MainPool_FinalizeAllocation(allocation);
    }
    state->panel_open = 1;
    Fragment7_LoadControllerDeck((s32)state);
    func_83000020((s32)state);
}

extern void Fragment7_SaveTeamBank(void *);
extern void Fragment7_SaveRuleBank(void *);
extern void Fragment7_SaveProfileBank(void *);
extern void Save_CommitTypedRecord(s32, s32);
void func_83009EC4(void *arg0) {
    typedef struct { u32 words[US_JP(0x1B64, 0x1B04) / 4]; } Large;
    typedef struct { u32 words[0x224 / 4]; } Small;
    typedef struct { u32 words[US_JP(0x1104, 0x1044) / 4]; } Medium;
    s32 i;
    s32 changed;
    s32 slot = *((u8 *)arg0 + 0x3C);
    for (i = 0; i < 2; i++) {
    Large *a = &((Large *)((u8 *)arg0 + US_JP(0x3A290, 0x3A050)))[i];
    Large *b = &((Large *)((u8 *)arg0 + 0x34578))[i];
    Small *c = &((Small *)((u8 *)arg0 + US_JP(0x39E48, 0x39C08)))[i];
    Small *d = &((Small *)((u8 *)arg0 + 0x34130))[i];
    Medium *e = &((Medium *)((u8 *)arg0 + US_JP(0x3D958, 0x3D658)))[i];
    Medium *f = &((Medium *)((u8 *)arg0 + US_JP(0x37C40, 0x37B80)))[i];

        changed = 0;
        if (_bcmp(a, b, US_JP(0x1B64, 0x1B04)) != 0) {
            Fragment7_SaveTeamBank(a);
            changed = 1;
            if (i == 1) Save_CommitTypedRecord(0x19, 0);
        }
        if (_bcmp(c, d, 0x224) != 0) {
            Fragment7_SaveRuleBank(c);
            changed = 1;
            if (i == 1) Save_CommitTypedRecord(0x18, 0);
        }
        if (_bcmp(e, f, US_JP(0x1104, 0x1044)) != 0) {
            Fragment7_SaveProfileBank(e);
            changed = 1;
            if (i == 1) Save_CommitTypedRecord(0x1B, 0);
        }
        if (changed) {
            if (i == 1) {
                Save_FlushDirtyBanks();
                *d = *c;
                *f = *e;
                *b = *a;
            } else if ((slot >= 0) && (slot < 4)) {
                if (!func_81A00074((u8 *)arg0 + US_JP(0x4E044, 0x4DBAC), slot)) break;
                *d = *c;
                *f = *e;
                *b = *a;
            }
        }
    }
    if (_bcmp((u8 *)arg0 + US_JP(0x39E48, 0x39C08), (u8 *)arg0 + 0x34130, US_JP(0x5D18, 0x5AD8)) == 0)
        *(s32 *)((u8 *)arg0 + US_JP(0x3FF2C, 0x3FA94)) = 0;
}

extern u8 fragment83_ROM_START[];
extern u8 fragment84_ROM_START[];
s32 Fragment_LoadAndCall(s32, void *, void *, s32, void *);
extern s32 Fragment_LoadAndCall(s32, void *, void *, s32, void *);
extern void func_818017A8();
extern void WidgetDefinitions_Draw(s32 *);
void func_8300A208(void) {
    extern void func_818017A8();
    extern void WidgetDefinitions_Draw(s32 *);
    extern void func_8004C398(void);
    extern void Fragment7_OpenRecordPanel(Fragment7PanelOpenState *, s32);
    extern void StageLoader_EmitSegments(void);
    struct State { u8 pad[US_JP(0xFEC8, 0xFA30)]; s32 argument; u8 gap[0x64]; s32 clear; };
    struct State *p;
    BgStage_DrawFrame();
    func_818017A8();
    WidgetDefinitions_Draw((s32 *)&D_8300FD00);
    BgStage_AdvanceFrame();
    StageLoader_WaitForRetrace();
    func_8004C398();
    main_pool_pop_state(0x4D535243);
    p = (struct State *)(u32)D_8303FD00;
    p->clear = 0;
    Fragment_LoadAndCall((((u32)D_82C00000 & 0x0FF00000) >> 20) - 0x10, fragment83_ROM_START, fragment84_ROM_START, p->argument, D_8304FB84);
    Fragment7_OpenRecordPanel(&D_8300FD00, 0xC7);
    StageLoader_EmitSegments();
    D_8304FBCC = 0;
}


/* mkdraft:func_8300A2CC begin */


extern Fragment7StageArena D_8304FD00;
extern s32 func_8180132C(s32);
extern s32 func_81801388(s32, s32);
extern void WidgetState_Update(void *);

// State machine for the fragment 7 widget panel: bytes 0x1C/0x1D select the
// transition and 0x1E receives the new id, then D_8304FC2C (set by the transition
// into 8) decides whether func_83009EC4 re-syncs the panel this frame.
// D_8300FD00 is declared `extern u8` earlier in this file, so the state table is
// reached through a cast of its address. unk_38 is a byte pointer: the target
// reads *(s32 *)(unk_38 + 0x10), a 16-byte offset into the structure it points at.


s32 func_8300A2CC(s32 arg0) {
    int var_v1;
    int var_v2;
    if (D_8304FD00.unk_E04C == -1) {
        Game_ReadInputs();
    }
    func_816018CC(1);
    var_v1 = ((Fragment7WidgetState *) (&D_8300FD00))->unk_1D;
    var_v2 = ((Fragment7WidgetState *) (&D_8300FD00))->unk_1C;
    if (var_v1 == var_v2) {
        switch (var_v2) {
        case 17:
            ((Fragment7WidgetState *) (&D_8300FD00))->unk_1E = 18;
            break;
        case 8:
            D_8304FC2C = 1;
            ((Fragment7WidgetState *) (&D_8300FD00))->unk_1E = 1;
            break;
        case 27:
            ((Fragment7WidgetState *) (&D_8300FD00))->unk_1E = 26;
            D_8304FD00.unk_E040 = 0;
            break;
        case 34:
            ((Fragment7WidgetState *) (&D_8300FD00))->unk_1E = 33;
            D_8304FD00.unk_E040 = 0;
            break;
        case 42:
            ((Fragment7WidgetState *) (&D_8300FD00))->unk_1E = 41;
            D_8304FD00.unk_E040 = 0;
            break;
        }
    }
    // The state bytes are re-read only when func_83009EC4 runs: it can rewrite the
    // panel, so a load made before the call does not describe the state afterwards.
    if (D_8304FC2C != 0) {
        func_83009EC4((void *)&D_8300FD00);
        var_v1 = ((Fragment7WidgetState *) (&D_8300FD00))->unk_1D;
        var_v2 = ((Fragment7WidgetState *) (&D_8300FD00))->unk_1C;
    }
    if ((var_v1 == var_v2) && ((s32)D_8304FBCD > 0)) {
        if (*(s32 *)(((Fragment7WidgetState *) (&D_8300FD00))->unk_38 + 0x10) != 0) {
            if (func_81801388(0xF, 1) != 0) {
                arg0 = 1;
                Audio_FadeOutAll(3);
            }
        } else {
            arg0 = 1;
        }
    } else {
        func_8180132C(5);
        if (D_8304FC2C == 0) {
            WidgetState_Update((void *)&D_8300FD00);
        }
    }
    return arg0;
}
/* mkdraft:func_8300A2CC end */

extern void func_8300A208();
void func_8300A45C(s32 arg0) {
    BgStage_DrawFrame();
    func_818017A8();
    WidgetDefinitions_Draw(&D_8300FD00);
    func_81A0022C(&D_8305DD44);
    BgStage_AdvanceFrame();
    if ((s32) D_8304FBCC > 0) {
        func_8300A208();
    }
}

s32 func_8300A2CC(s32);
extern void func_8300A45C(s32);
void func_8300A4BC(s32 arg0, s32 arg1) {
    s32 temp_v0;
    s32 var_s0;

    var_s0 = 0;
    do {
        temp_v0 = func_8300A2CC(var_s0);
        var_s0 = temp_v0;
        func_8300A45C(temp_v0);
    } while (var_s0 != 1);
}

extern u8 D_1000000[];
extern u8 D_446E30[];
extern u8 D_447D00[];
extern void Save_EnsureBankLoaded(s32);
extern void Fragment7_InitializeRecordPanel(void *, s32, void *, s32);
extern void StageLoader_EmitSegments(void);
extern void func_81801794(void);
void func_8300A50C(arg0, arg1, arg2)
s32 arg0;
s32 arg1;
s32 arg2;
{
    main_pool_push_state(0x4D535F32);
    Asset_LoadToSegment(((u32)D_1000000 & 0x0F000000) >> 24, D_446E30, D_447D00, 0);
    Save_EnsureBankLoaded(3);
    Font_Init(0x1C, 0);
    Fragment7_InitializeRecordPanel(&D_8300FD00, 0, (void *)(u32)arg1, arg2);
    Fragment7_OpenRecordPanel(&D_8300FD00, 0xC7);
    StageLoader_EmitSegments();
    func_81801794();
}

extern void func_8004C398(void);
extern void func_80047610(void);
void func_8300A5B4(s32 arg0, s32 arg1) {
    struct Payload { u8 bytes[31]; };
    struct Object { u8 pad[0x10]; s32 active; u8 pad2[8]; struct Payload payload; };
    struct State { u8 pad[0x1D]; u8 value; u8 pad2[0x1A]; struct Object *object; };
    volatile struct State *state = (struct State *)&D_8300FD00;
    struct Object *object = state->object;
    if (object->active != 0) {
        object->payload = *(struct Payload *)D_8300FD3C;
        state->object->payload.bytes[0x1A] = (&D_8300FD00)[0x1D];
    }
    func_8004C398();
    main_pool_pop_state(0x4D535243);
    func_80047610();
    main_pool_pop_state(0x4D535F32);
}

void func_8300A6B0(s32 arg0, s32 arg1) {
    main_pool_push_state(0x4D535F31);
    Gfx_InitDisplayListBuffers(0x10000, 0);
    StageContext_Activate(StageContext_Allocate(1, 0, 2, 0, 2, 1));
    StageLoader_WaitForRetrace();
}


void func_8300A71C(s32 arg0, s32 arg1) {
    StageContext_Deactivate();
    Gfx_FreeDisplayListBuffers();
    main_pool_pop_state(0x4D535F31);
}

s32 Fragment_LoadAndCall(s32, void *, void *, s32, void *);
s32 func_8300A754(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 ret;
    struct {
        s16 unk0;
        s16 unk2;
        s32 unk4;
    } sp24;
    s32 var_a3;

    sp24.unk0 = 0x11;
    if (arg2 != 0) {
        sp24.unk4 = 0x6C610404;
    } else {
        sp24.unk4 = 0x7C610404;
    }
    sp24.unk2 = 0;
    main_pool_push_state(0x4D534353);
    if ((arg3 >= 0) && (arg3 < 4)) {
        var_a3 = arg3;
    } else {
        var_a3 = 0;
    }
    ret = Fragment_LoadAndCall((((u32)D_82800000 & 0x0FF00000) >> 20) - 0x10, fragment10_ROM_START, fragment11_ROM_START, var_a3, &sp24);
    main_pool_pop_state(0x4D534353);
    return ret;
}

extern void func_8300A4BC(s32, s32);
extern void func_8300A50C();
extern void func_8300A5B4(s32, s32);

void func_8300A81C(s32 arg0, s32 arg1, s32 arg2) {
    func_8300A50C(arg0, arg1, arg2);
    func_8300A4BC(arg0, arg1);
    func_8300A5B4(arg0, arg1);
}

extern void GbPak_DisablePullShutdown(s32);

void func_8300A858(void) {
    s32 var_s0;

    var_s0 = 0;
    do {
        GbPak_DisablePullShutdown(var_s0 & 0xFF);
        var_s0 += 1;
    } while (var_s0 != 4);
}

extern void GbPak_EnablePullShutdown(u8);
extern void func_8300A81C(s32, s32, s32);
s32 Fragment7_RunSelectionMenu(s32 definition, void *memory) {
    u8 *state = memory;
    s32 selected;
    s32 running;
    s32 first;
    s32 resume;

    resume = state[54] != 0;
    running = 1;
    first = 1;
    selected = state[28];
    func_8300A6B0(definition, (s32)state);
    while (running) {
        if (resume) {
            selected = state[28];
            resume = 0;
            first = 0;
        } else {
            func_8300A858();
            selected = func_8300A754(definition, (s32)state, first, selected);
            first = 0;
            _bzero(state + 28, 31);
        }
        if (selected >= 0) {
            if (selected < 4) {
                if (func_8005D8CC(selected) == 0) {
                    GbPak_EnablePullShutdown((u8)selected);
                } else {
                    selected = 7;
                }
            }
            func_8300A81C(definition, (s32)state, selected);
            if (*(s32 *)(state + 16) != 0) {
                running = 0;
            }
        } else {
            *(s32 *)(state + 16) = 0;
            running = 0;
        }
    }
    func_8300A71C(definition, (s32)state);
    if (*(s32 *)(state + 16) == 0) {
        func_8300A858();
    }
    return 0;
}
