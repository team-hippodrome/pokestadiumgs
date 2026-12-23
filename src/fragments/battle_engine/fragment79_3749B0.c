#include "global.h"
#include "fragment79.h"
#include "geo.h"

/* mkdraft:BattleAnim_Initialize begin */
extern s32 sPrimaryAnimPhaseMode;
extern s32 sDigMoundEventPending;

// as1 orders the independent instructions of one block by the .loc line of the
// statement each came from, and statements on equal lines keep ugen order. ugen
// emits the `sw $zero, sDigMoundEventPending` store before the 0xFF `li`, so the li takes
// retail's position (after the byte pointer's address add, before that store)
// only when its line is later than the pointer's and no later than the store's.
// These directives pin those line numbers to this text instead of to the file
// position, so the schedule does not change when the function moves; the first
// anchors the body, the second is the line of the first 0xFF store.
//@{matching_notes/IDO_TRICKS.md}
#line 21

/* Resets battle animation queue, scale, and stage-tint globals and initializes the asset table, effect display pool, emitter pool, particle pool, and effect callbacks. */
void BattleAnim_Initialize(void) {
    u8 *c = (u8 *)(&sBattleStageLightTints);

    sPrimaryAnimQueuedId = 0;
    sPrimaryAnimPending = 0;
    sSecondaryAnimPending = 0;
    sPrimaryAnimPhaseMode = 0;
    sBattleAnimDefaultScale.x = 1.0f;
    sBattleAnimDefaultScale.y = 1.0f;
    sBattleAnimDefaultScale.z = 1.0f;
    sDigMoundEventPending = 0;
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
    BattleAnim_ResetAssetTable();
    BattleAnim_InitEffectDisplayPool();
    ParticleEmitter_InitPool();
    Particle_InitPool();
    BattleAnim_InitEffectCallbackSlots();
    func_84105CA8();
}
/* mkdraft:BattleAnim_Initialize end */

extern s32 BattleAnimScript_Run(u16, u16);
extern s32 BattleAnim_StartProceduralEffect(s32, u16);
/* Dispatches a decoded 16-bit move animation word either to the bytecode script runner (below 0x2000) or to a procedural effect (0x2000+), setting persistence from bit 0x1000. */
s32 BattleAnim_DispatchAnimWord(u16 arg0, u16 arg1) {
    if (arg0 < MOVE_ANIM_WORD_EFFECT) {
        return BattleAnimScript_Run(arg0, arg1);
    }
    if (arg0 & MOVE_ANIM_WORD_EFFECT_PERSIST) {
        sProceduralEffectPersist = 1;
        return BattleAnim_StartProceduralEffect(arg0 - (MOVE_ANIM_WORD_EFFECT | MOVE_ANIM_WORD_EFFECT_PERSIST), arg1);
    }
    sProceduralEffectPersist = 0;
    return BattleAnim_StartProceduralEffect(arg0 - MOVE_ANIM_WORD_EFFECT, arg1);
}

/* Dispatches every 16-bit word in a zero-terminated move animation word list via BattleAnim_DispatchAnimWord. */
void BattleAnim_DispatchAnimWordList(u16 *arg0, u16 arg1) {
    u16 value;
    value = *arg0;
    while (value != 0) {
        BattleAnim_DispatchAnimWord(value, arg1);
        arg0++;
        value = *arg0;
    }
}
/* mkdraft:BattleAnim_ProcessPrimaryQueue begin */
extern s32 sPrimaryAnimPhaseMode;

// Dispatches on sPrimaryAnimPhaseMode for animation ID sPrimaryAnimQueuedId (see MoveAnimRecord): reads
// a word from the ID's record and decodes it as described above
// MOVE_ANIM_WORD_LIST, then clears sPrimaryAnimPending. Mode 0 uses animWord and follows
// MOVE_ANIM_WORD_INDIRECT to mode0Word; mode 1 always treats animWord as an
// indirect word and uses mode1Word; mode 2 uses mode2Word. Case 1 leaves its
// index load unnamed, so uopt keeps it as a one-use expression temporary in a
// `t` register (t5 in the retail body); naming it in a local puts it in a global
// web register instead (score 130).

