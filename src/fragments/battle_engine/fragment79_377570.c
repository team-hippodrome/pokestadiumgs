#include "global.h"
#include "fragment79.h"
#include "641E0.h"
#include "3E40.h"

// One entry per script command: handler and command length in bytes.

/* Script opcode 0 handler: clears the bytecode cursor sBattleAnimScriptCursor to NULL to end script execution. */
void BattleAnimScript_CmdEnd(void) {
    sBattleAnimScriptCursor = NULL;
}

/* Script opcode 1 handler: clears single-anchor mode flag sBattleAnimSingleAnchorMode to 0 and advances the script cursor by 4 bytes. */
void BattleAnimScript_CmdClearAnchorMode(void) {
    sBattleAnimSingleAnchorMode = 0;
    sBattleAnimScriptCursor += 4;
}

/* Script opcode 2 handler: no-operation command that advances the script cursor by 4 bytes. */
void BattleAnimScript_CmdNop(void) {
    sBattleAnimScriptCursor += 4;
}

/* Script opcode 3 handler: clears the active emitter pointer sBattleAnimScriptEmitter and anchor flag sBattleAnimSingleAnchorMode and serves as branch-block terminator. */
void BattleAnimScript_CmdEndBlock(void) {
    sBattleAnimScriptEmitter = NULL;
    sBattleAnimSingleAnchorMode = 0;
    sBattleAnimScriptCursor += 4;
}

/* Script opcode 12 handler: invokes the 2-argument callback pointer embedded at offset 4 with arguments at offsets 8 and 12, advancing cursor by 16. */
void BattleAnimScript_CmdCallFunc(void) {
    unk_D_84190170 *ptr = (unk_D_84190170 *)sBattleAnimScriptCursor;
    ((void (*)(s32, s32))ptr->unk_04)(ptr->unk_08, ptr->unk_0C);
    sBattleAnimScriptCursor += 0x10;
}

// Script command handler: steps the script pointer sBattleAnimScriptCursor past this command, then
// skips whole commands (length from the command's sBattleAnimScriptCmdTable entry) until it reaches
// command 3 or the command 10 whose zero-based occurrence number equals sBattleAnimScriptBranchIndex.
void BattleAnimScript_CmdSwitchBranch(void) {
    s32 index;
    u8 cmd;

    index = 0;
    sBattleAnimScriptCursor += 4;
    while (TRUE) {
        cmd = *sBattleAnimScriptCursor;
        if (cmd == 10) {
            if (index == sBattleAnimScriptBranchIndex) {
                break;
            }
            index++;
        } else if (cmd == 3) {
            break;
        }
        sBattleAnimScriptCursor += sBattleAnimScriptCmdTable[cmd].size;
    }
}

/* Script opcode 10 handler: branch-case marker that advances the script cursor by 4 bytes. */
void BattleAnimScript_CmdBranchCase(void) {
    sBattleAnimScriptCursor += 4;
}

/* Script opcode 11 handler: skips forward past remaining branch commands until opcode 3 (end block) or opcode 0 (end script). */
void BattleAnimScript_CmdBreakBranch(void) {
    u8 cmd;

    sBattleAnimScriptCursor += 4;
    while (TRUE) {
        cmd = *sBattleAnimScriptCursor;
        if (cmd == 3) {
            break;
        }
        if (cmd == 0) {
            break;
        }
        sBattleAnimScriptCursor += sBattleAnimScriptCmdTable[cmd].size;
    }
}
extern s16 sBattleAnimScriptMoveId;
/* Script opcode 4 handler: creates a mode-0 particle emitter for 3D model particles from the segmented descriptor at offset 4. */
void BattleAnimScript_CmdSpawnModel(void) {
    unk_D_84190170 *ptr;
    BattleEffectEmitter *source;

    ptr = (unk_D_84190170 *)sBattleAnimScriptCursor;
    source = Util_ConvertAddrToVirtAddr(ptr->unk_04);
    sBattleAnimScriptEmitter = ParticleEmitter_Create();
    if (sBattleAnimScriptEmitter == NULL) {
        sBattleAnimScriptCursor = NULL;
    } else {
        sBattleAnimScriptEmitter->source = source;
        sBattleAnimScriptEmitter->delay = source->delay;
        sBattleAnimScriptEmitter->period = source->period;
        sBattleAnimScriptEmitter->repeat = source->repeat;
        sBattleAnimScriptEmitter->kind = 0;
        sBattleAnimScriptEmitter->moveId = sBattleAnimScriptMoveId;
    }
    sBattleAnimScriptCursor += 8;
}

