#ifndef _FRAGMENT17_H_
#define _FRAGMENT17_H_

#include "global.h"
#include "geo.h"

typedef struct Fragment17AnimKeys {
    /* 0x0 */ s16 unk_0;
    /* 0x2 */ s16 count;
    /* 0x4 */ s16 *keys;
} Fragment17AnimKeys; // size = 0x8

typedef struct Fragment17SlideState {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 *unk_08;
    /* 0x0C */ u8 *unk_0C;
    /* 0x10 */ u8 *unk_10;
    /* 0x14 */ u8 *unk_14;
    /* 0x18 */ u8 *unk_18;
    /* 0x1C */ void *unk_1C;
    /* 0x20 */ void *unk_20;
    /* 0x24 */ s16 unk_24;
} Fragment17SlideState;

typedef struct F822006CC_Particle {
    s16 unk0;
    s16 unk2;
    f32 unk4;
    s16 unk8;
    s16 unkA;
} F822006CC_Particle;

typedef struct Func82201460Record {
    s16 active;
    s16 unk02;
    u16 flags;
    s16 unk06;
    s16 unk08;
    s16 unk0A;
    s32 unk0C;
    f32 unk10;
    f32 unk14;
    s16 x;
    s16 y;
    s16 dx;
    s16 dy;
} Func82201460Record;

typedef struct Func822011ACSprite {
    u16 width;
    u16 height;
    u8 format;
    u8 size;
} Func822011ACSprite;

typedef struct F822015B4_Entry {
    /* 0x00 */ u8 unk_00; // func_8005D8CC(port)
    /* 0x01 */ u8 unk_01; // func_8005D92C(port)
    /* 0x02 */ u8 unk_02; // func_8005D948(port)
    /* 0x03 */ u8 unk_03; // func_8005DDD4(port)
    /* 0x04 */ u8 connected; // bit `port` of func_800060E8's controller bits
    /* 0x05 */ u8 status; // func_82201518(entry)
    /* 0x06 */ u16 unk_06; // first halfword of func_8005D9E0's buffer
    /* 0x08 */ s8 name[12]; // string after it
} F822015B4_Entry;

typedef struct { u8 pad[4]; } F82201960_Blob;

typedef struct { s16 x; s16 y; s16 w; s16 h; } F82201C70_Rect;

typedef struct { s16 mode; s16 flags; F82201C70_Rect current; F82201C70_Rect saved; s16 k0; s16 k1; s16 k2; s16 k3; Vec2s currentPair; Vec2s savedPair; s16 z0; s16 z1; } F82201C70_State;

typedef struct { u8 pad00[8]; F82201C70_Rect rect; u8 pad10[0x18]; Vec2s pair; } F82201C70_Input;

typedef struct { Vec2s origin; s16 w; s16 h; } F82201C70_NestedRect;

typedef struct { s16 mode; s16 flags; F82201C70_NestedRect current; F82201C70_NestedRect saved; s16 k0; s16 k1; s16 k2; s16 k3; Vec2s currentPair; Vec2s savedPair; s16 z0; s16 z1; } F82201C70_NestedState;

typedef struct { u8 c[4]; } F17ColorWord2E0C;

typedef struct F82202FC8_Record { u8 pad0[5]; u8 type; u8 pad6[2]; u8 payload[12]; } F82202FC8_Record;

typedef struct { s16 f0; s16 f2; } E368;

typedef struct { u8 pad[0x36]; s16 f36; s16 f38; s16 f3A; } E378;

typedef struct F17TransitionState {
    s16 state;
    s16 unk_02;
} F17TransitionState;

typedef struct { s16 a; s16 b; } Pair16_b2;

typedef struct { s32 unk_0; } unk_func_82205E04_word;

typedef union unk_func_822061A8_color {
    u32 word;
    struct {
        u8 r;
        u8 g;
        u8 b;
        u8 a;
    } rgba;
} unk_func_822061A8_color;

typedef struct F17SceneHeader {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ u16 flags; // bit 0 is tested by func_82205F2C and func_82208518
    /* 0x04 */ s16 unk_04;
    /* 0x08 */ void *unk_08;
} F17SceneHeader; // size = 0xC