/* Processes the pending primary move animation request sPrimaryAnimQueuedId according to phase mode sPrimaryAnimPhaseMode (0 attack, 1 charge, 2 impact), resolving list and indirect words. */
void BattleAnim_ProcessPrimaryQueue(void) {
    s32 index;
    s32 flag;
    s32 value;

    if (sPrimaryAnimPending == 0)
        return;
    switch (sPrimaryAnimPhaseMode) {
    case 0:
        index = sPrimaryAnimQueuedId;
        flag = sMoveAnimRecords[index].animWord;
        if (flag & MOVE_ANIM_WORD_LIST) {
            BattleAnim_DispatchAnimWordList(sMoveAnimWordLists[flag - MOVE_ANIM_WORD_LIST], index);
        } else if (flag & MOVE_ANIM_WORD_INDIRECT) {
            value = sMoveAnimIndirectWords[flag - MOVE_ANIM_WORD_INDIRECT].mode0Word;
            if (value & MOVE_ANIM_WORD_LIST) {
                BattleAnim_DispatchAnimWordList(sMoveAnimWordLists[value - MOVE_ANIM_WORD_LIST], index);
            } else {
                BattleAnim_DispatchAnimWord(sMoveAnimIndirectWords[flag - MOVE_ANIM_WORD_INDIRECT].mode0Word, index);
            }
        } else {
            BattleAnim_DispatchAnimWord(sMoveAnimRecords[index].animWord, index);
        }
        break;
    case 1:
        index = sPrimaryAnimQueuedId;
        value = sMoveAnimIndirectWords[sMoveAnimRecords[index].animWord - MOVE_ANIM_WORD_INDIRECT].mode1Word;
        if (value & MOVE_ANIM_WORD_LIST) {
            BattleAnim_DispatchAnimWordList(sMoveAnimWordLists[value - MOVE_ANIM_WORD_LIST], index);
        } else {
            BattleAnim_DispatchAnimWord(sMoveAnimIndirectWords[sMoveAnimRecords[index].animWord - MOVE_ANIM_WORD_INDIRECT].mode1Word, index);
        }
        break;
    case 2:
        index = sPrimaryAnimQueuedId;
        value = sMoveAnimRecords[index].mode2Word;
        if (value & MOVE_ANIM_WORD_LIST) {
            BattleAnim_DispatchAnimWordList(sMoveAnimWordLists[value - MOVE_ANIM_WORD_LIST], index);
        } else {
            BattleAnim_DispatchAnimWord(sMoveAnimRecords[index].mode2Word, index);
        }
        break;
    }
    sPrimaryAnimPending = 0;
}
/* mkdraft:BattleAnim_ProcessPrimaryQueue end */

/* mkdraft:BattleAnim_ProcessSecondaryQueue begin */

// Runs the animWord of the second queue's animation ID sSecondaryAnimQueuedId (BattleAnim_QueueEventAnim).
void BattleAnim_ProcessSecondaryQueue(void) {
    s32 idx;
    s32 value;

    if (sSecondaryAnimPending != 0) {
        idx = sSecondaryAnimQueuedId;
        value = sMoveAnimRecords[idx].animWord;
        if (value & MOVE_ANIM_WORD_LIST) {
            BattleAnim_DispatchAnimWordList(sMoveAnimWordLists[value - MOVE_ANIM_WORD_LIST], idx);
        } else {
            BattleAnim_DispatchAnimWord(sMoveAnimRecords[idx].animWord, idx);
        }
        sSecondaryAnimPending = 0;
    }
}
/* mkdraft:BattleAnim_ProcessSecondaryQueue end */

