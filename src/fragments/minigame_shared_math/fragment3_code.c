#include "global.h"
#include "fragment3.h"
#include "44E70.h"
#include "47580.h"
#include "56F90.h"
#include "8470.h"
#include "audio_cue_dispatch.h"
#include "4CC20.h"


s32 func_8004C4B0(s32 value);
void fragment3_main(void *arg0) {
    (*(s32 *)((u8 *)(arg0) + (0))) = 0;
    (*(s32 *)((u8 *)(arg0) + (4))) = 0;
    (*(s32 *)((u8 *)(arg0) + (8))) = -1;
    (*(s32 *)((u8 *)(arg0) + (0xC))) = 4;
    (*(s32 *)((u8 *)(arg0) + (0x10))) = 0;
    (*(s32 *)((u8 *)(arg0) + (0x14))) = 0;
    (*(s32 *)((u8 *)(arg0) + (0x18))) = 0;
    ResourceManager_LoadTextureFile(0x1C0);
    ResourceManager_LoadTextureFile(0x15D);
    func_8004C4B0(0x27);
}

/* mkdraft:func_81A00074 begin */
extern s32 GbTower_PollPortState(s32);
extern s32 GbSave_CommitAll(s32);

// Per-frame update of the Transfer Pak save handshake behind the fragment's message box, the same
// state machine as func_88103DC8: field 0 is the state, 4 its countdown, 8 the result index,
// 0xC the port copy of arg1 and 0x14 the message box visibility that func_81A0022C reads.
// Field 0x10 gates the whole body until its counter reaches 3, and 0x14 stays set only while no
// transfer completed this frame. State 0 starts a save flush with GbSave_CommitAll: a set result
// means the flush finished without a pak (sound 0x11, result -1), otherwise state 1 waits on
// GbTower_PollPortState to pick the result index. State 2 counts field 4 down, sounding 0x14A at 1 and
// returning to state 0 at or below 0. GbTower_CheckPakRemoved runs once the state is 0 again, and
// GbTower_PollPortState is re-read after a started flush to refine the index it reported.
//@{src/fragments/30/fragment30_170D70.c}


s32 func_81A00074(void *arg0, s32 arg1) {
    s32 result = 0;
    s32 status;

    *(s32 *)((u8 *)arg0 + 0x14) = 1;
    if ((*(s32 *)((u8 *)arg0 + 0x10))++ < 3) {
        return 0;
    }
    if (*(s32 *)((u8 *)arg0 + 0) == 1) {
        status = GbTower_PollPortState(arg1);
        switch (status) {
        case 1:
            *(s32 *)((u8 *)arg0 + 8) = 1;
            break;
        case 3:
            *(s32 *)((u8 *)arg0 + 8) = 3;
            break;
        case 2:
            *(s32 *)((u8 *)arg0 + 0) = 2;
            *(s32 *)((u8 *)arg0 + 4) = 3;
            *(s32 *)((u8 *)arg0 + 8) = 0;
            break;
        }
    }
    if (*(s32 *)((u8 *)arg0 + 0) == 2) {
        if (--(*(s32 *)((u8 *)arg0 + 4)) == 1) {
            Audio_PlayCue(0x14A);
        } else if (*(s32 *)((u8 *)arg0 + 4) <= 0) {
            *(s32 *)((u8 *)arg0 + 0) = 0;
            *(s32 *)((u8 *)arg0 + 4) = 0;
        }
    }
    if (*(s32 *)((u8 *)arg0 + 0) == 0) {
        result = GbSave_CommitAll(arg1);
        if (result != 0) {
            Audio_PlayCue(0x11);
            *(s32 *)((u8 *)arg0 + 8) = -1;
        } else {
            Audio_PlayCue(5);
            *(s32 *)((u8 *)arg0 + 0) = 1;
            *(s32 *)((u8 *)arg0 + 8) = 2;
            status = GbTower_PollPortState(arg1);
            switch (status) {
            case 1:
                *(s32 *)((u8 *)arg0 + 8) = 1;
                break;
            case 3:
                *(s32 *)((u8 *)arg0 + 8) = 3;
                break;
            }
        }
        GbTower_CheckPakRemoved(arg1, 0);
    }
    *(s32 *)((u8 *)arg0 + 0xC) = arg1;
    if (result != 0) {
        *(s32 *)((u8 *)arg0 + 0x14) = 0;
    }
    return result;
}
/* mkdraft:func_81A00074 end */

extern void GfxImage_FillRectangle(Gfx **, s32, s32, s32, s32, s32);
extern s32 func_8004C594(s32, s32);

