#include "global.h"
#include "controller.h"
#include "6670.h"
#include "56F90.h"
#include "BF50.h"


// Defined in this file so IDO's assembler can give each port's status and pad
// stores in Cont_InitControllers one shared lui; with an extern declaration it
// emits a lui per store.
ControllerState D_800CE060[4];

extern u8 D_800CE118;

// Clears the four controller records and, for each port bit set in D_800CE118
// by Cont_SetupControllers, stores the 1-based port number and that port's
// OSContStatus/OSContPad slots. IDO unrolls the second loop.
/* Clears the four ControllerState records D_800CE060 and links each one whose port bit is set in D_800CE118 to its
 * 1-based port number and its OSContStatus and OSContPad entries. Operation fully determined by the body. */
void Cont_InitControllers(void) {
    ControllerState *controller;
    s32 i;

    for (controller = D_800CE060; controller < &D_800CE060[4]; controller++) {
        _bzero(controller, sizeof(ControllerState));
    }
    for (i = 0; i < 4; i++) {
        if (D_800CE118 & (1 << i)) {
            D_800CE060[i].portNumber = i + 1;
            D_800CE060[i].status = &D_800CE120[i];
            D_800CE060[i].pad = &D_800CE130[i];
        }
    }
}

/* Converts the raw stick position of controller arg0 into stickXNorm/stickYNorm with a dead zone of 7, clamps the
 * magnitude to 64 and stores stickAngle. Operation fully determined by the body. Called by Cont_ReadInputs. */
void Cont_AdjustAnalogStick(ControllerState *state) { s16 x; s16 y; f32 x_norm; f32 y_norm; f32 magnitude; f32 old_magnitude; f32 scale; x = state->stickX; state->stickXNorm = 0.0f; state->stickYNorm = 0.0f; if (x < -7) { state->stickXNorm = (f32)(x + 6); } if (x >= 8) { state->stickXNorm = (f32)(x - 6); } y = state->stickY; if (y < -7) { state->stickYNorm = (f32)(y + 6); } if (y >= 8) { state->stickYNorm = (f32)(y - 6); } x_norm = state->stickXNorm; y_norm = state->stickYNorm; magnitude = sqrtf((x_norm * x_norm) + (y_norm * y_norm)); state->stickMagnitude = magnitude; if (magnitude > 64.0f) { scale = 64.0f / state->stickMagnitude; state->stickMagnitude = 64.0f; state->stickXNorm = x_norm * scale; state->stickYNorm = y_norm * scale; } if (state->stickMagnitude > 0.0f) { state->stickAngle = MathUtil_Atan2s(-state->stickYNorm, state->stickXNorm); } }

extern s16 D_80087210;
extern s16 D_80087214;
/* Builds buttonsRepeat for the D-pad and C buttons of controller arg0: a fresh press fires and waits D_80087210
 * frames, then held buttons fire every D_80087214 frames; buttonsRepeat also includes every fresh press. Operation fully
 * determined by the body. Called by Cont_ReadInputs. */
