#include "global.h"
#include "fragment56.h"
#include "27590.h"
#include "4420.h"
#include "44E70.h"
#include "78D0.h"
#include "audio_cue_dispatch.h"
#include "dp_intro.h"
#include "fragments/minigame_shared_graphics/fragment2.h"
#include "4CC20.h"
#include "47580.h"
#include "36300.h"
#include "3280.h"
#include "3A00.h"
#include "38A00.h"
#include "39C70.h"
#include "geo.h"
#include "controller.h"
#include "fragment64_shared.h"

extern S1_unk_D_86002F58_004_000 D_86808C68[];
extern S1_unk_D_86002F58_004_000 D_8681E3AC[];
extern S1_unk_D_86002F58_004_000 D_8681E928[];
extern S1_unk_D_86002F58_004_000 D_868086C8[];


s32 func_86800020(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    f32 temp_fv0;
    temp_fv0 = (f32)((s32)(arg1 - arg3) / (s32)(arg0 - arg2));
    return (s32)(((f32)arg4 * temp_fv0) + (f32)(arg1 - (s32)((f32)arg0 * temp_fv0)));
}

extern s32 D_86807CCC[];
extern s32 D_8680863C;
extern s32 D_8682F2A8;
extern s32 ResourceManager_GetTexture(s32, s32);
extern u8 *Texture_GetData(u8 *);
extern void GeoRender_ApplyMaterialState(void);
void Fragment56_TextureFadeCallback(s32 event, void *arg1) {
    s32 alpha;
    s32 asset;
    u32 texture_frame;
    S1_unk_D_86002F58_004_000 *node;
    if (event == 0) {
        ResourceManager_GetTexture(152, D_86807CCC[0]);
    }
    if (event == 5) {
        node = D_8009491C;
        if (((u32)node->unk_000.unk_14) >= 12U) {
            *(u32 *)((u8 *)node + 0x14) = 11;
        }
        texture_frame = ((u32)node->unk_000.unk_14);
        asset = ResourceManager_GetTexture(152, D_86807CCC[texture_frame]);
        if (((u32)node->unk_000.unk_14) < 8U) {
            alpha = func_86800020(0, 255, 6, 185, ((u32)node->unk_000.unk_14));
        } else {
            alpha = func_86800020(6, 185, 11, 0, ((u32)node->unk_000.unk_14));
        }
        gDPPipeSync(D_800D0510++);
        gDPSetPrimColor(D_800D0510++, 0, 0, 0, 0, 0, alpha);
        gDPSetCombine(D_800D0510++, 0xFF97FF, 0xFFFCFE38);
        gSPSegment(D_800D0510++, 15, Texture_GetData((u8 *)asset));
        gSPDisplayList(D_800D0510++, D_8680863C);
        GeoRender_ApplyMaterialState();
        if (*(s32 *)((u8 *)&D_8682F2A8 + 0xC) == 0 && D_8682F2A8 < 9) {
            (*(u32 *)((u8 *)node + 0x14))++;
        }
        if (D_8682F2A8 == 8) {
            (*(u32 *)((u8 *)node + 0x14))--;
        }
    }
}

s32 D_868074C0[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11 };
s32 D_868074F0[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 0 };
u8 D_86807518[] = { 0x00, 0x00, 0x00, 0x03, 0x02, 0x06 };
u8 D_86807520[] = { 0x01, 0x00, 0x00, 0x03, 0x02, 0x06 };
u8 D_86807528[] = { 0x01, 0x00, 0x00, 0x00, 0x00, 0x03, 0x03, 0x02, 0x06 };
u8 D_86807534[] = { 0x00, 0x00, 0x00, 0x01, 0x00, 0x03, 0x03, 0x02, 0x06 };
u8 D_86807540[] = { 0x01, 0x00, 0x00, 0x02, 0x00, 0x03, 0x00, 0x00, 0x01, 0x03, 0x02, 0x06 };
u8 D_8680754C[] = { 0x01, 0x00, 0x00, 0x00, 0x00, 0x03, 0x02, 0x00, 0x02, 0x03, 0x02, 0x06 };
u8 D_86807558[] = { 0x00, 0x00, 0x00, 0x01, 0x00, 0x03, 0x02, 0x00, 0x02, 0x03, 0x02, 0x06 };
u8 D_86807564[] = { 0x01, 0x00, 0x00, 0x02, 0x00, 0x01, 0x00, 0x00, 0x03, 0x03, 0x02, 0x06 };
u8 D_86807570[] = { 0x01, 0x00, 0x00, 0x02, 0x00, 0x02, 0x01, 0x00, 0x03, 0x03, 0x02, 0x06 };
u8 D_8680757C[] = { 0x01, 0x01, 0x00, 0x03, 0x02, 0x06 };
u8 D_86807584[] = { 0x00, 0x01, 0x00, 0x03, 0x02, 0x06 };
u8 D_8680758C[] = { 0x01, 0x01, 0x00, 0x00, 0x00, 0x02, 0x01, 0x00, 0x02, 0x03, 0x02, 0x06 };
u8 D_86807598[] = { 0x01, 0x01, 0x00, 0x02, 0x00, 0x02, 0x01, 0x00, 0x02, 0x03, 0x02, 0x06 };
u8 D_868075A4[] = { 0x00, 0x01, 0x00, 0x01, 0x00, 0x02, 0x00, 0x00, 0x02, 0x03, 0x02, 0x06 };
u8 D_868075B0[] = { 0x01, 0x00, 0x00, 0x00, 0x01, 0x03, 0x02, 0x00, 0x03, 0x03, 0x02, 0x06 };
u8 D_868075BC[] = { 0x01, 0x00, 0x00, 0x02, 0x00, 0x03, 0x01, 0x00, 0x02, 0x02, 0x00, 0x02, 0x03, 0x02, 0x06 };
u8 D_868075CC[] = { 0x01, 0x00, 0x00, 0x02, 0x00, 0x02, 0x00, 0x00, 0x02, 0x02, 0x01, 0x05, 0x03, 0x02, 0x06 };
u8 D_868075DC[] = { 0x00, 0x00, 0x00, 0x02, 0x00, 0x02, 0x01, 0x00, 0x02, 0x02, 0x01, 0x01, 0x03, 0x02, 0x06 };
u8 D_868075EC[] = { 0x01, 0x00, 0x00, 0x00, 0x00, 0x01, 0x02, 0x00, 0x02, 0x01, 0x01, 0x01, 0x00, 0x00, 0x02, 0x03, 0x02, 0x06 };
u8 D_86807600[] = { 0x00, 0x00, 0x00, 0x02, 0x00, 0x02, 0x01, 0x00, 0x03, 0x02, 0x01, 0x00, 0x02, 0x00, 0x03, 0x03, 0x02, 0x06 };
u8 D_86807614[] = { 0x00, 0x00, 0x00, 0x00, 0x01, 0x03, 0x01, 0x00, 0x02, 0x02, 0x00, 0x03, 0x00, 0x00, 0x01, 0x03, 0x02, 0x06 };
u8 D_86807628[] = { 0x02, 0x01, 0x00, 0x01, 0x01, 0x00, 0x00, 0x00, 0x02, 0x02, 0x00, 0x03, 0x01, 0x00, 0x02, 0x03, 0x02, 0x06 };
u8 D_8680763C[] = { 0x01, 0x01, 0x00, 0x02, 0x00, 0x02, 0x00, 0x01, 0x01, 0x02, 0x01, 0x03, 0x00, 0x00, 0x01, 0x03, 0x02, 0x06 };
u8 D_86807650[] = { 0x01, 0x01, 0x00, 0x02, 0x01, 0x03, 0x01, 0x00, 0x01, 0x01, 0x00, 0x02, 0x00, 0x00, 0x01, 0x03, 0x02, 0x06 };
u8 D_86807664[] = { 0x01, 0x00, 0x00, 0x02, 0x00, 0x02, 0x01, 0x00, 0x02, 0x02, 0x00, 0x01, 0x01, 0x00, 0x02, 0x03, 0x02, 0x06 };
u8 D_86807678[] = { 0x01, 0x00, 0x00, 0x00, 0x00, 0x02, 0x02, 0x00, 0x02, 0x01, 0x00, 0x02, 0x00, 0x00, 0x01, 0x03, 0x02, 0x06 };
u8 D_8680768C[] = { 0x01, 0x00, 0x00, 0x02, 0x01, 0x01, 0x00, 0x00, 0x01, 0x02, 0x00, 0x02, 0x01, 0x01, 0x01, 0x00, 0x00, 0x01, 0x01, 0x00, 0x02, 0x03, 0x02, 0x06 };
u8 D_868076A4[] = { 0x00, 0x00, 0x00, 0x00, 0x01, 0x02, 0x00, 0x00, 0x02, 0x00, 0x01, 0x02, 0x00, 0x00, 0x02, 0x03, 0x02, 0x06 };
u8 D_868076B8[] = { 0x01, 0x01, 0x00, 0x00, 0x00, 0x01, 0x01, 0x00, 0x02, 0x02, 0x00, 0x03, 0x00, 0x01, 0x01, 0x00, 0x00, 0x02, 0x03, 0x02, 0x06 };
u8 D_868076D0[] = { 0x01, 0x00, 0x00, 0x01, 0x01, 0x02, 0x00, 0x00, 0x00, 0x02, 0x00, 0x02, 0x00, 0x00, 0x02, 0x01, 0x00, 0x02, 0x00, 0x01, 0x00, 0x03, 0x02, 0x06 };
u8 D_868076E8[] = { 0x01, 0x00, 0x00, 0x00, 0x01, 0x03, 0x02, 0x00, 0x00, 0x02, 0x00, 0x02, 0x01, 0x00, 0x03, 0x00, 0x01, 0x00, 0x03, 0x02, 0x06 };
u8 D_86807700[] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x02, 0x00, 0x02, 0x01, 0x01, 0x01, 0x01, 0x00, 0x02, 0x01, 0x00, 0x01, 0x02, 0x00, 0x02, 0x03, 0x02, 0x06 };
u8 D_86807718[] = { 0x00, 0x00, 0x00, 0x01, 0x00, 0x02, 0x00, 0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x01, 0x02, 0x02, 0x00, 0x00, 0x00, 0x00, 0x02, 0x03, 0x02, 0x06 };
u8 D_86807730[] = { 0x01, 0x01, 0x00, 0x02, 0x00, 0x01, 0x01, 0x00, 0x03, 0x02, 0x01, 0x01, 0x01, 0x01, 0x03, 0x02, 0x00, 0x01, 0x03, 0x02, 0x06 };
u8 D_86807748[] = { 0x01, 0x00, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00, 0x02, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x02, 0x00, 0x01, 0x01, 0x02, 0x00, 0x00, 0x03, 0x02, 0x06 };
u8 D_86807764[] = { 0x01, 0x00, 0x00, 0x00, 0x00, 0x02, 0x02, 0x01, 0x00, 0x01, 0x00, 0x02, 0x02, 0x00, 0x02, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x03, 0x02, 0x06 };
u8 D_8680777C[] = { 0x02, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x01, 0x00, 0x01, 0x02, 0x00, 0x00, 0x02, 0x00, 0x00, 0x01, 0x01, 0x00, 0x02, 0x03, 0x02, 0x06 };
u8 D_86807794[] = { 0x01, 0x01, 0x00, 0x01, 0x00, 0x02, 0x01, 0x00, 0x01, 0x02, 0x01, 0x01, 0x02, 0x00, 0x02, 0x02, 0x00, 0x01, 0x03, 0x02, 0x06 };
u8 D_868077AC[] = { 0x00, 0x00, 0x00, 0x02, 0x00, 0x01, 0x02, 0x00, 0x02, 0x00, 0x00, 0x02, 0x01, 0x00, 0x01, 0x01, 0x00, 0x02, 0x03, 0x02, 0x06 };
u8 D_868077C4[] = { 0x00, 0x01, 0x00, 0x02, 0x00, 0x00, 0x02, 0x00, 0x01, 0x01, 0x00, 0x02, 0x02, 0x01, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x02, 0x00, 0x00, 0x00, 0x02, 0x01, 0x00, 0x03, 0x02, 0x06 };
u8 D_868077E4[] = { 0x01, 0x00, 0x00, 0x02, 0x00, 0x02, 0x01, 0x01, 0x00, 0x01, 0x00, 0x02, 0x00, 0x01, 0x02, 0x01, 0x01, 0x02, 0x02, 0x01, 0x00, 0x00, 0x00, 0x01, 0x03, 0x02, 0x06 };
u8 D_86807800[] = { 0x01, 0x01, 0x00, 0x00, 0x01, 0x02, 0x01, 0x00, 0x02, 0x02, 0x01, 0x00, 0x00, 0x01, 0x02, 0x01, 0x01, 0x02, 0x02, 0x01, 0x00, 0x03, 0x02, 0x06 };
u8 D_86807818[] = { 0x01, 0x01, 0x00, 0x00, 0x01, 0x01, 0x02, 0x00, 0x01, 0x02, 0x01, 0x02, 0x00, 0x01, 0x01, 0x01, 0x00, 0x01, 0x00, 0x01, 0x02, 0x02, 0x01, 0x01, 0x03, 0x02, 0x06 };
u8 D_86807834[] = { 0x00, 0x00, 0x00, 0x02, 0x00, 0x01, 0x01, 0x00, 0x01, 0x00, 0x01, 0x01, 0x01, 0x01, 0x02, 0x02, 0x01, 0x01, 0x00, 0x00, 0x01, 0x01, 0x00, 0x01, 0x02, 0x00, 0x01, 0x03, 0x02, 0x06 };
u8 D_86807854[] = { 0x01, 0x00, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00, 0x01, 0x00, 0x00, 0x01, 0x02, 0x00, 0x01, 0x02, 0x00, 0x01, 0x00, 0x00, 0x01, 0x00, 0x00, 0x01, 0x01, 0x00, 0x01, 0x01, 0x00, 0x01, 0x03, 0x02, 0x06 };
u8 D_86807878[] = { 0x01, 0x00, 0x00, 0x02, 0x00, 0x02, 0x01, 0x00, 0x02, 0x02, 0x00, 0x01, 0x01, 0x00, 0x01, 0x00, 0x00, 0x02, 0x02, 0x00, 0x01, 0x03, 0x02, 0x06 };
u8 D_86807890[] = { 0x01, 0x01, 0x00, 0x01, 0x00, 0x01, 0x02, 0x00, 0x02, 0x01, 0x00, 0x02, 0x02, 0x01, 0x00, 0x02, 0x00, 0x02, 0x01, 0x00, 0x01, 0x00, 0x00, 0x02, 0x03, 0x02, 0x06 };
u8 D_868078AC[] = { 0x01, 0x01, 0x00, 0x02, 0x00, 0x00, 0x01, 0x00, 0x02, 0x00, 0x01, 0x00, 0x02, 0x00, 0x02, 0x01, 0x00, 0x02, 0x00, 0x01, 0x00, 0x03, 0x02, 0x06 };
u8 D_868078C4[] = { 0x01, 0x00, 0x00, 0x01, 0x01, 0x01, 0x02, 0x00, 0x01, 0x02, 0x01, 0x01, 0x01, 0x00, 0x01, 0x01, 0x01, 0x01, 0x02, 0x00, 0x01, 0x02, 0x01, 0x01, 0x01, 0x00, 0x01, 0x01, 0x01, 0x01, 0x03, 0x02, 0x06 };
u8 D_868078E8[] = { 0x01, 0x00, 0x00, 0x00, 0x00, 0x01, 0x02, 0x00, 0x01, 0x00, 0x00, 0x01, 0x01, 0x00, 0x01, 0x01, 0x01, 0x02, 0x00, 0x01, 0x01, 0x02, 0x00, 0x01, 0x03, 0x02, 0x06 };
u8 D_86807904[] = { 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x02, 0x00, 0x01, 0x01, 0x01, 0x01, 0x00, 0x01, 0x01, 0x02, 0x00, 0x00, 0x02, 0x01, 0x02, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x01, 0x00, 0x01, 0x03, 0x02, 0x06 };
u8 D_86807928[] = { 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x01, 0x02, 0x01, 0x00, 0x02, 0x00, 0x01, 0x00, 0x01, 0x01, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x01, 0x02, 0x01, 0x00, 0x02, 0x00, 0x01, 0x03, 0x02, 0x06 };
u8 D_86807950[] = { 0x00, 0x01, 0x00, 0x01, 0x01, 0x02, 0x00, 0x00, 0x01, 0x02, 0x01, 0x01, 0x00, 0x01, 0x01, 0x02, 0x00, 0x01, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x02, 0x01, 0x01, 0x03, 0x02, 0x06 };
u8 D_86807970[] = { 0x00, 0x00, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00, 0x01, 0x02, 0x01, 0x01, 0x00, 0x00, 0x01, 0x02, 0x00, 0x01, 0x00, 0x00, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x01, 0x01, 0x00, 0x02, 0x03, 0x02, 0x06 };
u8 D_86807994[] = { 0x01, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x01, 0x02, 0x00, 0x01, 0x02, 0x00, 0x01, 0x02, 0x00, 0x01, 0x00, 0x00, 0x01, 0x00, 0x00, 0x01, 0x00, 0x00, 0x01, 0x01, 0x00, 0x01, 0x03, 0x02, 0x06 };
u8 D_868079B8[] = { 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x02, 0x01, 0x00, 0x00, 0x01, 0x02, 0x02, 0x00, 0x00, 0x01, 0x00, 0x02, 0x02, 0x01, 0x00, 0x01, 0x01, 0x02, 0x00, 0x00, 0x00, 0x02, 0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x01, 0x03, 0x02, 0x06 };
u8 D_868079E0[] = { 0x00, 0x01, 0x00, 0x02, 0x00, 0x00, 0x00, 0x01, 0x01, 0x02, 0x00, 0x00, 0x01, 0x00, 0x01, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x02, 0x00, 0x01, 0x00, 0x01, 0x01, 0x02, 0x00, 0x00, 0x00, 0x01, 0x01, 0x02, 0x00, 0x00, 0x01, 0x00, 0x01, 0x01, 0x00, 0x01, 0x03, 0x02, 0x06 };
u8 D_86807A14[] = { 0x01, 0x00, 0x00, 0x02, 0x00, 0x01, 0x01, 0x00, 0x01, 0x02, 0x00, 0x02, 0x01, 0x00, 0x01, 0x02, 0x00, 0x01, 0x00, 0x00, 0x02, 0x00, 0x00, 0x01, 0x03, 0x02, 0x06 };
u8 D_86807A30[] = { 0x00, 0x01, 0x00, 0x01, 0x01, 0x02, 0x02, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x01, 0x02, 0x00, 0x01, 0x01, 0x01, 0x01, 0x02, 0x00, 0x00, 0x00, 0x02, 0x01, 0x00, 0x00, 0x01, 0x02, 0x03, 0x02, 0x06 };
u8 D_86807A54[] = { 0x00, 0x00, 0x00, 0x02, 0x00, 0x01, 0x00, 0x01, 0x01, 0x00, 0x00, 0x01, 0x01, 0x00, 0x01, 0x00, 0x00, 0x02, 0x02, 0x00, 0x01, 0x00, 0x00, 0x02, 0x03, 0x02, 0x06 };
u8 D_86807A70[] = { 0x03, 0x02, 0x06 };
u8 *D_86807A74[] = {
    D_86807518,
    D_86807520,
    D_86807528,
    D_86807534,
    D_86807540,
    D_8680754C,
    D_86807558,
    D_86807564,
    D_86807570,
    D_8680757C,
    D_86807584,
    D_8680758C,
    D_86807598,
    D_868075A4,
    D_868075B0,
    D_868075BC,
    D_868075CC,
    D_868075DC,
    D_868075EC,
    D_86807600,
    D_86807614,
    D_86807628,
    D_8680763C,
    D_86807650,
    D_86807664,
    D_86807678,
    D_86807678,
    D_8680768C,
    D_868076A4,
    D_868076B8,
    D_868076D0,
    D_868076E8,
    D_86807700,
    D_86807718,
    D_86807730,
    D_86807748,
    D_86807764,
    D_8680777C,
    D_86807794,
    D_868077AC,
    D_868077C4,
    D_868077E4,
    D_86807800,
    D_86807818,
    D_86807834,
    D_86807854,
    D_86807878,
    D_86807890,
    D_868078AC,
    D_868078C4,
    D_868078E8,
    D_86807904,
    D_86807928,
    D_86807950,
    D_86807970,
    D_86807994,
    D_868079B8,
    D_868079E0,
    D_86807A14,
    D_86807A30,
    D_86807A54,
    D_86807A70,
    NULL,
};
u32 D_86807B70[] = {
    0x17000000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x05000000,
    0x22090000,
    0x00000000,
    0x08000000,
    (u32)Fragment56_TextureFadeCallback,
    0x00000000,
    0x06000000,
    0x01000000,
};
u32 D_86807BA4[] = {
    0x17000000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x05000000,
    0x22090000,
    0x00000000,
    0x08000000,
    (u32)Fragment56_AnimatedTextureCallback,
    0x00000000,
    0x06000000,
    0x01000000,
};
s32 D_86807BD8 = 0;
s32 D_86807BDC[][6] = {
    { 93, 90, 90, 85, 85, 75 },
    { 93, 90, 85, 80, 80, 80 },
    { 90, 90, 85, 70, 65, 60 },
    { 55, 45, 35, 25, 25, 20 },
};
s32 D_86807C3C = 1800;
s32 D_86807C40 = 1800;
s32 D_86807C44 = 100;
s32 D_86807C48 = 100;
s32 D_86807C4C = -285;
f32 D_86807C50 = 0.17f;
f32 D_86807C54 = 3.2f;
s32 D_86807C58 = 16;
s32 D_86807C5C = 4;
f32 D_86807C60 = 12.2f;
s32 D_86807C64 = 2;
s32 D_86807C68 = 10;
s32 D_86807C6C = 80;
s32 D_86807C70 = 100;
f32 D_86807C74 = 100.0f;
s32 D_86807C78 = 25;
s32 D_86807C7C = 1;
s32 D_86807C80 = 1;
f32 D_86807C84 = 0.2f;
s32 D_86807C88 = 1;
s32 D_86807C8C = 1;
s32 D_86807C90 = 0;
f32 D_86807C94 = 6.0f;
f32 D_86807C98 = 6.0f;
f32 D_86807C9C = 6.0f;
s32 D_86807CA0 = 1;
s32 D_86807CA4 = 50;
s32 D_86807CA8 = 50;
u8 D_86807CAC[] = { 0x64 };
f32 D_86807CB0 = 1900.0f;
s32 D_86807CB4 = 50;
s32 D_86807CB8 = -420;
s32 D_86807CBC = -435;
f32 D_86807CC0 = 5.0f;
s32 D_86807CC4 = 25;
f32 D_86807CC8 = 1.2f;
s32 D_86807CCC[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11 };

