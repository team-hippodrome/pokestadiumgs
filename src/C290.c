#include "global.h"
#include "C290.h"

/* Always returns 0, so GbPak_InitializePorts never skips port 3. Stadium 1's version probed a peripheral
 * on controller port 3; Stadium 2 leaves only this stub.
 * pj64 (Dec 20 hunt on a382167): hit on boot with a Transfer Pak on controller port 4 (0-indexed port 3), called from GbPak_InitializePorts+0xA4. */
s32 func_8000B690(void) {
    return 0;
}
