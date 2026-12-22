#include "global.h"
#include "fragment79.h"
#include "geo.h"

/* mkdraft:func_84105120 begin */
extern s32 D_84190188;
extern s32 D_841901A8;

// as1 orders the independent instructions of one block by the .loc line of the
// statement each came from, and statements on equal lines keep ugen order. ugen
// emits the `sw $zero, D_841901A8` store before the 0xFF `li`, so the li takes
// retail's position (after the byte pointer's address add, before that store)
// only when its line is later than the pointer's and no later than the store's.
// These directives pin those line numbers to this text instead of to the file
// position, so the schedule does not change when the function moves; the first
// anchors the body, the second is the line of the first 0xFF store.
//@{matching_notes/IDO_TRICKS.md}
#line 21

void func_84105120(void) {
    u8 *c = (u8 *)(&D_84190218);

    D_84190180 = 0;
    D_84190184 = 0;
    D_84190190 = 0;
    D_84190188 = 0;
    *(f32 *)((u8 *)(&D_84190078) + 0x0) = 1.0f;
    *(f32 *)((u8 *)(&D_84190078) + 0x4) = 1.0f;
    *(f32 *)((u8 *)(&D_84190078) + 0x8) = 1.0f;
    D_841901A8 = 0;
#line 26
    c[0] = 0xFF;
    c[1] = c[0]; // FAKE: nine literal 0xFF stores score diff 80
    c[2] = c[1];
    c[4] = c[2];
    c[5] = c[4];
    c[6] = c[5];
    c[8] = c[6];
    c[9] = c[8] & 0xFFFF;  // FAKE: diff 50 without the truncation
    c[10] = c[9] & 0xFFFF; // FAKE: diff 50 without the truncation
    func_8410358C();
    func_8410474C();
    func_84105D00();
    func_84100134();
    func_841091CC();
    func_84105CA8();
}
/* mkdraft:func_84105120 end */

extern s32 func_84108654(u16, u16);
extern s32 func_8410922C(s32, u16);
s32 func_841051D8(u16 arg0, u16 arg1) {
    if (arg0 < MOVE_ANIM_WORD_EFFECT) {
        return func_84108654(arg0, arg1);
    }
    if (arg0 & MOVE_ANIM_WORD_EFFECT_PERSIST) {
        D_841901AC = 1;
        return func_8410922C(arg0 - (MOVE_ANIM_WORD_EFFECT | MOVE_ANIM_WORD_EFFECT_PERSIST), arg1);
    }
    D_841901AC = 0;
    return func_8410922C(arg0 - MOVE_ANIM_WORD_EFFECT, arg1);
}

void func_84105250(u16 *arg0, u16 arg1) {
    u16 value;
    value = *arg0;
    while (value != 0) {
        func_841051D8(value, arg1);
        arg0++;
        value = *arg0;
    }
}
/* mkdraft:func_841052AC begin */
extern s32 D_84190188;
void func_84105250(u16 *, u16);

// Dispatches on D_84190188 for animation ID D_84190180 (see MoveAnimRecord): reads
// a word from the ID's record and decodes it as described above
// MOVE_ANIM_WORD_LIST, then clears D_84190184. Mode 0 uses animWord and follows
// MOVE_ANIM_WORD_INDIRECT to mode0Word; mode 1 always treats animWord as an
// indirect word and uses mode1Word; mode 2 uses mode2Word. Case 1 leaves its
// index load unnamed, so uopt keeps it as a one-use expression temporary in a
// `t` register (t5 in the retail body); naming it in a local puts it in a global
// web register instead (score 130).

void func_841052AC(void) {
    s32 index;
    s32 flag;
    s32 value;

    if (D_84190184 == 0)
        return;
    switch (D_84190188) {
    case 0:
        index = D_84190180;
        flag = D_84182A5C[index].animWord;
        if (flag & MOVE_ANIM_WORD_LIST) {
            func_84105250(D_84182A30[flag - MOVE_ANIM_WORD_LIST], index);
        } else if (flag & MOVE_ANIM_WORD_INDIRECT) {
            value = D_84182A18[flag - MOVE_ANIM_WORD_INDIRECT].mode0Word;
            if (value & MOVE_ANIM_WORD_LIST) {
                func_84105250(D_84182A30[value - MOVE_ANIM_WORD_LIST], index);
            } else {
                func_841051D8(D_84182A18[flag - MOVE_ANIM_WORD_INDIRECT].mode0Word, index);
            }
        } else {
            func_841051D8(D_84182A5C[index].animWord, index);
        }
        break;
    case 1:
        index = D_84190180;
        value = D_84182A18[D_84182A5C[index].animWord - MOVE_ANIM_WORD_INDIRECT].mode1Word;
        if (value & MOVE_ANIM_WORD_LIST) {
            func_84105250(D_84182A30[value - MOVE_ANIM_WORD_LIST], index);
        } else {
            func_841051D8(D_84182A18[D_84182A5C[index].animWord - MOVE_ANIM_WORD_INDIRECT].mode1Word, index);
        }
        break;
    case 2:
        index = D_84190180;
        value = D_84182A5C[index].mode2Word;
        if (value & MOVE_ANIM_WORD_LIST) {
            func_84105250(D_84182A30[value - MOVE_ANIM_WORD_LIST], index);
        } else {
            func_841051D8(D_84182A5C[index].mode2Word, index);
        }
        break;
    }
    D_84190184 = 0;
}
/* mkdraft:func_841052AC end */

