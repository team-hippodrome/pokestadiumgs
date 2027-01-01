#ifndef _FRAGMENT51_H_
#define _FRAGMENT51_H_

#include "global.h"
#include "color_adjustment.h"

typedef struct { u8 unk_00[224]; void *resources[4][2]; } Fragment51TransitionResources;

typedef struct Func86301250ResourceGrid { u8 pad[0xE0]; void *resources[4][2]; } Func86301250ResourceGrid;

typedef struct Func86301250ResourceRow { void *slots[2]; } Func86301250ResourceRow;

typedef struct Func86301250ResourceRows { u8 pad[0xE0]; Func86301250ResourceRow rows[4]; } Func86301250ResourceRows;

typedef struct {
    u8 unk_00[2];
    u8 flags;
    u8 unk_03[27];
    s16 rotation[3];
    Vec3f position;
    Vec3f scale;
    u8 unk_3C[300];
} Fragment51PlayerModel;

typedef struct {
    u8 unk_00[12];
    void *game_context;
    u8 unk_10[208];
    void *resources[4][2];
    u8 unk_100[0x8E24];
    f32 offset_scale;
} Fragment51PlayerSetupContext;

typedef ColorAdjustment Fragment51InitTint;

typedef struct {
    u8 unk_00[32];
    void *user_data;
    u8 unk_24[360];
} Fragment51InitActor;

typedef struct {
    u8 bytes[36];
} Fragment51InitActorData;

typedef struct {
    u8 bytes[12];
} Fragment51InitConfig;

typedef struct {
    s32 state;
    u8 unk_04[4];
    void *scene;
    void *game_context;
    u8 unk_10[208];
    void *player_resources[4][2];
    void *models_100[5];
    void *models_114[3];
    void *model_120;
    void *graph_124;
    void *graph_128;
    u8 unk_12C[0x8DF4];
    s32 resource_8F20;
    u8 unk_8F24[48];
    s32 unk_8F54;
    u8 unk_8F58[132];
    u8 player_codes[4];
    s8 config_index;
} Fragment51InitContext;

typedef struct {
    u8 unk_0000[0x8F2C];
    s32 result_frame;
} Fragment51ResultFrameContext;

typedef struct {
    u8 unk_0000[0xDB8];
    s32 actor_count;
    u8 unk_0DBC[0x816C];
    s32 desired_count;
    s32 elapsed_frames;
    s32 remaining_frames;
} Fragment51SpawnContext;

typedef struct {
    s32 state;
    u8 unk_0004[0x8F28];
    s32 result_frame;
    s32 remaining_frames;
    u8 unk_8F34[20];
    s32 score_limit;
    u8 unk_8F4C[4];
    u8 rule_mode;
} Fragment51ProgressContext;

typedef struct {
    s32 words[3];
} Fragment51Vec3;

typedef struct {
    /* 0x0000 */ u8 unk_0000[0x8F34];
    /* 0x8F34 */ f32 ballSpeed;
    /* 0x8F38 */ f32 smashDecay;
    /* 0x8F3C */ Fragment51Vec3 unk_8F3C;
    /* 0x8F48 */ s32 goalScore;
    /* 0x8F4C */ s32 time;
    /* 0x8F50 */ u8 unk_8F50;
} Fragment51SettingsState;

typedef struct unk_func_86303E54 {
    u8 unk_00[0x8F51];
    u8 unk_8F51_flag : 1;
} unk_func_86303E54;

typedef struct unk_func_86305B44 {
    s32 index;
    u8 *entry;
    u8 *node;
    u8 unk_0C[128];
} unk_func_86305B44;

typedef struct unk_D_863072B8 {
    u8 vector_index;
    char unk01[3];
    Vec2f dir;
} unk_D_863072B8;

