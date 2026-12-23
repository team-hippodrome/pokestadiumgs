#ifndef STATUS_H
#define STATUS_H

/*
 * Major status condition bits stored in BattleMon.statusCondition (u8, offset 0x24)
 * and copied to BattleHeaderSide.status and unk_func_84154C10.statusCondition.
 *
 * Bits 0-2 store the remaining sleep turn counter (1-7), decremented in
 * BattleTurn_CheckMoveStatus. Bad poison (Toxic) sets STATUS_POISON together
 * with SUBSTATUS5_TOXIC. Fainting is represented by hp == 0, not a bit here.
 * //@src/fragments/battle_engine/fragment79_393CA0.c
 */
#define STATUS_NONE 0x00
#define STATUS_SLEEP_MASK 0x07
#define STATUS_POISON 0x08
#define STATUS_BURN 0x10
#define STATUS_FREEZE 0x20
#define STATUS_PARALYSIS 0x40

/*
 * BattleMonRuntime.subStatus1 (u8, offset 0x0D)
 * Mirrored at unk_func_84154C10.subStatus1 (offset 0x15) for COM simulation.
 *
 * Gen 2 SubStatus1 per-Pokemon volatile battle flags. Cleared on switch-out by
 * BattleMon_ClearVolatileState (//@src/fragments/battle_engine/fragment79_393CA0.c).
 */
#define SUBSTATUS1_NIGHTMARE 0x01  /* Set by BattleCommand_Nightmare; deals 1/4 max HP per turn while asleep. */
#define SUBSTATUS1_CURSE 0x02      /* Set by BattleCommand_Curse (Ghost-type); deals 1/4 max HP per turn. */
#define SUBSTATUS1_PROTECT 0x04    /* Set by BattleCommand_Protect; cleared after turn by Battle_ResolveSideAfterCommands. */
#define SUBSTATUS1_IDENTIFIED 0x08 /* Set by BattleCommand_Foresight; bypasses Ghost immunity and evasion. */
#define SUBSTATUS1_PERISH_SONG 0x10 /* Set by BattleCommand_PerishSong; faints when perish counter hits 0. */
#define SUBSTATUS1_ENDURE 0x20     /* Set by BattleCommand_Endure; leaves target at 1 HP in BattleDamage_ApplyDamageToTarget. */
#define SUBSTATUS1_ROLLOUT 0x40    /* Set by BattleCommand_RolloutPower; locks move in Battle_CanSelectTurnAction. */
#define SUBSTATUS1_IN_LOVE 0x80    /* Set by BattleEffect_CanApplyAttract; 50% immobility in BattleTurn_CheckMoveStatus. */

/*
 * BattleMonRuntime.subStatus2 (u8, offset 0x0E)
 * Mirrored at unk_func_84154C10.subStatus2 (offset 0x16) for COM simulation.
 */
#define SUBSTATUS2_CURLED 0x01 /* Set by BattleCommand_SetDefenseCurlFlag; doubles Rollout power in BattleCommand_RolloutPower. */
/* 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80: unused in fragment79. */

/*
 * BattleMonRuntime.subStatus3 (u8, offset 0x0F)
 * Mirrored at unk_func_84154C10.subStatus3 (offset 0x17) for COM simulation.
 *
 * Gen 2 SubStatus3 per-turn action/movement flags (corresponds to Stadium 1's
 * immobilizedReason, with Gen 2 splitting Underground and Flying into separate
 * bits 0x20 and 0x40). BattleSnapshot_BuildHeader maps SUBSTATUS3_FLYING and
 * SUBSTATUS3_UNDERGROUND to BATTLE_SNAPSHOT_SIDE_FLAG_FLYING / UNDERGROUND
 * (//@src/fragments/battle_engine/fragment79_3A4250.c).
 */
#define SUBSTATUS3_BIDE 0x01        /* Set by BattleEffect_UpdateOrUnleashBide; damage accumulated in effectCounter. */
#define SUBSTATUS3_RAMPAGE 0x02     /* Set by BattleCommand_StartRampage (Thrash/Petal Dance/Outrage); ends in confusion. */
#define SUBSTATUS3_IN_LOOP 0x04     /* Set by BattleEffect_AdvanceMultiHitLoop / Beat Up / Triple Kick during multi-hit loops. */
#define SUBSTATUS3_FLINCHED 0x08    /* Set on target by flinch effects; checked in BattleTurn_CheckMoveStatus and cleared each turn. */
#define SUBSTATUS3_CHARGED 0x10     /* Set by BattleEffect_ApplyTwoTurnCharge; cleared on execution by BattleCommand_CheckChargeTurn. */
#define SUBSTATUS3_UNDERGROUND 0x20 /* Set for Dig in BattleEffect_ApplyTwoTurnCharge; doubles Earthquake/Magnitude/Fissure damage. */
#define SUBSTATUS3_FLYING 0x40      /* Set for Fly in BattleEffect_ApplyTwoTurnCharge; doubles Gust/Twister damage and dodges Ground moves. */
#define SUBSTATUS3_CONFUSED 0x80    /* Set by confusion effects and Berserk Gene; checked in BattleTurn_CheckMoveStatus. */