void Fragment56_AnimatedTextureCallback(s32 event, void *node) {
    s32 asset;
    static s32 frame_counter = 0;
    if (event == 0) {
        D_86808644 = ResourceManager_GetTexture(227, 0);
    }
    if (event == 5) {
        if (D_8682F2B4 == 0) {
            frame_counter++;
        }
        if (frame_counter >= 21) frame_counter = 0;
        asset = ResourceManager_GetTexture(227, frame_counter / 4);
        D_86808644 = asset;
        gDPPipeSync(D_800D0510++);
        gDPSetCombine(D_800D0510++, 0xFFFFFF, 0xFFFCF238);
        gSPSegment(D_800D0510++, 15, Texture_GetData((u8 *)D_86808644));
        gSPDisplayList(D_800D0510++, D_86808640);
        GeoRender_ApplyMaterialState();
    }
}

s32 func_868003E4(s32 arg0, void *arg1) {
    // The second (f32) parameter is passed the integer constant 0, which IDO
    // loads with li; writing 0.0f moves it from $f0 instead (diff score 474).
    GeoCamera_SetEyeAtUp(arg1, 0, 0.0f, D_86807CB0, 0.0f, 0.0f, 0.0f, 0);
    return 0;
}

extern void Vec3f_CalculateDistanceAngles(S1_Vec3f *, S1_Vec3f *, s32 *, s16 *, s16 *);
s32 func_86800434(s32 arg0, SceneDirectionalLight *arg1) {
    s16 pad;
    s32 sp28;
    s16 sp26;
    s16 sp24;
    if (arg0 == 2) {
        Vec3f_CalculateDistanceAngles(&D_80094908->unk_60.at, &D_80094908->unk_60.eye, &sp28, &sp26, &sp24);
        arg1->pitch = (s16)(sp26 + DEG_TO_BINANG(45));
        arg1->yaw = (s16)(sp24 - DEG_TO_BINANG(45));
    }
    return 0;
}

s32 func_8680049C(s32 arg0, SceneDirectionalLight *arg1) {
    s16 pad;
    s32 sp28;
    s16 sp26;
    s16 sp24;
    if (arg0 == 2) {
        Vec3f_CalculateDistanceAngles(&D_80094908->unk_60.at, &D_80094908->unk_60.eye, &sp28, &sp26, &sp24);
        arg1->pitch = (s16)(-DEG_TO_BINANG(45) - sp26);
        arg1->yaw = (s16)(sp24 + DEG_TO_BINANG(135));
    }
    return 0;
}

void func_86800508(void) {
    s32 index;
    f32 t;
    s32 height;
    s32 (*endpoint)[];
    f32 threshold;
    
    
    t = 0.0f;
    threshold = D_8682F304;
    do {
        
        do {
            do {
                
                index = 0;
                height = 500; do {
                    t = 0.0f;
                    for (;;) {
                        if (((f32)height - D_86807C60 * t * t) <= threshold) {
                            D_86808698[index++] = t / D_86807C84;
                            break;
                        }
                        t += D_86807C84;
                    }
                    height += 10;
                } while (&D_86808698[index] != *(endpoint = &D_868086C0));
            } while (0);
        } while (0);
    } while (0);
}


extern u8 D_86809208[], D_8682CD18[];
extern s32 D_86807C70, D_86807C78;
extern s32 D_8682F2D4, D_8682F2E4, D_8682F2EC;
extern f32 D_86807DF8, D_86807DFC;



void func_86800594(void) {
    s32 i;

    for (i = 0; i != 4; i++) {
        *(s32 *)((u8 *)&D_8682EE18[i] + 0x10C) = -1;
        *(s32 *)((u8 *)&D_8682EE18[i] + 0x110) = 0;
        *(s32 *)((u8 *)&D_8682EE18[i] + 0x114) = 0;
        *(f32 *)((u8 *)&D_8682EE18[i] + 0xF0) = 20.0f;
        *(s32 *)((u8 *)&D_8682EE18[i] + 0x118) = guRandom() % 30 + 5;
        *(s32 *)((u8 *)&D_8682EE18[i] + 0x11C) = guRandom() % 3 + 1;
        switch (*(u32 *)((u8 *)&D_8682EE18[i] + 0x8)) {
        case 0:
            break;
        case 1:
            *(f32 *)((u8 *)&D_8682EE18[i] + 0x100) = Math_NextLcg() / 4294967296.0f * 0.1f;
            *(f32 *)((u8 *)&D_8682EE18[i] + 0xF4) = (f32)((f64)(Math_NextLcg() / 4294967296.0f * 0.2f) + 0.2);
            if (i == *(s32 *)((u8 *)&D_8682F2A8 + 0x38)) {
                *(f32 *)((u8 *)&D_8682EE18[i] + 0x100) = 0.0f;
                *(f32 *)((u8 *)&D_8682EE18[i] + 0xF4) = 0.01f;
            }
            *(f32 *)((u8 *)&D_8682EE18[i] + 0xF8) = (f32)((f64)(Math_NextLcg() / 4294967296.0f * 0.3f) + 0.3);
            *(f32 *)((u8 *)&D_8682EE18[i] + 0xFC) = 0.0f;
            break;
        case 2:
            *(f32 *)((u8 *)&D_8682EE18[i] + 0x100) = Math_NextLcg() / 4294967296.0f * 0.20f; // FAKE: "0.2f" here scores 0; all five plain scores 2120
            if (i == *(s32 *)((u8 *)&D_8682F2A8 + 0x38)) {
                *(f32 *)((u8 *)&D_8682EE18[i] + 0x100) = 0.10f; // FAKE: "0.1f" here scores 0; all five plain scores 2120
            }
            *(f32 *)((u8 *)&D_8682EE18[i] + 0xF4) = (f32)((f64)(Math_NextLcg() / 4294967296.0f * 0.50f) + 0.5); // FAKE: "0.5f" here scores 0; all five plain scores 2120
            *(f32 *)((u8 *)&D_8682EE18[i] + 0xF8) = (f32)((f64)(Math_NextLcg() / 4294967296.0f * 0.5f) + 0.5);
            *(f32 *)((u8 *)&D_8682EE18[i] + 0xFC) = 0.0f;
            break;
        case 3:
            *(f32 *)((u8 *)&D_8682EE18[i] + 0x100) = (f32)((f64)(Math_NextLcg() / 4294967296.0f) * 0.4);
            if (i == *(s32 *)((u8 *)&D_8682F2A8 + 0x38)) {
                *(f32 *)((u8 *)&D_8682EE18[i] + 0x100) = 0.200f; // FAKE: "0.2f" here scores 0; all five plain scores 2120
            }
            *(f32 *)((u8 *)&D_8682EE18[i] + 0xF4) = (f32)((f64)(Math_NextLcg() / 4294967296.0f) + 1.0);
            *(f32 *)((u8 *)&D_8682EE18[i] + 0xF8) = (f32)((f64)(Math_NextLcg() / 4294967296.0f) + 1.0);
            *(f32 *)((u8 *)&D_8682EE18[i] + 0xFC) = 0.0f;
            break;
        case 4:
            *(f32 *)((u8 *)&D_8682EE18[i] + 0x100) = (f32)((f64)(Math_NextLcg() / 4294967296.0f) * 0.5);
            if (i == *(s32 *)((u8 *)&D_8682F2A8 + 0x38)) {
                *(f32 *)((u8 *)&D_8682EE18[i] + 0x100) = 0.30f; // FAKE: "0.3f" here scores 1955; all five plain scores 2120
            }
            *(f32 *)((u8 *)&D_8682EE18[i] + 0xF4) = (f32)((f64)(Math_NextLcg() / 4294967296.0f * 1.5f) + 1.5);
            *(f32 *)((u8 *)&D_8682EE18[i] + 0xF8) = (f32)((f64)(Math_NextLcg() / 4294967296.0f * 1.5f) + 1.5);
            *(f32 *)((u8 *)&D_8682EE18[i] + 0xFC) = 0.0f;
            break;
        }
    }
}

// Fills D_86808648 with 0-19 and shuffles it with D_86807CB4 random swaps of two distinct
// entries. func_868063CC advances D_86807CB4 every frame, cycling it through 50-150.
void func_86800A7C(void) {
    s32 i;
    s32 first;
    s32 second;
    s32 temp;

    for (i = 0; i < 20; i++) {
        D_86808648[i] = i;
    }

    for (i = 0; i < D_86807CB4; i++) {
        first = guRandom() % 20;
        do {
            second = guRandom() % 20;
        } while (first == second);

        temp = D_86808648[first];
        D_86808648[first] = D_86808648[second];
        D_86808648[second] = temp;
    }
}

extern s32 D_8682F2E4;
void Fragment56_UpdateScaledParameters(void) {
    switch (D_8682F2E4) {
    case 1:
        D_86807C60 = 17.0f * D_86807CC8;
        if (D_86807C98 == D_86807C94) {
            D_86807C9C = 4.5f;
        } else {
            D_86807C9C = D_86807C98;
        }
        break;
    case 2:
        D_86807C60 = 13.0f * D_86807CC8;
        if (D_86807C98 == D_86807C94) {
            D_86807C9C = 5.1f;
        } else {
            D_86807C9C = D_86807C98;
        }
        break;
    case 3:
        D_86807C60 = 10.0f * D_86807CC8;
        if (D_86807C98 == D_86807C94) {
            D_86807C9C = 5.4f;
        } else {
            D_86807C9C = D_86807C98;
        }
        break;
    case 4:
        D_86807C60 = 8.0f * D_86807CC8;
        if (D_86807C98 == D_86807C94) {
            D_86807C9C = 8.0f;
        } else {
            D_86807C9C = D_86807C98;
        }
        break;
    }
    D_86807C9C *= D_86807CC8;
}

// Transform fields shared by the 360-byte models in both per-group pools.


