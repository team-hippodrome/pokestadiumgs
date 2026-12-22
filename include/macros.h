#ifndef _MACROS_H_
#define _MACROS_H_

#define true 1
#define false 0

// Avoid compiler warnings for unused variables
#ifdef __GNUC__
#define UNUSED __attribute__((unused))
#else
#define UNUSED
#endif

// Rounds up to a multiple of 16.
#define ALIGN16(val) (((val) + 0xFu) & ~0xFu)

/* Selects a constant that differs between the US and JP ROMs. */
#ifdef VERSION_JP
#define US_JP(us, jp) (jp)
#else
#define US_JP(us, jp) (us)
#endif

#endif