/* Advances per-frame delay timers for waiting particles (unhiding models when ready) and increments frame age unk_7F for active unpaused particles. */
void Particle_TickFrameCounters(void) {
    Particle *actor = sParticlePool;
    s32 i;
    S1_unk_D_86002F58_004_000 *model;
    unk_Particle_10 *anim;
    unk_Particle_10_014 *track;
    u32 flags;
    s32 timer;

    for (i = 0; i < PARTICLE_COUNT; i++, actor++) {
        if (actor->inUse == 0) {
            continue;
        }
        flags = actor->unk_14;
        if (flags & 0x800) {
            timer = actor->unk_81;
            if (timer != 0) {
                timer = --actor->unk_81;
            }
            if (timer == 0) {
                Particle_ClearFlags(actor, 0x800);
                model = actor->unk_0C;
                if (model == NULL) {
                    continue;
                }
                anim = actor->unk_10;
                if (anim == NULL) {
                    continue;
                }
                track = anim->unk_14;
                if (track == NULL || track->unk_00 == 0) {
                    continue;
                }
                model->unk_000.unk_01 |= 1;
                if (anim->unk_14->unk_02 != 0) {
                    actor->unk_0C->unk_000.unk_02 |= 0x20;
                }
            }
        } else if (!(flags & 0x80)) {
            actor->unk_7F++;
        }
    }
}

/* Executes one full battle animation simulation frame: particle timers, camera snapshot, primary/secondary queues, emitters, particles, and procedural effects. */
void BattleAnim_UpdateFrame(S1_unk_D_86002F34_00C *arg0) {
    Particle_TickFrameCounters();
    BattleAnim_UpdateCamera(arg0);
    BattleAnim_ProcessPrimaryQueue();
    BattleAnim_ProcessSecondaryQueue();
    ParticleEmitter_TickAll();
    Particle_UpdatePool();
    BattleAnim_UpdateEffectCallbacks(arg0);
    func_84105CE8();
}
extern u32 Gfx_AllocDisplayList(s32);
extern s32 sParticleMatrixPool;

/* Handles battle animation render sub-passes: allocates the 0x5BE0-byte matrix pool on pass 0, renders procedural effects plus 3D and 2D ortho particles on pass 3, and calls post-pass stub on pass 4. */
void BattleAnim_RenderPass(S1_unk_D_86002F34_00C *arg0, s32 arg1) {
    // Active scene transform state. Geo_NodePerspective reads the same
    // projection (0x24, 0x28) and camera (0x60) fields.
    //@src/340C0.c
    S1_unk_D_86002F34_00C *scene = D_80094908;

    switch (arg1) {
    case 0:
        sParticleMatrixPool = Gfx_AllocDisplayList(0x5BE0);
        sParticleMatrixPoolIndex = 0;
        break;
    case 1:
        break;
    case 2:
        break;
    case 3:
        BattleAnim_DrawEffectCallbacks(arg0);
        gSPPerspNormalize(D_800D0510++, scene->unk_24.perspNorm);
        gSPMatrix(D_800D0510++, (u32)scene->unk_24.mtx, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
        gSPMatrix(D_800D0510++, (u32)scene->unk_60.p_mtxf, G_MTX_NOPUSH | G_MTX_MUL | G_MTX_PROJECTION);
        gSPDisplayList(D_800D0510++, sParticleRenderSetupDL);
        Particle_RenderWorld(scene);
        gSPDisplayList(D_800D0510++, sParticleRenderCleanupDL);
        // Projection matrix occupies the last 0x60 bytes of the 0x5BE0-byte buffer.
        guOrtho((Mtx *)(sParticleMatrixPool + 0x5B80), 0.0f, 320.0f, 0.0f, 240.0f, -2.0f, 2.0f, 1.0f);
        gSPMatrix(D_800D0510++, (sParticleMatrixPool + 0x5B80) & 0x1FFFFFFF, G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_PROJECTION);
        Particle_RenderOrtho(arg0);
        gSPDisplayList(D_800D0510++, sParticleRenderCleanupDL);
        break;
    case 4:
        func_84105CF0();
        break;
    }
}

/* Top-level battle animation presentation event dispatcher routing init (0), per-frame update (2), and render passes (5). */
s32 BattleAnim_DispatchPresentation(s32 arg0, S1_unk_D_86002F34_00C *arg1, s32 arg2) {
    switch (arg0) {
    case 0:
        BattleAnim_Initialize();
        break;
    case 2:
        BattleAnim_UpdateFrame(arg1);
        break;
    case 5:
        BattleAnim_RenderPass(arg1, arg2);
        break;
    }
    return 0;
}