extern Fragment56PointModelView D_86817308[4][20];
extern Fragment56PointModelView D_8681EBF8[4][40];
extern Fragment56PointRecord D_8682E618[4][20];
extern void func_87F03B8C(void *);
// Resets four group headers, their word arrays and their 20- and 40-entry pools.
void Fragment56_InitStateRecords(void) {
    u8 *group_state;
    s32 entry_index;
    s32 group_index;
    s32 word_index;

    func_86800A7C();
    for (group_index = 0, group_state = ((u8 *)D_8682EE18); group_index < 4; group_index++, group_state += 292) {
        *(s32 *)(group_state + 0) = 1;
        *(s32 *)(group_state + 4) = 0;
        *(s32 *)(group_state + 16) = 1;
        *(s32 *)(group_state + 20) = 0;
        *(s32 *)(group_state + 24) = 0;
        *(s32 *)(group_state + 28) = 0;
        *(s32 *)(group_state + 32) = 0;
        *(s32 *)(group_state + 36) = -1;
        *(s32 *)(group_state + 48) = 0;
        *(s32 *)(group_state + 40) = 1;
        *(s32 *)(group_state + 56) = 0;
        *(s32 *)(group_state + 52) = 0;
        *(s32 *)(group_state + 64) = 0;
        *(s32 *)(group_state + 68) = -1;
        *(s32 *)(group_state + 72) = 0;
        *(s32 *)(group_state + 76) = 0;

        word_index = 0;
        while (word_index < 40) {
            ((s32 *)(((u8 *)D_8682EE18) + group_index * 292 + 80))[word_index] = 0;
            word_index++;
        }

        for (entry_index = 0; entry_index < 20; entry_index++) {
            *(s16 *)(((u8 *)D_8682E618) + group_index * 480 + entry_index * 24 + 8) = 0;
            *(f32 *)(((u8 *)D_8682E618) + group_index * 480 + entry_index * 24 + 4) = 0.0f;
            *(f32 *)(((u8 *)D_8682E618) + group_index * 480 + entry_index * 24 + 12) = (f32)(Math_NextLcg() % 3U + 1U);
            *(f32 *)(((u8 *)D_8682E618) + group_index * 480 + entry_index * 24 + 16) = 0.0f;
            *(f32 *)(((u8 *)D_8682E618) + group_index * 480 + entry_index * 24 + 20) = 0.0f;
            *(s32 *)(((u8 *)D_8682E618) + group_index * 480 + entry_index * 24 + 0) = 0;
        }

        for (entry_index = 0; entry_index < 40; entry_index++) {
            *(s16 *)(D_8682CD18 + group_index * 1600 + entry_index * 40 + 0) = 0;
            *(s32 *)(D_8682CD18 + group_index * 1600 + entry_index * 40 + 4) = -1;
            *(s32 *)(D_8682CD18 + group_index * 1600 + entry_index * 40 + 8) = 0;
            *(s32 *)(D_8682CD18 + group_index * 1600 + entry_index * 40 + 12) = 500;
            *(s32 *)(D_8682CD18 + group_index * 1600 + entry_index * 40 + 20) = 0;
            *(f32 *)(D_8682CD18 + group_index * 1600 + entry_index * 40 + 32) = 0.0f;
            *(s32 *)(D_8682CD18 + group_index * 1600 + entry_index * 40 + 16) = 0;
            *(f32 *)(D_8682CD18 + group_index * 1600 + entry_index * 40 + 36) = 0.0f;
            *(s32 *)(D_8682CD18 + group_index * 1600 + entry_index * 40 + 28) = 0;
        }
    }

    D_86807C3C = D_86807CC4 + D_86807C40 - 1;
    D_86807C48 = D_86807C44;
    *(s32 *)((u8 *)&D_8682F2A8 + 36) = 0;
    *(s32 *)((u8 *)&D_8682F2A8 + 16) = 0;
    *(s32 *)((u8 *)&D_8682F2A8 + 12) = 0;
    *(s32 *)((u8 *)&D_8682F2A8 + 20) = 1;
    *(s32 *)((u8 *)&D_8682F2A8 + 24) = 0;
    *(s32 *)((u8 *)&D_8682F2A8 + 40) = 0;
    *(s32 *)((u8 *)&D_8682F2A8 + 28) = 0;
    *(s32 *)((u8 *)&D_8682F2A8 + 44) = 0;
    *(s32 *)((u8 *)&D_8682F2A8 + 48) = 1;
    *(s32 *)((u8 *)&D_8682F2A8 + 52) = 0;
    *(s32 *)((u8 *)&D_8682F2A8 + 68) = 0;
    *(s32 *)((u8 *)&D_8682F2A8 + 72) = 0;
    *(s32 *)((u8 *)&D_8682F2A8 + 80) = 1;
    *(s32 *)((u8 *)&D_8682F2A8 + 64) = 0;
    *(s32 *)((u8 *)&D_8682F2A8 + 32) = D_86807C40;
    if (*(s32 *)((u8 *)&D_8682F2A8 + 76) != 0) {
        *(s32 *)((u8 *)&D_8682F2A8 + 60) = 3;
    }
    Fragment56_UpdateScaledParameters();
    D_868084E8 = D_86807A74[*(s32 *)((u8 *)&D_8682F2A8 + 36)];
    func_87F03B8C(D_868085E8);
    func_86800508();
    func_86800594();
}

extern u32 Math_NextLcg(void);
extern u8 D_868085C0[];
extern u8 *func_87F03884(u8 *, s32, void *, f32, f32, f32, s16, f32, s32);
void func_8680105C(s32 arg0) {
    s32 pad[8]; // FAKE: unused stack space; original live locals remain unrecovered.
    u32 rand1;
    u32 rand0;
    u8 *ptr;
    u32 scale_multiplier = 4;
    f32 zero;
    rand0 = Math_NextLcg();
    rand1 = Math_NextLcg();
    Math_NextLcg();
    ptr =&D_868086C8[arg0];
    zero = 0.0f;
    func_87F03884(D_868085C0, 0, ptr, 20.0f, *(f32 *)(ptr + 0xB0) - *(f32 *)(ptr + 0x28) + 30.0f, zero, (rand0 % 31) * 0x200, ((f32)rand1 / 4294967296.0f) * 1.8f * (f32)scale_multiplier, 1);
}

extern f32 __cosf(f32);
extern f32 __sinf(f32);
extern void Model_InitDisplayObject(u8 *, s16, s16, void *);
extern void ModelRenderer_ClearDisplayObject(void *);

// Advances parabolic model paths and recycles models below the group height threshold.
void Fragment56_UpdateBallisticModels(s32 group_index) {
    f32 elapsed;
    f32 apex_time;
    f32 angle;
    f32 height;
    f32 scale;
    s16 spin;
    s32 base_height;
    s32 slot;
    s32 entry_index;
    s32 sound_played;
    Fragment56PointGroupView *group_state;

    sound_played = 0;
    for (entry_index = 0; entry_index < 20; entry_index++) {
        if (D_8682E618[group_index][entry_index].state == 1) {
            D_8682E618[group_index][entry_index].elapsed = (f32)((f64)D_8682E618[group_index][entry_index].elapsed + 0.5 * (f64)D_86807DF4);
            spin = D_8682E618[group_index][entry_index].spin;
            D_86817308[group_index][entry_index].rotation[0] = D_86817308[group_index][entry_index].rotation[0] + spin;
            D_86817308[group_index][entry_index].rotation[2] = D_86817308[group_index][entry_index].rotation[2] + spin;
            elapsed = D_8682E618[group_index][entry_index].elapsed;
            apex_time = D_8682E618[group_index][entry_index].apex_time;
            angle = D_8682E618[group_index][entry_index].angle;
            group_state = &D_8682EE18[group_index];
            D_86817308[group_index][entry_index].position[0] += (f64)(__cosf(angle) * elapsed) / 3.0;
            D_86817308[group_index][entry_index].position[2] += (f64)(__sinf(angle) * elapsed) * 0.5f;
            base_height = D_86807C4C;
            D_86817308[group_index][entry_index].position[1] =
                (f32)((f64)base_height
                    + (4.9 * (f64)apex_time * (f64)apex_time)
                    - (4.9 * (f64)(elapsed - apex_time) * (f64)(elapsed - apex_time)));
            if (D_8682EE18[group_index].mode == 14) {
                height =
                    (f32)((f64)(base_height + 60)
                        + (4.9 * (f64)apex_time * (f64)apex_time)
                        - (4.9 * (f64)(elapsed - apex_time) * (f64)(elapsed - apex_time)));
                D_86817308[group_index][entry_index].position[1] = height;
                if (height < (f32)(base_height - D_86807DF0)) {
                    ModelRenderer_ClearDisplayObject(&D_86817308[group_index][entry_index]);
                    if (sound_played == 0) {
                        Audio_PlayObjectSound(32517, (u8)group_index);
                        sound_played = 1;
                    }
                    slot = group_state->pool_cursor;
                    group_state->active[slot] = 1;
                    Model_InitDisplayObject((u8 *)&D_8681EBF8[group_index][slot], 0, -1, D_8682CD14);
                    D_8681EBF8[group_index][slot].position[2] = D_86817308[group_index][entry_index].position[2];
                    D_8681EBF8[group_index][slot].unk_014 = 0;
                    D_8681EBF8[group_index][slot].position[0] = D_86817308[group_index][entry_index].position[0];
                    D_8681EBF8[group_index][slot].position[1] = (f32)D_86807CB8;
                    scale = D_86807CC0;
                    D_8681EBF8[group_index][slot].scale[2] = scale;
                    D_8681EBF8[group_index][slot].scale[1] = scale;
                    D_8681EBF8[group_index][slot].scale[0] = scale;
                    group_state->pool_cursor++;
                    if (group_state->pool_cursor >= 40) {
                        group_state->pool_cursor = 0;
                    }
                    D_8682E618[group_index][entry_index].state = 0;
                }
            }
        }
    }
}

void func_868014C0(s32 arg0) {
    s32 i;
    f32 height;
    f32 y;
    s32 nearest;
    s32 typeA;
    s32 typeB;
    s32 choice;
    s32 type;
    s32 old_choice;
    u32 random;

    old_choice = 0;
    typeB = typeA = nearest = -1;
    if (D_8682EE18[arg0].target != -1) {
        if (((Fragment56PointModelView (*)[40])D_86809208)[arg0][D_8682EE18[arg0].target].position[1] <
            D_8682F304 - D_8682EE18[arg0].threshold * D_86807C78) {
            switch (D_8682EE18[arg0].difficulty) {
            case 1:
                D_8682EE18[arg0].timer = 200 - ((Math_NextLcg() % 21) * D_8682F2D4) / 4;
                D_8682EE18[arg0].unk_10C = -1;
                D_8682EE18[arg0].speed = D_8682EE18[arg0].base_speed * (Math_NextLcg() / 4294967296.0f * 0.1f) * D_86807DFC;
                break;
            case 2:
                D_8682EE18[arg0].timer = 150 - ((Math_NextLcg() % 21) * D_8682F2D4) / 4;
                D_8682EE18[arg0].unk_10C = -1;
                D_8682EE18[arg0].speed = D_8682EE18[arg0].base_speed * (Math_NextLcg() / 4294967296.0f * 0.1f) * D_86807DFC;
                break;
            case 3:
                D_8682EE18[arg0].timer = 120 - ((Math_NextLcg() % 21) * D_8682F2D4) / 4;
                D_8682EE18[arg0].unk_10C = -1;
                D_8682EE18[arg0].speed = (D_8682EE18[arg0].base_speed + Math_NextLcg() / 4294967296.0f * 0.3f) * D_86807DFC;
                break;
            case 4:
                D_8682EE18[arg0].timer = 80 - ((Math_NextLcg() % 21) * D_8682F2D4) / 2;
                D_8682EE18[arg0].unk_10C = -1;
                D_8682EE18[arg0].speed = (D_8682EE18[arg0].base_speed + Math_NextLcg() / 4294967296.0f * 0.5f) * D_86807DFC;
                break;
            }
            D_8682EE18[arg0].target = -1;
        } else {
            return;
        }
    } else {
        height = D_8682EE18[arg0].timer + D_8682F304;
        for (i = 0; i != 40; i++) {
            y = ((Fragment56PointModelView (*)[40])D_86809208)[arg0][i].position[1];
            if (y <= height && D_8682F304 - D_86807C78 * 5 < y) {
                if (((Fragment56CatchRecord (*)[40])D_8682CD18)[arg0][i].unk_04 != -1) {
                    height = y;
                    if (((Fragment56CatchRecord (*)[40])D_8682CD18)[arg0][i].unk_04 == 0) {
                        typeA = i;
                    } else {
                        typeB = i;
                    }
                    nearest = i;
                }
            }
        }
    }
    if (nearest == -1) {
        return;
    }
    D_8682EE18[arg0].target = nearest;
    if (D_8682EE18[arg0].randomize == 1) {
        D_8682EE18[arg0].selection += Math_NextLcg() % 4;
        if (D_8682EE18[arg0].selection >= 4) {
            D_8682EE18[arg0].selection -= 3;
        }
        D_8682EE18[arg0].randomize = 0;
        return;
    }
    choice = ((Fragment56CatchRecord (*)[40])D_8682CD18)[arg0][nearest].unk_08;
    if (nearest == typeA) {
        if (typeB != -1 &&
            ((Fragment56PointModelView (*)[40])D_86809208)[arg0][typeB].position[1] <
                D_8682EE18[arg0].margin * D_86807DF8 + ((Fragment56PointModelView (*)[40])D_86809208)[arg0][typeA].position[1] &&
            ((Fragment56CatchRecord (*)[40])D_8682CD18)[arg0][typeA].unk_08 == ((Fragment56CatchRecord (*)[40])D_8682CD18)[arg0][typeB].unk_08) {
            return;
        }
        D_8682EE18[arg0].selected = nearest;
    } else if (Math_NextLcg() % 101 < D_86807C70) {
        if (typeA != -1) {
            if (choice == ((Fragment56CatchRecord (*)[40])D_8682CD18)[arg0][typeB].unk_08) {
                old_choice = choice;
                if (--choice <= 0) {
                    choice = 2;
                }
            } else {
                choice = ((Fragment56CatchRecord (*)[40])D_8682CD18)[arg0][typeA].unk_08;
            }
        } else {
            old_choice = choice;
            if (--choice <= 0) {
                choice = 2;
            }
        }
        if (old_choice != 0) {
            for (i = 0; i != 40; i++) {
                if (height == ((Fragment56PointModelView (*)[40])D_86809208)[arg0][i].position[1]) {
                    if (((Fragment56CatchRecord (*)[40])D_8682CD18)[arg0][i].unk_04 == 1) {
                        if (i != nearest) {
                            choice = 6 - ((Fragment56CatchRecord (*)[40])D_8682CD18)[arg0][i].unk_08 -
                                     ((Fragment56CatchRecord (*)[40])D_8682CD18)[arg0][nearest].unk_08;
                        }
                    } else {
                        choice = ((Fragment56CatchRecord (*)[40])D_8682CD18)[arg0][i].unk_08;
                    }
                }
            }
        }
    }
    random = Math_NextLcg() % 101;
    if (D_86807BDC[D_8682F2E4 - 1][D_8682F2EC] + Math_NextLcg() % 11 < random) {
        if (old_choice == 0) {
            choice++;
            if (choice >= 4) {
                choice = 1;
            }
            if (typeB != 0 && choice == ((Fragment56CatchRecord (*)[40])D_8682CD18)[arg0][typeB].unk_08) {
                choice++;
            }
            if (choice >= 4) {
                choice = 1;
            }
        }
    }
    switch (choice) {
    case 1:
        D_8682EE18[arg0].selection = 2;
        break;
    case 3:
        D_8682EE18[arg0].selection = 1;
        break;
    case 2:
        D_8682EE18[arg0].selection = 3;
        break;
    }
}

// Retail jr ra/nop pair after func_868014C0 (inside its symbol extent):
// an unreferenced empty function keeps the fragment layout.
void func_868014C0_padding(void) {}

extern s32 ModelAnim_SetAnimation(void *, s32);
extern s32 ModelAnim_SetSpeed(u8 *, s32);
extern s32 ModelAnim_IsFinished(S1_unk_D_86002F58_004_000 *);


s32 func_86801E8C(s32 arg0, S1_unk_D_86002F58_004_000 *arg1) {
    s32 index = ((s32)arg1->unk_000.unk_14);
    s32 pad[2];
    u32 input;
    u16 buttons;
    s32 pad_buttons;
    u8 *state;
    u8 *model;
    s32 mode;
    if (arg0 != 0) {
    if (arg0 == 2) {
        if (D_8682F2A8 == 1 && *(s32 *)((u8 *)&D_8682F2A8 + 12) != 1) {
            input = *(u16 *)(((u8 *)D_800CE060) + index * 40 + 6);
            buttons = 0;
            if (input & 0xF00) { state = (u8 *)&D_8682EE18[index]; }
            else if (input & 0xF) { state = (u8 *)&D_8682EE18[index]; }
            else if (input & 0x30) {
                if (input == 0x10) {
                    state = (u8 *)&D_8682EE18[index];
                    buttons = 0x100;
                    *(s32 *)(state + 0x34) += 1;
                    *(s32 *)(state + 0x38) = 0;
                } else if (input == 0x20) {
                    state = (u8 *)&D_8682EE18[index];
                    buttons = 0x200;
                    *(s32 *)(state + 0x38) += 1;
                    *(s32 *)(state + 0x34) = 0;
                } else {
                    state = (u8 *)&D_8682EE18[index];
                    buttons = 8;
                }
            } else { state = (u8 *)&D_8682EE18[index]; }
            if (*(s32 *)(state + 0x30) > 0) (*(s32 *)(state + 0x30))++;
            if (*(s32 *)(state + 0x30) > D_86807CA4) *(s32 *)(state + 0x30) = 0;
            if (*(s32 *)(state + 8)) func_868014C0(index);
            mode = *(s32 *)(state + 16);
            if (mode <= D_86807C7C * 9 + 3) {
                if (*(s32 *)(state + 8) == 0) {
                    *(s32 *)(state + 28) = 2;
                    if (buttons & 0x101) *(s32 *)(state + 28) = 1;
                    if (buttons & 0x202) *(s32 *)(state + 28) = 3;
                    if (buttons & 8) *(s32 *)(state + 28) = 2;
                }
                mode = *(s32 *)(state + 16);
                if (mode != 13) {
if (*(s32 *)(state + 28) == 2) {
if (D_86807C80 == 0 && mode != 10) {
*(s32 *)(state + 16) = 1;
ModelAnim_SetAnimation(&D_868086C8[index], 1);
} else { switch (mode) {
case 0:
 *(s32 *)(state + 16) = 1;
ModelAnim_SetAnimation(&D_868086C8[index], 1);  break;
case 2:
 *(s32 *)(state + 16) = 7;
ModelAnim_SetAnimation(&D_868086C8[index], 7);  break;
case 3:
 *(s32 *)(state + 16) = 5;
ModelAnim_SetAnimation(&D_868086C8[index], 5);  break;
case 11: case 12:
if (D_86807CA0 == 1) { *(s32 *)(state + 16) = 1;
ModelAnim_SetAnimation(&D_868086C8[index], 1); } break;
} } }
else if (*(s32 *)(state + 28) == 1) {
if (D_86807C80 == 0 && mode != 12) {
*(s32 *)(state + 16) = 3;
ModelAnim_SetAnimation(&D_868086C8[index], 3);
} else { switch (mode) {
case 0:
 *(s32 *)(state + 16) = 3;
ModelAnim_SetAnimation(&D_868086C8[index], 3);  break;
case 1:
 *(s32 *)(state + 16) = 4;
ModelAnim_SetAnimation(&D_868086C8[index], 4);  break;
case 2:
 *(s32 *)(state + 16) = 8;
ModelAnim_SetAnimation(&D_868086C8[index], 8);  break;
case 10: case 11:
if (D_86807CA0 == 1) { *(s32 *)(state + 16) = 3;
ModelAnim_SetAnimation(&D_868086C8[index], 3); } break;
} } }
else if (*(s32 *)(state + 28) == 3) {
if (D_86807C80 == 0 && mode != 11) {
*(s32 *)(state + 16) = 2;
ModelAnim_SetAnimation(&D_868086C8[index], 2);
} else { switch (mode) {
case 0:
 *(s32 *)(state + 16) = 2;
ModelAnim_SetAnimation(&D_868086C8[index], 2);  break;
case 1:
 *(s32 *)(state + 16) = 6;
ModelAnim_SetAnimation(&D_868086C8[index], 6);  break;
case 3:
 *(s32 *)(state + 16) = 9;
ModelAnim_SetAnimation(&D_868086C8[index], 9);  break;
case 10: case 12:
if (D_86807CA0 == 1) { *(s32 *)(state + 16) = 2;
ModelAnim_SetAnimation(&D_868086C8[index], 2); } break;
} } }
 } }
mode = *(s32 *)(state + 16);
model =&D_868086C8[index];
if (mode == 13) { func_8680105C(index); model[0xA3] = 0x80; } else model[0xA3] = 0;
Fragment56_UpdateBallisticModels(index);
if (ModelAnim_IsFinished((S1_unk_D_86002F58_004_000 *)model)) {
switch (*(s32 *)(state + 16)) {
case 5: case 7: case 10: *(s32 *)(state + 16) = 1;
ModelAnim_SetAnimation(model, 1); break;
case 4: case 8: case 12: *(s32 *)(state + 16) = 3;
ModelAnim_SetAnimation(model, 3); break;
case 6: case 9: case 11: *(s32 *)(state + 16) = 2;
ModelAnim_SetAnimation(model, 2); break;
case 13:
*(s32 *)(state + 28) = 2;
*(s32 *)(state + 16) = 1;
ModelAnim_SetAnimation(model, 1); break;
}
}
mode = *(s32 *)(state + 16);
if (mode >= 4 && mode < 10) ModelAnim_SetSpeed(model, D_86807C5C << 16);
else if (mode >= 10 && mode < 13) ModelAnim_SetSpeed(model, 0x20000);
else ModelAnim_SetSpeed(model, 0x10000);
} } } }
// The tint func_87F0AD50 returns; a by-value argument of ModelLibrary_BuildFirstTintedModel.


