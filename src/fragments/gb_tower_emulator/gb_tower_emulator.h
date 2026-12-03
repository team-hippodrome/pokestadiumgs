#ifndef _GB_TOWER_EMULATOR_H_
#define _GB_TOWER_EMULATOR_H_

#include "global.h"

// Per-session emulator state. The Transfer Pak functions pass &pfs and &status to the
// libultra osGbpak* calls, and the handwritten core (gb_tower_emulator_core) keeps a
// pointer to it in $gp. Stadium 1's equivalent is unk_D_8122B2C0 (different layout).
typedef struct GbEmuContext {
    /* 0x0000 */ u8 unk_0000[0x5C84];
    /* 0x5C84 */ OSPfs pfs;
    /* 0x5CEC */ u8 unk_5CEC[0x5F];
    /* 0x5D4B */ u8 status;
} GbEmuContext;

#endif
