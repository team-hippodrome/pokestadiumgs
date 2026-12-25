#include "global.h"
#include "fragment14.h"
#include "44E70.h"
#include "47580.h"
#include "4AC10.h"
#include "4CC20.h"
#include "585D0.h"
#include "615D0.h"
#include "71E10.h"
#include "728D0.h"
#include "audio_cue_dispatch.h"
#include "controller.h"
#include "641E0.h"
#include "74020.h"


extern u8 D_8009F860;

s32 func_81306EE0(u8 *arg0, s32 arg1) {
    u8 v1 = D_8009F860;
    if (arg1 == arg0[US_JP(0x137FB, 0x1373B)]) {
        if (v1 == 1) {
            return 4;
        }
        return v1;
    }
    return v1;
}

extern f32 (*D_8160BD1C)(f32);

s32 func_81306F20(void *arg0) {
    struct S { u8 pad[US_JP(0x137D0, 0x13710)]; f32 value; };
    return (s32)(D_8160BD1C((16 - ((struct S *)arg0)->value) / 16) * 23.0f);
}
// The 0x15370-offset block func_81306F74 passes to func_81302BB0.
// The state func_81306F74 colors: owner at 0x137AC, scale at 0x137D0, flags at 0x137EC/0x137F0,
// mode at 0x137F5.
extern s32 func_81302BB0(u8 *);
extern s16 *func_81609530(s32);
extern void func_8160945C(s16 *, s16 *, s16 *, f32);
extern f32 (*D_8160BD08)(f32);
f32 func_81306F74(unk_func_81306F74 *arg0, s16 *arg1) {
    f32 scale;
    s16 *color;

    color = arg0->unk_00000;
    if (arg0->unk_137F5 == 6 || arg0->unk_137F5 == 1 || arg0->unk_137F5 == 2) {
        if (arg0->unk_137F0 != 0) {
            color = func_81609530(func_81302BB0(arg0->unk_137AC->unk_15370) ? 2 : 4);
        }
    }
    if (arg0->unk_137F5 == 5 || arg0->unk_137F5 == 2) {
        if (arg0->unk_137EC != 0) {
            color = func_81609530(8);
        }
    }
    scale = D_8160BD08(arg0->unk_137D0 / 16);
    func_8160945C(arg1, color, func_81609530(3), scale);
    return scale;
}

extern f32 func_81306F74(unk_func_81306F74 *, s16 *);
extern void func_81609A90(s16 *, s16 *);
void func_8130707C(void *arg0, s32 arg1) {
    struct S { u8 pad[US_JP(0x137D0, 0x13710)]; f32 value; };
    s16 sp30[4];
    s16 sp28[4];
    f32 sp24;

    sp24 = ((struct S *)arg0)->value;
    ((struct S *)arg0)->value = 0.0f;
    func_81306F74(arg0, sp30);
    ((struct S *)arg0)->value = 16.0f;
    func_81306F74(arg0, sp28);
    if (arg1 != 0) {
        func_81609A90(sp30, sp28);
    } else {
        func_81609A90(sp28, sp30);
    }
    ((struct S *)arg0)->value = sp24;
}

extern f32 func_8160762C(u8, s32, s32 *, s32 *);
extern void Fragment11_DrawScrollBar(s32, s32, s32, s32, f32, s32, s32);
// The scroll bar beside the list.
void func_81307128(unk_func_81307128 *arg0, s32 arg1, s32 arg2) {
    s32 pad; // FAKE
    s32 sp38;
    s32 sp34;
    s32 n = (arg0->entries[arg0->unk_137F4].unk_08 + 3) / 4 - 2;

    arg0->unk_137B8 = (func_8160762C(arg0->unk_137F9, n, &sp38, &sp34) - arg0->unk_137B8) * 0.35f + arg0->unk_137B8;
    Fragment11_DrawScrollBar(arg1 + 7, arg2 + 7, 0x13, 0x8E, arg0->unk_137B8, sp38, sp34);
}

void func_813071FC(void) {
}

void *func_81307204(void *arg0, s32 arg1) {
    while (arg1-- > 0) {
        arg0 = *(void **)((u8 *)arg0 + US_JP(0x33A0, 0x3380));
    }
    return arg0;
}

// The jump table is in the fragment's shared loaded rodata.
s32 func_81307228(unk_func_81306F74 *arg0) {

    if (arg0->unk_137D0 < 16.0f) {
        return 0;
    }
    switch (arg0->unk_137F5) {
    case 0:
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
    case 11:
        return 0;
    case 3:
    case 7:
    case 8:
    case 9:
    case 10:
        return 1;
    }
#ifdef CC_CHECK
    return 0;
#endif
}

/* mkdraft:func_8130728C begin */
extern void func_81600F0C(s32, s32, s32, s32, s32);
extern s32 func_81600DA8(void *, void *);
extern void func_816078C4(s32, s32, s32, s32, s32, s32);
extern void func_81606B5C(s32, s32, s32, s32);
extern void func_816068C0(s32, s32, s32, s32);
extern void func_8160710C(s32, s32, s32);
extern void func_816071AC(s32, s32, s32);

// FAKE: arg4 is an unused 5th formal. Retail callers pass 4 arguments
// (func_8130881C sets only a0-a3) and the retail prologue homes only a1/a2/a3,
// never a 5th incoming argument. The formal exists so IDO 7.1 keeps the
// selector in an expression temporary (spilled at 0x30(sp) across the
// func_81306F20 call) instead of a declared local's home slot at 0x34(sp).
// It is assigned but never read, so it is harmless at the ABI level.
// See func_8130728C.report.md.


void func_8130728C(arg0, arg1, arg2, arg3, arg4)
    void *arg0;
    void *arg1;
    s32 arg2;
    s32 arg3;
    s32 arg4;
{
  struct S { u8 pad[US_JP(0x137C0, 0x13700)]; f32 x; u8 pad4[4]; f32 y; };
  if ((func_81307228(arg0) != 0) && (func_81600DA8(arg1, (void *) 0x54455854) != 0))
  {
    func_81600F0C(*((s32 *) (((u8 *) (*((s32 *) (((u8 *) arg0) + US_JP(0x137AC, 0x136EC))))) + US_JP(0x1A150, 0x1A060))), (s16) (arg2 - 0x2F), (s16) (arg3 - 0x37), 0x280, 0x10);
    func_816078C4(arg2 + 0x111, arg3 - 0x37, (*((u8 *) (((u8 *) arg0) + US_JP(0x137F5, 0x13735)))) != 0xB, func_81306EE0(arg0, *((u8 *) (((u8 *) arg0) + US_JP(0x137F4, 0x13734)))), *((u8 *) (((u8 *) arg0) + US_JP(0x137F4, 0x13734))), *((u8 *) (((u8 *) arg0) + US_JP(0x137FB, 0x1373B))));
  }
  if (func_81600DA8(arg1, (void *) 0x424F5853) != 0)
  {
    if ((*((s32 *) (((u8 *) arg0) + US_JP(0x137E8, 0x13728)))) != 0)
    {
      func_81606B5C(arg2 + 0x30, arg3 - 0x20, *((u16 *) (((u8 *) arg0) + US_JP(0x137D8, 0x13718))), *((u8 *) (((u8 *) arg0) + US_JP(0x137FB, 0x1373B))));
    }
    else
    {
      func_816068C0(arg2 + 0x57, (func_81306F20(arg0) + arg3) - 0x20, *((u16 *) (((u8 *) arg0) + US_JP(0x137D8, 0x13718))), *((u8 *) (((u8 *) arg0) + US_JP(0x137FB, 0x1373B))));
    }
  }
  if (func_81600DA8(arg1, (void *) 0x4C5F4254) != 0)
  {
    func_8160710C((s32) (((f32) (arg2 + (arg4 = ((*((s32 *) (((u8 *) arg0) + US_JP(0x137E8, 0x13728))) != 0) ? 7 : 46)))) - (((struct S *) arg0)->x)), (func_81306F20(arg0) + arg3) - 0x23, arg4);
  }
  if (func_81600DA8(arg1, (void *) 0x525F4254) != 0)
  {
    func_816071AC((s32) (((f32) (arg2 + (arg4 = ((*((s32 *) (((u8 *) arg0) + US_JP(0x137E8, 0x13728))) != 0) ? 0x1F9 : 0x1D4)))) + (((struct S *) arg0)->y)), (func_81306F20(arg0) + arg3) - 0x23, arg4);
  }
}
/* mkdraft:func_8130728C end */

