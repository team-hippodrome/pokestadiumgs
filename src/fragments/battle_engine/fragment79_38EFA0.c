#include "global.h"
#include "fragment79.h"


/* Empty retail stub with no body or callers. */
void func_8411F710(void) {
}

/* Empty retail debug draw stub invoked by BattleAnim_DispatchDebugDraw. */
void func_8411F718(void) {
}

/* Debug render hook invoked by actor lifecycle operation 5 that calls empty stub func_8411F718 and returns 0 (misnamed BattleAnim_DispatchDebugDraw from signature collision). */
s32 BattleAnim_DispatchDebugDraw(void) {
    func_8411F718();
    return 0;
}
