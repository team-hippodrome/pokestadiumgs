#include "global.h"
#include "fragment26.h"
#include "geo.h"


void DisplayList_BuildOptionalPlusSegment(Gfx *gfx, u32 *addresses) {
    if (D_8009491C->textureMode == 0) {
        gSPDisplayList(gfx++, addresses[0]);
    }
    gSPDisplayList(gfx++, addresses[1]);
    gSPEndDisplayList(gfx++);
}

extern Gfx *Gfx_AllocDisplayList();
void func_81003A74(s32 arg0, Func81003A74State *state) {
    Gfx *gfx;
    u32 *addresses;
    if (arg0 == 2) {
        addresses = state->addresses;
        gfx = Gfx_AllocDisplayList(0x50);
        state->gfx = gfx;
        DisplayList_BuildOptionalPlusSegment(gfx, addresses);
    }
}
