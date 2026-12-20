#include "global.h"
#include "C290.h"


/* Always returns 0. GbPak_InitializePorts skips port 3 when it is nonzero; Stadium 1's
 * Controller_CheckAccessoryEeprom probes an accessory EEPROM on that port there. */
s32 func_8000B690(void) {
    return 0;
}