extern s32 func_81600DA8(void *, void *);
void func_813074E4(void *arg0, void *arg1, s32 arg2, s32 arg3)
{
  arg2 += ((*((s32 *) (((u8 *) arg0) + US_JP(0x137E8, 0x13728)))) != 0) ? (0x30) : (0x57);
  arg3 += func_81306F20(arg0) - 0x20;
  if (func_81600DA8(arg1, (void *) 0x494E4449) != 0)
  {
    func_81606F88(arg2, arg3, *((s32 *) (((u8 *) arg0) + US_JP(0x137BC, 0x136FC))), *((s32 *) (((u8 *) arg0) + US_JP(0x137E8, 0x13728))));
  }
}

extern s32 func_81600DA8(void *, void *);
extern void func_81606FE0(s32, s32, s32, s32);
void func_81307570(void *arg0, void *arg1, s32 arg2, s32 arg3) {
    s32 offset = (*(s32 *)((u8 *)arg0 + US_JP(0x137E8, 0x13728)) != 0) ? 0x30 : 0x57;
    if (*(f32 *)((u8 *)arg0 + US_JP(0x137D0, 0x13710)) < 16.0f) {
        return;
    }
    arg2 += offset;
    arg3 -= 0x20;
    if (func_81600DA8(arg1, arg0) == 0) {
        return;
    }
    func_81606FE0(arg2, arg3, *(s32 *)((u8 *)arg0 + US_JP(0x137BC, 0x136FC)), *(s32 *)((u8 *)arg0 + US_JP(0x137E8, 0x13728)));
}

// Deck loading debug strings. No retail code references them.
#ifndef VERSION_JP
const char D_81312540[] = "Loading %d\n";
const char D_8131254C[] = "Loaded.\n";
#endif

/* mkdraft:func_81307600 begin */


// Fills row arg1 with the rentable Pokemon of deck arg1 (or of the rental table for the last row) and sorts it.
s32 func_81307600(void *arg0p, s32 arg1)
{
  typedef struct unk_81307600_record
  {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02[2];
    u8 *unk_04[5];
  } unk_81307600_record;
  typedef struct unk_81307600_state
  {
    u8 unk_00000[8];
    unk_81307600_record records[16];
    u8 unk_00188[US_JP(0x37AC, 0x36EC) - 0x188];
    u8 *unk_137AC;
    u8 *unk_137B0;
    u8 unk_137B4[US_JP(0x37F8, 0x3738) - US_JP(0x37B4, 0x36F4)];
    s8 unk_137F8;
    u8 unk_137F9[US_JP(0x137FB, 0x1373B) - US_JP(0x137F9, 0x13739)];
    u8 unk_137FB;
  } unk_81307600_state;
  u8 buffer[US_JP(0x58, 0x54)];
  u8 *deck;
  s32 j;
  s32 mode;
  s32 handle;
  s32 total;
  s32 i;
  s32 k;
  unk_81307600_record *record;

  i = 0;
  record = &((unk_81307600_state *) arg0p)->records[arg1];
  record->unk_00 = (record->unk_01 = 0);
  total = ((unk_81307600_state *) (((u8 *) arg0p) + 0x10000))->unk_137FB;
  if (arg1 < total)
  {
    if (arg1 == 0)
    {
      mode = 0x20;
    }
    else
    {
      mode = 0x21;
    }
    if (arg1 > 0)
    {
      handle = arg1 - 1;
    }
    else
    {
      handle = 0;
    }
#ifdef VERSION_JP
    if ((((unk_81307600_state *) (((u8 *) arg0p) + 0x10000))->unk_137F8 < 4) && (((unk_81307600_state *) (((u8 *) arg0p) + 0x10000))->unk_137F8 >= 0))
#else
    if ((((unk_81307600_state *) (((u8 *) arg0p) + 0x10000))->unk_137F8 < 4) && (((unk_81307600_state *) (((u8 *) arg0p) + 0x10000))->unk_137F8 >= 0) && (GbSave_GetRecordListCount(((unk_81307600_state *) (((u8 *) arg0p) + 0x10000))->unk_137F8, 0x21) >= arg1))
#endif
    {
      deck = Deck_Open(mode, ((unk_81307600_state *) (((u8 *) arg0p) + 0x10000))->unk_137F8, handle, 0);
      if (deck != 0)
      {
        while (Deck_ReadEntries(buffer, 1, deck) != 0)
        {
            if ((!(buffer[0x1E] & 1)) && (func_8007126C(*((s32 *) ((*((u8 **) (((u8 *) ((unk_81307600_state *) (((u8 *) arg0p) + 0x10000))->unk_137AC) + US_JP(0x1A148, 0x1A058)))) + US_JP(0x940, 0x8E0))), buffer[0] - 1, buffer[0x1D]) != 0))
            {
              record->unk_04[0][record->unk_00] = buffer[0];
              for (k = 1; k < 5; k++)
              {
                record->unk_04[k][record->unk_00] = i;
              }
              record->unk_00++;
            }
          i++;
        }
        Deck_Close(deck);
      }
    }
  }
  else if ((arg1 == total) && (((unk_81307600_state *) (((u8 *) arg0p) + 0x10000))->unk_137B0 != 0))
  {
    record->unk_00 = ((unk_81307600_state *) (((u8 *) arg0p) + 0x10000))->unk_137B0[0];
    for (j = 0; j < record->unk_00; j++)
    {
      record->unk_04[0][j] = ((unk_81307600_state *) (((u8 *) arg0p) + 0x10000))->unk_137B0[(j * 0x18) + 5];
      for (k = 1; k < 5; k++)
      {
        record->unk_04[k][j] = j;
      }
    }
  }
  func_8130A88C((u8 *) record);
  return record->unk_00;
}
/* mkdraft:func_81307600 end */

extern void Icon_LoadForPokemon(u8 *, s32, u8 *);
#define ST ((F8130785C_Tail *)((u8 *)arg0 + 0x10000))
#define ENTRY(n) (((u8 (*)[US_JP(0xCE8, 0xCE0)])arg1)[n])