/* mkdraft:func_8410545C begin */

// Runs the animWord of the second queue's animation ID D_8419018C (func_8410890C).
void func_8410545C(void) {
    s32 idx;
    s32 value;

    if (D_84190190 != 0) {
        idx = D_8419018C;
        value = D_84182A5C[idx].animWord;
        if (value & MOVE_ANIM_WORD_LIST) {
            func_84105250(D_84182A30[value - MOVE_ANIM_WORD_LIST], idx);
        } else {
            func_841051D8(D_84182A5C[idx].animWord, idx);
        }
        D_84190190 = 0;
    }
}
/* mkdraft:func_8410545C end */

extern void func_84100030(Particle *, s32);
void func_841054D4(void) {
    u8 *actor = D_8418C950;
    s32 i;
    u8 *model;
    u8 *anim;
    s16 *track;
    u32 flags;
    s32 timer;

    for (i = 0; i < PARTICLE_COUNT; i++, actor += sizeof(Particle)) {
        if (*(s8 *)(actor + 0x98) == 0) {
            continue;
        }
        flags = *(u32 *)(actor + 0x14);
        if (flags & 0x800) {
            timer = actor[0x81];
            if (timer != 0) {
                timer = --actor[0x81];
            }
            if (timer == 0) {
                func_84100030(actor, 0x800);
                model = *(u8 **)(actor + 0xC);
                if (model == NULL) {
                    continue;
                }
                anim = *(u8 **)(actor + 0x10);
                if (anim == NULL) {
                    continue;
                }
                track = *(s16 **)(anim + 0x14);
                if (track == NULL || track[0] == 0) {
                    continue;
                }
                model[1] |= 1;
                if ((*(s16 **)(anim + 0x14))[1] != 0) {
                    (*(u8 **)(actor + 0xC))[2] |= 0x20;
                }
            }
        } else if (!(flags & 0x80)) {
            actor[0x7F]++;
        }
    }
}

extern void func_841092B8(u8 *);
void func_841055D8(u8 *arg0) {
    func_841054D4();
    func_84105B90(arg0);
    func_841052AC();
    func_8410545C();
    func_84107B68();
    func_841029DC();
    func_841092B8(arg0);
    func_84105CE8();
}
extern u32 Gfx_AllocDisplayList(s32);
extern void func_84103394(void *);
extern void func_84103478(u8 *);
extern void func_8410933C(u8 *);
extern s32 D_84190074;

void func_84105630(u8 *arg0, s32 arg1) {
    // Active scene transform state. Geo_NodePerspective reads the same
    // projection (0x24, 0x28) and camera (0x60) fields.
    //@src/340C0.c
    S1_unk_D_86002F34_00C *scene = D_80094908;

    switch (arg1) {
    case 0:
        D_84190074 = Gfx_AllocDisplayList(0x5BE0);
        D_84190070 = 0;
        break;
    case 1:
        break;
    case 2:
        break;
    case 3:
        func_8410933C(arg0);
        gSPPerspNormalize(D_800D0510++, scene->unk_24.perspNorm);
        gSPMatrix(D_800D0510++, (u32)scene->unk_24.mtx, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
        gSPMatrix(D_800D0510++, (u32)scene->unk_60.p_mtxf, G_MTX_NOPUSH | G_MTX_MUL | G_MTX_PROJECTION);
        gSPDisplayList(D_800D0510++, D_8416A1C0);
        func_84103394(scene);
        gSPDisplayList(D_800D0510++, D_8416A170);
        // Projection matrix occupies the last 0x60 bytes of the 0x5BE0-byte buffer.
        guOrtho((Mtx *)(D_84190074 + 0x5B80), 0.0f, 320.0f, 0.0f, 240.0f, -2.0f, 2.0f, 1.0f);
        gSPMatrix(D_800D0510++, (D_84190074 + 0x5B80) & 0x1FFFFFFF, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
        func_84103478(arg0);
        gSPDisplayList(D_800D0510++, D_8416A170);
        break;
    case 4:
        func_84105CF0();
        break;
    }
}

s32 func_8410580C(s32 arg0, u8 *arg1, s32 arg2) {
    switch (arg0) {
    case 0:
        func_84105120();
        break;
    case 2:
        func_841055D8(arg1);
        break;
    case 5:
        func_84105630(arg1, arg2);
        break;
    }
    return 0;
}