// Draws the fragment's message box: a filled rectangle (GfxImage_FillRectangle) framed by func_81A005FC,
// sized by whether field 0x8 is -1, then the strings of text group 39 centered at x = 320 (high
// resolution) or 160 through Font_DrawAlignedText mode 1. Field 0x8 = -1 draws string 9 only; 0, 2 and 3
// draw string 9, the Text_FormatString result or string 11 on the first line, and every value other
// than -1 and 0 adds string 12 on the second line. Field 0x14 = 0 draws nothing, and field 0x18
// (set by func_81A005F0) hides the box while field 0x8 is -1.
void func_81A0022C(void *arg0) {
    s32 pad; // FAKE: unused slot above the locals; diff score 279 without it.
    s32 x;
    s32 y;
    s32 width;
    s32 height;
    s32 textX;
    s32 lineY[4];
    char buf[128];
    char *lines[4];

    if (*(s32 *)((u8 *)arg0 + 0x14) == 0) {
        return;
    }
    if (*(s32 *)((u8 *)arg0 + 8) == -1 && *(s32 *)((u8 *)arg0 + 0x18) != 0) {
        return;
    }
    if (StageContext_IsHighResolution()) {
        if (*(s32 *)((u8 *)arg0 + 8) == -1) {
            width = US_JP(220, 160);
            height = 26;
            x = US_JP(210, 240);
            y = 227;
        } else {
            width = US_JP(440, 320);
            height = US_JP(154, 180);
            x = US_JP(100, 160);
            y = US_JP(163, 150);
        }
        GfxImage_FillRectangle(&D_800D0510, x - 16, y - 16, width + 32, height + 32, 0x6001);
        gSPDisplayList(D_800D0510++, D_80094E38);
        func_81A005FC(x - 22, y - 22, width + 44, height + 44);
        gSPDisplayList(D_800D0510++, D_80094F50);
    } else {
        if (*(s32 *)((u8 *)arg0 + 8) == -1) {
            width = US_JP(110, 80);
            height = 12;
            x = US_JP(105, 120);
            y = 114;
        } else {
            width = US_JP(220, 160);
            height = US_JP(77, 90);
            x = US_JP(50, 80);
            y = US_JP(82, 75);
        }
        GfxImage_FillRectangle(&D_800D0510, x - 8, y - 8, width + 16, height + 16, 0x6001);
        gSPDisplayList(D_800D0510++, D_80094E38);
        func_81A005FC(x - 11, y - 11, width + 22, height + 22);
        gSPDisplayList(D_800D0510++, D_80094F50);
    }
    func_8004C594(1, *(s32 *)((u8 *)arg0 + 0xC) + 1);
    lines[0] = Text_GetString(39, 9);
    lines[1] = Text_FormatString(buf, 128, 39, 10);
    lines[2] = Text_GetString(39, 11);
    lines[3] = Text_GetString(39, 12);
    Font_ResetDrawState();
    if (StageContext_IsHighResolution()) {
        Font_SetActive(8, 0);
        Font_SetLineHeight(26);
        textX = 320;
        lineY[0] = lineY[1] = lineY[2] = US_JP(y + 8, y);
        lineY[3] = y + US_JP(52, 78);
    } else {
        Font_SetActive(1, 0);
        Font_SetLineHeight(13);
        textX = 160;
        lineY[0] = lineY[1] = lineY[2] = US_JP(y + 4, y);
        lineY[3] = y + US_JP(26, 39);
    }
    if (*(s32 *)((u8 *)arg0 + 8) == -1) {
        Font_DrawAlignedText(textX, lineY[0], 1, lines[0]);
    } else {
        switch (*(s32 *)((u8 *)arg0 + 8)) {
            case 0:
                Font_DrawAlignedText(textX, lineY[0], 1, lines[0]);
                break;
            case 2:
                Font_DrawAlignedText(textX, lineY[1], 1, lines[1]);
                break;
            case 3:
                Font_DrawAlignedText(textX, lineY[2], 1, lines[2]);
                break;
        }
        if (*(s32 *)((u8 *)arg0 + 8) != 0) {
            Font_DrawAlignedText(textX, lineY[3], 1, lines[3]);
        }
    }
    Font_EndDraw();
}


void func_81A005F0(u8 *arg0) {
    *(s32 *)(arg0 + 0x18) = 1;
}


// Close to func_8260B8CC (fragment20); draws resource 349 in high resolution and 448 otherwise,
// returns early when ResourceManager_GetTexture finds no resource or height is not positive, and passes the
// resource to Texture_LoadBlock before drawing.
void func_81A005FC(s32 x, s32 y, s32 width, s32 height) {
    s32 resource;
    s32 tile_width;
    s32 tile_height;

    if (StageContext_IsHighResolution()) {
        resource = ResourceManager_GetTexture(349, 0);
    } else {
        resource = ResourceManager_GetTexture(448, 0);
    }
    if (resource != 0 && height > 0) {
        tile_width = ((u16 *)resource)[0] / 4;
        tile_height = ((u16 *)resource)[1];
        Texture_LoadBlock((u8 *)resource);
        GfxRect_DrawTextured(x, y, tile_width, tile_height, 0, 0, 1024, 1024, 0);
        GfxRect_DrawTextured(x + tile_width, y, width - tile_width * 2, tile_height,
                             tile_width << 5, 0, 0, 1024, 0);
        GfxRect_DrawTextured(x + width - tile_width, y, tile_width, tile_height,
                             tile_width << 5, 0, 1024, 1024, 0);
        GfxRect_DrawTextured(x, y + tile_height, tile_width, height - tile_height * 2,
                             (tile_width * 2) << 5, 0, 1024, 0, 0);
        GfxRect_DrawTextured(x, y + height - tile_height, tile_width, tile_height,
                             (tile_width * 2) << 5, 0, 1024, 1024, 0);
        GfxRect_DrawTextured(x + tile_width, y + height - tile_height,
                             width - tile_width * 2, tile_height,
                             (tile_width * 3) << 5, 0, 0, 1024, 0);
        GfxRect_DrawTextured(x + width - tile_width, y + height - tile_height,
                             tile_width, tile_height, (tile_width * 3) << 5, 0, 1024, 1024, 0);
        GfxRect_DrawTextured(x + width - tile_width, y + tile_height,
                             tile_width, height - tile_height * 2,
                             (tile_width * 3) << 5, 0, 1024, 0, 0);
    }
}