/* Semi-invulnerable target state (Dig or Fly). */
#define SUBSTATUS3_SEMI_INVULNERABLE (SUBSTATUS3_UNDERGROUND | SUBSTATUS3_FLYING)
/* Actions that skip the turn command menu in Battle_CanSelectTurnAction: Rampage or two-turn charge. */
#define SUBSTATUS3_ACTION_LOCKED (SUBSTATUS3_RAMPAGE | SUBSTATUS3_CHARGED)
/* Multi-turn states checked in BattleMove_IsLockedInMultiTurn and cleared on freeze. */
#define SUBSTATUS3_MULTI_TURN_LOCKED (SUBSTATUS3_BIDE | SUBSTATUS3_RAMPAGE | SUBSTATUS3_CHARGED)
/* Continuation states that skip PP deduction in BattleMove_DeductActiveMovePp. */
#define SUBSTATUS3_NO_PP_DEDUCT (SUBSTATUS3_BIDE | SUBSTATUS3_RAMPAGE | SUBSTATUS3_IN_LOOP)

/*
 * BattleMonRuntime.subStatus4 (u8, offset 0x10)
 * Mirrored at unk_func_84154C10.subStatus4 (offset 0x18) for COM simulation.
 *
 * Gen 2 SubStatus4 volatile flags (same bit positions as Stadium 1's volatileStatusFlags).
 */
#define SUBSTATUS4_X_ACCURACY 0x01   /* Checked in BattleMove_CheckHitAccuracy and COM accuracy scoring to skip accuracy roll. */
#define SUBSTATUS4_MIST 0x02         /* Set by BattleEffect_ApplyMist; blocks opponent stat reductions in BattleStats_IsBlockedByMist. */
#define SUBSTATUS4_FOCUS_ENERGY 0x04 /* Set by BattleEffect_ApplyFocusEnergy; boosts critical-hit stage in BattleDamage_RollCriticalHit. */
/* 0x08: unused in fragment79. */
#define SUBSTATUS4_SUBSTITUTE 0x10   /* Set by BattleEffect_ApplySubstitute; redirects damage to substituteHp and blocks status moves. */
#define SUBSTATUS4_RECHARGE 0x20     /* Set by BattleEffect_SetRechargeFlag (Hyper Beam); skips next action in BattleTurn_CheckMoveStatus. */
#define SUBSTATUS4_RAGE 0x40         /* Set by BattleCommand_SetRageFlag; each hit taken raises the Rage counter (unk_1D) in BattleEffect_BuildTargetRage, and BattleCommand_ScaleRageDamage multiplies damage by counter + 1. Attack is not raised. */
#define SUBSTATUS4_LEECH_SEED 0x80   /* Set by BattleEffect_ApplyLeechSeed; drains 1/8 max HP per turn and cleared by Rapid Spin. */

/*
 * BattleMonRuntime.subStatus5 (u8, offset 0x11)
 * Mirrored at unk_func_84154C10.subStatus5 (offset 0x19) for COM simulation.
 *
 * Gen 2 SubStatus5 volatile flags (corresponds to Stadium 1's uniqueStatusFlags;
 * Reflect and Light Screen moved to BattleTeam.sideScreens in Gen 2).
 */
#define SUBSTATUS5_TOXIC 0x01        /* Set by BattleEffect_ApplyPoisonOrToxic; escalates residual poison damage each turn. */
/* 0x02, 0x04: unused in fragment79 (Reflect and Light Screen live in BattleTeam.sideScreens). */
#define SUBSTATUS5_TRANSFORMED 0x08  /* Set by BattleEffect_ApplyTransform; skips party move PP writeback and blocks re-Transform. */
#define SUBSTATUS5_ENCORED 0x10      /* Set by BattleEffect_ApplyEncore; forces repeated move in BattleMove_ResolveSelectedMoves. */
#define SUBSTATUS5_LOCK_ON 0x20      /* Set on target by BattleCommand_LockOn; consumed by BattleMove_ConsumeLockOnGuarantee. */
#define SUBSTATUS5_DESTINY_BOND 0x40 /* Set by BattleCommand_DestinyBond; checked on KO in BattleEffect_CheckTargetFaintAndDestinyBond. */
#define SUBSTATUS5_CANT_ESCAPE 0x80  /* Set by BattleCommand_ApplyMeanLook; prevents opponent switching in BattleSelection_HandlePartyChoice. */

/*
 * BattleTeam.sideScreens (u8, offset 0x00B)
 * Mirrored at sComSimBattleState[side * 0xCC + 3] for COM simulation.
 *
 * Per-side field conditions and screens (//@src/fragments/battle_engine/fragment79_393CA0.c).
 */
#define SIDE_SCREEN_SPIKES 0x01       /* Set by BattleCommand_Spikes; deals 1/8 max HP on grounded switch-in; cleared by Rapid Spin. */
/* 0x02: unused in fragment79. */
#define SIDE_SCREEN_SAFEGUARD 0x04    /* Set by BattleCommand_Safeguard (5 turns in safeguardTurns); blocks major status and confusion. */
#define SIDE_SCREEN_LIGHT_SCREEN 0x08 /* Set by BattleEffect_ApplyLightScreen (5 turns in lightScreenTurns); doubles Special Defense. */
#define SIDE_SCREEN_REFLECT 0x10      /* Set by BattleEffect_ApplyReflect (5 turns in reflectTurns); doubles Defense. */

#endif /* STATUS_H */