extern void func_87F0C650(void *);
extern void func_87F0C694(void *, s32);
extern void *GeoNode_CreateContainer(void *, void *);
extern s32 process_geo_layout(void *, void *);
extern ColorAdjustment func_87F0AD50(s32, s32, s32);
extern s32 ModelLibrary_BuildFirstTintedModel(void *, s32, ColorAdjustment);
extern void ModelRenderer_InitDisplayRoots(void);
extern void func_87F0D48C(u8 *, void *, void *);
extern void func_87F02CB0(void *, s32);
extern void func_87F03700(void *, s32);
extern void func_87F034F0(void *, u8 *, s32);
extern void func_87F01870(void *);
extern void func_87F09EBC(u8 *, void *);
extern void PokeIcon_InitResourceArchives(void);
extern void func_87F024CC(void);
extern void ModelRenderer_AttachDisplayObjectTo(void *, void *);
extern void func_87F06430(f32 *, s32);
extern void ModelRenderer_AttachDisplayObject(void *);
extern void ModelAnim_SetFrame(u8 *, s16);
extern void GeoNode_SetCallback(void *, void *, s32);

extern s32 D_8682CCF8;
extern s32 D_868086C4;
extern void *D_8682CD10;
extern void *D_8682CCFC;
extern s32 D_8682CD00[];
extern s32 D_86807E28[];
extern s32 D_86807E18[];
extern s32 D_86807C6C;
extern f32 D_86807C54;
extern f32 D_86807C50;
extern f32 D_8682F2FC;
extern f32 D_8682F300;
extern u8 D_86807CAC[];
extern Fragment56MovingModel D_8681E388[4];
extern u8 D_86808C8C[];
extern void *D_8682F308;

#define SAVE ((u8 *)D_86808590)
#define GROUP(i) ((u8 *)&D_8682EE18[i])
#define STATE ((u8 *)&D_8682F2A8)

// Scene setup: loads the shared widget and model assets, gives each of the four groups its
// pool and tint, picks the random starting group, then builds the per-group model pools
// (40 + 40 + 20 models), the two group models and the moving model of each group, and
// finally the two spare models at D_8681E928.
void func_86802740(void) {
    s32 i;
    s32 j;
    s32 k;
    s32 best;
    s32 r;
    u8 *pool;
    s32 count;
    s32 pad0; // FAKE: retail frame slot
    s32 pad1; // FAKE: retail frame slot

    best = -1;
    if (SAVE[US_JP(0x2180, 0x2018)] == 4) {
        func_87F0C650(D_86808630);
        func_87F0C694(D_86808630, 0x14);
    }
    GeoNode_CreateContainer(NULL, D_868084D0);
    D_8682CCF8 = 0x90;
    ModelLibrary_Load(D_8682CCF8);
    ModelLibrary_Load(0x91);
    ModelLibrary_Load(0xB9);
    pool = MainPool_AllocState(main_pool_get_available(), 0);
    D_868086C4 = process_geo_layout(pool, D_86807D08);
    D_8682CD10 = (void *)ModelLibrary_BuildFirstModel((s32)pool, 0x91);
    D_8682CD14 = (void *)process_geo_layout(pool, D_86807B70);
    D_8682CCFC = (void *)process_geo_layout(pool, D_86807BA4);
    MainPool_FinalizeAllocation(pool);
    for (i = 0; i < 4; i++) {
        *(s32 *)(GROUP(i) + 0x2C) = 0x90;
        ModelLibrary_Load(0x90);
        pool = MainPool_AllocState(main_pool_get_available(), 0);
        D_8682CD00[i] = ModelLibrary_BuildFirstTintedModel(pool, *(s32 *)(GROUP(i) + 0x2C), func_87F0AD50((s32)SAVE, 0xA, i));
        MainPool_FinalizeAllocation(pool);
    }
    *(s32 *)(STATE + 0x38) = -1;
    *(s32 *)(STATE + 0x3C) = 3;
    *(s32 *)(STATE + 0x4C) = 3;
    for (i = 0; i < 4; i++) {
        if (SAVE[US_JP(0x2182, 0x201A)] & (1 << i)) {
            *(s32 *)(GROUP(i) + 8) = 0;
            *(s32 *)(GROUP(i) + 0x3C) = i + 5;
        } else {
            r = guRandom() % 100;
            *(s32 *)(STATE + 0x3C) = 4 - (s8)SAVE[US_JP(0x2181, 0x2019)];
            if (best < r) {
                *(s32 *)(STATE + 0x38) = i;
                best = r;
            }
            *(s32 *)(STATE + 0x4C) = 0;
            *(s32 *)(GROUP(i) + 8) = 4 - (s8)SAVE[US_JP(0x2181, 0x2019)];
            *(s32 *)(GROUP(i) + 0x3C) = i + 1;
        }
        if (SAVE[US_JP(0x2180, 0x2018)] == 4) {
            *(s32 *)(GROUP(i) + 8) = 4 - (s8)SAVE[US_JP(0x2181, 0x2019)];
        }
    }
    D_86807C70 = D_86807E28[*(s32 *)(STATE + 0x3C)];
    D_86807C6C = D_86807E18[*(s32 *)(STATE + 0x3C)];
    ModelRenderer_InitDisplayRoots();
    func_87F0D48C(D_86808598, SAVE, NULL);
    func_87F02CB0(D_86808610, 0x63);
    func_87F03700(D_868085C0, 0x63);
    func_87F034F0(D_87F15B70, D_868085E8, 0x28);
    func_87F01870(SAVE);
    func_87F09EBC(D_868084F0, SAVE);
    PokeIcon_InitResourceArchives();
    func_87F024CC();
    Fragment56_InitStateRecords();
    D_8682F2FC = D_86807C54 / D_86807C50;
    D_8682F304 = D_8682F2FC * 7.0 + D_86807C4C;
    GeoNode_CreateContainer(NULL, D_868084D0);
    func_81900020(D_8682F308);
    // A variable bound: retail compares against a stack copy of 4 (slt, not slti).
    count = 4;
    for (i = 0; i < count; i++) {
        for (k = 0; k < 40; k++) {
            ModelRenderer_AttachDisplayObjectTo(&D_8681EBF8[i][k], D_868084D0);
        }
        for (j = 0; j < 40; j++) {
            ModelRenderer_AttachDisplayObjectTo(D_86809208 + i * 0x3840 + j * 0x168, D_868084D0);
        }
        for (j = 0; j < 20; j++) {
            ModelRenderer_AttachDisplayObjectTo(&D_86817308[i][j], D_868084D0);
            D_86817308[i][j].scale[0] = D_86817308[i][j].scale[1] = D_86817308[i][j].scale[2] = D_86807C50;
            ((u8 *)&D_86817308[i][j])[0x1D] = D_86807CAC[0];
        }
        j = 0; // FAKE: keeps the loop above on slti
        D_8682F300 = D_8682F2FC * 0.045 / 0.17;
        ModelRenderer_AttachDisplayObjectTo(&D_86808C68[i], D_87F15B70);
        ModelRenderer_AttachDisplayObjectTo((u8 *)&D_8681E388[i], D_87F15B70);
        func_87F06430((f32 *)(D_86808C8C + i * 0x168), i);
        D_86808C68[i].unk_030.x = D_86808C68[i].unk_030.y =
            D_86808C68[i].unk_030.z = 0.045f;
        D_86808C68[i].unk_024.y = 56.0f;
        Model_InitDisplayObject(&D_86808C68[i], 0, -1, (void *)D_8682CD00[i]);
        ModelAnim_SetAnimation(&D_86808C68[i], 0);
        ModelAnim_SetFrame(&D_86808C68[i], guRandom() % 24);
        func_87F06430((f32 *)&D_8681E3AC[i], i);
        D_8681E388[i].position[1] += 7.0f * D_8682F300 * D_86807CC8;
        D_8681E388[i].position[2] += 4.4 * D_8682F300 * D_86807CC8;
        ModelRenderer_AttachDisplayObject(&D_868086C8[i]);
        D_868086C8[i].unk_024.z = 0.0f;
        D_868086C8[i].unk_024.y = D_86807C4C;
        D_868086C8[i].unk_024.x = (i * 16 - 24) * D_8682F2FC;
        D_868086C8[i].unk_030.x = D_868086C8[i].unk_030.y =
            D_868086C8[i].unk_030.z = D_86807C50;
        GeoNode_SetCallback(&D_868086C8[i], (void *)func_86801E8C, i);
    }
    for (k = 0; k < 2; k++) {
        ModelRenderer_AttachDisplayObjectTo(&D_8681E928[k], D_868084D0);
        D_8681E928[k].unk_030.x = D_8681E928[k].unk_030.y =
            D_8681E928[k].unk_030.z = D_86807C50;
        D_8681E928[k].unk_024.y = D_8682F304;
        D_8681E928[k].unk_024.x = D_868086C8[0].unk_024.x;
        D_8681E928[k].unk_024.z = D_8682F2FC * 4.39;
    }
}

#undef SAVE
#undef GROUP
#undef STATE

extern u8 D_81900DE0[];
s32 D_86807D00 = 0;
s32 D_86807D04 = 0;
u32 D_86807D08[] = {
    0x0C00FFFF,
    0x05000000,
    0x0B00001E,
    0x00000000,
    0x014000F0,
    0x0000000F,
    0x00000000,
    0x000003E8,
    0x08000000,
    (u32)func_868003E4,
    0x00000000,
    0x05000000,
    0x0D000000,
    0x05000000,
    0x14000000,
    0x002D0019,
    0xFFFFFF28,
    0x08000000,
    (u32)func_86800434,
    0x00000000,
    0x14000000,
    0x002D0019,
    0x80808028,
    0x08000000,
    (u32)func_8680049C,
    0x00000000,
    0x16646464,
    0x0F000003,
    0x05000000,
    0x1F00FFFF,
    0x00000000,
    0x00000000,
    0xFFFF0000,
    0x00640064,
    0x00640000,
    0x06000000,
    0x05000000,
    0x0A000000,
    (u32)D_80126420,
    0x06000000,
    0x0F000000,
    0x05000000,
    0x0A000000,
    (u32)D_868084D0,
    0x0A000000,
    (u32)D_81900DE0,
    0x06000000,
    0x0F000000,
    0x05000000,
    0x03000000,
    (u32)D_87F0F620,
    0x06000000,
    0x06000000,
    0x06000000,
    0x03000000,
    (u32)D_87F0F530,
    0x06000000,
    0x01000000,
};
s32 D_86807DF0 = 170;
f32 D_86807DF4 = 1.0f;
f32 D_86807DF8 = 200.0f;
f32 D_86807DFC = 250.0f;
s32 D_86807E00[] = { 25, 20, 20, 15, 15, 15 };
s32 D_86807E18[] = { 0, 0, 20, 60 };
s32 D_86807E28[] = { 92, 96, 80, 50, 0 };

/* mkdraft:func_86802EE8 begin */
extern void func_87F09040(void);


void func_86802EE8(void) {
    static s32 page = 0;
    func_87F09040();
    Font_ResetDrawState();
    Font_SetActive(1, 0);
    Font_EnableTwoCycleTexturing();
    Font_SetEnvColor(0xFF, 0xFF, 0xFF, 0xFF);
    Font_SetPrimColor(0xFF, 0xFF, 0xFF, 0xFF);
    page++;
    if (page >= 21) {
        page = 0;
    }
    Font_PrintfAligned(120, 50, 0, "R:もどる");
    Font_PrintfAligned(120, 70, 0, "カメラZ:");
    if ((page >= 10) || (D_8682F2BC != 1)) {
        Font_PrintfAligned(230, 70, 0, "%0.1f", (f64) D_86807CB0);
    }
    Font_PrintfAligned(120, 80, 0, "らっかかそくど");
    if ((page >= 10) || (D_8682F2BC != 2)) {
        Font_PrintfAligned(230, 80, 0, "%0.2f", (f64) D_86807C60);
    }
    Font_PrintfAligned(120, 90, 0, "びりりけしりつ:");
    if ((page >= 10) || (D_8682F2BC != 3)) {
        Font_PrintfAligned(230, 90, 0, "%d", D_86807C6C);
    }
    Font_PrintfAligned(120, 100, 0, "きほんかんかく:");
    if ((page >= 10) || (D_8682F2BC != 4)) {
        Font_PrintfAligned(230, 100, 0, "%0.1f", (f64) D_86807C54);
    }
    Font_PrintfAligned(120, 110, 0, "ビリリかいひりつ:");
    if ((page >= 10) || (D_8682F2BC != 5)) {
        Font_PrintfAligned(230, 110, 0, "%d", D_86807C70);
    }
    Font_PrintfAligned(120, 120, 0, "しぶきいち:");
    if ((page >= 10) || (D_8682F2BC != 6)) {
        Font_PrintfAligned(230, 120, 0, "%d", D_86807CB8);
    }
    Font_PrintfAligned(120, 130, 0, "しぶきいち（ミス）:");
    if ((page >= 10) || (D_8682F2BC != 7)) {
        Font_PrintfAligned(230, 130, 0, "%d", D_86807CBC);
    }
    Font_PrintfAligned(120, 140, 0, "キャッチはんい:");
    if ((page >= 10) || (D_8682F2BC != 8)) {
        Font_PrintfAligned(230, 140, 0, "%d", D_86807C78);
    }
    Font_PrintfAligned(120, 150, 0, "ほかんアニメーション:");
    if ((page >= 10) || (D_8682F2BC != 9)) {
        if (D_86807C80 == 0) {
            Font_PrintfAligned(230, 150, 0, "なし");
        } else {
            Font_PrintfAligned(230, 150, 0, "あり");
        }
    }
    Font_PrintfAligned(120, 160, 0, "らっかパターン:");
    if ((page >= 10) || (D_8682F2BC != 10)) {
        if (D_86807C88 == 0) {
            Font_PrintfAligned(230, 160, 0, "ぜんもうら");
        } else {
            Font_PrintfAligned(230, 160, 0, "ランダム");
        }
    }
    Font_PrintfAligned(120, 170, 0, "らっかかんかく:");
    if ((page >= 10) || (D_8682F2BC != 11)) {
        Font_PrintfAligned(230, 170, 0, "%0.2f", (f64) D_86807C98);
    }
    Font_PrintfAligned(120, 180, 0, "いち:");
    if ((page >= 10) || (D_8682F2BC != 12)) {
        Font_PrintfAligned(230, 180, 0, "%d", D_86807C4C);
    }
    Font_PrintfAligned(120, 190, 0, "ぱたーんかんかく:");
    if ((page >= 10) || (D_8682F2BC != 13)) {
        Font_PrintfAligned(230, 190, 0, "%d", D_86807CA8);
    }
    Font_DisableTwoCycleTexturing();
    Font_EndDraw();
}
/* mkdraft:func_86802EE8 end */