typedef struct F17ScenePair {
    /* 0x00 */ s32 unk_00; // D_8220EB90, tested by func_822067C4
    /* 0x04 */ s32 unk_04;
} F17ScenePair; // size = 0x8

typedef struct F17FadeClipRectangle {
    s16 x;
    s16 y;
    s16 width;
    s16 height;
} F17FadeClipRectangle;

typedef struct F17FadeClipBuffer {
    s16 count;
    F17FadeClipRectangle rectangles[100];
} F17FadeClipBuffer;

typedef struct F17FadeRenderState {
    s32 resource;
    s16 alpha;
    s16 timer;
    s16 countdown;
    s16 active_buffer;
    F17FadeClipBuffer buffers[2];
} F17FadeRenderState;

typedef struct Fragment17ChoiceEntry {
    s32 enabled;
    u8 unk_04[24];
} Fragment17ChoiceEntry;

typedef struct Fragment17TextureHeader {
    u16 width;
    u16 height;
    u8 format;
    u8 size;
    u8 unk_06[2];
} Fragment17TextureHeader;

typedef struct Fragment17TextureRecord {
    u8 model[360];
    void *layout;
    Fragment17TextureHeader *texture;
    s16 tile_count;
    s16 tile_height;
} Fragment17TextureRecord;

typedef s32 (*Fragment17NodeCallback)(s32, void *);

typedef struct unk_func_8220AC64_pair { s16 unk_00; s16 unk_02; } unk_func_8220AC64_pair;

typedef struct Fragment17TransitionModelRecord {
    u8 model[360];
    void *layout;
    u8 unk_16C[4];
} Fragment17TransitionModelRecord;

typedef struct {
    f32 unk00;
    f32 unk04;
    f32 unk08;
    f32 unk0C;
    f32 unk10;
    f32 unk14;
} Unk18;

typedef struct Fragment17SpriteSlot {
    f32 center_x;
    f32 center_y;
    f32 scale_x;
    f32 scale_y;
    u32 unk_10;
    u32 unk_14;
} Fragment17SpriteSlot;

typedef struct F17OverlayHeader {
    /* 0x00 */ s16 state;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 x;
    /* 0x06 */ s16 y;
} F17OverlayHeader; // size = 0x8

typedef struct F17State10C32 {
    s16 state;
    s16 unk_02;
    s16 unk_04;
} F17State10C32;

typedef struct Fragment17Slot {
    s16 state;
    s16 counter;
    s16 unk_04;
    s16 unk_06;
    s32 resource;
    s16 unk_0C;
    s16 unk_0E;
    f32 unk_10;
    f32 unk_14;
} Fragment17Slot;

typedef struct Fragment17SlotPool {
    u32 unk_00;
    Fragment17Slot slots[8];
} Fragment17SlotPool;

typedef struct Fragment17SlotFrame {
    s16 resource_id;
    s16 unk_02;
    f32 unk_04;
    f32 unk_08;
} Fragment17SlotFrame;

typedef struct Fragment17Panel {
    s16 mode;
    s16 state;
    s16 counter;
    Vec2s pair_06;
    Vec2s pair_0A;
    Vec2s pair_0E;
    Vec2s pair_12;
} Fragment17Panel;

typedef struct Fragment17MenuPrefix {
    s16 enabled;
    s16 state;
    s16 counter;
    s16 selected_panel;
    s16 result;
    s16 selection;
    s16 secondary_selection;
} Fragment17MenuPrefix;