// Loads page arg2 of the current deck into arg1's four entries.
s32 func_8130785C(void *arg0, void *arg1, s32 arg2) {
    s32 k;
    s32 idx;
    u8 *deck;
    s32 count;
    u8 buf[8];
    F8130785C_Record *record;
    F8130785C_Record *rec2;
    s32 i;

    *(s16 *)((u8 *)arg1 + US_JP(0x33A8, 0x3388)) = ST->unk_137F8;
    *(s16 *)((u8 *)arg1 + US_JP(0x33AA, 0x338A)) = ST->unk_137F4;
    count = 0;
    for (i = 0; i < 4; i++) {
        ENTRY(i)[0] = 0;
        *(s32 *)(ENTRY(i) + US_JP(0x58, 0x54)) = 0;
    }
    if (ST->unk_137F4 < ST->unk_137FB) {
        record = &((F8130785C_State *)arg0)->records[ST->unk_137F4];
#ifdef VERSION_JP
        if (ST->unk_137F8 < 4 && ST->unk_137F8 >= 0) {
#else
        if (ST->unk_137F8 < 4 && ST->unk_137F8 >= 0 && GbSave_GetRecordListCount(ST->unk_137F8, 0x21) >= ST->unk_137F4) {
#endif
            if (ST->unk_137F4 == 0) {
                deck = Deck_Open(0x20, ST->unk_137F8, 0, 0);
            } else {
                deck = Deck_Open(0x21, ST->unk_137F8, ST->unk_137F4 - 1, 0);
            }
            if (deck != NULL) {
                i = arg2 * 4;
                for (k = 0; k != 4; k++) {
                    if (i < record->count) {
                        idx = func_81306EE0(arg0, ST->unk_137F4);
                        buf[count] = record->items[idx][i];
                        if (Deck_SetCursor(deck, buf[count]) != 0) {
                            count += Deck_ReadEntries(ENTRY(k), 1, deck);
#ifdef VERSION_JP
                            Pokemon_HealFully(ENTRY(k));
#endif
                            if (ST->unk_137F4 == 0) {
                                Pokemon_RecalcStats(ENTRY(k));
                            }
#ifndef VERSION_JP
                            Pokemon_HealFully(ENTRY(k));
#endif
                        }
                        i++;
                    }
                }
                Deck_Close(deck);
            }
        }
    } else if (ST->unk_137B0 != NULL) {
        rec2 = &((F8130785C_State *)arg0)->records[ST->unk_137FB];
        i = arg2 * 4;
        for (k = 0; k != 4; k++) {
            if (i < ST->unk_137B0[0]) {
                idx = func_81306EE0(arg0, ST->unk_137F4);
                buf[count] = rec2->items[idx][i];
                Pokemon_FromPresetRecord(ENTRY(count), ((u8 (*)[0x18])ST->unk_137B0)[buf[count]] + 4);
                i++;
                ENTRY(count)[0x1E] |= 4;
                count++;
            }
        }
    }
    for (i = 0; i < count; i++) {
        Icon_LoadForPokemon(ENTRY(i) + US_JP(0x60, 0x58), 0, ENTRY(i));
        if (ST->unk_137F4 >= ST->unk_137FB) {
            ENTRY(i)[US_JP(0x58, 0x54)] = 5;
        } else {
            ENTRY(i)[US_JP(0x58, 0x54)] = ST->unk_137F8 + 1;
        }
        ENTRY(i)[US_JP(0x5A, 0x56)] = buf[i];
        ENTRY(i)[US_JP(0x59, 0x55)] = ST->unk_137F4;
        ENTRY(i)[US_JP(0x5B, 0x57)] = ENTRY(i)[0];
    }
    if (!((F8130785C_Flags *)(*(u8 **)(*(u8 **)(ST->unk_137AC + US_JP(0x1A148, 0x1A058)) + US_JP(0x940, 0x8E0)) + 0x40))->bit26) {
        for (i = 0; i < count; i++) {
            ENTRY(i)[1] = 0;
        }
    }
    return count;
}
#undef ST
#undef ENTRY

// Loads the three visible pages starting at the scroll position.
void func_81307C94(void *arg0) {
    s32 var_s0;
    void *var_s1;

    var_s1 = (*(void **)((u8 *)(arg0) + (US_JP(0x137A8, 0x136E8))));
    var_s0 = 0;
    do {
        func_8130785C(arg0, var_s1, (*(u8 *)((u8 *)(arg0) + (US_JP(0x137F9, 0x13739)))) + var_s0);
        var_s0 += 1;
        var_s1 = (*(void **)((u8 *)(var_s1) + (US_JP(0x33A0, 0x3380))));
    } while (var_s0 != 3);
}

// Points the rows' five sort orders into storage: 30 bytes each per deck, 254 for the rental table row.
void func_81307D08(void *arg0) {
    s32 offset = 0;
    s32 i;
    s32 j;
    s32 step;

    for (i = 0; i < ((u8 *)arg0)[US_JP(0x137FB, 0x1373B)] + 1; i++) {
        if (i != ((u8 *)arg0)[US_JP(0x137FB, 0x1373B)]) {
            step = 0x1E;
        } else {
            step = 0xFE;
        }
        for (j = 0; j < 5; j++) {
            *(u8 **)((u8 *)arg0 + 0xC + i * 0x18 + j * 4) = (u8 *)arg0 + US_JP(0x137FC, 0x1373C) + offset;
            offset += step;
        }
    }
}

void func_81307DC0(void *arg0, s32 arg1, s32 arg2, s32 arg3, void *arg4) {
    u8 *p;
    struct State {
    u8 pad0[US_JP(0x137A8, 0x136E8)];
    void * fA8;
    s32 fAC;
    void * fB0;
    s16 fB4;
    s16 fB6;
    u8 pad137B8[0x8];
    f32 fC0;
    f32 fC4;
    f32 fC8;
    f32 fCC;
    f32 fD0;
    s16 fD4;
    s16 fD6;
    u16 fD8;
    u8 pad137DA[0xE];
    s32 fE8;
    u8 pad137EC[0x8];
    u8 fF4;
    u8 fF5;
    u8 pad137F6[0x1];
    u8 fF7;
#ifdef VERSION_JP
    s8 fF8;
#else
    u8 fF8;
#endif
    u8 fF9;
    u8 fFA;
    u8 fFB;
    };

    s32 i;
    s32 j;
    u8 *q;
    ((struct State *)arg0)->fF9 = 0;
    ((struct State *)arg0)->fAC = arg1;
    ((struct State *)arg0)->fF7 = arg2;
    ((struct State *)arg0)->fF5 = 1;
    ((struct State *)arg0)->fB4 = 0;
    ((struct State *)arg0)->fB6 = 0;
    ((struct State *)arg0)->fF8 = arg3;
    ((struct State *)arg0)->fA8 = (u8 *)arg0 + 0x188;
    ((struct State *)arg0)->fD4 = 0;
    ((struct State *)arg0)->fD6 = 1;
    ((struct State *)arg0)->fD0 = 0.0f;
    ((struct State *)arg0)->fB0 = arg4;
    ((struct State *)arg0)->fC0 = 0.0f;
    ((struct State *)arg0)->fC8 = 0.0f;
    ((struct State *)arg0)->fC4 = 0.0f;
    ((struct State *)arg0)->fCC = 0.0f;
    ((struct State *)arg0)->fD8 = 0;
    ((struct State *)arg0)->fFA = 0;
#ifdef VERSION_JP
    ((struct State *)arg0)->fE8 = ((struct State *)arg0)->fF8 >= 0 && ((struct State *)arg0)->fF8 < 4 && GbSave_GetRecordListCount(((struct State *)arg0)->fF8, 0x21) >= 12;
#else
    ((struct State *)arg0)->fE8 = 1;
#endif
    p = (u8 *)arg0;
    if (*(s32 *)(p + US_JP(0x137E8, 0x13728))) ((struct State *)arg0)->fFB = 15;
    else ((struct State *)arg0)->fFB = 10;
    q = p;
    for (i = 0; i < 6; i++) {
        *(void **)(q + US_JP(0x33B0, 0x3390) + 0x178) = p + 0x188 + ((i + 1) % 6) * US_JP(0x33B0, 0x3390);
        *(void **)(q + US_JP(0x33B0, 0x3390) + 0x17C) = p + 0x188 + ((i + 5) % 6) * US_JP(0x33B0, 0x3390);
        q += US_JP(0x33B0, 0x3390);
    }
    func_81307D08(arg0);
    for (i = 15; i >= 0; i--) {
        if (func_81307600(arg0, i) > 0) {
            ((struct State *)arg0)->fF4 = i;
            ((struct State *)arg0)->fD8 |= 1 << i;
        }
    }
}

extern f32 func_816092FC(void);

// Adds this frame's step to D_81311F80 and returns 1 each time the total passes 30, keeping the
// remainder; returns 0 otherwise.
s32 func_81308014(void) {
    // Function-scope static: retail reloads its %hi for each access, which IDO does not
    // do for an extern or a file-scope static (both get one cached address register).
    static f32 D_81311F80 = 0.0f;

    D_81311F80 += func_816092FC();
    if (D_81311F80 > 30.0f) {
        D_81311F80 -= 30.0f;
        return 1;
    }
    return 0;
}

// IDO pads this object's .data section to 16 bytes, so the retail words at 0x81311F84-0x81311F8C
// are carried here to keep the following data blob in place. No code references them.
s32 D_81311F84[] = { 7680, 38400 };
f32 D_81311F8C = 0.43f;

extern void func_81605950(void);
extern void *func_8160771C(u16 arg0, u16 arg1, u16 arg2);
extern void func_816059CC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 *color);
extern s32 func_8130456C(void *, void *);
extern void Icon_Draw(s32 arg0, s32 arg1, u8 *arg2, s32 arg3, s32 arg4);
extern s32 func_81601EAC(u8, u8);
extern void func_81608550(s32, s32, s32, s32, f32);
extern void func_8160324C(f32 alpha);
extern void func_81603984(s32 arg0, s32 arg1);
extern void func_8160852C(void);
#define SCALE (*(f32 *)(arg0 + US_JP(0x137D0, 0x13710)))
#define OWNER (*(u8 **)(arg0 + US_JP(0x137AC, 0x136EC)) + US_JP(0x15370, 0x152B0))
#define sx (x0 + i * 0x80)
// Draws one page (four Pokemon) of the list at (x0, y), clipped to the list frame at (x1, y1).
void func_81308078(u8 *arg0, s16 x0, s16 y, s16 x1, s16 y1, F14Mon *arg5) {
    u8 col[4];
    s32 i;
    s32 item;
    char buf[0x1C];

    if (x1 + 0x224 < x0 || x0 + 0x224 < x1 || y + 0x28 < y1 || y1 + 0x9F < y) {
        return;
    }
    func_81605950();
    func_8160771C(*(u16 *)((u8 *)arg5 + US_JP(0x33AA, 0x338A)), *(u16 *)(arg0 + US_JP(0x137D8, 0x13718)), arg0[US_JP(0x137FB, 0x1373B)]);
    col[0] = 0;
    col[1] = 0;
    col[2] = 0;
    col[3] = SCALE * 100.0f / 16;
    for (i = 0; i < 4; i++) {
        if (sx > x1 + 0x224 || sx + 0x80 < x1) continue;
        if (arg5[i].species == 0) continue;
        if (func_81304678(OWNER, (u8 *)arg5 + i * US_JP(0xCE8, 0xCE0)) || !func_8130456C(OWNER, &arg5[i])) {
            col[3] = 0x32;
        } else {
            col[3] = 0x64;
        }
        func_816059CC(sx - 8, y - 6, 0x85, 0x34, col);
    }
    gSPDisplayList(D_800D0510++, D_80094E38);
    gDPSetEnvColor(D_800D0510++, 0xFF, 0xFF, 0xFF, SCALE * 255.0f / 16);
    for (i = 0; i < 4; i++) {
        if (sx <= x1 + 0x224 && sx + 0x80 >= x1) {
            if (arg5[i].species != 0) {
                Icon_Draw(sx + 2, y + 2, arg5[i].icon, 0, 1);
            }
        }
    }
    gSPDisplayList(D_800D0510++, D_80094F50);
    Font_ResetDrawState();
    Font_SetActive(4, 1);
    for (i = 0; i < 4; i++) {
        if (sx <= x1 + 0x224 && sx + 0x80 >= x1) {
            if (arg5[i].species != 0) {
                if (func_81304678(OWNER, (u8 *)arg5 + i * US_JP(0xCE8, 0xCE0))) {
                    // FAKE: empty then-branch (retail branch layout)
                } else {
                    if (func_8130456C(OWNER, &arg5[i])) {
                        Font_SetEnvColor(0xFF, 0xFF, 0xFF, (s32)(SCALE * 255.00f / 16));
                    } else {
                        Font_SetEnvColor(0x96, 0x96, 0x96, (s32)(SCALE * 255.000f / 16));
                    }
                    Font_SetActive(4, 1);
                    Font_Printf(sx + 0x29, y + 2, arg5[i].name);
                    Font_SetActive(4, -1);
                    sprintf(buf, "%s %d", Text_GetString(0xD, 0x15), arg5[i].level);
                    Font_Printf(sx + 0x29, y + 0x16, buf);
                }
            }
        }
    }
    Font_EndDraw();
    gSPDisplayList(D_800D0510++, D_80094E38);
    gDPSetEnvColor(D_800D0510++, 0xFF, 0xFF, 0xFF, SCALE * 255.0000f / 16);
    func_8160852C();
    if (arg5 == 0) {} // FAKE
    for (i = 0; i < 4; i++) {
        s32 species = arg5[i].species;
        item = arg5[i].item;
        if (!func_81304678(OWNER, (u8 *)&arg5[i])) {
            if (sx <= x1 + 0x224 && sx + 0x80 >= x1 && species != 0) {
                func_81608550(sx + 0x65, y + 0x16, item, func_81601EAC(item, species) != 0 && func_81304884(OWNER, item) == 0, SCALE / 16);
            }
        }
    }
    func_8160324C(SCALE / 16);
    for (i = 0; i < 4; i++) {
        if (func_81304678(OWNER, (u8 *)&arg5[i])) {
            func_81603984(x0 + i * 0x80 + 0x2D, y + 0xA);
        }
    }
}
#undef sx
#undef SCALE
#undef OWNER


