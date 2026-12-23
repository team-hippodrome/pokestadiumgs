#include "global.h"
#include "fragment79.h"


/* Scales nonzero move damage by 1.5x or 0.5x using the 0xFF-terminated (weather, type, multiplier/10) table sWeatherTypeDamageModifiers (Rain boosts Water/halves Fire; Sun boosts Fire/halves Water), clamping nonzero results to at least 1. */
void BattleDamage_ApplyWeatherModifier(s32 *arg0, u8 arg1, u8 arg2) {
    u8 *entry = sWeatherTypeDamageModifiers;
    if (*arg0 == 0) return;
    while (entry[0] != 0xFF) {
        if (arg1 == entry[0] && arg2 == entry[1]) {
            *arg0 *= entry[2];
            *arg0 /= 10;
            if (*arg0 == 0) *arg0 += 1;
            return;
        }
        entry += 3;
    }
}