void func_8680349C(s32 arg0) {
    s32 sp2C;
    s32 temp_lo;
    s32 temp_v0;
    if (arg0 == 0x64) {
        Texture_Draw(D_86807EE4, 0x1A, ResourceManager_GetTexture(0x194, D_868074C0[1]), 0, 0);
        temp_v0 = ResourceManager_GetTexture(0x194, D_868074C0[0]);
        Texture_Draw(D_86807EE8, 0x1A, temp_v0, 0, 0);
        Texture_Draw(D_86807EEC, 0x1A, temp_v0, 0, 0);
        return;
    }
    if (arg0 >= 0xA) {
        temp_lo = arg0 / 10;
        sp2C = temp_lo;
        Texture_Draw(D_86807EF4, 0x1A, ResourceManager_GetTexture(0x194, D_868074C0[temp_lo]), 0, 0);
        temp_v0 = arg0 - (sp2C * 0xA);
        Texture_Draw(D_86807EF8, 0x1A,
                      ResourceManager_GetTexture(0x194, D_868074C0[temp_v0]), 0, 0);
        return;
    }
    Texture_Draw(D_86807F04, 0x1A, ResourceManager_GetTexture(0x194, D_868074C0[arg0]), 0, 0);
}

/* mkdraft:func_86803618 begin */

#define TEX_SCALED_WIDTH(tex, scale) ((f32)(u32)((u16 *)(tex))[0] * (scale) + (((f32)(u32)((u16 *)(tex))[0] * (scale) > 0.0f) ? 0.5f : -0.5f))
#define TEX_SCALED_HEIGHT(tex, scale) ((f32)(u32)((u16 *)(tex))[1] * (scale) + (((f32)(u32)((u16 *)(tex))[1] * (scale) > 0.0f) ? 0.5f : -0.5f))


void func_86803618(s32 arg0) {
    s32 temp_lo;
    s32 var_s1;
    s32 var_s2;
    s32 var_s3;
    s32 var_s6;
    u8 *temp_v0;

    var_s2 = -1;
    if (D_86808590->unk_2180 != 4) {
        var_s3 = 0x64;
        var_s6 = *(s32 *)((u8 *)D_8682EE2C + arg0 * 0x124);
        for (var_s1 = 0; var_s1 != 3; var_s1++) {
            if (var_s6 >= var_s3) {
                if (var_s2 == -1) {
                    var_s2 = var_s1;
                }
                temp_lo = var_s6 / var_s3;
                var_s6 -= temp_lo * var_s3;
                var_s3 /= 10;
                temp_v0 = ResourceManager_GetTexture(0x1AD, D_868074C0[temp_lo]);
                Texture_LoadBlock(temp_v0);
                GfxRect_DrawTextured((s16) (D_86807EB0[arg0] + D_86807EC0[var_s2][var_s1]), 0xCE,
                                     TEX_SCALED_WIDTH(temp_v0, 0.57f),
                                     TEX_SCALED_HEIGHT(temp_v0, 0.57f), 0, 0, 0x704, 0x704, 0);
            } else {
                var_s3 /= 10;
                if ((var_s2 != -1) || (var_s1 == 2)) {
                    if ((var_s1 == 2) && (var_s2 == -1)) {
                        var_s2 = 2;
                    }
                    temp_v0 = ResourceManager_GetTexture(0x1AD, D_868074C0[0]);
                    Texture_LoadBlock(temp_v0);
                    GfxRect_DrawTextured((s16) (D_86807EB0[arg0] + D_86807EC0[var_s2][var_s1]), 0xCE,
                                         TEX_SCALED_WIDTH(temp_v0, 0.57f),
                                         TEX_SCALED_HEIGHT(temp_v0, 0.57f), 0, 0, 0x704, 0x704, 0);
                }
            }
        }
    }
}
/* mkdraft:func_86803618 end */

extern void func_87F0D600(u8 *, s32, s32, s32, f32, f32);
extern void func_87F061F0(void);
extern void func_86803618(s32);
#define GROUP_I(i, t, off) (*(t *)((u8 *)&D_8682EE18[i] + (off)))

void func_868039F8(void) {
    s32 i;
    u8 *tex;
    s32 *color;

    gSPDisplayList(D_800D0510++, D_80094E38);
    for (i = 0; i < 4; i++) {
        tex = (u8 *)ResourceManager_GetTexture(0x1B2, D_868074F0[GROUP_I(i, s32, 0x3C)]);
        Texture_LoadBlock(tex);
        if (D_86808590->unk_2180 != 4) {
            GfxRect_DrawTextured(D_86807EB0[i], 0xBD, TEX_SCALED_WIDTH(tex, 0.62f), TEX_SCALED_HEIGHT(tex, 0.62f), 0, 0, 0x674, 0x674, 0);
        }
    }
    gSPDisplayList(D_800D0510++, D_80094F50);
    for (i = 0; i < 4; i++) {
        if (D_86808590->unk_2180 != 4) {
            func_87F0D600(D_86808598, i, D_86807EB0[i], 0xBD, 0.62, 0.62);
        }
    }
    for (i = 0; i < 4; i++) {
        func_87F061F0();
        color = D_86807E40[i];
        gDPSetPrimColor(D_800D0510++, 0, 0, color[0], color[1], color[2], color[3]);
        gDPSetEnvColor(D_800D0510++, color[4], color[5], color[6], 0xFF);
        func_86803618(i);
    }
    gSPDisplayList(D_800D0510++, D_80094F50);
    *(s32 *)((u8 *)&D_8682F2A8 + 0x50) = 1;
    for (i = 0; i < 4; i++) {
        if (GROUP_I(i, s32, 0x14) >= *(s32 *)((u8 *)&D_8682F2A8 + 0x50)) {
            *(s32 *)((u8 *)&D_8682F2A8 + 0x50) = GROUP_I(i, s32, 0x14);
        }
    }
    gSPDisplayList(D_800D0510++, D_80094E38);
    func_87F061F0();
    gDPSetPrimColor(D_800D0510++, 0, 0, 0xFF, 0xFF, 0x9B, 0xC8);
    gDPSetEnvColor(D_800D0510++, 0xFF, 0x64, 0x00, 0xFF);
    tex = (u8 *)ResourceManager_GetTexture(0x194, 10);
    if (D_86808590->unk_2180 != 4) {
        Texture_Draw(0x88, 0x10, (s32)tex, 0, 0);
        func_8680349C(D_86807C48);
    }
    gSPDisplayList(D_800D0510++, D_80094F50);
    Font_ResetDrawState();
    Font_SetActive(4, 0);
    Font_EnableTwoCycleTexturing();
    Font_SetEnvColor(0xFF, 0xFF, 0xFF, 0xFF);
    Font_SetPrimColor(0, 0, 0xFF, 0xFF);
    if (*(s32 *)((u8 *)&D_8682F2A8 + 0x48) == 1) {
        D_86807F08 = 1;
    }
    Font_DisableTwoCycleTexturing();
    Font_EndDraw();
}
#undef GROUP_I

s32 func_87F00930();
extern void func_87F01D44();

void func_86803EA4(void) {
    if (func_87F00930() == 1) {
        func_87F01D44();
    }
}

extern void BgStage_DrawFrame(void);
extern void GfxImage_ClearDepthRectangle(Gfx **, s32, s32, s32, s32);
extern void func_87F07FE8(void *);
extern void func_87F0A5BC(u8 *);
extern void func_87F022F0(void);
extern void func_87F0C88C(u8 *);
extern void BgStage_AdvanceFrame(void);
void func_86803ED8(void) {
    BgStage_DrawFrame();
    GfxImage_ClearDepthRectangle(&D_800D0510, 0, 0, 0x140, 0xF0);
    Gfx_DrawScreenBackground(D_868086C0[0]);
    if (D_8682F2B4 == 0) {
        GeoRender_AdvanceFrameCounter();
    }
    if (D_8682F2A8 != 1) {
        Geo_RenderRootNode((u8 *)D_868086C4);
    }
    switch (D_8682F2A8) {
    case 9:
    case 12:
        if (D_8682F2B8 == 1) {
            func_87F07FE8(&D_86808558);
        } else {
            func_868039F8();
        }
        if (D_8682F2B8 == 2) {
            Fragment56_UpdateModelAnimations();
            func_868039F8();
            func_87F022F0();
        }
        if (D_8682F2B8 == 3) {
            func_868039F8();
            func_86803EA4();
        }
        if (D_8682F2B8 == 0) {
            Fragment56_UpdateModelAnimations();
        }
        break;
    case 0:
    case 3:
    case 4:
        if (D_86808590->unk_2180 != 4) {
            func_87F07FE8(&D_86808558);
        }
        break;
    case 8:
        func_86802EE8();
    case 2:
    case 5:
        func_868039F8();
        func_86803EA4();
        break;
    case 1:
        func_868039F8();
        Geo_RenderRootNode((u8 *)D_868086C4);
        func_86803EA4();
        break;
    case 7:
        func_868039F8();
        func_87F0A5BC(D_868084F0);
        break;
    case 6:
        func_868039F8();
        func_87F022F0();
        break;
    }
    if (D_86808590->unk_2180 == 4) {
        func_87F0C88C(D_86808630);
    }
    BgStage_AdvanceFrame();
}

s32 func_868040EC(s32 arg0, s32 arg1) {
    s32 value;
    s32 result = -1;
    if (D_86807C7C == 0) {
        return 1;
    }
    value = *(s32 *)(&((u8 *)D_8682EE18)[arg0 * 0x124] + 0x1C);
    switch (value) {
    case 0:
        break;
    case 2:
        if (*(s32 *)&D_8682CD20[(arg0 * 0x640) + (arg1 * 0x28)] == 1) { result = 1; *(s32 *)(&((u8 *)D_8682EE18)[arg0 * 0x124] + 0x10) = 1; }
        break;
    case 1:
        if (*(s32 *)&D_8682CD20[(arg0 * 0x640) + (arg1 * 0x28)] == 3) { result = 1; *(s32 *)(&((u8 *)D_8682EE18)[arg0 * 0x124] + 0x10) = 3; }
        break;
    case 3:
        if (*(s32 *)&D_8682CD20[(arg0 * 0x640) + (arg1 * 0x28)] == 2) { result = 1; *(s32 *)(&((u8 *)D_8682EE18)[arg0 * 0x124] + 0x10) = 2; }
        break;
    }
    return result;
}


void func_8680422C(s32 arg0) {
    u8 *base;
    s32 cnt;
    s32 n;
    s32 i;
    base = &((u8 *)D_8682EE18)[arg0 * 0x124];
    cnt = *(s32 *)(base + 0x14);
    if (cnt >= 5) {
        n = 5;
    } else {
        n = cnt;
    }
    if (*(s32 *)(base + 0x10) != 0xE) {
        *(s32 *)(base + 0x14) = cnt - n;
    }
    for (i = 0; i < n; i++) {
        *(s32 *)&((u8 *)D_8682E618)[arg0 * 0x1E0 + i * 0x18] = 1;
        *(s16 *)&((u8 *)D_8682E618)[arg0 * 0x1E0 + i * 0x18 + 8] =
            (s16)((Math_NextLcg() % 17) << 8);
        *(f32 *)&((u8 *)D_8682E618)[arg0 * 0x1E0 + i * 0x18 + 0xC] = 10.0f;
        *(f32 *)&((u8 *)D_8682E618)[arg0 * 0x1E0 + i * 0x18 + 0x10] = 0.0f;
        *(f32 *)&((u8 *)D_8682E618)[arg0 * 0x1E0 + i * 0x18 + 0x14] = 4.9f;
        *(f32 *)&((u8 *)D_8682E618)[arg0 * 0x1E0 + i * 0x18 + 4] =
            (f32)((180.0 / (n + 1.0)) * (i + 1)) / 360.0 * 6.28f;
        Model_InitDisplayObject(&((u8 *)D_86817308)[arg0 * 0x1C20 + i * 0x168], 0, -1, D_8682CD10);
        ((u8 *)D_86817308)[arg0 * 0x1C20 + i * 0x168 + 0x1D] = D_86807CAC[0];
        if (*(s32 *)(base + 0x10) == 0xE) {
            ((u8 *)D_86817308)[arg0 * 0x1C20 + i * 0x168 + 0x1D] = 0xFF;
            *(s32 *)&D_8682CD20[arg0 * 0x640 + i * 0x28 + 0x14] = 1;
        }
        *(s16 *)&((u8 *)D_86817308)[arg0 * 0x1C20 + i * 0x168 + 0x22] = 0;
        *(f32 *)&((u8 *)D_86817308)[arg0 * 0x1C20 + i * 0x168 + 0x24] =
            D_868086C8[arg0].unk_024.x;
        *(f32 *)&((u8 *)D_86817308)[arg0 * 0x1C20 + i * 0x168 + 0x28] =
            D_868086C8[arg0].unk_024.y;
        *(f32 *)&((u8 *)D_86817308)[arg0 * 0x1C20 + i * 0x168 + 0x2C] =
            D_868086C8[arg0].unk_024.z;
        *(s16 *)&((u8 *)D_86817308)[arg0 * 0x1C20 + i * 0x168 + 0x1E] =
            *(s16 *)&((u8 *)D_86817308)[arg0 * 0x1C20 + i * 0x168 + 0x22];
    }
}

extern s32 D_8682F2D4;
extern void ModelAnim_SetFrame(u8 *, s16);
extern void ModelAnim_SetEventFrame(u8 *, s16);
extern s32 ModelAnim_SetEventTrack(void *, s32);
// Per-slot views: entry record, falling model, group state and the group's player model.
#define DROP_MODELS ((Fragment56PointModelView (*)[40])D_86809208)
#define ENTRY (D_8682CD18 + i * 1600 + j * 40)
#define MODEL (&DROP_MODELS[i][j])
#define GROUP (&D_8682EE18[i])
#define PLAYER (&D_868086C8[i])

// Moves the falling drop models and scores the ones that reach the floor.
void func_868044D4(void) {
    s32 i;
    s32 j;
    u32 played_miss;
    u32 played_land;
    u32 played_hit;

    D_8682F2D4 = 0;
    played_miss = 0;
    played_land = 0;
    played_hit = 0;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 40; j++) {
            if (*(s32 *)(ENTRY + 4) == -1) {
                continue;
            }
            if (i == 0) {
                D_8682F2D4++;
            }
            *(f32 *)(ENTRY + 0x20) += D_86807C84;
            if (D_86807C8C == 1) {
                MODEL->position[1] = (f32)*(s32 *)(ENTRY + 0xC) - *(f32 *)(ENTRY + 0x24) * D_86807CC8 * *(f32 *)(ENTRY + 0x20) * *(f32 *)(ENTRY + 0x20);
            } else {
                MODEL->position[1] = (f32)*(s32 *)(ENTRY + 0xC) - *(f32 *)(ENTRY + 0x24) * 10.0f * D_86807CC8 * *(f32 *)(ENTRY + 0x20);
            }
            MODEL->rotation[2] += *(s16 *)ENTRY;
            MODEL->rotation[0] += *(s16 *)ENTRY;
            MODEL->rotation[1] += *(s16 *)ENTRY;
            if (MODEL->position[1] <= D_8682F304) {
                if (GROUP->mode == 13) {
                    continue;
                }
                if (*(s32 *)(ENTRY + 0x10) == 0) {
                    if (*(s32 *)(ENTRY + 8) == GROUP->mode || func_868040EC(i, j) == D_86807C7C) {
                        *(s32 *)(ENTRY + 0x10) = 1;
                        *(s32 *)((u8 *)GROUP + 0x118) = guRandom() % 10 + 10;
                        if (*(s32 *)(ENTRY + 4) == 1) {
                            if (*(s32 *)((u8 *)GROUP + 0x30) == 0) {
                                if (*(s32 *)((u8 *)GROUP + 0x14) != 0 && played_hit == 0) {
                                    Audio_PlayObjectSound(0x7F00, i);
                                    played_hit = 1;
                                }
                                if (played_land == 0) {
                                    Audio_PlayObjectSound(0x7F02, i);
                                    played_land = 1;
                                }
                                ModelRenderer_ClearDisplayObject(MODEL);
                                *(s32 *)((u8 *)GROUP + 0x28) = GROUP->mode;
                                *(s32 *)((u8 *)GROUP + 0x30) = 1;
                                GROUP->mode = 13;
                                *(s32 *)((u8 *)GROUP + 0x1C) = 1;
                                ModelAnim_SetAnimation(PLAYER, 13);
                                ModelAnim_SetFrame(PLAYER, 0);
                                ModelAnim_SetEventFrame(PLAYER, 0);
                                ModelAnim_SetEventTrack(PLAYER, 0);
                                func_8680422C(i);
                                *(s32 *)(ENTRY + 0x1C) = 0;
                            }
                        } else {
                            if (played_miss == 0) {
                                Audio_PlayObjectSound(0x7F01, i);
                                played_miss = 1;
                            }
                            ModelRenderer_ClearDisplayObject(MODEL);
                            *(s32 *)((u8 *)GROUP + 0x44) = i * 2 + 1;
                            *(s32 *)(ENTRY + 0x1C) = 0;
                            GROUP->mode += 9;
                            ModelAnim_SetAnimation(PLAYER, GROUP->mode);
                            *(s32 *)((u8 *)GROUP + 0x14) += 1;
                        }
                    }
                }
                if (MODEL->position[1] <= D_8682F304 - (f32)D_86807C78) {
                    *(s32 *)(ENTRY + 0x10) = -1;
                }
            }
        }
    }
}
#undef DROP_MODELS
#undef ENTRY
#undef MODEL
#undef GROUP
#undef PLAYER