extern void Gfx_SetScissorRect(Gfx **, s16, s16, s16, s16);
extern void func_816048E0(s32, s32, s32, s32, f32);
extern f32 (*D_8160BD00)(f32);
extern void func_81607408(void);
// Draws the list: three pages, sliding sideways while changing decks (state 7) or vertically while
// scrolling (state 8), then the cursor.
void func_8130881C(u8 *arg0, void *arg1) {
    f32 fx;
    f32 fy;
    s16 pos[2];
    f32 r;
    s32 x;
    s32 y;
    s32 s1;
    s32 i;
    u8 *s2;
    s16 t1;
    s32 sy; // unused, keeps the retail frame layout
    Gfx *gfx;
    u8 mode; // unused, keeps the retail frame layout
    f32 k;
    s32 sx;

    func_81306F74((unk_func_81306F74 *)arg0, pos);
    x = pos[0] + 0x1F;
    y = pos[1] + 0xB;
    func_8130728C(arg0, arg1, pos[0], pos[1]);
    if (func_81600DA8(arg1, arg0) == 0) {
        return;
    }
    func_813074E4(arg0, arg1, pos[0], pos[1]);
    Gfx_SetScissorRect(&D_800D0510, 0, 0, 0x280, 0x1E0);
    func_816048E0(pos[0], pos[1], 0x224, 0x9F, 0.0f);
    r = D_8160BD00((f32)*(s16 *)(arg0 + US_JP(0x137D4, 0x13714)) / (f32)*(s16 *)(arg0 + US_JP(0x137D6, 0x13716)));
    if (*(s16 *)(arg0 + US_JP(0x137D6, 0x13716)) < 0) {
        r = -r;
    }
    sx = arg0[US_JP(0x137F5, 0x13735)];
    switch (sx) {
    case 7:
        sx = (*(s16 *)(arg0 + US_JP(0x137D6, 0x13716)) > 0) ? 0x1FB : -0x1FB;
        Gfx_SetScissorRect(&D_800D0510, (s16)x, (s16)y, 0x1F5, 0x86);
        gfx = D_800D0510++;
        gfx->words.w0 = 0xDE000000; gfx->words.w1 = (u32)D_80094D90;
        Gfx_FillRectRgb((s16)((s16)(s32)((f32)x - 501.0f * r) - 6), (s16)y, 6, 0x86, 200, 200, 200);
        Gfx_FillRectRgb((s16)((s16)(s32)((f32)x - 501.0f * r) + 0x1F5), (s16)y, 6, 0x86, 200, 200, 200);
        if (D_800D0510) {} // FAKE
        if (D_800D0510 + 1) {} // FAKE
        if (D_800D0510 + 1) {} // FAKE
        if ((s16)y) {} // FAKE
        t1 = sx - (0 - (s16)(s32)((f32)x - 501.0f * r));
        for (i = 0, s1 = y, s2 = *(u8 **)(arg0 + US_JP(0x137A8, 0x136E8)); i < 0x8D; i += 0x2F) {
            func_81308078(arg0, t1, (s16)s1, pos[0], pos[1], (F14Mon *)s2);
            s1 += 0x2F;
            s2 = *(u8 **)(s2 + US_JP(0x33A0, 0x3380));
        }

        for (i = 0, s1 = y; i != 0x8D; i += 0x2F) {
            func_81308078(arg0, (s16)(s32)((f32)x - 501.0f * r), (s16)s1, pos[0], pos[1], (F14Mon *)s2);
            s1 += 0x2F;
            s2 = *(u8 **)(s2 + US_JP(0x33A0, 0x3380));
        }
        func_81607408();
        func_81307128((unk_func_81307128 *)arg0, pos[0], pos[1]);
        break;
    case 8:

        Gfx_SetScissorRect(&D_800D0510, (s16)x, (s16)y, 0x1F5, 0x86);
        if (*(s16 *)(arg0 + US_JP(0x137D6, 0x13716)) > 0) {
            s2 = *(u8 **)(*(u8 **)(arg0 + US_JP(0x137A8, 0x136E8)) + US_JP(0x33A4, 0x3384));
            s1 = (s16)(s32)((f32)y - 47.0f * r);
            for (i = 0; i != 0xBC; i += 0x2F) {
                func_81308078(arg0, (s16)x, (s16)(s1 + i), pos[0], pos[1], (F14Mon *)s2);
                s2 = *(u8 **)(s2 + US_JP(0x33A0, 0x3380));
            }
        } else {
            s2 = *(u8 **)(arg0 + US_JP(0x137A8, 0x136E8));
            s1 = (s16)(s32)((f32)y - 47.0f * r);
            for (i = 0; i != 0xBCU; i += 0x2F) {
                func_81308078(arg0, (s16)x, (s16)(s1 + i - 0x2F), pos[0], pos[1], (F14Mon *)s2);
                s2 = *(u8 **)(s2 + US_JP(0x33A0, 0x3380));
            }
        }
        Gfx_SetScissorRect(&D_800D0510, 0, 0, 0x280, 0x1E0);
        func_81307128((unk_func_81307128 *)arg0, pos[0], pos[1]);
        break;
    default:
        if ((s16)x) {} // FAKE
        s2 = *(u8 **)(arg0 + US_JP(0x137A8, 0x136E8));
        for (i = 0, s1 = y; i != 0x8DU; i += 0x2F) {
            func_81308078(arg0, (s16)x, (s16)s1, pos[0], pos[1], (F14Mon *)s2);
            s1 += 0x2F;
            s2 = *(u8 **)(s2 + US_JP(0x33A0, 0x3380));
        }
        func_81307128((unk_func_81307128 *)arg0, pos[0], pos[1]);
        break;
    }
    fx = (f32)(*(s16 *)(arg0 + US_JP(0x137B4, 0x136F4)) * 128 + x);
    fy = (f32)(*(s16 *)(arg0 + US_JP(0x137B6, 0x136F6)) * 47 + y);
    if (arg0[US_JP(0x137F5, 0x13735)] == 10) {
        k = (0.0f < r) ? -1.0f : 1.0f; fy += (r + k) * 47.0f;
    } else if (arg0[US_JP(0x137F5, 0x13735)] == 9) {
        k = (0.0f < r) ? -1.0f : 1.0f; fx += (r + k) * 128.0f;
    }
    switch (arg0[US_JP(0x137F5, 0x13735)]) {
    case 3:
    case 7:
    case 8:
    case 9:
    case 10:
        Ui_DrawGoldCorners((s32)fx, (s32)fy, 0x75, 0x28);
        break;
    default:
        break;
    }
    func_81307570(arg0, arg1, pos[0], pos[1]);
}

