#include "global.h"
#include "C290.h"

/* Always returns 0, so GbPak_InitializePorts never skips port 3. Stadium 1's version probed a peripheral
 * on controller port 3; Stadium 2 leaves only this stub. */
s32 func_8000B690(void) {
    return 0;
}
