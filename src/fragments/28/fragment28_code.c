#include "global.h"
#include "fragment28.h"
#include "4420.h"
#include "78D0.h"
#include "3280.h"
#include "47580.h"
#include "8470.h"


extern u8 D_1000000[];
extern u8 D_81000000[];
extern u8 D_446E30[];
extern u8 D_447D00[];
extern u8 fragment26_ROM_START[];
extern u8 fragment27_ROM_START[];
extern u8 *Fragment_Load(s32 id, u8 *rom_start, u8 *rom_end);
extern void func_80047610(void);
s32 fragment28_main(UNUSED s32 arg0, UNUSED s32 arg1) {
    main_pool_push_state(0x4241544C);
    Gfx_InitDisplayListBuffers(0x30000, 0);
    StageContext_Allocate(0, 1, 3, 1, 2, 1);
    D_8FE00118 = func_80047588(7, 0);
    Asset_LoadToSegment((((u32)&D_1000000 & 0x0F000000) >> 24), D_446E30, D_447D00, 0);
    Fragment_Load((((u32)&D_81000000 & 0x0FF00000) >> 20) - 0x10, fragment26_ROM_START, fragment27_ROM_START);
    func_80047610();
    Gfx_FreeDisplayListBuffers();
    main_pool_pop_state(0x4241544C);
    return 0;
}