void Cont_UpdateButtonRepeat(ControllerState *arg0) {
    s32 result = 0;
    if (arg0->buttonsPressed & U_JPAD) { result = U_JPAD; arg0->repeatTimer = D_80087210; }
    if (arg0->buttonsPressed & D_JPAD) { result = (result | D_JPAD) & 0xFFFF; arg0->repeatTimer = D_80087210; }
    if (arg0->buttonsPressed & L_JPAD) { result = (result | L_JPAD) & 0xFFFF; arg0->repeatTimer = D_80087210; }
    if (arg0->buttonsPressed & R_JPAD) { result = (result | R_JPAD) & 0xFFFF; arg0->repeatTimer = D_80087210; }
    if (arg0->buttonsPressed & U_CBUTTONS) { result = (result | U_CBUTTONS) & 0xFFFF; arg0->repeatTimer = D_80087210; }
    if (arg0->buttonsPressed & D_CBUTTONS) { result = (result | D_CBUTTONS) & 0xFFFF; arg0->repeatTimer = D_80087210; }
    if (arg0->buttonsPressed & L_CBUTTONS) { result = (result | L_CBUTTONS) & 0xFFFF; arg0->repeatTimer = D_80087210; }
    if (arg0->buttonsPressed & R_CBUTTONS) { result = (result | R_CBUTTONS) & 0xFFFF; arg0->repeatTimer = D_80087210; }
    arg0->repeatTimer = arg0->repeatTimer - 1;
    if (arg0->repeatTimer <= 0) {
        arg0->repeatTimer = 0;
        if (arg0->buttonsHeld & U_JPAD) { result = (result | U_JPAD) & 0xFFFF; arg0->repeatTimer = D_80087214; }
        if (arg0->buttonsHeld & D_JPAD) { result = (result | D_JPAD) & 0xFFFF; arg0->repeatTimer = D_80087214; }
        if (arg0->buttonsHeld & L_JPAD) { result = (result | L_JPAD) & 0xFFFF; arg0->repeatTimer = D_80087214; }
        if (arg0->buttonsHeld & R_JPAD) { result = (result | R_JPAD) & 0xFFFF; arg0->repeatTimer = D_80087214; }
        if (arg0->buttonsHeld & U_CBUTTONS) { result = (result | U_CBUTTONS) & 0xFFFF; arg0->repeatTimer = D_80087214; }
        if (arg0->buttonsHeld & D_CBUTTONS) { result = (result | D_CBUTTONS) & 0xFFFF; arg0->repeatTimer = D_80087214; }
        if (arg0->buttonsHeld & L_CBUTTONS) { result = (result | L_CBUTTONS) & 0xFFFF; arg0->repeatTimer = D_80087214; }
        if (arg0->buttonsHeld & R_CBUTTONS) { result = (result | R_CBUTTONS) & 0xFFFF; arg0->repeatTimer = D_80087214; }
    }
    arg0->buttonsRepeat = arg0->buttonsPressed | result;
}

extern void Cont_BlockEepromQueue(void);
void Cont_StartReadInputs(void) { Cont_BlockEepromQueue(); osContStartReadData(&D_800CE100); }

/* mkdraft:Cont_ReadInputs begin */
extern s32 osRecvMesg(OSMesgQueue *, OSMesg *, s32);
extern s32 func_80077424(OSContPad *);

// Reads the four controller slots once per call: latches the raw pad buttons,
// converts the stick through Cont_AdjustAnalogStick, folds stick directions into the
// d-pad bits (0x100/0x200/0x400/0x800) when the normalized stick passes +/-32,
// clears an opposed d-pad axis pair, then derives pressed/released from the
// previous held state before Cont_UpdateButtonRepeat handles repeat.


/* Waits for the controller read, then updates each connected controller's
 * stick, buttons, presses and D-pad repeat. Same as Stadium 1's
 * Cont_ReadInputs. */
void Cont_ReadInputs(void) {
    ControllerState *cont = D_800CE060;
    s32 i;
    u16 button;

    osRecvMesg(&D_800CE100, NULL, 1);
    func_80077424(D_800CE130);
    Cont_NoBlockEepromQueue();
    for (i = 0; i < 4; i++, cont++) {
        if (cont->portNumber != 0) {
            button = cont->pad->button;
            cont->stickX = cont->pad->stick_x;
            cont->stickY = cont->pad->stick_y;
            Cont_AdjustAnalogStick(cont);
            if (cont->flags & 1) {
                if (cont->stickXNorm <= -32.0f) {
                    button |= 0x200;
                }
                if (cont->stickXNorm >= 32.0f) {
                    button |= 0x100;
                }
                if (cont->stickYNorm <= -32.0f) {
                    button |= 0x400;
                }
                if (cont->stickYNorm >= 32.0f) {
                    button |= 0x800;
                }
            }
            // Opposite d-pad directions cancel out.
            if ((button & 0xC00) == 0xC00) {
                button &= ~0xC00;
            }
            if ((button & 0x300) == 0x300) {
                button &= ~0x300;
            }
            cont->buttonsPressed = button & (button ^ cont->buttonsHeld);
            cont->buttonsReleased = cont->buttonsHeld & (button ^ cont->buttonsHeld);
            cont->buttonsHeld = button;
            Cont_UpdateButtonRepeat(cont);
        } else {
            cont->buttonsPressed = 0;
            cont->buttonsReleased = 0;
            cont->buttonsHeld = 0;
        }
    }
    GbPak_PollConnection();
}
/* mkdraft:Cont_ReadInputs end */