/* Script opcode 8 handler: creates a mode-1 particle emitter for billboard or mesh particles from the segmented descriptor at offset 4. */
void BattleAnimScript_CmdSpawnBillboard(void) {
    unk_D_84190170 *ptr;
    BattleEffectEmitter *source;

    ptr = (unk_D_84190170 *)sBattleAnimScriptCursor;
    source = Util_ConvertAddrToVirtAddr(ptr->unk_04);
    sBattleAnimScriptEmitter = ParticleEmitter_Create();
    if (sBattleAnimScriptEmitter == NULL) {
        sBattleAnimScriptCursor = NULL;
    } else {
        sBattleAnimScriptEmitter->source = source;
        sBattleAnimScriptEmitter->delay = source->delay;
        sBattleAnimScriptEmitter->period = source->period;
        sBattleAnimScriptEmitter->repeat = source->repeat;
        sBattleAnimScriptEmitter->kind = 1;
        sBattleAnimScriptEmitter->moveId = sBattleAnimScriptMoveId;
    }
    sBattleAnimScriptCursor += 8;
}

/* Script opcode 14 handler: creates a mode-7 particle emitter for 2D orthographic particles from the segmented descriptor at offset 4. */
void BattleAnimScript_CmdSpawnOrtho(void) {
    unk_D_84190170 *ptr;
    BattleEffectEmitter *source;

    ptr = (unk_D_84190170 *)sBattleAnimScriptCursor;
    source = Util_ConvertAddrToVirtAddr(ptr->unk_04);
    sBattleAnimScriptEmitter = ParticleEmitter_Create();
    if (sBattleAnimScriptEmitter == NULL) {
        sBattleAnimScriptCursor = NULL;
    } else {
        sBattleAnimScriptEmitter->source = source;
        sBattleAnimScriptEmitter->delay = source->delay;
        sBattleAnimScriptEmitter->period = source->period;
        sBattleAnimScriptEmitter->repeat = source->repeat;
        sBattleAnimScriptEmitter->kind = 7;
    }
    sBattleAnimScriptCursor += 8;
}

/* Script opcode 5 handler: creates a single-shot mode-2 emitter to animate the stage backdrop RGBA blend color D_80128C5C. */
void BattleAnimScript_CmdSpawnBackdropBlend(void) {
    unk_D_84190170 *ptr;
    BattleEffectEmitter *source;

    ptr = (unk_D_84190170 *)sBattleAnimScriptCursor;
    source = Util_ConvertAddrToVirtAddr(ptr->unk_04);
    sBattleAnimScriptEmitter = ParticleEmitter_Create();
    if (sBattleAnimScriptEmitter == NULL) {
        sBattleAnimScriptCursor = NULL;
    } else {
        sBattleAnimScriptEmitter->source = source;
        sBattleAnimScriptEmitter->delay = ((BattleEffectColorCue *)source)->delay;
        sBattleAnimScriptEmitter->period = 0;
        sBattleAnimScriptEmitter->repeat = 1;
        sBattleAnimScriptEmitter->kind = 2;
    }
    sBattleAnimScriptCursor += 8;
}

/* Script opcode 6 handler: creates a single-shot mode-4 emitter to spawn and tint the camera-ray 3D overlay model. */
void BattleAnimScript_CmdSpawnCameraOverlay(void) {
    unk_D_84190170 *ptr;
    BattleEffectEmitter *source;

    ptr = (unk_D_84190170 *)sBattleAnimScriptCursor;
    source = Util_ConvertAddrToVirtAddr(ptr->unk_04);
    sBattleAnimScriptEmitter = ParticleEmitter_Create();
    if (sBattleAnimScriptEmitter == NULL) {
        sBattleAnimScriptCursor = NULL;
    } else {
        sBattleAnimScriptEmitter->source = source;
        sBattleAnimScriptEmitter->delay = ((BattleEffectColorCue *)source)->delay;
        sBattleAnimScriptEmitter->period = 0;
        sBattleAnimScriptEmitter->repeat = 1;
        sBattleAnimScriptEmitter->kind = 4;
    }
    sBattleAnimScriptCursor += 8;
}

