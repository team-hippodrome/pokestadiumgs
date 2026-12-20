#ifndef POKESTADIUMGS_CONTROLLER_H
#define POKESTADIUMGS_CONTROLLER_H

#include <ultra64.h>

// Per-port controller state. Cont_InitControllers clears the four records and fills portNumber, status
// and pad for each port present in D_800CE118; Cont_ReadInputs refreshes them every frame from the
// OSContPad data and derives the edge, repeat and stick fields.
//@src/6670.c
typedef struct ControllerState {
    /* 0x00 */ s16 portNumber; // 1-4 for a connected port, 0 when absent; Cont_ReadInputs skips 0
    /* 0x02 */ s16 stickX; // OSContPad stick_x
    /* 0x04 */ s16 stickY; // OSContPad stick_y
    /* 0x06 */ u16 buttonsHeld; // OSContPad button, plus stick-as-D-pad bits when flags bit 0 is set
    /* 0x08 */ u16 buttonsPressed; // held this frame and not the previous one
    /* 0x0A */ u16 buttonsReleased; // held the previous frame and not this one
    /* 0x0C */ u16 buttonsRepeat; // Cont_UpdateButtonRepeat: pressed, plus auto-repeat of held D-pad and C buttons
    /* 0x0E */ s16 repeatTimer; // Cont_UpdateButtonRepeat reloads it from D_80087210 or D_80087214
    /* 0x10 */ u16 flags; // bit 0: stick drives the D-pad bits; Cont_EnableStickAsDpad sets it, Cont_ResetInputModes clears it
    /* 0x12 */ s16 stickAngle; // Cont_AdjustAnalogStick: MathUtil_Atan2s of the dead-zoned stick
    /* 0x14 */ f32 stickMagnitude; // Cont_AdjustAnalogStick: length of the dead-zoned stick, capped at 64
    /* 0x18 */ f32 stickXNorm; // Cont_AdjustAnalogStick: stickX with the dead zone removed
    /* 0x1C */ f32 stickYNorm; // Cont_AdjustAnalogStick: stickY with the dead zone removed
    /* 0x20 */ OSContStatus *status;
    /* 0x24 */ OSContPad *pad;
} ControllerState; // size = 0x28

extern ControllerState D_800CE060[4];

// Initialized to &D_800CE060[0..3]. They are four separate pointers rather than one array: matched
// code that selects a port (TextInterface_RunMainLoop, TextMode8_HandleAnswerInput) loads each
// with its own lui, which an indexed array access does not reproduce.
//@src/fragments/45/fragment45_2251A0.c
extern ControllerState *D_80087200;
extern ControllerState *D_80087204;
extern ControllerState *D_80087208;
extern ControllerState *D_8008720C;

// Defined in src/6670.c.
void Cont_EnableStickAsDpad(ControllerState *controller);
void Cont_ResetInputModes(void);
s32 func_800061C4(ControllerState *controller);

#endif