extern s32 func_8130F578(void *, s32 *);
extern s32 func_81304444(void *, void *, s32);
// State 11: the detail window is open on the selected Pokemon; 1 rents it, 2 backs out.
void func_81308E3C(void *arg0)
{
  struct W
  {
    u8 pad[US_JP(0x137E4, 0x13724)];
    s32 dirty;
    u8 gap[0xD];
    u8 state;
  };
  s32 value;
  s16 status;
  void *record;
  s32 result;
  u8 unused[8];
  result = func_8130F578(*((void **) (((u8 *) arg0) + US_JP(0x137AC, 0x136EC))), &value);
  status = result;
  if (result > 0)
  {
    func_81307204(*((void **) (((u8 *) arg0) + US_JP(0x137A8, 0x136E8))), *((s16 *) (((u8 *) arg0) + US_JP(0x137B6, 0x136F6))));
    ((struct W *) arg0)->state = 3;
  }
  if (status == 1)
  {
    ;
    if (func_81304444(((u8 *) (*((void **) (((u8 *) arg0) + US_JP(0x137AC, 0x136EC))))) + US_JP(0x15370, 0x152B0), ((*((s16 *) (((u8 *) arg0) + US_JP(0x137B4, 0x136F4)))) * US_JP(0xCE8, 0xCE0)) + ((u8 *) func_81307204(*((void **) (((u8 *) arg0) + US_JP(0x137A8, 0x136E8))), *((s16 *) (((u8 *) arg0) + US_JP(0x137B6, 0x136F6))))), value) != 0)
    {
      ((struct W *) arg0)->dirty = 1;
      ((struct W *) arg0)->state = 4;
    }
    ((struct W *) arg0)->state = 4;
  }
  else
    if (status == 2)
  {
    ((struct W *) arg0)->state = 3;
  }
}

/* mkdraft:func_81308F54 begin */
extern void func_8130EB04(void *, s32, void *, s32, s32, s16 *, s16 *, s32);
extern s32 func_8130456C(void *, void *);
extern s32 func_8160A920(u8 *);


// A: open the detail window on the Pokemon under the cursor, if it can be rented.
void func_81308F54(void *arg0) {
    u8 *table;
    s32 mode;
    s32 flags[8];
    s16 offset[4];
    s16 rect[4];
    s16 position[4];

    table = func_81307204(*(u8 **)((u8 *)arg0 + US_JP(0x137A8, 0x136E8)), *(s16 *)((u8 *)arg0 + US_JP(0x137B6, 0x136F6)));
    if (func_8130456C(
            *(u8 **)((u8 *)arg0 + US_JP(0x137AC, 0x136EC)) + US_JP(0x15370, 0x152B0),
            ((u8 (*)[US_JP(3304, 3296)])table)[*(s16 *)((u8 *)arg0 + US_JP(0x137B4, 0x136F4))]) != 0) {
        func_81306F74(arg0, offset);
        rect[0] = *(s16 *)((u8 *)arg0 + US_JP(0x137B4, 0x136F4)) * 128 + offset[0] + 31;
        rect[1] = *(s16 *)((u8 *)arg0 + US_JP(0x137B6, 0x136F6)) * 47 + offset[1] + 11;
        rect[2] = 117;
        rect[3] = 40;
        func_813049AC(*(u8 **)((u8 *)arg0 + US_JP(0x137AC, 0x136EC)) + US_JP(0x15370, 0x152B0), position);
        func_81304788(
            *(u8 **)((u8 *)arg0 + US_JP(0x137AC, 0x136EC)) + US_JP(0x15370, 0x152B0),
            flags, func_8160A920(*(u8 **)((u8 *)arg0 + US_JP(0x137AC, 0x136EC)) + US_JP(0x15370, 0x152B0)));
        mode = func_81302BB0(*(u8 **)((u8 *)arg0 + US_JP(0x137AC, 0x136EC)) + US_JP(0x15370, 0x152B0)) ? 0x98 : 0x92;
        func_8130EB04(
            *(u8 **)((u8 *)arg0 + US_JP(0x137AC, 0x136EC)),
            *(u8 *)((u8 *)arg0 + US_JP(0x137F7, 0x13737)),
            ((u8 (*)[US_JP(3304, 3296)])table)[*(s16 *)((u8 *)arg0 + US_JP(0x137B4, 0x136F4))], 0, flags, rect, position, mode);
        Audio_PlayCue(144);
        ((struct unk_tail *)arg0)->state = 11;
    } else {
        Audio_PlayCue(5);
    }
}
/* mkdraft:func_81308F54 end */

extern s32 func_8130437C(s32 arg0);
// B: take back the last pick, or leave the list when the party is empty.
void func_8130911C(void *arg0) {
    struct S { u8 pad0[US_JP(0x137AC, 0x136EC)]; s32 value; u8 gap0[0x20]; f32 fvalue; u8 gap1[0x10]; s32 flag; u8 gap2[0x8]; s32 flag2; u8 gap3[1]; u8 state; };
    struct S *s = arg0;
    s32 result = func_8130437C(s->value + US_JP(0x15370, 0x152B0));
    if (result == -1) {
        goto neg1;
    }
    if (result != 1) {
        goto end;
    }
    s->flag = 1;
    s->state = 4;
    Audio_PlayCue(3);
    goto end;
neg1:
    s->flag2 = 0;
    s->flag = 1;
    s->fvalue = 16.0f;
    s->state = 6;
    Audio_PlayCue(3);
end:
    ;
}

extern s32 func_813042E4(s32, void *);
// Start: confirm the party.
void func_813091E0(void *arg0) {
    struct S { u8 pad0[US_JP(0x137AC, 0x136EC)]; s32 value; u8 gap[0x34]; s32 flag; u8 gap1[0xD]; u8 state; };
    struct S *s = arg0;
    if (func_813042E4(s->value + US_JP(0x15370, 0x152B0), s) != 0) {
        s->flag = 1;
        s->state = 4;
        Audio_PlayCue(2);
    }
}

