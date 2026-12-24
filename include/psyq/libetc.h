#ifndef PSYQ_LIBETC_H
#define PSYQ_LIBETC_H

/* Pads, callbacks and vertical sync. */

#include "types.h"

u32 PadRead(int id);
void PadStop(void);
int ResetCallback(void);
int VSync(int mode);
int VSyncCallback(void (*func)());

#endif /* PSYQ_LIBETC_H */
