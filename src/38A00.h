#ifndef _38A00_H_
#define _38A00_H_

#include "global.h"

/* void* node parameters: fragment callers pass untyped node pointers here; the typed
   prototypes live in //@include/229E0.h. */
void GeoLight_SetDirection(void *arg0, s16 arg1, s16 arg2);
void GeoCamera_SetEyeAtUp(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, u16 arg7);
void GraphNode_AppendChild(void *arg0, void *arg1);

#endif // _38A00_H_