/* mkdraft:func_8130924C begin */


// R: the next deck that has rentable Pokemon. Each row remembers its scroll position in unk_01.
void func_8130924C(void *arg0) {
    struct S {
        u8 pad0[US_JP(0x137A8, 0x136E8)];
        void *resource;
        u8 gap0[0x28];
        s16 timer;
        s16 state;
        u8 gap1[4];
        s32 active;
        u8 gap2[0x14];
        u8 index;
        u8 flag;
        u8 gap3[3];
        u8 current;
    };
    s16 index;
    s16 start;
    // FAKE: unused slots. The retail frame is 0x38 bytes with the spilled entry pointer at
    // 0x24(sp), the struct base at 0x28(sp) and start at 0x34(sp); these two declared-after
    // locals hold 0x30(sp)/0x2C(sp). Without them start lands at 0x2C(sp) in a 0x30-byte frame.
    UNUSED s32 pad0;
    UNUSED s32 pad1;

    index = ((struct S *)arg0)->index;
    start = ((struct S *)arg0)->index;
    do {
        index = (index + 0x11) % 16;
    } while (index != start && ((unk_8130924C_entry *)arg0)[index].flag == 0);

    if (index != start) {
        ((struct S *)arg0)->index = index;
        ((struct S *)arg0)->resource = func_81307204(((struct S *)arg0)->resource, 3);
        ((unk_8130924C_entry *)arg0)[start].data = ((struct S *)arg0)->current;
        ((struct S *)arg0)->current = ((unk_8130924C_entry *)arg0)[index].data;
        Audio_PlayCue(10);
        func_81307C94(arg0);
        ((struct S *)arg0)->timer = 0;
        ((struct S *)arg0)->state = 0x12;
        ((struct S *)arg0)->flag = 7;
        ((struct S *)arg0)->active = 1;
    }
}
/* mkdraft:func_8130924C end */

/* mkdraft:func_81309394 begin */

// Record table at the object base: 0x18-byte entries. Byte 8 is the scan flag the do-while
// loop tests (a non-zero entry ends the search); byte 9 is copied to the object's 0x137F9 byte
// and is also where that byte is stored back, into the entry the scan started from.


void func_81309394(void *arg0) {
    struct S {
        u8 pad0[US_JP(0x137A8, 0x136E8)];
        void *resource;
        u8 gap0[0x28];
        s16 timer;
        s16 state;
        u8 gap1[8];
        s32 active;
        u8 gap2[0x10];
        u8 index;
        u8 flag;
        u8 gap3[3];
        u8 current;
    };
    s16 next;
    s16 start;
    // FAKE: unused slots. The retail frame is 0x38 bytes with the spilled entry pointer at
    // 0x24(sp), the struct base at 0x28(sp) and start at 0x34(sp); these two declared-after
    // locals hold 0x30(sp)/0x2C(sp). Without them start lands at 0x2C(sp) in a 0x30-byte frame
    // (diff score 26).
    UNUSED s32 pad0;
    UNUSED s32 pad1;

    next = ((struct S *)arg0)->index;
    start = ((struct S *)arg0)->index;
    do {
        next = (next + 0xF) % 16;
    } while (next != start && ((unk_8130924C_entry *)arg0)[next].flag == 0);

    if (next != start) {
        ((struct S *)arg0)->index = next;
        Audio_PlayCue(10);
        ((struct S *)arg0)->resource = func_81307204(((struct S *)arg0)->resource, 3);
        ((unk_8130924C_entry *)arg0)[start].data = ((struct S *)arg0)->current;
        ((struct S *)arg0)->current = ((unk_8130924C_entry *)arg0)[next].data;
        func_81307C94(arg0);
        ((struct S *)arg0)->timer = 0;
        ((struct S *)arg0)->state = -0x12;
        ((struct S *)arg0)->flag = 7;
        ((struct S *)arg0)->active = 1;
    }
}
/* mkdraft:func_81309394 end */

extern f32 func_816092FC(void);
// Left.
void func_813094E0(void *arg0) {
    struct S { u8 pad0[US_JP(0x137B4, 0x136F4)]; s16 count; u8 gap0[0x1E]; s16 x; s16 y; u8 gap1[0x1D]; u8 state; };
    struct S *s = arg0;
    s16 temp_v0;

    temp_v0 = s->count;
    if (temp_v0 > 0) {
        s->count = temp_v0 - 1;
        s->x = -1;
        s->y = -7;
        s->state = 9;
        Audio_PlayCue(1);
    }
}

// Right.
void func_81309550(void *arg0) {
    struct S { u8 pad0[US_JP(0x137B4, 0x136F4)]; s16 count; u8 gap0[0x1E]; s16 x; s16 y; u8 gap1[0x1D]; u8 state; };
    struct S *s = arg0;
    s16 temp_v0;

    temp_v0 = s->count;
    if (temp_v0 < 3) {
        s->count = temp_v0 + 1;
        s->x = 1;
        s->y = 7;
        s->state = 9;
        Audio_PlayCue(1);
    }
}


// Shared fragment-unit state. arg0 is the unit; the record chain head is at
// 0x137A8, and each record links to the next through its +0x33A4 pointer
// (func_81307C94 walks the same records through +0x33A0). The small
// counter/value/flag block at 0x137D4..0x137F9 is also written by
// func_813094E0 and func_81309550.


void func_813095C4(void *arg0, u16 arg1, s32 arg2) {
    typedef struct {
        u8 pad0[US_JP(0x137A8, 0x136E8)];
        u8 *data;
        u8 pad1[US_JP(0x137D4, 0x13714) - US_JP(0x137AC, 0x136EC)];
        s16 value;
        s16 flag;
        u8 pad2[US_JP(0x137F5, 0x13735) - US_JP(0x137D8, 0x13718)];
        u8 mode;
        u8 pad3[US_JP(0x137F9, 0x13739) - US_JP(0x137F6, 0x13736)];
        u8 count;
    } State;
    State *s = arg0;

    if (s->count > 0) {
        if (func_8130785C(arg0, *(void **)(s->data + US_JP(0x33A4, 0x3384)), s->count - 1)) {
            Audio_PlayCue(1);
            s->count--;
            s->data = *(void **)(s->data + US_JP(0x33A4, 0x3384));
            if (arg2 != 0) {
                s->value += arg1;
            } else {
                s->value = 0;
            }
            s->flag = -arg1;
            s->mode = 8;
        }
    }
}

// Up: the cursor, or the pages once it is at the top.
void func_813096B4(void *arg0) {
    struct S { u8 pad0[US_JP(0x137B6, 0x136F6)]; s16 count; u8 gap0[0x1C]; s16 x; s16 y; u8 gap1[0x1D]; u8 state; };
    struct S *s = arg0;
    s16 temp_v0;

    temp_v0 = s->count;
    if (temp_v0 != 0) {
        s->count = temp_v0 - 1;
        s->x = -1;
        s->y = -2;
        s->state = 10;
        Audio_PlayCue(1);
    } else {
        func_813095C4(arg0, 8, 0);
    }
}

/* mkdraft:func_81309740 begin */


// Scrolls the pages down one.
void func_81309740(void *arg0, s32 arg1, s32 arg2) {
    typedef struct {
        u8 pad[US_JP(0x137A8, 0x136E8)];
        void *value;
        u8 gap0[0x28];
        s16 timer;
        s16 delay;
        u8 gap1[0x1D];
        u8 flag;
        u8 gap2[3];
        u8 count;
    } State;
    State *state = (State *)((u8 *)arg0);
    if (func_8130785C(((u8 *)arg0), func_81307204(state->value, 3), (s32)(state->count + 3)) != 0) {
        Audio_PlayCue(1);
        state->count++;
        state->value = *(void **)((u8 *)state->value + US_JP(0x33A0, 0x3380));
        state->timer = (arg2 != 0) ? (state->timer - (u16)arg1) : 0;
        state->delay = (u16)arg1;
        state->flag = 8;
    }
}
/* mkdraft:func_81309740 end */