/* Function prototypes */
s32 func_82200020(s32 arg0, void *arg1);
s32 func_822000F0(s32 arg0, void *arg1);
s32 func_82200374(void);
void func_822003EC(u32 arg0, s32 arg1);
s32 func_82200600(u8 *arg0, u16 arg1);
s32 func_82200694(void *arg0);
void func_822006CC(F822006CC_Particle *arg0, s32 arg1, s32 arg2);
void func_822007D8(u8 *arg0);
void func_82200C3C(u8* arg0);
s32 func_82200C60(void);
void func_82200CB4(void);
s32 func_82200CEC(s32 a0);
void func_82200D8C(u8 *arg0, u8 arg1);
void func_822011AC(s32 arg0, s32 arg1, f32 arg2, s32 arg3, s32 arg4);
void func_82201460(Func82201460Record *arg0);
void func_822014FC(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_82201518(u8 *arg0);
s32 func_8220158C(void *arg0);
s32 func_822015B4(void);
void func_822017B0(u8* arg0);
s32 func_82201834(s16 *arg0);
void func_82201960(u8 *arg0);
void func_82201AE0(u8 *arg0);
s32 func_82201C14(void);
void func_82201C70(F82201C70_State *arg0, F82201C70_Input *arg1);
s32 func_82201D08(void *arg0);
s32 func_82201D30(u8 *arg0);
s32 func_82202628(s32 arg0);
s32 func_8220268C(s32 arg0, s32 arg1);
s32 func_82202BE4(s32 arg0, F82201C70_Input *arg1);
void func_822037E4(void);
void func_82203A84(void);
s32 func_82203A98(void);
s32 func_82203B3C(void);
void func_82203B98(void);
void func_82203E40(void);
void func_8220402C(void);
void func_822040A0(s16 *arg0);
void func_82204148(void);
void func_82204444(void);
void func_82204488(s16 *arg0);
void func_82204744(void);
s32 func_82204780(s32 arg0, s32 arg1);
s32 func_822047BC(s32 arg0, s32 arg1);
void func_82204804(s32 arg0);
s32 Fragment17_OptionColorCallback(s32 mode, void *node);
s32 func_82205F2C(s32 arg0, u8 *arg1);
s32 func_82206124(s32 arg0, void *arg1);
s32 func_82206400(s32 arg0, void *arg1);
void func_822067C4(s32 arg0, void *arg1);
void func_82206804(s32 arg0);
void Fragment17_InitFadeState(void);
s32 func_82206950(void);
s32 func_82206B64(s32 arg0);
s32 func_82206EB8(s32 mode, S1_unk_D_86002F58_004_000 *node);
s32 func_822072D0(s32 mode, S1_GraphNode *node);
s32 func_82207414(s32 mode, S1_unk_D_86002F58_004_000 *node);
s32 func_822075D0(s32 mode, S1_GraphNode *node);
void func_82208518(void);
s32 func_822085EC(void);
s32 func_82208678(void);
s32 func_822088FC(void);
s32 func_822089C0(void);
s32 func_82208A1C(s32 arg0);
void func_82208DCC(void);
s32 func_82208EB0(void *arg0);
void func_82209000(s32 arg0);
f32 func_822091E0(f32 arg0);
void func_822091F0(void);
void func_82209360(void);
void func_822094C4(void);
void func_8220980C(void);
void func_82209974(void);
void func_82209BA4(void);
void func_82209E90(void);
s32 func_82209EA8(void);
s32 func_82209F50(void *arg0);
s32 func_8220A098(void *arg0);
s32 func_8220A154(s32 arg0, S1_unk_D_86002F58_004_000 *arg1);
s32 func_8220A5BC(s32 arg0, s32 arg1);
s32 func_8220AA08(s32 arg0, s32 arg1);
s32 func_8220AC38(void);
s32 func_8220AC64(void);
void func_8220ACF4(void);
s32 func_8220AD04(void);
s32 func_8220AD10(void);
void func_8220AD1C(s16 *arg0);
s32 func_8220AE10(void);
void func_8220AE30(s16 *arg0);
void func_8220B770(void);
void func_8220B850(Fragment17Slot *slot);
void func_8220B900(void);
void func_8220B930(void);
s32 func_8220BC40(void);
void func_8220BD00(void *arg0, s32 mode);
void func_8220BD90(s16 *arg0);
void func_8220BDAC(void *arg0);
void func_8220BE84(s16 *arg0);
void func_8220BE94(void *arg0);
void func_8220C030(void *arg0);
void func_8220C08C(void *arg0);
void func_8220C1C4(void *arg0);
void func_8220C340(void);
void func_8220C42C(u8 *arg0, u8 *arg1, s16 *arg2);
void func_8220C470(Fragment17Panel *panel);
void func_8220CB34(s32 x, s32 y, s32 width, s32 height);
void func_8220CE10(Fragment17Panel *panel);
s32 func_8220D630(void);
s32 func_8220D670(void);
s32 func_8220D67C(void);
s32 func_8220D6AC(void);


void func_82200184(s32 *arg0, s32 arg1);
void func_82200918(void *arg0, u16 arg1);
void func_82200D28(void *arg0, s32 arg1);
s32 func_82200E04(struct Func82201460Record *arg0, s32 x, s32 y, u8 kind, s32 arg4);
void func_822014D8(void);
void Fragment17_ResetAnimationEntries(s32 inactive);
void func_82201B70(void);
s32 func_82201EB4(s32 arg0, u8 *arg1);
void func_82201FBC(s32 x0, s32 y0, s32 x1, s32 y1);
s32 func_822023D8(s32 arg0, u8 *arg1);
s32 func_82202534(s32 arg0, u8 *arg1);
s32 func_82202718(s32 arg0, u8 *arg1);
s32 func_82202A84(s32 arg0, u8 *arg1);
s32 func_82202B80(s32 arg0, u8 *arg1);
s32 func_82202E0C(s32 arg0, u8 *arg1);
s32 func_82202FC8(s32 arg0, u8 *arg1);
s32 func_822030BC(s32 arg0, u8 *arg1);
s32 func_822031D0(s32 arg0, u8 *arg1);
s32 func_82203210(s32 arg0, u8 *arg1);
s32 func_8220336C(s32 arg0, s32 arg1);
void func_822039C8(void);
void func_82204430(s32 arg0);
s32 func_82205A14(s32 arg0, void *arg1);
s32 func_82205A48(s32 arg0, void *arg1);
s32 func_82205A8C(s32 arg0, void *arg1);
s32 func_82205CE8(s32 arg0, void *arg1);
s32 func_82205D78(s32 arg0, void *arg1);
s32 func_82205E04(s32 mode, void *state);
s32 func_822061A8(s32 arg0, void *arg1);
s32 func_82206304(s32 arg0, u8 *arg1);
s32 func_822064DC(s32 arg0, void *arg1);
void func_82206854(s32 arg0, s32 arg1, s32 arg2);
void func_822069A4(void);
void func_82206A2C(void);
void func_82206BA4(s32 x, s32 y, s32 width, s32 remaining_height, u8 *image, s32 format, s32 size, s32 rows_per_strip, s32 strip_count, s32 swapped);
void func_82207714(s32 arg0);
void func_822083C4(void);
void func_82208954(s32 arg0);
void func_8220A1C4(s32 texture);
void func_8220A608(s32 texture);
void func_8220AA54(s32 arg0, s32 arg1);
void func_8220AD38(s32 arg0, void *arg1);
void func_8220AD70(s32 arg0, void *arg1);
void func_8220ADA8(s32 arg0, void *arg1);
s32 func_8220ADE0(s32 arg0);
void func_8220B248(s16 *arg0);
void func_8220B478(void);
void func_8220B984(void);
void func_8220BF68(s32 arg0);
s32 func_8220C6C4(Fragment17Panel *panel);
s32 func_8220CF9C(Fragment17Panel *panel, s32 arg1);
s32 func_8220D3C4(Fragment17Panel *panel, s32 arg1);
void func_8220D560(void);


extern s32 D_8220D784;
extern s32 D_8220DA0C;
extern Fragment17ChoiceEntry D_8220DEF4[];
extern u8 D_8220EC28[];
extern Fragment17TextureRecord D_8220F290[];
extern Fragment17TextureRecord D_8220F9D8[];
extern Fragment17TextureRecord D_8220FFA8[];
extern s16 D_822106D4;

/* Accessed through D_8220DA08 in fragment area_select; fields are the offsets those accesses use. */
typedef struct unk_D_8220DA08 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ char unk_04[0xC];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ char unk_1C[0x4];
    /* 0x20 */ void *unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ s16 unk_26;
} unk_D_8220DA08;
extern unk_D_8220DA08 *D_8220DA08;

/* Accessed through D_8220E360 in fragment area_select; fields are the offsets those accesses use. */
typedef struct unk_D_8220E360 {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ char unk_10[0xC];
    /* 0x1C */ void *unk_1C;
} unk_D_8220E360;
extern unk_D_8220E360 *D_8220E360;

#endif // _FRAGMENT17_H_