extern u8 D_800CE118; u8 func_800060E8(void) { return D_800CE118; }

/* Sets the button repeat delays used by Cont_UpdateButtonRepeat: first repeat after arg0 frames (D_80087210), then
 * every arg1 frames (D_80087214); values <= 0 keep the current one. func_8000612C restores 10 and 2. Operation fully
 * determined by the body. */
void Cont_SetRepeatDelays(s16 arg0, s16 arg1) { extern s16 D_80087210; extern s16 D_80087214; if (arg0 > 0) D_80087210 = arg0; if (arg1 > 0) D_80087214 = arg1; }

extern s16 D_80087210; extern s16 D_80087214; void func_8000612C(void) { D_80087210 = 10; D_80087214 = 2; }

/* Sets flag 1 of controller `arg0`: Cont_ReadInputs then also reports a stick
 * tilt of 32 or more as a D-pad press. */
void Cont_EnableStickAsDpad(ControllerState *arg0) { arg0->flags |= 1; }


/* mkdraft:Cont_ResetInputModes begin */
/* Resets the D-pad repeat delays (10 frames, then every 2) and turns the
 * stick-as-D-pad flag off for all four controllers. */
void Cont_ResetInputModes(void) {
    s32 i;

    func_8000612C();
    for (i = 0; i < 4; i++) {
        D_800CE060[i].flags &= ~1;
    }
}
/* mkdraft:Cont_ResetInputModes end */

#ifndef VERSION_JP
/*
 * Returns 1 when the controller's status type, masked with 0x1F07, equals CONT_TYPE_NORMAL; otherwise 0.
 * Called by func_800061EC (same file).
 */
s32 func_800061C4(ControllerState *arg0) {
    s32 var_v1;

    var_v1 = 0;
    if ((arg0->status->type & 0x1F07) == CONT_TYPE_NORMAL) {
        var_v1 = 1;
    }
    return var_v1;
}

/*
 * Returns 1 when func_800060E8() & 1 is set and the controller at D_80087200 is a normal pad (checked by func_800061C4); otherwise 0.
 * Called by func_8200070C (//@src/fragments/title_screen/fragment16_code.c), func_82001344
 * (//@src/fragments/title_screen/fragment16_code.c), func_82901AE0 and func_82901BA8
 * (//@src/fragments/demo_scenes/fragment67_33D6A0.c), BattleUi_PreloadTeamMoveDescriptions
 * (//@src/fragments/battle_engine/fragment79_3ADCA0.c) and func_87F0C7B0
 * (//@src/fragments/minigame_shared_library/fragment64_32F2C0.c).
 */
s32 func_800061EC(void) {
    s32 var_a0;

    var_a0 = (func_800060E8() & 1) != 0;
    if (var_a0 != 0) {
        var_a0 = func_800061C4(D_80087200) != 0;
    }
    return var_a0;
}
#endif

extern u8 D_800CE119; s32 func_80006230(void) { return D_800CE119 != 0; }

/* Reads `size` bytes of EEPROM at `inaddr`, trying up to 4 times. Returns 0 on
 * success. Same as Stadium 1's Cont_AttemptReadEeprom.
 * No caller in the US build: no C, asm or ROM-table reference (static scan of a382167). */