// Down: the cursor, or the pages once it is at the bottom.
void func_81309820(void *arg0) {
    struct unk_func_81309820 {
        u8 unk_00000[US_JP(79798, 79606)];
        s16 unk_137B6;
        u8 unk_137B8[28];
        s16 unk_137D4;
        s16 unk_137D6;
        u8 unk_137D8[29];
        u8 unk_137F5;
    };
    struct unk_func_81309820 *var_a3 = arg0;
    s16 var_v0 = var_a3->unk_137B6;

    if (var_v0 < 2) {
        var_a3->unk_137B6 = var_v0 + 1;
        var_a3->unk_137D4 = 1;
        var_a3->unk_137D6 = 2;
        var_a3->unk_137F5 = 10;
        Audio_PlayCue(1);
    } else {
        func_81309740(arg0, 8, 0);
    }
}

// C-right: cycles the sort order and goes back to the top.
void func_813098B0(void *arg0) {
    struct S { u8 pad0[US_JP(0x137B4, 0x136F4)]; s16 count; s16 count2; u8 gap[0x41]; u8 value; };
    struct S *s = arg0;

    D_8009F860 += 1;
    s->count = 0;
    s->count2 = 0;
    s->value = 0;
    if (D_8009F860 >= 4) {
        D_8009F860 = 1;
    }
    func_81307C94(arg0);
    Audio_PlayCue(0x12);
}


// State 3: input.
void func_81309928(struct State *arg0) {
    struct State { u8 pad[US_JP(0x137D0, 0x13710)]; f32 value; u8 gap[0x10]; s32 dirty; u8 gap2[0xF]; u8 idx; };
    u8 *record;
    u16 a1;
    s32 v1;
    record = ((u8 *)D_800CE060) + arg0->idx * 0x28;
    a1 = *(u16 *)(record + 0xC);
    arg0->value = 16.0f;
    v1 = *(u16 *)(record + 0xC);
    if (v1 & 0x8000) { func_81308F54(arg0); }
    else if (v1 & 0x4000) { func_8130911C(arg0); }
    else if (v1 & 0x1000) { func_813091E0(arg0); }
    else if (a1 & 0x10) { func_8130924C(arg0); }
    else if (a1 & 0x20) { func_81309394(arg0); }
    else if (v1 & 0x200) { func_813094E0(arg0); }
    else if (v1 & 0x100) { func_81309550(arg0); }
    else if (v1 & 0x800) { func_813096B4(arg0); }
    else if (v1 & 0x400) { func_81309820(arg0); }
    else if (v1 & 0x8) { func_813095C4(arg0, 2, 0); }
    else if (v1 & 0x4) { func_81309740(arg0, 2, 0); }
    else if (a1 & 0x1) { func_813098B0(arg0); }
    arg0->dirty = 1;
}

void func_81309ACC(u8 *arg0) {
    *(f32 *)(arg0 + US_JP(0x137D0, 0x13710)) = 0.0f;
}

extern f32 func_816092FC(void);

// States 7-10: run the slide; when it ends, keep going if the button is still held.
void func_81309AE0(void *arg0) {
    struct State {
        u8 pad0[US_JP(0x137D4, 0x13714)];
        s16 current;
        s16 target;
        u8 padD8[0xC];
        s32 dirty;
        u8 padE8[0xD];
        u8 mode;
        u8 padF6;
        u8 index;
    };
    u8 *record;
    s32 mode;

    record = ((u8 *)D_800CE060) + ((struct State *)arg0)->index * 0x28;
    mode = ((struct State *)arg0)->mode;
    if (((struct State *)arg0)->target > 0) {
        ((struct State *)arg0)->current += func_816092FC();
        if (((struct State *)arg0)->current >= ((struct State *)arg0)->target) {
            ((struct State *)arg0)->mode = 3;
            if (mode == 8) {
                
                if ((*(u16 *)(record + 0xC)) & 4) {
                    func_81309740(arg0, 2, 1);
                } else if ((*(u16 *)(record + 0xC)) & 0x400) {
                    func_81309740(arg0, 8, 1);
                }
            }
            if (mode == 7) {
                if (*(u16 *)(record + 6) & 0x10) {
                    func_8130924C(arg0);
                }
            }
        }
    } else {
        ((struct State *)arg0)->current = ((struct State *)arg0)->current - func_816092FC();
        if (((struct State *)arg0)->current <= ((struct State *)arg0)->target) {
            ((struct State *)arg0)->mode = 3;
            if (mode == 8) {
                
                if ((*(u16 *)(record + 0xC)) & 8) {
                    func_813095C4(arg0, 2, 1);
                } else if ((*(u16 *)(record + 0xC)) & 0x800) {
                    func_813095C4(arg0, 8, 1);
                }
            }
            if (mode == 7) {
                if (*(u16 *)(record + 6) & 0x20) {
                    func_81309394(arg0);
                }
            }
        }
    }
    ((struct State *)arg0)->dirty = 1;
}

void func_81309D00(u32 arg0)
{
    int new_var;
    u8 *p = (u8 *)((u32)arg0);
    u8 v = p[US_JP(0x137FA, 0x1373A)];

    if (v)
    {
        p[US_JP(0x137F5, 0x13735)] = v;
        new_var = US_JP(0x137FA, 0x1373A);
        if (0) { }
        p[new_var] = 0;
    }
}

extern f32 func_816092FC(void);
// State 5: open.
void func_81309D34(void *arg0) {
    struct S { u8 pad[US_JP(0x137D0, 0x13710)]; f32 value; };
    struct T { u8 pad[US_JP(0x137F5, 0x13735)]; u8 state; };
    struct U { u8 pad[US_JP(0x137E4, 0x13724)]; s32 flag; };
    struct S *s = (struct S *)arg0;
    s->value += func_816092FC();
    if (s->value <= 0.0f) s->value = 0.0f;
    else if (s->value >= 16.0f) { s->value = 16.0f; ((struct T *)arg0)->state = 4; }
    ((struct U *)arg0)->flag = 1;
}

extern f32 func_816092FC(void);
// State 6: close.
void func_81309DD8(void *arg0) {
    struct S { u8 pad0[US_JP(0x137D0, 0x13710)]; f32 value; u8 gap0[0x10]; s32 status; u8 gap1[0xD]; u8 state; };
    struct S *s = arg0;
    f32 temp_fv1;

    s->value = (f32)(s->value - func_816092FC());
    temp_fv1 = s->value;
    if (temp_fv1 <= 0.0f) {
        s->state = 2;
        s->value = 0.0f;
    } else if (temp_fv1 >= 16.0f) {
        s->value = 16.0f;
    }
    s->status = 1;
}

f32 func_81309E80(f32 arg0) {
    f32 result;
    if (arg0 > 0.0f) {
        result = arg0;
    } else {
        result = -arg0;
    }
    return result;
}

extern f32 func_816092FC(void);
// Eases the deck arrows out (x: left, y: right) after a deck change and back in.
void func_81309EB0(void *arg0) {
    struct S { u8 pad[US_JP(0x137C0, 0x13700)]; f32 x; u8 pad4[4]; f32 y; u8 pad10[0x10]; s32 fy; s32 fx; };
    struct S *s = arg0;
    f32 dummy, tx, ty, step;
    tx = s->fx ? D_81311F90 : 0.0f;
    ty = s->fy ? D_81311F90 : 0.0f;
    step = func_816092FC() * D_81311F9C;
    if (func_81309E80(s->y - ty) < step) {
        s->y = ty;
        s->fy = 0;
    } else if (ty < s->y) {
        s->y -= step;
    } else {
        s->y += step;
    }
    if (func_81309E80(s->x - tx) < step) {
        s->x = tx;
        s->fx = 0;
    } else if (tx < s->x) {
        s->x -= step;
    } else {
        s->x += step;
    }
}

extern void func_81600A34(void *, void *, s32, s32, s32, s32, s32);
extern void func_81606E84(s16 *, s32, s32, f32, s32);
#define ST(t, off) (*(t *)((u8 *)arg0 + (off)))

