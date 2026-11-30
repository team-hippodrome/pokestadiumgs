#ifndef _FRAGMENT22_H_
#define _FRAGMENT22_H_

#include "global.h"

#ifdef VERSION_US

typedef struct Fragment22ModelPreview {
    u16 flags, clear_color;
    s16 width, height;
    void *callback;
    s16 countdown, rotation_step;
    f32 scale;
    void *resource;
    void *layout;
    u8 *model;
    u8 *image;
    u8 *depth;
    u8 selection[8];
} Fragment22ModelPreview;

typedef struct {
    void *data;
    s16 unk_04;
    s16 unk_06;
    s16 unk_08;
    s16 unk_0A;
    s16 unk_0C;
    s16 unk_0E;
    s16 unk_10;
} Fragment22PreviewState;

typedef struct Fragment22GraphNode {
    u8 unk_00, unk_01, unk_02, unk_03;
    struct Fragment22GraphNode *unk_04;
    struct Fragment22GraphNode *unk_08;
    u8 *camera;
    s32 (*callback)(s32, struct Fragment22GraphNode *);
    void *unk_14;
} Fragment22GraphNode;

typedef struct Fragment22Vec3f { f32 x, y, z; } Fragment22Vec3f;

typedef struct Fragment22Camera {
    Fragment22GraphNode node;
    Vp *viewport;
    s16 x, y, width, height;
    Mtx *projection;
    u16 perspective_normalization;
    f32 fovy, aspect, near_plane, far_plane, perspective_scale;
    Mtx *ortho;
    f32 left, right, bottom, top, ortho_near, ortho_far, ortho_scale;
    f32 (*view_matrix)[4];
    f32 view[4][4];
    LookAt *look_at;
    Fragment22Vec3f eye, at, up;
} Fragment22Camera;

typedef struct Fragment22BackgroundTexture {
    u16 width;
    u16 height;
    u8 format;
    u8 size;
    u16 unk_06;
} Fragment22BackgroundTexture;

typedef struct Fragment22RowPoint {
    s16 x;
    s16 y;
} Fragment22RowPoint;

typedef struct Fragment22RowEntry {
    s16 kind;
    s16 row_index;
    s16 unk_04;
    s16 state;
    s16 counter;
    s16 width;
    s16 alpha;
    Fragment22RowPoint layout_position;
    Fragment22RowPoint position;
    Fragment22RowPoint animation_start;
    Fragment22RowPoint animation_target;
    s16 unk_1e;
    s16 selection;
    s16 option_count;
    u32 payload;
} Fragment22RowEntry;

typedef struct Fragment22RowOptionCounts {
    s16 values[5];
} Fragment22RowOptionCounts;

typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} Quad800548C4;

typedef struct Fragment22Menu {
    s16 unk_00;
    s16 state;
    s16 unk_04;
    s16 selection;
    s16 unk_08;
    s16 unk_0a;
    u16 flags;
    s16 row_counter;
    s16 unk_10;
    s16 unk_12;
    s16 alpha;
    s16 unk_16;
    void *unk_18;
    void *unk_1c;
    Quad800548C4 *settings;
    Quad800548C4 settings_backup;
    Fragment22RowEntry rows[16];
} Fragment22Menu;

typedef char Fragment22RowEntrySizeCheck[sizeof(Fragment22RowEntry) == 40 ? 1 : -1];

typedef char Fragment22RowOptionCountsSizeCheck[sizeof(Fragment22RowOptionCounts) == 10 ? 1 : -1];

typedef struct Fragment22RowSelection {
    s16 selection;
    s16 count;
} Fragment22RowSelection;

typedef struct Fragment22TextureHeader {
    u16 width;
    u16 height;
    u8 format;
    u8 size;
    u16 unk_06;
} Fragment22TextureHeader;

#endif


/* Function prototypes */
#ifdef VERSION_US
void func_82700020(void *arg0);
s32 func_82700598(s32 arg0, s32 arg1);
void func_827005E4(u16 *arg0, u8 *arg1);
void func_82700604(void);
void func_82700788(void);
void func_82700924(void);
s32 func_82700978(void);
void func_82700AF4(void);
u32 func_82700B84(s32 arg0, s32 arg1);
s32 func_82700DD0(s32 value);
void * func_82700E38(void *arg0, s32 arg1);
void func_82700EC8(void *arg0);
void func_82700EFC(Fragment22RowEntry *entry, s32 unused);
void func_82700FA4(Fragment22RowEntry *entry);
void func_82700FF0(Fragment22RowEntry *entry);
void func_8270103C(Fragment22RowEntry *entry, s32 kind_value, s32 row_index);
void func_827010F0(void* arg0);
void func_82701188(void* arg0);
void func_82701278(void* arg0);
void func_8270160C(void *arg0);
void func_8270174C(void *arg0);
s32 func_82701820(s32 arg0, s32 arg1);
s32 func_8270188C(s32 kind, s32 row_index, s16 x, s16 y);
s32 func_82701920(void *arg0);
void func_82701978(Fragment22Menu *menu);
void func_82701CB8(void *arg0);
void func_82701DF4(Fragment22Menu *menu);
void func_82701F7C(Fragment22Menu *menu);
void func_8270216C(void *arg0);
void func_82702220(Fragment22Menu *menu);
void func_82702364(Fragment22Menu *menu);
void func_82702528(void *arg0);
void func_827025F0(void *arg0);
void func_82702810(Fragment22RowEntry *entry);
void func_82702DF8(void *record, s32 selected);
void func_82702E78(void *record);
s32 func_82703188(void);
#endif

#endif // _FRAGMENT22_H_
