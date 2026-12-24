#ifndef PSYQ_LIBPRESS_H
#define PSYQ_LIBPRESS_H

/* MDEC movie decompression. */

#include "types.h"

void DecDCTReset(int mode);
void DecDCTin(u32 *buf, int mode);
int DecDCTout(u32 *buf, int size);
void *DecDCToutCallback(void (*func)());
int DecDCTvlc(u32 *bs, u32 *buf);

#endif /* PSYQ_LIBPRESS_H */
