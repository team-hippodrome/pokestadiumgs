#include "global.h"
#include "74020.h"
extern void _bzero(void *dst, s32 size);


// Name orders: D_8009F87F holds the Pokemon in name order ([rank] = species, rank 1 first; 253 ranks: the 251
// Pokemon, "???" (252) last and the Egg (253) where its name falls), D_8009F97F each species' rank. Moves
// (D_8009FA7F / D_8009FB7B) and items (D_8009FC77 / D_8009FD73) follow; D_8009FE6F / D_8009FF6B is another order of
// 250 ids that no code reads. Each language's build has its own tables.

// The species at name rank arg0
u8 func_80073420(u8 arg0) { extern u8 D_8009F87F[]; if (arg0 > 0 && arg0 < 0xFE) return D_8009F87F[arg0]; return 0; }

// The name rank of species arg0
u8 func_80073450(u8 arg0) { extern u8 D_8009F97F[]; if (arg0 > 0 && arg0 < 0xFE) return D_8009F97F[arg0]; return 0; }

// The species at name rank arg0 in the order without the Egg (the rules panel's and rule editor's species grids);
// 0x32 is the Egg's rank in the US tables.
extern u8 D_8009F87F[]; extern u8 D_8009F880[];
/* Returns the species at name rank arg0 (1-251) in the Pokemon name order without the Egg: ranks from 0x32 (the
 * Egg's US rank) on read one entry further in D_8009F87F. The rules viewer and rules editor build species grids with it. */
u8 NameOrder_SpeciesAtRankWithoutEgg(u8 arg0) {
    s32 index = arg0;
    if (arg0 > 0) {
        if (index < 0x32) return D_8009F87F[index];
        if (arg0 < 0xFC) return D_8009F880[arg0];
    }
    return 0;
}

// The name rank of species arg0 in the order without the Egg (ranks after the Egg's US rank 0x32 move up one).
extern u8 D_8009F87F[];
extern u8 D_8009F880[];
u8 func_800734CC(u8 arg0) {
    s32 index = arg0;
    u8 result = 0;
    if ((arg0 > 0) && (arg0 < 0xFC)) {
        result = D_8009F97F[index];
        if (result >= 0x33) result--;
    }
    return result;
}

u8 func_80073510(u8 arg0) { extern u8 D_8009FA7F[]; if (arg0 > 0 && arg0 < 0xFC) return D_8009FA7F[arg0]; return 0; }

u8 func_80073540(u8 arg0) { extern u8 D_8009FB7B[]; if (arg0 > 0 && arg0 < 0xFC) return D_8009FB7B[arg0]; return 0; }

u8 func_80073570(u8 arg0) { extern u8 D_8009FC77[]; if (arg0 > 0 && arg0 < 0xFB) return D_8009FC77[arg0]; return 0; }

u8 func_800735A0(u8 arg0) { extern u8 D_8009FD73[]; if (arg0 > 0 && arg0 < 0xFB) return D_8009FD73[arg0]; return 0; }

u8 func_800735D0(u8 arg0) { extern u8 D_8009FE6F[]; if (arg0 > 0 && arg0 < 0xFB) return D_8009FE6F[arg0]; return 0; }

u8 func_80073600(u8 arg0) {
    if (arg0 > 0 && arg0 < 0xFB) return D_8009FF6B[arg0];
    return 0;
}
void func_80073600_padding(void) {}


typedef struct SortKeyChar {
    /* 0x0 */ u8 base;
    /* 0x1 */ u8 accent : 7;
    /* 0x1 */ u8 lower : 1;
} SortKeyChar; /* size = 0x2 */

extern SortKeyChar D_800A0068;
extern SortKeyChar D_800A006C;
extern SortKeyChar D_800A0070;
extern SortKeyChar D_800A0074;
extern SortKeyChar D_800A0078;

/* Converts string arg0 into up to arg2 sort-key characters at arg1: lowercase letters become uppercase with the
 * lowercase bit, accented letters (umlauts) become their base letter with accent 5, and 0xBC/0xBD/0xDF expand to two
 * entries from D_800A0068-D_800A0078. func_80073828 compares strings with these keys. */