void func_8130A044(void *arg0, void *arg1) {
    s32 pad0[2];
    s32 dirty;
    s32 prev;
    s32 mode;
    s32 pad1;
    s16 pos[2];
    s32 pad2;
    s32 x;
    s32 y;
    s16 rect[4];

    dirty = 0;
    prev = D_8009F860;
    mode = ST(u8, US_JP(0x137F5, 0x13735));
    switch (ST(u8, US_JP(0x137F5, 0x13735))) {
        case 1:
        case 2:
            func_81309ACC(arg0);
            return;
        case 4:
            func_81309D00((u32)arg0);
            break;
        case 5:
            func_81309D34(arg0);
            dirty = 1;
            break;
        case 6:
            func_81309DD8(arg0);
            dirty = 1;
            break;
        case 3:
            func_81309928(arg0);
            dirty = 1;
            break;
        case 11:
            func_81308E3C(arg0);
            break;
        case 7:
        case 8:
        case 9:
        case 10:
            func_81309AE0(arg0);
            dirty = 1;
            break;
    }
    func_81309EB0(arg0);
    if (dirty == 0 && ST(s32, US_JP(0x137E4, 0x13724)) != 0) {
        dirty = 1;
        ((F8130A044_State *)arg0)->unk_137E4 = 0;
    }
    func_81306F74(arg0, pos);
    x = pos[0];
    y = pos[1];
    if (func_81307228(arg0) != 0) {
        func_81600A34(arg1, (void *)0x54455854, ST(u8, US_JP(0x137F5, 0x13735)) == 7 || prev != D_8009F860 || mode != ST(u8, US_JP(0x137F5, 0x13735)), x - 0x2F, y - 0x37, 0x280, 0x10);
    }
    func_81600A34(arg1, (void *)0x424F5853, 0, ((ST(s32, US_JP(0x137E8, 0x13728)) != 0) ? 0x30 : 0x57) + x, func_81306F20(arg0) + y - 0x20, (ST(s32, US_JP(0x137E8, 0x13728)) != 0) ? 0x1C4 : 0x178, 0x17);
    func_81600A34(arg1, (void *)0x4C5F4254, 0, (s32)((f32)(((ST(s32, US_JP(0x137E8, 0x13728)) != 0) ? 7 : 0x2E) + x) - ST(f32, US_JP(0x137C0, 0x13700))), func_81306F20(arg0) + y - 0x23, 0x20, 0x18);
    func_81600A34(arg1, (void *)0x525F4254, 0, (s32)(ST(f32, US_JP(0x137C8, 0x13708)) + (f32)(((ST(s32, US_JP(0x137E8, 0x13728)) != 0) ? 0x1F9 : 0x1D4) + x)), func_81306F20(arg0) + y - 0x23, 0x20, 0x18);
    ((F8130A044_State *)arg0)->unk_137BC = ST(f32, US_JP(0x137BC, 0x136FC)) + ((f32)ST(u8, US_JP(0x137F4, 0x13734)) - ST(f32, US_JP(0x137BC, 0x136FC))) * 0.4f;
    func_81606E84(rect, ((ST(s32, US_JP(0x137E8, 0x13728)) != 0) ? 0x30 : 0x57) + x, func_81306F20(arg0) + y - 0x20, ST(f32, US_JP(0x137BC, 0x136FC)), ST(s32, US_JP(0x137E8, 0x13728)));
    func_81600A34(arg1, (void *)0x494E4449, 0, rect[0], rect[1], rect[2], rect[3]);
    func_81600A34(arg1, arg0, dirty, x, y, 0x224, 0x9F);
}
#undef ST

// Opens the rental list from the rectangle arg3.
s32 func_8130A460(void *arg0, s32 arg1, s32 arg2, void *arg3) {
    struct Copy { u8 bytes[8]; };
    struct State {
        u8 pad0[US_JP(0x137B8, 0x136F8)];
        f32 b8;
        f32 bc;
        f32 c0;
        f32 c4;
        f32 c8;
        f32 cc;
        f32 d0;
        u8 padD4[8];
        s32 dc;
        s32 e0;
        u8 padE4[8];
        s32 ec;
        s32 f0;
        u8 f4;
        u8 f5;
    };

    ((struct State *)arg0)->f5 = 5;
    ((struct State *)arg0)->d0 = 0.0f;
    ((struct State *)arg0)->b8 = 0.0f;
    ((struct State *)arg0)->bc = (f32)(u32)((struct State *)arg0)->f4;
    ((struct State *)arg0)->c0 = 0.0f;
    ((struct State *)arg0)->c8 = 0.0f;
    ((struct State *)arg0)->c4 = 0.0f;
    ((struct State *)arg0)->cc = 0.0f;
    ((struct State *)arg0)->dc = 0;
    ((struct State *)arg0)->e0 = 0;
    *(struct Copy *)arg0 = *(struct Copy *)arg3;
    ((struct State *)arg0)->ec = arg1;
    ((struct State *)arg0)->f0 = arg2;
    func_81307C94(arg0);
    func_8130707C(arg0, 1);
    return 1;
}

// Closes the rental list (from state 4).
s32 func_8130A570(void *arg0, s32 arg1) {
    struct S { u8 pad0[US_JP(0x137F0, 0x13730)]; s32 value; u8 gap0; u8 state; u8 gap1[4]; u8 mode; };
    struct S *s = arg0;

    if (s->state != 4) {
        return 0;
    }
    s->value = arg1;
    s->mode = 6;
    func_8130707C(arg0, 0);
    return 1;
}

void func_8130A5D0(u8 *arg0) {
    *(s32 *)(arg0 + US_JP(0x137E4, 0x13724)) = 1;
}

extern s32 func_8130456C(void *, void *);
void func_8130A5E4(arg0)
void *arg0;
{
    struct S { u8 pad[US_JP(0x137A8, 0x136E8)]; void *list; s32 base; u8 gap[4]; s16 index; s16 row; };
    struct S *s;
    s32 count;
    for (count = 0; count != 12; count++) {
        void *item = func_81307204(((struct S *)arg0)->list, ((struct S *)arg0)->row);
        if (func_8130456C((u8 *)((struct S *)arg0)->base + US_JP(0x15370, 0x152B0), (u8 *)item + ((struct S *)arg0)->index * US_JP(0xCE8, 0xCE0)) != 0) break;
        ((struct S *)arg0)->index += 1;
        if (((struct S *)arg0)->index == 4) { ((struct S *)arg0)->index = 0; ((struct S *)arg0)->row = (((struct S *)arg0)->row + 1) % 3; }
    }
}

// Back to input after a pick (from state 4).
s32 func_8130A708(u8 *arg0) {
  u8 *new_var;
  int new_var2;
  u8 *state = arg0 + US_JP(0x137F5, 0x13735);
  int new_var3;
  new_var3 = US_JP(0x137FA, 0x1373A);
  new_var = state;
  if ((*new_var) == 4) {
    func_8130A5E4();
    arg0[new_var3] = 3;
    new_var2 = 1;
    return new_var2;
  }
  return 0;
}

s32 func_8130A760(const u8 *arg0) {
    return ((arg0[US_JP(0x137F5, 0x13735)] ^ 2) == 0);
}

/* mkdraft:func_8130A778 begin */


// Sorts sort order arg1 of a row by callback(species): a bubble sort that permutes items[arg1].
void func_8130A778(u8 *arg0, s32 arg1, u8 (*callback)(u8)) {
    u8 buffer[0x100];
    s32 i;
    s32 j;
    u8 value;
    u8 tmp;

    for (i = 0; i < arg0[0]; i++) {
        buffer[i] = callback(((u8 **) (arg0 + 4))[0][i]);
    }
    for (i = 0; i < arg0[0]; i++) {
        for (j = arg0[0] - 1; j > 0; j--) {
            if (buffer[j] < buffer[j - 1]) {
                tmp = buffer[j];
                value = ((u8 **) (arg0 + 4))[arg1][j];
                buffer[j] = buffer[j - 1];
                ((u8 **) (arg0 + 4))[arg1][j] = ((u8 **) (arg0 + 4))[arg1][j - 1];
                buffer[j - 1] = tmp;
                ((u8 **) (arg0 + 4))[arg1][j - 1] = value;
            }
        }
    }
}
/* mkdraft:func_8130A778 end */

u8 func_8130A880(u8 arg0) {
    return arg0;
}

void func_8130A88C(u8 *arg0) {
    func_8130A778(arg0, 2, func_8130A880);
    func_8130A778(arg0, 3, Pokemon_GetJohtoDexNumber);
    func_8130A778(arg0, 4, Species_GetNameRank);
}