/* Script opcode 15 handler: creates a single-shot mode-8 emitter to draw and tint the 2D full-screen color quad. */
void BattleAnimScript_CmdSpawnScreenQuad(void) {
    unk_D_84190170 *ptr;
    BattleEffectEmitter *source;

    ptr = (unk_D_84190170 *)sBattleAnimScriptCursor;
    source = Util_ConvertAddrToVirtAddr(ptr->unk_04);
    sBattleAnimScriptEmitter = ParticleEmitter_Create();
    if (sBattleAnimScriptEmitter == NULL) {
        sBattleAnimScriptCursor = NULL;
    } else {
        sBattleAnimScriptEmitter->source = source;
        sBattleAnimScriptEmitter->delay = ((BattleEffectColorCue *)source)->delay;
        sBattleAnimScriptEmitter->period = 0;
        sBattleAnimScriptEmitter->repeat = 1;
        sBattleAnimScriptEmitter->kind = 8;
    }
    sBattleAnimScriptCursor += 8;
}

/* Script opcode 7 handler: creates a single-shot mode-5 emitter to animate the active owner Pokemon's fog blend color and material alpha. */
void BattleAnimScript_CmdSpawnModelTint(void) {
    unk_D_84190170 *ptr;
    BattleEffectEmitter *source;

    ptr = (unk_D_84190170 *)sBattleAnimScriptCursor;
    source = Util_ConvertAddrToVirtAddr(ptr->unk_04);
    sBattleAnimScriptEmitter = ParticleEmitter_Create();
    if (sBattleAnimScriptEmitter == NULL) {
        sBattleAnimScriptCursor = NULL;
    } else {
        sBattleAnimScriptEmitter->source = source;
        sBattleAnimScriptEmitter->delay = ((BattleEffectLayerCue *)source)->delay;
        sBattleAnimScriptEmitter->period = 0;
        sBattleAnimScriptEmitter->repeat = 1;
        sBattleAnimScriptEmitter->kind = 5;
    }
    sBattleAnimScriptCursor += 8;
}

/* Script opcode 13 handler: creates a single-shot mode-6 emitter to animate the 3-layer stage lighting tints in sBattleStageLightTints. */
void BattleAnimScript_CmdSpawnStageLightTint(void) {
    unk_D_84190170 *ptr;
    BattleEffectEmitter *source;

    ptr = (unk_D_84190170 *)sBattleAnimScriptCursor;
    source = Util_ConvertAddrToVirtAddr(ptr->unk_04);
    sBattleAnimScriptEmitter = ParticleEmitter_Create();
    if (sBattleAnimScriptEmitter == NULL) {
        sBattleAnimScriptCursor = NULL;
    } else {
        sBattleAnimScriptEmitter->source = source;
        sBattleAnimScriptEmitter->delay = ((BattleEffectLayerCue *)source)->delay;
        sBattleAnimScriptEmitter->period = 0;
        sBattleAnimScriptEmitter->repeat = 1;
        sBattleAnimScriptEmitter->kind = 6;
    }
    sBattleAnimScriptCursor += 8;
}

/* Sets branch selector sBattleAnimScriptBranchIndex to 1 if the active owner Pokemon has shiny DVs, or 0 otherwise. */
void BattleAnimScript_SelectShinyBranch(void) {
    s32 index;

    index = BattleActor_GetSideIndex(sBattleAnimCurrentOwner);
    if (Pokemon_IsShinyDvs(sActiveSnapshotPtr->sides[index].dvs) == 1) {
        sBattleAnimScriptBranchIndex = 1;
    } else {
        sBattleAnimScriptBranchIndex = 0;
    }
}

