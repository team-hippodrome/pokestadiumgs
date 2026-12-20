#include "229E0.h"
#include "36220.h"


s32 D_80124D00[19];

extern u8 D_437670[];
/* Decompresses the 19-word ROM offset table into D_80124D00 at boot. */
void RomTable_Load(void) {
    s32 *src;
    s32 i;

    main_pool_push_state('ROMT');
    src = Asset_LoadCompressed(D_437620, D_437670, 0, 0);
    for (i = 0; i < 19; i++) {
        D_80124D00[i] = src[i];
    }
    main_pool_pop_state('ROMT');
}

/* Returns entry arg0 (0-18, else 0) of the 19-word ROM table D_80124D00 that RomTable_Load decompresses at boot. Every
 * caller passes the result to BinArchive_Open as the ROM address of an archive (for example entries 1, 2, 4, 8 and 0x11
 * in the resource manager). Operation fully determined by the body. */
s32 RomTable_GetArchiveAddress(s32 arg0) { s32 result = 0; if (arg0 >= 0 && arg0 < 19) result = *((s32 *)((u8 *)D_80124D00 + arg0 * 4)); return result; }

