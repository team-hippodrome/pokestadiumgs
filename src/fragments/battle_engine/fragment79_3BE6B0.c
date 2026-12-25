#include "global.h"
#include "fragment79.h"

extern void BattleCom_CalcMoveExecutionChance(u8 *, u8);
extern void BattlePlan_UpdateMoveAccuracy(u8 *, u8);
extern void BattleCom_PlanMoveDamageAndHeal(u8 *, u8);
extern void BattleCom_ScoreMoveSecondaryEffect(u8 *, u8);
extern void BattleEffects_PlanResidualDamage(u8 *, u8);
/* Evaluates one side's execution chance, accuracy, damage/recovery, secondary effects, and residual damage for a branch. */
void BattleCom_EvalSideTurnStep(u8 *arg0, u8 arg1) {
    BattleCom_CalcMoveExecutionChance(arg0, (u8)arg1);
    BattlePlan_UpdateMoveAccuracy(arg0, (u8)arg1);
    BattleCom_PlanMoveDamageAndHeal(arg0, (u8)arg1);
    BattleCom_ScoreMoveSecondaryEffect(arg0, (u8)arg1);
    BattleEffects_PlanResidualDamage(arg0, (u8)arg1);
}

/* mkdraft:BattleCom_SimulateStayBranches begin */
u8 BattleCom_PredictBestAttackMove(u8);
u8 BattleCom_GetPredictedSwitchScore(void);
void BattleCom_ResolveStayTurnEffects(u8 *);
void BattleCom_ApplySpikesSwitchDamage(u8 *, u8);

/* Simulates a stay-in candidate across opponent-stay and (if likely) opponent-switch probability branches. */
void BattleCom_SimulateStayBranches(unk_D_8419D7C0 *arg0) {
    u8 side;
    u8 other_side;
    u8 count;
    u8 *plan;
    u8 amount;
    s32 count_word;
    side = BattleCom_GetDecidingSide();
    other_side = (1 - side) & 0xFF;
    count = BattleCom_GetPredictedSwitchScore();
    BattleState_PushSnapshot();
    plan = BattleCom_AllocPlanBranch(arg0);
    count_word = count;
    BattleCom_InitPlanBranchHeader(plan, (0xFF - count) & 0xFF);
    *(u8 *)((u32)plan + (u32)other_side + 6) = BattleCom_PredictBestAttackMove(other_side);
    if (BattleCom_DoesComActFirst(plan) != 0) {
        plan[5] = side;
    } else {
        plan[5] = other_side;
    }
    BattleCom_EvalSideTurnStep(plan, side);
    BattleCom_EvalSideTurnStep(plan, other_side);
    BattleCom_ResolveStayTurnEffects(plan);
    BattleCom_PopSimSnapshot();
    if (count_word > 0) {
        BattleState_PushSnapshot();
        plan = BattleCom_AllocPlanBranch(arg0);
        plan[1] = plan[1] | 4;
        BattleCom_InitPlanBranchHeader(plan, count);
        BattlePlan_ApplyPursuitMultiplier(plan, side);
        *(u8 *)((u32)plan + (u32)other_side + 2) = BattleCom_GetPredictedSwitchSlot();
        amount = BattleCom_GetPredictedSwitchSlot();
        BattleCom_SimSwitchSideActiveMon(other_side, amount);
        BattleCom_ApplySpikesSwitchDamage(plan, other_side);
        BattleCom_EvalSideTurnStep(plan, side);
        BattleCom_PopSimSnapshot();
    }
}
/* mkdraft:BattleCom_SimulateStayBranches end */

/* Resets branch count and runs stay-in turn simulation for a candidate move plan. */
void BattleCom_SimulateStayCandidate(unk_D_8419D7C0 *arg0) {
    arg0->unk_01 = 0;
    BattleCom_SimulateStayBranches(arg0);
}

