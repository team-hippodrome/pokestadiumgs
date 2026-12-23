#include "global.h"
#include "fragment79.h"

/* Computes maxHp >> shift clamped to remaining current HP. */
u16 BattleCom_CalcClampedHpFraction(u16 arg0, u16 arg1, u8 arg2) {
    s32 result;
    arg1 >>= arg2;
    result = (arg0 < arg1) ? arg0 : arg1;
    return result;
}

/* Computes maxHp >> shift clamped to missing HP (maxHp - hp). */
u16 BattleCom_CalcClampedHealAmount(u16 arg0, u16 arg1, u8 arg2) {
    s32 result;
    arg0 = arg1 - arg0;
    arg1 >>= arg2;
    result = (arg0 < arg1) ? arg0 : arg1;
    return result;
}

/* Scales numerator/denominator onto a 0..255 byte and stores it in *out. */
void BattleCom_CalcScaledRatioByte(u8 *arg0, u16 arg1, u16 arg2) {
    s32 result = 255;

    if (arg2) {
        result = (arg1 * 255) / (u16)arg2;
    }
    if (result > 255) {
        result = 255;
    }
    *arg0 = result;
}
