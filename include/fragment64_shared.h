#ifndef FRAGMENT64_SHARED_H
#define FRAGMENT64_SHARED_H

#include "global.h"
#include "geo.h"

/*
 * Entry of the update list run by func_87F0277C (//@src/fragments/minigame_shared_library/fragment64_324FB0.c): for each
 * entry with bit 0 of unk_0C set it calls unk_08 and increments unk_1C. D_87F119DC is the entry being
 * updated; the update callbacks of fragments 49-64 read their entry through it. unk_20 points to
 * data owned by the entry's fragment. Layout from the accesses in those fragments; unlisted bytes
 * are not accessed through D_87F119DC.
 */
typedef struct unk_func_87F0277C {
    /* 0x00 */ struct unk_func_87F0277C *unk_00;
    /* 0x04 */ struct unk_func_87F0277C *unk_04;
    /* 0x08 */ void (*unk_08)(void);
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ S1_Vec3f unk_10;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ void *unk_20;
    /* 0x24 */ u8 unk_24;
    /* 0x25 */ u8 unk_25;
    /* 0x26 */ char unk_26[0x12];
    /* 0x38 */ void *unk_38;
    /* 0x3C */ char unk_3C[0x4];
    /* 0x40 */ u8 unk_40;
    /* 0x41 */ u8 unk_41;
    /* 0x42 */ S1_Vec3s unk_42;
    /* 0x48 */ S1_Vec3f unk_48;
    /* 0x54 */ S1_Vec3f unk_54;
    /* 0x60 */ u8 unk_60;
    /* 0x61 */ u8 unk_61;
    /* 0x62 */ u8 unk_62;
    /* 0x63 */ u8 unk_63;
    /* 0x64 */ s16 unk_64;
    /* 0x66 */ char unk_66[0x2];
    /* 0x68 */ void *unk_68;
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ char unk_70[0xC];
    /* 0x7C */ s32 unk_7C;
    /* 0x80 */ char unk_80[0x44];
    /* 0xC4 */ s32 unk_C4;
} unk_func_87F0277C;

extern unk_func_87F0277C *D_87F119DC;

/* Queue state func_87F0277C (//@src/fragments/minigame_shared_library/fragment64_324FB0.c) stores in D_87F119D8;
 * its type is unknown. */
extern void *D_87F119D8;


/* Byte buffer in fragment 64's overlay that fragments 47-61 pass to ModelRenderer_AttachDisplayObjectTo/func_87F0252C
 * (every use is address-only). */
extern u8 D_87F15B70[];

/* Scene buffer passed as the output buffer to func_87F0D48C in fragments 49/59 (decayed);
 * fragment64 hands its address to GeoNode_CreateContainer/func_87F029EC. */
extern u8 D_87F119C0[];

/* Accessed through D_87F11980 in fragment 64; fields are the offsets those accesses use. */
typedef struct unk_D_87F11980 {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ void *tree; // UiScript_Build
    /* 0x08 */ char unk_08[0x4];
    /* 0x0C */ s32 selected; // 1..3
    /* 0x10 */ u32 flags; // 0x10000000: reset on the next update (save the controllers' flags)
    /* 0x14 */ char unk_14[0x4];
    /* 0x18 */ void *unk_18;
    /* 0x1C */ char unk_1C[0xC];
    /* 0x28 */ u8 alpha; // fades in by 0x14 a frame up to 0xB4
} unk_D_87F11980;
extern unk_D_87F11980 *D_87F11980;
#endif // FRAGMENT64_SHARED_H