/* Function prototypes */
s32 Fragment51_CountTopScorers(s32 *top_score);
void func_86300120(void);
void Fragment51_UpdateScores(void);
void func_86300494(void);
void func_863004E8(void);
void func_863004F0(s32 arg0, s32 arg1);
s32 func_863005B8(void);
s32 func_863006F8(void);
void func_863007B8(void *arg0);
void func_86300C74(s32 *arg0);
void Fragment51_ComputeActorInput(s32 *arg0, s32 *arg1);
void func_86300EF8(u8 *arg0);
void func_86300FB4(void);
void * Fragment51_CloneScaledActor(void *arg0);
void Fragment51_UpdatePlayerAnimations(void *arg0);
void Fragment51_UpdateResultAnimations(void *arg0);
void Fragment51_DrawTintedMaterial(s32 arg0, void *arg1);
void func_86301E14(void);
void func_86301E54(void);
void Fragment51_InitScene(void);
void Fragment51_UpdateResults(void);
void func_86302634(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void func_8630271C(void);
void Fragment51_DrawSceneFrame(void);
void func_86303110(void);
void func_8630352C(void);
void func_863035B0(void);
void func_86303610(void);
void Fragment51_UpdateState(void);
void func_86303974(void);
s32 Fragment51_Run(s32 arg0, void *arg1);
void func_86303E54(void);
void func_86303F00(void);
void func_86303F50(s32 arg0, s32 arg1);
void func_863040C4(s32 arg0, s32 arg1);
void func_86304620(void);
void func_8630470C(void);
void func_8630487C(void);
void func_863048A8(void);
void func_863048D4(void);
void func_86304DF0(f32 *arg0, f32 *arg1, f32 *arg2, u8 *arg3, u8 *arg4);
void func_8630500C(void *a);
void func_86305038(u8 *arg0, u8 *arg1);
s32 func_8630557C(u8 *arg0, u8 *arg1, f32 *arg2, f32 arg3, f32 arg4, s32 *arg5);
s32 func_86305694(u8 *arg0);
void func_86305790(void);
void func_86305790_padding(void);
void func_863057A0(u8 *arg0, u8 *arg1, u8 *arg2, u8 *arg3, f32 arg4, f32 arg5);
void func_86305B44(void);
void func_86305BC0(u8 *arg0, u8 *arg1, u8 *arg2, f32 scale);
void func_86305C78(u8* arg0, f32* arg1);
void func_86305D88(u8 *arg0);
void func_86305E20(u8 *arg0);
void func_863060CC(s32 arg0);


void func_86300020(s32 arg0);
void func_863003DC(void *arg0);
s32 func_86300818(f32 *arg0, f32 *arg1, f32 *arg2, f32 arg3);
void func_863013C8(void);
void Fragment51_InitPlayerActor(s32 player_index);
void func_86302404(void);
void Fragment51_UpdateSpawnCount(void);
void Fragment51_UpdateRoundProgress(void);
void func_86304318(f32 x, f32 y, f32 z, f32 scale, u8 kind);
void func_863043E4(void);
s32 func_86304920(f32 point_x, f32 point_z, f32 first_x, f32 first_z, f32 second_x, f32 second_z, f32 third_x, f32 third_z, f32 fourth_x, f32 fourth_z);
void func_86305144(u8 *arg0, s32 arg1);
s32 func_86305448(u8 *arg0);
void func_86305840(u8 *arg0);
void func_86305A04(struct unk_func_86305B44 *arg0);
void func_86305FD8(s32 arg0);
void func_863060FC(void **arg0);
void func_86306710(void **arg0);
void func_86306AC0(void **arg0);
void func_86306D3C(void);

/* Accessed through D_863075D8 in fragment mrmime_game; fields are the offsets those accesses use. */
typedef struct Fragment51State {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ void *unk_08;
    /* 0x0C */ void *unk_0C;
    /* 0x10 */ char unk_10[0x3C];
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ char unk_50[0xB0];
    /* 0x100 */ s32 unk_100;
    /* 0x104 */ char unk_104[0x1C];
    /* 0x120 */ void *unk_120;
    /* 0x124 */ s32 unk_124;
    /* 0x128 */ s32 unk_128;
    /* 0x12C */ char unk_12C[0xC8C];
    /* 0xDB8 */ s32 unk_DB8;
    /* 0xDBC */ char unk_DBC[0x4];
    /* 0xDC0 */ void *unk_DC0;
    /* 0xDC4 */ char unk_DC4[0x815C];
    /* 0x8F20 */ s32 unk_8F20;
    /* 0x8F24 */ f32 unk_8F24;
    /* 0x8F28 */ char unk_8F28[0x4];
    /* 0x8F2C */ s32 unk_8F2C;
    /* 0x8F30 */ s32 unk_8F30;
    /* 0x8F34 */ f32 unk_8F34;
    /* 0x8F38 */ f32 unk_8F38;
    /* 0x8F3C */ f32 unk_8F3C;
    /* 0x8F40 */ f32 unk_8F40;
    /* 0x8F44 */ f32 unk_8F44;
    /* 0x8F48 */ char unk_8F48[0x8];
    /* 0x8F50 */ u8 unk_8F50;
    /* 0x8F51 */ u8 unk_8F51;
    /* 0x8F52 */ char unk_8F52[0x2];
    /* 0x8F54 */ s32 unk_8F54;
    /* 0x8F58 */ s32 unk_8F58;
    /* 0x8F5C */ char unk_8F5C[0x80];
    /* 0x8FDC */ u8 unk_8FDC;
    /* 0x8FDD */ u8 unk_8FDD;
    /* 0x8FDE */ u8 unk_8FDE;
    /* 0x8FDF */ u8 unk_8FDF;
    /* 0x8FE0 */ s8 unk_8FE0;
} Fragment51State;
extern Fragment51State *D_863075D8;

#endif // _FRAGMENT51_H_
