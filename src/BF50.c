#include "global.h"
#include "BF50.h"


u16 MathUtil_Atan2Lookup(f32 y, f32 x) {
    u16 ret;

    if (x == 0) {
        ret = D_8008CE50[0];
    } else {
        ret = D_8008CE50[(s32)(y / x * 1024 + 0.5f)];
    }
    return ret;
}

s16 MathUtil_Atan2s(f32 y, f32 x) {
    u16 ret;

    if (x >= 0) {
        if (y >= 0) {
            if (y >= x) {
                ret = MathUtil_Atan2Lookup(x, y);
            } else {
                ret = DEG_TO_BINANG(90) - MathUtil_Atan2Lookup(y, x);
            }
        } else {
            y = -y;
            if (y < x) {
                ret = DEG_TO_BINANG(90) + MathUtil_Atan2Lookup(y, x);
            } else {
                ret = DEG_TO_BINANG(180) - MathUtil_Atan2Lookup(x, y);
            }
        }
    } else {
        x = -x;
        if (y < 0) {
            y = -y;
            if (y >= x) {
                ret = DEG_TO_BINANG(180) + MathUtil_Atan2Lookup(x, y);
            } else {
                ret = DEG_TO_BINANG(270) - MathUtil_Atan2Lookup(y, x);
            }
        } else {
            if (y < x) {
                ret = DEG_TO_BINANG(270) + MathUtil_Atan2Lookup(y, x);
            } else {
                ret = -MathUtil_Atan2Lookup(x, y);
            }
        }
    }
    return ret;
}

s32 MathUtil_Random16(void) { return guRandom() & 0xFFFF; }

f32 MathUtil_Random_ZeroOne(void) { return (f32)MathUtil_Random16() / 65536.0f; }