// D_86809208 is the third [4][40] model pool (also u8[] below).
#define FALL_MODELS ((Fragment56PointModelView (*)[40])D_86809208)

// Recycles landed pool models and spawns ground markers for models that fell below the floor.
void func_868048C8(void) {
    s32 i;
    s32 j;
    s32 sound_played;
    s32 cleared[4];
    s32 k;
    f32 scale;
    for (i = 0; i < 4; i++) {
        cleared[i] = 0;
        for (k = 0; k < 40; k++) {
            if (D_8682EE18[i].active[k] == 1) {
                if ((u32)D_8681EBF8[i][k].unk_014 > 10) {
                    ModelRenderer_ClearDisplayObject(&D_8681EBF8[i][k]);
                    D_8682EE18[i].active[k] = 0;
                }
            }
        }
    }
    sound_played = 0;
    for (j = 0; j < 40; j++) {
        for (i = 0; i < 4; i++) {
            if (FALL_MODELS[i][j].position[1] <= -470.0f) {
                if (*(s32 *)(D_8682CD18 + i * 1600 + j * 40 + 4) != -1) {
                    ModelRenderer_ClearDisplayObject(&FALL_MODELS[i][j]);
                    if (*(s32 *)(D_8682CD18 + i * 1600 + j * 40 + 0x1C) == 1) {
                        if (sound_played == 0) {
                            Audio_PlayObjectSound(32517, 2);
                            sound_played = 1;
                        }
                        k = D_8682EE18[i].pool_cursor;
                        D_8682EE18[i].active[k] = 1;
                        Model_InitDisplayObject((u8 *)&D_8681EBF8[i][k], 0, -1, D_8682CD14);
                        D_8681EBF8[i][k].unk_014 = 0;
                        D_8681EBF8[i][k].position[2] = D_8682F2FC * 4.39;
                        D_8681EBF8[i][k].position[0] = FALL_MODELS[i][j].position[0];
                        D_8681EBF8[i][k].position[1] = (f32)D_86807CB8;
                        scale = D_86807CC0;
                        D_8681EBF8[i][k].scale[2] = scale;
                        D_8681EBF8[i][k].scale[1] = scale;
                        D_8681EBF8[i][k].scale[0] = scale;
                        D_8682EE18[i].pool_cursor++;
                        if (D_8682EE18[i].pool_cursor >= 40) {
                            D_8682EE18[i].pool_cursor = 0;
                        }
                    }
                    *(s32 *)(D_8682CD18 + i * 1600 + j * 40 + 4) = -1;
                }
            }
        }
    }
    for (j = 0; j < 20; j++) {
        for (i = 0; i < 4; i++) {
            if (D_8682E618[i][j].state == 1) {
                if (D_86817308[i][j].position[1] <= -470.0f && D_8682E618[i][j].state != 0) {
                    ModelRenderer_ClearDisplayObject(&D_86817308[i][j]);
                    D_8682E618[i][j].state = 0;
                }
            }
        }
    }
}
#undef FALL_MODELS

extern void Fragment64_StartPlayerPanel(void *, void *, s32, s32, s32, s32, s32);
extern void ModelAnim_SetEventFrame(u8 *, s16);
extern void ModelAnim_SetFrame(u8 *, s16);
extern void func_87F0C930(void *);


void func_86804C5C(void) {
    s32 i;
    s32 best;
    s32 count;
    f32 speed;
    s32 value;

    best = 0;
    count = 0;
    for (i = 0; i < 4; i++) {
        value = *(s32 *)((u8 *)&D_8682EE18[i] + 0x14);
        *(s32 *)((u8 *)&D_8682EE18[i] + 0x48) = 0;
        if (value >= best) {
            best = value;
        }
        *(s32 *)((u8 *)&D_8682EE18[i] + 0x18) = 0;
    }
    for (i = 0; i < 4; i++) {
        if (*(s32 *)((u8 *)&D_8682EE18[i] + 0x14) == best) {
            *(s32 *)((u8 *)&D_8682EE18[i] + 0x18) = 1;
            *(s32 *)((u8 *)&D_8682EE18[i] + 0x10) = 14;
            count++;
            ModelAnim_SetAnimation(&D_868086C8[i], 14);
            ModelAnim_SetFrame(&D_868086C8[i], 0);
        } else {
            *(s32 *)((u8 *)&D_8682EE18[i] + 0x10) = 15;
            ModelAnim_SetAnimation(&D_868086C8[i], 15);
            ModelAnim_SetFrame(&D_868086C8[i], 0);
            ModelAnim_SetEventFrame(&D_868086C8[i], 0);
            ModelAnim_SetEventTrack(&D_868086C8[i], 1);
        }
    }
    if (count == 4) {
        for (i = 0; i < 4; i++) {
            *(s32 *)((u8 *)&D_8682EE18[i] + 0x10) = 15;
            ModelAnim_SetAnimation(&D_868086C8[i], 15);
            ModelAnim_SetFrame(&D_868086C8[i], 0);
            ModelAnim_SetEventFrame(&D_868086C8[i], 0);
            ModelAnim_SetEventTrack(&D_868086C8[i], 1);
        }
    }
    D_8682F2A8 = 7;
    if (D_86808590->unk_2180 == 4) {
        func_87F0C930(&D_86808630[0]);
        return;
    }
    Fragment64_StartPlayerPanel(&D_868084F0[0], D_86808590, 10,
        *(s32 *)((u8 *)&D_8682EE18[0] + 0x18),
        *(s32 *)((u8 *)&D_8682EE18[1] + 0x18),
        *(s32 *)((u8 *)&D_8682EE18[2] + 0x18),
        *(s32 *)((u8 *)&D_8682EE18[3] + 0x18));
    speed = 4.6f;
    for (i = 0; i < 4; i++) {
        if (*(s32 *)((u8 *)&D_8682EE18[i] + 0x14) == 100) {
            func_81900164(D_8682F308, D_868086C8[i].unk_024.x, D_868086C8[i].unk_024.y + 30.0f, speed, i);
        }
    }
}

#define SPAWN_SCRIPT D_868084E8
#define SPAWN_STATE(type, off) (*(type *)((u8 *)&D_8682F2A8 + (off)))
#define ENTRY (D_8682CD18 + i * 1600 + slot * 40)
#define MODEL (&((Fragment56PointModelView (*)[40])D_86809208)[i][slot])
#define PLAYER (&D_868086C8[i])

// Spawns the next row of drop models from the spawn script, one per group, until a
// script entry with a nonzero delay; 6 in the delay byte means no countdown change.
void func_86804EE0(void) {
    s32 i;
    s32 slot;
    s32 rnd;
    f32 speed;

    for (;;) {
        rnd = Math_NextLcg() % 101;
        slot = SPAWN_STATE(s32, 0x1C);
        SPAWN_STATE(s32, 0x1C) += 1;
        if (SPAWN_STATE(s32, 0x1C) >= 40) {
            SPAWN_STATE(s32, 0x1C) = 0;
        }
        for (i = 0; i < 4; i++) {
            if (D_86807C88 == 0 || D_86807C90 == 0) {
                switch (SPAWN_SCRIPT[0]) {
                    case 0:
                        *(s32 *)(ENTRY + 8) = 1;
                        speed = 0.0f;
                        break;
                    case 2:
                        *(s32 *)(ENTRY + 8) = 3;
                        speed = 5.0f;
                        break;
                    case 1:
                        *(s32 *)(ENTRY + 8) = 2;
                        speed = -5.0f;
                        break;
                }
            } else {
                switch (SPAWN_SCRIPT[0]) {
                    case 0:
                        *(s32 *)(ENTRY + 8) = 1;
                        speed = 0.0f;
                        break;
                    case 1:
                        *(s32 *)(ENTRY + 8) = 3;
                        speed = 5.0f;
                        break;
                    case 2:
                        *(s32 *)(ENTRY + 8) = 2;
                        speed = -5.0f;
                        break;
                }
            }
            *(s32 *)(ENTRY + 0x10) = 0;
            *(s32 *)(ENTRY + 0xC) = 550;
            *(s32 *)(ENTRY + 0x14) = 0;
            *(f32 *)(ENTRY + 0x20) = 0.0f;
            *(f32 *)(ENTRY + 0x24) = D_86807C60;
            *(s16 *)ENTRY = rnd << 4;
            if (SPAWN_SCRIPT[1] == 1) {
                if (D_86807C6C < rnd) {
                    *(s32 *)(ENTRY + 4) = 1;
                    Model_InitDisplayObject((u8 *)MODEL, 0, -1, D_8682CCFC);
                    *(s16 *)ENTRY = 0;
                    *(s32 *)(ENTRY + 0x1C) = 1;
                    MODEL->scale[2] = D_86807C50 * 3.8 / 0.17;
                    MODEL->scale[1] = MODEL->scale[2];
                    MODEL->scale[0] = MODEL->scale[2];
                }
            } else {
                if (i == 3) {
                    D_86807C48--;
                }
                if (i == 3) {
                    SPAWN_STATE(s32, 0x34)++;
                }
                *(s32 *)(ENTRY + 4) = 0;
                Model_InitDisplayObject((u8 *)MODEL, 0, -1, D_8682CD10);
                *(s16 *)ENTRY = rnd << 5;
                *(s32 *)(ENTRY + 0x1C) = 1;
                MODEL->scale[0] = MODEL->scale[1] = MODEL->scale[2] = D_86807C50;
            }
            MODEL->rotation[0] = MODEL->rotation[1] = MODEL->rotation[2] = 0;
            MODEL->rotation[0] -= *(s16 *)ENTRY * D_868086AC;
            MODEL->rotation[1] -= *(s16 *)ENTRY * D_868086AC;
            MODEL->rotation[2] -= *(s16 *)ENTRY * D_868086AC;
            MODEL->position[1] = *(s32 *)(ENTRY + 0xC);
            MODEL->position[0] = PLAYER->unk_024.x + speed * D_8682F2FC;
            MODEL->position[2] = D_8682F2FC * 4.39;
        }
        if (SPAWN_SCRIPT[5] != 0) {
            D_868084E8 += 3;
            if (SPAWN_SCRIPT[2] != 6) {
                SPAWN_STATE(s32, 0x20) = SPAWN_STATE(s32, 0x20) - SPAWN_SCRIPT[2] * D_86807C9C;
            }
            return;
        }
        D_868084E8 += 3;
        if (SPAWN_SCRIPT[2] != 6) {
            SPAWN_STATE(s32, 0x20) = SPAWN_STATE(s32, 0x20) - SPAWN_SCRIPT[2] * D_86807C9C;
        }
    }
}
#undef SPAWN_SCRIPT
#undef SPAWN_STATE
#undef ENTRY
#undef MODEL
#undef PLAYER

extern void func_86804EE0();


void func_8680537C(void)
{
  s32 temp_a0;
  s32 temp_hi;
  s32 temp_hi_2;
  s32 temp_t9;
  s32 temp_v0;
  s32 temp_v1;
  s32 var_a3;
  s32 var_t8;
  s32 var_v0;
  s32 var_v0_2;
  u8 *var_v1;
  u32 temp_t3;
  if ((*((s32 *) (((u8 *) (&D_8682F2A8)) + 0x34))) < D_86807C44)
  {
    if ((*((s32 *) (((u8 *) (&D_8682F2A8)) + 0x4C))) != 0)
    {
      if ((D_86807C48 == 0x46) || (D_86807C48 == 0x28))
      {
        var_v0 = 0x64;
        if (D_8682EE2C[0] < 0x64)
        {
          var_v0 = D_8682EE2C[0];
        }
        if (D_8682EF50 < var_v0)
        {
          var_v0 = D_8682EF50;
        }
        if (D_8682F074 < var_v0)
        {
          var_v0 = D_8682F074;
        }
        if (D_8682F198 < var_v0)
        {
          var_v0 = D_8682F198;
        }
        if ((((f64) (0x64 - D_86807C48)) * 0.8) <= ((f64) var_v0))
        {
          *((s32 *) (((u8 *) (&D_8682F2A8)) + 0x48)) = 1;
        }
      }
    }
    if ((*((s32 *) (((u8 *) (&D_8682F2A8)) + 0x28))) > (0x13 - 1))
    {
      *((s32 *) (((u8 *) (&D_8682F2A8)) + 0x28)) = 0;
    }
    var_a3 = *((s32 *) (((u8 *) (&D_8682F2A8)) + 0x3C));
    var_v0_2 = 0;
    var_v1 = ((u8 *) (&D_86807F88)) + (var_a3 * 0x18);
    do
    {
      if ((*((s32 *) (var_v1 - 0x18))) >= D_86807C48)
      {
        *((s32 *) (((u8 *) (&D_8682F2A8)) + 0x44)) = var_v0_2;
      }
      var_v0_2 += 1;
      var_v1 += 4;
    }
    while (var_v0_2 != 6);
    temp_v0 = *((s32 *) (((u8 *) (&D_8682F2A8)) + 0x20));
    if (temp_v0 >= D_86807C3C)
    {
      if (D_868084E8 != 0)
      {
        if ((*((u8 *) D_868084E8)) == 3)
        {
          if ((*((s32 *) (((u8 *) (&D_8682F2A8)) + 0x48))) == 1)
          {
            *((s32 *) (((u8 *) (&D_8682F2A8)) + 0x48)) = 0;
            *((s32 *) (((u8 *) (&D_8682F2A8)) + 0x3C)) = var_a3 - 1;
            if (*((s32 *) (((u8 *) (&D_8682F2A8)) + 0x3C)) <= 0) { *((s32 *) (((u8 *) (&D_8682F2A8)) + 0x3C)) = 1; }
            Fragment56_UpdateScaledParameters();
            var_a3 = *((s32 *) (((u8 *) (&D_8682F2A8)) + 0x3C));
            temp_v0 = *((s32 *) (((u8 *) (&D_8682F2A8)) + 0x20));
          }
          temp_a0 = (*((s32 *) (((u8 *) (&D_8682F2A8)) + 0x44))) * 4;
          *((s32 *) (((u8 *) (&D_8682F2A8)) + 0x30)) = (*((s32 *) (((u8 *) (&D_8682F2A8)) + 0x30))) + 1;
          temp_v1 = *((s32 *) (((u8 *) (&D_86807FD0)) + (((var_a3 & 0xFFFFFFFFu) * 0x18) + temp_a0)));
          if (temp_v1 == 4)
          {
            *((s32 *) (((u8 *) (&D_8682F2A8)) + 0x20)) = temp_v0 - (((s32) D_86807C9C) * 2);
          }
          else
            if (((*((s32 *) (((u8 *) (&D_8682F2A8)) + 0x30))) % temp_v1) == 0)
          {
            *((s32 *) (((u8 *) (((&D_8682F2A8)))) + 0x20)) = temp_v0 - D_86807CA8;
          }
          else
          {
            *((s32 *) (((u8 *) (&D_8682F2A8)) + 0x20)) = temp_v0 - (((s32) D_86807C9C) * 2);
          }
          if (D_86807C88 == 0)
          {
            *((s32 *) (((u8 *) (&D_8682F2A8)) + 0x24)) = (*((s32 *) (((u8 *) (&D_8682F2A8)) + 0x24))) + 1;
          }
          else
          {
            temp_t3 = *((u32 *) (((u8 *) (&D_86807F10)) + ((var_a3 * 0x18) + temp_a0)));
            switch (*((u32 *) (((u8 *) (&D_86807F10)) + ((var_a3 * 0x18) + temp_a0))))
            {
              case 0:
                *((s32 *) (((u8 *) (&D_8682F2A8)) + 0x24)) = D_86808648[*((s32 *) (((u8 *) (&D_8682F2A8)) + 0x28))];
                break;

              case 1:
                *((s32 *) (((u8 *) (&D_8682F2A8)) + 0x24)) = D_86808648[*((s32 *) (((u8 *) (&D_8682F2A8)) + 0x28))] + 0x14;
                break;

              case 2:
                *((s32 *) (((u8 *) (&D_8682F2A8)) + 0x24)) = D_86808648[*((s32 *) (((u8 *) (&D_8682F2A8)) + 0x28))] + 0x28;
                break;

              case 3:
                var_t8 = *((s32 *) (((u8 *) (&D_8682F2A8)) + 0x28));
                if (!((*((s32 *) (((u8 *) (&D_8682F2A8)) + 0x30))) & 1))
              {
                *((s32 *) (((u8 *) (&D_8682F2A8)) + 0x24)) = D_86808648[var_t8];
              }
              else
              {
                *((s32 *) (((u8 *) (&D_8682F2A8)) + 0x24)) = D_86808648[var_t8] + 0x14;
              }
                break;

              case 4:
                var_t8 = *((s32 *) (((u8 *) (&D_8682F2A8)) + 0x28));
                if (!((*((s32 *) (((u8 *) (&D_8682F2A8)) + 0x30))) & 1))
              {
                *((s32 *) (((u8 *) (&D_8682F2A8)) + 0x24)) = D_86808648[var_t8] + 0x14;
              }
              else
              {
                do
                {
                  *((s32 *) (((u8 *) (&D_8682F2A8)) + 0x24)) = D_86808648[var_t8] + 0x28;
                }
                while (0);
              }
                break;

              case 5:
                temp_hi = (*((s32 *) (((u8 *) (&D_8682F2A8)) + 0x30))) % 3;
                var_t8 = *((s32 *) (((u8 *) (&D_8682F2A8)) + 0x28));
                if (temp_hi == 0)
              {
                *((s32 *) (((u8 *) (&D_8682F2A8)) + 0x24)) = D_86808648[var_t8];
              }
              else
                if (temp_hi == 1)
              {
                *((s32 *) (((u8 *) (&D_8682F2A8)) + 0x24)) = D_86808648[var_t8] + 0x14;
              }
              else
              {
                *((s32 *) (((u8 *) (&D_8682F2A8)) + 0x24)) = D_86808648[var_t8] + 0x28;
              }
                break;

              case 6:
                temp_hi_2 = guRandom() % 100;
                if (temp_hi_2 >= 0x43)
              {
                *((s32 *) (((u8 *) (&D_8682F2A8)) + 0x24)) = D_86808648[*((s32 *) (((0, (u8 *) (&D_8682F2A8))) + 0x28))];
              }
              else
                if (temp_hi_2 >= 0x22)
              {
                *((s32 *) (((u8 *) (&D_8682F2A8)) + 0x24)) = D_86808648[*((s32 *) (((u8 *) (&D_8682F2A8)) + 0x28))] + 0x14;
              }
              else
              {
                *((s32 *) (((u8 *) (&D_8682F2A8)) + 0x24)) = D_86808648[*((s32 *) (((u8 *) (&D_8682F2A8)) + 0x28))] + 0x28;
              }
                break;

            }

            ;
            *((s32 *) (((u8 *) (&D_8682F2A8)) + 0x28)) = (*((s32 *) (((u8 *) (&D_8682F2A8)) + 0x28))) + 1;
          }
          if (((u32) (Math_NextLcg() % 101U)) >= 0x33U)
          {
            D_86807C90 = 1;
          }
          else
          {
            D_86807C90 = 0;
          }
          D_868084E8 = D_86807A74[*((s32 *) (((u8 *) (&D_8682F2A8)) + 0x24))];
          return;
        }
        func_86804EE0();
      }
    }
  }
}