s32 Text_BuildSortKey(u8 *arg0, SortKeyChar *arg1, s32 arg2)
{
  s32 i = 0;
  s8 value = arg0[0];
  while ((value != 0) && (i < arg2))
  {
    if ((value >= 0x61) && (value < 0x7B))
    {
      arg1[i].base = value - 0x20;
      arg1[i].accent = 0;
      arg1[i].lower = 1;
      i++;
    }
    else
    {
      switch (value)
      {
        case 0xE4:
          arg1[i].lower = 1;
        case 0xC4:
          arg1[i].base = 0x41;
          arg1[i].accent = 5;
          i++;
          break;

        case 0xF6:
          arg1[i].lower = 1;
        case 0xD6:
          arg1[i].base = 0x4F;
          arg1[i].accent = 5;
          i++;
          break;

        case 0xFC:
          arg1[i].lower = 1;
        case 0xDC:
          arg1[i].base = 0x55;
          arg1[i].accent = 5;
          i++;
          break;

        case 0xDF:
          arg1[i] = D_800A0078;
          arg1[i + 1] = D_800A0078;
          i += 2;
          break;

        case 0xBC:
          arg1[i] = D_800A0068;
          arg1[i + 1] = D_800A006C;
          i += 2;
          break;

        case 0xBD:
          arg1[i] = D_800A0070;
          arg1[i + 1] = D_800A0074;
          i += 2;
          break;

        default:
          arg1[i].base = value;
          i++;
          break;
      }
    }
    value = arg0[1];
    arg0++;
  }
}

s32 Text_BuildSortKey(u8 *arg0, SortKeyChar *arg1, s32 arg2);

s32 func_80073828(s8 *str1, s8 *str2) {
    s32 i;
    SortKeyChar buf1[0x80];
    SortKeyChar buf2[0x80];

    _bzero(buf1, sizeof(buf1));
    Text_BuildSortKey(str1, buf1, 0x80);
    _bzero(buf2, sizeof(buf2));
    Text_BuildSortKey(str2, buf2, 0x80);

    for (i = 0; i < 0x80 && buf1[i].base != 0; i++) {
        if (buf2[i].base < buf1[i].base) {
            return 1;
        }
        if (buf1[i].base < buf2[i].base) {
            return -1;
        }
    }

    if (buf2[i].base != 0) {
        return 1;
    }

    for (i = 0; i < 0x80 && buf1[i].base != 0; i++) {
        if (buf2[i].accent < buf1[i].accent) {
            return 1;
        }
        if (buf1[i].accent < buf2[i].accent) {
            return -1;
        }
    }

    for (i = 0; i < 0x80 && buf1[i].base != 0; i++) {
        if (buf2[i].lower < buf1[i].lower) {
            return 1;
        }
        if (buf1[i].lower < buf2[i].lower) {
            return -1;
        }
    }

    return 0;
}

/* mkdraft:Text_EucToShiftJis begin */

// Converts one EUC/JIS byte pair to Shift-JIS into arg1 (or D_8012B410 when arg1
// is NULL) and returns arg1. Bytes below 0x80 are copied through; a lead byte
// >= 0x80 with a zero trail byte ends the output.


/* Converts the EUC-JP string arg0 to Shift-JIS in arg1 (D_8012B410 when NULL) and returns arg1. Bytes below 0x80
 * copy through; a lead byte with a zero trail byte ends the output. */
s8 *Text_EucToShiftJis(u8 *arg0, s8 *arg1) {
    s8 *p;
    u8 c;
    u8 d;
    s32 t;
    u8 base;

    if (arg1 == NULL) {
        arg1 = &D_8012B410;
    }
    c = *arg0;
    p = arg1;
    arg0++;
    while (c != 0) {
        if (c < 0x80) {
            *p = c;
            p++;
        } else {
            t = c;
            d = *arg0++;
            if (d == 0) {
                break;
            }
            c &= 0x7F;
            d &= 0x7F;
            t = (c & 1) ? ((d < 0x60) ? 0x1F : 0x20) : 0x7E;
            d += t;
            if (c < 0x5F) {
                base = 0x71;
            } else {
                base = 0xB1;
            }
            c = base + (c - 1) / 2;
            *p = c;
            p[1] = d;

            p += 2;
        }
        c = *arg0;
        arg0++;
    }
    *p = 0;
    return arg1;
}
/* mkdraft:Text_EucToShiftJis end */