/* mkdraft:BattleCom_SimulateSwitchCandidate begin */
extern void BattleEffects_PlanResidualDamage(u8 *state, u8 side);
extern u8 BattleCom_PredictBestAttackMove(u8);
extern void BattleCom_PlanMoveDamageAndHeal(u8 *arg0, u8 arg1);
extern void BattleCom_ToggleChargeTurnFlags(u8 *arg0, u8 arg1);
extern void BattleCom_ApplyResidualDamageToHp(u8 *arg0, u8 arg1);
extern void BattleCom_ResolveSwitchTurnEffects(u8 *arg0);
extern void BattleCom_CalcMoveExecutionChance(u8 *arg0, u8 arg1);
extern void BattleCom_ApplySpikesSwitchDamage(u8 *plan, u8 side);
extern void BattleCom_ScoreMoveSecondaryEffect(u8 *arg0, u8 arg1);

/* Simulates a switch-in candidate including forced-switch handling, voluntary switch incoming hit, Pursuit, Spikes, and next-turn exchange. */
void BattleCom_SimulateSwitchCandidate(unk_D_8419D7C0 *arg0) {
    u8 side;
    u8 other;
    u8 *state;
    s32 m1;
    s32 m2;
    s32 m3;
    s32 m4;
    u8 *other_slot;
    u8 m5;

    side = BattleCom_GetDecidingSide();
    other = (1 - side) & 0xFF;
    arg0->unk_01 = 0;
    BattleState_PushSnapshot();
    if (arg0->unk_00 & 4) {
        state = BattleCom_AllocPlanBranch(arg0);
        if (BattleCom_GetSimActiveMon(other)->hp == 0) {
            m1 = BattleCom_GetPredictedSwitchSlot();
            *(u8 *)((u32)state + (u32)other + 2) = m1;
            m2 = BattleCom_GetPredictedSwitchSlot();
            BattleCom_SimSwitchSideActiveMon(other, m2);
            BattleCom_ApplySpikesSwitchDamage(state, other);
        }
        m5 = *(u8 *)((u32)state + (u32)side + 2);
        other_slot = (u8 *)((u32)state + (u32)other);
        BattleCom_SimSwitchSideActiveMon(side, m5);
        BattleCom_ApplySpikesSwitchDamage(state, side);
    } else {
        state = BattleCom_AllocPlanBranch(arg0);
        state[1] = state[1] | 3;
        *(u8 *)((u32)state + (u32)other + 6) = BattleCom_PredictBestAttackMove(other);
        BattlePlan_ApplyPursuitMultiplier(state, other);
        BattleCom_SimSwitchSideActiveMon(side, *(u8 *)((u32)state + (u32)side + 2));
        BattleCom_ApplySpikesSwitchDamage(state, side);
        BattleCom_InitPlanBranchHeader(state, 0xFF);
        BattleCom_CalcMoveExecutionChance(state, other);
        BattlePlan_UpdateMoveAccuracy(state, other);
        BattleCom_PlanMoveDamageAndHeal(state, other);
        BattleCom_ScoreMoveSecondaryEffect(state, other);
        BattleCom_ToggleChargeTurnFlags(state, other);
        BattleEffects_PlanResidualDamage(state, other);
        BattleCom_ApplyResidualDamageToHp(state, other);
        other_slot = (u8 *)((u32)(state = BattleCom_AllocPlanBranch(arg0)) + (u32)other);
    }
    if (sBattleContext->weatherTurns == 1) {
        BattleCom_GetSimBattleState()->unk_198 = 0;
    }
    if (BattleCom_GetSimActiveMon(other)->hp == 0) {
        m3 = BattleCom_GetPredictedSwitchSlot();
        other_slot[2] = m3;
        m4 = BattleCom_GetPredictedSwitchSlot();
        BattleCom_SimSwitchSideActiveMon(other, m4);
        BattleCom_ApplySpikesSwitchDamage(state, other);
    }
    state[1] = state[1] | 2;
    BattleCom_InitPlanBranchHeader(state, 0xFF);
    other_slot[6] = BattleCom_PredictBestAttackMove(other);
    if (BattleCom_DoesComActFirst(state) != 0) {
        state[5] = side;
    } else {
        state[5] = other;
    }
    BattleCom_EvalSideTurnStep(state, side);
    BattleCom_EvalSideTurnStep(state, other);
    BattleCom_ResolveSwitchTurnEffects(state);
    BattleCom_PopSimSnapshot();
}
/* mkdraft:BattleCom_SimulateSwitchCandidate end */