s32 D_86807E40[][7] = {
    { 0, 0, 155, 255, 170, 245, 255 },
    { 0, 100, 0, 255, 200, 255, 155 },
    { 120, 0, 0, 255, 255, 160, 190 },
    { 210, 90, 0, 255, 255, 255, 140 },
};
s32 D_86807EB0[] = { 39, 112, 185, 258 };
s32 D_86807EC0[3][3] = {
    { -9, 2, 15 },
    { 0, -2, 11 },
    { 0, 0, 4 },
};
s32 D_86807EE4 = 138;
s32 D_86807EE8 = 149;
s32 D_86807EEC = 163;
s32 D_86807EF0 = 0;
s32 D_86807EF4 = 145;
s32 D_86807EF8 = 159;
s32 D_86807EFC = 0;
s32 D_86807F00 = 0;
s32 D_86807F04 = 152;
u32 D_86807F08 = 0;
s32 D_86807F0C = 2;
s32 D_86807F10[][6] = {
    { -2, -6, -10, 5, 8, 12 },
    { 0, 1, 4, 2, 6, 2 },
    { 0, 1, 1, 2, 2, 6 },
    { 0, 1, 3, 2, 4, 5 },
    { 0, 0, 1, 3, 1, 3 },
};
s32 D_86807F88[][6] = {
    { 100, 95, 85, 75, 65, 40 },
    { 100, 90, 80, 65, 50, 35 },
    { 100, 90, 80, 65, 50, 30 },
};
s32 D_86807FD0[][6] = {
    { 100, 90, 75, 60, 45, 30 },
    { 1, 1, 2, 2, 3, 4 },
    { 1, 1, 2, 1, 2, 4 },
    { 1, 1, 2, 1, 2, 3 },
    { 1, 2, 1, 2, 2, 3 },
};

extern void func_8680537C(void);
extern void Audio_PlayDefaultSound(u16);
void Fragment56_UpdatePoolCompletion(void) {
    static s32 drain_counter = 0;
    s32 group_index;
    s32 entry_index;
    s32 all_empty;
    if (D_8682F2B4 != 1) {
        D_86807C3C--;
        func_8680537C();
        func_868044D4();
        func_868048C8();
        if (D_86807C88 == 1) {
            if (D_86807C48 <= 0) {
                all_empty = 1;
                for (group_index = 0; group_index < 4; group_index++) {
                    for (entry_index = 0; entry_index < 40; entry_index++) {
                        if (*(s32 *)(D_8682CD18 + group_index * 0x640 + entry_index * 0x28 + 4) != -1) {
                            all_empty = 0;
                        }
                    }
                    for (entry_index = 0; entry_index != 20; entry_index++) {
                        if (*(s32 *)(((u8 *)D_8682E618) + group_index * 0x1E0 + entry_index * 0x18) == 1) {
                            all_empty = 0;
                        }
                    }
                }
                if (all_empty == 1) {
                    drain_counter++;
                }
                if (drain_counter == 5) {
                    Audio_PlayDefaultSound(0xCF06);
                }
                if (drain_counter >= 31) {
                    func_86804C5C();
                }
            } else {
                drain_counter = 0;
            }
        } else if (D_868084E8 == 0) {
            all_empty = 1;
            for (group_index = 0; group_index < 4; group_index++) {
                for (entry_index = 0; entry_index < 40; entry_index++) {
                    if (*(s32 *)(D_8682CD18 + group_index * 0x640 + entry_index * 0x28 + 4) != -1) {
                        all_empty = 0;
                    }
                }
                for (entry_index = 0; entry_index != 20; entry_index++) {
                    if (*(s32 *)(((u8 *)D_8682E618) + group_index * 0x1E0 + entry_index * 0x18) == 1) {
                        all_empty = 0;
                    }
                }
            }
            if (all_empty == 1) {
                func_86804C5C();
            }
        }
    }
}

s32 D_8680804C = -400;
f32 D_86808050[4] = { -165.0f, -108.0f, -51.0f, 5.0f };
f32 D_86808060 = 2.0f;
f32 D_86808064 = 2.0f;
f32 D_86808068 = 0.13f;
s32 D_8680806C = 37;

extern void func_87F06430(f32 *, s32);
extern void func_819006A0(void *);
extern void ModelAnim_SetFrame(u8 *, s16);
extern void Model_InitDisplayObject(u8 *, s16, s16, void *);
extern void ModelRenderer_ClearDisplayObject(void *);
extern s32 D_8682CD00[];
void Fragment56_InitModelGroups(void) {
    s32 group_index;
    s32 model_index;
    f32 scale = 0.045f;
    f32 height = 56.0f;
    for (group_index = 0; group_index < 4; group_index++) {
        for (model_index = 0; model_index != 40; model_index++) {
            ModelRenderer_ClearDisplayObject(((u8 *)D_8681EBF8) + group_index * 0x3840 + model_index * 0x168);
        }
        for (model_index = 0; model_index < 40; model_index++) {
            ModelRenderer_ClearDisplayObject(D_86809208 + group_index * 0x3840 + model_index * 0x168);
        }
        for (model_index = 0; model_index != 20; model_index++) {
            ModelRenderer_ClearDisplayObject(((u8 *)D_86817308) + group_index * 0x1C20 + model_index * 0x168);
        }
        ModelRenderer_ClearDisplayObject(&D_868086C8[group_index]);
        Model_InitDisplayObject(&D_86808C68[group_index], 0, -1, (void *)D_8682CD00[group_index]);
        ModelAnim_SetAnimation(&D_86808C68[group_index], 0);
        ModelAnim_SetFrame(&D_86808C68[group_index], (s16)(guRandom() % 24));
        func_87F06430((f32 *)(D_86808C8C + group_index * 0x168), group_index);
        D_86808C68[group_index].unk_030.z = scale;
        D_86808C68[group_index].unk_030.y = scale;
        D_86808C68[group_index].unk_030.x = scale;
        D_86808C68[group_index].unk_024.y = height;
    }
    func_819006A0(D_8682F308);
    Fragment56_InitStateRecords();
}

extern s32 func_87F02104(void);
extern void StageContext_SetClearColor(s32);
extern void StageFade_StartFromTransparent(s32);
void func_86805C88(void) {
    s32 temp_v0;
    temp_v0 = func_87F02104();
    switch (temp_v0) {
    case 1:
        *(s32 *)((u8 *)&D_8682F2A8 + 0x10) = 2;
        *(s32 *)((u8 *)&D_8682F2A8 + 0x0) = 0xC;
        StageContext_SetClearColor(1);
        StageFade_StartFromTransparent(0xA);
        return;
    case 2:
        *(s32 *)((u8 *)&D_8682F2A8 + 0x8) = 0;
        *(s32 *)((u8 *)&D_8682F2A8 + 0x0) = 9;
        *(s32 *)((u8 *)&D_8682F2A8 + 0x10) = 2;
        StageContext_SetClearColor(0xFFFF);
        StageFade_StartFromTransparent(0xA);
        return;
    case 3:
        *(s32 *)((u8 *)&D_8682F2A8 + 0x8) = 1;
        *(s32 *)((u8 *)&D_8682F2A8 + 0x0) = 9;
        *(s32 *)((u8 *)&D_8682F2A8 + 0x10) = 2;
        StageContext_SetClearColor(0xFFFF);
        StageFade_StartFromTransparent(0xA);
        return;
    }
}

void func_86805D50(void) {
    if (StageContext_GetFadeMode() == 0) {
        if ((D_86808590->unk_2180) == 4) {
            StageFade_StartFromOpaque(0x14);
            func_87F00688();
            D_8682F2A8 = 5;
            return;
        }
        D_8682F2A8 = 3;
    }
}


extern Fragment56MotionRecord D_8682ED98[4];
extern void Model_InitDisplayObject(u8 *, s16, s16, void *);
void Fragment56_ResetMovingModels(void) {
    u8 *moving_model;
    s32 random_value;
    s32 sign;
    s32 variant_offset;
    s32 group_index;
    f32 position_scale;
    f32 travel_distance;
    for (group_index = 0, moving_model = ((u8 *)D_8681E388); group_index < 4; group_index++) {
        variant_offset = 0;
        random_value = Math_NextLcg() % 101;
        sign = random_value % 2 ? 1 : -1;
        *(s32 *)(((u8 *)D_8682ED98) + group_index * 32 + 8) = 0;
        *(f32 *)(moving_model + 0x2C) = 1000.0f;
        *(f32 *)(((u8 *)D_8682ED98) + group_index * 32 + 0x1C) = (f32)(sign * random_value * 2);
        *(f32 *)(((u8 *)D_8682ED98) + group_index * 32 + 0x18) = (f32)((sign * random_value) / 4);
        *(f32 *)(moving_model + 0x28) = *(f32 *)(((u8 *)D_8682ED98) + group_index * 32 + 0x18);
        *(f32 *)(((u8 *)D_8682ED98) + group_index * 32 + 0x14) = (f32)(-sign * random_value * 5);
        *(f32 *)(moving_model + 0x24) = *(f32 *)(((u8 *)D_8682ED98) + group_index * 32 + 0x14);
        random_value = Math_NextLcg() % 51;
        if (random_value < 10) {
            *(s32 *)(((u8 *)D_8682ED98) + group_index * 32) = 1;
            *(s32 *)(((u8 *)D_8682ED98) + group_index * 32 + 4) = 1;
            Model_InitDisplayObject(moving_model, 0, -1, D_8682CCFC);
            *(f32 *)(moving_model + 0x38) = 1.1f;
            *(f32 *)(moving_model + 0x34) = 1.1f;
            *(f32 *)(moving_model + 0x30) = 1.1f;
        } else {
            *(s32 *)(((u8 *)D_8682ED98) + group_index * 32) = 0;
            *(s32 *)(((u8 *)D_8682ED98) + group_index * 32 + 4) = 1;
            if (random_value >= 21) {
                *(s32 *)(((u8 *)D_8682ED98) + group_index * 32 + 4) = 3;
                variant_offset = -5;
            }
            if (random_value >= 36) {
                *(s32 *)(((u8 *)D_8682ED98) + group_index * 32 + 4) = 2;
                variant_offset = 5;
            }
            Model_InitDisplayObject(moving_model, 0, -1, D_8682CD10);
            *(f32 *)(moving_model + 0x38) = 0.05f;
            *(f32 *)(moving_model + 0x34) = 0.05f;
            *(f32 *)(moving_model + 0x30) = 0.05f;
        }
        travel_distance = 1000.0f;
        travel_distance += *(f32 *)(((u8 *)D_8682ED98) + group_index * 32 + 0x1C);
        position_scale = D_8682F300;
        *(f32 *)(((u8 *)D_8682ED98) + group_index * 32 + 0xC) = travel_distance / (D_86808050[group_index] + (f32)variant_offset * position_scale);
        *(f32 *)(((u8 *)D_8682ED98) + group_index * 32 + 0x10) = -((56.0f + 7.0f * position_scale) - *(f32 *)(((u8 *)D_8682ED98) + group_index * 32 + 0x18)) / travel_distance;
        moving_model += 360;
    }
}

extern u8 D_868085E8[];
extern f32 D_8682F30C;
extern s32 D_8682F310;
extern u32 Math_NextLcg(void);
extern u8 *func_87F03884(u8 *, s32, void *, f32, f32, f32, s16, f32, s32);
void func_86806044(s32 arg0) {
    s32 pad[3]; // FAKE: unused stack space; original live locals remain unrecovered.
    u32 rand1;
    u32 rand0;
    u32 rand2;
    u8 *ptr;
    D_8682F310 = 1;
    D_8682F30C = 1.2f;
    rand0 = Math_NextLcg();
    rand1 = Math_NextLcg();
    rand2 = Math_NextLcg();
    ptr =&D_86808C68[arg0];
    func_87F03884(D_868085E8, 0, ptr, 0.0f, *(f32 *)(ptr + 0xB0) - 20.0f, -20.0f, (rand0 % 31) * 0x200, ((f32)rand1 / 4294967296.0f) * 1.5f * D_8682F30C, (rand2 % (D_8682F310 + 1)) + 1);
}

extern s32 ModelAnim_SetSpeed(u8 *, s32);

// Updates four model trajectories and selects companion animations at negative depth.
void Fragment56_UpdateMovingModels(void) {
    u8 *companion_model;
    s32 model_index;
    f32 elapsed_ticks;
    f32 depth;

    for (model_index = 0; model_index < 4; model_index++) {
        if (D_8682EE18[model_index].mode == 13) {
            func_86806044(model_index);
        }
        if (D_8682ED98[model_index].state != -1 && D_8681E388[model_index].position[2] < 0.0f) {
            companion_model = &D_86808C68[model_index];
            ModelRenderer_ClearDisplayObject(&D_8681E388[model_index]);
            if (D_8682ED98[model_index].state == 1) {
                Audio_PlayObjectSound(32514, (u8)model_index);
                ModelAnim_SetAnimation((S1_unk_D_86002F58_004_000 *)companion_model, 13);
                D_8682EE18[model_index].mode = 13;
            } else {
                Audio_PlayObjectSound(32513, (u8)model_index);
                if (D_8682ED98[model_index].variant == 1) {
                    ModelAnim_SetAnimation((S1_unk_D_86002F58_004_000 *)companion_model, 10);
                }
                if (D_8682ED98[model_index].variant == 2) {
                    ModelAnim_SetAnimation((S1_unk_D_86002F58_004_000 *)companion_model, 12);
                }
                if (D_8682ED98[model_index].variant == 3) {
                    ModelAnim_SetAnimation((S1_unk_D_86002F58_004_000 *)companion_model, 11);
                }
            }
            ModelAnim_SetSpeed(companion_model, 0x20000);
            D_8682ED98[model_index].state = -1;
        } else {
            D_8682ED98[model_index].ticks = (s32)((f32)D_8682ED98[model_index].ticks + D_86808060);
            elapsed_ticks = (f32)D_8682ED98[model_index].ticks;
            // X and Z are projections of the same depth curve.
            D_8681E388[model_index].position[0] =
                ((1000.0f + D_8682ED98[model_index].horizontal_offset) -
                 ((1000.0f + (f32)D_8680804C) - elapsed_ticks * (D_86808064 * elapsed_ticks))) /
                D_8682ED98[model_index].horizontal_divisor;
            depth = (1000.0f + (f32)D_8680804C) - elapsed_ticks * (D_86808064 * elapsed_ticks);
            D_8681E388[model_index].position[2] = depth;
            D_8681E388[model_index].position[1] = depth;
            D_8681E388[model_index].position[1] *= D_8682ED98[model_index].vertical_multiplier;
            D_8681E388[model_index].position[1] += 56.0f + 7.0f * D_8682F300;
        }
    }
}

extern s32 func_87F08208(void *);
extern void Audio_FadeOutMusic(s32);
extern void StageContext_SetClearColor(s32);
extern void StageFade_StartFromTransparent(s32);
void func_868063CC(void) {
    s32 temp_v0;
    if (++D_86807CB4 >= 0x97) {
        D_86807CB4 = 0x32;
    }
    temp_v0 = func_87F08208(&D_86808558);
    switch (temp_v0) {
    case 1:
        StageContext_SetClearColor(0xFFFF);
        StageFade_StartFromTransparent(0x14);
        Fragment56_ResetMovingModels();
        D_8682F2A8 = 4;
        Audio_FadeOutMusic(0x28);
        Audio_PlayDefaultSound(0xCF0B);
        return;
    case 2:
        D_8682F2A8 = 9;
        *(s32 *)((u8 *)&D_8682F2A8 + 0x10) = 1;
        *(s32 *)((u8 *)&D_8682F2A8 + 0x8) = 0;
        StageContext_SetClearColor(0xFFFF);
        StageFade_StartFromTransparent(0xA);
        Audio_PlayCue(3);
        return;
    }
}