s32 Cont_AttemptReadEeprom(u8 *buffer, u32 size, s32 inaddr) {
    s32 result = 1;
    if (D_800CE119) {
        s32 i = 4;
        Cont_BlockEepromQueue();
        do {
            s32 count = size / 8;
            s32 address = (inaddr + 7) & ~7;
            i--;
            result = osEepromLongRead(&D_800CE100, count, buffer, address);
        } while (i > 0 && result);
        Cont_NoBlockEepromQueue();
    }
    return result;
}

/* Writes `size` bytes of EEPROM at `inaddr`, trying up to 4 times. Returns 0 on
 * success. Same as Stadium 1's Cont_AttemptWriteEeprom.
 * No caller in the US build: no C, asm or ROM-table reference (static scan of a382167). */
s32 Cont_AttemptWriteEeprom(u8 *buffer, u32 size, s32 inaddr) {
    s32 result = 1;
    if (D_800CE119) {
        s32 i = 4;
        Cont_BlockEepromQueue();
        do {
            s32 count = size / 8;
            s32 address = (inaddr + 7) & ~7;
            i--;
            result = osEepromLongWrite(&D_800CE100, count, buffer, address);
        } while (i > 0 && result);
        Cont_NoBlockEepromQueue();
    }
    return result;
}

void Cont_BlockEepromQueue(void) { extern OSMesgQueue D_800CE150; osRecvMesg(&D_800CE150, NULL, OS_MESG_BLOCK); }

void Cont_NoBlockEepromQueue(void) { extern OSMesgQueue D_800CE150; osSendMesg(&D_800CE150, NULL, OS_MESG_NOBLOCK); }

void Cont_InitEepromQueue(void) { extern OSMesgQueue D_800CE150; extern OSMesg D_800CE14C; osCreateMesgQueue(&D_800CE150, &D_800CE14C, 1); osSendMesg(&D_800CE150, NULL, OS_MESG_NOBLOCK); }

extern void osCreateMesgQueue(OSMesgQueue *, OSMesg *, s32);
extern void osSetEventMesg(OSEvent, OSMesgQueue *, OSMesg);
extern s32 osContInit(OSMesgQueue *, u8 *, OSContStatus *);
extern s32 osEepromProbe(OSMesgQueue *);

/* Sets up the SI message queue, finds the connected standard controllers and
 * the EEPROM, and returns the controller bit pattern. Same role as Stadium 1's
 * Cont_SetupControllers. The JP version does not check the controller type. */
#ifdef VERSION_JP
u8 Cont_SetupControllers(void) {
    Cont_InitEepromQueue();
    osCreateMesgQueue(&D_800CE100, &D_800CE148, 1);
    osSetEventMesg(5U, &D_800CE100, NULL);
    osContInit(&D_800CE100, &D_800CE118, D_800CE120);
    D_800CE119 = osEepromProbe(&D_800CE100);
    Cont_InitControllers();
    return D_800CE118;
}
#else
u8 Cont_SetupControllers(void)
{
  OSContStatus *new_var2;
  OSContStatus *var_a0;
  s32 var_v1;
  u8 *new_var;
  int new_var3;
  new_var = &D_800CE118;
  Cont_InitEepromQueue();
  osCreateMesgQueue(&D_800CE100, &D_800CE148, 1);
  osSetEventMesg(5U, &D_800CE100, NULL);
  new_var2 = D_800CE120;
  osContInit(&D_800CE100, new_var, new_var2);
  var_a0 = new_var2;
  var_v1 = 0;
  do
  {
    new_var3 = 1;
    if ((var_a0->type & 0x1F07) != 5)
    {
      D_800CE118 &= ~(1 << var_v1);
    }
    var_v1 += new_var3;
    var_a0 += new_var3;
  }
  while (var_v1 != (new_var3 = 4));
  D_800CE119 = osEepromProbe(&D_800CE100);
  Cont_InitControllers();
  return D_800CE118;
}
#endif
