#ifndef _9E00_H_
#define _9E00_H_

#include "global.h"


typedef struct {
    u8 threadAndStack[0x9CC];
    u16 *frameBuf;
    u16 width;
    u16 height;
} CrashScreenView;


/* Function prototypes */
void crash_screen_sleep(s32 ms);
void crash_screen_wait_for_button_combo(void);
void crash_screen_draw_rect(s32 x, s32 y, s32 width, s32 height);
void crash_screen_printf(s32 x, s32 y, const char *fmt, ...);
void crash_screen_print_fpr(s32 x, s32 y, s32 regNum, void* addr);
void crash_screen_print_fpcsr(u32 fpcsr);
void crash_screen_draw(OSThread* faultedThread);
OSThread* crash_screen_get_faulted_thread(void);
void crash_screen_thread_entry(void *arg0);
void func_80009EB4(s32 arg0, s32 arg1, s32 arg2);
void crash_screen_init(void);
void crash_screen_printf_with_bg(s16 x, s16 y, const char* fmt, ...);


void crash_screen_draw_glyph(s32 x, s32 y, s32 glyph);

#endif // _9E00_H_