extern void ModelAnim_SetFrame(u8 *, s16);
extern void Model_InitDisplayObject(u8 *, s16, s16, void *);
extern void ModelRenderer_ClearDisplayObject(void *);
extern void func_86800A7C(void);
extern void Fragment56_UpdateMovingModels(void);
extern s32 D_8682CD00[];
extern s32 D_8682F2A8;

void func_8680649C(void) {
    s32 i;

    /* Fade-mode 1 intro: reset the 4 stage models (parallel arrays D_86808C68/
     * D_8681E388/D_868086C8 stride 0x168, s32 D_8682CD00, D_8682EE18 stride
     * 0x124), give each a random anim frame, then hand off to func_86800A7C,
     * start the fade and enter state D_8682F2A8 = 5. The cursors are IDO's
     * strength-reduced induction pointers from the indexed accesses; the loop
     * bound is the EE18 element count (D_8682F2A8 = D_8682EE18 + 4*0x124),
     * materialized by the IV transform. */
    if (StageContext_GetFadeMode() == 1) {
        i = 0;
        do {
            ModelRenderer_ClearDisplayObject(&D_86808C68[i]);
            ModelRenderer_ClearDisplayObject(&((u8 *)D_8681E388)[i * 0x168]);
            Model_InitDisplayObject(&D_868086C8[i], 0, -1, D_8682CD00[i]);
            D_868086C8[i].unk_0A0.r = 0xFF;
            D_868086C8[i].unk_0A0.g = 0;
            D_868086C8[i].unk_0A0.b = 0;
            *(s32 *)(&((u8 *)D_8682EE18)[i * 0x124] + 0x10) = 1;
            ModelAnim_SetAnimation(&D_868086C8[i], 1);
            ModelAnim_SetFrame(&D_868086C8[i], (s16)(guRandom() % 10));
            i++;
        } while (i != 4);
        func_86800A7C();
        StageFade_StartFromOpaque(0x14);
        func_87F00688();
        D_8682F2A8 = 5;
        return;
    }
    Fragment56_UpdateMovingModels();
}
extern s32 func_87F01A40(void);
extern void StageContext_SetClearColor(s32);
extern void StageFade_StartFromTransparent(s32);
void func_8680660C(void) {
    s32 temp_v0;
    *(s32 *)((u8 *)&D_8682F2A8 + 0xC) = 1;
    temp_v0 = func_87F01A40();
    switch (temp_v0) {
    case 0:
    case 2:
        *(s32 *)((u8 *)&D_8682F2A8 + 0xC) = 0;
        return;
    case 3:
        *(s32 *)((u8 *)&D_8682F2A8 + 0x8) = 0;
        *(s32 *)((u8 *)&D_8682F2A8 + 0x0) = 9;
        *(s32 *)((u8 *)&D_8682F2A8 + 0x10) = 3;
        StageContext_SetClearColor(0xFFFF);
        StageFade_StartFromTransparent(0xA);
        return;
    case 4:
        *(s32 *)((u8 *)&D_8682F2A8 + 0x8) = 1;
        *(s32 *)((u8 *)&D_8682F2A8 + 0x0) = 9;
        *(s32 *)((u8 *)&D_8682F2A8 + 0x10) = 3;
        StageContext_SetClearColor(0xFFFF);
        StageFade_StartFromTransparent(0xA);
        return;
    }
}

void func_868066B8(void) {
    if (D_8682F2B4 != 1) {
        if (func_87F006AC() == 1) {
            Audio_PlayDefaultSound(0x7F03);
        }
        if (func_87F006AC() == 2) {
            D_8682F2A8 = 2;
            Audio_PlayDefaultSound(0x7F04);
        }
    }
}

extern s32 D_86807C4C;
extern f32 D_86807C50;
extern f32 D_86807C54;
extern s32 D_86807C78;
extern f32 D_8682F2FC;
extern f32 D_8682F304;
extern void func_86800508(void);
void Fragment56_UpdateModelGridTransforms() {
    s32 row;
    s32 column;
    u8 *model;
    u8 *grid_model;
    f32 height;
    D_8682F2FC = (D_86807C54 / 0.17f) * (D_86807C50 / 0.17f);
    D_8682F304 = D_8682F2FC * 7.0 + D_86807C4C;
    height = D_86807C4C;
    for (row = 0; row < 4; row++) {
        model =&D_868086C8[row];
        *(f32 *)(model + 0x30) = *(f32 *)(model + 0x34) = *(f32 *)(model + 0x38) = D_86807C50;
        *(f32 *)(model + 0x28) = height;
        *(f32 *)(model + 0x24) = (row * 16 - 24) * D_8682F2FC;
        for (column = 0; column < 20; column++) {
            grid_model = ((u8 *)D_86817308) + row * 0x1C20 + column * 0x168;
            *(f32 *)(grid_model + 0x30) = *(f32 *)(grid_model + 0x34) = *(f32 *)(grid_model + 0x38) = D_86807C50;
        }
    }
    D_8681E928[0].unk_024.y = D_8682F304;
    D_8681E928[1].unk_024.y = D_8682F304 - D_86807C78;
    func_86800508();
}




void func_8680686C(arg0)
s32 arg0;
{
    s32 var_a1;
    s32 temp_t3;
    s32 temp_t8;
    s32 temp_v0;

    temp_v0 = *(u16 *)((u8 *)D_80087200 + 8);
    var_a1 = 0;
    if (temp_v0 & 0x400) {
        if (++*(s32 *)((u8 *)&D_8682F2A8 + 0x14) >= 0xE) {
            *(s32 *)((u8 *)&D_8682F2A8 + 0x14) = 0xD;
        }
    } else if (temp_v0 & 0x800) {
        if (--*(s32 *)((u8 *)&D_8682F2A8 + 0x14) <= 0) {
            *(s32 *)((u8 *)&D_8682F2A8 + 0x14) = 1;
        }
    } else if ((temp_v0 & 0x100) || (arg0 = *(u16 *)((u8 *)D_80087200 + 6), (arg0 & 1) != 0)) {
        var_a1 = 1;
        switch (*(s32 *)((u8 *)&D_8682F2A8 + 0x14)) {
        case 1:
            D_86807CB0 += 10.0f;
            break;
        case 2:
            D_86807C60 += 0.1;
            break;
        case 3:
            if (++D_86807C6C >= 0x64) {
                D_86807C6C = 0x64;
            }
            break;
        case 4:
            D_86807C54 += 0.1;
            break;
        case 5:
            if (++D_86807C70 >= 0x65) {
                D_86807C70 = 0x64;
            }
            break;
        case 6:
            D_86807CB8 += 1;
            break;
        case 7:
            D_86807CBC += 1;
            break;
        case 8:
            D_86807C78 += 1;
            break;
        case 9:
            D_86807C80 = 0;
            break;
        case 10:
            D_86807C88 = 0;
            break;
        case 11:
            D_86807C98 += 0.1;
            break;
        case 12:
            D_86807C4C += 1;
            break;
        case 13:
            D_86807CA8 += 1;
            break;
        }
    } else if ((temp_v0 & 0x200) || (arg0 & 2)) {
        var_a1 = 1;
        switch (*(s32 *)((u8 *)&D_8682F2A8 + 0x14)) {
        case 1:
            D_86807CB0 -= 10.0f;
            break;
        case 2:
            D_86807C60 -= 0.1;
            if (D_86807C60 < 0.1) {
                D_86807C60 = 0.1f;
            }
            break;
        case 3:
            if (--D_86807C6C <= 0) {
                D_86807C6C = 0;
            }
            break;
        case 4:
            D_86807C54 -= 0.1;
            if (D_86807C54 < 1.0f) {
                D_86807C54 = 1.0f;
            }
            break;
        case 5:
            if (--D_86807C70 < 0) {
                D_86807C70 = 0;
            }
            break;
        case 6:
            D_86807CB8 -= 1;
            break;
        case 7:
            D_86807CBC -= 1;
            break;
        case 8:
            if (--D_86807C78 < 0) {
                D_86807C78 = 0;
            }
        case 9:
            D_86807C80 = 1;
            break;
        case 10:
            D_86807C88 = 1;
            break;
        case 11:
            D_86807C98 -= 0.1;
            if (D_86807C98 < 0.0f) {
                D_86807C98 = 0.0f;
            }
            break;
        case 12:
            D_86807C4C -= 1;
            break;
        case 13:
            D_86807CA8 -= 1;
            break;
        }
    }
    if (var_a1 != 0) {
        Fragment56_UpdateModelGridTransforms(arg0, var_a1);
    }
}

extern s32 D_8680806C;
extern void ModelAnim_SetEventFrame(u8 *, s16);
extern s32 ModelAnim_SetEventTrack(void *, s32);
extern void func_8680422C(s32);
extern void Fragment56_UpdateBallisticModels(s32);
extern void ModelAnim_SetFrame(u8 *, s16);
extern void ModelRenderer_ClearDisplayObject(void *);
void Fragment56_UpdateModelAnimations(void) {
    struct AnimState {
        u8 before_state[0x10];
        s32 state;
        u8 before_ticks[0x34];
        s32 ticks;
        u8 tail[0xD8];
    };
    struct AnimState *state;
    u8 *node;
    s32 model_index;
    s32 effect_index;
    for (state = (struct AnimState *)((u8 *)D_8682EE18), node = D_868086C8, model_index = 0; model_index < 4; model_index++, state++, node += 0x168) {
        state->ticks++;
        if (ModelAnim_IsFinished((S1_unk_D_86002F58_004_000 *)node)) {
            if (state->state == 15) {
                state->ticks = 49;
                ModelAnim_SetEventFrame(node, 49);
                ModelAnim_SetFrame(node, 49);
                ModelAnim_SetEventTrack(node, 1);
            }
            if (state->state == 14) {
                ModelAnim_SetAnimation(node, 14);
                ModelAnim_SetFrame(node, 14);
                state->ticks = 14;
                node[0x1D] = 255;
            }
        }
        if (state->state == 14) {
            if (D_8680806C == (*(s32 *)(node + 0x48) >> 16)) {
                Audio_PlayObjectSound(0x7F00, (u8)model_index);
                for (effect_index = 0; effect_index < 40; effect_index++) {
                    ModelRenderer_ClearDisplayObject(((u8 *)D_8681EBF8) + model_index * 0x3840 + effect_index * 0x168);
                }
                func_8680422C(model_index);
            }
            Fragment56_UpdateBallisticModels(model_index);
            if (state->ticks >= 70) {
                ModelAnim_SetAnimation(node, 14);
                ModelAnim_SetFrame(node, 14);
                node[0x1D] = 255;
                state->ticks = 14;
            }
        }
    }
}

/* mkdraft:func_86806E94 begin */


s32 func_86806E94(s32 arg0) {
    static s32 timer = 0;
    if (D_86808590->unk_2180 == 4 && func_87F0C6F4(D_86808630) != 0) {
        D_8682F2A8 = 13;
        D_8682F2B0 = 3;
    }
    if (func_87F00930() == 0 && D_8682F2A8 != 8) {
        func_87F006BC();
    }
    // IDO 7.1 emits switch bodies in source order, so the cases are written in
    // the order retail's .text lays them out (0, 3, 4, 5, 7, 2, 1, 6, 12, 11,
    // 8, 9), not numerically; numeric order diff score 7530.
    switch (D_8682F2A8) {
    case 0:
        func_86805D50();
        break;
    case 3:
        func_868063CC();
        break;
    case 4:
        func_8680649C();
        break;
    case 5:
        func_8680660C();
        func_868066B8();
        break;
    case 7:
        func_81900214(D_8682F308);
        Fragment56_UpdateModelAnimations();
        if (Fragment64_UpdateBounceAndConfirm(D_868084F0) != 0) {
            if (D_86808590->unk_2180 == 1) {
                D_8682F2B0 = 2;
                D_8682F2A8 = 9;
                D_8682F2B8 = 0;
                StageContext_SetClearColor(0xFFFF);
                StageFade_StartFromTransparent(10);
            } else {
                func_87F02328();
                D_8682F2A8 = 6;
            }
        }
        break;
    case 2:
        func_8680660C();
        if (D_8682F2B4 == 0) {
            timer++;
        }
        if (timer >= 31) {
            Audio_PlayMusic(45);
            D_8682F2A8 = 1;
            timer = 0;
        }
        break;
    case 1:
        func_8680660C();
        Fragment56_UpdatePoolCompletion();
        break;
    case 6:
        Fragment56_UpdateModelAnimations();
        func_86805C88();
        break;
    case 12:
        if (StageContext_GetFadeMode() == 1) {
            Fragment56_InitModelGroups();
            D_8682F2A8 = 11;
            StageFade_StartFromOpaque(10);
        }
        break;
    case 11:
        D_8682F2A8 = 0;
        break;
    case 8:
        func_8680686C();
        break;
    case 9:
        if (StageContext_GetFadeMode() == 1) {
            D_8682F2A8 = 13;
        }
        break;
    }
    func_87F0D5B8(D_86808598);
    // FAKE: the copy leaves D_8682F2A8's address in $v1 (value to $v0);
    // `return D_8682F2A8;` puts the address in $v0 and diff scores 40. Both
    // forms return the same value.
    {
        s32 r;
        r = D_8682F2A8;
        return r;
    }
}
/* mkdraft:func_86806E94 end */

extern s32 func_86806E94(s32);
extern void ModelAnim_SetFrame(u8 *, s16);
extern void Model_InitDisplayObject(u8 *, s16, s16, void *);
extern void ModelRenderer_ClearDisplayObject(void *);
extern void func_86800A7C(void);
extern void func_86803ED8(void);
extern s32 D_8682CD00[];
extern s32 D_8682F2A8;
void Fragment56_RunSceneLoop(void) {
    s32 i;
    if (*((u8 *)D_86808590 + US_JP(0x2180, 0x2018)) == 4) {
        func_86800A7C();
        i = 0;
        do {
            ModelRenderer_ClearDisplayObject(&D_86808C68[i]);
            ModelRenderer_ClearDisplayObject(&((u8 *)D_8681E388)[i * 0x168]);
            Model_InitDisplayObject(&D_868086C8[i], 0, -1, (void *)D_8682CD00[i]);
            *(s32 *)(&((u8 *)D_8682EE18)[i * 0x124] + 0x10) = 1;
            ModelAnim_SetAnimation(&D_868086C8[i], 1);
            ModelAnim_SetFrame(&D_868086C8[i], (s16)(guRandom() % 10));
            i++;
        } while (i != 4);
    }
    StageLoader_RunFrames(2);
    StageFade_StartFromOpaque(10);
    do {
        Game_ReadInputs();
        func_86803ED8();
    } while (func_86806E94(D_8682F2A8) != 13);
}

extern void Audio_HandleEngineCommand(u16);
extern s32 StageContext_Allocate(s32,s32,s32,s32,s32,s32);
extern s32 func_87F08E3C(s32,s32);
extern void func_87F06EAC(s32,s32 *,void *);
extern void func_87F00030(void);
extern void func_87F01F34(void *);
extern void StageContext_Activate(s32);
extern void StageContext_Deactivate(void);
extern void func_80047610(void);
extern void func_8004C398(void);
extern void func_87F0F480(void *);
extern u8 D_1000000;
extern u8 D_446E30[];
extern u8 D_447D00[];
s32 func_8680729C(s32 arg0, void *arg1) {
    s32 sp24;
    if (Display_GetRefreshRate() == 0x3C) { D_86807CC4 = 0x1E; D_86807CC8 = 1.0f; }
    else { D_86807CC4 = 0x19; D_86807CC8 = 1.4f; }
    D_86808590 = arg1;
    if (D_86808590->unk_2180 == 4) Audio_HandleEngineCommand(0xFFF);
    main_pool_push_state(0x4D523034);
    Gfx_InitDisplayListBuffers(0x20000, 0);
    sp24 = StageContext_Allocate(0, 1, 3, 1, 2, 1);
    ResourceManager_Init(0x127);
    ResourceManager_LoadTextureFile(0xE3); ResourceManager_LoadTextureFile(0x1B2); ResourceManager_LoadTextureFile(0x1AD); ResourceManager_LoadTextureFile(0x194); ResourceManager_LoadTextureFile(0x98);
    D_86808640 = func_87F08E3C(ResourceManager_GetTexture(0xE3, 0), 0xF000000);
    D_8680863C = func_87F08E3C(ResourceManager_GetTexture(0x98, 0), 0xF000000);
    D_868086C0[0] = ResourceManager_LoadImage(0x13);
    func_87F06EAC(0x6E, &D_86808558, D_86808590);
    Font_Init((D_86808560 | 5) | D_86808510, 0);
    Asset_LoadToSegment((((u32)&D_1000000 & 0x0F000000) >> 24), &D_446E30, D_447D00, 0);
    func_87F00030(); func_87F01F34(D_86808590); func_86802740(); StageContext_Activate(sp24); Fragment56_RunSceneLoop();
    StageContext_Deactivate(); func_80047610(); func_8004C398(); Gfx_FreeDisplayListBuffers();
    main_pool_pop_state(0x4D523034); func_87F0F480(D_86808590); Audio_HandleEngineCommand(0xFFE);
    return D_8682F2B0;
}