/* Script opcode 16 handler: sets branch selector sBattleAnimScriptBranchIndex for move/species animation variants (slash/claw species list, Present heal, Thief steal, Snore sleep/hit, or shiny sparkle). */
void BattleAnimScript_CmdSelectVariant(void) {
    s32 index;

    switch (sBattleAnimScriptMoveId) {
        case 10:
        case 15:
        case 22:
        case 154:
        case 163:
        case 206:
        case 210:
        case 211:
        case 231:
        case 232:
            sBattleAnimScriptBranchIndex = 0;
            switch (sBattleAnimCurrentOwner->displayObject.modelId) {
                case 0x23:
                case 0x34:
                case 0x42:
                case 0x47:
                case 0x69:
                case 0x7B:
                case 0x86:
                case 0xB0:
                case 0xB5:
                case 0xBE:
                case 0xCD:
                case 0xD1:
                case 0xD4:
                case 0xD9:
                case 0xF8:
                case 0xFA:
                    sBattleAnimScriptBranchIndex = 1;
                    break;
            }
            break;
        case 217:
            if (sActiveSnapshotPtr->animFlags & 0x40) { sBattleAnimScriptBranchIndex = 1; } else { sBattleAnimScriptBranchIndex = 0; }
            break;
        case 168:
            if (sActiveSnapshotPtr->animFlags & 0x20) { sBattleAnimScriptBranchIndex = 1; } else { sBattleAnimScriptBranchIndex = 0; }
            break;
        case 173:
            index = BattleActor_GetSideIndex(sBattleAnimSecondaryOwner);
            if ((sActiveSnapshotPtr->sides[index].status & 7) == 0) {
                sBattleAnimScriptBranchIndex = 0;
            } else if ((sActiveSnapshotPtr->animFlags & 7) == 1) {
                sBattleAnimScriptBranchIndex = 1;
            } else {
                sBattleAnimScriptBranchIndex = 2;
            }
            break;
        case 274:
        case 290:
        case 292:
        case 298:
        case 299:
            BattleAnimScript_SelectShinyBranch();
            break;
    }
    sBattleAnimScriptCursor += 4;
}

/* Script opcode 17 handler: sets single-anchor mode flag sBattleAnimSingleAnchorMode to 1 and advances the script cursor by 4 bytes. */
void BattleAnimScript_CmdSetSingleAnchorMode(void) {
    sBattleAnimSingleAnchorMode = 1;
    sBattleAnimScriptCursor += 4;
}

/* Executes bytecode move animation script sBattleAnimScriptTable[arg0] for move/event ID arg1 until a command sets the script cursor to NULL. */
void BattleAnimScript_Run(u16 arg0, u16 arg1) {
    u8 *temp_s0;
    ScriptCommand *var_p;

    sBattleAnimScriptCursor = sBattleAnimScriptTable[arg0];
    sBattleAnimScriptMoveId = arg1;
    temp_s0 = sBattleAnimScriptCursor;
    var_p = sBattleAnimScriptCmdTable;
    if (temp_s0 != NULL) {
        do {
            var_p[*temp_s0].callback();
            temp_s0 = sBattleAnimScriptCursor;
        } while (temp_s0 != NULL);
    }
}
s32 sBattleAnimScriptBranchIndex = 0;
s16 sBattleAnimScriptMoveId = 0;
// Defining the table in this file also makes as1 treat BattleAnimScript_CmdSelectVariant's entry as an
// address-taken label, which retail's delay-slot fill in its outer switch needs.
ScriptCommand sBattleAnimScriptCmdTable[] = {
    { BattleAnimScript_CmdEnd, 4 },
    { BattleAnimScript_CmdClearAnchorMode, 4 },
    { BattleAnimScript_CmdNop, 4 },
    { BattleAnimScript_CmdEndBlock, 4 },
    { BattleAnimScript_CmdSpawnModel, 8 },
    { BattleAnimScript_CmdSpawnBackdropBlend, 8 },
    { BattleAnimScript_CmdSpawnCameraOverlay, 8 },
    { BattleAnimScript_CmdSpawnModelTint, 8 },
    { BattleAnimScript_CmdSpawnBillboard, 8 },
    { BattleAnimScript_CmdSwitchBranch, 4 },
    { BattleAnimScript_CmdBranchCase, 4 },
    { BattleAnimScript_CmdBreakBranch, 4 },
    { BattleAnimScript_CmdCallFunc, 16 },
    { BattleAnimScript_CmdSpawnStageLightTint, 8 },
    { BattleAnimScript_CmdSpawnOrtho, 8 },
    { BattleAnimScript_CmdSpawnScreenQuad, 8 },
    { BattleAnimScript_CmdSelectVariant, 4 },
    { BattleAnimScript_CmdSetSingleAnchorMode, 4 },
    { NULL, 0 },
};
